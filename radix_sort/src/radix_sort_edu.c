// gcc -Wall -O2 radix_sort_edu.c && time ./a.out
// MIT Licence.
// Written by Marcell Gal for educational purposes.
// Sorting basic concept
// bubble_sort: n^2, merge_sort: n*log(n), radix_sort: n (Sort 65536 items in appr. 2 msec on 1 core - no parallelism)
// Factorial is first exercise to show iteration and recursion.
// TODO: radix_sort_idx() does not work with 65536, max: 65535

#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <inttypes.h>
#include <string.h>

#define PRINTDEBUG 1
//#define ARRLEN 100
#define LEN_DEFAULT 100

// practically 8 or 16 bits at a time:
#define RADIX_IDX_SHIFT 8
#define RADIX_IDX_NUM (1 << RADIX_IDX_SHIFT)
#define RADIX_IDX_MASK (RADIX_IDX_NUM-1)
#if (RADIX_IDX_SHIFT > 8)
    typedef uint16_t radix_LSD_t; // max 16 bits for now
#else
    typedef uint8_t radix_LSD_t;
#endif
int globcount; // = 0

// typedef uint8_t radix_idx_t;
typedef uint16_t radix_idx_t;
// uint32_t more natural for radix sort
typedef int radix_element_t; // int more natural for comparative sort
#define RADIX_ELEMENT_BITS 32

int globcount; // = 0
/** initialize indirect_idxarr[] to 0 .. len-1 */
void fill_indirect_idxarr( radix_idx_t *indirect_idxarr, int len )
{
    radix_idx_t c;
    for( c = 0; c < len; c++){
        indirect_idxarr[c] = c;
    }
};

