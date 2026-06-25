pokegame: pokegame.cpp
	g++ -Wall -Werror -g pokegame.cpp -o pokegame -lm -include heap.c -lncurses
clean:
	rm -f *.o pokegame
