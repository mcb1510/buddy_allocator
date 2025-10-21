/* 
 * File: test.c
 * Description: Test suite for Buddy system memory allocator
 * Author(s): Miguel Carrasco
 * Date: 9/23/25
 */

#include "balloc.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include <stdint.h>
#include "deq.h"

// Test results tracking
int tests_passed = 0;
int tests_failed = 0;

// Helper function to print test results
void test_result(const char* test_name, int passed) {
    if (passed) {
        printf(" %s\n", test_name);
        tests_passed++;
    } else {
        printf(" %s\n", test_name);
        tests_failed++;
    }
}

/// Test 1: Basic allocation and deallocation
void test_basic_allocation() {
    printf("- - - TEST 1: Basic Allocation - - -\n");

    // We create a buddy allocator with 1KB pool, min block size 16 bytes (2^4), max block size 1024 bytes (2^10)
    Balloc allocator = bcreate(1024, 4, 10);
    test_result("Allocator creation", allocator != NULL);
    
    // We test various size allocations
    void *ptr16 = balloc(allocator, 16);
    void *ptr32 = balloc(allocator, 32);
    void *ptr64 = balloc(allocator, 64);
    void *ptr128 = balloc(allocator, 128);
    
    // We check that allocations succeeded
    test_result("16-byte allocation", ptr16 != NULL);
    test_result("32-byte allocation", ptr32 != NULL);
    test_result("64-byte allocation", ptr64 != NULL);
    test_result("128-byte allocation", ptr128 != NULL);

    // We check sizes reported by bsize
    test_result("Size query 16", bsize(allocator, ptr16) == 16);
    test_result("Size query 32", bsize(allocator, ptr32) == 32);
    test_result("Size query 64", bsize(allocator, ptr64) == 64);
    test_result("Size query 128", bsize(allocator, ptr128) == 128);

    // We test allocation failure (request larger than pool)
    void *ptr2048 = balloc(allocator, 2048);
    test_result("Oversized allocation (2048 bytes should fail)", ptr2048 == NULL);

    // We test freeing
    bfree(allocator, ptr16);
    bfree(allocator, ptr32);
    bfree(allocator, ptr64);
    bfree(allocator, ptr128);

    // 
    printf("After freeing all blocks:\n");
    bprint(allocator);
    
    // Delete allocator
    bdelete(allocator);
    test_result("Allocator cleanup", 1);
}


// Test 2: Buddy coalescing
void test_buddy_coalescing() {
    printf("\n- - - TEST 2: Buddy Coalescing - - -\n");

    // We create a buddy allocator with 1KB pool, min block size 16 bytes (2^4), max block size 1024 bytes (2^10)
    Balloc allocator = bcreate(1024, 4, 10);
    
    // We allocate and free blocks to test coalescing
    printf("\n- - - 2-Block Coalescing - - -\n");
    void *a = balloc(allocator, 16); // first 16-byte block
    void *b = balloc(allocator, 16); // second 16-byte block (buddy of first)
    printf("Allocated buddies: a=%p, b=%p\n", a, b);
    
    // Free both blocks
    bfree(allocator, a);
    bfree(allocator, b);
    
    // We try to allocate a 32-byte block - should get the same address as 'a'
    void *combined = balloc(allocator, 32);
    // Check if coalescing worked
    test_result("2-block coalescing", combined == a);
    // Print addresses for verification
    printf("Original a=%p, Combined=%p\n", a, combined);
    // Free the combined block
    bfree(allocator, combined);
    
    
    // We test coalescing of 4 blocks
    printf("\n- - - 4-Block Chain Coalescing - - -\n");
    void *blocks[4]; // hold 4 block addresses
    for (int i = 0; i < 4; i++) {
        blocks[i] = balloc(allocator, 16); // allocate 16-byte blocks
        printf("Block %d: %p\n", i, blocks[i]); // Print allocated block address
    }
    // Free all 4 blocks
    for (int i = 0; i < 4; i++) {
        bfree(allocator, blocks[i]);
    }
    
    // We try to allocate a 64-byte block
    void *big_block = balloc(allocator, 64);
    // Check if coalescing worked
    test_result("4-block coalescing", big_block == blocks[0]);
    // Print addresses for verification
    printf("Original blocks[0]=%p, Big block=%p\n", blocks[0], big_block);
    // Free the big block
    bfree(allocator, big_block);
    
    // Test selective coalescing
    printf("\n- - - Selective Coalescing - - -\n");
    // Allocate two buddies
    void *x = balloc(allocator, 16);
    void *y = balloc(allocator, 16);
    // Print allocated addresses
    printf("Allocated: x=%p, y=%p\n", x, y);
    // Free only one buddy
    bfree(allocator, x);  // y is still allocated, so no coalescing
    
    // Now we try to allocate a 32-byte block, we should NOT get x's address
    void *z = balloc(allocator, 32);  // Should not get x's address
    test_result("No coalescing with allocated buddy", z != x);
    printf("x=%p, z (32-byte)=%p\n", x, z);
    
    // Free remaining blocks
    bfree(allocator, y);
    bfree(allocator, z);
    bdelete(allocator);
}
// Test 3: Multiple allocator instances
void test_multiple_allocators() {
    printf("- - - TEST 3: Multiple Allocators - - -\n");
    
    // Create two separate allocators
    Balloc alloc1 = bcreate(256, 4, 8);
    Balloc alloc2 = bcreate(512, 5, 9);
    
    // Check that both allocators were created successfully
    test_result("Multiple allocator creation", alloc1 != NULL && alloc2 != NULL);
    
    // Allocate from both allocators
    void *ptr1 = balloc(alloc1, 16);
    void *ptr2 = balloc(alloc2, 32);
    
    // Check allocations succeeded
    test_result("Allocations from different allocators", ptr1 != NULL && ptr2 != NULL);
    // Check size queries
    test_result("Size queries from correct allocators", 
                bsize(alloc1, ptr1) == 16 && bsize(alloc2, ptr2) == 32);

    // Free allocations
    bfree(alloc1, ptr1);
    bfree(alloc2, ptr2);
    
    bdelete(alloc1);
    bdelete(alloc2);
}


