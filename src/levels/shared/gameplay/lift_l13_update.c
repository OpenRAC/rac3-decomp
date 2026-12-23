#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_13.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L13_003B2D80 */
#include "vu0.h"

typedef int u128_003B2D80 __attribute__((mode(TI)));
typedef union { f32 f[0xA80]; u8 b[0x2A00]; } LiftHeroView;
extern LiftHeroView hero;
extern u8 hero_position[];
extern u8 sound_slots_base[];
extern f32 lift_l13_hero_check_radius;
__asm__(".extern D_L13_001DE860, 4");
extern f32 lift_l13_hero_stop_offset;
__asm__(".extern D_L13_001DE85C, 4");
extern f32 lift_l13_acceleration;
__asm__(".extern D_L13_001DE864, 4");
extern f32 lift_l13_max_speed;
__asm__(".extern D_L13_001DE868, 4");
extern s32 level_chunk_is_current_at(void *);
extern s32 moby_is_triggered(void *);
extern s32 moby_state_entered(void *);
extern f32 raycast_down_height_front(void *, s32, void *, f32);
extern void moby_set_state(void *, s32, s32);
extern void sound_stop(s32);
extern s32 moby_play_sound(s32, s32, void *);
extern f32 dist2_xy(void *, void *);
extern s32 timer_tick(void *);
extern f32 approach_eased(f32 *, f32, void *, f32, f32, f32);
extern void moby_record_motion(void *, void *, void *, void *);

/* Update of a lift between its starting height and the ground below. It goes to whichever end
   the hero is nearer, or leaves after a delay while he stands close; going down, it stops short
   of a hero underneath. */
