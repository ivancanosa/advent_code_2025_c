run: main
	@ ./main

valgrind: main
	@ valgrind --leak-check=full --show-leak-kinds=all ./main

main: main.c
	@ gcc -g main.c -o main

clean:
	@ rm -rf main
