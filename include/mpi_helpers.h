#ifndef MPI_HELPERS_H
#define MPI_HELPERS_H

#include <mpi.h>
#include "image.h"

struct ProcessDistribution {
    int rank;
    int size;
    int my_start_row;
    int my_num_rows;
    int halo_top;
    int halo_bottom;
    int local_height;
};

inline ProcessDistribution compute_distribution(int rank, int size,
                                                 int total_height, int kernel_size) {
    ProcessDistribution d;
    d.rank = rank;
    d.size = size;

    int base = total_height / size;
    int rest = total_height % size;

    if (rank < rest) {
        d.my_num_rows  = base + 1;
        d.my_start_row = rank * (base + 1);
    } else {
        d.my_num_rows  = base;
        d.my_start_row = rest * (base + 1) + (rank - rest) * base;
    }

    int half = kernel_size / 2;
    d.halo_top    = (rank == 0)          ? 0 : half;
    d.halo_bottom = (rank == size - 1)   ? 0 : half;
    d.local_height = d.my_num_rows + d.halo_top + d.halo_bottom;

    return d;
}

inline void halo_exchange(Image& buffer, const ProcessDistribution& d, int half) {
    const int W = buffer.width;
    const int C = buffer.channels;
    const int row_bytes  = W * C;
    const int halo_bytes = half * row_bytes;

    const int TAG_UP   = 100;
    const int TAG_DOWN = 200;

    int neighbor_up   = (d.rank == 0)          ? MPI_PROC_NULL : d.rank - 1;
    int neighbor_down = (d.rank == d.size - 1) ? MPI_PROC_NULL : d.rank + 1;

    unsigned char* send_to_up   = buffer.data.data() + d.halo_top * row_bytes;
    unsigned char* recv_from_up = buffer.data.data();

    MPI_Sendrecv(
        send_to_up,   halo_bytes, MPI_UNSIGNED_CHAR, neighbor_up, TAG_UP,
        recv_from_up, halo_bytes, MPI_UNSIGNED_CHAR, neighbor_up, TAG_DOWN,
        MPI_COMM_WORLD, MPI_STATUS_IGNORE
    );

    unsigned char* send_to_down   = buffer.data.data() +
                                     (d.halo_top + d.my_num_rows - half) * row_bytes;
    unsigned char* recv_from_down = buffer.data.data() +
                                     (d.halo_top + d.my_num_rows) * row_bytes;

    MPI_Sendrecv(
        send_to_down,   halo_bytes, MPI_UNSIGNED_CHAR, neighbor_down, TAG_DOWN,
        recv_from_down, halo_bytes, MPI_UNSIGNED_CHAR, neighbor_down, TAG_UP,
        MPI_COMM_WORLD, MPI_STATUS_IGNORE
    );
}

#endif // MPI_HELPERS_H
