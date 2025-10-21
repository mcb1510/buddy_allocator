/* 
 * File: balloc.c
 * Description: Implementation of Buddy system memory allocator interface
 * Author(s): Jim Buffenbarger -  Miguel Carrasco
 * Date: 9/23/25
 */

#include <stdlib.h>
#include <stdio.h>
#include "freelist.h"
#include "utils.h"
#include "balloc.h"
#include "bbm.h"
#include <stdbool.h>

//Data Structure for Balloc
struct b_alloc {
    void *pool; // start address of the memory pool
    size_t size; // total size of the memory pool
    int l; // min exponent (minimum block size is 2^l)
    int u; // max exponent (maximum block size is 2^u)
    FreeList freelists; // array of free lists (one per size)
    BBM *bitmaps; // array of bitmaps to track allocations
    unsigned char *size_map;  // 1 byte per min-size block
};

//bitmaps inside freelist array 


/*
 * Function: bcreate
 * -----------------
 * Creates a new buddy allocator
 * Parameters:
 *    size = total size of the memory pool
 *    l    = lower exponent (2^l is the smallest block size)
 *    u    = upper exponent (2^u is the largest block size)
 * Returns:
 *   Buddy allocator object (pointer to struct b_alloc).
 */
Balloc bcreate(unsigned int size, int l, int u) {
     // Allocate memory for the allocator structure
    struct b_alloc *Allocator = (struct b_alloc *)mmalloc(sizeof(struct b_alloc));

    if (!Allocator) {
        return NULL; // memory allocation failed
    }

    // Convert size to nearest power of two
    int size_exp = size2e(size);
    // Convert the exponent back to size (bytes)
    unsigned int pool_size = e2size(size_exp);

    // limit the size to 2^u if it exceeds the maximum block size
    if (pool_size > e2size(u)) {
        pool_size = e2size(u); 
    }

    //Store parameters in the allocator structure
    Allocator->l = l;  // min block size exponent
    Allocator->u = u;  // max block size exponent
    Allocator->size = pool_size;    // total pool size in bytes
    
    // "Assignment: Your allocator must only call mmap, via mmalloc, during a bcreate call"
    Allocator->pool = mmalloc(pool_size); // allocate the memory pool
    if ((long)Allocator->pool == -1) { // check for mmap failure
        free(Allocator); 
        return NULL;
    }

    // Create free lists - one list per block size
    // Allocate and initialize free lists
    Allocator->freelists = freelistcreate(pool_size, l, u);

    // Create bitmaps - one bitmap per block size
    // (u - l + 1) calculates how many block sizes we have
    // Allocate array of bitmap pointers
    Allocator->bitmaps = (BBM *)mmalloc((u - l + 1) * sizeof(BBM));
    for (int i = l; i <= u; i++) { 
        // create bitmap for block size 2^i
        Allocator->bitmaps[i - l] = bbmcreate(pool_size, i); 
    }

    // We add the whole pool as a free block of size 2^size_exp
    freelistfree(Allocator->freelists, Allocator->pool, Allocator->pool, size_exp, l);

    return Allocator;
}

/*
 * Function: balloc
 * -----------------
 * Allocates a block of memory from the buddy allocator
 * Parameters:
 *    pool = buddy allocator
 *    size = requested size in bytes
 * Returns:
 *   Pointer to allocated memory block
 */
void *balloc(Balloc pool, unsigned int size) {
    // Cast to internal allocator structure
    struct b_alloc *Allocator  = (struct b_alloc *)pool; 
    // get the exponent for the requested size
    int exponent = size2e(size); 
    // if requested size is smaller than min block size
    if (exponent < Allocator->l) { 
        exponent = Allocator->l; // use min block size
    }
    // if requested size is bigger than max block size
    if (exponent > Allocator->u) {
        return NULL; // we cannot do this allocation
    }

    // Find a free block of at least the requested size
    void * block = NULL;
    int found_size = exponent;

    //We search for a free block from the requested size up to the maximum size
    while (found_size <= Allocator->u) {
        block = freelistalloc(Allocator->freelists, Allocator->pool, 
                              found_size, Allocator->l);
        if (block) {
            break; // found a block that fits
        }
        found_size++; // try next larger block size
    }
     //No suitable block found
    if (!block) {
        return NULL; 
    }
    //if we found a larger block than requested:
    while (found_size > exponent) {
        // split into smaller blocks
        found_size--;
        // get buddy address of the split block
        void * buddy = baddrset(Allocator->pool, block, found_size);
        // We free the buddy block back to the free list
        freelistfree(Allocator->freelists, Allocator->pool, buddy, found_size, Allocator->l);
    }

    //We mark the block as allocated in the bitmap
    bbmset(Allocator->bitmaps[exponent - Allocator->l], Allocator->pool, block, exponent);
    return block;
}

/*
 * Function: bdelete
 * -----------------
 * Deallocates a buddy allocator and frees all associated memory
 * Parameters:
 *    pool = buddy allocator to delete
 */
