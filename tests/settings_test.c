/* The settings files (src/core/settings.c) while another program holds one: nothing in it gets lost, and what could not be
 * written goes in at the next save. */
#include <windows.h>
#include <pthread.h>
#include <stdio.h>
#include <string.h>
#include "settings.h"

static int failed;
#define CHECK(x) do { if (!(x)) { failed = 1; printf("%s:%d: %s\n", __FILE__, __LINE__, #x); } } while (0)

static const char *const path = "settings_test.ini";
static int in_file(const char *line) {
	char b[4096]; FILE *f = fopen(path, "r"); if (!f) return 0;
	b[fread(b, 1, sizeof b - 1, f)] = 0; fclose(f);
	return strstr(b, line) != 0;
}
static HANDLE hold(DWORD share) { return CreateFileA(path, GENERIC_READ, share, 0, OPEN_EXISTING, 0, 0); }
static volatile LONG over;
static void *busy(void *u) {   /* the file taken and let go, over and over */
	while (!over) { HANDLE h = hold(0); if (h != INVALID_HANDLE_VALUE) CloseHandle(h); }
	return u;
}

int main(void) {
	remove(path);
	settings_load(path);
	settings_set_str("game_language", "it"); settings_set_int("volume", 40);
	settings_save();   /* no file yet: made */
	CHECK(in_file("game_language = it") && in_file("volume = 40"));

	/* held so that it can be replaced but not read, and so that it can't be touched at all */
	const DWORD share[] = {FILE_SHARE_DELETE, 0};
	for (int i = 0; i < 2; i++) {
		HANDLE h = hold(share[i]); CHECK(h != INVALID_HANDLE_VALUE);
		settings_set_int(i ? "fullscreen" : "vsync", 1);
		settings_save();
		CloseHandle(h);
		CHECK(in_file("game_language = it") && in_file("volume = 40"));
		settings_save();   /* free again, nothing changed since */
		CHECK(in_file(i ? "fullscreen = 1" : "vsync = 1"));
	}
	/* held by a program that reads it: read, not replaced */
	HANDLE h = hold(FILE_SHARE_READ); settings_set_int("volume", 55); settings_save(); CloseHandle(h);
	settings_save();
	CHECK(in_file("volume = 55") && in_file("game_language = it") && in_file("vsync = 1") && in_file("fullscreen = 1"));

	/* let go between the reading and the writing of a save */
	pthread_t t; pthread_create(&t, 0, busy, 0);
	for (int i = 0; i < 300; i++) { settings_set_int("volume", i); settings_save(); }
	over = 1; pthread_join(t, 0);
	settings_save();
	CHECK(in_file("game_language = it"));   /* saved long before, not touched since */
	CHECK(in_file("volume = 299") && in_file("vsync = 1") && in_file("fullscreen = 1"));
	remove(path);
	return failed;
}
