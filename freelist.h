/* 
 * File: freelist.h
 * Description: Free list for memory management
 * Author(s): Jim Buffenbarger - Miguel Carrasco
 * Date: 9/23/25 
 */

 #ifndef FREELIST_H
#define FREELIST_H

#include <stdio.h>

// FreeList is an array of pointers to free blocks
// Each free block uses its first word (void *) as a next pointer.
typedef void *FreeList;

// Create a FreeList for block sizes from l to u
extern FreeList freelistcreate(size_t size, int l, int u);
// Delete a FreeList
extern void     freelistdelete(FreeList f, int l, int u);
// Allocate a block from the FreeList for size e
extern void *freelistalloc(FreeList f, void *base, int e, int l);
// Free a block back to the FreeList for size e
extern void  freelistfree(FreeList f, void *base, void *mem, int e, int l);
// Remove a specific block from the FreeList for size e
extern void  freelistremove(FreeList f, void *base, void *mem, int e, int l);
// Get the size of the FreeList for sizes from l to u
extern int freelistsize(FreeList f, void *base, void *mem, int l, int u);
// Print the FreeList for sizes from l to u
extern void freelistprint(FreeList f, int l, int u);

#endif
