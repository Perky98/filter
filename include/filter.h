#ifndef FILTER_H
#define FILTER_H

#include "image.h"
#include "kernels.h"

void apply_filter_serial(const Image& input, Image& output, const Kernel& kernel);

void apply_filter_openmp(const Image& input, Image& output, const Kernel& kernel,
                          int num_threads = 0);

void apply_filter_mpi_local(const Image& local_input, Image& local_output,
                             const Kernel& kernel,
                             int halo_top, int halo_bottom);

#endif // FILTER_H
