a.out: clean main.o entities.o macro.o
	gcc main.o entities.o macro.o -lncurses -lpthread
main.o: macro.h main.c
	gcc -c main.c 
entities.o: entities.h entities.c
	gcc -c entities.c
macro.o: macro.h macro.c
	gcc -c macro.c
clean:
	rm -f *.o	#Non riesco a farla funzionare
