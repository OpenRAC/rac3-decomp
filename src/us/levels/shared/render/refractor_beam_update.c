#include "common.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L01_00367780 (src/levels/shared/L01_00363E68.c): 60 Hz frame windows (0x3B, 0x3A for 0x31, 0x30) */
/* localdecomp:start func_L01_003669F8 */
typedef int s128 __attribute__((mode(TI)));
typedef struct {
    u8 pad[0x1200];
    u8 *p1200;
    u8 pad2[0x24];
    s32 mode1228;
} State1200_003669F8;
extern State1200_003669F8 hero_us;
extern s32 level_current_us;
extern void func_003886E8(s128 *, s128 *, f32);
extern s32 refractor_spinner_at_speed(void);
extern f32 D_L01_002B38F0_003669F8[];
extern s32 D_L01_001E1D50_003669F8;
extern s32 D_L01_001E1CA4_003669F8;
extern f32 D_L01_001E1CA0_003669F8;
extern s32 D_L01_001DFBC0_003669F8;
#include "vu0.h"
typedef struct BeamHitMoby {
    u8 pad0[0x24];
    struct { u8 pad[0x46]; u8 x46; } *p24;
    u8 pad28[0x34 - 0x28];
    u16 flags34;
    u8 pad36[0x68 - 0x36];
    s32 *p68;
    u8 pad6C[0xAA - 0x6C];
    s16 oclass;
    u8 padAC[0xB8 - 0xAC];
    struct BeamHitMoby *pB8;
    u8 padBC[0x100 - 0xBC];
} BeamHitMoby;
typedef struct {
    u8 pad[0x25C0];
    struct BeamUpdateHeroMoby *p25C0;
    s32 x25C4;
} BeamUpdateHeroView;
typedef struct BeamUpdateHeroMoby {
    u8 pad0[0x24];
    struct { u8 pad[0x10]; s32 x10; } *p24;
    u8 pad28[0x98 - 0x28];
    s32 x98;
} BeamUpdateHeroMoby;
typedef struct {
    void (*f0)(void *, void *);
    void (*f4)(void *, void *, s32);
} BeamReceiverOps;
typedef struct {
    BeamHitMoby *(*f0)(void *, void *);
    s32 (*f4)(void *, void *, void *);
} BeamSourceOps;
typedef struct {
    u8 pad0[0x18];
    BeamHitMoby *m18;
    u8 pad1C[4];
    vu0_v4 v20;
} BeamCollHit;
typedef struct {
    u8 pad0[0x18];
    BeamHitMoby *m18;
    s16 x1C;
} BeamDamageRecord;
typedef struct {
    s128 v;
    u8 pad10[8];
    u8 x18;
    s16 x1A;
    u8 pad1C[0x14];
} BeamDamageInfo;
extern BeamHitMoby *D_L01_001E1D44_003669F8;
extern vu0_v4 D_L01_001E1CC0_003669F8[1] __attribute__((section(".sdata")));
typedef struct {
    vu0_v4 pos;
    vu0_v4 v;
    s32 state;
    s32 timer;
} RefractorBeam;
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
extern void func_00388830(void *, void *, f32);
extern void segment_clip_positive(void *, void *);
extern void func_003C26C8(void *);
extern void camera_moby_collision_disable(s32);
extern void camera_moby_collision_restore(s32);
extern void refractor_clamp_beam_end(void);
extern s32 func_003CE740(void *, void *, s32, void *, s32);
extern s32 challenge_mode_active(void);
extern void func_00388758(void *, void *, void *);
extern f32 rand_range_signed(f32, f32);
extern void damage_info_fill(void *, void *, s32, f32, void *);
extern s32 func_003CF790(void *, s32, f32, s32, void *);
extern s32 func_003BF5E0(void *);
extern BeamDamageRecord *func_0037E0B8(void *);
extern s32 class_sound_play(s32, s32, void *, s32);
extern s32 func_00388398(void *);

