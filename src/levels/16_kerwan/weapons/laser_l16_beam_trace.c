#include "common.h"

/* localdecomp:start func_L16_00361998 */
#include "vu0.h"

typedef struct { vu0_v4 a; vu0_v4 b; vu0_v4 c; } Ent_00361998;
typedef struct { s32 end_type; s32 pad4; void *f8; s32 fC; } Inf_00361998;
typedef struct Ob_00361998 {
    u8 pad0[0x10];
    vu0_v4 pos;
    u8 *f20;
    struct Ob_00361998 *f24;
    u8 pad28[0xC];
    u16 f34;
    u8 pad36[0x46 - 0x36];
    u8 f46;
    u8 pad47[0x68 - 0x47];
    u8 *f68;
    u8 pad6C[0xAA - 0x6C];
    s16 fAA;
    u8 padAC[4];
    u8 fB0;
    u8 padB1[7];
    struct Ob_00361998 *fB8;
} Ob_00361998;
typedef struct { u8 pad0[0x18]; Ob_00361998 *f18; s16 f1C; } R_00361998;
typedef struct {
    s32 f0;
    Ob_00361998 *relay;
    Ob_00361998 *f8;
    u8 pad0C[0x10];
    s32 f1C;
    u8 pad20[4];
    s32 f24;
    s32 f28;
    u8 pad2C[4];
    Ob_00361998 *receiver;
    s32 f34;
    u8 pad38[0x50 - 0x38];
    Ent_00361998 ent[4];
    Inf_00361998 inf[4];
} S_00361998;
typedef struct {
    vu0_v4 v;
    u8 pad10[8];
    u8 f18;
    u8 pad19;
    u16 f1A;
    u8 pad1C[0x30 - 0x1C];
} Hit_00361998;
typedef struct { u8 pad0[0x18]; Ob_00361998 *tgt; u8 pad1C[4]; vu0_v4 pos; } H_00361998;
typedef struct { u8 pad0[0x1DC]; s16 f1DC; u8 pad1DE[0x25C0 - 0x1DE]; Ob_00361998 *hero; } G_00361998;
typedef struct { s32 a; s32 b; void *f8; s32 c; } T16_00361998;
extern H_00361998 D_L16_001E98C0;
extern G_00361998 D_001A4BE0;
extern s32 D_001D545C;
extern s32 D_L16_001DFC40;
extern u8 *D_L16_001E0240;
extern u8 *D_L16_001E015C;
extern void *D_001A71A0[];
extern u8 D_001BBC40[];
extern u8 D_001BBB18[];
extern u8 *D_L16_001E1B48[15] __attribute__((section(".sdata")));
__asm__(".extern D_L16_001E1B48, 4");
extern s32 D_L16_001DD748;
__asm__(".extern D_L16_001DD748, 4");
extern T16_00361998 D_L16_001DD700[] __attribute__((section(".sdata")));
__asm__(".extern D_L16_001DD700, 4");

extern void func_0038CF68(void *, void *, f32);
extern void func_0038CE90(void *, void *, void *);
extern void func_0038CE20(void *, void *, f32);
extern f32 func_0038CE68(void *, void *);
extern f32 func_L01_00443A18(f32, f32);
extern void func_L01_00446760(void *, void *, s32, f32, void *);
extern s32 func_L04_0035A660(void *, void *, void *);
extern void func_L04_0035A6A0(void *, void *);
extern void func_L04_0035A528(void *, void *);
extern s32 func_L04_0035A5B8(void *, void *, void *);
extern s32 func_L01_00366FC8(void);
extern void func_L01_003F3740(s32);
extern void func_L01_003F3768(s32);
extern s32 func_L01_00367080(void *, void *, void *, void *);
extern void func_L01_00367260(void *, s32, void *, void *, void *, s32);
extern void func_L04_0037A5B8(void *, void *, s32);
extern void func_L04_00379CC0(void *, void *);
extern void func_L04_003796C8(void *);
extern s32 func_003D3CB0(void *, void *, void *, void *, void *);
extern f32 func_L01_0040E548(void *, void *);
extern f32 func_L13_004A9378(void);
extern s32 func_003C4B50(void *);
extern u8 *func_00382348(void *);
extern void func_L01_004AAC98(s32, s32, void *, s32);
extern s32 func_L04_0035B838(void *, void *, s32);
extern void func_L01_00367430(void *, f32);
extern void func_L01_00456230(void *, s32);
extern void func_L16_00361998(Ob_00361998 *, S_00361998 *, s32, s32);

