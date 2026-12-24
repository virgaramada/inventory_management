UNAME_S := $(shell uname -s)
ifeq ($(UNAME_S),Darwin)
    CC ?= clang
else
    CC ?= gcc
endif

CFLAGS  = -Wall -Wextra -Wpedantic -std=c11 -g
TARGET  = inventory_bayi
SRCS    = inventory_bayi.c
OBJS    = $(SRCS:.c=.o)

.PHONY: all run clean

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

run: all
	./$(TARGET)

clean:
	rm -f $(OBJS) $(TARGET)
