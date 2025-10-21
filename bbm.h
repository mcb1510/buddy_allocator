/* 
 * File: bbm.h
 * Description: Buddy bitmap interface for buddy system allocator
 * 
 * Author(s): Jim Buffenbarger
 * Date: 9/23/25 
 */
#ifndef BBM_H
#define BBM_H

#include <stdio.h>

typedef void *BBM;

// Create a buddy bitmap for a memory region
extern BBM  bbmcreate(size_t size, int e);

//Free a buddy bitmap
extern void bbmdelete(BBM b);

//Mark a buddy entry as allocated
extern void bbmset(BBM b, void *base, void *mem, int e);

//Mark a buddy entry as free
extern void bbmclr(BBM b, void *base, void *mem, int e);

//Test if a buddy entry is set
extern  int bbmtst(BBM b, void *base, void *mem, int e);

//Print the buddy bitmap.
extern void bbmprt(BBM b);

//Set bit e in (mem - base)
extern void *baddrset(void *base, void *mem, int e);

//Clear bit e in (mem - base)
extern void *baddrclr(void *base, void *mem, int e);

//Invert bit e in (mem - base)
extern void *baddrinv(void *base, void *mem, int e);

//Test bit e in (mem - base)
extern int   baddrtst(void *base, void *mem, int e);

#endif
