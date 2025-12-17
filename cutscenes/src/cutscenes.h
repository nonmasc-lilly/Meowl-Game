#ifndef X__CUTSCENE_H__X
#define X__CUTSCENE_H__X
#include <stdint.h>

typedef void *UCT_SPRITE;
struct ct_choice {
        const char *string;
        uint32_t ptr;
};

/* Should return, given a path, a usable sprite pointer into *ret */
extern void uct_import_sprite(UCT_SPRITE *ret, const char *path);
extern void uct_destroy_sprite(UCT_SPRITE *ret);
/* Should draw sprite at x,y according to implementation defined rules */
extern void uct_draw_sprite(UCT_SPRITE *sprite, uint32_t actor, float x, float y);
/* Should render the name text under the name name */
extern void uct_render_text(const char *name, const char *text);
/* Should allow the user to make a choice out of its list return the ptr selected */
extern uint32_t uct_make_choice(const struct ct_choice *choices, uint32_t length);
/* Should wait for user input before returning */
extern void uct_pause(void);
/* Called on cutscene exit */
extern void uct_exit(void);
/* Error */
extern void uct_err(void);

struct ct_actor {
        UCT_SPRITE *sprite;
        const char *name;
        float x, y;
};

typedef enum {
        OP_IMPORT       = 0x00,
        OP_EXTERN       = 0x01,
        OP_CHOICE_BEGIN = 0x02,
        OP_CHOICE       = 0x03,
        OP_CHOICE_END   = 0x04,
        OP_GOTO         = 0x05,
        OP_EXECUTE      = 0x06,
        OP_ACTOR        = 0x07,
        OP_SPEAK        = 0x08,
        OP_SPRITE       = 0x09,
        OP_MOVE         = 0x0A,
        OP_EXIT         = 0x0B,
        OP_VERSION      = 0xFE
} V0_OPCODES;

struct ct_state {
        const uint8_t *program;
        UCT_SPRITE *sprites;
        struct ct_actor *actors;
        uint32_t (**functions)(void *);
        uint32_t actors_length, functions_length, sprites_length;
        uint32_t ip;
};
void ct_create_state(struct ct_state *state, const uint8_t *program);
void ct_destroy_state(struct ct_state *state);
void ct_create_actor(struct ct_state *state, uint32_t id, const char *name);
void ct_import_function(struct ct_state *state, uint32_t id, uint32_t (*func)(void *));
void ct_import_sprite(struct ct_state *state, uint32_t id, uint32_t (*func)(void *));
void ct_execute(struct ct_state *state);

#endif
