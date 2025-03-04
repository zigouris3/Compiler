LEX = flex
CC = gcc
CFLAGS = -Wall 
INC = include
SRC = src
TEST = tests

all: al

al: $(SRC)/scanner.l $(SRC)/al.c
	$(LEX) $(SRC)/scanner.l
	$(CC) $(CFLAGS) -o phase1 lex.yy.c $(SRC)/al.c

test: al
	./phase1 $(TEST)/$(input)

run: al
	./phase1

clean:
	rm -f phase1 lex.yy.c
	clear