void fill_rand( int *arr, int len )
{
    int n = 0;
    while( n < len){
        arr[ n ] = rand() % 100000;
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
            if( c ) // works either way, surprisingly faster with condition...
                bins[i] = c; // startidx = 0; special below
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

radix_LSD_t get_partial_value( radix_element_t *arr, radix_idx_t *indirect_idxarr, int offset, uint8_t subindex )
{
    radix_idx_t idx = indirect_idxarr[offset];
    radix_element_t fullval = arr[idx];
    return (fullval >> subindex) & RADIX_IDX_MASK; // for hash, we use [indexing] here...
}

// arr is immutable, index array useful to save space, and also cycles if content is 20 byte hash
// radix_idx_t might limit len to max 65536 or 256 elements
// 0 index is NOT used, we store that in local variable
// indirect_idxarr[n] is used to index/access arr[]
void radix_sort_idx( radix_element_t *arr, radix_idx_t *indirect_idxarr, int len )
{
    radix_idx_t tmparr[len];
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
            i = get_partial_value( arr, indirect_idxarr, c, prediv );
            idxarr[c] = bins[i]; // might be 0
            if( c ) bins[i] = c; // startidx = 0; special below
        }
        globcount += len;
        // NOTE: c == 0 is special, not stored to bins[i] but still in i variable
        n = 0;
        for( c=0; c<RADIX_IDX_NUM; c++){ // retreive from bins:
            // traverse linked list from bin[c]
            radix_idx_t startidx; //
            if( (c == i) || (startidx = bins[c]) ){ // need to traverse arr from startidx as suggested by bin[c]
                if(c == i) startidx = 0;
                tmparr[n++] = indirect_idxarr[ startidx ];
                while( (startidx = idxarr[startidx] ) ){ // for hash, we could count how many items in the list? Do we see if it is fully sorted by now? Often after 2..3 bytes instead of 20
                    tmparr[n++] = indirect_idxarr[ startidx ];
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
            indirect_idxarr[c] = tmparr[c];
        }
    }
}

// 0 based heap
void heapify(int arr[], int n, int i) {
    int largest = i, l = 2*i+1, r = 2*i+2;
    if (l < n && arr[l] > arr[largest]) largest = l;
    if (r < n && arr[r] > arr[largest]) largest = r;
    if (largest != i) {
        int t = arr[i]; arr[i] = arr[largest]; arr[largest] = t;
        heapify(arr, n, largest);
    }
}

void heapSort(int arr[], int n) {
    for (int i = n/2 - 1; i >= 0; i--) heapify(arr, n, i);
    for (int i = n - 1; i > 0; i--) {
        int t = arr[0]; arr[0] = arr[i]; arr[i] = t;
        heapify(arr, i, 0);
    }
}

int compare_idx(int arr[], radix_idx_t *indirect_idxarr, int a, int b)
{
    if (arr[indirect_idxarr[a]] > arr[indirect_idxarr[b]])
        return 1;

    if (arr[indirect_idxarr[a]] < arr[indirect_idxarr[b]])
        return -1;

    return 0;
}

// 0 based heap
// TODO: radix_element_t or some comparison based element and comparison function
void heapify_idx(int arr[], radix_idx_t *indirect_idxarr, int n, int i) {
    int largest = i, l = 2*i+1, r = 2*i+2;
    if (l < n && compare_idx(arr, indirect_idxarr, l, largest) > 0)
        largest = l;

    if (r < n && compare_idx(arr, indirect_idxarr, r, largest) > 0)
        largest = r;

    if (largest != i) {
        int t = indirect_idxarr[i]; indirect_idxarr[i] = indirect_idxarr[largest]; indirect_idxarr[largest] = t;
        heapify_idx(arr, indirect_idxarr, n, largest);
    }
}

void heapSort_idx(int arr[], radix_idx_t *indirect_idxarr, int n) {
    for (int i = n/2 - 1; i >= 0; i--) heapify_idx(arr, indirect_idxarr, n, i);
    for (int i = n - 1; i > 0; i--) {
        int t = indirect_idxarr[0]; indirect_idxarr[0] = indirect_idxarr[i]; indirect_idxarr[i] = t;
        heapify_idx(arr, indirect_idxarr, i, 0);
    }
}

//general heapsort
typedef int (*compare_fn)(const void *, const void *);

int compare_int(const void *a, const void *b)
{
    int x = *(const int *)a;
    int y = *(const int *)b;

    return (x > y) - (x < y);
}

int compare_string(const void *a, const void *b)
{
    const char *s1 = *(const char **)a;
    const char *s2 = *(const char **)b;

    return strcmp(s1, s2);
}

void heapify_idx_general(
    void *arr,
    radix_idx_t *indirect_idxarr,
    int n,
    int i,
    size_t element_size,
    compare_fn compare
)
{
    int largest = i;
    int l = 2*i + 1;
    int r = 2*i + 2;

    char *data = arr;

    if (l < n &&
        compare(
            data + indirect_idxarr[l] * element_size,
            data + indirect_idxarr[largest] * element_size
        ) > 0)
        largest = l;

    if (r < n &&
        compare(
            data + indirect_idxarr[r] * element_size,
            data + indirect_idxarr[largest] * element_size
        ) > 0)
        largest = r;

    if (largest != i) {
        radix_idx_t t = indirect_idxarr[i];
        indirect_idxarr[i] = indirect_idxarr[largest];
        indirect_idxarr[largest] = t;

        heapify_idx_general(arr, indirect_idxarr, n, largest,
                    element_size, compare);
    }
}

void heapSort_idx_general(
    void *arr,
    radix_idx_t *indirect_idxarr,
    int n,
    size_t element_size,
    compare_fn compare
)
{
    for (int i = n/2 - 1; i >= 0; i--)
        heapify_idx_general(arr, indirect_idxarr, n, i,
                    element_size, compare);

    for (int i = n - 1; i > 0; i--) {
        radix_idx_t t = indirect_idxarr[0];
        indirect_idxarr[0] = indirect_idxarr[i];
        indirect_idxarr[i] = t;

        heapify_idx_general(arr, indirect_idxarr, i, 0,
                    element_size, compare);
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
    radix_idx_t indirect_idxarr[len];
    fill_indirect_idxarr( indirect_idxarr, len ); // before radix_sort_idx()
    fill_rand(array, len);
#ifdef PRINTDEBUG
    print_arr(array, len);
    printf( "\nsorted:\n" );
#endif
    // bubble_sort( array, len );
    //merge_sort( array, 0, len -1);
    while( manytimes > 0 ){ // time with 1 and 101 times and see the differencec to isolate setup and rand() cycles
        manytimes--;
        fill_indirect_idxarr( indirect_idxarr, len );
        //heapSort_idx( array, indirect_idxarr, len );
        heapSort_idx_general(array, indirect_idxarr, len, sizeof(int), compare_int);
        // radix_sort_idx( array, indirect_idxarr, len ); // must use print_arr_verify_indirect_idx() with this!
        // radix_sort( array, len ); // must use print_arr_verify() with this!
    }
#ifdef PRINTDEBUG
    int err;
    // heapSort( array, len );
    // err = print_arr_verify(array, len);
    err = print_arr_verify_indirect_idx(array, indirect_idxarr, len);
    printf( "\nERR=%d globcount:%d\n", err, globcount );
    // int F = 12; printf( "%d %d\n", factorial(F), factorial_recursive(F) );
#endif
return 0;
}
