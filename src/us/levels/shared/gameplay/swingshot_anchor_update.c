#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_40.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "structs/mp_hero.h"
#include "structs/shared_gameplay_records.h"
#include "common.h"
#include "vu0.h"
#include "structs/gameplay_types.h"
/* localdecomp:start func_U_L40_00413158 */

typedef struct {
    s32 target;
    s32 path;
    u8 unk_08[4];
    s32 sound;
    vu0_v4 push[8];
    vu0_v4 spot[8];
    s32 unk_110[8];
    s32 step[8];
    s32 camera_volume_active[8];
    s32 camera_volume[8];
    u8 *owner[8];
    f32 len[8];
} SwingshotAnchorVars;
typedef struct {
    /* 0x00 */ u8 unk_00[0xD0];
    /* 0xD0 */ u8 unk_D0;
    /* 0xD1 */ u8 unk_D1[0xB];
    /* 0xDC */ u8 *unk_DC;
} SwingSoundSlotView;

extern s32 D_L40_002412A8;
extern u8 *level_cuboids_l40_us;
__asm__(".extern D_L40_00248680, 4");
extern u8 *moby_array_base_us;
__asm__(".extern D_L40_002485DC, 4");
extern u8 D_L40_001FE1A0[];
extern u8 *mp_player_table_us[] __attribute__((section(".sdata")));
extern u8 scramble_table_us[];
extern f32 D_L40_00247600[] __attribute__((section(".sdata")));
extern f32 D_L40_00247610[] __attribute__((section(".sdata")));


static __inline__ u32 decode_00413978(u8 *q) {
    SwingshotAnchorUpdateDecodeBuffer buf;
    s32 n, k, m, i;
    u8 *d;
    u32 a, b;

    if (*q == 0) return 0;
    n = *q;
    k = ((u32)q - n) & 7;
    m = n + 1;
    d = buf.b;
    for (i = 0; i < 40; i += 5) {
        *d++ = scramble_table_us[m + ((k + i) & 7) * 255];
    }
    a = buf.w[0] ^ (u32)q;
    b = buf.w[1] ^ a;
    buf.w[0] = a;
    buf.w[1] = b;
    return b;
}

/*
 * Moby update of a swing anchor that players grab (probably the Swingshot point; the name is a
 * guess from the tutorial hint 0x13 it shows). State 0 points it at its target moby or path point,
 * state 1 plays its sound and, for each of the 8 players: when the player has this moby as its
 * lock it fixes the grab point (`moby_link_position_get`), shows the hint and (on button state
 * 0x83 and team 0) moves the grab spot round a ring of 12 steps; for a player already attached it
 * pulls the player towards the spot (velocity set to a push vector of length len - 0.5).
 */
