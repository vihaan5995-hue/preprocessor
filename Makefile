CC = gcc
CFLAGS = -Wall
TARGET = mypreprocessor.exe
OBJS = src/main.o src/comment_removal.o src/file_inclusion.o src/macro_handler.o

$(TARGET): $(OBJS)
	$(CC) $(OBJS) -o $@

src/%.o: src/%.c
	$(CC) $(CFLAGS) -c $< -o $@

$(OBJS): src/header.h

clean:
	del src\*.o tests\*.i $(TARGET)

.PHONY: clean