a.out: clean main.o personaggi.o 
	gcc main.o personaggi.o -lncurses -lpthread
main.o: main.c
	gcc -c main.c 
personaggi.o: personaggi.h personaggi.c
	gcc -c personaggi.c
clean:
	rm -f *.o	#Non riesco a farla funzionare