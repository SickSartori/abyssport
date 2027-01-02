/* Recomp Achievements: the game's own trophies told to RecompLauncher, which lists them, shows the notice and keeps them.
 * The channel is https://github.com/elripalda/RecompAchievements (docs/SPEC.md): the launcher starts the game with
 * RL_SESSION, a named pipe, and each side writes one JSON object a line. Ours sends events only (trophy_id_001 ...
 * trophy_id_055, the ids of the game's TROPHY.TRP), so this file is all it takes: their library brings rules on the
 * game's memory we don't use, under a licence that can't be linked into a GPL program. Without RL_SESSION nothing here runs.
 * A thread of its own does the talking: the game only leaves a line here, and never waits for the launcher. */
#include <windows.h>
#include <pthread.h>
#include <stdarg.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "abyss_version.h"
#include "achievements.h"
extern unsigned long long display_frames(void);   /* display.c */

static pthread_mutex_t mu = PTHREAD_MUTEX_INITIALIZER;
static char out[8192]; static size_t out_n;   /* the lines not sent yet; they wait here while there is no connection */

static void say(const char *fmt, ...) {   /* one line; under the lock */
	va_list ap; va_start(ap, fmt); const int n = vsnprintf(out + out_n, sizeof out - out_n, fmt, ap); va_end(ap);
	if (n > 0 && out_n + (size_t)n < sizeof out) out_n += (size_t)n;   /* shortcut: full, the line is lost; every trophy twice still fits */
}

static HANDLE connect_to(const char *session) {
	char path[300]; snprintf(path, sizeof path, "%s%s", strncmp(session, "\\\\.\\pipe\\", 9) ? "\\\\.\\pipe\\" : "", session);
	HANDLE h = CreateFileA(path, GENERIC_READ | GENERIC_WRITE, 0, 0, OPEN_EXISTING, 0, 0);
	if (h == INVALID_HANDLE_VALUE) return h;   /* (busy or gone: again in 2 s) */
	static const char hello[] = "{\"t\":\"hello\",\"sdk\":1,\"console\":\"\",\"memory\":false,\"game\":\"abyssport\",\"version\":\"" ABYSS_VERSION_STR "\"}\n";
	DWORD w;
	if (WriteFile(h, hello, sizeof hello - 1, &w, 0)) return h;
	CloseHandle(h); return INVALID_HANDLE_VALUE;
}

/* What the launcher writes is read so that it never fills the pipe. Only its list wants an answer: no rules of ours to
 * run. The list is one long line, its type at the start. 0 when the launcher is gone. */
static int listen_to(HANDLE h) {
	static char line[64]; static size_t n; char b[4096]; DWORD avail, got;
	for (;;) {
		if (!PeekNamedPipe(h, 0, 0, 0, &avail, 0)) { n = 0; return 0; }
		if (!avail) return 1;
		if (!ReadFile(h, b, avail < sizeof b ? avail : sizeof b, &got, 0)) { n = 0; return 0; }
		for (DWORD i = 0; i < got; i++) {
			if (b[i] != '\n') { if (n < sizeof line - 1) line[n++] = b[i]; continue; }
			line[n] = 0; n = 0;
			if (!strstr(line, "\"list\"")) continue;
			pthread_mutex_lock(&mu); say("{\"t\":\"list_ok\",\"rules\":0,\"boards\":0,\"presence\":false}\n"); pthread_mutex_unlock(&mu);
		}
	}
}

static void *talk(void *session) {
	HANDLE h = INVALID_HANDLE_VALUE; char b[sizeof out]; int told = 0;
	for (;; Sleep(50)) {
		if (h == INVALID_HANDLE_VALUE) {
			h = connect_to(session);
			if (!told++) fprintf(stderr, "achievements: %s\n", h == INVALID_HANDLE_VALUE ? "RecompLauncher does not answer yet" : "connected to RecompLauncher");
			if (h == INVALID_HANDLE_VALUE) { Sleep(2000); continue; }
		}
		pthread_mutex_lock(&mu); const size_t n = out_n; memcpy(b, out, n); pthread_mutex_unlock(&mu);
		DWORD w;
		if (!listen_to(h) || (n && !WriteFile(h, b, (DWORD)n, &w, 0))) { CloseHandle(h); h = INVALID_HANDLE_VALUE; continue; }   /* the lines stay: the launcher counts one that arrives twice once */
		if (n) { pthread_mutex_lock(&mu); memmove(out, out + n, out_n -= n); pthread_mutex_unlock(&mu); }
	}
	return 0;
}

static int on(void) { static int v = -1; if (v < 0) { const char *e = getenv("RL_SESSION"); v = e && *e; } return v; }

void achievements_start(void) {
	static int once; pthread_t t;
	if (!on() || __atomic_exchange_n(&once, 1, __ATOMIC_ACQ_REL)) return;
	if (getenv("RECOMP_UC_LUA") || getenv("RECOMP_INPUT_PLAY")) achievements_casual("scripted");
	if (!pthread_create(&t, 0, talk, getenv("RL_SESSION"))) pthread_detach(t);
}

void achievements_trophy(unsigned id) {
	fprintf(stderr, "    trophy %u\n", id);
	if (!on()) return;
	pthread_mutex_lock(&mu); say("{\"t\":\"event\",\"name\":\"trophy_id_%03u\",\"frame\":%llu}\n", id, display_frames()); pthread_mutex_unlock(&mu);
}

/* The trophies a save already has: the first 56 bytes of its unlock.bin, one a trophy. The game never gives those again, and
 * up to 0.1.3 it marked them there with nobody told, so they are sent as the player's from before. Byte 0, the platinum, is
 * never earned: set, the file holds what the game starts from before it has a slot (every byte 1), not what the player did. */
static void had_already(const char *path) {
	static uint64_t told;
	unsigned char had[56]; FILE *f = fopen(path, "rb"); const size_t n = f ? fread(had, 1, sizeof had, f) : 0; if (f) fclose(f);
	if (n < sizeof had || had[0]) return;
	pthread_mutex_lock(&mu);
	for (int i = 1; i < 56; i++) if (had[i] == 1 && !(told >> i & 1)) { told |= 1ull << i; say("{\"t\":\"event\",\"name\":\"trophy_id_%03d\",\"frame\":%llu,\"earlier\":true}\n", i, display_frames()); }
	pthread_mutex_unlock(&mu);
}

/* Only unlock.bin tells that a save was loaded: the game also reads checkpoint.bin and playerweapons.bin each time it saves. */
void achievements_save_read(const char *path) {
	const size_t n = strlen(path);
	if (!on() || n < 10 || strcmp(path + n - 10, "unlock.bin")) return;
	fprintf(stderr, "achievements: a save was loaded\n");
	pthread_mutex_lock(&mu); say("{\"t\":\"save_loaded\",\"frame\":%llu}\n", display_frames()); pthread_mutex_unlock(&mu);
	had_already(path);
}

void achievements_casual(const char *reason) {
	if (!on()) return;
	fprintf(stderr, "achievements: unlocks are Casual from now on (%s)\n", reason);
	pthread_mutex_lock(&mu); say("{\"t\":\"casual\",\"reason\":\"%s\"}\n", reason); pthread_mutex_unlock(&mu);
}
