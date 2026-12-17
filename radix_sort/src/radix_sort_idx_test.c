#include "radix_sort_idx.h"
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

#define PRINTDEBUG 1
#define LEN_DEFAULT 100

int globcount;

void fill_rand( int *arr, int len )
{
    int n = 0;
    while( n < len){
        arr[ n ] = rand() % 100000;
        n++;
    }
};

void fill_indirect_idxarr( radix_idx_t *indirect_idxarr, int len )
{
    radix_idx_t c;
    for( c = 0; c < len; c++){
        indirect_idxarr[c] = c;
    }
};

void print_arr( int *arr, int len )
{
    int n = 0;
    while( n < len){
        printf( "%d ", arr[ n ] );
        n++;
    }
};

// return number of errors (at ANY decrease is considered error: should be non-monotonously increasing)
int print_arr_verify( int *arr, int len )
{
    int n = 0;
    int err = 0;
    int prev = -INT_MAX;
    while( n < len){
        int val = arr[ n ];
        printf( "%d ", val );
        if( prev > val ){
            err++;
        }
        prev = val;
        n++;
    }
    return err;
};

// number of decreasing (errors, when non-monotonously increasing)
// elements are in arr[ indirect_idxarr[ n ] ]
int print_arr_verify_indirect_idx( radix_element_t *arr, radix_idx_t *indirect_idxarr, int len )
{
    int n;
    int err = 0;
    int prev = -INT_MAX;
    for( n = 0; n < len; n++ ){
        int val = arr[ indirect_idxarr[ n ] ];
        printf( "%d ", val );
        if( prev > val ){
            err++;
        }
        prev = val;
    }
    return err;
};

int main(int argc, char **argv)
{
    int len = LEN_DEFAULT;
    int manytimes = 1;
    if( argc > 1){
        len = atoi( argv[1] );
        if( !len ) len = LEN_DEFAULT;
    }
    if( argc > 2){
        manytimes = atoi( argv[2] );
        if( !manytimes ) manytimes = 1;
    }

    radix_element_t array[len];
    radix_idx_t indirect_idxarr[len];
    fill_indirect_idxarr( indirect_idxarr, len ); // before radix_sort_idx()    
    fill_rand(array, len);

#ifdef PRINTDEBUG
    printf( "\noriginal:\n" );
    print_arr(array, len);
    printf( "\nsorted:\n" );
#endif

    while( manytimes > 0 ){ // time with 1 and 101 times and see the differencec to isolate setup and rand() cycles
        manytimes--;
        fill_indirect_idxarr( indirect_idxarr, len );
        radix_sort_idx( array, indirect_idxarr, len ); // must use print_arr_verify_indirect_idx() with this!
    }

#ifdef PRINTDEBUG
    int err;
    err = print_arr_verify_indirect_idx(array, indirect_idxarr, len);
    printf( "\nERR=%d globcount:%d\n", err, globcount );
#endif

    return 0;
}
