/* The driver strings are the ones players' logs show ("gpu: vulkan device ..., driver ..."). */
#undef NDEBUG
#include <assert.h>
#include "vfetch.h"
int main(void) {
	const char *amd = "AMD proprietary driver", *sc = "26.12.1 (AMD proprietary shader compiler)", *llpc = "26.12.1 (LLPC)";
	assert(vfetch_on_cpu(0, amd, sc));
	assert(vfetch_on_cpu("", amd, sc));
	assert(!vfetch_on_cpu("0", amd, sc));
	assert(vfetch_on_cpu(0, amd, "21.9.1"));   /* (not from a player: the string geeks3d.com shows for that driver) */
	assert(!vfetch_on_cpu(0, amd, llpc));
	assert(vfetch_on_cpu("1", amd, llpc));
	assert(!vfetch_on_cpu(0, "NVIDIA", "621.47"));
	assert(!vfetch_on_cpu(0, "Intel Corporation", "101.7088"));
	assert(!vfetch_on_cpu(0, "radv", "Mesa 25.0.0"));
	assert(!vfetch_on_cpu(0, 0, "2.0.353"));
	assert(!vfetch_on_cpu(0, amd, 0));
	return 0;
}
