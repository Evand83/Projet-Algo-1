.SILENT :

CFLAGS = -Wall -Wextra -g -Iheader

all: distributeur
	rm -f main.o boissons.o caisse.o interface.o stats.o
	./distributeur
	rm -f distributeur

distributeur: main.o boissons.o caisse.o interface.o stats.o
	gcc main.o boissons.o caisse.o interface.o stats.o -o distributeur

main.o: main.c header/boissons.h header/caisse.h header/interface.h header/stats.h
	gcc $(CFLAGS) -c main.c -o main.o

boissons.o: source/boissons.c header/boissons.h
	gcc $(CFLAGS) -c source/boissons.c -o boissons.o

caisse.o: source/caisse.c header/caisse.h
	gcc $(CFLAGS) -c source/caisse.c -o caisse.o

interface.o: source/interface.c header/interface.h header/boissons.h header/caisse.h header/stats.h
	gcc $(CFLAGS) -c source/interface.c -o interface.o

stats.o: source/stats.c header/stats.h
	gcc $(CFLAGS) -c source/stats.c -o stats.o

clean:
	rm -f main.o boissons.o caisse.o interface.o stats.o distributeur

.PHONY: all clean
