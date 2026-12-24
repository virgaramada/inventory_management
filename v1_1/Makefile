UNAME_S := $(shell uname -s)
ifeq ($(UNAME_S),Darwin)
    CC ?= clang
else
    CC ?= gcc
endif

CFLAGS  = -Wall -Wextra -Wpedantic -std=c11 -g
TARGET  = inventory_bayi
SRCS    = main.c inventory.c config.c
OBJS    = $(SRCS:.c=.o)
HDRS    = inventory.h config.h

.PHONY: all run clean

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS)

%.o: %.c $(HDRS)
	$(CC) $(CFLAGS) -c $< -o $@

run: all
	./$(TARGET)

clean:
	rm -f $(OBJS) $(TARGET)
