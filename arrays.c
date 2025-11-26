/*
    =================================================================================================
    C ARRAYS – COMPLETE GUIDE IN ONE CODE FILE
    =================================================================================================
    This file covers EVERYTHING about arrays in C:
        - declaration & initialization
        - memory layout
        - indexing rules
        - multidimensional arrays
        - pointer decay
        - relationship between arrays & pointers
        - array bounds (UB cases)
        - array passing to functions
        - const correctness with arrays
        - VLA (variable length arrays)
        - arrays of structs
        - arrays of pointers
        - string arrays (char[])
        - sizeof tricks
        - iteration patterns
        - designated initializers
        - memcpy/memmove for arrays
        - array slicing techniques (C-style)
        - compound literals
    Everything explained ONLY through comments inside code.
*/

#include <stdio.h>
#include <string.h>
#include <stddef.h>

/*
    =================================================================================================
    SECTION 1: ARRAY BASICS
    =================================================================================================
    Syntax:
        type name[size];

    Notes:
        - size must be a compile-time constant for regular arrays (unless VLA).
        - Index starts at 0.
        - Accessing out-of-bounds = undefined behavior.
*/

void basic_array_demo(void) {
    int a[5] = {1, 2, 3, 4, 5};

    printf("a[0] = %d", a[0]);
    printf("a[4] = %d\n", a[4]);

    // UB example (NEVER DO THIS):
    // a[5] = 100; // out of bounds
}

/*
    =================================================================================================
    SECTION 2: PARTIAL INITIALIZATION & ZEROING RULE
    =================================================================================================
    If fewer initializers are provided:
        - Remaining elements = 0
*/

void partial_init_demo(void) {
    int arr[5] = {1, 2}; // rest are 0

    for (int i = 0; i < 5; i++) {
        printf("arr[%d] = %d", i, arr[i]);
    }

    // Full zero initialization:
    int arr2[5] = {0};
    for (int i = 0; i < 5; i++) {
        printf("arr2[%d] = %d\n", i, arr2[i]);
    }
}

/*
    =================================================================================================
    SECTION 3: DESIGNATED INITIALIZERS
    =================================================================================================
    Useful for setting specific indexes.
*/

void designated_init_demo(void) {
    int a[10] = {
        [0] = 100,
        [5] = 555,
        [9] = 999
    };

    for (int i = 0; i < 10; i++) {
        printf("a[%d] = %d\n", i, a[i]);
    }
}
/*
    =================================================================================================
    SECTION 4: ARRAY MEMORY LAYOUT
    =================================================================================================
    - Arrays are contiguous in memory.
    - a[i] is equivalent to *(a + i).
*/

void memory_layout_demo(void) {
    int a[4] = {10, 20, 30, 40};

    printf("&a[0] = %p\n", (void*)&a[0]);
    printf("&a[1] = %p\n", (void*)&a[1]);

    // Pointer arithmetic:
    printf("*(a + 2) = %d\n", *(a + 2));
}


/*
    =================================================================================================
    SECTION 5: POINTER DECAY
    =================================================================================================
    - In most expressions, array name "a" decays to pointer to first element (int*).
    - But sizeof(a) does NOT decay.
*/

void pointer_decay_demo(void) {
    int a[5] = {1,2,3,4,5};

    int *p = a; // decay: a -> &a[0]

    printf("p[0] = %d\n", p[0]);

    // Notice the difference:
    printf("sizeof(a) = %zu bytes\n", sizeof(a)); // full array = 5 * 4 = 20
    printf("sizeof(p) = %zu bytes\n", sizeof(p)); // pointer size (usually 8 on 64-bit)
}

/*
    =================================================================================================
    SECTION 6: PASSING ARRAYS TO FUNCTIONS
    =================================================================================================
    Arrays always decay to pointers when passed to functions.
    These signatures are equivalent:
        void f(int a[]);
        void f(int a[10]);
        void f(int *a);
*/

void print_array(int a[], int n) {
    for (int i = 0; i < n; i++)
        printf("%d ", a[i]);
    printf("\n");
}

void array_function_demo(void) {
    int nums[4] = {9,8,7,6};
    print_array(nums, 4); // nums decays to int*
}

/*
    =================================================================================================
    SECTION 7: CONSTANT POINTER FOR ARRAY INPUT
    =================================================================================================
    - A function should often use "const int a[]" when it does NOT modify the array.
*/

