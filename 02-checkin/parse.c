#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ticket.h"

#define LINE_MAX_LEN 1024

static void strip_newline(char *s) {
    size_t n = strlen(s);
    while (n > 0 && (s[n - 1] == '\n' || s[n - 1] == '\r')) {
        s[--n] = '\0';
    }
}

static void set_name(struct ticket *t, const char *value) {
    strcpy(t->name, value);
}

static void set_note(struct ticket *t, const char *value) {
    strncpy(t->note, value, NOTE_MAX_LEN - 1);
    t->note[NOTE_MAX_LEN - 1] = '\0';
}

static int set_seat(struct ticket *t, const char *value) {
    char *end = NULL;
    long seat = strtol(value, &end, 10);
    if (end == value || *end != '\0' || seat < 1 || seat > 400) {
        return -1;
    }
    t->seat = (int)seat;
    return 0;
}

int ticket_parse(const char *path, struct ticket *out) {
    char line[LINE_MAX_LEN];
    FILE *f = fopen(path, "r");
    if (!f) {
        return -1;
    }

    if (!fgets(line, sizeof line, f)) {
        fclose(f);
        return -1;
    }
    strip_newline(line);
    if (strcmp(line, "TICKET/1") != 0) {
        fclose(f);
        return -1;
    }

    memset(out, 0, sizeof *out);
    while (fgets(line, sizeof line, f)) {
        strip_newline(line);
        char *sep = strchr(line, ':');
        if (!sep) {
            continue;
        }
        *sep = '\0';
        const char *key = line;
        const char *value = sep + 1;
        while (*value == ' ') {
            value++;
        }

        if (strcmp(key, "name") == 0) {
            set_name(out, value);
        } else if (strcmp(key, "seat") == 0) {
            if (set_seat(out, value) != 0) {
                fclose(f);
                return -1;
            }
        } else if (strcmp(key, "note") == 0) {
            set_note(out, value);
        }
    }

    fclose(f);
    return 0;
}
