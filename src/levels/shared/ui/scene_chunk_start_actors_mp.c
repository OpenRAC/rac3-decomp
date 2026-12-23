#include "common.h"

typedef struct { u8 p0[6]; u8 b6; u8 p7[5]; u8 bC; u8 pD[0x3B]; s32 w48[1]; } W_5A3010;
typedef struct { u8 p0[0x24]; W_5A3010 *w24; u8 p28[0xA]; u16 h32; u16 h34; u8 p36[2]; long d38; u8 p40[2]; u8 b42; u8 b43; u8 p44[0x1E]; u8 b62; u8 b63; u8 p64[4]; s32 w68; u8 p6C[0x2C]; s32 w98; u8 p9C[0xE]; s16 hAA; u8 pAC[8]; s16 hB4; } O_5A3010;
typedef struct { u8 p0[0x30]; s32 w30; u8 p34[4]; s32 w38; u8 p3C[4]; s16 h40; u8 p42[2]; s16 h44; u8 p46[2]; s16 h48; u8 p4A[0xA]; s32 w54; u8 p58[0xC]; s32 w64; u8 *w68; s32 w6C; u8 p70[0xC]; s16 h7C; s16 h7E; u8 p80[0x120]; O_5A3010 *arr[1]; } G_5A3010;

/* localdecomp:start func_L39_005A4BE8 */
extern G_5A3010 D_L39_0025CEC0;
extern s32 D_L39_001F0A00[];
extern void func_L39_005C29A0(s32, s32);
extern void func_L39_005C2B10(s32);

/* Reads chunk index of the current scene (probably a cinematic) from disc into its staging
   buffer and waits for the read. The sector offsets come from a table with 332 words per scene.
   Returns 1. */
s32 func_L39_005A4BE8(s32 index)
{
    s32 buffer = D_L39_0025CEC0.w6C;
    s32 d = 0x8000;
    s32 scene = D_L39_0025CEC0.w30;
    s32 k = 332;
    s32 n = scene * k;
    s32 *toc_base = D_L39_001F0A00;
    u8 *x;
    u8 *t;
    s32 j = index + 1;
    s32 j4 = j * 4;
    s32 start_sector;
    s32 end_sector;

    k = (s32)toc_base + d;
    x = (u8 *)k;
    t = x + 0x1258;

    start_sector = *(s32 *)((u8 *)t + (n + index * 4));
    end_sector = *(s32 *)((u8 *)t + (j4 + n));

    d = end_sector - start_sector;
    if (d > 0) {
        func_L39_005C29A0(buffer, start_sector + *(s32 *)(x + 0x121c));
        func_L39_005C2B10(0);
    }
    return 1;
}
/* localdecomp:end func_L39_005A4BE8 */

/* localdecomp:start func_L39_005A4C78 */
extern G_5A3010 D_L39_0025CEC0;
extern O_5A3010 *D_L39_0024B9CC;
extern void func_001264E0(s32);
extern void func_003A0760(u8 *, u32);
extern void func_003C25D8(O_5A3010 *, s32);
extern O_5A3010 *func_003C24B0(s32, s32);
/* Unpacks the scene chunk just read (probably a cinematic) and prepares its actors: spawns any
   moby not yet created, gives it an animation slot and points its animation sequences and pvars
   into the chunk. */
void func_L39_005A4C78(void) {
    u8 *chunk;
    s32 *entry_offsets;
    s32 *entry;
    s32 i, k, moby_class, b, x;
    s32 pvar_addr;
    O_5A3010 *actor;
    func_001264E0(0);
    func_003A0760((u8 *)D_L39_0025CEC0.w6C, (u32)D_L39_0025CEC0.w68);
    func_001264E0(0);
    chunk = D_L39_0025CEC0.w68;
    D_L39_0025CEC0.w38 = 0;
    entry_offsets = (s32 *)(chunk + 0x14);
    D_L39_0025CEC0.h40 = *(u16 *)(chunk + 0);
    x = *(s32 *)(chunk + 4);
    D_L39_0025CEC0.h48 = *(u16 *)(chunk + 8);
    D_L39_0025CEC0.h44 = *(u16 *)(chunk + 0xC);
    D_L39_0025CEC0.w64 = (s32)chunk + *(s32 *)(chunk + 0x10);
    if (x != 0) {
        D_L39_0025CEC0.h7C = x;
        D_L39_0025CEC0.h7E = (x >> 16) + 1;
    }
    for (i = 0; i < D_L39_0025CEC0.h44; i++) {
        entry = (s32 *)(chunk + *entry_offsets++);
        moby_class = *entry;
        entry += 3;
        pvar_addr = (s32)chunk + *entry++;
        if (moby_class == 0x215 || moby_class == 0x10D1) moby_class = 0xD54;
        actor = D_L39_0025CEC0.arr[i];
        if (actor == 0) {
            if (moby_class == 0) {
                actor = D_L39_0024B9CC;
                func_003C25D8(actor, 0);
            } else {
                actor = func_003C24B0(moby_class, 0);
            }
            actor->h32 = 0x1FF;
            actor->b62 = 0xFF;
            actor->h34 |= 6;
            actor->w98 = 0;
            actor->hB4 = 0;
            actor->d38 = 0x0038383800000000L;
            if (actor->w24->b6 != 0) actor->b63 = 0x18;
            b = actor->w24->bC;
            actor->w24->bC = b + 1;
            actor->b42 = b;
            actor->b43 = b;
            D_L39_0025CEC0.arr[i] = actor;
            if (actor->hAA == 0xD54) D_L39_0025CEC0.w54 = (s32)actor;
        }
        actor->w68 = pvar_addr;
        actor->w24->w48[actor->b42] = (s32)entry;
        for (k = 0; k < ((u8 *)entry)[0x10]; k++) {
            s32 *q = (s32 *)((u8 *)entry + 0x1C);
            q[k] = (s32)entry + q[k];
        }
    }
}
/* localdecomp:end func_L39_005A4C78 */
