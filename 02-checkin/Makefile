CC ?= cc
CFLAGS ?= -g -O1 -Wall
SAN = -fsanitize=address,undefined -fno-omit-frame-pointer

checkin: main.c parse.c ticket.h
	$(CC) $(CFLAGS) -o checkin main.c parse.c

san: main.c parse.c ticket.h
	$(CC) $(CFLAGS) $(SAN) -o checkin_san main.c parse.c

clean:
	rm -rf checkin checkin_san *.dSYM

.PHONY: san clean
