#include <stdio.h>

#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include "cutscenes.h"

void ct_create_state(struct ct_state *state, const uint8_t *program) {
        memset(state, 0, sizeof(*state));
        state->program          = program;
        state->sprites          = malloc(1);
        state->actors           = malloc(1);
        state->functions        = malloc(1);
}
void ct_destroy_state(struct ct_state *state) {
        uint32_t i;
        free(state->functions);
        free(state->actors);
        for(i = 0; i < state->sprites_length; i++) {
                uct_destroy_sprite(state->sprites + i);
        }
        memset(state, 0, sizeof(*state));
}
void ct_create_actor(struct ct_state *state, uint32_t id, const char *name) {
        if(id <= state->actors_length) {
                state->actors_length = id + 1;
                state->actors = realloc(state->actors, sizeof(*state->actors) * state->actors_length);
        }
        state->actors[id].name = name;
}
void ct_import_function(struct ct_state *state, uint32_t id, uint32_t (*func)(void*)) {
        if(id <= state->functions_length) {
                state->functions_length = id + 1;
                state->functions = realloc(state->functions, sizeof(*state->functions) * state->functions_length);
        }
        state->functions[id] = func;
}
void ct_execute(struct ct_state *state) {
        uint32_t a, b, c;
        struct ct_choice *choices;
        uint32_t choices_length;
        while(true) {
                /*
 * printf("%d %02X\n", state->ip, state->program[state->ip]); getchar();
 */
        switch(state->program[state->ip]) {
        case OP_IMPORT:
                a = *(uint32_t*)(state->program + state->ip + 1);
                b = *(uint32_t*)(state->program + state->ip + 5);

                if(a >= state->sprites_length) {
                        state->sprites_length = a + 1;
                        state->sprites = realloc(state->sprites, state->sprites_length * sizeof(*state->sprites));
                }
                uct_import_sprite(state->sprites + a, (const char *)(state->program + b));
                state->ip += 9;
                break;
        case OP_EXTERN:
                a = *(uint32_t*)(state->program + state->ip + 1);
                if(a >= state->functions_length) {
                        uct_err();
                        goto done;
                }
                state->ip += 5;
                break;
        case OP_CHOICE_BEGIN:
                choices = malloc(1);
                choices_length = 0;
                state->ip += 1;
                break;
        case OP_CHOICE:
                a = *(uint32_t*)(state->program + state->ip + 1);
                b = *(uint32_t*)(state->program + state->ip + 5);

                choices = realloc(choices, ++choices_length * sizeof(*choices));
                choices[choices_length - 1].ptr = a;
                choices[choices_length - 1].string = (const char *)(state->program + b);
                state->ip += 9;
                break;
        case OP_CHOICE_END:
                state->ip = uct_make_choice(choices, choices_length);
                free(choices);
                break;
        case OP_GOTO:
                state->ip = *(uint32_t*)(state->program + state->ip + 1);
                break;
        case OP_EXECUTE:
                if(state->functions[*(uint32_t*)(state->program + state->ip + 1)](NULL))
                        state->ip = *(uint32_t*)(state->program + state->ip + 5);
                state->ip += 9;
                break;
        case OP_ACTOR:
                a = *(uint32_t*)(state->program + state->ip + 1);
                b = *(uint32_t*)(state->program + state->ip + 5);
                
                ct_create_actor(state, a, (const char *)(state->program + b));
                state->ip += 9;
                break;
        case OP_SPEAK:
                a = *(uint32_t*)(state->program + state->ip + 1);
                b = *(uint32_t*)(state->program + state->ip + 5);

                uct_render_text(state->actors[a].name, (const char *)(state->program + b));
                state->ip += 9;
                break;
        case OP_SPRITE:
                a = *(uint32_t*)(state->program + state->ip + 1);
                b = *(uint32_t*)(state->program + state->ip + 5);

                state->actors[a].sprite = state->sprites + b;
                state->ip += 9;
                break;
        case OP_MOVE:
                a = *(uint32_t*)(state->program + state->ip + 1);
                b = *(uint32_t*)(state->program + state->ip + 5);
                c = *(uint32_t*)(state->program + state->ip + 9);

                state->actors[a].x = *(float*)&b;
                state->actors[a].y = *(float*)&c;

                uct_draw_sprite(state->actors[a].sprite, a, state->actors[a].x, state->actors[a].y);
                state->ip += 13;
                break;
        case OP_EXIT:
                uct_exit();
                goto done;
        case OP_VERSION:
                a = *(uint8_t*)(state->program + state->ip + 1);
                if(a > 0) {
                        uct_err();
                        goto done;
                }
                state->ip += 2;
                break;
        } }
done:
}
