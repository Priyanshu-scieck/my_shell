#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <assert.h>
#include "utils/my_shell_string.h"

static int str_reserve(struct string *s, size_t extra)
{
	assert(s);
	size_t need = s->size + extra + 1;
	if (s->buf && need <= s->capacity)
		return STR_PASS;

	size_t cap = s->capacity ? s->capacity : STR_INIT_CAPACITY;
	while (cap < need)
		cap *= 2;

	bool fresh = !s->buf;
	char *temp = realloc(s->buf, cap);
	if (!temp)
		return STR_FAIL;
	s->buf = temp;
	s->capacity = cap;
	if (fresh)
		s->buf[0] = '\0';

	return STR_PASS;
}

int str_init(struct string *s)
{
	assert(s);
	if (str_reserve(s, 1) == STR_FAIL)
		return STR_FAIL;

	return STR_PASS;
}

int str_push(struct string *s, char ch)
{
	assert(s);
	if (str_reserve(s, 1) == STR_FAIL)
		return STR_FAIL;

	s->buf[s->size++] = ch;
	s->buf[s->size] = '\0';
	return STR_PASS;
}

int str_append(struct string *s, const char *str, size_t n)
{
	assert(s);
	if (str_reserve(s, n) == STR_FAIL)
		return STR_FAIL;

	memcpy((s->buf + s->size), str, n);
	s->size += n;
	s->buf[s->size] = '\0';
	return STR_PASS;
}

char *str_take(struct string *s)
{
	assert(s);
	if (str_reserve(s, 0) == STR_FAIL)
		return NULL;
	
	char *out = s->buf;
	s->buf = NULL;
	s->size = 0;
	s->capacity = 0;
	return out;
}

void str_free(struct string *s)
{
	free(s->buf);
	s->buf = NULL;
	s->size = 0;
	s->capacity = 0;
}
