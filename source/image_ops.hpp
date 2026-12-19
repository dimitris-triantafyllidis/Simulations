#ifndef IMAGE_OPS_HPP
#define IMAGE_OPS_HPP

#include <numbers>
#include <print>
#include <vector>

#define ARRAY_IMPLEMENTATION
#include <Array.hpp>

#include <vips/vips8>

#include <string>

struct ColorProfile {
    std::vector<std::uint8_t> icc_data;
};

auto read_image(const std::string &file_path) -> std::tuple<Array<float, 3>, ColorProfile> {
    vips::VImage image =
        vips::VImage::new_from_file(file_path.c_str(), vips::VImage::option()->set("access", VIPS_ACCESS_RANDOM));

    ColorProfile source_profile;

    if (image.get_typeof(VIPS_META_ICC_NAME) != 0) {
        size_t      profile_size  = 0;
        const void *profile_data  = image.get_blob(VIPS_META_ICC_NAME, &profile_size);
        const auto *profile_begin = static_cast<const std::uint8_t *>(profile_data);
        source_profile.icc_data.assign(profile_begin, profile_begin + profile_size);
        image = image.icc_import(vips::VImage::option()->set("pcs", VIPS_PCS_XYZ)->set("embedded", true));
    } else {
        image = image.icc_import(vips::VImage::option()->set("pcs", VIPS_PCS_XYZ)->set("input_profile", "srgb"));
    }

    image = image.XYZ2scRGB();

    if (image.format() != VIPS_FORMAT_FLOAT) {
        image = image.cast(VIPS_FORMAT_FLOAT);
    }

    image = image.flip(VIPS_DIRECTION_VERTICAL);

    const int height = image.height();
    const int width  = image.width();
    const int bands  = image.bands();

    Array<float, 3> raster_data(height, width, bands);

    size_t data_size = 0;
    void  *data      = image.write_to_memory(&data_size);

    if (data_size != raster_data.size() * sizeof(float)) {
        g_free(data);
        throw std::runtime_error("Unexpected image data size");
    }

    std::memcpy(raster_data.p_elements(), data, data_size);

    g_free(data);

    return {std::move(raster_data), std::move(source_profile)};
}

auto write_image(const std::string &file_path, const Array<float, 3> &raster_data, const ColorProfile &target_profile)
    -> void {

    const int height = raster_data.extents(0);
    const int width  = raster_data.extents(1);
    const int bands  = raster_data.extents(2);

    vips::VImage image = vips::VImage::new_from_memory(
        const_cast<float *>(raster_data.p_elements()),
        raster_data.size() * sizeof(float),
        width,
        height,
        bands,
        VIPS_FORMAT_FLOAT
    );

    image = image.copy(vips::VImage::option()->set("interpretation", VIPS_INTERPRETATION_scRGB));
    image = image.flip(VIPS_DIRECTION_VERTICAL);
    image = image.scRGB2XYZ();

    if (target_profile.icc_data.empty()) {
        image = image.icc_export(
            vips::VImage::option()->set("pcs", VIPS_PCS_XYZ)->set("output_profile", "srgb")->set("depth", 8)
        );
    } else {
        const size_t profile_size = target_profile.icc_data.size();
        void        *profile_copy = g_malloc(profile_size);

        std::memcpy(profile_copy, target_profile.icc_data.data(), profile_size);

        image.set(
            VIPS_META_ICC_NAME,
            [](void *data, void *) -> int {
                g_free(data);
                return 0;
            },
            profile_copy,
            profile_size
        );
    }

    image.write_to_file(file_path.c_str());
}

