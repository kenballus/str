#include <assert.h>   // for assert
#include <inttypes.h> // for PRIu64
#include <stdio.h>    // for printf, fprintf, stderr
#include <stdlib.h>   // for EXIT_FAILURE, malloc, free, exit
#include <string.h>   // for memset, strlen

#include "rdtsc.h" // for rdtsc
#include "str.h"   // for len, xmalloc

int main(int const argc, char const *const *const argv) {
    if (argc != 2) {
        printf("Usage: %s input_len\n", argv[0]);
        return EXIT_FAILURE;
    }

    auto const input_len = atoi(argv[1]);
    if (input_len <= 0) {
        puts("Invalid input_len");
        return EXIT_FAILURE;
    }

    char *const s = xmalloc(input_len);
    memset(s, 'a', input_len - 1);
    s[input_len - 1] = 0;

    auto volatile ptr = &strlen;
    ptr(s);
    auto const glibc_start_time = rdtsc();
    auto const glibc_result = ptr(s);
    auto const glibc_time = rdtsc() - glibc_start_time;

    ptr = &len;
    ptr(s);
    auto const my_start_time = rdtsc();
    auto const my_result = ptr(s);
    auto const my_time = rdtsc() - my_start_time;

    assert(my_result == glibc_result);

    fprintf(stderr, "glibc time: %" PRIu64 "\n", glibc_time);
    fprintf(stderr, "my time:    %" PRIu64 "\n", my_time);
    printf("%f\n", (float)my_time / (float)glibc_time);

    free(s);
}
