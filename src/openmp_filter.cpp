#include <iostream>
#include <iomanip>
#include <string>
#include <omp.h>
#include "image.h"
#include "kernels.h"
#include "filter.h"
#include "timer.h"

int main(int argc, char** argv) {
    std::string input_path = "images/input.png";
    std::string output_path = "results/output_omp.png";
    std::string kernel_name = "blur_3x3";
    int iterations = 1;
    int num_threads = 0;  // 0 = use all available cores

    if (argc >= 2) input_path = argv[1];
    if (argc >= 3) output_path = argv[2];
    if (argc >= 4) kernel_name = argv[3];
    if (argc >= 5) iterations = std::stoi(argv[4]);
    if (argc >= 6) num_threads = std::stoi(argv[5]);

    std::cout << "=== OpenMP Filter ===" << std::endl;
    std::cout << "Input:       " << input_path << std::endl;
    std::cout << "Output:      " << output_path << std::endl;
    std::cout << "Kernel:      " << kernel_name << std::endl;
    std::cout << "Iterations:  " << iterations << std::endl;
    std::cout << "Max threads available: " << omp_get_max_threads() << std::endl;
    if (num_threads > 0) {
        std::cout << "Using threads: " << num_threads << std::endl;
    } else {
        std::cout << "Using threads: default (" << omp_get_max_threads() << ")" << std::endl;
    }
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
        apply_filter_openmp(current, next, kernel, num_threads);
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

    if (!current.save(output_path)) {
        std::cerr << "Failed to save output image!" << std::endl;
        return 1;
    }

    std::cout << "Success!" << std::endl;
    return 0;
}
