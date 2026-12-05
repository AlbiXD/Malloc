a.out: mylib.o main.c
	gcc mylib.o main.c -o a.out -g

mylib.o: malloc.c
	gcc -c malloc.c -o mylib.o -g

.PHONY: clean

clean:
	rm -f mylib.o a.out
