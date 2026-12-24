CC ?= cc
CFLAGS ?= -g -O1 -Wall
SAN = -fsanitize=address,undefined -fno-omit-frame-pointer

session: session.c
	$(CC) $(CFLAGS) -o session session.c

san: session.c
	$(CC) $(CFLAGS) $(SAN) -o session_san session.c

clean:
	rm -rf session session_san *.dSYM

.PHONY: san clean
