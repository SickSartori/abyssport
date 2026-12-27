/* The trophies on their way to RecompLauncher (src/core/achievements.c), with a pipe of our own in its place. */
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "achievements.h"
unsigned long long display_frames(void) { return 7; }

static HANDLE pipe_of(const char *name) { return CreateNamedPipeA(name, PIPE_ACCESS_DUPLEX, PIPE_TYPE_BYTE, 2, 4096, 4096, 0, 0); }
static void expect(HANDLE p, const char *want) {   /* the next line the game writes */
	char b[256]; size_t n = 0; DWORD got;
	while (n < sizeof b - 1 && ReadFile(p, b + n, 1, &got, 0) && got && b[n] != '\n') n++;
	b[n] = 0;
	if (strncmp(b, want, strlen(want))) { printf("got  %s\nwant %s\n", b, want); exit(1); }
}
static DWORD WINAPI late(void *x) { Sleep(20000); puts("no answer in 20 s"); exit(1); }

int main(void) {
	char name[64]; snprintf(name, sizeof name, "\\\\.\\pipe\\abyss-achievements-test-%lu", GetCurrentProcessId());
	HANDLE p = pipe_of(name); DWORD w;
	putenv(strcat(strcpy(malloc(100), "RL_SESSION="), name + 9));   /* (the name alone, without \\.\pipe\) */
	CreateThread(0, 0, late, 0, 0, 0);
	char save[300]; GetTempPathA(200, save); strcat(save, "abyss-achievements-test-unlock.bin");
	unsigned char had[1024] = {0}; had[7] = had[55] = 1;
	FILE *f = fopen(save, "wb"); fwrite(had, 1, sizeof had, f); fclose(f);
	achievements_save_read("x/checkpoint.bin"); achievements_start();   /* (not a load: the game reads it to save) */ achievements_start();
	ConnectNamedPipe(p, 0);
	expect(p, "{\"t\":\"hello\",\"sdk\":1,\"console\":\"\",\"memory\":false,\"game\":\"abyssport\",\"version\":\"");
	achievements_save_read(save); achievements_save_read(save);
	expect(p, "{\"t\":\"save_loaded\",\"frame\":7}");
	expect(p, "{\"t\":\"event\",\"name\":\"trophy_id_007\",\"frame\":7,\"earlier\":true}");
	expect(p, "{\"t\":\"event\",\"name\":\"trophy_id_055\",\"frame\":7,\"earlier\":true}");
	expect(p, "{\"t\":\"save_loaded\",\"frame\":7}");   /* (each trophy once) */
	memset(had, 1, sizeof had); f = fopen(save, "wb"); fwrite(had, 1, sizeof had, f); fclose(f);
	achievements_save_read(save); remove(save);   /* (all of them, the platinum too: not the player's) */
	expect(p, "{\"t\":\"save_loaded\",\"frame\":7}");
	achievements_trophy(54);
	expect(p, "{\"t\":\"event\",\"name\":\"trophy_id_054\",\"frame\":7}");
	static char list[20000]; memset(list, ' ', sizeof list); memcpy(list, "{\"t\": \"list\", \"achievements\": [", 31); memcpy(list + sizeof list - 16, "]}\n{\"t\":\"quiet\"}", 16);
	WriteFile(p, list, sizeof list, &w, 0); WriteFile(p, "\n", 1, &w, 0);   /* (longer than the pipe: only read, it goes through) */
	expect(p, "{\"t\":\"list_ok\",\"rules\":0,\"boards\":0,\"presence\":false}");
	/* the launcher goes and comes back: a trophy won meanwhile arrives after the new hello */
	CloseHandle(p); Sleep(200); achievements_trophy(1);
	p = pipe_of(name); ConnectNamedPipe(p, 0);
	expect(p, "{\"t\":\"hello\"");
	expect(p, "{\"t\":\"event\",\"name\":\"trophy_id_001\",\"frame\":7}");
	puts("ok"); return 0;
}
