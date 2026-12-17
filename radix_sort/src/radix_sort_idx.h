#ifndef RADIX_SORT_IDX_H
#define RADIX_SORT_IDX_H

#include <stdint.h>

// Radix sort configuration
#define RADIX_IDX_SHIFT 8
#define RADIX_IDX_NUM   (1 << RADIX_IDX_SHIFT)
#define RADIX_IDX_MASK  (RADIX_IDX_NUM - 1)

#if (RADIX_IDX_SHIFT > 8)
    typedef uint16_t radix_LSD_t; // max 16 bits for now
#else
    typedef uint8_t radix_LSD_t;
#endif

// Index type
typedef uint16_t radix_idx_t;

// Element type
typedef int radix_element_t;

#define RADIX_ELEMENT_BITS 32

radix_LSD_t get_partial_value( radix_element_t *arr, radix_idx_t *indirect_idxarr, int offset, uint8_t subindex );

// Sort array using LSD Radix Sort
void radix_sort_idx( radix_element_t *arr, radix_idx_t *indirect_idxarr, int len );

#endif // RADIX_SORT_IDX_H
