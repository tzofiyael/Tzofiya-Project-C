run: assembler.o table.o code.o data.o validation.o utils.o second_pass.o first_pass.o macro_func.o
	gcc -Wall -ansi -g -pedantic table.o assembler.o code.o data.o validation.o utils.o second_pass.o first_pass.o macro_func.o -o run

assembler.o: assembler.c table.h code.h data.h validation.h utils.h second_pass.h first_pass.h macro_func.h 
	gcc -Wall -ansi -g -pedantic -c assembler.c -o assembler.o

table.o: table.c table.h 
	gcc -Wall -ansi -g -pedantic -c table.c -o table.o

code.o: code.c code.h
	gcc -Wall -ansi -g -pedantic -c code.c -o code.o

data.o: data.c data.h
	gcc -Wall -ansi -g -pedantic -c data.c -o data.o

validation.o: validation.c validation.h
	gcc -Wall -ansi -g -pedantic -c validation.c -o validation.o

utils.o: utils.c utils.h 
	gcc -Wall -ansi -g -pedantic -c utils.c -o utils.o

second_pass.o: second_pass.c second_pass.h 
	gcc -Wall -ansi -g -pedantic -c second_pass.c -o second_pass.o

first_pass.o: first_pass.c first_pass.h 
	gcc -Wall -ansi -g -pedantic -c first_pass.c -o first_pass.o

macro_func.o: macro_func.c macro_func.h
	gcc -Wall -ansi -g -pedantic -c macro_func.c -o macro_func.o




