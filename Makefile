main:
	gcc main.c load_map.c play.c -o main -lraylib -lm -lpthread -ldl -lrt -lX11