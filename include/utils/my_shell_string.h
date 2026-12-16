#include <stddef.h>
#ifndef MY_SHELL_STRING_H
#define MY_SHELL_STRING_H

#define STR_INIT_CAPACITY 16
#define STR_PASS 0
#define STR_FAIL -1

/*
 * struct string - growable, NUL-terminated string buffer
 *
 * A struct string must be zero-initialised ({0}) or passed through
 * str_init() before any other call. All functions require a non-NULL
 * @s (checked with assert). str_push, str_append and str_take return
 * failure only when memory allocation fails. str_take transfers
 * ownership of the buffer to the caller, who must free() it.
 * str_free(NULL) is a no-op. str_append must not be given a pointer
 * into @s->buf.
 */
struct string {
	char *buf;
	size_t size;
	size_t capacity;
};

int str_init(struct string *s);
int str_push(struct string *s, char ch);
int str_append(struct string *s, const char *ch, size_t n);
char *str_take(struct string *s);
void str_free(struct string *s);

#endif