void lift_l13_update(u8 *moby) {
    u8 *pvars;
    vu0_v4 old_pos;
    vu0_v4 movement;
    s32 slot_index;
    s32 slot_index_2;
    u8 *slot;
    f32 distance;
    f32 t;
    f32 radius;
    f32 stop_z;
    f32 target_z;
    f32 radius_scale;
    f32 scale;
    u8 *hero_pos;

    pvars = *(u8 **)(moby + 0x68);
    if (level_chunk_is_current_at(moby + 0x10) == 0) {
        return;
    }
    if (moby[0x20] != 0 && *(s32 *)(pvars + 0xA0) != 0) {
        if (moby_is_triggered(moby) == 0) {
            return;
        }
    }
    *(u128_003B2D80 *)&old_pos = *(u128_003B2D80 *)(moby + 0x10);
    switch (moby[0x20]) {
    /* State 0: set up. 1: rising. 2: at the top. 3: going down. 4: at the bottom. */
    case 0:
        *(s32 *)(pvars + 0x7C) = -1;
        *(s32 *)(pvars + 0x70) = 1;
        *(s32 *)(pvars + 0x78) = 0;
        *(f32 *)(pvars + 0x74) = *(f32 *)(pvars + 0x74) * *(f32 *)(pvars + 0x74);
        *(u128_003B2D80 *)(pvars + 0x80) = *(u128_003B2D80 *)(moby + 0x10);
        *(u128_003B2D80 *)(pvars + 0x90) = *(u128_003B2D80 *)(moby + 0x10);
        *(f32 *)(pvars + 0x98) = raycast_down_height_front(pvars + 0x90, 2, moby, -0.5f);
        moby_set_state(moby, 2, -1);
        break;
    case 2:
        if (moby_state_entered(moby)) {
            *(u128_003B2D80 *)(moby + 0x10) = *(u128_003B2D80 *)(pvars + 0x80);
            slot_index = *(s32 *)(pvars + 0x7C);
            if (slot_index != -1) {
                slot = sound_slots_base + (slot_index << 7);
                if (*(u8 **)(slot + 0xDC) == moby && slot[0xD0] != 0) {
                    sound_stop(slot_index);
                }
            }
            *(s32 *)(pvars + 0x7C) = -1;
        }
        if (fabs_asm(*(f32 *)(pvars + 0x98) - hero.f[0x88 / 4]) < fabs_asm(*(f32 *)(pvars + 0x88) - hero.f[0x88 / 4])) {
            moby_set_state(moby, 3, -1);
        } else {
            distance = dist2_xy(moby + 0x10, (u8 *)&hero + 0x80);
            if (distance < *(f32 *)(pvars + 0x74)) {
                timer_tick(pvars + 0xA8);
                if (*(s32 *)(pvars + 0x70) != 0 && *(s32 *)(pvars + 0xA8) == 0) {
                    moby_set_state(moby, 3, -1);
                }
            } else {
                *(s32 *)(pvars + 0x70) = 1;
                *(s32 *)(pvars + 0xA8) = (*(s32 *)(pvars + 0xA4) * 5 + 2) / 6;
            }
        }
        break;
    case 4:
        if (moby_state_entered(moby)) {
            *(u128_003B2D80 *)(moby + 0x10) = *(u128_003B2D80 *)(pvars + 0x90);
            slot_index = *(s32 *)(pvars + 0x7C);
            if (slot_index != -1) {
                slot = sound_slots_base + (slot_index << 7);
                if (*(u8 **)(slot + 0xDC) == moby && slot[0xD0] != 0) {
                    sound_stop(slot_index);
                }
            }
            *(s32 *)(pvars + 0x7C) = -1;
        }
        if (fabs_asm(*(f32 *)(pvars + 0x88) - hero.f[0x88 / 4]) < fabs_asm(*(f32 *)(pvars + 0x98) - hero.f[0x88 / 4])) {
            moby_set_state(moby, 1, -1);
        } else {
            distance = dist2_xy(moby + 0x10, (u8 *)&hero + 0x80);
            if (distance < *(f32 *)(pvars + 0x74)) {
                timer_tick(pvars + 0xA8);
                if (*(s32 *)(pvars + 0x70) != 0 && *(s32 *)(pvars + 0xA8) == 0) {
                    moby_set_state(moby, 1, -1);
                }
            } else {
                *(s32 *)(pvars + 0x70) = 1;
                *(s32 *)(pvars + 0xA8) = (*(s32 *)(pvars + 0xA4) * 5 + 2) / 6;
            }
        }
        break;
    case 3:
        if (moby_state_entered(moby)) {
            slot_index_2 = *(s32 *)(pvars + 0x7C);
            if (slot_index_2 == -1 || (slot = sound_slots_base + (slot_index_2 << 7), *(u8 **)(slot + 0xDC) != moby) || slot[0xD0] == 0) {
                *(s32 *)(pvars + 0x7C) = moby_play_sound(0, 4, moby);
            }
            *(s32 *)(pvars + 0x70) = 0;
        }
        target_z = *(f32 *)(pvars + 0x98);
        hero_pos = hero_position;
        distance = dist2_xy(hero_pos, moby + 0x10);
        scale = *(f32 *)(moby + 0x2C);
        radius_scale = lift_l13_hero_check_radius;
        radius = radius_scale * scale / *(f32 *)(*(u8 **)(moby + 0x24) + 0x24) + 1.0f;
        if (distance < radius * radius) {
            if (*(f32 *)(hero_pos + 8) < *(f32 *)(moby + 0x18) - 0.1f) {
                stop_z = *(f32 *)(hero_pos + 8) + lift_l13_hero_stop_offset;
                if (*(f32 *)(pvars + 0x88) < stop_z) {
                    target_z = *(f32 *)(pvars + 0x88);
                } else {
                    target_z = stop_z;
                }
            }
        }
        approach_eased((f32 *)(moby + 0x18), target_z, pvars + 0x78, lift_l13_acceleration, lift_l13_acceleration, lift_l13_max_speed);
        if (fabs_asm(*(f32 *)(moby + 0x18) - *(f32 *)(pvars + 0x98)) < 0.001f) {
            moby_set_state(moby, 4, -1);
        }
        break;
    case 1:
        if (moby_state_entered(moby)) {
            slot_index_2 = *(s32 *)(pvars + 0x7C);
            if (slot_index_2 == -1 || (slot = sound_slots_base + (slot_index_2 << 7), *(u8 **)(slot + 0xDC) != moby) || slot[0xD0] == 0) {
                *(s32 *)(pvars + 0x7C) = moby_play_sound(0, 4, moby);
            }
            *(s32 *)(pvars + 0x70) = 0;
        }
        approach_eased((f32 *)(moby + 0x18), *(f32 *)(pvars + 0x88), pvars + 0x78, lift_l13_acceleration, lift_l13_acceleration, lift_l13_max_speed);
        if (fabs_asm(*(f32 *)(moby + 0x18) - *(f32 *)(pvars + 0x88)) < 0.001f) {
            moby_set_state(moby, 2, -1);
        }
        break;
    }
    if (*(u16 *)(moby + 0x96) < 0xFFFF) {
        *(u16 *)(moby + 0x96) = *(u16 *)(moby + 0x96) + 1;
    }
    vec_sub_ba(&movement, moby + 0x10, &old_pos);
    moby_record_motion(pvars + 0x30, &movement, moby + 0xF0, moby + 0xF0);
}
/* localdecomp:end func_L13_003B2D80 */
