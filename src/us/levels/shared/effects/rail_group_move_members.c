#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_effects.h"
#include "structs/moby.h"
#include "structs/shared_effects_records.h"
#include "vu0.h"
#include "structs/globals_camera.h"

/* localdecomp:start func_L01_003B8370 */
extern u16 *moby_groups_us[];
extern u8 *moby_array_base_veldin_us;
__asm__(".extern D_L01_001E009C, 16");
extern u8 D_001D5476;
__asm__(".extern D_001D5476, 16");
extern struct CameraTransform camera_transform_us;
extern f32 D_001DE920_sda;
__asm__(".extern D_001DE920_sda, 4");
extern s32 D_001D545C_sda_003B8370;
__asm__(".extern D_001D545C_sda_003B8370, 4");
extern s32 D_001E00D8_sda;
__asm__(".extern D_001E00D8_sda, 4");

extern s32 moby_set_class(struct Moby *, s32);
extern void moby_anim_blend_us(struct Moby *, s32, s32, s32);
extern void moby_update_bounds_us(struct Moby *);
extern f32 fast_sin_us(f32);
extern void spline_sample(s32 *, s32, u8 *, u8 *, s32, f32);
extern f32 angle_add_us(f32, f32);
extern s32 damage_queue_get(void *, s32, s32);
extern void skill_point_award(s32);
extern void moby_point_local(struct Moby *, void *, f32, f32, f32);
/* Int and float parameters are interleaved on purpose: the order they are listed in decides how the
   argument moves are scheduled (`blast_pieces_spawn_us`, `moby_break_apart`, `moby_explosion_bursts`). */