void refractor_beam_update(BeamHitMoby *a0) {
    BeamHitMoby *m;
    BeamHitMoby *hit;
    BeamSourceOps *c;
    BeamReceiverOps *c2;
    vu0_v4 tmp;
    s32 i;

    if (D_L01_001E1D44_003669F8 != 0) {
        class_vtable_get(0x1860, 0, 8)->f4(D_L01_001E1D44_003669F8, a0, 0);
        D_L01_001E1D44_003669F8 = 0;
    }
    if (D_L01_001E1CA0_003669F8 > 0.0f && refractor_spinner_at_speed()) {
        D_L01_001E1D60_003669F8.pos = D_L01_001E1CC0_003669F8[0];
        if (((BeamUpdateHeroView *)&hero_us)->x25C4 == 1) {
            refractor_trace_beam(D_L01_001E2A40_003669F8, D_L01_001E2A40_003669F8 + 0x20, &D_L01_001E1D60_003669F8.v);
            vec_sub_ba(&tmp, &D_L01_001E1D60_003669F8.v, &D_L01_001E1D60_003669F8.pos);
            func_00388830(&tmp, &tmp, 1.0f);
            vec_add_ab(&D_L01_001E1D60_003669F8.v, &D_L01_001E1D60_003669F8.v, &tmp);
        } else {
            func_00388830(&D_L01_001E1D60_003669F8.v, D_L01_001E1CD0_003669F8, level_current_us == 11 ? 80.0f : 40.0f);
            vec_add_ab(&D_L01_001E1D60_003669F8.v, &D_L01_001E1D60_003669F8.v, &D_L01_001E1D60_003669F8.pos);
        }
        segment_clip_positive(&D_L01_001E1D60_003669F8.pos, &D_L01_001E1D60_003669F8.v);
        ((BeamUpdateHeroView *)&hero_us)->p25C0->x98 = 0;
        func_003C26C8(((BeamUpdateHeroView *)&hero_us)->p25C0);
        camera_moby_collision_disable(0);
        refractor_clamp_beam_end();
        if (func_003CE740(&D_L01_001E1D60_003669F8.pos, &D_L01_001E1D60_003669F8.v, 0, ((BeamUpdateHeroView *)&hero_us)->p25C0, 0)) {
            vu0_v4 *tv = &D_L01_001EAA80_003669F8.v20;
            D_L01_001E1D60_003669F8.v = *tv;
            if (D_L01_001EAA80_003669F8.m18 != 0) {
                if (D_L01_001EAA80_003669F8.m18->oclass == 0x1751) {
                    BeamHitMoby *o = (BeamHitMoby *)D_L01_001EAA80_003669F8.m18->p68[0x12C / 4];
                    if (o != 0) D_L01_001EAA80_003669F8.m18 = o;
                }
                if (D_L01_001EAA80_003669F8.m18->oclass == 0x1BA8) {
                    i = D_L01_001EAA80_003669F8.m18->p68[0];
                    if (i != -1) D_L01_001EAA80_003669F8.m18 = &D_L01_001E009C_003669F8[i];
                }
                if (D_L01_001EAA80_003669F8.m18->oclass == 0x1860 && D_L01_001E1CA4_003669F8 != 0
                    && ((BeamHitMoby *)D_L01_001E1CA4_003669F8)->oclass == 0x11C1) {
                    c = class_vtable_get_kind0(0x11C1, 8);
                    hit = c->f0((void *)D_L01_001E1CA4_003669F8, D_L01_001EAA80_003669F8.m18);
                    if (hit != 0) {
                        c2 = (BeamReceiverOps *)class_vtable_get_kind0(0x1860, 8);
                        c2->f0(hit, &tmp);
                        if (c->f4(&D_L01_001E1D60_003669F8.pos, &tmp, &tmp)) {
                            D_L01_001E1D60_003669F8.v = tmp;
                            c2->f0(hit, &D_L01_001E1D60_003669F8.v);
                            D_L01_001E1D44_003669F8 = hit;
                            if (hit->pB8 != 0 && hit->pB8->oclass == 0x1751) {
                                class_vtable_get(0x1860, 0, 8)->f4(hit, a0, 1);
                            }
                        }
                    }
                } else {
                    vu0_v4 v10;
                    vu0_v4 v20;
                    BeamDamageInfo h;
                    BeamDamageRecord *p;
                    f32 k;
                    s32 ok;

                    m = D_L01_001EAA80_003669F8.m18;
                    if (m->oclass != 0x185F && m->oclass != 0x1B92 && (m->flags34 & 0x4000)) {
                        func_003886E8((s128 *)&v20, (s128 *)D_L01_001E1CD0_003669F8, D_L01_002B38F0_003669F8[5] * 0.5f);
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
                        func_00388758(&v10, D_L01_001E1CD0_003669F8, &tmp);
                        func_003886E8((s128 *)&v10, (s128 *)&v10, rand_range_signed(0.15f, 0.3f));
                        damage_info_fill(&h, a0, 0x210000, k, &v10);
                        h.x18 = 9;
                        h.x1A = a0->oclass;
                        func_003CF790(&v20, 0, D_L01_002B38F0_003669F8[5] * 1.2f, 0, &h);
                        if (class_vtable_get_kind0(0x11C1, 8) == 0) {
                            ok = 0;
                        } else if (func_003BF5E0(m) || (m->p24 != 0 && m->p24->x46 == 0x16)
                                   || (p = func_0037E0B8(m)) == 0) {
                            if (m == D_L01_001E1D48_003669F8 && D_L01_001DFBC0_003669F8 - D_L01_001E1D4C_003669F8 <= 0x3B) ok = 0;
                        } else if (p->m18 == a0 && p->x1C <= 0x3A) {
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
        ((BeamUpdateHeroView *)&hero_us)->p25C0->x98 = ((BeamUpdateHeroView *)&hero_us)->p25C0->p24->x10;
        func_003C26C8(((BeamUpdateHeroView *)&hero_us)->p25C0);
        camera_moby_collision_restore(0);
        if (D_L01_001E1D60_003669F8.state != 1) {
            if (D_L01_001E1D60_003669F8.state == 2) D_L01_001E1D60_003669F8.timer = 0;
            else D_L01_001E1D60_003669F8.timer = D_L01_001DFBC0_003669F8;
            D_L01_001E1D60_003669F8.state = 1;
        }
    } else if (D_L01_001E1D60_003669F8.state != 0) {
        D_L01_001E1D60_003669F8.pos = D_L01_001E1CC0_003669F8[0];
        func_00388830(&D_L01_001E1D60_003669F8.v, D_L01_001E1CD0_003669F8, level_current_us == 11 ? 80.0f : 40.0f);
        vec_add_ab(&D_L01_001E1D60_003669F8.v, &D_L01_001E1D60_003669F8.v, &D_L01_001E1D60_003669F8.pos);
        segment_clip_positive(&D_L01_001E1D60_003669F8.pos, &D_L01_001E1D60_003669F8.v);
        refractor_clamp_beam_end();
        if (func_003CE740(&D_L01_001E1D60_003669F8.pos, &D_L01_001E1D60_003669F8.v, 0, ((BeamUpdateHeroView *)&hero_us)->p25C0, 0)) {
            vu0_v4 *tv = &D_L01_001EAA80_003669F8.v20;
            D_L01_001E1D60_003669F8.v = *tv;
        }
        if (D_L01_001E1D60_003669F8.state == 1) {
            D_L01_001E1D60_003669F8.state = 2;
            D_L01_001E1D60_003669F8.timer = D_L01_001DFBC0_003669F8;
        }
    }
    if (func_00388398(&D_L01_001E1D50_003669F8)) D_L01_001E1CA0_003669F8 = 0.0f;
    D_L01_001E1CA4_003669F8 = 0;
}
/* localdecomp:end func_L01_003669F8 */
