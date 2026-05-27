CC = gcc
CFLAGS = -Wall -Wextra

all: pomodoro

pomodoro: main.c
	$(CC) $(CFLAGS) -o pomodoro main.c

clean:
	rm -f pomodoro
