#ifndef VFETCH_H
#define VFETCH_H
#include <string.h>
/* Whether the CPU packs every draw's vertices (gfx_gpu.c, vf_plan) instead of the vertex shader decoding them. AMD's own
 * shader compiler, the one its Windows driver still uses for the Radeon RX 400 and RX 500, gets the decoding shader
 * wrong: broken letters and geometry (issues 4, 10, 15), right with the CPU's records on the same driver (26.12.1). The
 * newer Radeons, on LLPC, are fine. A driver of 2021 names no compiler ("21.9.1"): taken as the old one, slower but right.
 * env: RECOMP_GPU_CPU_VFETCH, 1 or 0 to choose; name, info: SDL's driver name and info strings. */
static inline int vfetch_on_cpu(const char *env, const char *name, const char *info) {
	if (env && *env) return *env != '0';
	return name && info && !strcmp(name, "AMD proprietary driver") && !strstr(info, "(LLPC)");
}
#endif