void swing_anchor_update_mp_us(struct Moby *m) {
    extern void moby_remove_us(void *);
    extern f32 fast_atan2_us(f32, f32);
    extern f32 vec_length_xy_us(void *);
    extern f32 vec_distance_xy_us(void *, void *);
    extern f32 vec3_dot_us(void *, void *);
    extern void set_vector_length_xy_us(void *, void *, f32);
    extern f32 fast_cos_us(f32);
    extern f32 fast_sin_us(f32);
    extern void moby_set_state(void *, s32, s32);
    extern s32 moby_play_sound_mp(s32, s32, void *);
    extern void camera_volume_remove(s32, s32);
    extern void moby_link_position_get(void *, void *);
    extern s32 mp_profile_flag_test_us(void *, s32);
    extern void help_show_mp_us(void *, s32);
    extern void moby_triangle_glare_spawn_us(void *);
    SwingshotAnchorVars *v = m->pvar;
    s32 i;
    s32 j;
    struct SwingAnchorTargetRecord *e;
    f32 half;

    if (D_L40_002412A8 == 2) {
        return;
    }
    switch (m->state) {
    case 0:
        if (v->target != -1) {
            e = (struct SwingAnchorTargetRecord *)(v->target * 128 + (s32)level_cuboids_l40_us);
            m->rotation.z = fast_atan2_us(m->position.x - e->unk_30,
                                               m->position.y - e->unk_34);
        } else if (v->path == v->target) {
            moby_remove_us(m);
            return;
        } else {
            e = (struct SwingAnchorTargetRecord *)((v->path << 8) + (s32)moby_array_base_us);
            m->rotation.z = fast_atan2_us(m->position.x - e->unk_10,
                                               m->position.y - e->unk_14);
        }
        m->mode_flags |= 0x2000;
        for (j = 0; j < 8; j++) {
            v->step[j] = ((s16)m->uid + j) % 8;
            v->unk_110[j] = -1;
            v->camera_volume[j] = 0;
            v->owner[j] = 0;
        }
        m->update_dist = 0xFF;
        m->draw_dist = 0x80;
        m->lod_dist = 0x40;
        v->sound = -1;
        moby_set_state(m, 1, -1);
        break;
    case 1:
        if (v->sound == -1 || ((SwingSoundSlotView *)(D_L40_001FE1A0 + (v->sound << 7)))->unk_DC != m
            || ((SwingSoundSlotView *)(D_L40_001FE1A0 + (v->sound << 7)))->unk_D0 == 0) {
            v->sound = moby_play_sound_mp(0, 4, m);
        }
        half = 0.5f;
        for (i = 0; i < 8; i++) {
            struct MpHero *p = mp_player_table_us[i];
            f32 f20, f21;

            if (p == 0) {
                continue;
            }
            if (v->owner[i] == p) {
                if ((decode_00413978(&p->state) ^ 0x83) == 0) {
                    vu0_v4 tmp;

                    f20 = vec_length_xy_us(&v->push[i]);
                    if (vec_distance_xy_us(&p->position, &v->spot[i]) < half) {
                        f20 = 0.0f;
                    } else {
                        f21 = 0.0f;
                        if (f20 != f21) {
                            vec_sub_ba(&tmp, &v->spot[i], &p->position);
                            tmp.z = f21;
                            if (vec3_dot_us(&tmp, &v->push[i]) < f21) {
                                f20 = 0.0f;
                            }
                        }
                    }
                    set_vector_length_xy_us(&v->push[i], &v->push[i], f20 - v->len[i]);
                    set_vector_length_xy_us(&p->velocity, &p->velocity, 0.0f);
                    p->push = ((vu0_v4 *)v->push)[i];
                    p->push.w = 0.0f;
                } else {
                    if (v->camera_volume_active[i] != 0) {
                        ((SwingshotAnchorVarsCameraVolume *)v->camera_volume[i])->unk_1A = 0;
                        if (p->is_local != 0) {
                            camera_volume_remove(p->local_player, v->camera_volume[i]);
                        }
                        v->camera_volume_active[i] = 0;
                    }
                    v->owner[i] = 0;
                }
                continue;
            }
            if (p->unk_2CC == m) {
                moby_link_position_get(m, &v->spot[i]);
                p->jump_height_override = (v->spot[i].z - p->position.z) + 6.0f;
                if (mp_profile_flag_test_us(p, 0x13) == 0) {
                    help_show_mp_us(p, 0x13);
                }
            }
            if ((decode_00413978(&p->state) ^ 0x83) == 0 && p->unk_2CC == m && p->state_timer == 0) {
                vu0_v4 tmp;
                vu0_v4 tmp2;

                moby_play_sound_mp(1, 0, m);
                if (++v->step[i] >= 12) {
                    v->step[i] = 0;
                }
                f21 = D_L40_00247600[v->step[i] % 4];
                tmp.x = fast_cos_us(D_L40_00247610[v->step[i]]) * f21;
                tmp.y = fast_sin_us(D_L40_00247610[v->step[i]]) * f21;
                tmp.z = 0.0f;
                vec_add_ba(&v->spot[i], &v->spot[i], &tmp);
                f21 = vec_distance_xy_us(&p->position, &v->spot[i]);
                f20 = p->pull_length;
#ifdef VERSION_KR
                {
                    f32 part = f21 * 0.000277777785f;
                    f20 = f20 * part;
                    f20 = f20 * half;
                }
#else
                f20 = f20 * 0.000277777785f;
                f20 = f20 * f21;
                f20 = f20 * half;
#endif
                f20 = f20 / p->jump_height_override;
                vec_sub_ab(&tmp2, &v->spot[i], &p->position);
                tmp2.z = 0.0f;
                set_vector_length_xy_us(&v->push[i], &tmp2, sqrt_asm((f20 + f20) * f21));
                set_vector_length_xy_us(&p->velocity, &p->velocity, 0.0f);
                v->len[i] = f20;
                v->owner[i] = p;
            }
        }
        break;
    }
    if (m->in_view != 0) {
        moby_triangle_glare_spawn_us(m);
    }
}
/* localdecomp:end func_U_L40_00413158 */