extern void blast_pieces_spawn_us(struct Moby *, void *, void *, f32, f32, s32, s32, f32, s32, f32, f32, f32, s32, f32, s32, s32, s32, s32, s32);
extern void moby_play_sound_us(s32, s32, struct Moby *);
extern void vec_set_length_us(void *, void *, f32);
extern void moby_break_apart(struct Moby *, s32, void *, f32, f32, s32, f32, s32, f32, f32, f32, s32, f32, s32, s32);
extern void moby_point_position_us(struct Moby *, s32, void *);
extern s32 sphere_in_view(void *, s32, f32);
extern void explosion_l01_burst_spawn_us(void *, s32, s32, s32, s32, f32);
extern s32 timer_tick_short_us(void *);
extern s32 explosion_spawn_us(u8 *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
    s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void moby_explosion_bursts(struct Moby *, f32, f32, f32, f32, s32, s32, s32);
extern f32 angle_sub_us(f32, f32);
extern f32 approach_float_us(f32 *, f32, f32);
extern void rail_group_member_glows_us(struct Moby *);
extern void rail_group_member_blink_us(struct Moby *);

/* Probably steps a chain of path-following mobs: advances each along its path with angle_add,
 * handles hits (blast_pieces_spawn, sounds, a timed explosion), tilts it toward its heading and
 * updates its bounds. */
void rail_group_move_members_us(struct Moby *obj) {
    struct RailGroupMoveRecord *st;
    u16 *cur;
    u16 *next;
    struct Moby *o2;
    struct RailGroupVars *c2;
    s32 *pp;
    s32 hh;
    s32 i;
    f32 *pv;
    f32 f20, f21, f22, f23, f24, f12, f0;
    f32 vA[4] __attribute__((aligned(16)));
    f32 vB[4] __attribute__((aligned(16)));
    f32 vC[4] __attribute__((aligned(16)));

    st = obj->pvar;
    pp = st->unk_70;
    f21 = (f32)*pp;
    f24 = st->unk_14;
    f23 = D_001DE920_sda * DEG_TO_RAD(1.0f) * NTSC_FRAME_TIME;
    hh = st->unk_80;
    cur = moby_groups_us[obj->group];
    while (obj->group != 0xFF && D_001E00D8_sda >= obj->group && cur != 0 &&
           (((s16 *)cur)[-1] >= 0 || cur == moby_groups_us[obj->group])) {
        o2 = moby_array_base_veldin_us + ((*cur & 0x7FFF) << 8);
        if (o2 == 0) {
            return;
        }
        c2 = o2->pvar;
        f22 = o2->rotation.z;
        if (o2->oclass != 0x1D3E && D_001D5476 != 0) {
            moby_set_class(o2, 0x1D3E);
            o2->scale = o2->pclass->scale * 1.5f;
            moby_anim_blend_us(o2, 5, 0, 0);
            moby_update_bounds_us(o2);
        }
        f12 = c2->unk_10 + c2->bob_amplitude * fast_sin_us(c2->unk_90);
        if (f12 >= f21) {
            f12 = f12 - f21;
        } else if (f12 < 0.0f) {
            f12 = f12 + f21;
        }
        spline_sample(pp, hh, &o2->position, &o2->rotation, 0, f12);
        c2->unk_78 = angle_add_us(c2->unk_78, c2->unk_7C);
        o2->position.z = o2->position.z + fast_sin_us(c2->unk_78);
        f0 = c2->unk_10 + f24;
        c2->unk_10 = f0;
        if (f0 >= f21) {
            c2->unk_10 = f0 - f21;
        }
        c2->unk_90 = angle_add_us(c2->unk_90, c2->unk_94);
        if (damage_queue_get(o2, 0x8010000, 0) != 0) {
            if (o2->in_view != 0) {
                if (D_001D545C_sda_003B8370 == 0x10 && o2->oclass == 0x1C4E) {
                    skill_point_award(0x12);
                    c2->unk_AE = 5;
                    if (c2->timer == 0) {
                        c2->timer = 0x12C;
                    }
                } else {
                    o2->in_view = 0;
                    o2->mode_flags = o2->mode_flags | 1;
                    o2->collision = 0;
                    *(vu0_q *)vA = 0;
                    vA[2] = 0.050000004f;
                    moby_point_local(o2, vB, 0.0f, 0.0f, 0.0f);
                    blast_pieces_spawn_us(o2, vA, vB, 0.0f, 0.0f, 0x23, 8, 5.0f, 0x10, 2.5f, 0.0f, 3.0f, -1, 15.0f, 1, 10, -1, 0, 0x1010001);
                    if (o2->oclass == 0x1C46 || o2->oclass == 0x1C87) {
                        moby_play_sound_us(0, 0, o2);
                    }
                    if (o2->oclass == 0xB13) {
                        moby_play_sound_us(1, 0, o2);
                    }
                    vec_set_length_us(vC, o2->matrix, c2->unk_08 * NTSC_FRAME_TIME * 0.6f);
                    moby_break_apart(o2, 0xFF, vC, 1.3f, 3.0f, 1, 6.0f, 0x23, 3.0f, 6.0f, -1.0f, 0xFF, -1.0f, 0xB4, 0);
                }
            }
        }
        o2->hit = 0xFF;
        next = cur + 1;
        if (c2->timer != 0) {
            if (o2->oclass == 0x1C4E) {
                for (i = 0; i < c2->unk_AE; i++) {
                    moby_point_position_us(o2, i, vA);
                    pv = vA;
                    *(vu0_q *)vB = *(vu0_q *)vA;
                    vB[3] = 5.0f;
                    if (sphere_in_view(vB, 0, 255.0f) >= 0) {
                        explosion_l01_burst_spawn_us(pv, 2, 0xFF, 0x5A, 0x32, 0.75f);
                    }
                }
                if (timer_tick_short_us(&c2->timer) != 0) {
                    o2->in_view = 0;
                    o2->collision = 0;
                    o2->mode_flags = o2->mode_flags | 1;
                    f20 = o2->scale / o2->pclass->scale;
                    explosion_spawn_us(&o2->position, 0, 0x19, 0, 0x14, 3, 0xA, 2, f20 * 0.15f, 0.0f, 0.0f, 2.0f, 0, 1, 1, 1, 0, 0,
                                      0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF,
                                      0x3064FF, 0);
                    camera_transform_us.shake = 1.0f;
                    camera_transform_us.timer = 0x2D;
                    camera_transform_us.timer_2C = 0;
                    for (i = 0; i < 15; i++) {
                        moby_explosion_bursts(o2, 0.0f, 0.35f, 0.05f, f20, 3, 0xFF, 0);
                    }
                    vec_set_length_us(vC, o2->matrix, c2->unk_08 * NTSC_FRAME_TIME * 0.6f);
                    moby_break_apart(o2, 0x3FF, vC, 1.3f, 6.0f, 1, 12.0f, 0x23, 3.0f, 6.0f, -1.0f, 0xFF, -1.0f, 0xB4, 0);
                }
            }
        }
        if (o2->in_view != 0 && (((u8)o2->mode_flags ^ 1) & 1) != 0) {
            f12 = -angle_sub_us(o2->rotation.z, f22) * 50.0f;
            if (f12 > DEG_TO_RAD(45.0f)) {
                f12 = DEG_TO_RAD(45.0f);
            }
            if (f12 < -DEG_TO_RAD(45.0f)) {
                f12 = -DEG_TO_RAD(45.0f);
            }
            approach_float_us(&o2->rotation.x, f12, f23);
            if (c2->unk_82 != 0) {
                rail_group_member_glows_us(o2);
            }
            rail_group_member_blink_us(o2);
        }
        moby_update_bounds_us(o2);
        cur = next;
    }
}
/* localdecomp:end func_L01_003B8370 */
