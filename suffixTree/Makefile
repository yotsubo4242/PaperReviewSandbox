CC = cc
CFLAGS = -std=c11 -Wall -Wextra -Wpedantic -O2

TARGET = suffix_tree
OBJS = main.o suffix_tree.o

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $(OBJS)

main.o: main.c suffix_tree.h
	$(CC) $(CFLAGS) -c main.c

suffix_tree.o: suffix_tree.c suffix_tree.h
	$(CC) $(CFLAGS) -c suffix_tree.c

clean:
	rm -f $(TARGET) $(OBJS)

.PHONY: all clean