#include <stdio.h>
#include "ticket.h"

int main(int argc, char **argv) {
    struct ticket t;

    if (argc != 2) {
        fprintf(stderr, "usage: %s <ticket-file>\n", argv[0]);
        return 2;
    }
    if (ticket_parse(argv[1], &t) != 0) {
        fprintf(stderr, "invalid ticket\n");
        return 1;
    }
    printf("Welcome, %s. Seat %d.\n", t.name, t.seat);
    if (t.note[0]) {
        printf("Note: %s\n", t.note);
    }
    return 0;
}
