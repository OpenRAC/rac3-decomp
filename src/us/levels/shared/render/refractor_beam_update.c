#include "common.h"
#include "structs/enemy.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "structs/render_types.h"

/*
 * NTSC-U version of `refractor_beam_update` in
 * src/levels/shared/render/suck_vortex_refract_draw.c: 60 Hz frame windows (0x3B, 0x3A for 0x31,
 * 0x30).
 */
/* localdecomp:start func_L01_003669F8 */
extern struct Hero hero_us;
extern s32 level_current_us;
extern void vec_scale_us(vu0_q *, vu0_q *, f32);
extern s32 refractor_spinner_at_speed(void);
extern f32 D_L01_002B38F0_003669F8[];
extern s32 D_L01_001E1D50_003669F8;
extern s32 D_L01_001E1CA4_003669F8;
extern f32 D_L01_001E1CA0_003669F8;
extern s32 D_L01_001DFBC0_003669F8;
#include "vu0.h"
typedef struct {
    u8 pad0[0x18];
    BeamHitMoby *unk_18;
    u8 pad1C[4];
    vu0_v4 unk_20;
} BeamCollHit;
extern BeamHitMoby *D_L01_001E1D44_003669F8;
extern vu0_v4 D_L01_001E1CC0_003669F8[1] __attribute__((section(".sdata")));
extern RefractorBeam D_L01_001E1D60_003669F8 __attribute__((section(".sdata")));
extern vu0_v4 D_L01_001E1CD0_003669F8[1] __attribute__((section(".sdata")));
extern u8 D_L01_001E2A40_003669F8[];
extern BeamCollHit D_L01_001EAA80_003669F8;
extern BeamHitMoby *D_L01_001E009C_003669F8;
extern BeamHitMoby *D_L01_001E1D48_003669F8;
extern s32 D_L01_001E1D4C_003669F8;
extern u8 annihilation_alt_scale_flag_us[];
extern f32 D_L01_002F1550_003669F8[];
extern f32 D_L01_001DAA70_003669F8;
extern BeamReceiverOps *class_vtable_get(s32, s32, s32);
extern BeamSourceOps *class_vtable_get_kind0(s32, s32);
extern void refractor_trace_beam(void *, void *, void *);
extern void vec_set_length_us(void *, void *, f32);
extern void segment_clip_positive(void *, void *);
extern void moby_update_bounds_us(void *);
extern void camera_moby_collision_disable(s32);
extern void camera_moby_collision_restore(s32);
extern void refractor_clamp_beam_end(void);
extern s32 coll_line_us(void *, void *, s32, void *, s32);
extern s32 challenge_mode_active(void);
extern void vec3_cross_us(void *, void *, void *);
extern f32 rand_range_signed_us(f32, f32);
extern void damage_info_fill(void *, void *, s32, f32, void *);
extern s32 ball_damage_us(void *, s32, f32, s32, void *);
extern s32 moby_is_class_500_to_540_us(void *);
extern struct DamageRecord *moby_damage_record_us(void *);
extern s32 class_sound_play(s32, s32, void *, s32);
extern s32 timer_tick_us(void *);

/* Per-frame update of the outgoing beam. While powered and spun up, traces it, clamps it and acts
   on what it hits: hands it on to receiving objects, or damages the moby and sometimes plays a
   sound. Once power stops, keeps the beam end updated in a second state, and clears the power
   after its timer runs out. */
