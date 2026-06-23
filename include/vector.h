#ifndef VECTOR_H
#define VECTOR_H

typedef struct
{
    int size;
    int body_size;
    int *body;
} vector;

int vec_size(vector *v);
void vec_resize(vector *v, int new_size);

int vec_get(vector *v, int i);
void vec_set(vector *v, int i, double val);

vector vec_init();
void vec_destroy(vector *v);

void vec_push(vector *v, double val);
int vec_pop(vector *v);

#endif