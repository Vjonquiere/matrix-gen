#ifndef VISUALIZE_H
#define VISUALIZE_H

#include <mpi.h>
#include "struct.h"

void dump_svg(Block* local_blocks, int local_blocks_count, int num_blocks_row, int num_blocks_col, MPI_Comm comm);

#endif
