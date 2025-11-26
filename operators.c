/*
    =================================================================================================
    C OPERATORS – COMPLETE GUIDE IN ONE CODE FILE
    =================================================================================================
    Covers ALL operator types in C:
        - Arithmetic
        - Increment / Decrement
        - Assignment variants
        - Relational and equality
        - Logical
        - Bitwise
        - Ternary
        - Pointer operators
        - sizeof, alignof, type casts
        - Precedence and associativity
        - Comma operator
        - Short-circuit logic
        - Operator pitfalls (UB cases)
*/

#include <stdio.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdalign.h>

/*
    =================================================================================================
    SECTION 1: BASIC ARITHMETIC OPERATORS
    =================================================================================================
    +   addition
    -   subtraction
    *   multiplication
    /   division (integer division truncates toward zero)
    %   modulus (only for integers)
*/

void arithmetic_demo(void) {
    int a = 7, b = 3;

    printf("a+b = %d\n", a + b);
    printf("a-b = %d\n", a - b);
    printf("a*b = %d\n", a * b);
    printf("a/b = %d (integer division)\n", a / b);
    printf("a%%b = %d\n", a % b); // %% escapes %

    // IMPORTANT: division by zero is undefined behavior
    // int x = a / 0; // UB
}


/*
    =================================================================================================
    SECTION 2: INCREMENT / DECREMENT OPERATORS
    =================================================================================================
    ++a (pre-increment) : increments first, returns new value
    a++ (post-increment): returns old value, increments after
    Same for --a, a--
*/

void inc_dec_demo(void) {
    int x = 5;

    printf("x   = %d\n", x);
    printf("++x = %d\n", ++x); // x becomes 6, returns 6
    printf("x++ = %d\n", x++); // returns 6, x becomes 7
    printf("x   = %d\n", x);

    // Using ++ more than once in a single expression is UB:
    // int n = x++ + x++; // undefined behavior
}

/*
    =================================================================================================
    SECTION 3: ASSIGNMENT OPERATORS
    =================================================================================================
    =   basic assignment
    +=  add and assign
    -=  subtract and assign
    *=  multiply and assign
    /=  divide and assign
    %=  mod and assign
    <<= left shift and assign
    >>= right shift and assign
    &=  bitwise and assign
    |=  bitwise or assign
    ^=  bitwise xor assign
*/

void assignment_demo(void) {
    int x = 10;

    x += 5; // x = 15
    x *= 2; // x = 30
    x -= 7; // x = 23

    printf("x = %d\n", x);

    unsigned int u = 1;
    u <<= 3; // left shift: 1 << 3 = 8
    printf("u = %u\n", u);
}

/*
    =================================================================================================
    SECTION 4: RELATIONAL AND EQUALITY OPERATORS
    =================================================================================================
    <   less than
    >   greater than
    <=  less or equal
    >=  greater or equal
    ==  equal
    !=  not equal
*/

void relational_demo(void) {
    int a = 5, b = 10;

    printf("a < b  = %d\n", a < b);
    printf("a > b  = %d\n", a > b);
    printf("a == b = %d\n", a == b);
    printf("a != b = %d\n", a != b);
}

/*
    =================================================================================================
    SECTION 5: LOGICAL OPERATORS
    =================================================================================================
    &&  logical and      (short-circuits)
    ||  logical or       (short-circuits)
    !   logical not

    Short-circuit:
        - If left side of && is false, right side is NOT evaluated.
        - If left side of || is true, right side is NOT evaluated.
*/

int side_effect(void) {
    printf("side_effect() CALLED\n");
    return 1;
}

void logical_demo(void) {
    int x = 0;

    printf("x && side_effect():\n");
    printf("result = %d\n", x && side_effect()); // right side NOT called

    printf("x || side_effect():\n");
    printf("result = %d\n", x || side_effect()); // right side IS called
}

/*
    =================================================================================================
    SECTION 6: BITWISE OPERATORS
    =================================================================================================
    &   bitwise AND
    |   bitwise OR
    ^   bitwise XOR
    ~   bitwise NOT
    <<  left shift
    >>  right shift (implementation-defined for signed)
*/

