#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"

/* localdecomp:start func_L01_003BE0B8 */
/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */
typedef struct { s32 w0; f32 f4; s32 w8; f32 fc; s32 w10; s32 w14; u8 pad18[0x60 - 0x18]; f32 f60; f32 f64; } SrcData;
typedef struct {
    u8 pad0[0x2f0]; s32 w2f0; f32 f2f4; s32 w2f8;
    u8 pad2fc[0x320 - 0x2fc]; s32 w320;
    u8 pad324[0x334 - 0x324]; f32 f334; f32 f338;
} DstData;
typedef struct { u8 pad0[0x43]; u8 b43; } X;
extern void moby_anim_blend(void *, s32, s32, s32);
/* Copies the spawn settings from the spawner moby's pvars into the moby's, defaulting two values
   to 15 and 100, then blends to animation 1. */
void veldin_moby_copy_spawner_settings(void *moby, SrcData *spawner) {
    SrcData *settings;
    DstData *pvars;
    settings = *(SrcData **)((u8 *)spawner + 0x68);
    pvars = *(DstData **)((u8 *)moby + 0x68);
    pvars->w2f0 = settings->w0;
    if (settings->f4 > 0.0f) pvars->f2f4 = settings->f4;
    pvars->w2f8 = settings->w8;
    /* Overwrites the value set two lines up; the parallel copy suggests +0x2FC was meant. */
    if (settings->fc > 0.0f) pvars->f2f4 = settings->fc;
    pvars->w320 = settings->w14;
    if (settings->f60 > 0.0f) pvars->f334 = settings->f60;
    else pvars->f334 = 15.0f;
    if (settings->f64 > 0.0f) pvars->f338 = settings->f64;
    else pvars->f338 = 100.0f;
    if (((X *)moby)->b43 != 1) moby_anim_blend(moby, 1, 0, 0);
}
/* localdecomp:end func_L01_003BE0B8 */
