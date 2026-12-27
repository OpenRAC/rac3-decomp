#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/gameplay/scene_chunk_start_actors.h"
#include "structs/boot_elf_records.h"
#include "structs/hero.h"
#include "vu0.h"
#include "structs/moby.h"
#include "structs/globals_render.h"
#include "structs/globals_save.h"
#include "structs/globals_system.h"
#include "structs/globals_ui.h"
#include "structs/render_types.h"
#include "structs/shared_types.h"
#include "structs/system_types.h"
#include "structs/ui_types.h"
#include "structs/cutscene.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 398040.c's earlier functions (tools/port_from_us.py) */
extern u32 packet_buffer_size;
extern void flush_cache_syscall(s32);
extern void flush_cache_syscall();
void wad_decompress(u8 *, u32);
typedef s32 (*F12C9A0_3947B0)(void *, s16, s16, s32, s32, s32, s16, s16);

extern CutscenePlayback cutscene_playback_0039A818;
extern struct Hero hero;
extern SceneActorMobyMp *cutscene_class0_moby;
extern SceneActorMobyMp *moby_spawn(s32, s32);
/* localdecomp:start func_0039A818 */
extern void moby_init();
/* Decompresses a scene block and creates or reuses one moby for each actor in it (class 0 uses
   an existing moby), then points each moby and its class at that actor's animation data.
   Probably sets up an in-engine cutscene. */
void front_scene_load(void) {
    struct FrontSceneLoadRecord *scene;
    s32 *actor_offsets;
    s32 *actor;
    s32 i, k, class_id, b, x;
    s32 anim_data;
    struct Moby *moby;
    flush_cache_syscall(0);
    wad_decompress((u8 *)cutscene_playback_0039A818.chunk_packed, (u32)cutscene_playback_0039A818.chunk_data);
    flush_cache_syscall(0);
    scene = cutscene_playback_0039A818.chunk_data;
    cutscene_playback_0039A818.chunk_frame = 0;
    actor_offsets = (s32 *)(scene->unk_14);
    cutscene_playback_0039A818.length = scene->unk_00;
    x = scene->unk_04;
    cutscene_playback_0039A818.voice_frame = scene->unk_08;
    cutscene_playback_0039A818.actor_count = scene->unk_0C;
    cutscene_playback_0039A818.camera_keys = (s32)scene + scene->unk_10;
    if (x != 0) {
        cutscene_playback_0039A818.tail_sectors = x;
        cutscene_playback_0039A818.head_sectors = (x >> 16) + 1;
    }
    for (i = 0; i < cutscene_playback_0039A818.actor_count; i++) {
        actor = (s32 *)((u8 *)scene + *actor_offsets++);
        class_id = *actor;
        actor += 3;
        anim_data = (s32)scene + *actor++;
        if (class_id == 0x215 || class_id == 0x10D1) class_id = 0xD54;
        moby = cutscene_playback_0039A818.actors[i];
        if (moby == 0) {
            if (class_id == 0) {
                moby = cutscene_class0_moby;
                moby_init(moby, 0);
            } else {
                moby = moby_spawn(class_id, 0);
            }
            moby->draw_dist = 0x1FF;
            moby->lod_dist = 0xFF;
            moby->mode_flags |= 6;
            moby->collision = 0;
            moby->bolts = 0;
            if (hero.body_moby == 0) {
                moby->light = 0x0038383800000000L;
            } else {
                moby->light = hero.body_moby->light;
            }
            if (moby->pclass->metal_count != 0) moby->metal_dist = 0x18;
            b = moby->pclass->seq_count;
            moby->pclass->seq_count = b + 1;
            moby->prev_seq = b;
            moby->cur_seq = b;
            cutscene_playback_0039A818.actors[i] = moby;
            if (moby->oclass == 0xD54) cutscene_playback_0039A818.ship = (s32)moby;
        }
        moby->pvar = anim_data;
        moby->pclass->sequences[moby->prev_seq] = (s32)actor;
        for (k = 0; k < ((u8 *)actor)[0x10]; k++) {
            s32 *q = (s32 *)((u8 *)actor + 0x1C);
            q[k] = (s32)actor + q[k];
        }
    }
}
/* localdecomp:end func_0039A818 */

/* localdecomp:start func_0039AA70 */

extern CutscenePlayback cutscene_playback[];
extern u32 D_00227590[];
extern void front_scene_load(void);

/* Loads scene number scene_index with `front_scene_load`, using that scene's entry as the source,
   then restores the default source pointer. */
void front_scene_load_set(s32 scene_index) {
    u32 scene_source = cutscene_playback[0].chunk_sources[scene_index];

    cutscene_playback[0].chunk_packed = scene_source;
    front_scene_load();
    cutscene_playback[0].chunk_packed = D_00227590[0] + packet_buffer_size;
}
/* localdecomp:end func_0039AA70 */
