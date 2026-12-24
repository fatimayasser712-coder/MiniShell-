
CC = gcc
FLEX = flex
BISON = bison

CFLAGS = -Wall -Wextra -g -D_POSIX_C_SOURCE=200809L -Isrc

TARGET = minishell

SOURCES = src/main.c src/executor.c src/builtins.c shell.tab.c lex.yy.c

all: $(TARGET)

$(TARGET): $(SOURCES)
	$(CC) $(CFLAGS) -o $(TARGET) $(SOURCES)

shell.tab.c: src/shell.y
	$(BISON) -d -o shell.tab.c src/shell.y

shell.tab.h: shell.tab.c

lex.yy.c: src/shell.l shell.tab.h
	$(FLEX) -o lex.yy.c src/shell.l

clean:
	rm -f $(TARGET) shell.tab.c shell.tab.h lex.yy.c

.PHONY: all clean

