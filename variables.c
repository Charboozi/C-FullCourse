#include <stdio.h>
#include <stdbool.h> // bool, true, false
#include <stdint.h> // fixe-width integer types (int32_t etc.)
#include <limits.h> // INT_MAX, etc.

/*  ========================================================================
    SECTION 1: BASIC VARIABLE DECLARATION & INITIALIZATION
    ========================================================================

    - "Declaration": tells the compiler the variable exists and its type.
    - "Definition": actually allocates storage (memory) for it.
      In C, a declaration with no 'extern' and with an initializer is a
      definition. A file-scope declaration without 'extern' is a tentative
      definition (more later).
*/

void basic_variables_demo(void) {
    // Basic local variables (automatic storage duration)
    int a;          // declaration + definition, uninitialized (INDTERMINATE VALUE)
    int b = 10;     // declaration + definition, initialized

    // It's good practice to *always* initialize locals
    int c = 0;

    // Different basic types
    char ch = 'A';          // usually 1 byte, can be signed or unsigned (implementation-defined)
    float f = 3.14f;        // single-precision float
    double d = 3.14159265;  // double-precision

    // Mixed initialization
    int x = 1, y = 2, z = 3;

    // Printing them (note: 'a' is uninitialized, using it is UNDEFINED BEHAVIOR)
    // printf("a=%d\n", a); // DON'T DO THIS. a has indeterminate value.
    printf("b=%d, c=%d, ch=%c, f=%f, d=%fl\n", b, c, ch, f, d);

    // Booleans (from <stdbool.h>)
    bool flag = true;           // bool is actually _Bool behind the scenes
    printf("flag=%d\n", flag);   // prints 1 for true, 0 for false
}

/*  ========================================================================
    SECTION 2: SCOPE – WHERE A VARIABLE IS VISIBLE
    ========================================================================

    - Block scope: inside { ... } (if, while, functions, etc.)
    - File scope: declared outside any function
    - Function prototype scope: parameters inside function declarations
*/

int file_scope_var = 42; // file scope (global variable, external linkage by default)

void scope_demo_inner_block(void) {
    int outer = 10;  // in function scope (block scope of entire function)

    if (outer > 5) {
        int inner = 20;  // only visible inside this 'if' block
        printf("outer=%d, inner=%d\n", outer, inner);
    }

    // inner is not visible here:
    // printf("%d\n", inner); // ERROR: inner not in scope

    // However, we can create a new variable named 'inner' in this scope:
    int inner = 30;
    printf("inner (outer block)=%d\n", inner);
}

/*  ========================================================================
    SECTION 3: SHADOWING (ONE NAME HIDES ANOTHER)
    ========================================================================

    Shadowing: a variable in an inner scope has the same name as a variable
    in an outer scope. The inner one "hides" the outer one.
*/

int shadows_global = 100;

void shadow_demo(void) {
    int shadow_global = 200; // local shadows the global with the same name

    printf("shadow_global (local) = %d\n");

    // To refer to the global (file-scope) one from here, you need a trick:
    // There is no '::' operator in C. Usually, you avoid shadowing to
    // reduce confusion.
    // One workaround is to use a different name for the global or local.
}

/*  ========================================================================
    SECTION 4: STORAGE DURATION
    ========================================================================

    4 kinds in C:
    1) automatic   – usually local variables (inside blocks), lifetime is the block.
    2) static      – exists for the entire program run (globals, static locals).
    3) thread      – one instance per thread (with _Thread_local / thread_local).
    4) allocated   – via dynamic memory (malloc/free), not directly a "variable",
                     but important to understand variable pointers to heap memory.

    We’ll focus on automatic and static here.
*/