// Test 4: Edge cases and error handling
void test_edge_cases() {
    printf("- - - TEST 4: Edge Cases & Error Handling - - -\n");
    
    // Create a buddy allocator with 256B pool
    Balloc allocator = bcreate(256, 4, 8);
    
    // Zero-size allocation: we asks for 0 bytes
    void *zero_ptr = balloc(allocator, 0);
    test_result("Zero-size allocation", zero_ptr != NULL);  // Should allocate minimum size
    if (zero_ptr) { // Only test size if allocation succeeded
        test_result("Zero-size gives minimum size", bsize(allocator, zero_ptr) == 16);
        bfree(allocator, zero_ptr);
    }

    // Very large allocation (should fail)
    void *huge_ptr = balloc(allocator, 1024);  // Larger than pool
    test_result("Oversized allocation fails", huge_ptr == NULL);

    // Double freeing the same pointer (should be ok)
    void *ptr = balloc(allocator, 32);
    bfree(allocator, ptr);
    bfree(allocator, ptr);  // Double free
    test_result("Double free safety", 1);  // Should not crash
    
    
    // Size query on invalid pointer not in the allocator
    unsigned int invalid_size = bsize(allocator, (void*)0x12345678);
    test_result("Invalid pointer size query", invalid_size == 0);

    // Exhaust allocator = This test tries to allocate until failure
    // we can fit at most 16 blocks of 16 bytes in 256 bytes
    printf("\n--- Pool Exhaustion Test ---\n");
    void *ptrs[16];  // 256 bytes / 16 bytes = 16 blocks max
    int allocated = 0;
    
    for (int i = 0; i < 20; i++) {  // Try to allocate more than available: 20
        ptrs[i] = balloc(allocator, 16); // Allocate 16-byte blocks
        if (ptrs[i] != NULL) {
            allocated++;//
        } else {
            break; // Stop on allocation failure
        }
    }
    
    printf("Successfully allocated %d blocks\n", allocated);
    test_result("Pool exhaustion handling", allocated < 20);  
    
    // Free all allocated blocks
    for (int i = 0; i < allocated; i++) {
        bfree(allocator, ptrs[i]);
    }
    
    // Print allocator state after freeing everything
    printf("\nAfter freeing all allocated blocks:\n");
    bprint(allocator);
    bdelete(allocator);
}

