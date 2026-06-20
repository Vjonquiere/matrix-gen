#include <mpi.h>
#include <stdio.h>
#include <stdlib.h>
#include "struct.h"
#include "visualize.h"
#include <starsh.h>
#include <starsh-electrodynamics.h>

#define MATRIX_ROWS 15000
#define MATRIX_COLS 15000
#define BLOCK_ROWS 256
#define BLOCK_COLS 256

int main(int argc, char** argv) {
    MPI_Init(&argc, &argv);

    if (starsh_init() != 0) {
        MPI_Finalize();
        return 1;
    }

    int nproc;
    MPI_Comm_size(MPI_COMM_WORLD, &nproc);

    int rank;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);

    int num_blocks_row = MATRIX_ROWS / BLOCK_ROWS;
    int num_blocks_col = MATRIX_COLS / BLOCK_COLS;
    
    STARSH_eddata *starsh_data;
    STARSH_kernel *starsh_kernel;
    int ndim = 2;
    double wave_k = 2.5;
    double diag_val = MATRIX_COLS / 500.0;
    
    starsh_eddata_generate(&starsh_data, MATRIX_COLS, ndim, wave_k, diag_val, STARSH_PARTICLES_UNIFORM);
    starsh_eddata_get_kernel(&starsh_kernel, starsh_data, STARSH_ELECTRODYNAMICS_SIN);

    int local_blocks_count = 0;
    for (int i = 0; i < num_blocks_row; i++) {
        for (int j = 0; j < num_blocks_col; j++) {
            int block_id = i * num_blocks_col + j;
            if (block_id % nproc == rank) {
                local_blocks_count++;
            }
        }
    }

    Block* local_blocks = (Block*)malloc(local_blocks_count * sizeof(Block));
    if (local_blocks == NULL && local_blocks_count > 0) {
        fprintf(stderr, "Rank %d: failed to allocate memory for blocks.\n", rank);
        MPI_Abort(MPI_COMM_WORLD, 1);
    }

    int count = 0;
    for (int i = 0; i < num_blocks_row; i++) {
        for (int j = 0; j < num_blocks_col; j++) {
            int block_id = i * num_blocks_col + j;
            
            if (block_id % nproc == rank) {
                local_blocks[count].row = i;
                local_blocks[count].col = j;
                local_blocks[count].nrow = BLOCK_ROWS;
                local_blocks[count].ncol = BLOCK_COLS;
                
                local_blocks[count].data = malloc(BLOCK_ROWS * BLOCK_COLS * 2 * sizeof(double));
                
                if (local_blocks[count].data == NULL) {
                    fprintf(stderr, "Rank %d: failed to allocate memory for block data.\n", rank);
                    MPI_Abort(MPI_COMM_WORLD, 1);
                }

                double* data = (double*)local_blocks[count].data;

                // STARS-H KERNEL
                STARSH_int irow[BLOCK_ROWS];
                STARSH_int icol[BLOCK_COLS];
                for (int r = 0; r < BLOCK_ROWS; r++) {
                    irow[r] = i * BLOCK_ROWS + r;
                }
                for (int c = 0; c < BLOCK_COLS; c++) {
                    icol[c] = j * BLOCK_COLS + c;
                }

                starsh_kernel(BLOCK_ROWS, BLOCK_COLS, irow, icol, starsh_data, starsh_data, local_blocks[count].data, BLOCK_ROWS);
                
                printf("Rank %d initialized block at grid (%d, %d)\n", rank, i, j);
                count++;
            }
        }
    }

    dump_svg(local_blocks, local_blocks_count, num_blocks_row, num_blocks_col, MPI_COMM_WORLD);

    for (int i = 0; i < local_blocks_count; i++) {
        free(local_blocks[i].data);
    }
    free(local_blocks);

    starsh_eddata_free(starsh_data);

    MPI_Finalize();
    return 0;
}
