#ifndef INT_STACK_H
#define INT_STACK_H

#include <stdbool.h>
#include <stddef.h>

typedef struct
{
    int *data;
    size_t size;
    size_t capacity;
} int_stack;

void int_stack_init(int_stack *s);

void int_stack_push(int_stack *s, int node);
int int_stack_pop(int_stack *s);

bool int_stack_is_empty(const int_stack *s);

void int_stack_destroy(int_stack *s);

#endif