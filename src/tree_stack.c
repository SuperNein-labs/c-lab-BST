#include <stdlib.h>
#include <stdio.h>
#include <assert.h>
#include "tree_stack.h"

#define INITIAL_CAPACITY 64

void tree_stack_init(tree_stack *s) {
    if (s == NULL) return;
    
    s->capacity = INITIAL_CAPACITY;
    s->size = 0;
    
    s->data = malloc(s->capacity * sizeof(tree));
    assert(s->data);
}

void tree_stack_push(tree_stack *s, tree node) {
    if (s == NULL) return;

    if (s->size >= s->capacity) {
        size_t new_capacity = s->capacity * 2;
        tree *new_data = realloc(s->data, new_capacity * sizeof(tree));
        
        assert(new_data);
        
        s->data = new_data;
        s->capacity = new_capacity;
    }

    s->data[s->size] = node;
    s->size++;
}

tree tree_stack_pop(tree_stack *s) {
    if (s == NULL || s->size == 0) {
        return NULL;
    }
    
    s->size--;
    return s->data[s->size];
}

bool tree_stack_is_empty(const tree_stack *s) {
    if (s == NULL) return true;
    return s->size == 0;
}

void tree_stack_destroy(tree_stack *s) {
    if (s == NULL) return;
    
    if (s->data != NULL) {
        free(s->data);
        s->data = NULL;
    }
    
    s->size = 0;
    s->capacity = 0;
}