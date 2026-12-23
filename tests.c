

#include "stack_single.h"
#include <assert.h>

STACK_DECLARE(int, st_ints);
STACK_IMPL(int, st_ints);



int main(void){

    int data[] = {1,2,3,4,5,6,7,8,9,0,10,11,4,5,6,7,2,4,7,0,3,6,9,4,8};
    size_t elems = sizeof(data) / sizeof(int);

    st_ints stack = st_ints_create();

    for(size_t i = 0; i < elems; i++){
        st_ints_push(stack, data[i]);
    }

    for(size_t i = 0; i < elems; i++){
        assert(st_ints_pop(stack) == data[elems-1-i]);
    }

    st_ints_destroy(stack);
    fprintf(stdout, "Test passed!\n");
}