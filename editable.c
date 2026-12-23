#pragma once

#include <string.h>
#include <stdlib.h>
#include <stddef.h>
#include <assert.h>

#include "mylib.h"

#define st_varsSIZE 8

/*!REMOVENEXT*/
#define TYPE int

/*!START*/
/*!ADD*//*#define STACK_DECLARE(TYPE, NAME)*/
typedef TYPE __STACK__type;

typedef struct __STACK__ {
    __STACK__type *mem_start;
    size_t       cur_size;
    size_t       max_size;
    int          status;
} __STACK__;
typedef __STACK__* NAME;

NAME  __STACK__create        (void);
void  __STACK__destroy       (NAME s);
TYPE *__STACK__push          (NAME s, TYPE elem);
TYPE  __STACK__pop           (NAME s);
TYPE *__STACK__after_top_ptr (NAME s);
void  __STACK__resize        (NAME s, size_t new_size);
/*!END*/ // removing extra '\'
TYPE *__STACK__by_ind        (NAME s, size_t ind)/*!REMOVE*/; // removing the trailing ';'








/*!START*/
/*!ADD*//*#define STACK_IMPL(TYPE, NAME)*/
void __STACK__destroy(NAME s) {
    assert(s != NULL);
    free(s->mem_start);
    free(s);
}

__STACK__type *__STACK__after_top_ptr(NAME s) {
    assert(s != NULL);
    return s->mem_start + s->cur_size;
}

NAME __STACK__create(void) {
    NAME s = (NAME)safe_calloc(1, sizeof(__STACK__));

    s->mem_start = (__STACK__type*)safe_calloc(st_varsSIZE, sizeof(__STACK__type));
    s->cur_size  = 0;
    s->max_size  = st_varsSIZE;

    return s;
}

void __STACK__resize(NAME s, size_t new_size) {
    assert(s != NULL);

    if (new_size < 1) new_size = 1;

    size_t copy_count = (new_size < s->cur_size)
                      ? new_size
                      : s->cur_size;

    __STACK__type *new_ptr = (__STACK__type*)safe_calloc(new_size, sizeof(__STACK__type));
    memcpy(new_ptr, s->mem_start, copy_count * sizeof(__STACK__type));
    free(s->mem_start);

    s->mem_start = new_ptr;
    s->max_size  = new_size;
    s->cur_size  = copy_count;
}

__STACK__type *__STACK__push(NAME s, __STACK__type elem) {
    assert(s != NULL);

    if (s->cur_size >= s->max_size) {
        size_t new_size = s->max_size ? s->max_size * 2 : 1;
        __STACK__resize(s, new_size);
    }

    __STACK__type *slot = __STACK__after_top_ptr(s);
    *slot = elem;
    s->cur_size++;
    return slot;
}

__STACK__type __STACK__pop(NAME s) {
    assert(s != NULL);

    if (s->cur_size == 0) {
        return (__STACK__type){0};
    }

    s->cur_size--;
    return s->mem_start[s->cur_size];
}

__STACK__type *__STACK__by_ind(NAME s, size_t ind) {
    assert(s != NULL);
    assert(ind < s->cur_size);
    return &s->mem_start[ind];
/*!END*/ // removing extra '\'
}
