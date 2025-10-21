/* 
 * File: freelist.c
 * Description: Implementation of a free list for memory management
 * Author(s): Jim Buffenbarger - Miguel Carrasco
 * Date: 9/23/25 
 */

#include "freelist.h"
#include <stdlib.h>
#include <string.h>
#include "utils.h"
#include <stdio.h>

// a Free list  = list of memory blocks that are not currently in use
// (u - l + 1) = is how many entries (different block sizes) the free list has

/*
 * Function: freelistcreate
 * -----------------
 * Creates a FreeList for block sizes from l to u
 * Parameters:
 *    size = total size of the memory region
 *    l    = lower exponent (2^l is the smallest block size)
 *    u    = upper exponent (2^u is the largest block size)
 * Returns:
 *   Pointer to the created FreeList
 */
FreeList freelistcreate(size_t size, int l, int u) {
    int i;
    // Allocate memory for the FreeList array
    FreeList fl = (FreeList)mmalloc((u - l + 1) * sizeof(void *));
    // Check for allocation failure
    if (fl == NULL) {
        return NULL; // memory allocation failed
    }
    // Initialize all free lists to NULL (meaning empty)
    for (i = l; i <= u; i++) {
        ((void **)fl)[i - l] = NULL;
    }
    // Initialize the base pointer
    return fl;
}

/*
 * Function: freelistdelete
 * -----------------
 * Deletes a FreeList
 * Parameters:
 *    f = FreeList to delete
 *    l = lower exponent
 *    u = upper exponent
 */
void freelistdelete(FreeList f, int l, int u) {
    // free the memory allocated for the FreeList array
    mmfree(f, (u - l + 1) * sizeof(void *));

}

/*
 * Function: freelistalloc
 * -----------------
 * Allocates a block from the FreeList for size 2^e
 * if one is available, it removes it from the list and returns it
 * otherwise it returns NULL
 * Parameters:
 *    f = FreeList
 *    base = base pointer of the memory region
 *    e = exponent of the block size to allocate
 *    l = lower exponent
 * Returns:
 *   Pointer to the allocated block or NULL if none available
 */
void *freelistalloc(FreeList f, void *base, int e, int l){
    void ** lists = (void **)f; // cast FreeList to array of pointers
    void * block = lists[e - l]; // pop the head of the list

    if (block) {
        lists[e - l] = *((void **)block); // update head to next block
        return block; // return the allocated block
    }
    return NULL; // no block available
}

/*
 * Function: freelistfree
 * -----------------
 * Puts a block back onto the free list for size 2^e
 * by linking it at the front of the list
 * Parameters:
 *    f = FreeList
 *    base = base pointer of the memory region
 *    mem = pointer to the block to free
 *    e = exponent of the block size to free
 *    l = lower exponent
 * returns: nothing
 */
void freelistfree(FreeList f, void *base, void *mem, int e, int l){
    void ** lists = (void **)f; // cast FreeList to array of pointers
    // Link the freed block at the front of the list
    *((void **)mem) = lists[e - l]; //e-l is the index for size 2^e
    lists[e - l] = mem; // update head to the freed block
}

/*
 * Function: freelistremove
 * -----------------
 * Removes a specific block from the FreeList for size 2^e 
 * Parameters:
 *    f = FreeList
 *    base = base pointer of the memory region
 *    mem = pointer to the block to remove
 *    e = exponent of the block size to remove
 *    l = lower exponent
 * returns: nothing
 */
void freelistremove(FreeList f, void *base, void *mem, int e, int l) {
    void ** lists = (void **)f; // cast FreeList to array of pointers
    void ** prev = &lists[e - l]; // pointer to the head pointer
    void * current = *prev; // current node
    
    // Traverse the list to find the block to remove
    while (current) {
        if (current == mem) { 
            // Found the block so remove it by updating the previous pointer
            *prev = *((void **)current); // point previous to current's next
            return; // block removed
        }
        prev = (void **)current; // update previous to current
        current = *((void **)current); // move to next block
    }
}


/*
 * Function: freelistsize
 * -----------------
 * Gets the size of a specific block in the FreeList for sizes from l to u
 * Parameters:
 *    f = FreeList
 *    base = base pointer of the memory region
 *    mem = pointer to the block to find
 *    l = lower exponent
 *    u = upper exponent
 * Returns:
 *   Size of the block if found, 0 otherwise
 */
int freelistsize(FreeList f, void *base, void *mem, int l, int u)
{
    void ** lists = (void **)f; // cast FreeList to array of pointers
    for (int e = l; e <= u; e++) { 
        void * current = lists[e - l]; // head of the list for size 2^e
        while(current) { 
            if (current == mem) { 
                return e2size(e); // found the block, return its size
            }
            current = *((void **)current); // move to next block
        }
    }
    return 0; // block not found
}

/*
 * Function: freelistprint
 * -----------------
 * Prints the FreeList for sizes from l to u
 * Parameters:
 *    f = FreeList
 *    l = lower exponent
 *    u = upper exponent
 * Returns:
 *   Nothing
 */
void freelistprint(FreeList f, int l, int u) {
    void ** lists = (void **)f; // cast FreeList to array of pointers

    for (int e=l; e<=u; e++) {
        printf("List for 2^%d: ", e); 
        void * current = lists[e - l]; // head of the list for size 2^e
        int count = 0; // safety counter to prevent infinite loops
        while(current && count < 100) { // Limit to prevent infinite loops (already happened before haha)
            printf("%p ", current); //space after each address
            current = *((void **)current); // move to next block
            count++;
        }
        if (count >= 100) {
            printf("...(truncated, possible loop)");
        }
        printf("\n");
    }
}

