#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_20.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_20.h"
#include "names/levels/shared.h"
#include "names/variants/levels/20_final_boss/hero/hero_slide_to_target_update.h"

/* localdecomp:start func_L20_003F4CC8 */
#include "vu0.h"
extern s32 final_boss_defeated;
extern void moby_sounds_stop(void *, s32);
extern s32 moby_is_triggered(void *);
extern void vec_set_length(void *, void *, f32);
/* A moby that can be hidden, restored and slid away. A flag in its pvars hides it until the
   level flag `final_boss_defeated` is set; when triggered it slides back along its forward axis for
   about 50 frames, waits for that level flag, and slides out again. */
void final_boss_retracting_moby_update(u8 *moby) {
    s32 *pvars;
    u8 *moby_class;
    vu0_v4 step;
    pvars = *(s32 **)(moby + 0x68);
    if (*pvars != 0 && moby[0x20] == 0) {
        *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x41) & ~0x1000;
        *(s32 *)(moby + 0x98) = 0;
        moby_sounds_stop(moby, 1);
        moby[0x20] = 1;
    }
    if (moby[0x20] == 1 && final_boss_defeated != 0) {
        moby_class = *(u8 **)(moby + 0x24);
        *(u16 *)(moby + 0x34) &= ~0x41;
        *(u16 *)(moby + 0x34) |= *(u16 *)(moby_class + 0x44) & 0x1000;
        *(s32 *)(moby + 0x98) = *(s32 *)(moby_class + 0x10);
        *pvars = 0;
        moby[0x20] = 0;
    }
    if (moby_is_triggered(moby) != 0) {
        moby[0x20] = 2;
    }
    if (moby[0x20] == 2) {
        vec_set_length(&step, moby + 0xC0, -0.16000001f);
        vec_add_ba(moby + 0x10, &step, moby + 0x10);
        if (++*(u16 *)(moby + 0x96) > 50) {
            moby[0x20] = 3;
        }
    }
    if (moby[0x20] == 3 && final_boss_defeated != 0) {
        moby[0x20] = 4;
    }
    if (moby[0x20] == 4) {
        vec_set_length(&step, moby + 0xC0, 0.16000001f);
        vec_add_ba(moby + 0x10, &step, moby + 0x10);
        if (--*(u16 *)(moby + 0x96) == 0) {
            moby[0x20] = 5;
        }
    }
}
/* localdecomp:end func_L20_003F4CC8 */

