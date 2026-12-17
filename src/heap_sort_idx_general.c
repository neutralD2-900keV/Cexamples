//gcc -Wall -O2 heap_sort_idx_general.c -o heap_sort_idx_general && time ./heap_sort_idx_general

#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <inttypes.h>
#include <string.h>
#include <time.h>

#define PRINTDEBUG 1
#define LEN_DEFAULT 100

int globcount;

typedef uint16_t radix_idx_t;

/** initialize indirect_idxarr[] to 0 .. len-1 */
void fill_indirect_idxarr( radix_idx_t *indirect_idxarr, int len )
{
    radix_idx_t c;
    for( c = 0; c < len; c++){
        indirect_idxarr[c] = c;
    }
};

void print_string_arr(char **arr, int len)
{
    int n = 0;

    while (n < len) {
        printf("%s ", arr[n]);
        n++;
    }
}

void print_string_arr_idx(
    char **arr,
    radix_idx_t *idx,
    int len
)
{
    int n = 0;

    while (n < len) {
        printf("%s\n", arr[idx[n]]);
        n++;
    }
}

// number of decreasing (errors, when non-monotonously increasing)
// elements are in arr[ indirect_idxarr[ n ] ]
int print_string_arr_verify_indirect_idx(
    char **arr,
    radix_idx_t *indirect_idxarr,
    int len
)
{
    int n;
    int err = 0;

    for (n = 0; n < len; n++) {

        char *val = arr[indirect_idxarr[n]];

        printf("%s ", val);

        if (n > 0) {
            char *prev = arr[indirect_idxarr[n - 1]];

            if (strcmp(prev, val) > 0) {
                err++;
            }
        }
    }

    printf("\n");

    return err;
}


int fill_random_string(
    char **arr,
    int len,
    int min_len,
    int max_len
)
{
    const char charset[] = "abcdefghijklmnopqrstuvwxyz";

    for (int i = 0; i < len; i++) {

        // Random string length
        int str_len = min_len +
                      rand() % (max_len - min_len + 1);

        // Allocate memory
        arr[i] = malloc(str_len + 1);

        if (arr[i] == NULL) {

            // Free previously allocated strings
            for (int j = 0; j < i; j++) {
                free(arr[j]);
                arr[j] = NULL;
            }

            return -1;
        }

        // Generate random characters
        for (int j = 0; j < str_len; j++) {
            arr[i][j] = charset[rand() % 26];
        }

        arr[i][str_len] = '\0';
    }

    return 0;
}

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

    radix_idx_t indirect_idxarr[len];
    fill_indirect_idxarr( indirect_idxarr, len ); // before radix_sort_idx()

    //general heapsort string test
    srand(time(NULL));

    char **str_arr = calloc(len, sizeof(char *));

    if (str_arr == NULL) {
        printf("Memory allocation error!\n");
        return 1;
    }

    if (fill_random_string(str_arr, len, 5, 15) != 0) {
        printf("String generation error!\n");
        free(str_arr);
        return 1;
    }

#ifdef PRINTDEBUG
    printf("Original array:\n");
    print_string_arr(str_arr, len);
    printf( "\nsorted:\n" );
#endif

    while( manytimes > 0 ){ // time with 1 and 101 times and see the differencec to isolate setup and rand() cycles
        manytimes--;
        fill_indirect_idxarr( indirect_idxarr, len );
        heapSort_idx_general(str_arr, indirect_idxarr, len, sizeof(char*), compare_string);
    }

#ifdef PRINTDEBUG
    int err = print_string_arr_verify_indirect_idx(str_arr, indirect_idxarr, len);
    printf( "\nERR=%d globcount:%d\n", err, globcount );
#endif
    
    //general heapsort string test free memory
    for (int i = 0; i < len; i++)
        free(str_arr[i]);

    free(str_arr);

    return 0;
}
