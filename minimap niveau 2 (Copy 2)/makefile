game.exe: main.o minimap.o
	gcc main.o minimap.o -lSDL -lSDL_image -o prog -g
main.o:main.c
	gcc -c main.c -g
minimap.o:minimap.c
	gcc -c minimap.c -g
