#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"

typedef struct { u8 p0[6]; u8 b6; u8 p7[5]; u8 bC; u8 pD[0x3B]; s32 w48[1]; } SceneActorClassMp;
typedef struct { u8 p0[0x24]; SceneActorClassMp *w24; u8 p28[0xA]; u16 h32; u16 h34; u8 p36[2]; long d38; u8 p40[2]; u8 b42; u8 b43; u8 p44[0x1E]; u8 b62; u8 b63; u8 p64[4]; s32 w68; u8 p6C[0x2C]; s32 w98; u8 p9C[0xE]; s16 hAA; u8 pAC[8]; s16 hB4; } SceneActorMobyMp;
typedef struct { u8 p0[0x30]; s32 w30; u8 p34[4]; s32 w38; u8 p3C[4]; s16 h40; u8 p42[2]; s16 h44; u8 p46[2]; s16 h48; u8 p4A[0xA]; s32 w54; u8 p58[0xC]; s32 w64; u8 *w68; s32 w6C; u8 p70[0xC]; s16 h7C; s16 h7E; u8 p80[0x120]; SceneActorMobyMp *arr[1]; } ScenePlayerMp;

/* localdecomp:start func_L39_005A4BE8 */
extern ScenePlayerMp scene_player_mp;
extern s32 disc_toc_mp[];
extern void disc_read_start_mp(s32, s32);
extern void stream_pump_mp(s32);

/* Reads chunk index of the current scene (probably a cinematic) from disc into its staging
   buffer and waits for the read. The sector offsets come from a table with 332 words per scene.
   Returns 1. */
s32 scene_chunk_read_mp(s32 index)
{
    s32 buffer = scene_player_mp.w6C;
    s32 d = 0x8000;
    s32 scene = scene_player_mp.w30;
    s32 k = 332;
    s32 n = scene * k;
    s32 *toc_base = disc_toc_mp;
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
        disc_read_start_mp(buffer, start_sector + *(s32 *)(x + 0x121c));
        stream_pump_mp(0);
    }
    return 1;
}
/* localdecomp:end func_L39_005A4BE8 */

/* localdecomp:start func_L39_005A4C78 */
extern ScenePlayerMp scene_player_mp;
extern SceneActorMobyMp *D_L39_0024B9CC;
extern void mp_flush_cache(s32);
extern void wad_decompress(u8 *, u32);
extern void moby_init(SceneActorMobyMp *, s32);
extern SceneActorMobyMp *moby_spawn(s32, s32);
/* Unpacks the scene chunk just read (probably a cinematic) and prepares its actors: spawns any
   moby not yet created, gives it an animation slot and points its animation sequences and pvars
   into the chunk. */
void scene_chunk_start_actors_mp(void) {
    u8 *chunk;
    s32 *entry_offsets;
    s32 *entry;
    s32 i, k, moby_class, b, x;
    s32 pvar_addr;
    SceneActorMobyMp *actor;
    mp_flush_cache(0);
    wad_decompress((u8 *)scene_player_mp.w6C, (u32)scene_player_mp.w68);
    mp_flush_cache(0);
    chunk = scene_player_mp.w68;
    scene_player_mp.w38 = 0;
    entry_offsets = (s32 *)(chunk + 0x14);
    scene_player_mp.h40 = *(u16 *)(chunk + 0);
    x = *(s32 *)(chunk + 4);
    scene_player_mp.h48 = *(u16 *)(chunk + 8);
    scene_player_mp.h44 = *(u16 *)(chunk + 0xC);
    scene_player_mp.w64 = (s32)chunk + *(s32 *)(chunk + 0x10);
    if (x != 0) {
        scene_player_mp.h7C = x;
        scene_player_mp.h7E = (x >> 16) + 1;
    }
    for (i = 0; i < scene_player_mp.h44; i++) {
        entry = (s32 *)(chunk + *entry_offsets++);
        moby_class = *entry;
        entry += 3;
        pvar_addr = (s32)chunk + *entry++;
        if (moby_class == 0x215 || moby_class == 0x10D1) moby_class = 0xD54;
        actor = scene_player_mp.arr[i];
        if (actor == 0) {
            if (moby_class == 0) {
                actor = D_L39_0024B9CC;
                moby_init(actor, 0);
            } else {
                actor = moby_spawn(moby_class, 0);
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
            scene_player_mp.arr[i] = actor;
            if (actor->hAA == 0xD54) scene_player_mp.w54 = (s32)actor;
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
