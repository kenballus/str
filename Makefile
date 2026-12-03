.PHONY: all clean fmt

CFLAGS := -O3 -march=native -std=c2y -Wall -Wextra -Wpedantic -Wvla -Wshadow -fno-builtin-strcpy -fno-builtin-strlen -DWIDTH="$(WIDTH)"

all: cpy len test

fmt:
	clang-format --style='{IndentWidth: 4, AllowShortFunctionsOnASingleLine: false}' -i *.c *.h
	rustfmt *.rs

clean:
	rm -f cpy len *.o test

cpy: cpy.c cpy_main.c rdtsc.s
	"$(CC)" $(CFLAGS) $^ -o "$@"

len: len.c len_main.c rdtsc.s
	"$(CC)" $(CFLAGS) $^ -o "$@"

test: test.rs
	rustc --edition=2024 test.rs
