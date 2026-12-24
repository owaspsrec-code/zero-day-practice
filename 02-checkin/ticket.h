#ifndef TICKET_H
#define TICKET_H

#define NAME_MAX_LEN 64
#define NOTE_MAX_LEN 128

struct ticket {
    char name[NAME_MAX_LEN];
    int  seat;
    char note[NOTE_MAX_LEN];
};

/* Parse one ticket file. Returns 0 on success, -1 on a malformed file. */
int ticket_parse(const char *path, struct ticket *out);

#endif
