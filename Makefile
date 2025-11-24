pacmiku: src/*.c
	gcc -Iinclude/ src/*.c -o $@ -lraylib -lm -lpthread -ldl -lrt -lX11
