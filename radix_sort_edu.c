// gcc -Wall -O2 radix_sort_edu.c && time ./a.out
// MIT Licence.
// Written by Marcell Gal for educational purposes.
// Sorting basic concept
// bubble_sort: n^2, merge_sort: n*log(n), radix_sort: n (Sort 65536 items in appr. 2 msec on 1 core - no parallelism)
// Factorial is first exercise to show iteration and recursion.

#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <inttypes.h>

#define PRINTDEBUG 1
//#define ARRLEN 100
#define LEN_DEFAULT 100

#define RADIX_IDX_SHIFT 8
#define RADIX_IDX_NUM (1 << RADIX_IDX_SHIFT)
#define RADIX_IDX_MASK (RADIX_IDX_NUM-1)
int globcount; // = 0

// typedef uint8_t radix_idx_t;
typedef uint16_t radix_idx_t;
// uint32_t more natural for radix sort
typedef int radix_element_t; // int more natural for comparative sort
#define RADIX_ELEMENT_BITS 32

int globcount; // = 0
void fill_rand( int *arr, int len )
{
    int n = 0;
    while( n < len){
        arr[ n ] = rand() % 10000;
        n++;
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

// number of decreasing (errors, when non-monotonously increasing)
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
int factorial(int N)
{
    int n;
    int prod = n = 1;
    while( n <= N){
        prod *= n;
        printf( "%d: %d ", n, prod );
        n++;
    }
    return prod;
}

int factorial_recursive(int N)
{
    int n;
    int prod = n = 1;
    if( N > 1){
        prod = factorial_recursive( N - 1) * N;
    }
    return prod;
}

void bubble_sort( int *arr, int len )
{
    int n, c;
    for( n=0; n<len-1; n++){
        for( c=n+1; c<len; c++){
            globcount++;
            int a=arr[n];
            int b=arr[c];
            if( a > b){ // SWAP
                arr[c] = a;
                arr[n] = b;
            }
        }
    }
}

// b < c assumed b and c index are inclusive
// c - b + 1 < ARRLEN assumed
void merge_sort( int *arr, int b, int c )
{
    int x, y;

    if( c == b){
        return;
    }
    int RES[c - b +1 ];
#if 0
    if( c == b+1 ){
        x=arr[b];
        y=arr[c];
        if( x > y ){ // SWAP
            arr[c] = x;
            arr[b] = y;
        }
        return;
    }
#endif
    // 2 halves and merge
    int mid = (b+c)/2;  // round down
    merge_sort(arr, b, mid);
    merge_sort(arr, mid + 1, c); // BOTH halves are now sorted
    // merge them to RES
    x = b;
    y = mid + 1;
    int u = 0;
    while( (x <= mid) && ( y <= c) ){ // neither is consumed
        globcount++;
        int g = arr[x];
        int h = arr[y];
        if( g <= h ){
            RES[u++] = g;
            x++;
        } else {
            RES[u++] = h;
            y++;
        }
    }
    // copy the rest
    while(x <= mid){
        RES[u++] = arr[x++];
    }
    while(y <= c){
        RES[u++] = arr[y++];
    }
    x = 0;
    for( u = b; u <= c ; u++){ // copy back
        arr[u] = RES[x++];
    }
}

// radix_idx_t might limit len to max 65536 or 256 elements
// 0 index is NOT used, we store that in local variable
void radix_sort( radix_element_t *arr, int len )
{
    radix_element_t tmparr[len];
    radix_idx_t idxarr[len];
    radix_idx_t bins[RADIX_IDX_NUM];

    int n, c;
    int prediv = 0; // start at LSD
    for( prediv=0; prediv < RADIX_ELEMENT_BITS; prediv += RADIX_IDX_SHIFT){
        c = RADIX_IDX_NUM;
        while(c){ // init bins:
            c--;
            bins[c]=0; // invalid IDX
        }
        c=len;
        radix_idx_t i = 0;
        while(c){ // linked list in the relevant bins[i]
            c--;
            radix_element_t val = arr[c];
            val >>= prediv;
            i = val & RADIX_IDX_MASK;
            idxarr[c] = bins[i]; // might be 0
            if( c ) bins[i] = c; // startidx = 0; special below
        }
        globcount += len;
        // NOTE: c == 0 is special, not stored to bins[i] but still in i variable
        n = 0;
        for( c=0; c<RADIX_IDX_NUM; c++){ // retreive from bins:
            // traverse linked list from bin[c]
            radix_idx_t startidx; //
            if( (startidx = bins[c]) || (c == i) ){ // need to traverse arr from startidx as suggested by bin[c]
                if(c == i) startidx = 0;
                tmparr[n++] = arr[startidx];
                while( (startidx = idxarr[startidx]) ){
                    tmparr[n++] = arr[startidx];
                }
            }
        }
        // TODO: WHAT if n != len ??
#ifdef PRINTDEBUG
        if(n != len){
                fprintf( stderr, "\nERROR during retreive: %d != %d\n", n, len );
        }
#endif
        for( c=0; c<len; c++){ // copy back from tmparr
            arr[c] = tmparr[c];
        }
    }
}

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
    fill_rand(array, len);
#ifdef PRINTDEBUG
    print_arr(array, len);
    printf( "\nsorted:\n" );
#endif
    // bubble_sort( array, len );
    //merge_sort( array, 0, len -1);
    while( manytimes > 0 ){ // time with 1 and 101 times and see the differencec to isolate setup and rand() cycles
        manytimes--;
        radix_sort( array, len );
    }
#ifdef PRINTDEBUG
    int err = print_arr_verify(array, len);
    printf( "\nERR=%d globcount:%d\n", err, globcount );
    // int F = 12; printf( "%d %d\n", factorial(F), factorial_recursive(F) );
#endif
return 0;
}
