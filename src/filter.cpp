#include "filter.h"
#include <omp.h>
#include <algorithm>

void apply_filter_serial(const Image& input, Image& output, const Kernel& kernel) {
    const int W = input.width;
    const int H = input.height;
    const int C = input.channels;
    const int K = kernel.size;
    const int half = K / 2;

    for (int y = 0; y < H; y++) {
        for (int x = 0; x < W; x++) {
            for (int c = 0; c < C; c++) {
                float sum = 0.0f;

                for (int ky = -half; ky <= half; ky++) {
                    for (int kx = -half; kx <= half; kx++) {
                        int sx = x + kx;
                        int sy = y + ky;

                        if (sx < 0) sx = 0;
                        if (sx >= W) sx = W - 1;
                        if (sy < 0) sy = 0;
                        if (sy >= H) sy = H - 1;

                        float weight = kernel.weights[(ky + half) * K + (kx + half)];
                        sum += input.at(sx, sy, c) * weight;
                    }
                }

                sum /= kernel.divisor;

                int value = static_cast<int>(sum);
                if (value < 0) value = 0;
                if (value > 255) value = 255;

                output.at(x, y, c) = static_cast<unsigned char>(value);
            }
        }
    }
}

void apply_filter_openmp(const Image& input, Image& output, const Kernel& kernel,
                          int num_threads) {
    const int W = input.width;
    const int H = input.height;
    const int C = input.channels;
    const int K = kernel.size;
    const int half = K / 2;

    if (num_threads > 0) {
        omp_set_num_threads(num_threads);
    }

#pragma omp parallel for collapse(2) schedule(static)
    for (int y = 0; y < H; y++) {
        for (int x = 0; x < W; x++) {
            for (int c = 0; c < C; c++) {
                float sum = 0.0f;

                for (int ky = -half; ky <= half; ky++) {
                    for (int kx = -half; kx <= half; kx++) {
                        int sx = x + kx;
                        int sy = y + ky;

                        if (sx < 0) sx = 0;
                        if (sx >= W) sx = W - 1;
                        if (sy < 0) sy = 0;
                        if (sy >= H) sy = H - 1;

                        float weight = kernel.weights[(ky + half) * K + (kx + half)];
                        sum += input.at(sx, sy, c) * weight;
                    }
                }

                sum /= kernel.divisor;

                int value = static_cast<int>(sum);
                if (value < 0) value = 0;
                if (value > 255) value = 255;

                output.at(x, y, c) = static_cast<unsigned char>(value);
            }
        }
    }
}

void apply_filter_mpi_local(const Image& local_input, Image& local_output,
                             const Kernel& kernel,
                             int halo_top, int halo_bottom) {
    const int W = local_input.width;
    const int H = local_input.height;
    const int C = local_input.channels;
    const int K = kernel.size;
    const int half = K / 2;

    const int y_start = halo_top;
    const int y_end   = H - halo_bottom;

    for (int y = y_start; y < y_end; y++) {
        for (int x = 0; x < W; x++) {
            for (int c = 0; c < C; c++) {
                float sum = 0.0f;

                for (int ky = -half; ky <= half; ky++) {
                    for (int kx = -half; kx <= half; kx++) {
                        int sx = x + kx;
                        int sy = y + ky;

                        if (sx < 0) sx = 0;
                        if (sx >= W) sx = W - 1;
                        if (sy < 0) sy = 0;
                        if (sy >= H) sy = H - 1;

                        float weight = kernel.weights[(ky + half) * K + (kx + half)];
                        sum += local_input.at(sx, sy, c) * weight;
                    }
                }

                sum /= kernel.divisor;

                int value = static_cast<int>(sum);
                if (value < 0) value = 0;
                if (value > 255) value = 255;

                local_output.at(x, y, c) = static_cast<unsigned char>(value);
            }
        }
    }
}
