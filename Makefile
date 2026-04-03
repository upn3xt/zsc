run: 
	clang src/main.c src/error.c src/arraylist.c src/arena.c -o main --std=c11

main:
	./main
