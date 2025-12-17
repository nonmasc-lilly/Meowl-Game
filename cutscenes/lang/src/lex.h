#ifndef X__LEX_H__X
#define X__LEX_H__X
#include <stdbool.h>
#include <stdint.h>

struct lexer {
        const char *src;
        char *token;
        long long valuei;
        uint32_t p, i, line;
        float valuef;
        bool isstring, isnum, isfloat;
};

bool is_punctuator(char c);
bool is_keyword(const char *s);
void create_lexer(struct lexer *ret, const char *src);
void destroy_lexer(struct lexer *ret);
bool consume_token(struct lexer *ret);
#define ISSTRING 1
#define ISFLOAT  2
#define ISNUM    4
bool peek_token(struct lexer *ret, char **token_ret, uint32_t *flags);

#endif
