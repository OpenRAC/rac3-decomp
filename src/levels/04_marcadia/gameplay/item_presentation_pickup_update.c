#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_04.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_04.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l04_001dfd9c.h"
#include "names/variants/levels/04_marcadia/gameplay/item_presentation_pickup_update.h"

/* localdecomp:start func_L04_003E3280 */
typedef int U128_3E3280 __attribute__((mode(TI)));
typedef struct { float x, y, z, w; } __attribute__((aligned(16))) V4_3E3280;

extern u8 hero[];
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
void item_presentation_pickup_update(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    u8 *other;
    u8 *busy;
    u16 flags;

    if (moby[0x20] == 0) {
        if (item_owned_12[0] != 0) {
            moby_remove(moby);
            return;
        }
        *(f32 *)(moby + 0x2C) = *(f32 *)(*(u8 **)(moby + 0x24) + 0x24) * D_001DF118_sda;
        *(U128_3E3280 *)pvars = *(U128_3E3280 *)(moby + 0x10);
        *(f32 *)(pvars + 0x14) = *(f32 *)(moby + 0xF8);
        moby_set_state(moby, 1, -1);
    }

    switch (moby[0x20]) {
    case 1:
        *(f32 *)(moby + 0xF8) = angle_add(*(f32 *)(moby + 0xF8), 0.09075713f);
        sparkle_burst_at_moby(moby);
        if (dist2_xy(hero_position, moby + 0x10) < 25.0f) {
            item_presentation_start(moby);
        }
        return;
    case 2: {
        u8 *hero_data;
        u8 *busy;
        if (moby_state_entered(moby) != 0) {
            other = moby_array;
            while (other < moby_array_end) {
                if (other != 0 && *(s16 *)(other + 0xAA) == 0x16BD) {
                    *(s32 *)(other + 0x98) = 0;
                    *(u16 *)(other + 0x34) = (*(u16 *)(other + 0x34) | 0x41) & 0xEFFF;
                    moby_sounds_stop(other, 1);
                }
                other += 0x100;
            }
        }
        busy = sound_stream_state;
        if (*(s16 *)(busy + 0x76) == 0) {
            if (*(s16 *)(busy + 0x9E) == 3 && *(s16 *)(busy + 0x98) < 0x1B58) {
                stream_voice_play_preloaded();
            }
        }
        hero_data = hero;
        D_L04_001DFB38 = 1;
        *(s16 *)(hero_data + 0x1DC) = 3;
        hero_orbit_camera_update(moby);
        *(U128_3E3280 *)(moby + 0x10) = *(U128_3E3280 *)(hero_data + 0x80);
        *(U128_3E3280 *)(moby + 0xF0) = *(U128_3E3280 *)(hero_data + 0x90);
        if (*(s32 *)(hero_data + 0xC08) & 2) {
            hero_anim_set(0, 0, 25.0f);
        }
        if (moby[0x42] != 1) {
            return;
        }
        if ((moby[0x60] & 2) == 0) {
            return;
        }
        if (moby[0x43] != 0) {
            moby_anim_blend(moby, 0, 0, 0);
        }
        moby[0x31] = 0;
        *(u16 *)(moby + 0x34) = *(u16 *)(moby + 0x34) | 1;
        moby_set_state(moby, 3, -1);
        return;
    }
    case 3: {
        V4_3E3280 rotation;
        u8 *position;
        u8 *enemy;
        u8 *busy;
        if (timer_tick_short(pvars + 0x18) == 0) {
            return;
        }
        item_give(0x12);
        message_show(0xAEF, -1, 1);
        do { item_presentation_active = 0; } while (0);
        position = hero_position + 0x10;
        rotation = *(V4_3E3280 *)position;
        rotation.z = angle_add(rotation.z, 3.1415927f);
        hero_teleport(position - 0x10, &rotation, 0, 0);
        camera_end_current(0, 0);
        autosave_request(0, -1);
        enemy = moby_array;
        while (enemy < moby_array_end_003E3280) {
            if (enemy != 0 && *(s16 *)(enemy + 0xAA) == 0x16BD) {
                flags = *(u16 *)(enemy + 0x34) & 0xFFBE;
                *(u16 *)(enemy + 0x34) = flags;
                busy = *(u8 **)(enemy + 0x24);
                flags = flags | (*(u16 *)(busy + 0x44) & 0x1000);
                *(u16 *)(enemy + 0x34) = flags;
                *(s32 *)(enemy + 0x98) = *(s32 *)(busy + 0x10);
            }
            enemy += 0x100;
        }
        moby_remove(moby);
        return;
    }
    }
}
/* localdecomp:end func_L04_003E3280 */
