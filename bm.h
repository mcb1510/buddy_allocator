/* 
 * File: bm.h
 * Description: A general-purpose bitmap.
 * 
 * Author(s): Jim Buffenbarger
 * Date: 9/23/25 
 */

#ifndef BM_H
#define BM_H

#include <stdio.h>


//Bitmap: It is a compact way to store true/false values (1/0)
//        using individual bits instead of intergers or bytes.

// generic pointer used as a handle to a bitmap
typedef void *BM; 

//Creates a new bitmap to hold the number of bits
extern BM   bmcreate(size_t bits);

//Destroys the bitmap and frees its memory
extern void bmdelete(BM b);

//Marks bit at position i as 1
extern void bmset(BM b, size_t i);

//Marks bit at position i as 0
extern void bmclr(BM b, size_t i);

//Checks if the bit b at position i is 1 or 0
extern int  bmtst(BM b, size_t i);

//prints out the current bits for debugging or display
extern void bmprt(BM b);

#endif
