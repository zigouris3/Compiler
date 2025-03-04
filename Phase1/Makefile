LEX = flex
CC = gcc
CFLAGS = -Wall 
INC = include
SRC = src
BLD = build
TEST = tests

all: al

al: $(SRC)/lex.l ${SRC}/al.c
	$(LEX) -o $(BLD)/lex.yy.c $^ 
	$(CC) $(CFLAGS) -o $(BLD)/phase1 $(BLD)/lex.yy.c

test: al
	$(BLD)/phase1 $(TEST)/$(input)

run: al
	$(BLD)/phase1

clean:
	rm -f build/*
	clear