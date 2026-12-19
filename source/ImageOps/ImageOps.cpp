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
        const std::string input_file = "/home/dimitris/Downloads/diagonal.jpeg";

        const std::string output_file = "/home/dimitris/Downloads/output.png";

        Array<float, 3> input_image;

        read_image(input_file, input_image);

        std::println("Loaded image: {} x {}", input_image.extents(1), input_image.extents(0));

        Array<float, 3> output_image = input_image;

        output_image = hough_transform_line(output_image, 0, std::numbers::pi, 100, -100, 100, 100);

        write_image(output_file, output_image);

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