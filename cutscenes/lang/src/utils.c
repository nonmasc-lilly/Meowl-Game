#include <stdarg.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "lex.h"

void read_file(char **ret, const char *path) {
        FILE *fp;
        uint32_t length;

        fp = fopen(path, "r");
        if(fp == NULL) {
                fprintf(stderr, "\033[1;31mError:\033[m Could not read '%s'.\n", path);
                exit(1);
        }
        fseek(fp, 0L, SEEK_END);
        length = ftell(fp);
        *ret = calloc(1, length + 1);
        fseek(fp, 0L, SEEK_SET);
        fread(*ret, 1, length, fp);
        fclose(fp);
}
void write_file(const char *path, void *value, uint32_t length) {
        FILE *fp;
        fp = fopen(path, "w");
        if(fp == NULL) {
                fprintf(stderr, "\033[1;31mError:\033[m Could not write to '%s'\n", path);
                exit(1);
        }
        fseek(fp, 0L, SEEK_SET);
        fwrite(value, 1, length, fp);
        fclose(fp);
}

void p_assert(bool cond, const char *msg, ...) {
        va_list args;

        if(!cond) {
                va_start(args);
                vfprintf(stderr, msg, args);
                va_end(args);
                exit(1);
        }
}

struct buf {
        uint8_t *content;
        uint32_t length;
};

void create_buf(struct buf *ret) {
        ret->content = malloc(1);
        ret->length  = 0;
}
void destroy_buf(struct buf *ret) {
        free(ret->content);
}
void append_buf(struct buf *ret, const void *mem, uint32_t length) {
        ret->content = realloc(ret->content, ret->length + length);
        memcpy(ret->content + ret->length, mem, length);
        ret->length += length;
}

struct labels {
        const char **names;
        uint32_t *addresses;
        bool *isdata;
        uint32_t length;
};
void create_labels(struct labels *ret) {
        ret->length = 0;
        ret->isdata = malloc(1);
        ret->addresses = malloc(1);
        ret->names = malloc(1);
}
void destroy_labels(struct labels *ret) {
        uint32_t i;
        free(ret->addresses);
        free(ret->isdata);

        for(i = 0; i < ret->length; i++)
                free((char*)ret->names[i]);
        free(ret->names);
}
void append_label(struct labels *ret, const char *name, uint32_t address, bool isdata) {
        ret->length += 1;
        ret->addresses  = realloc(ret->addresses, sizeof(*ret->addresses) * ret->length);
        ret->names      = realloc(ret->names,     sizeof(*ret->names)     * ret->length);
        ret->isdata     = realloc(ret->isdata,    sizeof(*ret->isdata)    * ret->length);
        ret->addresses[ret->length - 1] = address;
        ret->isdata[ret->length - 1] = isdata;
        ret->names[ret->length - 1] = malloc(strlen(name) + 1);
        strcpy((char*)ret->names[ret->length - 1], name);
}
uint32_t search_labels(struct labels *ret, const char *label) {
        uint32_t i;
        for(i = 0; i < ret->length && strcmp(ret->names[i], label); i++);
        if(i == ret->length) return -1;

        return i;
}

struct fillins {
        const char    **label_names;
        uint32_t       *data_addrs;
        uint32_t       *addrs;
        uint32_t       *lengths;
        uint32_t        length;
};
void create_fillins(struct fillins *ret) {
        ret->label_names        = malloc(1);
        ret->data_addrs         = malloc(1);
        ret->addrs              = malloc(1);
        ret->lengths            = malloc(1);
        ret->length             = 0;
}
void destroy_fillins(struct fillins *ret) {
        uint32_t i;
        for(i = 0; i < ret->length; i++)
                free((char*)ret->label_names[i]);
        free(ret->label_names);
        free(ret->data_addrs);
        free(ret->lengths);
        free(ret->addrs);
}
void append_fillin(struct fillins *ret, const char *label, uint32_t data_addr, uint32_t addr, uint32_t length) {
        ret->length += 1;
        ret->label_names        = realloc(ret->label_names,    sizeof(*ret->label_names) * ret->length);
        ret->data_addrs         = realloc(ret->data_addrs,     sizeof(*ret->data_addrs)  * ret->length);
        ret->addrs              = realloc(ret->addrs,          sizeof(*ret->addrs)       * ret->length);
        ret->lengths            = realloc(ret->lengths,        sizeof(*ret->lengths)     * ret->length);

        ret->data_addrs[ret->length - 1]        = data_addr;
        ret->addrs[ret->length - 1]             = addr;
        ret->lengths[ret->length - 1]           = length;

        ret->label_names[ret->length - 1] = malloc(strlen(label) + 1);
        strcpy((char*)ret->label_names[ret->length - 1], label);
}


struct strlist {
        const char **keys;
        uint32_t *values;
        uint32_t length;
};
void create_strlist(struct strlist *ret) {
        ret->keys       = malloc(1);
        ret->values     = malloc(1);
        ret->length     = 0;
}
void destroy_strlist(struct strlist *ret) {
        uint32_t i;
        for(i = 0; i < ret->length; i++)
                free((char*)ret->keys[i]);
        free((char**)ret->keys[i]);
}
void append_strlist(struct strlist *ret, const char *key, uint32_t value) {
        ret->length += 1;
        ret->keys       = realloc(ret->keys,   sizeof(*ret->keys)   * ret->length);
        ret->values     = realloc(ret->values, sizeof(*ret->values) * ret->length);
        ret->values[ret->length - 1] = value;

        ret->keys[ret->length - 1] = malloc(strlen(key) + 1);
        strcpy((char*)ret->keys[ret->length - 1], key);
        
}
bool search_strlist(struct strlist *list, const char *key, uint32_t *ret) {
        uint32_t i;
        for(i = 0; i < list->length; i++) {
                if(!strcmp(list->keys[i], key)) {
                        *ret = list->values[i];
                        return true;
                }
        }
        return false;
}
