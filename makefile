CC = gcc
CFLAGS = -Wall -Wextra
TARGET = apc
SRCS = main.c dlist_ops.c addition.c subtraction.c multiplication.c division.c
OBJS = $(SRCS:.c=.o)
HDRS = apc.h

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS)

%.o: %.c $(HDRS)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET)

.PHONY: all clean