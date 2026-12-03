#include <stddef.h> // for size_t, unreachable

#include "str.h" // for N, len, contains_zero_in_first_n, ASSUME_ALIGNED

size_t len(char const *s) {
    size_t result = 0;

    // Count bytes from s until s is aligned
    // Needed so that intentionally OOB reads don't cross a page boundary
    while (!is_aligned(s + result)) {
        if (!s[result]) {
            return result;
        }
        result++;
    }

    while (true) {
        if (contains_zero_in_first_n(s + result)) {
            // Hit a zero.
            // Count remaining bytes and return.
            // I'm doing this with a for loop to help the compiler unroll
            for (typeof_unqual(N) i = 0; i < N; i++) {
                if (!s[result + i]) {
                    return result + i;
                }
            }
            unreachable();
        } else {
            // No zero.
            result += N;
        }
    }
}
