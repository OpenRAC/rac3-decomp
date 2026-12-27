#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "structs/shared_ui_records.h"
#include "structs/ui_types.h"

typedef struct {
    /* 0x00 */ u8 unk_00[6];
    /* 0x06 */ u8 unk_06;
    /* 0x07 */ u8 unk_07[5];
    /* 0x0C */ u8 unk_0C;
    /* 0x0D */ u8 unk_0D[0x3B];
    /* 0x48 */ s32 unk_48[1];
} SceneActorClassMp;
typedef struct {
    /* 0x000 */ u8 unk_00[0x30];
    /* 0x030 */ s32 scene;
    /* 0x034 */ u8 unk_34[4];
    /* 0x038 */ s32 unk_38;
    /* 0x03C */ u8 unk_3C[4];
    /* 0x040 */ s16 unk_40;
    /* 0x042 */ u8 unk_42[2];
    /* 0x044 */ s16 unk_44;
    /* 0x046 */ u8 unk_46[2];
    /* 0x048 */ s16 unk_48;
    /* 0x04A */ u8 unk_4A[0xA];
    /* 0x054 */ s32 actor;
    /* 0x058 */ u8 unk_58[0xC];
    /* 0x064 */ s32 unk_64;
    /* 0x068 */ u8 *unk_68;
    /* 0x06C */ s32 unk_6C;
    /* 0x070 */ u8 unk_70[0xC];
    /* 0x07C */ s16 unk_7C;
    /* 0x07E */ s16 unk_7E;
    /* 0x080 */ u8 unk_80[0x120];
    /* 0x1A0 */ SceneActorMobyMp *arr[1];
} ScenePlayerMp;

/* localdecomp:start func_L39_005A4BE8 */
extern ScenePlayerMp scene_player_mp;
extern s32 disc_toc_mp[];
extern void disc_read_start_mp(s32, s32);
extern void stream_pump_mp(s32);

typedef struct {
    /* 0x0000 */ u8 pad_00[0x121C];
    /* 0x121C */ s32 unk_121C;
} SceneChunkStartActorsMpData;


/* Reads chunk index of the current scene (probably a cinematic) from disc into its staging
   buffer and waits for the read. The sector offsets come from a table with 332 words per scene.
   Returns 1. */
s32 scene_chunk_read_mp(s32 index)
{
    s32 buffer = scene_player_mp.unk_6C;
    s32 d = 0x8000;
    s32 scene = scene_player_mp.scene;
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
        disc_read_start_mp(buffer, start_sector + ((SceneChunkStartActorsMpData *)x)->unk_121C);
        stream_pump_mp(0);
    }
    return 1;
}
/* localdecomp:end func_L39_005A4BE8 */

/* localdecomp:start func_L39_005A4C78 */
extern SceneActorMobyMp *D_L39_0024B9CC;
extern void mp_flush_cache(s32);
extern void wad_decompress(u8 *, u32);
extern void moby_init(SceneActorMobyMp *, s32);
extern SceneActorMobyMp *moby_spawn(s32, s32);
/* Unpacks the scene chunk just read (probably a cinematic) and prepares its actors: spawns any
   moby not yet created, gives it an animation slot and points its animation sequences and pvars
   into the chunk. */
void scene_chunk_start_actors_mp(void) {
    struct SceneChunkStartRecord *chunk;
    s32 *entry_offsets;
    s32 *entry;
    s32 i, k, moby_class, b, x;
    s32 pvar_addr;
    SceneActorMobyMp *actor;
    mp_flush_cache(0);
    wad_decompress((u8 *)scene_player_mp.unk_6C, (u32)scene_player_mp.unk_68);
    mp_flush_cache(0);
    chunk = scene_player_mp.unk_68;
    scene_player_mp.unk_38 = 0;
    entry_offsets = (s32 *)((u8 *)chunk + 0x14);
    scene_player_mp.unk_40 = chunk->unk_00;
    x = chunk->unk_04;
    scene_player_mp.unk_48 = chunk->unk_08;
    scene_player_mp.unk_44 = chunk->unk_0C;
    scene_player_mp.unk_64 = (s32)chunk + chunk->unk_10;
    if (x != 0) {
        scene_player_mp.unk_7C = x;
        scene_player_mp.unk_7E = (x >> 16) + 1;
    }
    for (i = 0; i < scene_player_mp.unk_44; i++) {
        entry = (s32 *)((u8 *)chunk + *entry_offsets++);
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
            actor->unk_32 = 0x1FF;
            actor->unk_62 = 0xFF;
            actor->unk_34 |= 6;
            actor->unk_98 = 0;
            actor->unk_B4 = 0;
            actor->light = 0x0038383800000000L;
            if (actor->unk_24->unk_06 != 0) actor->unk_63 = 0x18;
            b = actor->unk_24->unk_0C;
            actor->unk_24->unk_0C = b + 1;
            actor->unk_42 = b;
            actor->unk_43 = b;
            scene_player_mp.arr[i] = actor;
            if (actor->unk_AA == 0xD54) scene_player_mp.actor = (s32)actor;
        }
        actor->unk_68 = pvar_addr;
        actor->unk_24->unk_48[actor->unk_42] = (s32)entry;
        for (k = 0; k < ((u8 *)entry)[0x10]; k++) {
            s32 *q = (s32 *)((u8 *)entry + 0x1C);
            q[k] = (s32)entry + q[k];
        }
    }
}
/* localdecomp:end func_L39_005A4C78 */
