NAME = pacmiku

CC = gcc
CFLAGS = -Wall -Wextra -Werror

ANALYZER_FLAGS = \
	-fanalyzer \
	-Wanalyzer-malloc-leak \
	-Wanalyzer-use-of-uninitialized-value \
	-Wanalyzer-null-dereference \
	-Wanalyzer-double-free \
	-Wanalyzer-possible-null-argument \
	-Wanalyzer-tainted-allocation-size \
	-Wanalyzer-double-fclose \
	-Wanalyzer-exposure-through-output-file \
	-Wanalyzer-file-leak \
	-Wanalyzer-use-after-free \
	-Wanalyzer-free-of-non-heap \
	-Wanalyzer-mismatching-deallocation \
	-Wanalyzer-shift-count-negative \
	-Wanalyzer-shift-count-overflow \
	-Wanalyzer-stale-setjmp-buffer \
	-Wanalyzer-unsafe-call-within-signal-handler \
	-Wanalyzer-use-of-pointer-in-stale-stack-frame \
	-Wanalyzer-write-to-const \
	-Wanalyzer-write-to-string-literal

SECURITY_FLAGS = \
	-Wformat=2 \
	-Wconversion \
	-Wcast-qual \
	-Wcast-align=strict \
	-Wpointer-arith \
	-Wshadow \
	-Wundef \
	-Wwrite-strings \
	-Wstrict-overflow \
	-Wstrict-aliasing \
	-Wdouble-promotion \
	-Wlogical-op \
	-Wduplicated-cond \
	-Wduplicated-branches \
	-Wjump-misses-init \
	-Walloc-zero \
	-Walloca \
	-Wtrampolines \
	-Wnull-dereference \
	-Wvla \
	-Wmissing-prototypes \
	-Wmissing-declarations \
	-Winline \
	-Wunsafe-loop-optimizations \
	-Wpacked \
	-Wformat-overflow=2 \
	-Wformat-truncation=2 \
	-Wfloat-equal \
	-Wsystem-headers \
	-Woverlength-strings \
	-Wstringop-overflow \
	-Wstringop-truncation \
	-Wimplicit-fallthrough=5 \
	-Wvector-operation-performance

DISABLED_FLAGS = \
	-Wno-infinite-recursion \
	-Wno-aggregate-return

LIBS = -lraylib -lm -lpthread -ldl -lrt -lX11

SRC_DIR = src
INC_DIR = include
SRC = $(wildcard $(SRC_DIR)/*.c)
OBJ = $(SRC:.c=.o)

ALL_FLAGS = $(CFLAGS) $(SECURITY_FLAGS) $(ANALYZER_FLAGS) $(DISABLED_FLAGS)

all: $(NAME)

$(NAME): $(OBJ)
	$(CC) $(OBJ) -o $@ $(LIBS)

%.o: %.c
	$(CC) $(ALL_FLAGS) -I$(INC_DIR) -c $< -o $@

clean:
	rm -f $(OBJ)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re
