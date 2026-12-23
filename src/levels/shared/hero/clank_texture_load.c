#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L01_00425FE0 */
#include "vu0.h"
typedef unsigned int U64_00425FE0 __attribute__((mode(DI)));
typedef struct { s32 sector; s32 size; } ClankWadExtent;
typedef struct {
    u8 pad0[0x1EB4];
    s32 base;                      /* 0x1EB4: the WAD's first sector */
    u8 pad1EB8[0x1FB8 - 0x1EB8];
    ClankWadExtent armor[80];    /* 0x1FB8 */
    ClankWadExtent clank[20];    /* 0x2238 */
} ClankTextureToc;
typedef struct { u8 pad0[0x60]; } __attribute__((aligned(16))) LoadImage_00425FE0;
/* Clank's texture state (16 bytes, the core's .extern size): his texture number, then the TEX0 he
   draws with. Small data: retail stores the number through $gp in a delay slot and the TEX0 at
   symbol + 8 as one unsplit macro (Ps2EeAs lui $at) (docs/build/globals.md, "Small data at an
   offset stays out of delay slots"). */
typedef struct {
    s32 index;
    s32 pad4;
    U64_00425FE0 tex0;
} ClankTextureState;
extern ClankTextureState clank_texture_state __attribute__((section(".sdata")));
extern u8 *dma_packet_buffers_veldin[];
extern s32 dma_packet_buffer_index_veldin;
extern ClankTextureToc disc_toc;
extern s32 gs_buffer_addresses[];
extern void packet_wait_flags(s32);
/* s32, as the core's: a call's result in $v0 keeps local-alloc's next quantity out of $v0 */
extern s32 disc_read_update(s32);
extern s32 disc_read(void *, s32, s32);
extern s32 sceGsSetDefLoadImage(void *, s16, s16, s16, s32, s32, s16, s16);
extern void flush_cache_syscall(s32);
extern void sceGsExecLoadImage(void *, void *);
extern s32 WaitGsPathsIdle(s32, s32);

/* clank_texture_load: Clank's texture n (0 on a new game), from the pairs after the armor entries,
   to the GS: palette, then pixels, then the TEX0 Clank draws with. */
void clank_texture_load(s32 n) {
    LoadImage_00425FE0 li;
    u8 *buf;
    u8 *pal;
    s32 *tex;
    s32 tbw;
    s32 lg;

    clank_texture_state.index = n;
    packet_wait_flags(1);
    buf = dma_packet_buffers_veldin[1 - dma_packet_buffer_index_veldin];
    disc_read_update(1);
    pal = buf + 0x20;
    disc_read(buf, disc_toc.clank[n].sector + disc_toc.base, disc_toc.clank[n].size);
    sceGsSetDefLoadImage(&li, gs_buffer_addresses[7] >> 8, 1, 0, 0, 0, 16, 16);
    flush_cache_syscall(0);
    sceGsExecLoadImage(&li, pal);
    WaitGsPathsIdle(0, 0);
    tex = (s32 *)buf;
    tbw = tex[2] >> 6;
    if (tbw <= 0) {
        tbw = 1;
    }
    lg = 30 - plzcw_asm(tex[2]);
    sceGsSetDefLoadImage(&li, gs_buffer_addresses[12] >> 8, tbw, 0x1B, 0, 0, ((s16 *)tex)[4], ((s16 *)tex)[6]);
    flush_cache_syscall(0);
    sceGsExecLoadImage(&li, buf + 0x420);
    WaitGsPathsIdle(0, 0);
    /* TEX0: TBP the pixels, TBW, PSM 0x1B (PSMT8H), TW = TH = log2(width), TCC 1, CBP the palette,
       CLD 4 */
    clank_texture_state.tex0 = (U64_00425FE0)(gs_buffer_addresses[12] >> 8) | ((U64_00425FE0)tbw << 14) |
        ((U64_00425FE0)0x1B << 20) | ((U64_00425FE0)lg << 26) | ((U64_00425FE0)lg << 30) |
        ((U64_00425FE0)1 << 34) | ((U64_00425FE0)(gs_buffer_addresses[7] >> 8) << 37) | ((U64_00425FE0)4 << 61);
}
/* localdecomp:end func_L01_00425FE0 */