void print_const_array(const int a[], int n) {
    for (int i = 0; i < n; i++)
        printf("%d ", a[i]);
    printf("\n");
}

/*
    =================================================================================================
    SECTION 8: MULTIDIMENSIONAL ARRAYS
    =================================================================================================
    Example:
        int m[3][4];
    This is a contiguous block of 3 * 4 integers.
*/

void multidimensional_demo(void) {
    int m[2][3] = {
        {1,2,3},
        {4,5,6}
    };

    printf("m[1][2] = %d\n", m[1][2]);

    // memory is contiguous:
    printf("&m[0][0] = %p\n", (void*)&m[0][0]);
    printf("&m[0][1] = %p\n", (void*)&m[0][1]);
}

/*
    =================================================================================================
    SECTION 9: PASSING MULTIDIMENSIONAL ARRAYS TO FUNCTIONS
    =================================================================================================
    - Only last dimension must be known.
    In compiler m[r][c] = address = base + (r * row_size + c) * sizeof(int)
    We need to give it row size
*/

void print_matrix(int m[][3], int rows) {
    for (int r = 0; r < rows; r++) {
        for (int c = 0; c < 3; c++)
            printf("%d ", m[r][c]);
        printf("\n");
    }
}

void matrix_function_demo(void) {
    int m[2][3] = {{1,2,3},{4,5,6}};
    print_matrix(m, 2);
}

/*
    =================================================================================================
    SECTION 10: STRINGS ARE CHAR ARRAYS
    =================================================================================================
    "hello" is stored as:
         {'h','e','l','l','o','\0'}
*/

void string_demo(void) {
    char s1[] = "Hello"; // 6 bytes including '\0'
    char s2[10] = "Hi";  // padded with zeros

    printf("%s\n", s1);
    printf("%s\n", s2);

    printf("sizeof(s1) = %zu\n", sizeof(s1));
    printf("sizeof(s2) = %zu\n", sizeof(s2));
}

/*
    =================================================================================================
    SECTION 11: ARRAYS OF POINTERS
    =================================================================================================
*/

void pointer_array_demo(void) {
    const char *words[3] = {"Apple", "Banana", "Cherry"};

    for (int i = 0; i < 3; i++)
        printf("%s\n", words[i]);
}

/*
    =================================================================================================
    SECTION 12: ARRAYS OF STRUCTS
    =================================================================================================
*/

struct Player {
    int id;
    int score;
};

void array_of_structs_demo(void) {
    struct Player team[3] = {
        {1, 100},
        {2, 150},
        {3, 200}
    };

    printf("Player 2 score = %d\n", team[1].score);
}

/*
    =================================================================================================
    SECTION 14: memcpy / memmove WITH ARRAYS
    =================================================================================================
*/

void memcpy_demo(void) {
    int src[5] = {1,2,3,4,5};
    int dest[5];

    memcpy(dest, src, sizeof(src));

    for (int i = 0; i < 5; i++)
        printf("%d ", dest[i]);
    printf("\n");

    // memmove handles overlap safely
}

/*
    =================================================================================================
    SECTION 15: ARRAY "SLICE" (MANUAL IN C)
    =================================================================================================
    C does NOT support slicing, but you can take pointers to positions.
*/

void slice_demo(void) {
    int a[6] = {10,20,30,40,50,60};

    int *slice = &a[2]; // slice starts at a[2]
    int slice_len = 3;

    printf("Slice: ");
    for (int i = 0; i < slice_len; i++) {
        printf("%d ", slice[i]);
    }
    printf("\n");
}

/*
    =================================================================================================
    SECTION 16: COMPOUND LITERALS WITH ARRAYS
    =================================================================================================
*/

void compound_literal_demo(void) {
    int *p = (int[]){10,20,30,40}; // temporary array
    printf("p[2] = %d\n", p[2]);
}

int main(void) {
    slice_demo();
}


/*
    =================================================================================================
    MAIN – CALL ALL DEMOS
    =================================================================================================
*/

int main(void) {
    // basic_array_demo();
    // partial_init_demo();
    // designated_init_demo();
    // memory_layout_demo();
    // pointer_decay_demo();
    // array_function_demo();
    // print_const_array((int[]){1,2,3}, 3);
    // multidimensional_demo();
    // matrix_function_demo();
    // string_demo();
    // pointer_array_demo();
    // array_of_structs_demo();
    // vla_demo(5);
    // memcpy_demo();
    // slice_demo();
    // compound_literal_demo();
    return 0;
}