void storage_duration_demo(void) {
    // AUTOMATIC storage duration (typical local variables)
    int automatic_local = 0; // created when function is called, destroyed on return

    // STATIC local variable – created once, lives for entire program
    static int static_local = 0;

    automatic_local++;
    static_local++;

    printf("automatic_local=%d, static_local=%d", automatic_local, static_local);
    // Each call:
    //   automatic_local starts at 0 -> print 1, then 1 -> print 1 again, etc.
    //   static_local persists value between calls -> 1, 2, 3, ...
}

/*  ========================================================================
    SECTION 5: LINKAGE – WHERE IS A NAME KNOWN ACROSS FILES?
    ========================================================================

    - No linkage: local variables (block scope) are not visible outside the block.
    - External linkage: globals (file-scope without 'static') visible across translation units.
    - Internal linkage: file-scope with 'static' visible only in this translation unit.

    Imagine we have two .c files:
        a.c and b.c
    Here we only show what would go in a single file with comments.
*/

// External LLINKAGE
int global_external = 1; // can be used from other .c files via 'extern int global_external;'

// INTERNAL LINKAGE
static int global_internal = 2; // only visible within this .c file

void linkage_demo(void) {
    printf("global_external=%d, global_internal=%d\n",
           global_external, global_internal);
}

/*  ========================================================================
    SECTION 6: EXTERN & TENTATIVE DEFINITIONS
    ========================================================================

    - 'extern' declares a variable that is defined elsewhere.
    - A file-scope declaration without 'extern' and without initializer is a
      "tentative definition", meaning:
        int x;  // if no other definition of x, this becomes a definition with value 0.
    - There must be EXACTLY one definition with storage (or multiple tentative
      definitions that the linker merges) across all translation units.
*/

// Suppose this is in "file1.c"
int tentative_var;          // tentative definition (value will be 0 if no other initializer)
int another_tentative_var;  // also tentative

// Suppose this is in "file2.c"
// extern int tentative_var; // just a declaration, no storage allocated here

// With initializer, this is an actual definition, not tentative:
int defined_var = 123;

// You generally use 'extern' in headers:
extern int some_external_var; // assumes 'some_external_var' is defined in some .c

/*  ========================================================================
    SECTION 7: CONST VARIABLES
    ========================================================================

    - 'const' = read-only (you promise not to modify it via that name).
    - At file scope, 'const' often gets internal linkage by default in C,
      depending on the compiler, unless also marked 'extern'.
*/

void const_demo(void) {
    const int ci = 10;
    // ci = 20; // ERROR: assigning to const

    int x = 5;
    const int *ptr_to_const_int = &x; // pointer to const int (can't modify *ptr via this pointer)
    //*ptr_to_const_int = 6; // ERROR

    int *const const_ptr = &x; // const pointer (the pointer itself can't change)
    *const_ptr = 7;           // OK: value of x changes
    // const_ptr = &y;   // ❌ ERROR: assignment of read-only variable ‘const_ptr’

    const int *const const_ptr_to_const_int = &x; // both pointer and pointed value "const" via this name
}

/*  ========================================================================
    SECTION 8: VOLATILE VARIABLES (ADVANCED / HARD)
    ========================================================================

    - 'volatile' tells the compiler:
      "This variable can change in ways the compiler cannot see (e.g., hardware,
       signal handlers, other threads). Do NOT optimize away reads/writes."
    - It prevents some optimizations, but DOES NOT make things thread-safe.
*/

volatile int hw_status_register; // imagine this is memory-mapped hardware

void volatile_demo(void) {
    // The compiler must actually read 'hw_status_register' from memory each time,
    // not cache it in a register and assume it doesn't change.
    while ((hw_status_register & 0x01) == 0) {
        // wait for status bit 0 to become set
    }

    // Now hardware bit 0 is set
}


/*  ========================================================================
    SECTION 9: RESTRICT (C99) – POINTER-RELATED BUT IMPORTANT FOR VARIABLES
    ========================================================================

    - 'restrict' is a promise about pointer aliasing:
      A 'restrict'-qualified pointer is the only way to access the object it points to
      for the lifetime of that pointer.
    - Helps compiler optimize, but MISUSING it causes UB (undefined behavior).
*/