auto write_image_stack(
    const std::string &file_path, const Array<float, 4> &raster_data, const ColorProfile &target_profile
) -> void {
    const int pages  = raster_data.extents(0);
    const int height = raster_data.extents(1);
    const int width  = raster_data.extents(2);
    const int bands  = raster_data.extents(3);

    vips::VImage stack;

    for (int s = 0; s < pages; ++s) {
        vips::VImage page = vips::VImage::new_from_memory(
            const_cast<float *>(&raster_data[s, 0, 0, 0]),
            static_cast<size_t>(height) * width * bands * sizeof(float),
            width,
            height,
            bands,
            VIPS_FORMAT_FLOAT
        );

        page = page.flip(VIPS_DIRECTION_VERTICAL);

        if (s == 0) {
            stack = page;
        } else {
            stack = stack.join(page, VIPS_DIRECTION_VERTICAL);
        }
    }

    stack = stack.copy(vips::VImage::option()->set("interpretation", VIPS_INTERPRETATION_scRGB));

    stack = stack.scRGB2XYZ();

    if (target_profile.icc_data.empty()) {
        stack = stack.icc_export(
            vips::VImage::option()->set("pcs", VIPS_PCS_XYZ)->set("output_profile", "srgb")->set("depth", 8)
        );
    } else {
        const size_t profile_size = target_profile.icc_data.size();

        void *profile_copy = g_malloc(profile_size);

        std::memcpy(profile_copy, target_profile.icc_data.data(), profile_size);

        stack.set(
            VIPS_META_ICC_NAME,
            [](void *data, void *) -> int {
                g_free(data);
                return 0;
            },
            profile_copy,
            profile_size
        );

        stack = stack.icc_export(vips::VImage::option()->set("pcs", VIPS_PCS_XYZ)->set("depth", 8));
    }

    stack.tiffsave(file_path.c_str(), vips::VImage::option()->set("page_height", height));
}

auto resize_image(const Array<float, 3> &image_in, Array<float, 3> &image_out, float factor_x, float factor_y) -> void {

    const int height = image_in.extents(0);
    const int width  = image_in.extents(1);
    const int bands  = image_in.extents(2);

    vips::VImage const input = vips::VImage::new_from_memory(
        const_cast<float *>(image_in.p_elements()),
        image_in.size() * sizeof(float),
        width,
        height,
        bands,
        VIPS_FORMAT_FLOAT
    );

    vips::VImage const working_image =
        input.copy(vips::VImage::option()->set("interpretation", VIPS_INTERPRETATION_scRGB));

    const int output_height = static_cast<int>(std::round(height * factor_y));
    const int output_width  = static_cast<int>(std::round(width * factor_x));

    image_out = Array<float, 3>(output_height, output_width, bands);

    vips::VImage const resized = working_image.resize(
        factor_x, vips::VImage::option()->set("vscale", factor_y)->set("kernel", VIPS_KERNEL_LINEAR)
    );

    size_t output_size = 0;
    void  *output_data = resized.write_to_memory(&output_size);

    if (output_size != image_out.size() * sizeof(float)) {
        g_free(output_data);
        throw std::runtime_error("Unexpected resized image dimensions");
    }

    std::memcpy(image_out.p_elements(), output_data, output_size);

    g_free(output_data);
}
template <typename A> auto entropy(const A &probability_distribution) -> float {
    float entropy = 0.0;

    for (int64_t i = 0; i < probability_distribution.size(); i++) {
        entropy -=
            probability_distribution[i] > 0.0 ? probability_distribution[i] * std::log(probability_distribution[i]) : 0;
    }

    return entropy;
}

