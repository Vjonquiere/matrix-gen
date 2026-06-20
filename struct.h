#ifndef STRUCT_H
#define STRUCT_H

typedef struct block{
    
    int nrow;
    int ncol;

    void* data;

    int col;
    int row;
    
} Block;

#endif

