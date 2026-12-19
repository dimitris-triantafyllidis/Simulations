#include <numbers>
#include <print>

#include "../image_ops.hpp"

#include <vips/vips8>

#include <iostream>
#include <print>
#include <stdexcept>
#include <string>

auto main(int argc, char *const *argv) -> int {
    if (VIPS_INIT(argv[0])) {
        vips_error_exit(nullptr);
    }

    try {
        const std::string input_file  = "/home/dimitris/Downloads/3.png";
        const std::string output_file = "/home/dimitris/Downloads/output.tiff";

        auto [input_image, color_profile] = read_image(input_file);

        std::println("Loaded image: {} x {}", input_image.extents(1), input_image.extents(0));

        auto [output_image, location] = locate_circle_center(input_image, 0, 0, 200, 200, 3, 100);

        write_image(output_file, output_image, color_profile);

        std::println("Saved image: {}", output_file);
    } catch (const vips::VError &e) {
        std::println(std::cerr, "libvips error: {}", e.what());
        vips_error_clear();
        vips_shutdown();
        return 1;
    } catch (const std::exception &e) {
        std::println(std::cerr, "Error: {}", e.what());
        vips_shutdown();
        return 1;
    }

    vips_shutdown();

    return 0;
}