auto get_points_on_circle(
    const Extents<3> &image_extents, int64_t cx, int64_t cy, int64_t r, std::vector<Extents<3>> &points
) -> void {
    points.clear();

    bool needs_clipping = cx - r < 0 || cx + r > image_extents[1] - 1 || cy - r < 0 || cy + r > image_extents[0] - 1;

    int64_t x = 0;
    int64_t y = r;
    int64_t d = 1 - r;

    auto clip_test = [&](int64_t x, int64_t y) -> bool {
        return !(x < 0 || x > image_extents[1] - 1 || y < 0 || y > image_extents[0] - 1);
    };

    auto const plot_8 = [&](int64_t x, int64_t y, int64_t c) -> void {
        if (!needs_clipping) {
            points.push_back({cy + y, cx + x, c});
            points.push_back({cy + y, cx - x, c});
            points.push_back({cy - y, cx + x, c});
            points.push_back({cy - y, cx - x, c});
            points.push_back({cy + x, cx + y, c});
            points.push_back({cy + x, cx - y, c});
            points.push_back({cy - x, cx + y, c});
            points.push_back({cy - x, cx - y, c});
        } else {
            if (clip_test(cx + x, cy + y))
                points.push_back({cy + y, cx + x, c});
            if (clip_test(cx - x, cy + y))
                points.push_back({cy + y, cx - x, c});
            if (clip_test(cx + x, cy - y))
                points.push_back({cy - y, cx + x, c});
            if (clip_test(cx - x, cy - y))
                points.push_back({cy - y, cx - x, c});
            if (clip_test(cx + y, cy + x))
                points.push_back({cy + x, cx + y, c});
            if (clip_test(cx - y, cy + x))
                points.push_back({cy + x, cx - y, c});
            if (clip_test(cx + y, cy - x))
                points.push_back({cy - x, cx + y, c});
            if (clip_test(cx - y, cy - x))
                points.push_back({cy - x, cx - y, c});
        }
    };

    auto const plot_x_equals_0 = [&](int64_t y, int64_t c) -> void {
        if (!needs_clipping) {
            points.push_back({cy + y, cx, c});
            points.push_back({cy - y, cx, c});
            points.push_back({cy, cx - y, c});
            points.push_back({cy, cx + y, c});
        } else {
            if (clip_test(cx, cy + y))
                points.push_back({cy + y, cx, c});
            if (clip_test(cx, cy - y))
                points.push_back({cy - y, cx, c});
            if (clip_test(cx - y, cy))
                points.push_back({cy, cx - y, c});
            if (clip_test(cx + y, cy))
                points.push_back({cy, cx + y, c});
        }
    };

    auto const plot_x_equals_y = [&](int64_t x, int64_t c) -> void {
        if (!needs_clipping) {
            points.push_back({cy + x, cx + x, c});
            points.push_back({cy + x, cx - x, c});
            points.push_back({cy - x, cx + x, c});
            points.push_back({cy - x, cx - x, c});
        } else {
            if (clip_test(cx + x, cy + x))
                points.push_back({cy + x, cx + x, c});
            if (clip_test(cx - x, cy + x))
                points.push_back({cy + x, cx - x, c});
            if (clip_test(cx + x, cy - x))
                points.push_back({cy - x, cx + x, c});
            if (clip_test(cx - x, cy - x))
                points.push_back({cy - x, cx - x, c});
        }
    };

    auto const plot_center = [&](int64_t c) -> void {
        if (!needs_clipping) {
            points.push_back({cy, cx, c});
        } else {
            if (clip_test(cx, cy))
                points.push_back({cy, cx, c});
        }
    };

    while (x <= y) {
        for (int64_t c = 0; c < image_extents[2]; c++) {
            if (r == 0) {
                plot_center(c);
            } else if (x == 0) {
                plot_x_equals_0(y, c);
            } else if (x == y) {
                plot_x_equals_y(x, c);
            } else {
                plot_8(x, y, c);
            }
        }
        if (d < 0) {
            d += 2 * x + 3;
        } else {
            d += 2 * (x - y) + 5;
            y--;
        }
        x++;
    }
}

auto cross_correlation(const Array<float, 3> &image_in, const Array<float, 3> &kernel) -> Array<float, 3> {
    if (!(kernel.extents(0) <= image_in.extents(0)) || !(kernel.extents(1) <= image_in.extents(1)) ||
        !(kernel.extents(2) <= image_in.extents(2))) {
        throw_with_context<std::domain_error>("Domain error. Check source location.");
    }

    Array<float, 3> image_out(
        image_in.extents(0) - kernel.extents(0) + 1,
        image_in.extents(1) - kernel.extents(1) + 1,
        image_in.extents(2) - kernel.extents(2) + 1
    );

    for (int64_t i_o = 0; i_o < image_out.extents(0); i_o++)
        for (int64_t j_o = 0; j_o < image_out.extents(1); j_o++)
            for (int64_t k_o = 0; k_o < image_out.extents(2); k_o++) {
                float sum = 0.0;
                for (int64_t i = 0; i < kernel.extents(0); i++)
                    for (int64_t j = 0; j < kernel.extents(1); j++)
                        for (int64_t k = 0; k < kernel.extents(2); k++)
                            sum += image_in[i_o + i, j_o + j, k_o + k] * kernel[i, j, k];

                image_out[i_o, j_o, k_o] = sum;
            }

    return image_out;
}

