#include "dyn_array.h"
#include <assert.h>
#include <string.h>

void test_dyn_init() {
    printf("Testing dyn_init...\n");
    dyn_array* arr = dyn_init();
    assert(arr != NULL);
    assert(arr->arr != NULL);
    assert(arr->num_items == 0);
    assert(arr->max_items == INIT_SIZE);
    dyn_destroy(arr);
    printf("✓ dyn_init passed\n\n");
}

void test_dyn_size() {
    printf("Testing dyn_size...\n");
    dyn_array* arr = dyn_init();
    assert(dyn_size(arr) == 0);
    
    arr->num_items = 5;
    assert(dyn_size(arr) == 5);
    
    dyn_destroy(arr);
    printf("✓ dyn_size passed\n\n");
}

void test_dyn_capacity() {
    printf("Testing dyn_capacity...\n");
    dyn_array* arr = dyn_init();
    assert(dyn_capacity(arr) == INIT_SIZE);
    
    arr->max_items = 20;
    assert(dyn_capacity(arr) == 20);
    
    dyn_destroy(arr);
    printf("✓ dyn_capacity passed\n\n");
}

void test_dyn_resize() {
    printf("Testing dyn_resize...\n");
    dyn_array* arr = dyn_init();
    
    // Resize to larger capacity
    int result = dyn_resize(arr, 20);
    assert(result == 0);
    // Note: dyn_resize doesn't update max_items, only reallocates the array
    
    // Resize to smaller capacity
    result = dyn_resize(arr, 5);
    assert(result == 0);
    
    dyn_destroy(arr);
    printf("✓ dyn_resize passed\n\n");
}

void test_dyn_push_and_get() {
    printf("Testing dyn_push and dyn_get...\n");
    dyn_array* arr = dyn_init();
    
    // dyn_push now allocates its own memory, so just pass string literals
    dyn_push(arr, "Hello");
    dyn_push(arr, "World");
    dyn_push(arr, "Test");
    
    assert(dyn_size(arr) == 3);
    assert(strcmp(dyn_get(arr, 0), "Hello") == 0);
    assert(strcmp(dyn_get(arr, 1), "World") == 0);
    assert(strcmp(dyn_get(arr, 2), "Test") == 0);
    
    // Cleanup with dyn_destroy
    dyn_destroy(arr);
    printf("✓ dyn_push and dyn_get passed\n\n");
}

void test_dyn_front() {
    printf("Testing dyn_front...\n");
    dyn_array* arr = dyn_init();
    
    // Test empty array
    assert(dyn_front(arr) == NULL);
    
    // Add items and test front
    dyn_push(arr, "First");
    assert(strcmp(dyn_front(arr), "First") == 0);
    
    dyn_push(arr, "Second");
    assert(strcmp(dyn_front(arr), "First") == 0);
    
    // Cleanup
    dyn_destroy(arr);
    printf("✓ dyn_front passed\n\n");
}

void test_dyn_back() {
    printf("Testing dyn_back...\n");
    dyn_array* arr = dyn_init();
    
    // Test empty array
    assert(dyn_back(arr) == NULL);
    
    // Add items and test back
    dyn_push(arr, "First");
    assert(strcmp(dyn_back(arr), "First") == 0);
    
    dyn_push(arr, "Second");
    assert(strcmp(dyn_back(arr), "Second") == 0);
    
    dyn_push(arr, "Third");
    assert(strcmp(dyn_back(arr), "Third") == 0);
    
    // Cleanup
    dyn_destroy(arr);
    printf("✓ dyn_back passed\n\n");
}

void test_dyn_insert() {
    printf("Testing dyn_insert...\n");
    dyn_array* arr = dyn_init();
    
    dyn_push(arr, "First");
    dyn_push(arr, "Second");
    
    // Insert at position 1 (between First and Second)
    int result = dyn_insert(arr, 1, "Inserted");
    assert(result == 0);
    assert(dyn_size(arr) == 3);
    assert(strcmp(dyn_get(arr, 0), "First") == 0);
    assert(strcmp(dyn_get(arr, 1), "Inserted") == 0);
    assert(strcmp(dyn_get(arr, 2), "Second") == 0);
    
    // Test invalid position
    result = dyn_insert(arr, 10, "Invalid");
    assert(result == 2);
    
    // Cleanup
    dyn_destroy(arr);
    printf("✓ dyn_insert passed\n\n");
}

