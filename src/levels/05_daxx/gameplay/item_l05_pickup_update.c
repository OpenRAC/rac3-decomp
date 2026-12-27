#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_05.h"
#include "names/levels/shared.h"
#include "names/variants/levels/05_daxx/gameplay/item_l05_pickup_update.h"
#include "structs/hero.h"
#include "structs/shared_vehicles_records.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/gameplay_types.h"

/* localdecomp:start func_L05_003DD3C8 */


extern struct Hero hero;
extern u8 hero_position[];
extern u8 sound_stream_state[];
extern u8 progress_flags[];
extern u8 item_owned_1d[];
extern s32 hero_camera_mode[];
extern ItemL05PickupUpdateView D_L05_001DF8B4;
extern s32 level_current;
extern f32 D_001DF1E0_sda;
extern f32 D_001DF1E4_sda;
extern s32 hero_scene_running;
__asm__(".extern D_001D545C_sda, 4");
__asm__(".extern D_001DF1E0_sda, 4");
__asm__(".extern D_001DF1E4_sda, 4");
__asm__(".extern D_001DF4DC_sda, 4");
__asm__(".extern D_L05_001DF8B4, 16");

void moby_emit_smoke_puff(void *);
void moby_hero_scene_start(void *);
void hero_orbit_camera_update(void *);
void stream_voice_play_preloaded(void);
void item_give(s32);
void hero_teleport(void *, void *, s32, s32);
void camera_end_current(s32, s32);
void progress_flag_set(s32);
void autosave_request(s32, s32);
void moby_set_state(void *, s32, s32);
void moby_anim_blend(void *, s32, s32, s32);
void message_show(s32, s32, s32);
void checkpoint_save(void *, void *);
void moby_remove(void *);
void hero_anim_set(s32, s32, f32);
s32 moby_state_entered(void *);
s32 timer_tick_short(void *);
s32 help_show(s32, s32);
f32 angle_add(f32, f32);
f32 vec_distance_squared(void *, void *);
f32 dist2_xy(void *, void *);

/* Update of the pickup for item 0x1D: it hovers and turns until the hero comes within 3 units,
   runs the pickup scene, gives the item and shows the messages, then is removed. If the item is
   already owned it stays hidden and saves a checkpoint when the hero gets close. */
void item_l05_pickup_update(void *target) {
    struct Moby *moby = target;
    ItemScenePickupVars *pvars;
    struct SoundStreamState2 *voice;
    struct Hero *ratchet;
    s32 shown;

    pvars = moby->pvar;
    if (moby->state == 0) {
        if (item_owned_1d[0] != 0) {
            if (progress_flags[moby->mission + (level_current << 4)] & 0x80) {
                moby_remove(moby);
                return;
            }
            moby->in_view = 0;
            moby->mode_flags = moby->mode_flags | 1;
            moby_set_state(moby, 5, -1);
        } else {
            f32 height;
            *(vu0_q *)pvars = *(vu0_q *)&moby->position;
            pvars->rotation_z = moby->rotation.z;
            height = pvars->unk_08 + D_001DF1E0_sda;
            moby->rotation.y = 1.5707964f;
            moby->position.z = height;
            moby_set_state(moby, 1, -1);
        }
    }

    switch (moby->state) {
    case 1:
        moby_emit_smoke_puff(moby);
        moby->rotation.x = angle_add(moby->rotation.x, D_001DF1E4_sda * 0.017453292f * 0.020000001f);
        if (vec_distance_squared(&moby->position, hero_position) < 9.0f) {
            moby_hero_scene_start(moby);
        }
        break;
    case 2:
        voice = sound_stream_state;
        if ((s16)voice->unk_76 == 0) {
            if ((s16)voice->unk_9E == 3 && voice->unk_98 < 0x1B58) {
                if (moby_state_entered(moby)) {
                    stream_voice_play_preloaded();
                }
            }
        }
        ratchet = &hero;
        ratchet->invulnerable_frames = 3;
        D_L05_001DF8B4.unk_04 = 1;
        hero_orbit_camera_update(moby);
        moby->position = ratchet->pos;
        moby->rotation = ratchet->rot;
        if (ratchet->anim_flags & 2) {
            hero_anim_set(0, 0, 25.0f);
        }
        if (moby->prev_seq == 1) {
            moby_emit_smoke_puff(moby);
            if (moby->anim_flags & 2) {
                if (moby->cur_seq != 0) {
                    moby_anim_blend(moby, 0, 0, 0);
                }
                moby->in_view = 0;
                moby->mode_flags = moby->mode_flags | 1;
                moby_set_state(moby, 3, -1);
            }
        }
        break;
    case 3:
        if (timer_tick_short(&pvars->unk_14) != 0) {
            item_give(0x1D);
            {
                struct Hero *h = &hero;
                h->pending_item_1 = 0x1D;
                hero_scene_running = 0;
                hero_teleport(&h->pos, &h->rot, 0, 0);
            }
            camera_end_current(0, 0);
            progress_flag_set(moby->mission);
            pvars->unk_14 = 0x32;
            autosave_request(0, -1);
            moby_set_state(moby, 4, -1);
        }
        break;
    case 4:
        if (moby_state_entered(moby)) {
            message_show(0xD2B, 0x64, 0);
        }
        if (timer_tick_short(&pvars->unk_14)) {
            if (hero_camera_mode[0] == 0) {
                shown = help_show(0x1053, 0xC2);
            } else {
                shown = help_show(0x1054, 0xC3);
            }
            if (shown) {
                moby_remove(moby);
            }
        }
        break;
    case 5:
        if (dist2_xy(&moby->position, hero_position) < 72.25f) {
            progress_flag_set(moby->mission);
            checkpoint_save(hero_position, hero_position + 0x10);
            message_show(0x25A, 0x4B, 0);
            moby_remove(moby);
        }
        break;
    }
}
/* localdecomp:end func_L05_003DD3C8 */
