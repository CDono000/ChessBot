all:
	gcc main.c init.c bitboards.c hashkeys.c data.c board.c attack.c io.c movegen.c makemove.c perft.c -o bot