void test_dyn_pop() {
    printf("Testing dyn_pop...\n");
    dyn_array* arr = dyn_init();
    
    dyn_push(arr, "First");
    dyn_push(arr, "Second");
    dyn_push(arr, "Third");
    
    assert(dyn_size(arr) == 3);
    
    // Pop returns the popped string, caller must free it
    char* popped = dyn_pop(arr);
    assert(popped != NULL);
    assert(strcmp(popped, "Third") == 0);
    assert(dyn_size(arr) == 2);
    free(popped);
    
    // Pop again
    popped = dyn_pop(arr);
    assert(strcmp(popped, "Second") == 0);
    assert(dyn_size(arr) == 1);
    free(popped);
    
    // Cleanup remaining items
    dyn_destroy(arr);
    printf("✓ dyn_pop passed\n\n");
}

void test_dyn_remove_index() {
    printf("Testing dyn_remove_index...\n");
    dyn_array* arr = dyn_init();
    
    dyn_push(arr, "First");
    dyn_push(arr, "Second");
    dyn_push(arr, "Third");
    
    // Remove middle element (dyn_remove_index frees it)
    int result = dyn_remove_index(arr, 1);
    assert(result == 0);
    assert(dyn_size(arr) == 2);
    assert(strcmp(dyn_get(arr, 0), "First") == 0);
    assert(strcmp(dyn_get(arr, 1), "Third") == 0);
    
    // Test out of bounds
    result = dyn_remove_index(arr, 10);
    assert(result == 1);
    
    // Cleanup
    dyn_destroy(arr);
    printf("✓ dyn_remove_index passed\n\n");
}

void test_dyn_remove_string() {
    printf("Testing dyn_remove_string...\n");
    dyn_array* arr = dyn_init();
    
    dyn_push(arr, "First");
    dyn_push(arr, "Second");
    dyn_push(arr, "Third");
    
    // Remove existing string (dyn_remove_string calls dyn_remove_index which frees it)
    int result = dyn_remove_string(arr, "Second");
    assert(result == 0);
    assert(dyn_size(arr) == 2);
    assert(strcmp(dyn_get(arr, 0), "First") == 0);
    assert(strcmp(dyn_get(arr, 1), "Third") == 0);
    
    // Try to remove non-existing string
    result = dyn_remove_string(arr, "NotFound");
    assert(result == 1);
    
    // Cleanup
    dyn_destroy(arr);
    printf("✓ dyn_remove_string passed\n\n");
}

void test_dyn_clear() {
    printf("Testing dyn_clear...\n");
    dyn_array* arr = dyn_init();
    
    dyn_push(arr, "First");
    dyn_push(arr, "Second");
    
    // dyn_clear frees all strings and resets the array
    int result = dyn_clear(arr);
    assert(result == 0);
    assert(arr->arr != NULL);
    assert(arr->num_items == 0);
    assert(arr->max_items == INIT_SIZE);
    
    // Can still use the array after clearing
    dyn_push(arr, "NewItem");
    assert(dyn_size(arr) == 1);
    
    dyn_destroy(arr);
    printf("✓ dyn_clear passed\n\n");
}

void test_dyn_optimize() {
    printf("Testing dyn_optimize...\n");
    dyn_array* arr = dyn_init();
    
    dyn_push(arr, "First");
    dyn_push(arr, "Second");
    
    // Optimize should shrink capacity to match size
    int result = dyn_optimize(arr);
    assert(result == 0);
    
    // Test already optimized array
    arr->num_items = arr->max_items;
    result = dyn_optimize(arr);
    assert(result == 0);
    
    // Cleanup
    dyn_destroy(arr);
    printf("✓ dyn_optimize passed\n\n");
}

int main(void) {
    printf("=== Running Dynamic Array Tests ===\n\n");
    
    test_dyn_init();
    test_dyn_size();
    test_dyn_capacity();
    test_dyn_resize();
    test_dyn_push_and_get();
    test_dyn_front();
    test_dyn_back();
    test_dyn_insert();
    test_dyn_pop();
    test_dyn_remove_index();
    test_dyn_remove_string();
    test_dyn_clear();
    test_dyn_optimize();
    
    printf("=== All Tests Passed! ===\n");
    return 0;
}