#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_04.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_04.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l04_001dfd9c.h"
#include "names/variants/levels/04_marcadia/gameplay/item_presentation_pickup_update.h"
#include "pvars/marcadia.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/gameplay_types.h"

/* localdecomp:start func_L04_003E3280 */

extern struct Hero hero;
__asm__(".extern D_001A4BE0, 16");
extern u8 hero_position[];
__asm__(".extern D_001A4C60, 16");
extern u8 sound_stream_state[];
__asm__(".extern D_001CCFD0, 16");
extern u8 item_owned_12[];
__asm__(".extern D_00142CB2, 16");
extern u8 *moby_array;
__asm__(".extern D_L04_001DFD9C, 16");
extern u8 *moby_array_end;
__asm__(".extern D_L04_001DFDA0, 16");
extern u8 *const moby_array_end_003E3280;
__asm__(".extern D_L04_001DFDA0_003E3280, 16");
extern s32 item_presentation_active;
__asm__(".extern D_L04_001DF75C, 16");
extern s32 D_L04_001DFB38;
__asm__(".extern D_L04_001DFB38, 16");
extern f32 D_001DF118_sda;
__asm__(".extern D_001DF118_sda, 4");
extern u8 *moby_array_end_sda;
__asm__(".extern D_001DFDA0_sda, 4");

extern void sparkle_burst_at_moby(void *);
extern void item_presentation_start(void *);
extern void hero_orbit_camera_update(void *);
extern f32 angle_add(f32, f32);
extern f32 dist2_xy(void *, void *);
extern s32 moby_state_entered(void *);
extern void moby_sounds_stop(void *, s32);
extern void stream_voice_play_preloaded(void);
extern void moby_remove(void *);
extern void moby_anim_blend(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern s32 timer_tick_short(void *);
extern void item_give(s32);
extern void message_show(s32, s32, s32);
extern void hero_teleport(void *, void *, s32, s32);
extern void camera_end_current(s32, s32);
extern void autosave_request(s32, s32);
extern void hero_anim_set(s32, s32, f32);


/* Update of the pickup for item 0x12, removed at once if `item_owned_12` is set. It spins until the
   hero comes within 5 units, then plays the presentation with the One-Eyed Tyhrranoids hidden,
   and at its end gives the item, shows a message, puts the hero and camera back and removes
   itself. */
void item_presentation_pickup_update(struct Moby *moby) {
    struct ItemPresentationVars *pvars = moby->pvar;
    struct Moby *other;
    struct MobyClass *busy;
    u16 flags;

    if (moby->state == 0) {
        if (item_owned_12[0] != 0) {
            moby_remove(moby);
            return;
        }
        moby->scale = moby->pclass->scale * D_001DF118_sda;
        pvars->position = moby->position;
        pvars->angle = moby->rotation.z;
        moby_set_state(moby, 1, -1);
    }

    switch (moby->state) {
    case 1:
        moby->rotation.z = angle_add(moby->rotation.z, 0.09075713f);
        sparkle_burst_at_moby(moby);
        if (dist2_xy(hero_position, &moby->position) < 25.0f) {
            item_presentation_start(moby);
        }
        return;
    case 2: {
        struct Hero *hero_data;
        struct MobyClass *busy;
        if (moby_state_entered(moby) != 0) {
            other = moby_array;
            while (other < moby_array_end) {
                if (other != 0 && other->oclass == 0x16BD) {
                    other->collision = 0;
                    other->mode_flags = (other->mode_flags | 0x41) & 0xEFFF;
                    moby_sounds_stop(other, 1);
                }
                other++;
            }
        }
        busy = sound_stream_state;
        if (((ItemPresentationPickupUpdateBusy *)busy)->unk_76 == 0) {
            if (((ItemPresentationPickupUpdateBusy *)busy)->unk_9E == 3 && *(s16 *)&busy->sequences[20] < 0x1B58) {
                stream_voice_play_preloaded();
            }
        }
        hero_data = &hero;
        D_L04_001DFB38 = 1;
        hero_data->invulnerable_frames = 3;
        hero_orbit_camera_update(moby);
        moby->position = hero_data->pos;
        moby->rotation = hero_data->rot;
        if (hero_data->anim_flags & 2) {
            hero_anim_set(0, 0, 25.0f);
        }
        if (moby->prev_seq != 1) {
            return;
        }
        if ((moby->anim_flags & 2) == 0) {
            return;
        }
        if (moby->cur_seq != 0) {
            moby_anim_blend(moby, 0, 0, 0);
        }
        moby->in_view = 0;
        moby->mode_flags = moby->mode_flags | 1;
        moby_set_state(moby, 3, -1);
        return;
    }
    case 3: {
        vu0_v4 rotation;
        u8 *position;
        struct Moby *enemy;
        struct MobyClass *busy;
        if (timer_tick_short(&pvars->timer) == 0) {
            return;
        }
        item_give(0x12);
        message_show(0xAEF, -1, 1);
        do { item_presentation_active = 0; } while (0);
        position = hero_position + 0x10;
        rotation = *(vu0_v4 *)position;
        rotation.z = angle_add(rotation.z, 3.1415927f);
        hero_teleport(position - 0x10, &rotation, 0, 0);
        camera_end_current(0, 0);
        autosave_request(0, -1);
        enemy = moby_array;
        while (enemy < moby_array_end_003E3280) {
            if (enemy != 0 && enemy->oclass == 0x16BD) {
                flags = enemy->mode_flags & 0xFFBE;
                enemy->mode_flags = flags;
                busy = enemy->pclass;
                flags = flags | (busy->mode_flags & 0x1000);
                enemy->mode_flags = flags;
                enemy->collision = busy->collision;
            }
            enemy++;
        }
        moby_remove(moby);
        return;
    }
    }
}
/* localdecomp:end func_L04_003E3280 */
