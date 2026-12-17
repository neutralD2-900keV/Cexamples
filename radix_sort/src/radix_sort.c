#include "radix_sort.h"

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
        for( c=0; c<len; c++){ // copy back from tmparr
            arr[c] = tmparr[c];
        }
    }
}