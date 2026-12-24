CC ?= cc
CFLAGS ?= -g -O1 -Wall
SAN = -fsanitize=address,undefined -fno-omit-frame-pointer

cart: cart.c
	$(CC) $(CFLAGS) -o cart cart.c

san: cart.c
	$(CC) $(CFLAGS) $(SAN) -o cart_san cart.c

clean:
	rm -rf cart cart_san *.dSYM

.PHONY: san clean
