CC      := gcc
TARGET  := compiler

SRC_DIRS := $(wildcard src/*)
SRCS     := $(wildcard src/*/*.c)
OBJS     := $(patsubst src/%.c,build/%.o,$(SRCS)) build/parser.tab.o build/lex.yy.o
CFLAGS   := -Wall -Wextra $(addprefix -I,$(SRC_DIRS)) -Ibuild

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) -o $@ $^

build/parser.tab.c build/parser.tab.h: src/parser/parser.y
	@mkdir -p build
	bison -d -o build/parser.tab.c $<

build/lex.yy.c: src/lexer/lexer.l build/parser.tab.h
	flex -o $@ $<

build/%.o: src/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

build/%.o: build/%.c
	$(CC) $(CFLAGS) -Wno-unused-function -c $< -o $@

clean:
	rm -rf build $(TARGET)

.PHONY: all clean
