#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct session {
    char user[32];
    int  is_admin;
};

static struct session *current;

static void login(const char *user) {
    free(current);
    current = calloc(1, sizeof *current);
    if (!current) {
        exit(1);
    }
    snprintf(current->user, sizeof current->user, "%s", user);
    current->is_admin = strcmp(user, "root") == 0;
    printf("logged in as %s\n", current->user);
}

static void logout(void) {
    if (!current) {
        printf("nobody is logged in\n");
        return;
    }
    free(current);
    printf("logged out\n");
}

static void whoami(void) {
    if (!current) {
        printf("nobody is logged in\n");
        return;
    }
    printf("%s%s\n", current->user, current->is_admin ? " (admin)" : "");
}

/* Commands run left to right: login <user>, logout, whoami. */
int main(int argc, char **argv) {
    if (argc < 2) {
        fprintf(stderr, "usage: %s <command>...\n", argv[0]);
        fprintf(stderr, "commands: login <user> | logout | whoami\n");
        return 2;
    }
    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "login") == 0 && i + 1 < argc) {
            login(argv[++i]);
        } else if (strcmp(argv[i], "logout") == 0) {
            logout();
        } else if (strcmp(argv[i], "whoami") == 0) {
            whoami();
        } else {
            fprintf(stderr, "unknown command: %s\n", argv[i]);
            return 2;
        }
    }
    return 0;
}
