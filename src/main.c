/* main.c — чтение команд avlset из stdin и вывод ответов в stdout.
 * Уровень 4: INSERT, DELETE, EXISTS, NEXT, PREV. */

#include "avlset.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(void) {
    AvlSet *set = avlset_create();
    if (set == NULL) {
        fputs("avlset_create failed\n", stderr);
        return EXIT_FAILURE;
    }

    char cmd[32];
    int status = EXIT_SUCCESS;

    while (scanf("%31s", cmd) == 1) {
        if (strcmp(cmd, "INSERT") == 0) {
            int32_t x;
            if (scanf("%d", &x) != 1) {
                break;
            }
            avlset_insert(set, x);
        } else if (strcmp(cmd, "DELETE") == 0) {
            int32_t x;
            if (scanf("%d", &x) != 1) {
                break;
            }
            avlset_delete(set, x);
        } else if (strcmp(cmd, "EXISTS") == 0) {
            int32_t x;
            if (scanf("%d", &x) != 1) {
                break;
            }
            printf("%s\n", avlset_exists(set, x) ? "true" : "false");
        } else if (strcmp(cmd, "NEXT") == 0) {
            int32_t x;
            int32_t result;
            if (scanf("%d", &x) != 1) {
                break;
            }
            if (avlset_next(set, x, &result)) {
                printf("%d\n", (int)result);
            } else {
                printf("none\n");
            }
        } else if (strcmp(cmd, "PREV") == 0) {
            int32_t x;
            int32_t result;
            if (scanf("%d", &x) != 1) {
                break;
            }
            if (avlset_prev(set, x, &result)) {
                printf("%d\n", (int)result);
            } else {
                printf("none\n");
            }
        }
    }

    avlset_destroy(set);
    return status;
}
