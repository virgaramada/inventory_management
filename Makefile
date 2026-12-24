CC      = clang
CFLAGS  = -Wall -Wextra -std=c11 -g
TARGET  = inventory_bayi
SRCS    = main.c inventory.c inventory_bayi.c
OBJS    = $(SRCS:.c=.o)
HDRS    = inventory.h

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
