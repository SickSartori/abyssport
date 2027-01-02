/* The game's trophies, told to RecompLauncher (Recomp Achievements); nothing happens when it did not start the game. */
#pragma once
void achievements_start(void);
void achievements_trophy(unsigned id);           /* the game unlocked one of its trophies */
void achievements_save_read(const char *path);   /* a file of the saves was opened to read (its path on the PC) */
void achievements_casual(const char *reason);    /* unlocks don't count for the rankings from now on */
