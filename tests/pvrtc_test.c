/* The GPU uploads' texture decode (whole PVRTC levels, BC blocks) against the texel-by-texel reference, on random
 * blocks: every PVRTC format, layout and the odd sizes, whatever the game's own textures happen to hold. */
#undef NDEBUG
#include <assert.h>
#include "../src/gfx/gfx_soft.c"
uint8_t *recomp_mem;
void window_present(uint32_t base, uint32_t w, uint32_t h, uint32_t pitch) {} void gfx_gpu_builds_stop(void) {} void gfx_vis_write(uint32_t addr, uint32_t count) {}   /* (the rest of gfx_soft.c wants them linked; never called here) */
static uint32_t rnd(void) { static uint32_t s = 2463534242u; s ^= s << 13; s ^= s >> 17; return s ^= s << 5; }
int main(void) {
	enum { AT = 4096, N = 16 << 20 };
	recomp_mem = malloc(AT + N); uint8_t *a = malloc(4 * 1024 * 1024), *b = malloc(4 * 1024 * 1024);
	for (uint32_t i = 0; i < AT + N; i += 4) { uint32_t v = rnd(); memcpy(recomp_mem + i, &v, 4); }
	static const uint16_t sizes[][2] = {{256, 256}, {128, 64}, {64, 128}, {32, 256}, {16, 16}, {8, 8}, {4, 4}, {2, 2}, {1, 1}, {16, 4}, {4, 32}, {60, 36}, {100, 50}, {512, 512}};
	int n = 0;
	for (uint32_t f = 0x80; f <= 0x88; f++) for (int layout = 0; layout < 3; layout++) for (unsigned s = 0; s < sizeof sizes / sizeof *sizes; s++) {
		if (f == 0x84) continue;
		GfxTexture t = {0}; t.data = AT + 8 * (rnd() % 1000); t.format = f << 24; t.u_mode = (uint8_t)(layout << 4); t.width = sizes[s][0]; t.height = sizes[s][1];
		if (f < 0x84) {
			gfx_decode_texture_rgba8(&t, a); decode_rgba8_generic(&t, b);
			for (uint32_t i = 0; i < 4u * t.width * t.height; i++) if (a[i] != b[i]) { printf("format %#x layout %d %ux%u: byte %u is %u, not %u\n", f, layout, t.width, t.height, i, a[i], b[i]); return 1; }
		} else {
			uint32_t bsz = (uint32_t)gfx_texture_blocks(&t, a), i = 0;
			for (uint32_t y = 0; y < (t.height + 3u) / 4; y++) for (uint32_t x = 0; x < (t.width + 3u) / 4; x++, i++) assert(!memcmp(a + bsz * i, recomp_mem + t.data + bsz * block_index(&t, x, y), bsz));
		}
		n++;
	}
	printf("%d levels identical\n", n);
	return 0;
}
