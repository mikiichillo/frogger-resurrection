a.out: clean main.o entities.o 
	gcc main.o entities.o -lncurses -lpthread
main.o: macro.h main.c
	gcc -c main.c 
entities.o: entities.h entities.c
	gcc -c entities.c
clean:
	rm -f *.o	#Non riesco a farla funzionare