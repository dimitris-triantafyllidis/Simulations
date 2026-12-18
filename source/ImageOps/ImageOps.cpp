#include <print>

#include "../image_ops.hpp"

#include <vips/vips8>

#include <iostream>
#include <stdexcept>
#include <string>

int main(int argc, char** argv) {
    if (VIPS_INIT(argv[0])) {
        vips_error_exit(nullptr);
    }

    try {
        const std::string input_file = "/home/dimitris/Downloads/zeng-yili-aW94WuU8hQY-unsplash.jpg";

        const std::string output_file = "/home/dimitris/Downloads/output.png";

        Array<float, 3> input_image;

        read_image(input_file, input_image);

        std::cout << "Loaded image: " << input_image.extents(1) << "x" << input_image.extents(0) << '\n';

        Array<float, 3> output_image;

        output_image = canny(input_image, 0.1, 0.3);

        write_image(output_file, output_image);

        std::cout << "Saved image: " << output_file << '\n';
    } catch (const vips::VError& e) {
        std::cerr << "libvips error: " << e.what() << '\n';
        vips_error_clear();
        vips_shutdown();
        return 1;
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << '\n';
        vips_shutdown();
        return 1;
    }

    vips_shutdown();

    return 0;
}