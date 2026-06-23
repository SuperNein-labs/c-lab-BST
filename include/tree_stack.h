#ifndef TREE_STACK_H
#define TREE_STACK_H

#include <stdbool.h>
#include <stddef.h>
#include "tree.h"

typedef struct
{
    tree *data;
    size_t size;
    size_t capacity;
} tree_stack;

void tree_stack_init(tree_stack *s);

void tree_stack_push(tree_stack *s, tree node);
tree tree_stack_pop(tree_stack *s);

bool tree_stack_is_empty(const tree_stack *s);

void tree_stack_destroy(tree_stack *s);

#endif