void bitwise_demo(void) {
    unsigned int a = 0b1010; // 10
    unsigned int b = 0b1100; // 12

    printf("a & b  = %u\n", a & b);   // AND  -> 1000 (8)
    printf("a | b  = %u\n", a | b);   // OR   -> 1110 (14)
    printf("a ^ b  = %u\n", a ^ b);   // XOR  -> 0110 (6)
    printf("~a     = %u\n", ~a);      // NOT  -> bit inverse
    printf("a << 1 = %u\n", a << 1);  // shift left
    printf("b >> 1 = %u\n", b >> 1);  // shift right
}

/*
    =================================================================================================
    SECTION 7: CONDITIONAL OPERATOR (TERNARY)
    =================================================================================================
    condition ? value_if_true : value_if_false
*/

void ternary_demo(void) {
    int x = 5;
    const char *msg = (x > 0) ? "positive" : "not positive";
    printf("%s\n", msg);
}

/*
    =================================================================================================
    SECTION 8: POINTER OPERATORS
    =================================================================================================
    &   address-of
    *   dereference
    ->  struct pointer access
    .   struct access
*/

struct Player {
    int hp;
    int ammo;
};

void pointer_operators_demo(void) {
    int val = 10;
    int *ptr = &val; // & = address-of

    printf("*ptr = %d\n", *ptr); // * = dereference

    struct Player p = { 100, 30 };
    struct Player *pp = &p;

    printf("p.hp  = %d\n", p.hp);
    printf("pp->hp = %d\n", pp->hp); // -> = pointer struct access
}


/*
    =================================================================================================
    SECTION 9: sizeof AND alignof OPERATORS
    =================================================================================================
    - sizeof returns size in bytes
    - alignof returns type alignment
*/

void size_align_demo(void) {
    printf("sizeof(int) = %zu\n", sizeof(int));
    printf("sizeof(double) = %zu\n", sizeof(double));
    printf("alignof(int) = %zu\n", alignof(int));
}

/*
    =================================================================================================
    SECTION 10: CASTING OPERATOR (type)expression
    =================================================================================================
*/

void cast_demo(void) {
    double d = 5.67;
    int i = (int)d; // truncate
    printf("i = %d\n", i);
}

/*
    =================================================================================================
    SECTION 11: COMMA OPERATOR
    =================================================================================================
    - Evaluates multiple expressions, returns LAST one.
*/

void comma_demo(void) {
    int x;
    x = (printf("A "), printf("B "), 10); // prints A B and x = 10
    printf("\nx = %d\n", x);
}


/*
    =================================================================================================
    SECTION 12: OPERATOR PRECEDENCE & ASSOCIATIVITY 
    =================================================================================================
    From highest to lowest important groups:

    1)   []  ()  .  ->                    (left)
    2)   !  ~  ++  --  + (unary) - (unary)  (right)
    3)   *  /  %                          (left)
    4)   +  -                             (left)
    5)   <<  >>                           (left)
    6)   <  <=  >  >=                     (left)
    7)   ==  !=                           (left)
    8)   &                                (left)
    9)   ^                                (left)
    10)  |                                (left)
    11)  &&                               (left)
    12)  ||                               (left)
    13)  ?:                               (right)
    14)  =  +=  -=  *= ...                (right)
    15)  ,                                (left)

    Parentheses > everything.
*/

/*
    =================================================================================================
    SECTION 13: DANGEROUS/UB OPERATOR CASES
    =================================================================================================

    UB EXAMPLES:
        - x = x++ + x++;          // modifying object multiple times without sequence point
        - i = i++;                // unclear order (UB)
        - shifting by >= bit width
        - division by zero
        - signed overflow
*/

void ub_examples(void) {
    int x = 5;
    // int y = x++ + x++; // UB
    // x = x++;           // UB
    (void)x; // silence unused warning
}

/*
    =================================================================================================
    MAIN – RUN DEMOS
    =================================================================================================
*/

int main(void) {
    // arithmetic_demo();
    // inc_dec_demo();
    // assignment_demo();
    // relational_demo();
    // logical_demo();
    // bitwise_demo();
    // ternary_demo();
    // pointer_operators_demo();
    // size_align_demo();
    // cast_demo();
    // comma_demo();
    // ub_examples();
    return 0;
}