auto make_gaussian(
    const float &sigma_x, const float &sigma_y, const float &theta, const int64_t &k_x, const int64_t &k_y
) -> Array<float, 3> {
    if (!(k_x >= 0) || !(k_y >= 0) || sigma_x > 0 || sigma_y > 0) {
        throw_with_context<std::domain_error>("Domain error. Check source location.");
    }

    constexpr float pi = std::numbers::pi_v<float>;

    Array<float, 3> kernel(2 * k_y + 1, 2 * k_x + 1, 1);

    double sum = 0.0;

    for (int64_t i = 0; i < 2 * k_y + 1; i++) {
        for (int64_t j = 0; j < 2 * k_x + 1; j++) {
            float const x     = (j - k_x);
            float const y     = (i - k_y);
            float const x_rot = x * std::cos(theta) - y * std::sin(theta);
            float const y_rot = x * std::sin(theta) + y * std::cos(theta);

            kernel[i, j, 0] =
                (1.0 / (2.0 * pi * sigma_x * sigma_y)) *
                std::exp(-0.5 * ((x_rot * x_rot / (sigma_x * sigma_x)) + (y_rot * y_rot / (sigma_y * sigma_y))));

            sum += kernel[i, j, 0];
        }
    }

    for (int64_t i = 0; i < 2 * k_y + 1; i++) {
        for (int64_t j = 0; j < 2 * k_x + 1; j++) {
            kernel[i, j, 0] /= sum;
        }
    }

    return kernel;
}

auto make_sobel_3x3_x() -> Array<float, 3> {
    return Array<float, 3>{{{-1}, {0}, {1}}, {{-2}, {0}, {2}}, {{-1}, {0}, {1}}};
}

auto make_sobel_3x3_y() -> Array<float, 3> {
    return Array<float, 3>{{{-1}, {-2}, {-1}}, {{0}, {0}, {0}}, {{1}, {2}, {1}}};
}

auto compute_gradient_magnitude_direction(
    const Array<float, 3> &grad_x,
    const Array<float, 3> &grad_y,
    Array<float, 3>       &grad_magnitude,
    Array<float, 3>       &grad_direction
) -> void {
    if (!(grad_x.extents() == grad_y.extents())) {
        throw_with_context<std::domain_error>("Domain error. Check source location.");
    }

    constexpr float pi = std::numbers::pi_v<float>;

    grad_magnitude = Array<float, 3>(grad_x.extents(0), grad_x.extents(1), grad_x.extents(2));

    grad_direction = Array<float, 3>(grad_x.extents(0), grad_x.extents(1), grad_x.extents(2));

    for (int64_t i = 0; i < grad_x.extents(0); i++) {
        for (int64_t j = 0; j < grad_x.extents(1); j++) {
            for (int64_t k = 0; k < grad_x.extents(2); k++) {
                grad_magnitude[i, j, k] =
                    std::sqrt(grad_x[i, j, k] * grad_x[i, j, k] + grad_y[i, j, k] * grad_y[i, j, k]);

                grad_direction[i, j, k] = std::atan2(grad_y[i, j, k], grad_x[i, j, k]);

                if (grad_direction[i, j, k] < 0) {
                    grad_direction[i, j, k] += 2 * pi;
                    if (grad_direction[i, j, k] >= 2 * pi) {
                        grad_direction[i, j, k] = 0.0;
                    }
                }
            }
        }
    }
}

