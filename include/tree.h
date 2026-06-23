#ifndef TREE_H
#define TREE_H

#include <stdbool.h>
#include <stddef.h>

typedef struct node node;
typedef node *tree;

struct node
{
    int val;
    tree left;
    tree right;
};

tree tree_create_empty(void);

tree tree_build(int val, tree left, tree right);
void tree_destroy(tree t);

int tree_value(tree t);
tree tree_left(tree t);
tree tree_right(tree t);

bool tree_is_empty(tree t);

bool tree_insert(tree *t, int val);
bool tree_remove(tree *t, int val);

void tree_print(tree t);
int tree_max_level(tree t);

#endif
