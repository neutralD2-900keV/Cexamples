
#ifndef RADIX_SORT_H
#define RADIX_SORT_H

#include <stdint.h>

// Radix sort configuration
#define RADIX_IDX_SHIFT 8
#define RADIX_IDX_NUM   (1 << RADIX_IDX_SHIFT)
#define RADIX_IDX_MASK  (RADIX_IDX_NUM - 1)

// Index type
typedef uint16_t radix_idx_t;

// Element type
typedef int radix_element_t;

#define RADIX_ELEMENT_BITS 32

// Sort array using LSD Radix Sort
void radix_sort(radix_element_t *arr, int len);

#endif // RADIX_SORT_H
