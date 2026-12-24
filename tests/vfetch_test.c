/* The driver strings are the ones players' logs show ("gpu: vulkan device ..., driver ..."). */
#undef NDEBUG
#include <assert.h>
#include "vfetch.h"
int main(void) {
	const char *sc = "26.12.1 (AMD proprietary shader compiler)", *llpc = "26.12.1 (LLPC)";
	assert(vfetch_on_cpu(0, sc));
	assert(vfetch_on_cpu("", sc));
	assert(!vfetch_on_cpu("0", sc));
	assert(!vfetch_on_cpu(0, llpc));
	assert(vfetch_on_cpu("1", llpc));
	assert(!vfetch_on_cpu(0, "621.47"));
	assert(!vfetch_on_cpu(0, "101.7088"));
	assert(!vfetch_on_cpu(0, 0));
	return 0;
}