// Test 5: Deque operations
void deque_test() {
    printf("\n- - - DEQUE TEST - - -\n");

    //Copied and pasted the test code from deque last assingment
    Deq q=deq_new();

    /* Test Suite*/
    
    /* Put Test -  Test1 */
    // We insert at the head
    char *first = "first";
    deq_head_put(q, first);
    char *second = "second";
    deq_head_put(q, second);

    // We insert at the tail
    char *third = "third\n";
    deq_tail_put(q, third);

    // Print deque content as string
    char *s=deq_str(q,0);
    printf("Test1 - Put:\nOutput = %s\n",s);
    /*Output expected: second first third*/
    free(s);

    /* Get Test - Test 2*/
    
    // get from head
    printf( "%s","Test2 - Get:\n");
    char*get_head = deq_head_get(q);
    printf("got from head = %s\n", get_head);
    
    
    // get from tail
    char*get_tail = deq_tail_get(q);
    printf("got from tail = %s", get_tail);
    s=deq_str(q,0);
    printf("Final output = %s\n",s);
    /*Output expected: first*/
    free(s);

    //get from empty deque
    deq_tail_get(q);
    // now deque is empty, this next line will trigger an error
    //deq_tail_get(q);
    
    /* ith Test -  Test3 */
    // Add to deque
    deq_tail_put(q, "1");
    deq_tail_put(q, "2");
    deq_tail_put(q, "3");
    s=deq_str(q,0);
    printf("\nTest3 - Ith:\nDeque = %s\n",s);
    free(s);

    char * first_index = deq_head_ith(q,0);
    printf("Head ith(0): %s\n", first_index); // 1
    char * second_index = deq_head_ith(q,1);
    printf("Head ith(1): %s\n", second_index); // 2
    char * third_index = deq_head_ith(q,2);
    printf("Head ith(2): %s\n", third_index); // 3
    printf("Length deque = %d\n", deq_len(q));

    first_index = deq_tail_ith(q,0);
    printf("\nTail ith(0): %s\n", first_index); // 3
    second_index = deq_tail_ith(q,1);
    printf("Tail ith(1): %s\n", second_index); // 2
    third_index = deq_tail_ith(q,2);
    printf("Tail ith(2): %s\n", third_index); // 1
    printf("Length deque = %d\n", deq_len(q));

    // Ith out of boundaries will raise an error and program will end
    //char * out_index = deq_tail_ith(q,4);
    //printf("\nTail ith(4): %s\n", out_index); 

    /* Remove Test -  Test4 */
    s=deq_str(q,0);
    printf("\nTest4 - Remove:\nDeque = %s\n",s);
    free(s);
    
    // Remove head
    deq_head_rem(q,"1");
    s=deq_str(q,0);
    printf("Remove 1 from Head:\nDeque = %s\n",s);
    free(s);

    // Remove tail
    char * removed = deq_tail_rem(q,"3");
    s=deq_str(q,0);
    printf("Remove 3 from Tail:\nElement removed: %s", removed);
    printf("\nDeque = %s\n",s);
    free(s);

    //Removing "3" should trigger and error (it does not exist)
    // printf("Remove 3 from Tail:\nElement removed:");
    //deq_head_rem(q,"3");
    //s=deq_str(q,0);
    //free(s);
    deq_head_rem(q,"2");  // Remove the remaining data
    printf("Empty deque\n");

    /* Test5 - Single Element Operations */
    printf("\nTest5 - Single Element:\n");
    deq_head_put(q, "single");
    s = deq_str(q, 0);
    printf("Single element deque: %s\n", s);
    free(s);
    
    //We test all operations in single deque
    printf("Head ith(0): %s\n", (char*)deq_head_ith(q, 0));
    printf("Tail ith(0): %s\n", (char*)deq_tail_ith(q, 0));
    printf("Length: %d\n", deq_len(q));
    removed = deq_head_get(q);  // Remove the only item
    printf("Removed: %s\n", removed);  // Should print "only"
    printf("Length after removal: %d\n", deq_len(q));  // Should be 0

    printf("\nTest6 - multiple Elements:\n");
    /* Test6 - multiple elements in array */
    for(int i = 0; i < 50; i++){
        char *num = malloc(10); //Allocate memory for a string
        sprintf(num, "%d", i); // convert i to string and store in num
        deq_tail_put(q, num); // add num string to deque
    }

    printf("Length: %d\n", deq_len(q)); //should be 1000
    printf("Head: %s\n", (char*)deq_head_ith(q, 0)); //should be 0
    printf("Tail: %s\n", (char*)deq_tail_ith(q, 0)); // should be 49
    printf("Middle: %s\n", (char*)deq_head_ith(q, 25)); //should be 25
    printf("\n");

    // Free all the malloc'd strings
    while(deq_len(q) > 0) {
        char *data = (char*)deq_head_get(q);
        free(data);  // Free each malloc'd string
    }
    deq_del(q,0);
    // mark test as passed if we got here without crashing
    int passed = 1;
    test_result("Deque operations", passed);
}

int main() {
    printf("Starting Buddy Allocator Tests\n");    
    test_basic_allocation();
    test_buddy_coalescing();
    test_multiple_allocators();
    test_edge_cases();
    deque_test();
    
    printf(" FINAL RESULTS\n");
    printf(" Tests Passed: %d\n", tests_passed);
    printf(" Tests Failed: %d\n", tests_failed);
}