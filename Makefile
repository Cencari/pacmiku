pacmiku: main.c load_map.c play.c print_error_codes.c ghost.c pacman.c
	gcc main.c load_map.c play.c print_error_codes.c ghost.c pacman.c -o $@ -lraylib -lm -lpthread -ldl -lrt -lX11