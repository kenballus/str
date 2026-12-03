.intel_syntax noprefix

.global rdtsc
rdtsc:
    xor eax, eax
    lfence
    rdtsc
    shl rdx, 32
    or rax, rdx
    ret
