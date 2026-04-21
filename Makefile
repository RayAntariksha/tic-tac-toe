CC = g++

all: main

main:
	$(CC) *.cpp -o main
clean:
	rm main
