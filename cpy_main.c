#include <assert.h>   // for assert
#include <inttypes.h> // for PRIu64
#include <stdio.h>    // for printf, fprintf, stderr
#include <stdlib.h>   // for EXIT_FAILURE, malloc, free
#include <string.h>   // for memset, memcmp, strcpy

#include "rdtsc.h" // for rdtsc
#include "str.h"   // for cpy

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

    char *const src = xmalloc(input_len);
    char *const glibc_dst = xmalloc(input_len);
    char *const my_dst = xmalloc(input_len);

    memset(src, 'a', input_len - 1);
    src[input_len - 1] = 0;

    auto volatile ptr = &strcpy;
    ptr(glibc_dst, src);
    auto const glibc_start_time = rdtsc();
    ptr(glibc_dst, src);
    auto const glibc_time = rdtsc() - glibc_start_time;

    ptr = &cpy;
    ptr(my_dst, src);
    auto const my_start_time = rdtsc();
    ptr(my_dst, src);
    auto const my_time = rdtsc() - my_start_time;

    assert(!memcmp(my_dst, glibc_dst, input_len));

    fprintf(stderr, "glibc time: %" PRIu64 "\n", glibc_time);
    fprintf(stderr, "my time:    %" PRIu64 "\n", my_time);
    printf("%f\n", (float)my_time / (float)glibc_time);

    free(src);
    free(glibc_dst);
    free(my_dst);
}
