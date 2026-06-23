#include "vector.h"
#include <stdlib.h>

vector vec_init()
{
    vector v;
    v.size = 0;
    v.body_size = 0;
    v.body = NULL;
    return v;
}

void vec_destroy(vector *v)
{
    free(v->body);
    v->body = NULL;
    v->size = 0;
    v->body_size = 0;
}

int vec_size(vector *v)
{
    return v->size;
}

int vec_get(vector *v, int i)
{
    return v->body[i];
}

void vec_set(vector *v, int i, double val)
{
    v->body[i] = val;
}

void vec_resize(vector *v, int new_size)
{
    if (new_size > v->body_size)
    {
        v->body = (int *)realloc(v->body, new_size * sizeof(double));
        v->body_size = new_size;
    }

    for (int i = v->size; i < new_size; i++)
    {
        v->body[i] = 0;
    }

    v->size = new_size;
}

void vec_push(vector *v, double val)
{
    if (v->size >= v->body_size)
    {
        int new_capacity = (v->body_size == 0) ? 1 : v->body_size * 2;
        v->body = (int *)realloc(v->body, new_capacity * sizeof(double));
        v->body_size = new_capacity;
    }

    v->body[v->size] = val;
    v->size++;
}

int vec_pop(vector *v)
{
    if (v->size == 0)
        return 0.0;

    return v->body[--v->size];
}
