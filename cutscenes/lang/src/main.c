#include <stdarg.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "lex.h"
#include "utils.c"

void add_string(char **data, uint32_t *datalength, struct lexer *lexer, struct buf *output, struct labels *labels, struct fillins *fillins) {
        append_label(labels, "", strlen(*data), true);
        append_fillin(fillins, "", *datalength, output->length, 4);
        *datalength += strlen(lexer->token) + 1;
        *data = realloc(*data, *datalength);
        memcpy(*data + *datalength - strlen(lexer->token) - 1, lexer->token, strlen(lexer->token) + 1);
}
void p_add_string(char **data, uint32_t *datalength, const char *token, struct buf *output, struct labels *labels, struct fillins *fillins) {
        append_label(labels, "", strlen(*data), true);
        append_fillin(fillins, "", *datalength, output->length, 4);
        *datalength += strlen(token) + 1;
        *data = realloc(*data, *datalength);
        memcpy(*data + *datalength - strlen(token) - 1, token, strlen(token) + 1);
}

int main(int argc, char **argv) {
        char *src, *data, *xtok;
        struct lexer lexer;
        uint32_t i, datalength, datapos = 0, tmp, sprite_counter = 0, actor_counter = 0, xflags = 0;
        struct buf output;
        struct labels labels;
        struct fillins fillins;
        struct strlist sprites, functions, actors;
        if(argc < 2) {
                fprintf(stderr, "\033[1;33Usage:\033[m %s <input> <output>\n", argv[0]);
                exit(1);
        }

        read_file(&src, argv[1]);

        data = calloc(1,1);
        datalength = 0;
        create_buf(&output);


        create_labels(&labels);
        create_fillins(&fillins);

        create_strlist(&actors);
        create_strlist(&sprites);
        create_strlist(&functions);

        create_lexer(&lexer, src);
        while(consume_token(&lexer)) {
                /* Test Lexer
                fprintf(stderr, "%u (%u): %s\n", i, lexer.line, lexer.token);
                i += 1;
                */
                if(!strcmp(lexer.token, "version")) {
                        append_buf(&output, "\xFE", 1);

                        consume_token(&lexer);
                        p_assert(lexer.isnum && !lexer.isfloat, "Version expects integer (on line %u).\n", lexer.line);
                        append_buf(&output, &lexer.valuei, 1);
                } else if(!strcmp(lexer.token, "import")) {
                        append_buf(&output, "\x00", 1);
                        append_buf(&output, &sprite_counter, 4);

                        consume_token(&lexer);
                        p_assert(lexer.isstring, "Import expects path (on line %u).\n", lexer.line);
                        add_string(&data, &datalength, &lexer, &output, &labels, &fillins);
                        append_buf(&output, "\x00\x00\x00\x00", 4);
                        
                        consume_token(&lexer);
                        p_assert(!strcmp(lexer.token, "as"), "Import expects 'as' (on line %u).\n", lexer.line);
                        consume_token(&lexer);
                        p_assert(!strcmp(lexer.token, "%"), "Import expects '%' (on line %u).\n", lexer.line);

                        consume_token(&lexer);
                        p_assert(lexer.isstring, "Import expects identifier (on line %u).\n", lexer.line);
                        append_strlist(&sprites, lexer.token, sprite_counter);
                } else if(!strcmp(lexer.token, "extern")) {
                        append_buf(&output, "\x01", 1);

                        consume_token(&lexer);
                        p_assert(lexer.isnum && !lexer.isfloat, "Extern expects integer (on line %u).\n", lexer.line);
                        append_buf(&output, &lexer.valuei, 4);
                        tmp = lexer.valuei;

                        consume_token(&lexer);
                        p_assert(!strcmp(lexer.token, "as"), "Extern expects 'as' (on line %u).\n", lexer.line);
                        consume_token(&lexer);
                        p_assert(!strcmp(lexer.token, "$"), "Extern expects '$' (on line %u).\n", lexer.line);

                        consume_token(&lexer);
                        p_assert(lexer.isstring, "Extern expects identifier (on line %u).\n", lexer.line);
        
                        append_strlist(&functions, lexer.token, tmp);
                } else if(!strcmp(lexer.token, "choice")) {
                        append_buf(&output, "\x02", 1);
                        while(consume_token(&lexer) && strcmp(lexer.token, "end")) {
                                append_buf(&output, "\x03", 1);
                                p_assert(lexer.isstring, "Choice expects display-string (on line %u).\n", lexer.line);
                                xtok = malloc(strlen(lexer.token) + 1);
                                strcpy(xtok, lexer.token);

                                consume_token(&lexer);
                                p_assert(!strcmp(lexer.token, "="), "Extern expects '=>' (on line %u).\n", lexer.line);
                                consume_token(&lexer);
                                p_assert(!strcmp(lexer.token, ">"), "Extern expects '=>' (on line %u).\n", lexer.line);

                                consume_token(&lexer);
                                p_assert(lexer.isstring, "Choice expects identifier (on line %u).\n", lexer.line);
                                append_fillin(&fillins, lexer.token, -1, output.length, 4);
                                append_buf(&output, "\x00\x00\x00\x00", 4);
                                p_add_string(&data, &datalength, xtok, &output, &labels, &fillins);
                                append_buf(&output, "\x00\x00\x00\x00", 4);
                                free(xtok);
                        }
                        p_assert(!strcmp(lexer.token, "end"), "Unclosed choice (on line %u).\n", lexer.line);
                        append_buf(&output, "\x04", 1);
                } else if(!strcmp(lexer.token, "=")) {
                        append_buf(&output, "\x05", 1);
                        consume_token(&lexer);
                        p_assert(!strcmp(lexer.token, ">"), "Unexpected '=' (on line %u).\n", lexer.line);

                        consume_token(&lexer);
                        p_assert(lexer.isstring, "Goto ('=>') expects a string (on line %u).\n", lexer.line);
                        append_fillin(&fillins, lexer.token, -1, output.length, 4);
                        append_buf(&output, "\x00\x00\x00\x00", 4);
                } else if(!strcmp(lexer.token, "$")) {
                        append_buf(&output, "\x06", 1);
                        consume_token(&lexer);
                        p_assert(lexer.isstring, "Execution ('$') expects identifier (on line %u).\n", lexer.line);
                        p_assert(search_strlist(&functions, lexer.token, &tmp), "External function '%s' does not exist (on line %u).\n",
                                lexer.token, lexer.line);
                        append_buf(&output, &tmp, 4);
                } else if(!strcmp(lexer.token, "exit")) {
                        append_buf(&output, "\x0B", 1);
                } else if(!strcmp(lexer.token, "actor")) {
                        append_buf(&output, "\x07", 1);
                        append_buf(&output, &actor_counter, 4);
                        consume_token(&lexer);
                        p_assert(lexer.isstring, "Actor expects string (on line %u).\n", lexer.line);
                        add_string(&data, &datalength, &lexer, &output, &labels, &fillins);
                        append_buf(&output, "\x00\x00\x00\x00", 4);

                        peek_token(&lexer, &xtok, &xflags);
                        if(!strcmp(xtok, "as")) {
                                consume_token(&lexer);
                                consume_token(&lexer);
                                p_assert(lexer.isstring, "Actor expects identifier (on line %u).\n", lexer.line);
                        }

                        append_strlist(&actors, lexer.token, actor_counter);
                        actor_counter++;
                } else if(lexer.isstring) {
                        peek_token(&lexer, &xtok, &xflags);
                        if(!strcmp(xtok, ":")) {
                                append_label(&labels, lexer.token, output.length, false);
                                consume_token(&lexer);
                        } else if(!strcmp(xtok, "%")) {
                                append_buf(&output, "\x09", 1);
                                search_strlist(&actors, lexer.token, &tmp);
                                append_buf(&output, &tmp, 4);
                                consume_token(&lexer);
                                consume_token(&lexer);
                                p_assert(lexer.isstring, "Cannot assign nonexistent sprite to actor (on line %u).\n", lexer.line);
                                search_strlist(&sprites, lexer.token, &tmp);
                                append_buf(&output, &tmp, 4);
                        } else if(!strcmp(xtok, "(")) {
                                append_buf(&output, "\x0A", 1);
                                search_strlist(&actors, lexer.token, &tmp);
                                append_buf(&output, &tmp, 4);
                                consume_token(&lexer);
                                consume_token(&lexer);
                                p_assert(lexer.isnum, "Move '(' expects x position (on line %u).", lexer.line);
                                append_buf(&output, lexer.isfloat ? (float*)&lexer.valuei : &lexer.valuef, 4);
                                consume_token(&lexer);
                                p_assert(!strcmp(lexer.token, ","), "Move '(' expects comma (on line %u).", lexer.line);
                                consume_token(&lexer);
                                p_assert(lexer.isnum, "Move '(' expects y position (on line %u).", lexer.line);
                                append_buf(&output, lexer.isfloat ? (float*)&lexer.valuei : &lexer.valuef, 4);
                        } else if(xflags & ISSTRING) {
                                append_buf(&output, "\x08", 1);
                                search_strlist(&actors, lexer.token, &tmp);
                                append_buf(&output, &tmp, 4);
                                consume_token(&lexer);
                                add_string(&data, &datalength, &lexer, &output, &labels, &fillins);
                                append_buf(&output, "\x00\x00\x00\x00", 4);
                        }
                }
        }

        datapos = output.length;
        append_buf(&output, data, datalength);

        for(i = 0; i < labels.length; i++) {
                fprintf(stderr, "%s:[%u]\n", labels.names[i], labels.addresses[i] + labels.isdata[i] * datapos);
        }
        for(i = 0; i < fillins.length; i++) {
                fprintf(stderr, "%s :: ", fillins.label_names[i]);
                if(fillins.data_addrs[i] != -1) {
                        tmp = datapos + fillins.data_addrs[i];
                        fprintf(stderr, "%02X -> %u\n", tmp, fillins.addrs[i]);
                        memcpy(output.content + fillins.addrs[i], &tmp, fillins.lengths[i]);
                } else {
                        tmp = search_labels(&labels, fillins.label_names[i]);
                        fprintf(stderr, "%02X -> %u\n", labels.addresses[tmp], fillins.addrs[i]);
                        memcpy(output.content + fillins.addrs[i], labels.addresses + tmp, fillins.lengths[i]);
                }
        }

        for(i = 0; i < output.length; i++) {
                if(i != 0 && !(i % 0x08)) fprintf(stderr, "\n");
                fprintf(stderr, "%02X ", output.content[i]);
        }
        if(i % 0x08) fprintf(stderr, "\n");

        write_file(argv[2], output.content, output.length);

        /* Test Output */



        destroy_lexer(&lexer);
        destroy_labels(&labels);
        destroy_fillins(&fillins);
        destroy_buf(&output);

        exit(0);
}
