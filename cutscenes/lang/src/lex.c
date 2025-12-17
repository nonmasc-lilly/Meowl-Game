#include <ctype.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "lex.h"

bool is_punctuator(char c) {
        switch(c) {
        case '=':
        case '>':
        case '$':
        case '%':
        case '(':
        case ')':
        case ',':
        case ':':
        case '\"':
        case '.':
                return true;
        default:
                return false;
        }
}
bool is_keyword(const char *s) {
        if(!strcmp(s, "version")) return true;
        if(!strcmp(s, "import"))  return true;
        if(!strcmp(s, "actor")) return true;
        if(!strcmp(s, "extern")) return true;
        if(!strcmp(s, "choice")) return true;
        if(!strcmp(s, "end")) return true;
        if(!strcmp(s, "as")) return true;
        if(!strcmp(s, "exit")) return true;
        return false;
}

void create_lexer(struct lexer *ret, const char *src) {
        memset(ret, 0, sizeof(*ret));
        ret->src = malloc(strlen(src) + 1);
        strcpy((char*)ret->src, src);
        ret->token = calloc(1,1);
        ret->i = 0;
        ret->p = 0;
        ret->line = 1;
}
void destroy_lexer(struct lexer *ret) {
        free((char*)ret->src);
        free(ret->token);
}
bool consume_token(struct lexer *ret) {
        uint32_t length, i;
        char *tmp, *eptr;
        for(; isspace(ret->src[ret->p]); ret->p++)
                if(ret->src[ret->p] == '\n') ret->line += 1;
        if(!ret->src[ret->p]) return false;
        ret->i = ret->p;
        ret->isstring = false;
        ret->isnum    = false;
        ret->isfloat  = false;

        if(is_punctuator(ret->src[ret->i])) {
                if(ret->src[ret->i] != '\"') {
                        ret->token = realloc(ret->token, 2);
                        ret->token[0] = ret->src[ret->i];
                        ret->token[1] = 0;
                        ret->p = ret->i + 1;
                        return true;
                }

                length = 0;
                ret->token = realloc(ret->token, 1);
                *ret->token = 0;

                ret->isstring = true;
                for(ret->p = (ret->i += 1); ret->src[ret->i] && ret->src[ret->i] != '\"'; ret->i++) {
                        length += 1;
                        ret->token = realloc(ret->token, length + 1);
                        if(ret->src[ret->i] != '\\') {
                                ret->token[length - 1] = ret->src[ret->i];
                                ret->token[length]     = 0;
                                continue;
                        }
                        ret->i++;
                        switch(ret->src[ret->i]) {
                        case '\\':
                                        ret->token[length - 1] = '\\';
                                ret->token[length]     = 0;
                                continue;
                        case 'n':
                                ret->token[length - 1] = '\n';
                                ret->token[length]     = 0;
                                continue;
                        case 'r':
                                ret->token[length - 1] = '\r';
                                ret->token[length]     = 0;
                                continue;
                        case 't':
                                ret->token[length - 1] = '\t';
                                ret->token[length]     = 0;
                                continue;
                        case '\"':
                                ret->token[length - 1] = '\"';
                                ret->token[length]     = 0;
                                continue;
                        }
                }
                ret->p = ret->i + 1;
                return true;
        }

        for(; !(isspace(ret->src[ret->i]) || is_punctuator(ret->src[ret->i])); ret->i++);


        strtol(ret->src + ret->p, &eptr, 10);
        if(eptr == ret->src + ret->i) {
                ret->isnum = true;
                if(ret->src[ret->i] == '.') {
                        ret->isfloat = true;
                        for(ret->i += 1; !(isspace(ret->src[ret->i]) || is_punctuator(ret->src[ret->i])); ret->i++);
                }
        }

        ret->token = realloc(ret->token, ret->i - ret->p + 1);
        memcpy(ret->token, ret->src + ret->p, ret->i - ret->p);
        ret->token[ret->i - ret->p] = 0;

        if(ret->isnum) {
                ret->valuei = strtoll(ret->token, NULL, 0x0A);
        } else if(ret->isfloat) {
                ret->valuef = strtof(ret->token, NULL);
        }

        if(!ret->isnum && (isalpha(ret->src[ret->p]) || ret->src[ret->p] == '_')) {
                for(i = ret->p; i < ret->i && (isalnum(ret->src[i]) || ret->src[i] == '_'); i++);
                ret->isstring = i == ret->i && !is_keyword(ret->token);
        }

        ret->p = ret->i;
        return true;
}

bool peek_token(struct lexer *ret, char **token_ret, uint32_t *flags) {
        struct lexer ret_cpy;
        bool ret_val;

        memcpy(&ret_cpy, ret, sizeof(*ret));
        ret->token = malloc(1);

        ret_val = consume_token(ret);
        *flags = ret->isstring * ISSTRING | ret->isfloat * ISFLOAT | ret->isnum * ISNUM;
        *token_ret = ret->token;
        memcpy(ret, &ret_cpy, sizeof(*ret));


        return ret_val;
}
