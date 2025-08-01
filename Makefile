ifeq ($(OS),Windows_NT)
	CC = x86_64-w64-mingw32-gcc
	TARGET = mathex.exe
else
	CC = cc
	TARGET = mathex
endif

CFLAGS = -ggdb -Wall -Wextra
SRCS = main.c lexer.c ast.c err_mathex.c

all: $(TARGET)

$(TARGET): $(SRCS)
	$(CC) $(CFLAGS) -o $(TARGET) $(SRCS)

.PHONY: all clean
clean:
ifeq ($(OS),Windows_NT)
	del $(TARGET)
else
	rm -f $(TARGET)
endif