void add_arrays(int *restrict dst, const int *restrict src1,
                const int *restrict src2, size_t n) {
    // 'dst', 'src1', 'src2' must NOT alias each other (point to overlapping memory)
    for (size_t i = 0; i < n; ++i) {
        dst[i] = src1[i] + src2[i];
    }
}

/*  ========================================================================
    SECTION 10: INTEGER TYPES & COMMON PITFALLS
    ========================================================================

    - Integer family: char, short, int, long, long long (+ unsigned variants)
    - Sizes are implementation-defined:
        sizeof(char)       == 1
        sizeof(short)      >= 2
        sizeof(int)        >= 2
        sizeof(long)       >= 4
        sizeof(long long)  >= 8
    - Signed overflow is UNDEFINED BEHAVIOR.
    - Unsigned overflow is well-defined modulo 2^N (wraparound).
*/

void integer_demo(void) {
    printf("sizeof(char)      = %zu\n", sizeof(char));
    printf("sizeof(short)     = %zu\n", sizeof(short));
    printf("sizeof(int)       = %zu\n", sizeof(int));
    printf("sizeof(long)      = %zu\n", sizeof(long));
    printf("sizeof(long long) = %zu\n", sizeof(long long));

    int max_int = INT_MAX;
    printf("INT_MAX = %d\n", max_int);

    // Signed overflow example (DON'T DO THIS: UB)
    // int overflow = INT_MAX + 1; // undefined behavior

    // Unsigned overflow is defined:
    unsigned int u = 0u;
    u = u - 1u; // wraps around to UINT_MAX
    printf("u after underflow (wrap) = %u\n", u);

    // signed/unsigned comparison pitfall:
    int si = -1;
    unsigned int ui = 1;

    if (si < ui) {
        printf("si < ui\n");
    } else {
        printf("si >= ui\n");
    }
    // BE CAREFUL: signed int may be converted to unsigned for comparison,
    // leading to surprising results. Prefer same signedness in comparisons.
}

/*  ========================================================================
    SECTION 11: FIXED-WIDTH INTEGERS (int32_t, uint64_t, etc.)
    ========================================================================

    - From <stdint.h>, types like int8_t, uint16_t, int32_t, uint64_t, etc.
    - Very useful when you need specific bit-widths (e.g., network protocols,
      file formats, embedded).
*/

void fixed_width_integers_demo(void) {
    int32_t a = 123;
    uint64_t b = 456;

    printf("int32_t a = %d, uint64_t b = %llu\n",
           a, (unsigned long long)b);
}

/*  ========================================================================
    SECTION 12: FLOATING POINT VARIABLES – PRECISION & PITFALLS
    ========================================================================

    - float: typically 32-bit, ~7 decimal digits of precision
    - double: typically 64-bit, ~15-16 decimal digits
    - long double: implementation-defined, often 80-bit on x86.
    - Floating point arithmetic is inexact; avoid equality comparisons.
*/

void float_demo(void) {
    float f1 = 0.1f;
    float f2 = 0.2f;
    float sum = f1 + f2;

    printf("0.1f + 0.2f = %.9f\n", sum); // may not be exactly 0.300000000

    // Instead of direct equality:
    // if (sum == 0.3f) { ... }  // may fail
    // Use an epsilon comparison:
    float target = 0.3f;
    float eps = 1e-6f;
    if (sum > target - eps && sum < target + eps) {
        printf("sum approximately 0.3\n");
    }
}

/*  ========================================================================
    SECTION 13: GLOBAL VARIABLES VS LOCAL VARIABLES
    ========================================================================

    - Globals: file-scope variables, accessible from many functions.
    - Locals: declared in functions/blocks, limited scope.
    - Globals are easy but can make code harder to reason about and test.
*/

int global_counter = 0; // global variable

void increment_global(void) {
    global_counter++;
}

