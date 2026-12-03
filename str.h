#pragma once
#include <stddef.h> // for size_t
#include <stdint.h> // for uintptr_t
#include <stdlib.h> // for exit, EXIT_FAILURE, malloc

char *cpy(char *restrict dst, char const *restrict src);

size_t len(char const *s);

constexpr size_t N = WIDTH; // Passed in with -D

// Ensure that N is a power of 2
static_assert(N > 0 && !(N & (N - 1)), "Width must be a power of 2!");

static inline bool is_aligned(void const *p) {
    return !((uintptr_t)p % N);
}

static inline bool contains_zero_in_first_n(char const *p) {
    // No early return because this can't be vectorized with an early return.
    auto result = false;
    for (typeof_unqual(N) i = 0; i < N; i++) {
        result |= !(p[i]);
    }
    return result;
}

static inline void *xmalloc(size_t const n) {
    void *result = malloc(n);
    if (!result) {
        exit(EXIT_FAILURE);
    }
    return result;
}
