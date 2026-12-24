CC ?= cc
CFLAGS ?= -g -O1 -Wall
SAN = -fsanitize=address,undefined -fno-omit-frame-pointer

greet: greet.c
	$(CC) $(CFLAGS) -o greet greet.c

san: greet.c
	$(CC) $(CFLAGS) $(SAN) -o greet_san greet.c

clean:
	rm -rf greet greet_san *.dSYM

.PHONY: san clean