void refractor_beam_update_us(BeamHitMoby *a0) {
    BeamHitMoby *m;
    BeamHitMoby *hit;
    BeamSourceOps *c;
    BeamReceiverOps *c2;
    vu0_v4 tmp;
    s32 i;

    if (D_L01_001E1D44_003669F8 != 0) {
        class_vtable_get(0x1860, 0, 8)->unk_04(D_L01_001E1D44_003669F8, a0, 0);
        D_L01_001E1D44_003669F8 = 0;
    }
    if (D_L01_001E1CA0_003669F8 > 0.0f && refractor_spinner_at_speed()) {
        D_L01_001E1D60_003669F8.pos = D_L01_001E1CC0_003669F8[0];
        if (hero_us.state == 1) {
            refractor_trace_beam(D_L01_001E2A40_003669F8, D_L01_001E2A40_003669F8 + 0x20, &D_L01_001E1D60_003669F8.v);
            vec_sub_ba(&tmp, &D_L01_001E1D60_003669F8.v, &D_L01_001E1D60_003669F8.pos);
            vec_set_length_us(&tmp, &tmp, 1.0f);
            vec_add_ab(&D_L01_001E1D60_003669F8.v, &D_L01_001E1D60_003669F8.v, &tmp);
        } else {
            vec_set_length_us(&D_L01_001E1D60_003669F8.v, D_L01_001E1CD0_003669F8, level_current_us == 11 ? 80.0f : 40.0f);
            vec_add_ab(&D_L01_001E1D60_003669F8.v, &D_L01_001E1D60_003669F8.v, &D_L01_001E1D60_003669F8.pos);
        }
        segment_clip_positive(&D_L01_001E1D60_003669F8.pos, &D_L01_001E1D60_003669F8.v);
        ((BeamUpdateHeroMoby *)hero_us.body_moby)->collision = 0;
        moby_update_bounds_us(hero_us.body_moby);
        camera_moby_collision_disable(0);
        refractor_clamp_beam_end();
        if (coll_line_us(&D_L01_001E1D60_003669F8.pos, &D_L01_001E1D60_003669F8.v, 0, hero_us.body_moby, 0)) {
            vu0_v4 *tv = &D_L01_001EAA80_003669F8.unk_20;
            D_L01_001E1D60_003669F8.v = *tv;
            if (D_L01_001EAA80_003669F8.unk_18 != 0) {
                if (D_L01_001EAA80_003669F8.unk_18->oclass == 0x1751) {
                    BeamHitMoby *o = (BeamHitMoby *)D_L01_001EAA80_003669F8.unk_18->pvar[0x12C / 4];
                    if (o != 0) D_L01_001EAA80_003669F8.unk_18 = o;
                }
                if (D_L01_001EAA80_003669F8.unk_18->oclass == 0x1BA8) {
                    i = D_L01_001EAA80_003669F8.unk_18->pvar[0];
                    if (i != -1) D_L01_001EAA80_003669F8.unk_18 = &D_L01_001E009C_003669F8[i];
                }
                if (D_L01_001EAA80_003669F8.unk_18->oclass == 0x1860 && D_L01_001E1CA4_003669F8 != 0
                    && ((BeamHitMoby *)D_L01_001E1CA4_003669F8)->oclass == 0x11C1) {
                    c = class_vtable_get_kind0(0x11C1, 8);
                    hit = c->unk_00((void *)D_L01_001E1CA4_003669F8, D_L01_001EAA80_003669F8.unk_18);
                    if (hit != 0) {
                        c2 = (BeamReceiverOps *)class_vtable_get_kind0(0x1860, 8);
                        c2->unk_00(hit, &tmp);
                        if (c->unk_04(&D_L01_001E1D60_003669F8.pos, &tmp, &tmp)) {
                            D_L01_001E1D60_003669F8.v = tmp;
                            c2->unk_00(hit, &D_L01_001E1D60_003669F8.v);
                            D_L01_001E1D44_003669F8 = hit;
                            if (hit->parent != 0 && hit->parent->oclass == 0x1751) {
                                class_vtable_get(0x1860, 0, 8)->unk_04(hit, a0, 1);
                            }
                        }
                    }
                } else {
                    vu0_v4 v10;
                    vu0_v4 v20;
                    BeamDamageInfo h;
                    struct DamageRecord *p;
                    f32 k;
                    s32 ok;

                    m = D_L01_001EAA80_003669F8.unk_18;
                    if (m->oclass != 0x185F && m->oclass != 0x1B92 && (m->flags34 & 0x4000)) {
                        vec_scale_us((vu0_q *)&v20, (vu0_q *)D_L01_001E1CD0_003669F8, D_L01_002B38F0_003669F8[5] * 0.5f);
                        vec_add_ab(&v20, &v20, &D_L01_001E1D60_003669F8.v);
                        if (challenge_mode_active()) {
                            if (level_current_us != 7 || annihilation_alt_scale_flag_us[0] == 0) {
                                k = D_L01_001E1CA0_003669F8 * D_L01_002F1550_003669F8[level_current_us];
                            } else {
                                k = D_L01_001E1CA0_003669F8 * D_L01_001DAA70_003669F8;
                            }
                        } else {
                            k = D_L01_001E1CA0_003669F8;
                        }
                        ok = 1;
                        qzero(&tmp);
                        tmp.z = 1.0f;
                        vec3_cross_us(&v10, D_L01_001E1CD0_003669F8, &tmp);
                        vec_scale_us((vu0_q *)&v10, (vu0_q *)&v10, rand_range_signed_us(0.15f, 0.3f));
                        damage_info_fill(&h, a0, 0x210000, k, &v10);
                        h.unk_18 = 9;
                        h.oclass = a0->oclass;
                        ball_damage_us(&v20, 0, D_L01_002B38F0_003669F8[5] * 1.2f, 0, &h);
                        if (class_vtable_get_kind0(0x11C1, 8) == 0) {
                            ok = 0;
                        } else if (moby_is_class_500_to_540_us(m) || (m->pclass != 0 && m->pclass->x46 == 0x16)
                                   || (p = moby_damage_record_us(m)) == 0) {
                            if (m == D_L01_001E1D48_003669F8 && D_L01_001DFBC0_003669F8 - D_L01_001E1D4C_003669F8 <= 0x3B) ok = 0;
                        } else if (p->attacker == a0 && p->attacker_frames <= 0x3A) {
                            ok = 0;
                        }
                        if (ok) {
                            D_L01_001E1D48_003669F8 = m;
                            D_L01_001E1D4C_003669F8 = D_L01_001DFBC0_003669F8;
                            class_sound_play(2, 0, a0, 0x1937);
                        }
                    }
                }
            }
        }
        ((BeamUpdateHeroMoby *)hero_us.body_moby)->collision = ((BeamUpdateHeroMoby *)hero_us.body_moby)->pclass->x10;
        moby_update_bounds_us((BeamUpdateHeroMoby *)hero_us.body_moby);
        camera_moby_collision_restore(0);
        if (D_L01_001E1D60_003669F8.state != 1) {
            if (D_L01_001E1D60_003669F8.state == 2) D_L01_001E1D60_003669F8.timer = 0;
            else D_L01_001E1D60_003669F8.timer = D_L01_001DFBC0_003669F8;
            D_L01_001E1D60_003669F8.state = 1;
        }
    } else if (D_L01_001E1D60_003669F8.state != 0) {
        D_L01_001E1D60_003669F8.pos = D_L01_001E1CC0_003669F8[0];
        vec_set_length_us(&D_L01_001E1D60_003669F8.v, D_L01_001E1CD0_003669F8, level_current_us == 11 ? 80.0f : 40.0f);
        vec_add_ab(&D_L01_001E1D60_003669F8.v, &D_L01_001E1D60_003669F8.v, &D_L01_001E1D60_003669F8.pos);
        segment_clip_positive(&D_L01_001E1D60_003669F8.pos, &D_L01_001E1D60_003669F8.v);
        refractor_clamp_beam_end();
        if (coll_line_us(&D_L01_001E1D60_003669F8.pos, &D_L01_001E1D60_003669F8.v, 0, (BeamUpdateHeroMoby *)hero_us.body_moby, 0)) {
            vu0_v4 *tv = &D_L01_001EAA80_003669F8.unk_20;
            D_L01_001E1D60_003669F8.v = *tv;
        }
        if (D_L01_001E1D60_003669F8.state == 1) {
            D_L01_001E1D60_003669F8.state = 2;
            D_L01_001E1D60_003669F8.timer = D_L01_001DFBC0_003669F8;
        }
    }
    if (timer_tick_us(&D_L01_001E1D50_003669F8)) D_L01_001E1CA0_003669F8 = 0.0f;
    D_L01_001E1CA4_003669F8 = 0;
}
/* localdecomp:end func_L01_003669F8 */
