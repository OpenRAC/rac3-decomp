#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_05.h"
#include "names/levels/shared.h"
#include "names/variants/levels/05_daxx/gameplay/item_l05_pickup_update.h"

/* localdecomp:start func_L05_003DD3C8 */
typedef int u128_t __attribute__((mode(TI)));

typedef struct ItemScenePickupVars {
    u8 pad0[0x8];
    f32 f8;
    u8 pad1[0x4];
    f32 f10;
    s16 f14;
} ItemScenePickupVars;

typedef struct ItemScenePickupMoby {
    u8 pad0[0x18];
    f32 f18;
    u8 pad1[0x4];
    u8 f20;
    u8 pad2[0x10];
    u8 f31;
    u8 pad3[0x2];
    u16 f34;
    u8 pad4[0xC];
    u8 f42;
    u8 f43;
    u8 pad5[0x1C];
    u8 f60;
    u8 pad6[0x7];
    ItemScenePickupVars *f68;
    u8 pad7[0x44];
    u8 fB0;
    u8 pad8[0x3F];
    f32 fF0;
    f32 fF4;
    f32 fF8;
} ItemScenePickupMoby;

extern u8 hero[];
extern u8 hero_position[];
extern u8 sound_stream_state[];
extern u8 progress_flags[];
extern u8 item_owned_1d[];
extern s32 hero_camera_mode[];
typedef struct T_3DD3C8 { s16 f0; s16 f2; s32 f4; } T_3DD3C8;
extern T_3DD3C8 D_L05_001DF8B4;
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
    ItemScenePickupMoby *moby = target;
    ItemScenePickupVars *pvars;
    u8 *voice;
    u8 *ratchet;
    s32 shown;

    pvars = moby->f68;
    if (moby->f20 == 0) {
        if (item_owned_1d[0] != 0) {
            if (progress_flags[moby->fB0 + (level_current << 4)] & 0x80) {
                moby_remove(moby);
                return;
            }
            moby->f31 = 0;
            moby->f34 = moby->f34 | 1;
            moby_set_state(moby, 5, -1);
        } else {
            f32 height;
            *(u128_t *)pvars = *(u128_t *)((u8 *)moby + 0x10);
            pvars->f10 = moby->fF8;
            height = pvars->f8 + D_001DF1E0_sda;
            moby->fF4 = 1.5707964f;
            moby->f18 = height;
            moby_set_state(moby, 1, -1);
        }
    }

    switch (moby->f20) {
    case 1:
        moby_emit_smoke_puff(moby);
        moby->fF0 = angle_add(moby->fF0, D_001DF1E4_sda * 0.017453292f * 0.020000001f);
        if (vec_distance_squared((u8 *)moby + 0x10, hero_position) < 9.0f) {
            moby_hero_scene_start(moby);
        }
        break;
    case 2:
        voice = sound_stream_state;
        if (*(s16 *)(voice + 0x76) == 0) {
            if (*(s16 *)(voice + 0x9E) == 3 && *(s16 *)(voice + 0x98) < 0x1B58) {
                if (moby_state_entered(moby)) {
                    stream_voice_play_preloaded();
                }
            }
        }
        ratchet = hero;
        *(s16 *)(ratchet + 0x1DC) = 3;
        D_L05_001DF8B4.f4 = 1;
        hero_orbit_camera_update(moby);
        *(u128_t *)((u8 *)moby + 0x10) = *(u128_t *)(ratchet + 0x80);
        *(u128_t *)((u8 *)moby + 0xF0) = *(u128_t *)(ratchet + 0x90);
        if (*(u32 *)(ratchet + 0xC08) & 2) {
            hero_anim_set(0, 0, 25.0f);
        }
        if (moby->f42 == 1) {
            moby_emit_smoke_puff(moby);
            if (moby->f60 & 2) {
                if (moby->f43 != 0) {
                    moby_anim_blend(moby, 0, 0, 0);
                }
                moby->f31 = 0;
                moby->f34 = moby->f34 | 1;
                moby_set_state(moby, 3, -1);
            }
        }
        break;
    case 3:
        if (timer_tick_short((u8 *)pvars + 0x14) != 0) {
            item_give(0x1D);
            {
                u8 *h = hero;
                *(s32 *)(h + 0x25FC) = 0x1D;
                hero_scene_running = 0;
                hero_teleport(h + 0x80, h + 0x90, 0, 0);
            }
            camera_end_current(0, 0);
            progress_flag_set(moby->fB0);
            pvars->f14 = 0x32;
            autosave_request(0, -1);
            moby_set_state(moby, 4, -1);
        }
        break;
    case 4:
        if (moby_state_entered(moby)) {
            message_show(0xD2B, 0x64, 0);
        }
        if (timer_tick_short((u8 *)pvars + 0x14)) {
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
        if (dist2_xy((u8 *)moby + 0x10, hero_position) < 72.25f) {
            progress_flag_set(moby->fB0);
            checkpoint_save(hero_position, hero_position + 0x10);
            message_show(0x25A, 0x4B, 0);
            moby_remove(moby);
        }
        break;
    }
}
/* localdecomp:end func_L05_003DD3C8 */
