# make            -> ./compiler
# make IDF=any    -> identifiers may start with any letter (see lexer.l)
CC      = gcc
INC     = -Ibuild -Iast -Icondition -Iexpression -Ideclaration -Iassignment \
          -Iloop -Ioperations -Isymbol -Isemantic -Ierrors
CFLAGS  = -Wall -Wextra -g $(INC) $(if $(filter any,$(IDF)),-DIDF_ANY_START,)
SRCS    = $(wildcard ast/*.c condition/*.c expression/*.c declaration/*.c assignment/*.c \
            loop/*.c operations/*.c symbol/*.c semantic/*.c errors/*.c main/*.c)

compiler: build/parser.tab.c build/lex.yy.c $(SRCS)
	$(CC) $(CFLAGS) -Wno-unused-function -o $@ build/parser.tab.c build/lex.yy.c $(SRCS)

build/parser.tab.c build/parser.tab.h: parser/parser.y | build
	bison -d -o build/parser.tab.c $<

build/lex.yy.c: lexer/lexer.l build/parser.tab.h | build
	flex -o $@ $<

build:
	mkdir -p build

clean:
	rm -rf build compiler