static __inline__ void vcopy_00361998(void *d, void *s) {
    *(vu0_q *)d = *(vu0_q *)s;
}

/* Traces one of a laser emitter's four beam segments for this frame. The beam can be bent by the
   Refractor, passes through or around some mobys, lights receivers and damages others; bent or
   continued parts are traced by recursing into the next segment. */
void func_L16_00361998(Ob_00361998 *emitter, S_00361998 *pvars, s32 segment, s32 refracted)
{
    vu0_v4 old_end, dir, v20, push, from, to, hit_point, exit_point, receiver_point;
    Hit_00361998 damage;
    Ent_00361998 *beam = &pvars->ent[segment];
    Inf_00361998 *end = &pvars->inf[segment];
    s32 hits, blocked, clip_result, pass_on, d4;
    s32 col;
    H_00361998 *hit;
    Ob_00361998 *hit_moby, *receiver, *o2;
    R_00361998 *r2;
    u8 *b68;
    s32 i2, f2;

    vcopy_00361998(&old_end, &beam->b);
    vec_sub_ba(&dir, &beam->b, &beam->a);
    func_0038CF68(&dir, &dir, 1.0f);
    col = 0x110001;
    if (segment == 2 || segment == 3) col += 0x100000;
    qzero(&v20);
    v20.z = 1.0f;
    func_0038CE90(&push, &dir, &v20);
    func_0038CE20(&push, &push, func_L01_00443A18(0.5f, 1.0f));
    if (D_001D545C == 0x10) {
        func_L01_00446760(&damage, emitter, col, 50.0f, &push);
    } else {
        func_L01_00446760(&damage, emitter, col, 1.0f, &push);
    }
    damage.f18 = 9;
    damage.f1A = emitter->fAA;
    if (pvars->relay != 0) {
        if (segment == 2 || segment == 3) {
            func_L04_0035A660(D_L16_001E1B48, &D_L16_001DD748, pvars->relay);
        } else {
            pvars->relay->f34 &= 0xBFFF;
        }
    }
    if (func_L01_00366FC8()) {
        func_L04_0035A660(D_L16_001E1B48, &D_L16_001DD748, D_001A71A0[0]);
    }
    blocked = 0;
    func_L01_003F3740(0);
    clip_result = 0;
    end->end_type = 0;
    func_L04_0035A528(beam, end);
    if (refracted == 0) {
        switch (segment) {
        case 1:
        case 3:
            clip_result = func_L01_00367080(beam, &beam->b, &hit_point, &exit_point);
            if (clip_result != 0) {
                if (clip_result == 2) {
                    pvars->f0 = 1;
                    {
                        s32 off = segment * 16 + 8;
                        func_L01_00367260(emitter, segment, *(void **)((u8 *)D_L16_001DD700 + off), beam, &hit_point, -1);
                    }
                } else {
                    blocked = 1;
                }
            }
            break;
        case 0:
        case 2:
            clip_result = func_L01_00367080(beam, &beam->b, &hit_point, &exit_point);
            if (clip_result != 0) {
                if (clip_result == 2) {
                    pvars->f0 = 1;
                    {
                        s32 off = segment * 16 + 8;
                        func_L01_00367260(emitter, segment, *(void **)((u8 *)D_L16_001DD700 + off), beam, &hit_point, -1);
                    }
                    if (segment != 0) segment = 3; else segment = 1;
                    vcopy_00361998(&pvars->ent[segment].a, &beam->a);
                    vcopy_00361998(&beam->a, &exit_point);
                    vcopy_00361998(&beam->b, &exit_point);
                    vcopy_00361998(&pvars->ent[segment].b, &old_end);
                    func_L16_00361998(emitter, pvars, segment, 1);
                    func_L04_0035A6A0(D_L16_001E1B48, &D_L16_001DD748);
                    if (pvars->relay != 0 && segment != 2 && segment != 3) {
                        pvars->relay->f34 |= 0x4000;
                    }
                    func_L01_003F3768(0);
                    return;
                }
                blocked = 1;
                func_0038CE20(&beam->b, &dir, 0.01f);
                vec_add_ab(&beam->b, &beam->b, &hit_point);
                if (segment == 0) end->end_type = 5; else end->end_type = 6;
                if (clip_result & 2) refracted = 1;
            }
            break;
        }
    }
    d4 = 0;
    if (segment == 2 || segment == 3) d4 = 1;
    pass_on = 0;
    vcopy_00361998(&from, &beam->a);
    vcopy_00361998(&to, &beam->b);
    for (hits = 0; hits < 5 && func_003D3CB0(&from, &to, 0, 0, &damage); hits++) {
        hit = &D_L16_001E98C0;
        hit_moby = hit->tgt;
        if (hit_moby == 0 || hit_moby->fAA == 0x1B92) {
            vcopy_00361998(&beam->b, &hit->pos);
            end->end_type = 1;
            if (pvars->relay != 0 && d4) {
                if (pvars->f1C != 0) {
                    if (emitter->fB0 != 0xFF) {
                        if (D_001BBC40[emitter->fB0 + (D_001D545C << 4)] & 0x80) break;
                    }
                    if (pvars->f34 != -1) {
                        if (D_001BBB18[pvars->f34 + (D_001D545C << 3)] != 0) break;
                    }
                }
                func_L04_003796C8(pvars->relay);
            }
            break;
        }
        if (hit_moby->fAA == 0x192F || hit_moby->fAA == 0x1930 || hit_moby->fAA == 0x1A77) {
            vcopy_00361998(&from, &hit->pos);
            if (func_L04_0035A660(D_L16_001E1B48, &D_L16_001DD748, hit_moby) == 0) break;
            continue;
        }
        if (hit_moby->fAA == 0x1BA8) {
            receiver = 0;
            func_L01_00456230(hit_moby, 1);
            i2 = *(s32 *)hit->tgt->f68;
            if (i2 != -1) hit->tgt = (Ob_00361998 *)(D_L16_001E015C + (i2 << 8));
            if ((pvars->f24 != -1 && (u8 *)hit->tgt == D_L16_001E015C + (pvars->f24 << 8)) ||
                (pvars->f28 != -1 && (u8 *)hit->tgt == D_L16_001E015C + (pvars->f28 << 8))) {
                receiver = D_L16_001E98C0.tgt;
            }
            if (receiver == 0) {
                vcopy_00361998(&from, &D_L16_001E98C0.pos);
                if (func_L04_0035A660(D_L16_001E1B48, &D_L16_001DD748, D_L16_001E98C0.tgt) == 0) break;
                continue;
            }
            func_L04_00379CC0(receiver, &receiver_point);
            if (func_L04_0035A5B8(beam, &receiver_point, &receiver_point)) {
                vcopy_00361998(&beam->b, &receiver_point);
                pvars->f8 = receiver;
                func_L04_0037A5B8(receiver, emitter, 1);
                end->end_type = 3;
                break;
            }
            if (func_L04_0035A660(D_L16_001E1B48, &D_L16_001DD748, receiver) == 0) break;
            continue;
        }
        if (hit_moby->fAA == 0x1860 || hit_moby->fAA == 0x1751) {
            receiver = 0;
            if (hit_moby->fAA == 0x1860) {
                Ob_00361998 *o = emitter->fB8;
                if (o != 0) {
                    s32 j = *(s32 *)(o->f68 + 0x13C);
                    if (j != -1) {
                        if (func_L01_0040E548(&o->pos, D_L16_001E0240 + (j << 7) + 0x30) > 1.6899998f) {
                            vcopy_00361998(&from, &hit->pos);
                            if (func_L04_0035A660(D_L16_001E1B48, &D_L16_001DD748, hit->tgt) == 0) break;
                            continue;
                        }
                    }
                }
                if (pvars->receiver != 0) {
                    receiver = pvars->receiver;
                } else if ((pvars->f24 != -1 && (u8 *)D_L16_001E98C0.tgt == D_L16_001E015C + (pvars->f24 << 8)) ||
                           (pvars->f28 != -1 && (u8 *)D_L16_001E98C0.tgt == D_L16_001E015C + (pvars->f28 << 8))) {
                    receiver = D_L16_001E98C0.tgt;
                }
            } else {
                s32 j;
                b68 = hit_moby->f68;
                j = *(s32 *)(b68 + 0x13C);
                if (j != -1) {
                    if (func_L01_0040E548(&hit_moby->pos, D_L16_001E0240 + (j << 7) + 0x30) > 1.6899998f) {
                            vcopy_00361998(&from, &hit->pos);
                            if (func_L04_0035A660(D_L16_001E1B48, &D_L16_001DD748, hit->tgt) == 0) break;
                            continue;
                        }
                }
                receiver = 0;
                if ((pvars->f24 != -1 && *(u8 **)(b68 + 0x12C) == D_L16_001E015C + (pvars->f24 << 8)) ||
                    (pvars->f28 != -1 && *(u8 **)(b68 + 0x12C) == D_L16_001E015C + (pvars->f28 << 8))) {
                    receiver = *(Ob_00361998 **)(b68 + 0x12C);
                }
            }
            if (receiver == 0) {
                vcopy_00361998(&from, &D_L16_001E98C0.pos);
                if (func_L04_0035A660(D_L16_001E1B48, &D_L16_001DD748, D_L16_001E98C0.tgt) == 0) break;
                continue;
            }
            func_L04_00379CC0(receiver, &receiver_point);
            if (func_L04_0035A5B8(beam, &receiver_point, &receiver_point)) {
                vcopy_00361998(&beam->b, &receiver_point);
                pvars->f8 = receiver;
                func_L04_0037A5B8(receiver, emitter, 1);
                end->end_type = 3;
                break;
            }
            if (func_L04_0035A660(D_L16_001E1B48, &D_L16_001DD748, receiver) == 0) break;
            continue;
        }
        if (hit_moby->fAA == 0x185F) {
            if (hit_moby != pvars->relay) {
                if (func_L04_0035A660(D_L16_001E1B48, &D_L16_001DD748, hit_moby) == 0) break;
                if (segment == 0 || segment == 2) {
                    pass_on = 1;
                    vcopy_00361998(&beam->b, &hit->pos);
                    break;
                }
            }
            if (pvars->relay != 0 && (segment == 0 || segment == 1)) {
                end->end_type = 4;
                vcopy_00361998(&beam->b, &pvars->relay->pos);
                break;
            }
            vcopy_00361998(&from, &D_L16_001E98C0.pos);
            if (func_L04_0035A660(D_L16_001E1B48, &D_L16_001DD748, D_L16_001E98C0.tgt) == 0) break;
            continue;
        }
        if (!(hit_moby->f34 & 0x4000)) {
            vcopy_00361998(&beam->b, &hit->pos);
            end->end_type = 1;
            if (pvars->relay != 0 && d4) {
                if (pvars->f1C != 0) {
                    if (emitter->fB0 != 0xFF) {
                        if (D_001BBC40[emitter->fB0 + (D_001D545C << 4)] & 0x80) break;
                    }
                    if (pvars->f34 != -1) {
                        if (D_001BBB18[pvars->f34 + (D_001D545C << 3)] != 0) break;
                    }
                }
                func_L04_003796C8(pvars->relay);
            }
            break;
        }
        if (hit_moby == D_001A4BE0.hero) {
            if (func_L01_00366FC8()) {
                vcopy_00361998(&from, &hit->pos);
                if (func_L04_0035A660(D_L16_001E1B48, &D_L16_001DD748, hit->tgt) == 0) break;
                continue;
            }
            if (hit->tgt == D_001A4BE0.hero && func_L13_004A9378() != 0.0f) {
                if (segment == 0 || segment == 2) {
                    pass_on = 1;
                    vcopy_00361998(&beam->b, &hit->pos);
                    break;
                }
                vcopy_00361998(&from, &hit->pos);
                if (func_L04_0035A660(D_L16_001E1B48, &D_L16_001DD748, hit->tgt) == 0) break;
                continue;
            }
        }
        if (segment == 0 || segment == 2) {
            pass_on = 1;
            vcopy_00361998(&beam->b, &D_L16_001E98C0.pos);
            break;
        }
        vcopy_00361998(&from, &D_L16_001E98C0.pos);
        if (func_L04_0035A660(D_L16_001E1B48, &D_L16_001DD748, D_L16_001E98C0.tgt) == 0) break;
        if (D_L16_001E98C0.tgt == D_001A4BE0.hero) {
            if (D_001A4BE0.f1DC >= 2) continue;
        } else if (func_003C4B50(D_L16_001E98C0.tgt) != 0 ||
                   ((o2 = D_L16_001E98C0.tgt->f24) != 0 && o2->f46 == 0x16)) {
            if (D_L16_001E98C0.tgt == end->f8 && D_L16_001DFC40 - end->fC < 50) continue;
        } else {
            r2 = (R_00361998 *)func_00382348(D_L16_001E98C0.tgt);
            if (r2 == 0) {
                if (D_L16_001E98C0.tgt == end->f8 && D_L16_001DFC40 - end->fC < 50) continue;
            } else {
                if (r2->f18 == emitter && r2->f1C < 0x31) continue;
            }
        }
        end->f8 = D_L16_001E98C0.tgt;
        end->fC = D_L16_001DFC40;
        func_L01_004AAC98(2, 0, D_L16_001E98C0.tgt, 0x1937);
    }
    if (blocked) {
        switch (segment) {
        case 1:
        case 3: {
            f32 a = func_0038CE68(&dir, &beam->b);
            if (a < func_0038CE68(&dir, &hit_point) + 0.01f) blocked = 0;
            break;
        }
        case 0:
        case 2:
            if (end->end_type != 5 && end->end_type != 6) blocked = 0;
            break;
        }
        if (blocked != 0 && segment == 0) {
            if (func_L04_0035B838(emitter, pvars, 1)) {
                if (D_001D545C == 0x10) {
                    func_L01_00367430(emitter, 50.0f);
                } else {
                    func_L01_00367430(emitter, 2.0f);
                }
            }
        }
    }
    if (end->end_type == 5 || end->end_type == 6 || pass_on) {
        if ((clip_result & 2) || pass_on) {
            f2 = 1;
            if (segment == 0) segment = 1; else segment = 3;
            func_0038CE20(&pvars->ent[segment], &dir, -0.01f);
            if (pass_on != 0 || func_003D3CB0(&beam->b, &exit_point, 0, D_001A71A0[0], 0) != 0) {
                Ob_00361998 *t = D_L16_001E98C0.tgt;
                if (t == 0 || !((t->f34 & 0x4000) || t->fAA == 0x1BA8 || t->fAA == 0x1860 || t->fAA == 0x185F)) {
                    f2 = 0;
                } else {
                    vec_add_ba(&pvars->ent[segment].a, &pvars->ent[segment].a, &beam->b);
                }
            } else {
                vec_add_ba(&pvars->ent[segment].a, &pvars->ent[segment].a, &exit_point);
            }
            if (f2) {
                vcopy_00361998(&pvars->ent[segment].b, &old_end);
                func_L16_00361998(emitter, pvars, segment, refracted);
            } else {
                vcopy_00361998(&pvars->ent[segment].b, &pvars->ent[segment].a);
            }
        }
    }
    func_L04_0035A6A0(D_L16_001E1B48, &D_L16_001DD748);
    if (pvars->relay != 0 && segment != 2 && segment != 3) {
        pvars->relay->f34 |= 0x4000;
    }
    func_L01_003F3768(0);
}
/* localdecomp:end func_L16_00361998 */
