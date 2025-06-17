frogger.out: main.o entities.o macro.o rana.o coccodrillo.o tane.o granata.o proiettile.o menu.o thread_sync.o
	gcc main.o entities.o rana.o coccodrillo.o tane.o granata.o macro.o proiettile.o menu.o thread_sync.o -lncurses -lpthread -o frogger.out
main.o: macro.h main.c
	gcc -c main.c 
entities.o: entities.h entities.c
	gcc -c entities.c
rana.o: entities.h rana.h rana.c
	gcc -c rana.c
coccodrillo.o: entities.h coccodrillo.h proiettile.h coccodrillo.c
	gcc -c coccodrillo.c
tane.o: entities.h tane.h tane.c
	gcc -c tane.c
granata.o: entities.h granata.h granata.c
	gcc -c granata.c
proiettile.o: entities.h proiettile.h proiettile.c
	gcc -c proiettile.c
macro.o: macro.h macro.c
	gcc -c macro.c
menu.o: macro.h menu.h menu.c
	gcc -c menu.c
thread_sync.o: thread_sync.h thread_sync.c
	gcc -c thread_sync.c
clean:
	rm -f *.o	#Non riesco a farla funzionare