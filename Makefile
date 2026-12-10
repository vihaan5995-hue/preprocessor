CC = gcc
CFLAGS = -Wall
TARGET = mypreprocessor.exe
OBJS = src/main.o src/comment_removal.o

$(TARGET): $(OBJS)
	$(CC) $(OBJS) -o $@

src/%.o: src/%.c
	$(CC) $(CFLAGS) -c $< -o $@

$(OBJS): src/header.h

clean:
	del src\*.o $(TARGET)

.PHONY: clean