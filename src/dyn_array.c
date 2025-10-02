#include "dyn_array.h"

dyn_array* dyn_init() {
    dyn_array* arr = (dyn_array*) malloc(sizeof(dyn_array));
    if (!arr) {
        return NULL;
    }

    arr->arr = (char**) malloc(INIT_SIZE * sizeof(char*));
    if (!arr->arr) {
        return NULL;
    }

    arr->num_items = 0;
    arr->max_items = INIT_SIZE;

    return arr;
}

int dyn_size(dyn_array* arr) {
    return arr->num_items;
}

int dyn_capacity(dyn_array* arr) {
    return arr->max_items;
}

int dyn_resize(dyn_array* arr, size_t size) {
    char** resized_ptr = (char**) realloc(arr->arr, size * sizeof(char*));
    if (!resized_ptr) {
        return 1;
    }

    arr->arr = resized_ptr;
    return 0;
}

int dyn_optimize(dyn_array* arr) {
    // Return if array is already optimized
    if (arr->num_items == arr->max_items) {
        return 0;
    }

    // Optimize space by removing unneeded memory
    size_t optimized_size = arr->num_items * sizeof(char*);
    char** resized_ptr = (char**) realloc(arr->arr, optimized_size);
    if (!resized_ptr) {
        return 1;
    }

    arr->arr = resized_ptr;
    return 0;
}

char* dyn_get(dyn_array* arr, size_t pos) {
    if (pos > arr->num_items) {
        return NULL;
    }

    return arr->arr[pos];
}

char* dyn_front(dyn_array* arr) {
    if (arr->num_items < 1) {
        return NULL;
    }
    
    return arr->arr[0];
}

char* dyn_back(dyn_array* arr) {
    if (arr->num_items < 1) {
        return NULL;
    }

    return arr->arr[arr->num_items-1];
}

int dyn_insert(dyn_array* arr, size_t pos, char item[]) {
    // Check if the array needs to be resized to accomodate for the new string
    if (arr->num_items >= arr->max_items) {
        size_t resized_size = arr->max_items * 2;
        if (dyn_resize(arr, resized_size)) {
            return 1;
        }
    }

    // Check if inserting in an invalid position
    if (pos > arr->num_items) {
        return 2;
    }

    // Shift elements for new item
    for (int i = arr->num_items; i > pos; i--) {
        arr->arr[i] = arr->arr[i-1];
    }

    arr->arr[pos] = malloc((strlen(item) + 1) * sizeof(char));
    strcpy(arr->arr[pos], item);

    arr->num_items++;

    return 0;
}

int dyn_push(dyn_array* arr, char item[]) {
    // Check if the array needs to be resized to accomodate for the new string
    if (arr->num_items >= arr->max_items) {
        size_t resized_size = arr->max_items * 2;
        if (dyn_resize(arr, resized_size)) {
            return 1;
        }
    }

    arr->arr[arr->num_items] = malloc((strlen(item) + 1) * sizeof(char));
    strcpy(arr->arr[arr->num_items], item);

    arr->num_items++;

    return 0;
}

char* dyn_pop(dyn_array* arr) {
    if (arr->num_items <= 0) {
        return NULL;
    }

    arr->num_items--;
    char* delete_ptr = arr->arr[arr->num_items];

    return delete_ptr;
}

int dyn_remove_string(dyn_array* arr, char item[]) {
    for (int i = 0; i < arr->num_items; i++) {
        if (!strcmp(arr->arr[i], item)) {
            dyn_remove_index(arr, i);
            return 0;
        }
    }

    return 1;
}

int dyn_remove_index(dyn_array* arr, size_t index) {
    if (index >= arr->num_items) {
        return 1;
    }

    free(arr->arr[index]);

    for (int i = index; i < arr->num_items-1; i++) {
        arr->arr[i] = arr->arr[i+1];
    }

    arr->num_items--;

    return 0;
}

int dyn_clear(dyn_array* arr) {
    for (int i = 0; i < arr->num_items; i++) {
        free(arr->arr[i]);
    }
    
    free(arr->arr);

    arr->arr = (char**) malloc(INIT_SIZE * sizeof(char*));
    arr->num_items = 0;
    arr->max_items = INIT_SIZE;

    return 0;
}

void dyn_destroy(dyn_array* arr) {
    for (int i = 0; i < arr->num_items; i++) {
        free(arr->arr[i]);
    }
    
    free(arr->arr);
    free(arr);
}