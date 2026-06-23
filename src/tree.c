#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "tree.h"
#include "vector.h"
#include "tree_stack.h"
#include "int_stack.h"

tree tree_create_empty()
{
    return NULL;
}

tree tree_build(int val, tree left, tree right)
{
    tree new_t = malloc(sizeof(node));
    new_t->left = left;
    new_t->right = right;
    new_t->val = val;

    return new_t;
}

void tree_destroy(tree t) 
{
    assert(t != NULL);

    tree_stack s;
    tree_stack_init(&s);
    
    tree_stack_push(&s, t);

    while (!tree_stack_is_empty(&s)) 
    {
        tree current = tree_stack_pop(&s);
        
        if (current->left != NULL) 
        {
            tree_stack_push(&s, current->left);
        }

        if (current->right != NULL) 
        {
            tree_stack_push(&s, current->right);
        }

        free(current);
    }

    tree_stack_destroy(&s);
}

int tree_value(tree t)
{
    assert(t != NULL);
    return t->val;
}

tree tree_left(tree t)
{
    assert(t != NULL);
    return t->left;
}

tree tree_right(tree t)
{
    assert(t != NULL);
    return t->right;
}

bool tree_is_empty(tree t)
{
    return t == NULL;
}

bool tree_insert(tree *t, int val)
{
    tree *curr = t;

    while (*curr != NULL)
    {
        if (val < (*curr)->val)
        {
            curr = &((*curr)->left);
        }
        else if (val > (*curr)->val)
        {
            curr = &((*curr)->right);
        }
        else
        {
            return false;
        }
    }

    tree new_t = (tree)malloc(sizeof(node));
    new_t->val = val;
    new_t->left = NULL;
    new_t->right = NULL;
    *curr = new_t;

    return true;
}

bool tree_remove(tree *t, int val)
{
    tree *curr = t;

    while (*curr != NULL)
    {
        if (val < (*curr)->val)
        {
            curr = &((*curr)->left);
        }
        else if (val > (*curr)->val)
        {
            curr = &((*curr)->right);
        }
        else
        {
            tree del_t = *curr;

            if (del_t->left == NULL)
            {
                *curr = del_t->right;
                free(del_t);
            }
            else if (del_t->right == NULL)
            {
                *curr = del_t->left;
                free(del_t);
            }
            else
            {
                tree *root_link = &(del_t->right);
                while ((*root_link)->left != NULL)
                {
                    root_link = &((*root_link)->left);
                }
                tree root = *root_link;

                del_t->val = root->val;

                *root_link = root->right;
                free(root);
            }
            return true;
        }
    }
    return false;
}

void tree_get_width(tree t, vector *v, int depth) {
    if (t == NULL) 
    {
        return;
    }

    tree_stack node_stack;
    int_stack depth_stack;

    tree_stack_init(&node_stack);
    int_stack_init(&depth_stack);

    tree_stack_push(&node_stack, t);
    int_stack_push(&depth_stack, depth);

    while (!tree_stack_is_empty(&node_stack)) 
    {
        tree current_node = tree_stack_pop(&node_stack);
        int current_depth = int_stack_pop(&depth_stack);

        if (vec_size(v) <= (size_t)current_depth) 
        {
            vec_resize(v, current_depth + 1);
        }

        int count = vec_get(v, current_depth);
        vec_set(v, current_depth, count + 1);

        if (current_node->right != NULL) 
        {
            tree_stack_push(&node_stack, current_node->right);
            int_stack_push(&depth_stack, current_depth + 1);
        }
        if (current_node->left != NULL) 
        {
            tree_stack_push(&node_stack, current_node->left);
            int_stack_push(&depth_stack, current_depth + 1);
        }
    }

    tree_stack_destroy(&node_stack);
    int_stack_destroy(&depth_stack);
}

int tree_max_level(tree t)
{
    if (tree_is_empty(t))
    {
        return -1;
    }

    vector v = vec_init();

    tree_get_width(t, &v, 0);

    int max_level = 0;
    int max_count = vec_get(&v, 0);

    for (int i = 1; i < vec_size(&v); i++)
    {
        int count = vec_get(&v, i);
        if (count > max_count)
        {
            max_count = count;
            max_level = i;
        }
    }

    vec_destroy(&v);
    return max_level;
}

static void print_node(tree t, int depth) {
    for (int i = 0; i < depth; i++) 
    {
        printf("    ");
    }
    printf("%d\n", t->val);
}

void tree_print(tree t) 
{
    if (tree_is_empty(t)) 
    {
        printf("(empty tree)\n");
        return;
    }

    tree_stack node_stack;
    int_stack depth_stack;

    tree_stack_init(&node_stack);
    int_stack_init(&depth_stack);

    tree current = t;
    int current_depth = 0;

    while (current != NULL || !tree_stack_is_empty(&node_stack)) 
    {
        while (current != NULL) 
        {
            tree_stack_push(&node_stack, current);
            int_stack_push(&depth_stack, current_depth);
            
            current = current->right;
            current_depth++;
        }

        current = tree_stack_pop(&node_stack);
        current_depth = int_stack_pop(&depth_stack);

        print_node(current, current_depth);

        current = current->left;
        current_depth++; 
    }

    tree_stack_destroy(&node_stack);
    int_stack_destroy(&depth_stack);
}