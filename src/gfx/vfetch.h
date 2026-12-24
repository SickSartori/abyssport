#ifndef VFETCH_H
#define VFETCH_H
#include <string.h>
/* Whether the CPU packs every draw's vertices (gfx_gpu.c, vf_plan) instead of the vertex shader decoding them. AMD's own
 * shader compiler, the one its Windows driver still uses for the Radeon RX 400 and RX 500, gets the decoding shader
 * wrong: broken letters and geometry (issues 4, 10, 15), right with the CPU's records on the same driver (26.12.1). The
 * newer Radeons, on LLPC, are fine. env: RECOMP_GPU_CPU_VFETCH, 1 or 0 to choose; driver: SDL's driver info string. */
static inline int vfetch_on_cpu(const char *env, const char *driver) {
	if (env && *env) return *env != '0';
	return driver && strstr(driver, "AMD proprietary shader compiler") != 0;
}
#endif
