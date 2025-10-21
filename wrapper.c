/* 
 * File: wrapper.c
 * Description: Wrapper functions for memory allocation
 * Author(s): Jim Buffenbarger 
 * Date: 9/23/25 
 */

#include <string.h>
#include "balloc.h"

// Static variable to hold the Balloc pool
static Balloc bp=0;

#include <stdio.h>

/*
 * Function: malloc
 * -----------------
 * Allocates memory of the given size using the buddy allocator
 * Parameters:
 *    size = size of memory to allocate
 * Returns:
 *   Pointer to the allocated memory
 */
extern void *malloc(size_t size) {
  bp=bp ? bp : bcreate(4096,4,12);
  return balloc(bp,size);
}

/*
 * Function: free
 * -----------------
 * Frees the memory pointed to by ptr using the buddy allocator
 * Parameters:
 *    ptr = pointer to the memory to free
 * Returns:
 *   Nothing
 */
extern void free(void *ptr) {
  bfree(bp,ptr);
}

/*
 * Function: realloc
 * -----------------
 * Reallocates memory pointed to by ptr to the new size using the buddy allocator
 * Parameters:
 *    ptr = pointer to the memory to reallocate
 *    size = new size of memory
 * Returns:
 *   Pointer to the reallocated memory
 */
extern void *realloc(void *ptr, size_t size) {
  size_t min(size_t x, size_t y) { return x<y ? x : y; }
  void *new=malloc(size);
  if (!ptr)
    return new;
  memcpy(new,ptr,min(size,bsize(bp,ptr)));
  free(ptr);
  return new;
}
