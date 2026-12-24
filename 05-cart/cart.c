#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct item {
    const char *name;
    int price; /* rupees */
};

static const struct item catalog[] = {
    {"pen", 20},
    {"book", 450},
    {"laptop", 65000},
};

static int price_of(const char *name) {
    for (size_t i = 0; i < sizeof catalog / sizeof catalog[0]; i++) {
        if (strcmp(catalog[i].name, name) == 0) {
            return catalog[i].price;
        }
    }
    return -1;
}

int main(int argc, char **argv) {
    int wallet = 1000;

    if (argc != 3) {
        fprintf(stderr, "usage: %s <pen|book|laptop> <quantity>\n", argv[0]);
        return 2;
    }
    int price = price_of(argv[1]);
    if (price < 0) {
        fprintf(stderr, "no such item\n");
        return 1;
    }
    int qty = atoi(argv[2]);
    int total = price * qty;

    printf("Wallet: Rs %d. Order: %d x %s = Rs %d.\n", wallet, qty, argv[1], total);
    if (total > wallet) {
        printf("Declined: not enough money.\n");
        return 1;
    }
    wallet -= total;
    printf("Paid. Wallet now: Rs %d.\n", wallet);
    return 0;
}
