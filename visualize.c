#include "visualize.h"
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include <cblas.h>

void dump_svg(Block* local_blocks, int local_blocks_count, int num_blocks_row, int num_blocks_col, MPI_Comm comm) {
    int rank, nproc;
    MPI_Comm_rank(comm, &rank);
    MPI_Comm_size(comm, &nproc);

    int total_blocks = num_blocks_row * num_blocks_col;
    double* local_norms = (double*)calloc(total_blocks, sizeof(double));

    for (int i = 0; i < local_blocks_count; i++) {
        Block b = local_blocks[i];
        int block_id = b.row * num_blocks_col + b.col;
        double* data = (double*)b.data;
        int size = b.nrow * b.ncol;
        
        local_norms[block_id] = cblas_dznrm2(size, data, 1);
    }

    // Rank 0 collects all the norms
    double* global_norms = NULL;
    if (rank == 0) {
        global_norms = (double*)malloc(total_blocks * sizeof(double));
    }

    // MPI_SUM works because each block's norm is only non-zero on the rank that owns it
    MPI_Reduce(local_norms, global_norms, total_blocks, MPI_DOUBLE, MPI_SUM, 0, comm);

    // Rank 0 dumps the norms to text and runs Python script
    if (rank == 0) {
        FILE* f = fopen("matrix_norms.txt", "w");
        if (f) {
            for (int r = 0; r < num_blocks_row; r++) {
                for (int c = 0; c < num_blocks_col; c++) {
                    double norm = global_norms[r * num_blocks_col + c];
                    fprintf(f, "%f ", norm);
                }
                fprintf(f, "\n");
            }
            fclose(f);
            printf("Rank 0: Successfully dumped matrix_norms.txt\n");
        } else {
            fprintf(stderr, "Failed to open matrix_norms.txt for writing.\n");
        }

        free(global_norms);
    }

    free(local_norms);
}
