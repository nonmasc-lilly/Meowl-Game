#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#include "../src/cutscenes.h"

char screen[40 * 25];

void uct_import_sprite(UCT_SPRITE *ret, const char *path) {
        *(const char **)ret = path;
}
void uct_destroy_sprite(void **ret) {}
void uct_draw_sprite(UCT_SPRITE *sprite, uint32_t actor, float x, float y) {
        uint32_t i;
        screen[(int)x % 40 + (int)y % 20 * 40] = **(char**)sprite;
}
void uct_render_text(const char *name, const char *text) {
        uint32_t i, text_len;
        memcpy(screen + 40 * 20, name, strlen(name) < 40 ? strlen(name) : 40);

        text_len = strlen(text);
        do {
                memcpy(screen + 40 * 21, text, strlen(text) < 40 * 4 ? strlen(text) : 40 * 4);

                printf("\033[3J\033[H\033[2J");
                for(i = 0; i < 25; i++) {
                        printf("%.*s\n", 40, screen + i * 40);
                }
                fflush(stdout);
                getchar();
        } while(text_len > 40 * 4);
}
uint32_t uct_make_choice(const struct ct_choice *choices, uint32_t length) {
        uint32_t i;
        char input[0x100], *eptr;
        long c;
        printf("\033[3J\033[H\033[2J");
        fflush(stdout);
        goto first;
recurse:
        printf("TRY AGAIN\n");
first:
        for(i = 0; i < length; i++) {
                printf("%d. %s\n", i, choices[i].string);
        }
        fflush(stdout);
        fgets(input, 0x100, stdin);
        c = strtol(input, &eptr, 0x0);
        if(*eptr != '\n' || input[0] == '\n' || c >= length) goto recurse;

        return choices[c].ptr;
}
void uct_pause(void) {
        getchar();
}
void uct_exit(void) {
        exit(0);
}
void uct_err(void) {
        exit(1);
}


int main(int argc, char **argv) {
        FILE *fp;
        uint8_t *content;
        uint32_t length;
        struct ct_state state;
        memset(screen, 0x20, sizeof(screen));
        if(argc < 2) {
                fprintf(stderr, "USAGE: %s <cutscene>\n", argv[0]);
                exit(1);
        }

        fp = fopen(argv[1], "r");
        if(!fp) {
                fprintf(stderr, "Could not read input.\n");
                exit(1);
        }
        fseek(fp, 0L, SEEK_END);
        length = ftell(fp);
        content = calloc(1, length + 1);
        fseek(fp, 0L, SEEK_SET);
        fread(content, 1, length, fp);
        fclose(fp);

        printf("%.*s\n", length, content);

        ct_create_state(&state, content);
        ct_execute(&state);
}