/* localdecomp:start func_L20_003F4E60 */
#include "vu0.h"
typedef int q_003F4E60 __attribute__((mode(TI)));
typedef struct {
    s32 x0;
    s32 x4;
    u8 pad8[4];
    f32 xC;
    vu0_v4 v10;
    vu0_v4 v20;
    s32 x30;
    u8 pad34[4];
    s32 x38;
    u8 *x3C;
    s32 x40[3];
    s32 x4C;
    s32 x50;
    u8 pad54[4];
    s32 x58;
} HeroSlideToTargetPvars;
typedef struct { u8 pad0[0x30]; f32 x30; s16 x34; } HeroSlideLinkedMobyPvars;
typedef struct { u8 pad0[0x30]; vu0_v4 v; u8 pad1[0x40]; } HeroSlideTargetCuboid;
typedef struct { u8 pad0[0x10]; vu0_v4 pos; u8 pad1[0x48]; u8 *x68; u8 pad2[0x94]; } HeroSlideMarkerMoby;
extern s32 game_mode_current;
__asm__(".extern D_L20_001D6694, 16");
extern s32 level_current;
__asm__(".extern D_001D545C, 16");
extern f32 hero_slide_reference_decel;
__asm__(".extern D_L20_001DBD2C, 16");
extern f32 hero_slide_reference_distance;
__asm__(".extern D_L20_001DBD28, 16");
extern u8 hero[];
extern u8 sound_stream_state[];
extern HeroSlideTargetCuboid *cuboid_table_003F4E60;
__asm__(".extern D_L20_001E0380_003F4E60, 16");
extern HeroSlideMarkerMoby *moby_array_003F4E60;
__asm__(".extern D_L20_001E029C_003F4E60, 16");
void hero_slide_to_target_point(u8 *self, vu0_v4 *out);
extern f32 vec_distance_xy(void *, void *);
extern void set_vector_length_xy(void *, void *, f32);
extern f32 vec_length_xy(void *);
extern f32 vec3_dot(void *, void *);
extern f32 fast_atan2(f32, f32);
extern void camera_volume_remove(s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void stream_voice_play_preloaded(void);
/* While the hero is in state 0x86, slides him horizontally to a target point, slowing steadily
   so that he stops there. It also keeps two helper mobys in step and ends the slide when the
   hero leaves that state. */
void hero_slide_to_target_update(u8 *moby) {
    HeroSlideToTargetPvars *pvars;
    f32 scale;
    f32 decel;
    u8 *ratchet;
    vu0_v4 v;
    u8 *camera_data;
    pvars = *(HeroSlideToTargetPvars **)(moby + 0x68);
    if (game_mode_current == 2) {
        return;
    }
    switch (moby[0x20]) {
    case 0:
        pvars->x30 = -1;
        moby[0x30] = 0xFF;
        hero_slide_to_target_point(moby, &pvars->v20);
        moby_set_state(moby, 1, -1);
        break;
    case 1: {
        HeroSlideTargetCuboid *spot;
        HeroSlideMarkerMoby *marker;
        HeroSlideMarkerMoby *other;
        HeroSlideLinkedMobyPvars *other_pvars;
        vu0_v4 to_target;
        f32 distance;
        ratchet = hero;
        if (*(s32 *)(ratchet + 0x25C4) != 0x86) {
            break;
        }
        hero_slide_to_target_point(moby, &pvars->v20);
        if (++pvars->x4C >= 3) {
            pvars->x4C = 0;
        }
        scale = 0.5f;
        spot = &cuboid_table_003F4E60[pvars->x40[pvars->x4C]];
        v = spot->v;
        marker = &moby_array_003F4E60[pvars->x50];
        *(q_003F4E60 *)&marker->pos = *(q_003F4E60 *)&v;
        *(q_003F4E60 *)(marker->x68 + 0x400) = *(q_003F4E60 *)&v;
        other = &moby_array_003F4E60[pvars->x4];
        other_pvars = (HeroSlideLinkedMobyPvars *)other->x68;
        other_pvars->x30 = other_pvars->x34;
        if (level_current == 0x10) {
            scale = 0.3f;
        }
        distance = vec_distance_xy(ratchet + 0x80, &pvars->v20);
        vec_sub_ba(&to_target, &pvars->v20, ratchet + 0x80);
        to_target.z = 0.0f;
        decel = hero_slide_reference_decel * 0.00040000002f * distance * scale / hero_slide_reference_distance;
        set_vector_length_xy(&pvars->v10, &to_target, sqrt_asm((decel + decel) * distance));
        set_vector_length_xy(ratchet + 0xF0, ratchet + 0xF0, 0.0f);
        pvars->xC = decel;
        moby_set_state(moby, 2, -1);
        break;
    }
    case 2:
        camera_data = sound_stream_state;
        if (*(s16 *)(camera_data + 0x76) == 0 && *(s16 *)(camera_data + 0x9E) == 3 && *(s16 *)(camera_data + 0x98) < 7000) {
            pvars->x58 = 1;
            stream_voice_play_preloaded();
        }
        ratchet = hero;
        if (*(s32 *)(ratchet + 0x25C4) == 0x86) {
            u8 *hero_data;
            scale = vec_length_xy(&pvars->v10);
            if (vec_distance_xy(ratchet + 0x80, &pvars->v20) < 0.5f) {
                scale = 0.0f;
            } else if (scale != 0.0f) {
                vec_sub_ba(&v, &pvars->v20, ratchet + 0x80);
                v.z = 0.0f;
                if (vec3_dot(&v, &pvars->v10) < 0.0f) {
                    scale = 0.0f;
                }
            }
            scale -= pvars->xC;
            set_vector_length_xy(&pvars->v10, &pvars->v10, scale);
            set_vector_length_xy(hero + 0xF0, hero + 0xF0, 0.0f);
            *(q_003F4E60 *)(hero + 0x100) = *(q_003F4E60 *)&pvars->v10;
            hero_data = hero;
            *(f32 *)(hero_data + 0x10C) = 0.0f;
            if (scale != 0.0f) {
                *(f32 *)(hero_data + 0x1A0) = fast_atan2(pvars->v10.x, pvars->v10.y);
            }
            *(s16 *)(hero_data + 0x1DC) = 8;
        } else {
            if (pvars->x38 != 0) {
                *(s16 *)(pvars->x3C + 0x1A) = 0;
                camera_volume_remove(0, (s32)pvars->x3C);
                pvars->x38 = 0;
            }
            moby_set_state(moby, 1, -1);
        }
        break;
    }
}
/* localdecomp:end func_L20_003F4E60 */

/* localdecomp:start func_L20_003F51F8 */
#include "vu0.h"
typedef int u128_003F51F8 __attribute__((mode(TI)));
typedef struct { u8 pad0[0x30]; u128_003F51F8 v; u8 pad1[0x40]; } A_003F51F8;
typedef struct { u8 pad0[0x10]; u128_003F51F8 pos; u8 pad1[0xB0]; u8 xD0[0x30]; } M_003F51F8;
extern A_003F51F8 *cuboid_table;
__asm__(".extern D_L20_001E0380, 16");
extern M_003F51F8 *moby_array;
__asm__(".extern D_L20_001E029C, 16");
extern void vec_set_length(void *, void *, f32);
/* Writes the slide's target point to out: the position of a cuboid, or, when a moby is given
   instead, that moby's position moved 5 units along its second matrix row. */
void hero_slide_to_target_point(u8 *moby, vu0_v4 *out) {
    s32 *pvars;
    vu0_v4 offset;
    pvars = *(s32 **)(moby + 0x68);
    if (pvars[1] == -1) {
        *(u128_003F51F8 *)out = cuboid_table[pvars[0]].v;
    } else {
        *(u128_003F51F8 *)out = moby_array[pvars[1]].pos;
        vec_set_length(&offset, moby_array[pvars[1]].xD0, 5.0f);
        vec_add_ab(out, out, &offset);
    }
}
/* localdecomp:end func_L20_003F51F8 */
