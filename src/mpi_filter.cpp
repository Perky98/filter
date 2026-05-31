#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include <mpi.h>
#include "image.h"
#include "kernels.h"
#include "filter.h"
#include "timer.h"
#include "mpi_helpers.h"

int main(int argc, char** argv) {
    MPI_Init(&argc, &argv);

    int rank, size;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    std::string input_path  = "images/input.png";
    std::string output_path = "results/output_mpi.png";
    std::string kernel_name = "blur_3x3";
    int iterations = 1;

    if (argc >= 2) input_path  = argv[1];
    if (argc >= 3) output_path = argv[2];
    if (argc >= 4) kernel_name = argv[3];
    if (argc >= 5) iterations  = std::stoi(argv[4]);

    if (rank == 0) {
        std::cout << "=== MPI Filter ===" << std::endl;
        std::cout << "Processes:  " << size << std::endl;
        std::cout << "Input:      " << input_path << std::endl;
        std::cout << "Output:     " << output_path << std::endl;
        std::cout << "Kernel:     " << kernel_name << std::endl;
        std::cout << "Iterations: " << iterations << std::endl;
        std::cout << std::endl;
    }

    Image full_image;
    int width = 0, height = 0, channels = 0;

    if (rank == 0) {
        if (!full_image.load(input_path)) {
            std::cerr << "Failed to load input image!" << std::endl;
            MPI_Abort(MPI_COMM_WORLD, 1);
        }
        width    = full_image.width;
        height   = full_image.height;
        channels = full_image.channels;
    }

    MPI_Bcast(&width,    1, MPI_INT, 0, MPI_COMM_WORLD);
    MPI_Bcast(&height,   1, MPI_INT, 0, MPI_COMM_WORLD);
    MPI_Bcast(&channels, 1, MPI_INT, 0, MPI_COMM_WORLD);

    Kernel kernel = get_kernel_by_name(kernel_name);
    ProcessDistribution d = compute_distribution(rank, size, height, kernel.size);

    std::vector<int> sendcounts(size);
    std::vector<int> displacements(size);

    for (int r = 0; r < size; r++) {
        ProcessDistribution rd = compute_distribution(r, size, height, kernel.size);
        int send_rows = rd.my_num_rows + rd.halo_top + rd.halo_bottom;
        sendcounts[r] = send_rows * width * channels;
        int start_row_with_halo = rd.my_start_row - rd.halo_top;
        displacements[r] = start_row_with_halo * width * channels;
    }

    Image local_input(width, d.local_height, channels);

    MPI_Scatterv(
        rank == 0 ? full_image.data.data() : nullptr,
        sendcounts.data(),
        displacements.data(),
        MPI_UNSIGNED_CHAR,
        local_input.data.data(),
        sendcounts[rank],
        MPI_UNSIGNED_CHAR,
        0,
        MPI_COMM_WORLD
    );

    Image local_output(width, d.local_height, channels);
    int half = kernel.size / 2;

    // barrier ensures all processes start timing simultaneously
    MPI_Barrier(MPI_COMM_WORLD);
    double t_start = MPI_Wtime();

    Image* current = &local_input;
    Image* next    = &local_output;

    for (int iter = 0; iter < iterations; iter++) {
        if (size > 1) {
            halo_exchange(*current, d, half);
        }

        apply_filter_mpi_local(*current, *next, kernel, d.halo_top, d.halo_bottom);

        std::swap(current, next);
    }

    MPI_Barrier(MPI_COMM_WORLD);
    double t_end = MPI_Wtime();
    double elapsed_ms = (t_end - t_start) * 1000.0;

    std::vector<int> recvcounts(size);
    std::vector<int> recv_displacements(size);
    for (int r = 0; r < size; r++) {
        ProcessDistribution rd = compute_distribution(r, size, height, kernel.size);
        recvcounts[r]         = rd.my_num_rows * width * channels;
        recv_displacements[r] = rd.my_start_row * width * channels;
    }

    Image full_output;
    if (rank == 0) {
        full_output = Image(width, height, channels);
    }

    // skip halo rows when gathering
    unsigned char* send_ptr = current->data.data() + (d.halo_top * width * channels);

    MPI_Gatherv(
        send_ptr,
        d.my_num_rows * width * channels,
        MPI_UNSIGNED_CHAR,
        rank == 0 ? full_output.data.data() : nullptr,
        recvcounts.data(),
        recv_displacements.data(),
        MPI_UNSIGNED_CHAR,
        0,
        MPI_COMM_WORLD
    );

    if (rank == 0) {
        std::cout << "=== Results ===" << std::endl;
        std::cout << "Total time:    " << std::fixed << std::setprecision(2)
                  << elapsed_ms << " ms" << std::endl;
        std::cout << "Per iteration: " << (elapsed_ms / iterations) << " ms" << std::endl;
        std::cout << std::endl;

        if (!full_output.save(output_path)) {
            std::cerr << "Failed to save output image!" << std::endl;
            MPI_Abort(MPI_COMM_WORLD, 1);
        }
        std::cout << "Success!" << std::endl;
    }

    MPI_Finalize();
    return 0;
}
