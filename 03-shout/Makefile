CC ?= cc
CFLAGS ?= -g -O1 -Wall
SAN = -fsanitize=address,undefined -fno-omit-frame-pointer

shout: shout.c
	$(CC) $(CFLAGS) -o shout shout.c

san: shout.c
	$(CC) $(CFLAGS) $(SAN) -o shout_san shout.c

clean:
	rm -rf shout shout_san *.dSYM

.PHONY: san clean
