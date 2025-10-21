/* 
 * File: balloc.h
 * Description: Buddy system memory allocator interface
 *
 * Author(s): Jim Buffenbarger
 * Date: 9/23/25
 */

#ifndef BALLOC_H
#define BALLOC_H

typedef void *Balloc; // The buddy allocator handle

// constructs and returns a new allocator
extern Balloc bcreate(unsigned int size, int l, int u);

// deallocates an allocator
extern void   bdelete(Balloc pool);

// requests a block of size bytes from an allocator.
extern void *balloc(Balloc pool, unsigned int size);

//deallocates a block of memory
extern void  bfree(Balloc pool, void *mem);

//  return the size of an allocation
extern unsigned int bsize(Balloc pool, void *mem);

//writes a textual representation of an allocator to stdout
extern void bprint(Balloc pool);

#endif
