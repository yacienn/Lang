CC      = gcc
CFLAGS  = -Wall -Wextra -g
DIRS    = assignment ast condition declaration expression lexer loop main \
          operations parser symbol
INCLUDES = $(addprefix -I,$(DIRS)) -I.
vpath %.c $(DIRS)
vpath %.h $(DIRS)

OBJS = parser.tab.o lex.yy.o main.o ast.o loop.o symbol.o expression.o \
       operations.o declaration.o assignment.o condition.o

compiler: $(OBJS)
	$(CC) $(CFLAGS) -o $@ $(OBJS)

# generated files are written to the current directory (src/)
parser.tab.c parser.tab.h: parser/parser.y
	bison -d $<

lex.yy.c: lexer/lexer.l parser.tab.h
	flex $<

%.o: %.c
	$(CC) $(CFLAGS) $(INCLUDES) -c $<

lex.yy.o: lex.yy.c parser.tab.h
parser.tab.o: parser.tab.c ast.h

clean:
	rm -f compiler *.o lex.yy.c parser.tab.c parser.tab.h
