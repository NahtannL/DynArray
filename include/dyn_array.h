/**
 * @file dyn_array.h
 * @brief Dynamic array for string storage
 * @author Nathan Lieu
 * @version 1.0
 * @date 2025-10-01
 * 
 * Provides a dynamic array implementation designed for storing strings. The
 * header file provides common operations (e.g. insert, move, remove, and etc.),
 * and automatically resizes the array as needed.
 */

#ifndef DYN_ARRAY_H
#define DYN_ARRAY_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/** @brief Initialize size for newly created dynamic arrays */
#define INIT_SIZE 10

/**
 * @brief Dynamic array structure for storing strings
 * 
 * Represents a dynamic array that resizes dynamically as needed. The structure
 * includes an array of string pointers along with info about it's size and
 * capacity.
 */
typedef struct dyn_array {
    char** arr;         /**< Array of string pointers */
    size_t num_items;   /**< Current number of items stored */
    size_t max_items;   /**< Maximum array capacity */
} dyn_array;

/**
 * @brief Initialize a new dynamic array
 * 
 * Creates and initializes a new dynamic array with the default initial size.
 * 
 * @return Pointer to the newly created dynamic array, or NULL on failure
 * 
 * @note dyn_destroy() should be called at the end to free memory
 */
dyn_array* dyn_init();

/**
 * @brief Get the current number of items in the array
 * 
 * @param arr Pointer to the dynamic array
 * @return Number of items currently stored in the array
 */
int dyn_size(dyn_array* arr);

/**
 * @brief Get the current capacity of the array
 * 
 * @param arr Pointer to the dynamic array
 * @return Maximum number of items the array can hold without resizing
 */
int dyn_capacity(dyn_array* arr);

/**
 * @brief Resize the array to a specific size
 * 
 * Changes the capacity of the array to the specified size. If the new size is
 * smaller than the current number of items, data is concatenated.
 * 
 * @param arr Pointer to the dynamic array
 * @param size New capacity for the array
 * @return 0 on success, 1 on failure
 */
int dyn_resize(dyn_array* arr, size_t size);

/**
 * @brief Optimize memory usage by shrinking capacity to match size
 * 
 * Reduces the array's capacity to exactly match the number of items currently
 * stored, freeing any unused memory.
 * 
 * @param arr Pointer to the dynamic array
 * @return 0 on success, 1 on failure
 */
int dyn_optimize(dyn_array* arr);

/**
 * @brief Get a string at a specific index
 * 
 * Retrieves the string stored at the specified index.
 * 
 * @param arr Pointer to the dynamic array
 * @param pos Index of the item to retrieve
 * @return Pointer to the string at the specified position, or NULL if invalid position
 */
char* dyn_get(dyn_array* arr, size_t pos);

/**
 * @brief Get the first string in the array
 * 
 * @param arr Pointer to the dynamic array
 * @return Pointer to the first string, or NULL if array is empty
 */
char* dyn_front(dyn_array* arr);

/**
 * @brief Get the last string in the array
 * 
 * @param arr Pointer to the dynamic array
 * @return Pointer to the last string, or NULL if array is empty
 */
char* dyn_back(dyn_array* arr);

/**
 * @brief Insert a string at a specific position
 * 
 * Inserts a new string at the specified position, shifting existing elements
 * to the right and automatically resizing if needed.
 * 
 * @param arr Pointer to the dynamic array
 * @param pos Index to insert at
 * @param item String to insert (copied)
 * @return 0 on success, 1 if resize failed, 2 if invalid position
 */
int dyn_insert(dyn_array* arr, size_t pos, char item[]);

/**
 * @brief Add a string to the end of the array
 * 
 * Appends a new string to the end of the array, automatically resizing if
 * needed.
 * 
 * @param arr Pointer to the dynamic array
 * @param item String to add (copied)
 * @return 0 on success, 1 if resize failed
 */
int dyn_push(dyn_array* arr, char item[]);

/**
 * @brief Remove and return the last string from the array
 * 
 * Removes the last string from the array and returns a pointer to it.
 * 
 * @param arr Pointer to the dynamic array
 * @return Pointer to the removed string, or NULL if array is empty
 * 
 * @note The caller is responsible for freeing the returned string
 */
char* dyn_pop(dyn_array* arr);

/**
 * @brief Remove the first occurrence of a specific string
 * 
 * Searches for the first occurrence of the specified string and removes it.
 * 
 * @param arr Pointer to the dynamic array
 * @param item String to remove
 * @return 0 on success, 1 if string not found
 */
int dyn_remove_string(dyn_array* arr, char item[]);

/**
 * @brief Remove a string at a specific index
 * 
 * Removes the string at the specified index and shifts remaining elements to
 * the left.
 * 
 * @param arr Pointer to the dynamic array
 * @param index Index of the item to remove
 * @return 0 on success, 1 if invalid index
 */
int dyn_remove_index(dyn_array* arr, size_t index);

/**
 * @brief Remove all items from the array
 * 
 * Removes and frees all strings in the array, resetting it to its initial empty
 * state with default capacity.
 * 
 * @param arr Pointer to the dynamic array
 * @return 0 on success
 */
int dyn_clear(dyn_array* arr);

/**
 * @brief Destroy the dynamic array and free all memory
 * 
 * Frees all memory associated with the dynamic array, including all stored
 * strings and the array structure itself. The pointer becomes invalid after
 * this call.
 * 
 * @param arr Pointer to the dynamic array to destroy
 */
void dyn_destroy(dyn_array* arr);

#endif