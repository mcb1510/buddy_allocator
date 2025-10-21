/* 
 * File: utils.h
 * Description: Utility functions for memory management and bit manipulation
 * Author(s): Jim Buffenbarger
 * Date: 9/23/25 
 */

#ifndef UTILS_H
#define UTILS_H

#include <stdio.h>

// Number of bits per byte
static const int bitsperbyte=8;

// Memory management functions

// Allocate memory
extern void *mmalloc(size_t size);
// Free memory
extern void mmfree(void *p, size_t size);

// Utility functions

// Divide n by d rounding up
extern size_t divup(size_t n, size_t d);
// Convert bits to bytes rounding up
extern size_t bits2bytes(size_t bits);
// Convert exponent to size
extern size_t e2size(int e);
// Convert size to exponent
extern int size2e(size_t size);
// Bit manipulation functions
// Set bit
extern void bitset(void *p, int bit);
// Clear bit
extern void bitclr(void *p, int bit);
// Invert bit
extern void bitinv(void *p, int bit);
// Test bit
extern int  bittst(void *p, int bit);

#endif
