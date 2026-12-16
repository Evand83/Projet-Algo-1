CFLAGS = -Wall -Wextra -g

all: calculatrice
	$(MAKE) clean
	./calculatrice

calculatrice: main.o calcul.o menu.o
	gcc main.o calcul.o menu.o -o calculatrice

main.o: main.c calcul.h
	gcc $(CFLAGS) -c main.c -o main.o

calcul.o: calcul.c calcul.h
	gcc $(CFLAGS) -c calcul.c -o calcul.o

menu.o: menu.c menu.h calcul.h
	gcc $(CFLAGS) -c menu.c -o menu.o
clean:
	rm -f main.o calcul.o menu.o
.PHONY: all clean
