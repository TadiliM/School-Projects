all: prog

clean: 
	rm -rv *.o *.h.gch

filename.o: filename.c filename.h
	gcc -Wall -Wextra -c $<

lut.o: lut.c lut.h 
	gcc -Wall -Wextra -c $<

pictures.o: pictures.c pictures.h lut.h filename.h
	gcc -Wall -Wextra -c $<

main.o: main.c pictures.h 
	gcc -Wall -Wextra -c $<

prog: main.o pictures.o filename.o lut.o
	gcc -Wall -Wextra $^ -o $@ -lm