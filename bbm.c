/* 
 * File: bbm.c
 * Description: Implementation of uddy bitmap interface for buddy system allocator
 *
 * Author(s): Jim Buffenbarger
 * Date: 9/23/25
 */

#include "bbm.h"
#include "bm.h"
#include "utils.h"


/*
 * Function: mapsize
 * -----------------
 * Calculates the number of buddy entries required to cover
 * a memory region
 * Parameters:
 *    size = total size of the memory region
 *    e = exponent for block size
 * Returns:
 *   Number of buddy entries
 */
static size_t mapsize(size_t size, int e) {
  size_t blocksize=e2size(e);
  size_t blocks=divup(size,blocksize);
  size_t buddies=divup(blocks,2);
  return buddies;
}

/*
 * Function: bitaddr
 * -----------------
 * Compute the bitmap index for a block at address mem
 * Parameters:
 *   base = base address of memory region
 *   mem  = address of the block
 *   e    = block size exponent
 * Returns:
 *   Index into buddy bitmap
 */
static size_t bitaddr(void *base, void *mem, int e) {
  size_t addr=baddrclr(base,mem,e)-base;
  size_t blocksize=e2size(e);
  return addr / blocksize / 2;
}

/*
 * Function: bbmcreate
 * -------------------
 * Create a buddy bitmap for a memory region
 * Parameters:
 *   size = total size of the memory region
 *   e    = block size exponent
 * Returns:
 *   A new buddy bitmap handle
 */
extern BBM bbmcreate(size_t size, int e) {
  return bmcreate(mapsize(size,e));
}

/*
 * Function: bbmdelete
 * -------------------
 * Free a buddy bitmap
 * Parameters:
 *   b = handle to buddy bitmap
 * Returns:
 *   Nothing
 */
extern void bbmdelete(BBM b) {
  bmdelete(b);
}

/*
 * Function: bbmset
 * ----------------
 * Mark a buddy entry as allocated
 * Parameters:
 *   b    = handle to buddy bitmap
 *   base = base address of memory region
 *   mem  = address of the block
 *   e    = block size exponent
 * Returns:
 *   Nothing
 */
extern void bbmset(BBM b, void *base, void *mem, int e) {
  bmset(b,bitaddr(base,mem,e));
}

/*
 * Function: bbmclr
 * ----------------
 * Mark a buddy entry as free
 * Parameters:
 *   b    = handle to buddy bitmap
 *   base = base address of memory region
 *   mem  = address of the block
 *   e    = block size exponent
 * Returns:
 *   Nothing
 */
extern void bbmclr(BBM b, void *base, void *mem, int e) {
  bmclr(b,bitaddr(base,mem,e));
}

/*
 * Function: bbmtst
 * ----------------
 * Test if a buddy entry is allocated.
 * Parameters:
 *   b    = handle to buddy bitmap
 *   base = base address of memory region
 *   mem  = address of the block
 *   e    = block size exponent
 * Returns:
 *   Nonzero if allocated, 0 if free.
 */
extern int bbmtst(BBM b, void *base, void *mem, int e) {
  return bmtst(b,bitaddr(base,mem,e));
}

/*
 * Function: bbmprt
 * ----------------
 * Print the buddy bitmap for debugging
 * Parameters:
 *   b = handle to buddy bitmap
 * Returns:
 *   Nothing
 */
extern void bbmprt(BBM b) { bmprt(b); }

/*
 * Function: baddrset
 * ------------------
 * Set the buddy bit in the address
 * Parameters:
 *   base = base address of memory region
 *   mem  = address of the block
 *   e    = block size exponent
 * Returns:
 *   Address with buddy bit set
 */
extern void *baddrset(void *base, void *mem, int e) {
  unsigned int mask=1<<e;
  return base+((mem-base)|mask);
}

/*
 * Function: baddrclr
 * ------------------
 * Clear the buddy bit in the address
 * Parameters:
 *   base = base address of memory region
 *   mem  = address of the block
 *   e    = block size exponent
 * Returns:
 *   Address with buddy bit cleared
 */
extern void *baddrclr(void *base, void *mem, int e) {
  unsigned int mask=~(1<<e);
  return base+((mem-base)&mask);
}

/*
 * Function: baddrinv
 * ------------------
 * Invert the buddy bit in the address
 * Parameters:
 *   base = base address of memory region
 *   mem  = address of the block
 *   e    = block size exponent
 * Returns:
 *   Address with buddy bit inverted
 */
extern void *baddrinv(void *base, void *mem, int e) {
  unsigned int mask=1<<e;
  return base+((mem-base)^mask);
}

/*
 * Function: baddrtst
 * ------------------
 * Test the buddy bit in the address
 * Parameters:
 *   base = base address of memory region
 *   mem  = address of the block
 *   e    = block size exponent
 * Returns:
 *   Nonzero if buddy bit is set, 0 if cleared
 */
extern int baddrtst(void *base, void *mem, int e) {
  unsigned int mask=1<<e;
  return (mem-base)&mask;
}
