//gcc -Wall -O2 heap_sort_idx_general_test.c -o heap_sort_idx_general_test && time ./heap_sort_idx_general_test
#include "heap_sort_idx_general.h"

#include <stdio.h>
#include <stdlib.h>
#include <inttypes.h>
#include <string.h>
#include <time.h>

#define PRINTDEBUG 1
#define LEN_DEFAULT 100

int globcount;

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
    indirect_idx_t *idx,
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
    indirect_idx_t *indirect_idxarr,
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

    indirect_idx_t indirect_idxarr[len];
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

    printf("len=%d manytimes=%d\n", len, manytimes );

#ifdef PRINTDEBUG
    printf("original:\n");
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
