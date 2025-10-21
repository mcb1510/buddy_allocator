# CS 552 - Homework 2: Buddy Allocator

**Author:** Jim Buffenbarger, Miguel Carrasco Belmar 
**Date:** September 25, 2025  
**Course:** CS 552  
**Assignment:** HW2

## Overview
This is a custom memory allocator that replaces the standard malloc/free functions. It uses the "buddy system" algorithm to manage memory efficiently by:

- Splitting large blocks into smaller "buddy" pairs
- Coalescing (merging) buddy blocks back together when freed
- Only allocating blocks in powers of 2 (16, 32, 64, 128, etc.)


## Files Included
- `balloc.h` - Buddy system memory allocator interface
- `balloc.c` - Buddy system memory allocator interface implementation
- `bbm.h` - Buddy bitmap interface for buddy system allocator
- `bbm.c` - Implementation of buddy bitmap interface for buddy system allocator
- `bm.h` - A general-purpose bitmap.
- `bm.c` - Implementation of A general-purpose bitmap
- `freelist.h` - Free list for memory management
- `freelist.c` - Implementation of a free list for memory management
- `utils.h` - Utility functions for memory management and bit manipulation
- `utils.c` - Implementation of utility functions for memory management and bit manipulation
- `wrapper.c`- Wrapper functions for memory allocation
- `test.c` - Test suite for Buddy system memory allocator (deque test included)
- `deq.c` - Main implementation of the deque data structure from hw1
- `deq.h` - Header file with program interface hw1
- `error.h` - Error handling hw1
- `output_with_valgrind.txt` - output of test function showing results and valgrind output


## Process

1. Initialization (bcreate)
- Create a buddy allocator structure and round the pool size to the nearest power of 2
- Reserve memory pool from OS using mmalloc()
- We store the base address in allocator->pool
- Set up free lists array (one per block size) and bitmaps array (to track allocations)
- Add the entire pool as one large free block in the largest size list
 

2. Memory Allocation (balloc)

- Get a request size and round it to the nearest power of 2 within bounds
- If no block of that size exists,  we split larger blocks into buddy pairs until reaching target size
- We return one block to the user and place the other half into the respective free list
- Mark the allocated block as allocated in the bitmap

3. Memory Deallocation (bfree)

- Check if pointer is within the allocator's pool bounds
- Search bitmaps to find which size class the block belongs to
- Add the block back to its free list
- Calculate the buddy's address, if this is also free, remove both and merge them into a larger block.

4. Allocator Destruction (bdelete)
- Free memory pool using mmfree()
- Delete all free lists
- Delete all bitmaps
- Free the bitmap array and the allocator structure itself

5. Block Size Lookup (bsize)
- Verify the pointer is within the pool
- Scan the bitmaps from the smallest block size to the largest
- if the block is allocated at a level "i", return the size of 2^i in bytes

6. Printing (bprint)
- We can print allocator details (pool address, size, min/max block sizes)
- We can print the state of free lists
- We can print the content of the bitmaps