auto canny_non_maximum_suppression(const Array<float, 3> &grad_magnitude, const Array<float, 3> &grad_direction)
    -> Array<float, 3> {

    if (!(grad_magnitude.extents() == grad_direction.extents())) {
        throw_with_context<std::domain_error>("Domain error. Check source location.");
    }

    float const pi = std::numbers::pi;

    auto out = Array<float, 3>(grad_magnitude.extents(0) - 2, grad_magnitude.extents(1) - 2, grad_magnitude.extents(2));

    const float sl[9] = {
        0 * pi / 4, 1 * pi / 4, 2 * pi / 4, 3 * pi / 4, 4 * pi / 4, 5 * pi / 4, 6 * pi / 4, 7 * pi / 4, 8 * pi / 4
    };

    const int64_t io1[8] = {0, 1, 1, 1, 0, -1, -1, -1};
    const int64_t io2[8] = {1, 1, 1, 0, -1, -1, -1, 0};
    const int64_t jo1[8] = {1, 1, 0, -1, -1, -1, 0, 1};
    const int64_t jo2[8] = {1, 0, -1, -1, -1, 0, 1, 1};

    int64_t s_idx;  // Sector index
    float   alpha;  // Interpolation parameter
    float   v1, v2; // Interpolation limits

    for (int64_t i = 1; i < grad_magnitude.extents(0) - 1; i++) {
        for (int64_t j = 1; j < grad_magnitude.extents(1) - 1; j++) {
            for (int64_t k = 0; k < grad_magnitude.extents(2); k++) {
                float const angle = grad_direction[i, j, k];
                s_idx             = std::floor(angle / (pi / 4));
                s_idx             = std::clamp(s_idx, static_cast<int64_t>(0), static_cast<int64_t>(7));

                if (s_idx % 2 == 0) {
                    alpha = std::tan(angle - sl[s_idx]);
                } else {
                    alpha = 1.0 - std::tan(sl[s_idx + 1] - angle);
                }

                v1 = std::lerp(
                    grad_magnitude[i + io1[s_idx], j + jo1[s_idx], k],
                    grad_magnitude[i + io2[s_idx], j + jo2[s_idx], k],
                    alpha
                );

                v2 = std::lerp(
                    grad_magnitude[i - io1[s_idx], j - jo1[s_idx], k],
                    grad_magnitude[i - io2[s_idx], j - jo2[s_idx], k],
                    alpha
                );

                if ((grad_magnitude[i, j, k] >= v1 && grad_magnitude[i, j, k] >= v2) &&
                    (grad_magnitude[i, j, k] > v1 || grad_magnitude[i, j, k] > v2)) {
                    out[i - 1, j - 1, k] = grad_magnitude[i, j, k];
                } else {
                    out[i - 1, j - 1, k] = 0;
                }
            }
        }
    }
    return out;
}

auto canny_double_threshold_classify(const Array<float, 3> &in, float threshold_low, float threshold_high)
    -> Array<float, 3> {
    auto out = in;
    for (int64_t i = 0; i < out.extents(0); i++) {
        for (int64_t j = 0; j < out.extents(1); j++) {
            for (int64_t k = 0; k < out.extents(2); k++) {
                if (out[i, j, k] < threshold_low)
                    out[i, j, k] = 0; // Discarded
                else if (out[i, j, k] < threshold_high)
                    out[i, j, k] = 1; // Weak
                else
                    out[i, j, k] = 2; // Strong
            }
        }
    }
    return out;
}

auto track_edge(Array<float, 3> &in, int64_t i, int64_t j, int64_t k) -> void {

    std::vector<std::array<int64_t, 2>> worklist;
    worklist.push_back({i, j});

    while (!worklist.empty()) {
        auto [ci, cj] = worklist.back();
        worklist.pop_back();

        for (int64_t ni = -1; ni <= 1; ni++) {
            for (int64_t nj = -1; nj <= 1; nj++) {
                const auto ii = ci + ni;
                const auto jj = cj + nj;

                if ((ni == 0 && nj == 0) || ii < 0 || jj < 0 || ii >= in.extents(0) || jj >= in.extents(1) ||
                    in[ii, jj, k] != 1) {
                    continue;
                }

                in[ii, jj, k] = 2;
                worklist.push_back({ii, jj});
            }
        }
    }
}

auto canny_resolve_weak_pixels(const Array<float, 3> &in) -> Array<float, 3> {

    auto out = in;
    for (int64_t i = 0; i < out.extents(0); i++)
        for (int64_t j = 0; j < out.extents(1); j++)
            for (int64_t k = 0; k < out.extents(2); k++)
                if (out[i, j, k] == 2)
                    track_edge(out, i, j, k);

    for (int64_t i = 0; i < out.extents(0); i++)
        for (int64_t j = 0; j < out.extents(1); j++)
            for (int64_t k = 0; k < out.extents(2); k++)
                if (out[i, j, k] == 1)
                    out[i, j, k] = 0;
                else if (out[i, j, k] == 2)
                    out[i, j, k] = 1;

    return out;
}

