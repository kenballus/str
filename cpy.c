#include <stddef.h> // for size_t, unreachable
#include <string.h> // for memcpy

#include "str.h" // for N, cpy, contains_zero_in_first_n, is_aligned

char *cpy(char *restrict dst, char const *restrict src) {
    auto const result = dst;

    // Copy bytes from src to dst until src is aligned.
    // Needed so that intentionally OOB reads don't cross a page boundary
    while (!is_aligned(src)) {
        auto const c = *src;
        *dst = c;
        if (!c) {
            return result;
        }
        src++;
        dst++;
    }

    while (true) {
        if (contains_zero_in_first_n(src)) {
            // Hit a zero.
            // Copy remaining bytes and return.
            // I'm using a for loop to help the compiler's unrolling
            for (typeof_unqual(N) i = 0; i < N; i++) {
                auto const byte = src[i];
                dst[i] = byte;
                if (!byte) {
                    return result;
                }
            }
            unreachable();
        } else {
            // No zero.
            memcpy(dst, src, N);
            src += N;
            dst += N;
        }
    }
}
