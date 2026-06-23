#include <stdlib.h>
#include <stdio.h>
#include <assert.h>
#include "int_stack.h"

#define INITIAL_CAPACITY 64

void int_stack_init(int_stack *s) {
    assert(s != NULL);
    
    s->capacity = INITIAL_CAPACITY;
    s->size = 0;
    
    s->data = malloc(s->capacity * sizeof(int));
    assert(s->data);
}

void int_stack_push(int_stack *s, int node) {
    assert(s != NULL);

    if (s->size >= s->capacity) {
        size_t new_capacity = s->capacity * 2;
        int *new_data = realloc(s->data, new_capacity * sizeof(int));
        
        assert(new_data);
        
        s->data = new_data;
        s->capacity = new_capacity;
    }

    s->data[s->size] = node;
    s->size++;
}

int int_stack_pop(int_stack *s) {
    assert(s != NULL);
    assert(!int_stack_is_empty(s));
    
    s->size--;
    return s->data[s->size];
}

bool int_stack_is_empty(const int_stack *s) {
    if (s == NULL) return true;
    return s->size == 0;
}

void int_stack_destroy(int_stack *s) {
    if (s == NULL) return;
    
    if (s->data != NULL) {
        free(s->data);
        s->data = NULL;
    }
    
    s->size = 0;
    s->capacity = 0;
}