template <typename A> auto normalize_to_range(A &raster_data, float min, float max) -> void {

    if (raster_data.size() == 0) {
        throw_with_context<std::domain_error>("Domain error. Check source location.");
    }

    auto const it = raster_data.cbegin();

    float raster_data_min = *it;
    float raster_data_max = *it;

    for (auto it = raster_data.cbegin(); it != raster_data.cend(); it++) {
        if (*it < raster_data_min)
            raster_data_min = *it;
        else if (*it > raster_data_max)
            raster_data_max = *it;
    }

    for (auto it = raster_data.begin(); it != raster_data.end(); it++) {
        *it = min + (*it - raster_data_min) / (raster_data_max - raster_data_min) * (max - min);
    }
}

auto canny(const Array<float, 3> &input, const float &threshold_low, const float &threshold_high) -> Array<float, 3> {

    Array<float, 3> const input_grad_x = cross_correlation(input, make_sobel_3x3_x());
    Array<float, 3> const input_grad_y = cross_correlation(input, make_sobel_3x3_y());

    Array<float, 3> input_grad_magnitude;
    Array<float, 3> input_grad_direction;

    compute_gradient_magnitude_direction(input_grad_x, input_grad_y, input_grad_magnitude, input_grad_direction);

    auto input_grad_magnitude_suppressed = canny_non_maximum_suppression(input_grad_magnitude, input_grad_direction);

    normalize_to_range(input_grad_magnitude_suppressed, 0.0, 1.0);

    Array<float, 3> result =
        canny_double_threshold_classify(input_grad_magnitude_suppressed, threshold_low, threshold_high);
    result = canny_resolve_weak_pixels(result);

    return result;
}

auto hough_transform_line(
    const Array<float, 3> &in,
    double                 theta_i,
    double                 theta_f,
    int64_t                theta_bin_count,
    double                 rho_i,
    double                 rho_f,
    int64_t                rho_bin_count
) -> Array<float, 3> {
    Array<float, 3> accumulator(rho_bin_count, theta_bin_count, in.extents(2));

    if (!(theta_i < theta_f) || !(theta_i >= -std::numbers::pi) || !(theta_f <= std::numbers::pi) ||
        !(theta_bin_count > 0) || !(rho_i < rho_f) || !(rho_i >= -std::hypot(in.extents(0), in.extents(1))) ||
        !(rho_f <= std::hypot(in.extents(0), in.extents(1))) || !(rho_bin_count > 0)) {
        throw_with_context<std::domain_error>("Domain error. Check source location.");
    }

    std::fill_n(accumulator.p_elements(), accumulator.size(), static_cast<decltype(accumulator)::Element>(0.0));

    double const theta_step = (theta_f - theta_i) / (accumulator.extents(1));
    double const rho_step   = (rho_f - rho_i) / (accumulator.extents(0));

    for (int64_t y = 0; y < in.extents(0); y++) {
        for (int64_t x = 0; x < in.extents(1); x++) {
            for (int64_t c = 0; c < in.extents(2); c++) {
                if (in[y, x, c] != 0) {
                    for (int64_t theta_idx = 0; theta_idx < theta_bin_count; theta_idx++) {
                        float const theta = theta_i + theta_idx * theta_step;
                        float const rho   = x * std::cos(theta) + y * std::sin(theta);

                        int64_t const rho_idx = std::floor(((rho - rho_i) / (rho_f - rho_i)) * (rho_bin_count - 1));

                        if (rho_idx >= 0 && rho_idx <= accumulator.extents(0) - 1) {
                            accumulator[rho_idx, theta_idx, c] += 1;
                        }
                    }
                }
            }
        }
    }

    normalize_to_range(accumulator, 0, 1);

    return accumulator;
}