void bdelete(Balloc pool) {
    // Cast to internal allocator structure
    struct b_alloc *Allocator = (struct b_alloc *)pool;
    if (!Allocator) { //if not valid allocator 
        return;
    }
    
    // We free memory pool unmapping it via mmfree
    mmfree(Allocator->pool, Allocator->size);

    // We free free lists
    freelistdelete(Allocator->freelists, Allocator->l, Allocator->u);

    // we free all bitmaps
    for (int i = Allocator->l; i <= Allocator->u; i++) {
        bbmdelete(Allocator->bitmaps[i - Allocator->l]); 
    }
    // Free the bitmap array and the allocator structure
    mmfree(Allocator->bitmaps, (Allocator->u - Allocator->l + 1) * sizeof(BBM));
    mmfree(Allocator, sizeof(struct b_alloc));
}

/*
 * Function: bsize
 * -----------------
 * Returns the size of an allocated block
 * Parameters:
 *    pool = buddy allocator
 *    mem  = pointer to the allocated block
 * Returns:
 *   Size of the allocated block in bytes
 */
unsigned int bsize(Balloc pool, void *mem){
    // Cast to internal allocator structure
    struct b_alloc *Allocator = (struct b_alloc *)pool;

    // Check if the memory address is within our pool
    if ((char*)mem < (char*)Allocator->pool || 
        (char*)mem >= (char*)Allocator->pool + Allocator->size) {
        return 0; // Address is outside our pool range
    }
    
    // Loop through all block sizes from l to u
    for (int i = Allocator->l; i <= Allocator->u; i++) {
        // check if mem is marked allocated at size 2^i
        if (bbmtst(Allocator->bitmaps[i - Allocator->l], Allocator->pool, mem, i)) {
            return e2size(i); // return size in bytes
        }
    }

    return 0; // not found
}

/*
 * Function: bprint
 * -----------------
 * Prints a textual representation of the buddy allocator to stdout
 * Parameters:
 *    pool = buddy allocator
 */
void bprint(Balloc pool) {
    // Cast to internal allocator structure
    struct b_alloc *Allocator = (struct b_alloc *)pool;

    printf("Allocator Info:\n");
    printf("Pool Address: %p\n", Allocator->pool);
    printf("Pool Size: %zu bytes\n", Allocator->size);
    printf("Min Block Size: 2^%d bytes\n", Allocator->l);
    printf("Max Block Size: 2^%d bytes\n", Allocator->u);
    printf("Free Lists:\n");
    freelistprint(Allocator->freelists, Allocator->l, Allocator->u);
    printf("Bitmaps:\n");
    for (int i = Allocator->l; i <= Allocator->u; i++) {
        printf("Bitmap for 2^%d blocks:\n", i);
        bbmprt(Allocator->bitmaps[i - Allocator->l]);
    }
}

/*
 * Function: bfree
 * -----------------
 * Deallocates a block of memory back to the buddy allocator
 * Parameters:
 *    pool = buddy allocator
 *    mem  = pointer to the block to free
 */
void bfree(Balloc pool, void *mem) {
    // Cast to internal allocator structure
    struct b_alloc *Allocator = (struct b_alloc *)pool;

    // Check if the memory address is within our pool
    if ((char*)mem < (char*)Allocator->pool || 
        (char*)mem >= (char*)Allocator->pool + Allocator->size) {
        return; // Address is outside our pool range
    }

    // We try to find which size class this block belongs to by checking free list first
    int exponent = -1; 
    // Check if the block is in the free list
    int size = freelistsize(Allocator->freelists, Allocator->pool, mem, Allocator->l, Allocator->u);
    if (size > 0) {
        return; // Block is already free
    }
    
    // Find which size class this block belongs to in bitmaps
    for (int i = Allocator->l; i <= Allocator->u; i++) {
        // check if mem is marked allocated at size 2^i
        if (bbmtst(Allocator->bitmaps[i - Allocator->l], Allocator->pool, mem, i)) {
            exponent = i; // found the size class
            break;
        }
    }
    
    if (exponent == -1) {
        return; // Block not found in any bitmap (invalid free)
    }

    // Start coalescing process
    void *block = mem;
    
    // Add block to free list first
    freelistfree(Allocator->freelists, Allocator->pool, block, exponent, Allocator->l);
    
    // Try to coalesce with buddy blocks
    while (exponent < Allocator->u) {
        // We calculate buddy address
        void *buddy = baddrinv(Allocator->pool, block, exponent);
        
        // We check if buddy is in the free list at the same size
        int buddy_size = freelistsize(Allocator->freelists, Allocator->pool, buddy, Allocator->l, Allocator->u);
        
        // If buddy is not free at the same size level, we cannot coalesce
        if (buddy_size == 0 || buddy_size != e2size(exponent)) {
            break;
        }
        
        // Buddy is free at the same size level, we remove both blocks from free list
        freelistremove(Allocator->freelists, Allocator->pool, block, exponent, Allocator->l);
        freelistremove(Allocator->freelists, Allocator->pool, buddy, exponent, Allocator->l);
        
        // We clear bitmap for this size level since both blocks are now being coalesced
        bbmclr(Allocator->bitmaps[exponent - Allocator->l], Allocator->pool, block, exponent);
        
        // We merge with buddy
        // We use the lower address as the new block
        block = (block < buddy) ? block : buddy;
        
        // We move to the next larger size class
        exponent++;
        
        // We add the coalesced block to the larger size free list
        freelistfree(Allocator->freelists, Allocator->pool, block, exponent, Allocator->l);
    }
}















































