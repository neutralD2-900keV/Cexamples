#include "heap_sort_idx_general.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

/** initialize indirect_idxarr[] to 0 .. len-1 */
void fill_indirect_idxarr( indirect_idx_t* indirect_idxarr, int len )
{
    indirect_idx_t c;
    for( c = 0; c < len; c++){
        indirect_idxarr[c] = c;
    }
};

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
    indirect_idx_t *indirect_idxarr,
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
        indirect_idx_t t = indirect_idxarr[i];
        indirect_idxarr[i] = indirect_idxarr[largest];
        indirect_idxarr[largest] = t;

        heapify_idx_general(arr, indirect_idxarr, n, largest,
                    element_size, compare);
    }
}

void heapSort_idx_general(
    void *arr,
    indirect_idx_t *indirect_idxarr,
    int n,
    size_t element_size,
    compare_fn compare
)
{
    for (int i = n/2 - 1; i >= 0; i--)
        heapify_idx_general(arr, indirect_idxarr, n, i,
                    element_size, compare);

    for (int i = n - 1; i > 0; i--) {
        indirect_idx_t t = indirect_idxarr[0];
        indirect_idxarr[0] = indirect_idxarr[i];
        indirect_idxarr[i] = t;

        heapify_idx_general(arr, indirect_idxarr, i, 0,
                    element_size, compare);
    }
}
