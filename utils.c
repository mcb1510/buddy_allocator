/* 
 * File: utils.c
 * Description: Implementation of Utility functions for memory management and bit manipulation
 * Author(s): Jim Buffenbarger - Miguel Carrasco
 * Date: 9/23/25 
 */

#include <stdlib.h>
#include <sys/mman.h>
#include "utils.h"

/*
 * Function: mmalloc
 * -----------------
 * Allocates a memory region of the given size
 * Parameters:
 *    size = total size of the memory region
 * Returns:
 *   Pointer to the allocated memory region
 */
void *mmalloc(size_t size) {
    void *p = mmap(0, size, // the OS chooses the address, number of bytes to map
                   PROT_READ | PROT_WRITE, // memory can be read and written
                   MAP_PRIVATE | MAP_ANONYMOUS, -1, 0); // not backed by any file
    if (p == MAP_FAILED) { // check for error
        return (void *)-1; // error code like in bm.c
    }
    return p; // return the allocated memory
}

/*
 * Function: mmfree
 * ----------------
 * Frees a memory region previously allocated with mmalloc
 * Parameters:
 *   p    = pointer to the memory region
 *   size = size of the memory region
 */
void mmfree(void * p, size_t size){
    munmap(p, size); // unmap the memory region
}

/*
 * Function: divup
 * ---------------
 * Divide n by d rounding up
 * Parameters:
 *   n = numerator
 *   d = denominator
 * Returns:
 *   Result of division rounded up
 */
size_t divup(size_t n, size_t d) {
    return (n + d - 1) / d; // for example divup(10, 3) = 4
}

/*
 * Function: bits2bytes
 * --------------------
 * Convert bits to bytes rounding up
 * Parameters:
 *   bits = number of bits
 * Returns:
 *   Number of bytes
 */
size_t bits2bytes(size_t bits) {
    return divup(bits, bitsperbyte); // for example bits2bytes(9) =2
}

/*
 * Function: e2size
 * ----------------
 * Convert exponent to size
 * Parameters:
 *   e = exponent
 * Returns:
 *   Size in bytes
 */
size_t e2size(int e) { 
    return (size_t)1 << e; // for example e2size(3) = 8
}

/*
 * Function: size2e
 * ----------------
 * Convert size to exponent rounding up
 * Parameters:
 *   size = size in bytes
 * Returns:
 *   Exponent
 */
int size2e(size_t size) {
    int e = 0; 
    size_t val = 1; // val = 2^0 
    while (val < size) {
        val <<= 1; // multiply val by 2
        e++; // increment exponent
    }
    return e; // for example size2e(8) = 3, size2e(9) = 4, size2e(3) = 2
}

/*
 * Function: bitset
 * ----------------
 * Sets bit at position "bit" in the byte pointed to by p
 * Parameters:
 *   p   = pointer to the byte
 *   bit = bit position to set (0-7)
 */
void bitset(void *p, int bit){ 
    ((unsigned char *)p)[0] |= (1 << bit); // set the bit using bitwise OR
}

/*
 * Function: bitclr
 * ----------------
 * Clears bit at position "bit" in the byte pointed to by p
 * Parameters:
 *   p   = pointer to the byte
 *   bit = bit position to clear (0-7)
 */
void bitclr(void *p, int bit){
    ((unsigned char *)p)[0] &= ~(1 << bit); // clear the bit using bitwise AND with NOT
}

/*
 * Function: bitinv
 * ----------------
 * Inverts bit at position "bit" in the byte pointed to by p
 * Parameters:
 *   p   = pointer to the byte
 *   bit = bit position to invert (0-7)
 */
void bitinv(void *p, int bit){
    ((unsigned char *)p)[0] ^= (1 << bit); // invert the bit using bitwise XOR
}

/*
 * Function: bittst
 * ----------------
 * Tests bit at position "bit" in the byte pointed to by p
 * Parameters:
 *   p   = pointer to the byte
 *   bit = bit position to test (0-7)
 * Returns:
 *   Nonzero if bit is set, 0 if cleared
 */
int bittst(void *p, int bit){
    return (((unsigned char *)p)[0] >> bit) & 1; // return the bit value (0 or 1)
}