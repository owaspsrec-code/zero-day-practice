#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Returns a new upper-case copy of text. The caller frees it. */
static char *shout(const char *text) {
    size_t n = strlen(text);
    char *out = malloc(n);
    if (!out) {
        return NULL;
    }
    for (size_t i = 0; i < n; i++) {
        out[i] = (char)toupper((unsigned char)text[i]);
    }
    out[n] = '\0';
    return out;
}

int main(int argc, char **argv) {
    if (argc != 2) {
        fprintf(stderr, "usage: %s <text>\n", argv[0]);
        return 2;
    }
    char *loud = shout(argv[1]);
    if (!loud) {
        return 1;
    }
    printf("%s!\n", loud);
    free(loud);
    return 0;
}
