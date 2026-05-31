#include <iostream>
#include <iomanip>
#include <string>
#include "image.h"
#include "kernels.h"
#include "filter.h"
#include "timer.h"

int main(int argc, char** argv) {
    std::string input_path = "images/input.png";
    std::string output_path = "results/output_serial.png";
    std::string kernel_name = "blur_3x3";
    int iterations = 1;

    if (argc >= 2) input_path = argv[1];
    if (argc >= 3) output_path = argv[2];
    if (argc >= 4) kernel_name = argv[3];
    if (argc >= 5) iterations = std::stoi(argv[4]);

    std::cout << "=== Serial Filter ===" << std::endl;
    std::cout << "Input:      " << input_path << std::endl;
    std::cout << "Output:     " << output_path << std::endl;
    std::cout << "Kernel:     " << kernel_name << std::endl;
    std::cout << "Iterations: " << iterations << std::endl;
    std::cout << std::endl;

    Image input;
    if (!input.load(input_path)) {
        std::cerr << "Failed to load input image!" << std::endl;
        return 1;
    }

    Kernel kernel = get_kernel_by_name(kernel_name);
    Image current = input;
    Image next(input.width, input.height, input.channels);

    std::cout << "Applying filter..." << std::endl;
    Timer timer;
    timer.start();

    for (int iter = 0; iter < iterations; iter++) {
        apply_filter_serial(current, next, kernel);
        std::swap(current, next);
    }

    double elapsed_ms = timer.elapsed_ms();
    std::cout << "Done!" << std::endl;
    std::cout << std::endl;

    std::cout << "=== Results ===" << std::endl;
    std::cout << "Total time:     " << std::fixed << std::setprecision(2)
              << elapsed_ms << " ms" << std::endl;
    std::cout << "Per iteration:  " << (elapsed_ms / iterations) << " ms" << std::endl;
    std::cout << std::endl;

    // after std::swap, result is in 'current'
    if (!current.save(output_path)) {
        std::cerr << "Failed to save output image!" << std::endl;
        return 1;
    }

    std::cout << "Success!" << std::endl;
    return 0;
}
