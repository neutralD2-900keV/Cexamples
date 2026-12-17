
#ifndef HEAP_SORT_IDX_GENERAL_H
#define HEAP_SORT_IDX_GENERAL_H

#include <stdint.h>
#include <stddef.h>

/* Indirect index type */
typedef uint16_t indirect_idx_t;

/* Generic comparison function */
typedef int (*compare_fn)(const void *, const void *);

/* Initialize indirect_idxarr[] to 0 .. len-1 */
void fill_indirect_idxarr(
    indirect_idx_t *indirect_idxarr,
    int len
);

/* Compare two integers */
int compare_int(
    const void *a,
    const void *b
);

/* Compare two strings */
int compare_string(
    const void *a,
    const void *b
);

/* Restore heap property */
void heapify_idx_general(
    void *arr,
    indirect_idx_t *indirect_idxarr,
    int n,
    int i,
    size_t element_size,
    compare_fn compare
);

/* Generic indirect Heap Sort */
void heapSort_idx_general(
    void *arr,
    indirect_idx_t *indirect_idxarr,
    int n,
    size_t element_size,
    compare_fn compare
);

#endif /* HEAP_SORT_IDX_GENERAL_H */
