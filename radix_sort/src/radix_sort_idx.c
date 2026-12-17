#include "radix_sort_idx.h"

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