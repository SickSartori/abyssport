/* The name in "C:\Users\name\..." (Wine's "Z:\home\name\" too) becomes stars: players put their logs on GitHub. As in
 * mc3port's (xport, src/pc/log.cpp), but for a whole file as well: the text keeps its length, and a name ends with its line. */
#pragma once
#include <ctype.h>
#include <stddef.h>
#include <string.h>

static inline void hide_user_names(char *text, size_t size) {
	static const char *const folders[] = {"/users/", "/home/"};
	for (size_t i = 0; i < size; i++) for (int k = 0; k < 2; k++) {
		const char *f = folders[k]; size_t n = 0;
		while (f[n] && i + n < size && (text[i + n] == '\\' ? '/' : tolower((unsigned char)text[i + n])) == f[n]) n++;
		if (f[n]) continue;
		for (size_t at = i + n; at < size && !strchr("\\/\r\n", text[at]); at++) text[at] = '*';   /* (a 0 ends it too) */
	}
}
