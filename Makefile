CC = gcc
CFLAGS = -Wall -Wextra -std=c99
TARGET = a.out
SRCS = main.c shell.c commands.c header.h
OBJS = $(SRCS:.c=.o)

# Default target
all: $(TARGET)

# Link object files to create executable
$(TARGET): main.o shell.o commands.o
	$(CC) $(CFLAGS) -o $@ $^

# Compile each source file
main.o: main.c shell.h
	$(CC) $(CFLAGS) -c main.c

shell.o: shell.c shell.h commands.h header.h
	$(CC) $(CFLAGS) -c shell.c

commands.o: commands.c commands.h header.h
	$(CC) $(CFLAGS) -c commands.c

# Clean object files and executable
clean:
	rm -f *.o $(TARGET)

# Recompile everything
rebuild: clean all

# Run the shell
run: $(TARGET)
	./$(TARGET)

.PHONY: all clean rebuild run
