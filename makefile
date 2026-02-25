CC      := gcc
CFLAGS  := -Wall -Wextra -std=c11 -g
CFLAGS32 := -m32 -fno-pie -fno-stack-protector
LDFLAGS :=

TARGETS := task1 task4
SRCS_HEX := task1.c
SRCS_FIX := task4.c

.PHONY: all clean

all: clean $(TARGETS)

task1: $(SRCS_HEX)
	$(CC) $(CFLAGS) $(SRCS_HEX) -o task1 $(LDFLAGS)

task4: $(SRCS_FIX)
	$(CC) $(CFLAGS32) $(SRCS_FIX) -o task4 $(LDFLAGS)

clean:
	rm -f $(TARGETS)
