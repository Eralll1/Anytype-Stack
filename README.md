# Anytype stack 

Not so simple stack implementation. Allows multiple stacks of different types at the same moment. <br>
Can be used as a vector too.

## Compilation

You can preprocess it with 
```bash
python3 editor.py -i editable.c -o stack_single.h
```

## Usage

`STACK_DECLARE` should be placed in the header, as it contains type and prototypes. <br>
`STACK_IMPL` should be placed once in some .c file, as it contains function implementations. <br>
Here is an example:
```C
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
```

## Editing

There is no both clean and nice to use way to make a container in C. The nice to use one was chosen, so the source file is just to giant defines. It is not editable or readable in any way, so [editable.c](editable.c) is created.

[editable.c](editable.c) Is a valid .c file with implementations for int (can be changed easly), so a linter can parse it and human can read and edit it.

There are some special comments, that have form of `/*! ... */`
| Comment | What it does | Example |
| ------- | ------------ | ------- |
| `/*!REMOVE*/` | Removes everything after it| `*!REMOVE*/;\n` -> ` \n`
| `/*!ADD*//*TEXT*/` | Unwraps `TEXT` from comments| `/*!ADD*//*#define STACK_IMPL(TYPE, NAME)*/` -> `#define STACK_IMPL(TYPE, NAME)` |
| `/*!START*/` | Skip this line and add `\` at the end of lines until END | |
| `/*!END*/` | Skip this line and stops `\` | |
| `/*!REMOVENEXT*/` | Skips this and the next line | |