void global_vs_local_demo(void) {
    int local_counter = 0;
    increment_global();
    increment_global();
    local_counter++;
    printf("global_counter=%d, local_counter=%d\n",
           global_counter, local_counter);
}

/*  ========================================================================
    SECTION 14: PARAMETERS AS VARIABLES
    ========================================================================

    - Function parameters are also variables (with automatic storage).
    - They have function scope (only visible inside the function).
*/

int add(int x, int y) { // x and y are parameters (variables)
    return x + y;
}

/*  ========================================================================
    SECTION 15: VARIABLE INITIALIZATION RULES
    ========================================================================

    - File-scope variables without explicit initializer are zero-initialized.
    - Static storage duration variables (global or local static) are
      zero-initialized if not explicitly initialized.
    - Automatic local variables WITHOUT initializer have indeterminate values.
*/

int global_uninitialized;   // guaranteed to be 0 (or all-bits-zero)
static int static_uninitialized; // also 0

void initialization_demo(void) {
    int local_uninitialized;   // INDTERMINATE VALUE! (garbage)
    static int static_local;   // 0 (since static storage duration)

    printf("global_uninitialized=%d\n", global_uninitialized);
    printf("static_uninitialized=%d\n", static_uninitialized);
    printf("static_local=%d\n", static_local);
    // printf("local_uninitialized=%d\n", local_uninitialized); // UB: don't do this
}

/*  ========================================================================
    SECTION 16: COMPOUND LITERALS (C99) – ADVANCED BUT USEFUL
    ========================================================================

    - Syntax: (type){ initializer_list }
    - Creates an unnamed object with the given type and initializer.
*/

void compound_literal_demo(void) {
    int *p = (int[]){1, 2, 3, 4}; // temporary array of 4 ints (block scope) (no name, only pointer)
    printf("p[0]=%d, p[1]=%d\n", p[0], p[1]);

    // You can also use them with structs (see struct section if you have one).
}

/*  ========================================================================
    SECTION 17: VARIABLE LENGTH ARRAYS (VLAs, C99) – CAREFUL
    ========================================================================

    - Arrays where size is not a compile-time constant, but known at run-time.
    - Only allowed with automatic storage duration (not static/global).
    - Optional in C11 and later; some compilers disable them.
*/

// My compiler doesnt allow VLA
void vla_demo(int n) {
    if (n <= 0 || n > 1000000) {
        printf("n out of range\n");
        return;
    }

    // int vla[n]; // VLA: size determined at run-time

    for (int i = 0; i < n; ++i) {
        //vla[i] = i;
    }

   // printf("vla[0]=%d, vla[%d]=%d\n", vla[0], n - 1, vla[n - 1]);
}

/*  ========================================================================
    SECTION 18: THREAD-LOCAL STORAGE (_Thread_local / thread_local)
    ========================================================================

    - Each thread gets its own instance of a variable.
    - In C11: _Thread_local keyword.
    - Some compilers also support 'thread_local' (C++11 and extensions in C).
*/

_Thread_local int thread_local_counter = 0; // C11 thread-local variable

void thread_local_demo(void) {
    thread_local_counter++;
    printf("thread_local_counter=%d\n", thread_local_counter);
    // Each thread calling this function will see its own counter.
}


/*  ========================================================================
    SECTION 19: _Atomic VARIABLES (C11) – BRIEF MENTION
    ========================================================================

    - _Atomic type specifier for atomic operations (lock-free if possible).
    - Designed for multi-threaded code.
    - You need <stdatomic.h> and proper memory order usage in serious code.
    - Here we only show a very simple example.
*/

#if __STDC_VERSION__ >= 201112L
#include <stdatomic.h>

_Atomic int atomic_counter = 0;

void atomic_demo(void) {
    atomic_fetch_add(&atomic_counter, 1);
    printf("atomic_counter=%d\n", atomic_load(&atomic_counter));
}
#else
// If C11 atomics not available, we just stub this.
void atomic_demo(void) {
    printf("Atomics not supported in this C standard version.\n");
}
#endif

