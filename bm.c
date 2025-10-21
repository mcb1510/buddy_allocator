/* 
 * File: bm.c
 * Description: Implementation of A general-purpose bitmap
 * 
 * 
 * Author(s): Jim Buffenbarger
 * Date: 9/23/25
 */

#include <stdlib.h>
#include <string.h>
#include "bm.h"
#include "utils.h"


/*
 * Function: bmbits
 * ----------------
 * It returns the total number of bits stored in the bitmap
 * Parameters:
 *   b = handle to the bitmap
 * Returns:
 *   Number of bits the bitmap can hold
 */
static size_t bmbits(BM b) { size_t *bits=b; return *--bits; }

/*
 * Function: bmbytes
 * -----------------
 * Returns the total number of bytes used to store the bitmap data
 * Parameters:
 *   b = handle to the bitmap
 * Returns:
 *   Number of bytes allocated for the bitmap data
 */
static size_t bmbytes(BM b) { return bits2bytes(bmbits(b)); }

/*
 * Function: ok
 * ------------
 * Checks if a given bit index is valid for this bitmap
 * If the index is out of range, prints an error and exits
 * Parameters:
 *   b = handle to the bitmap
 *   i = index of the bit to check
 * Returns:
 *   Nothing
 */
static void ok(BM b, size_t i) {
  if (i<bmbits(b))
    return;
  fprintf(stderr,"bitmap index out of range\n");
  exit(1);
}         

/*
 * Function: bmcreate
 * ------------------
 * Creates a new bitmap of the specified size (in bits)
 * Parameters:
 *   bits = number of bits the bitmap should contain
 * Returns:
 *   A handle (BM) to the new created bitmap
 */
extern BM bmcreate(size_t bits) {
  size_t bytes=bits2bytes(bits);
  size_t *p=mmalloc(sizeof(size_t)+bytes);
  if ((long)p==-1)
    return 0;
  *p=bits;
  BM b=++p;
  memset(b,0,bytes);
  return b;
}

/*
 * Function: bmdelete
 * ------------------
 * Frees memory associated with a bitmap created by bmcreate
 * Parameters:
 *   b = handle to the bitmap
 * Returns:
 *   Nothing
 */
extern void bmdelete(BM b) {
  size_t *p=b;
  p--;
  mmfree(p,*p);
}

/*
 * Function: bmset
 * ---------------
 * Sets the bit at the specified index
 * Parameters:
 *   b = handle to the bitmap
 *   i = index of the bit to set
 * Returns:
 *   Nothing
 */
extern void bmset(BM b, size_t i) {
  ok(b,i); bitset(b+i/bitsperbyte,i%bitsperbyte);
}

/*
 * Function: bmclr
 * ---------------
 * Clears the bit at the specified index
 * Parameters:
 *   b = handle to the bitmap
 *   i = index of the bit to clear
 * Returns:
 *   Nothing.
 */
extern void bmclr(BM b, size_t i) {
  ok(b,i); bitclr(b+i/bitsperbyte,i%bitsperbyte);
}

/*
 * Function: bmtst
 * ---------------
 * Tests whether the bit at the specified index is set
 * Parameters:
 *   b = handle to the bitmap
 *   i = index of the bit to test 
 *
 * Returns:
 *   Nonzero if the bit is set, 0 if it is clear.
 */
extern int bmtst(BM b, size_t i) {
  ok(b,i); return bittst(b+i/bitsperbyte,i%bitsperbyte);
}

/*
 * Function: bmprt
 * ---------------
 * Prints the bitmap data
 * Parameters:
 *   b = handle to the bitmap
 * Returns:
 *   Nothing.
 */
extern void bmprt(BM b) {
  for (int byte=bmbytes(b)-1; byte>=0; byte--)
    printf("%02x%s",((char *)b)[byte],(byte ? " " : "\n"));
}