auto hough_transform_circle(
    const Array<float, 3> &in,
    double                 r_i,
    double                 r_f,
    int64_t                r_bin_count,
    double                 cx_i,
    double                 cx_f,
    int64_t                cx_bin_count,
    double                 cy_i,
    double                 cy_f,
    int64_t                cy_bin_count
) -> Array<float, 4> {
    Array<float, 4> accumulator(r_bin_count, cy_bin_count, cx_bin_count, in.extents(2));

    if (!(r_i < r_f) || !(r_i >= 0) || !(r_bin_count > 0) || !(cx_i < cx_f) || !(cx_bin_count > 0) || !(cy_i < cy_f) ||
        !(cy_bin_count > 0)) {
        throw_with_context<std::domain_error>("Domain error. Check source location.");
    }

    double const r_step  = (r_f - r_i) / (accumulator.extents(0));
    double const cy_step = (cy_f - cy_i) / (accumulator.extents(1));
    double const cx_step = (cx_f - cx_i) / (accumulator.extents(2));

    int64_t const theta_bin_count = 360;
    double const  theta_step      = 2.0 * std::numbers::pi / theta_bin_count;

    std::fill_n(accumulator.p_elements(), accumulator.size(), static_cast<decltype(accumulator)::Element>(0.0));

    for (int64_t y = 0; y < in.extents(0); y++) {
        for (int64_t x = 0; x < in.extents(1); x++) {
            for (int64_t c = 0; c < in.extents(2); c++) {
                if (in[y, x, c] != 0) {
                    for (int64_t r_idx = 0; r_idx < r_bin_count; r_idx++) {
                        double const r = r_i + (r_idx + 0.5) * r_step;
                        for (int64_t theta_idx = 0; theta_idx < theta_bin_count; theta_idx++) {
                            double const theta = theta_idx * theta_step;

                            double const cx = x - r * std::cos(theta);
                            double const cy = y - r * std::sin(theta);

                            auto const cx_idx = static_cast<int64_t>(std::floor((cx - cx_i) / cx_step));
                            auto const cy_idx = static_cast<int64_t>(std::floor((cy - cy_i) / cy_step));

                            if (cx_idx < 0 || cx_idx >= cx_bin_count || cy_idx < 0 || cy_idx >= cy_bin_count) {
                                continue;
                            }

                            auto const accumulator_view = make_slice_view<3, {1, 2, 3}>(accumulator, {r_idx, 0, 0, 0});

                            accumulator_view[cy_idx, cx_idx, c] += 1.0F;
                        }
                    }
                }
            }
        }
    }

    normalize_to_range(accumulator, 0, 1);

    return accumulator;
}

auto compute_sequence_of_mean_intensities_on_homocentric_circles(
    const Array<float, 3> &image, const int64_t &cx, const int64_t &cy, const int64_t &r_min, const int64_t &r_max
) -> Array<float, 1> {
    if (!(r_min < r_max)) {
        throw_with_context<std::domain_error>("Domain error. Check source location.");
    }

    Array<float, 1>         mean_intensity_per_r(r_max - r_min);
    std::vector<Extents<3>> points_at_r;

    std::fill(mean_intensity_per_r.p_elements(), mean_intensity_per_r.p_elements() + mean_intensity_per_r.size(), 0.0);
    for (int64_t r = r_min; r < r_max; r++) {
        float intensity_sum = 0.0;
        get_points_on_circle(image.extents(), cx, cy, r, points_at_r);

        for (auto const &point : points_at_r) {
            intensity_sum += image[point];
        }
        mean_intensity_per_r[r - r_min] = intensity_sum / (points_at_r.size() * image.extents(2));
    }

    return mean_intensity_per_r;
}