/*  ========================================================================
    SECTION 20: REGISTER (LEGACY / MOSTLY HISTORICAL)
    ========================================================================

    - 'register' keyword used to suggest storing a variable in a CPU register.
    - Modern compilers are smarter; 'register' is mostly ignored or deprecated.
*/

void register_demo(void) {
    register int fast = 0; // just a hint to the compiler (often ignored)
    fast++;
    printf("fast=%d\n", fast);
}

/*  ========================================================================
    SECTION 21: MACROS VS VARIABLES (JUST TO CONTRAST)
    ========================================================================

    - Macros are replaced by the preprocessor, not real variables.
    - They have no type, no storage, and can lead to nasty bugs if misused.
*/

#define PI_MACRO 3.14159265358979323846

void macro_vs_variable_demo(void) {
    const double pi_const = 3.14159265358979323846; // proper typed variable
    printf("PI_MACRO=%f, pi_const=%f\n", PI_MACRO, pi_const);
}


/*  ========================================================================
    SECTION 22: BEST PRACTICES FOR VARIABLES (AS COMMENTS)
    ========================================================================

    - Prefer local variables over globals.
    - Initialize variables when you declare them (especially locals).
    - Keep variable scope as small as possible.
    - Avoid shadowing (using same name in inner scopes).
    - Use const wherever possible to express intent & avoid accidental changes.
    - Use fixed-width integer types when size matters (int32_t, uint64_t, ...).
    - Beware signed/unsigned mix and overflows.
    - Avoid relying on uninitialized values (UB).
    - For multithreading:
        - volatile IS NOT a synchronization mechanism.
        - Use atomics or proper synchronization primitives.
*/

/*  ========================================================================
    SECTION 23: MAIN FUNCTION – CALLING DEMOS
    ======================================================================== */

int main(void) {
    // printf("=== Basic variables demo ===\n");
    // basic_variables_demo();

    // printf("\n=== Scope demo ===\n");
    // scope_demo_inner_block();

    // printf("\n=== Shadow demo ===\n");
    // shadow_demo();

    // printf("\n=== Storage duration demo (call 3 times) ===\n");
    // storage_duration_demo();
    // storage_duration_demo();
    // storage_duration_demo();

    // printf("\n=== Linkage demo ===\n");
    // linkage_demo();

    // printf("\n=== const demo ===\n");
    // const_demo();

    // printf("\n=== volatile demo (NOT actually using hardware here) ===\n");
    // // volatile_demo(); // not called because hw_status_register is not real HW

    // printf("\n=== restrict demo ===\n");
    // int dst[3], src1[3] = {1, 2, 3}, src2[3] = {10, 20, 30};
    // add_arrays(dst, src1, src2, 3);
    // printf("dst = %d, %d, %d\n", dst[0], dst[1], dst[2]);

    // printf("\n=== integer demo ===\n");
    // integer_demo();

    // printf("\n=== fixed width demo ===\n");
    // fixed_width_integers_demo();

    // printf("\n=== float demo ===\n");
    // float_demo();

    // printf("\n=== global vs local demo ===\n");
    // global_vs_local_demo();

    // printf("\n=== initialization demo ===\n");
    // initialization_demo();

    // printf("\n=== compound literal demo ===\n");
    // compound_literal_demo();

    // printf("\n=== VLA demo (n=5) ===\n");
    // vla_demo(5);

    // printf("\n=== thread-local demo ===\n");
    // thread_local_demo();

    printf("\n=== atomic demo ===\n");
    atomic_demo();

    // printf("\n=== register demo ===\n");
    // register_demo();

    // printf("\n=== macro vs variable demo ===\n");
    // macro_vs_variable_demo();

    // printf("\n=== Done. ===\n");
    return 0;
}