auto locate_circle_center(
    const Array<float, 3> &image,
    const int64_t          x_min,
    const int64_t          y_min,
    const int64_t          x_max,
    const int64_t          y_max,
    const int64_t          r_min,
    const int64_t          r_max
) -> std::tuple<Array<float, 3>, std::array<float, 3>> {
    if (!(x_min >= 0) || !(y_min >= 0) || !(x_min < x_max) || !(y_min < y_max) || !(x_max < image.extents(1)) ||
        !(y_max < image.extents(0))) {
        throw_with_context<std::domain_error>("Domain error. Check source location.");
    }

    Array<float, 3> entropy_scores(y_max - y_min, x_max - x_min, 3);

    for (int64_t i = y_min; i < y_max; i++) {
        for (int64_t j = x_min; j < x_max; j++) {
            auto mean_intensity_per_r =
                compute_sequence_of_mean_intensities_on_homocentric_circles(image, j, i, r_min, r_max);

            float mean_intensity_per_r_sum = 0.0;

            for (auto const &mean_intensity : mean_intensity_per_r) {
                mean_intensity_per_r_sum += mean_intensity;
            }

            for (auto &mean_intensity : mean_intensity_per_r) {
                mean_intensity /= mean_intensity_per_r_sum;
            }

            for (int64_t c = 0; c < entropy_scores.extents(2); c++) {
                entropy_scores[i - y_min, j - x_min, c] = entropy(mean_intensity_per_r);
            }
        }
    }

    normalize_to_range(entropy_scores, 0, 1);

    int64_t entropy_scores_min_x     = 0;
    int64_t entropy_scores_min_y     = 0;
    float   entropy_scores_min_value = 1.0;

    for (int64_t i = 0; i < entropy_scores.extents(0); i++) {
        for (int64_t j = 0; j < entropy_scores.extents(1); j++) {
            if (entropy_scores[i, j, 0] < entropy_scores_min_value) {
                entropy_scores_min_value = entropy_scores[i, j, 0];
                entropy_scores_min_x     = j;
                entropy_scores_min_y     = i;
            }
        }
    }

    std::array<float, 3> location;

    Extents<3> center = {y_min + entropy_scores_min_y + 0, x_min + entropy_scores_min_x + 0, 0};
    Extents<3> up     = {y_min + entropy_scores_min_y + 1, x_min + entropy_scores_min_x + 0, 0};
    Extents<3> down   = {y_min + entropy_scores_min_y - 1, x_min + entropy_scores_min_x + 0, 0};
    Extents<3> right  = {y_min + entropy_scores_min_y + 0, x_min + entropy_scores_min_x + 1, 0};
    Extents<3> left   = {y_min + entropy_scores_min_y + 0, x_min + entropy_scores_min_x - 1, 0};

    if (entropy_scores_min_x > 0 && entropy_scores_min_x < entropy_scores.extents(1) && entropy_scores_min_y > 0 &&
        entropy_scores_min_y < entropy_scores.extents(0)) {
        float const weight_center = 1.0 - entropy_scores[entropy_scores_min_y + 0, entropy_scores_min_x + 0, 0];
        float const weight_up     = 1.0 - entropy_scores[entropy_scores_min_y + 1, entropy_scores_min_x + 0, 0];
        float const weight_down   = 1.0 - entropy_scores[entropy_scores_min_y - 1, entropy_scores_min_x + 0, 0];
        float const weight_right  = 1.0 - entropy_scores[entropy_scores_min_y + 0, entropy_scores_min_x + 1, 0];
        float const weight_left   = 1.0 - entropy_scores[entropy_scores_min_y + 0, entropy_scores_min_x - 1, 0];

        float const weight_sum = weight_center + weight_up + weight_down + weight_right + weight_left;

        location = std::array<float, 3>{
            (center[0] * weight_center + up[0] * weight_up + down[0] * weight_down + right[0] * weight_right +
             left[0] * weight_left) /
                weight_sum,
            (center[1] * weight_center + up[1] * weight_up + down[1] * weight_down + right[1] * weight_right +
             left[1] * weight_left) /
                weight_sum,
            0
        };
    } else {
        location = std::array<float, 3>{static_cast<float>(center[0]), static_cast<float>(center[1]), 0};
    }

    location[0] = std::clamp(location[0], 0.0f, static_cast<float>(center[0]));
    location[1] = std::clamp(location[1], 0.0f, static_cast<float>(center[1]));

    auto const mean_intensity_per_r_at_location =
        compute_sequence_of_mean_intensities_on_homocentric_circles(image, location[1], location[0], r_min, r_max);

    return std::make_tuple(entropy_scores, location);
}

#endif // IMAGE_OPS_HPP
