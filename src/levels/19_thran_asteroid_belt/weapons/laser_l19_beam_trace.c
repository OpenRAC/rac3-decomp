#include "common.h"

/* localdecomp:start func_L19_0035A178 */
#include "vu0.h"

typedef struct { vu0_v4 start; vu0_v4 end; vu0_v4 c; } Ent_0035A178;
typedef struct { s32 state; s32 pad4; void *last_hit; s32 last_hit_frame; } Inf_0035A178;
typedef struct Ob_0035A178 {
    u8 pad0[0x10];
    vu0_v4 pos;
    u8 *f20;
    u8 *class_data;
    u8 pad28[0xC];
    u16 mode_flags;
    u8 pad36[0x68 - 0x36];
    u8 *pvars;
    u8 pad6C[0xAA - 0x6C];
    s16 class_id;
    u8 padAC[4];
    u8 fB0;
    u8 padB1[7];
    struct Ob_0035A178 *fB8;
} Ob_0035A178;
typedef struct { u8 pad0[0x18]; Ob_0035A178 *f18; s16 f1C; } R_0035A178;
typedef struct {
    s32 f0;
    Ob_0035A178 *relay;
    Ob_0035A178 *receiver;
    u8 pad0C[0x10];
    s32 f1C;
    u8 pad20[4];
    s32 f24;
    s32 f28;
    u8 pad2C[4];
    Ob_0035A178 *f30;
    s32 f34;
    u8 pad38[0x50 - 0x38];
    Ent_0035A178 beams[4];
    Inf_0035A178 beam_info[4];
} S_0035A178;
typedef struct {
    vu0_v4 v;
    u8 pad10[8];
    u8 f18;
    u8 pad19;
    u16 f1A;
    u8 pad1C[0x30 - 0x1C];
} Hit_0035A178;
typedef struct { u8 pad0[0x18]; Ob_0035A178 *tgt; u8 pad1C[4]; vu0_v4 pos; } H_0035A178;
typedef struct { u8 pad0[0x1DC]; s16 f1DC; u8 pad1DE[0x25C0 - 0x1DE]; Ob_0035A178 *hero; } G_0035A178;

extern H_0035A178 D_L19_001E8E40;
extern G_0035A178 D_001A4BE0;
extern s32 D_001D545C;
extern s32 D_L19_001DF240;
extern u8 *D_L19_001DF800;
extern u8 *D_L19_001DF71C;
extern Ob_0035A178 *D_001A71A0[];
extern u8 D_001BBC40[];
extern u8 D_001BBB18[];
__asm__(".extern D_L19_001E1208, 4");
extern u8 *D_L19_001E1208[] __attribute__((section(".sdata")));
__asm__(".extern D_L19_001DD880, 4");
extern s32 D_L19_001DD880;
__asm__(".extern D_L19_001DD838, 4");
extern void *D_L19_001DD838[] __attribute__((section(".sdata")));

extern void func_0038CF68(void *, void *, f32);
extern void func_0038CE90(void *, void *, void *);
extern void func_0038CE20(void *, void *, f32);
extern f32 func_0038CE68(void *, void *);
extern f32 func_L01_00443A18(f32, f32);
extern void func_L01_00446760(void *, void *, s32, f32, void *);
extern s32 func_L04_0035A660(u8 **, s32 *, void *);
extern void func_L04_0035A6A0(u8 **, s32 *);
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
extern s32 func_003D3CB0(void *, void *, s32, void *, void *);
extern f32 func_L01_0040E548(void *, void *);
extern f32 func_L01_004C93D8(void);
extern s32 func_003C4B50(void *);
extern R_0035A178 *func_00382348(void *);
extern s32 func_L01_004AAC98(s32, s32, void *, s32);
extern s32 func_L04_0035B838(void *, void *, s32);
extern void func_L01_00367430(void *, f32);
extern void func_L01_00456230(void *, s32);

/* Copies a quadword (16 bytes) from src to d. */
static __inline__ void qcopy_0035A178(void *dest, void *src) { *(vu0_q *)dest = *(vu0_q *)src; }

/* Traces beam k of a laser emitter for this frame: clips it against the Refractor's sphere and
   follows it through collision hits, lighting laser receivers, shutting off relays, passing
   through some targets and hurting others. When the beam goes on past a hit, it traces the next
   segment by calling itself. */
void func_L19_0035A178(Ob_0035A178 *emitter, S_0035A178 *pvars, s32 beam, s32 skip_refractor)
{
    vu0_v4 old_end, direction, up, push, v40, v50, hit_point, exit_point, receiver_point;
    Hit_0035A178 damage;
    Ent_0035A178 *segment = &pvars->beams[beam];
    Inf_0035A178 *info = &pvars->beam_info[beam];
    H_0035A178 *hit;
    s32 tries, clipped, clip, continue_past, far_beam;
    s32 flags;
    Ob_0035A178 *target, *owner;
    R_0035A178 *record;
    u8 *b68;
    u8 *u2;
    s32 linked, trace_on;

    qcopy_0035A178(&old_end, &segment->end);
    vec_sub_ba(&direction, &segment->end, &segment->start);
    func_0038CF68(&direction, &direction, 1.0f);
    flags = 0x110001;
    if (beam == 2 || beam == 3) flags += 0x100000;
    qzero(&up);
    up.z = 1.0f;
    func_0038CE90(&push, &direction, &up);
    func_0038CE20(&push, &push, func_L01_00443A18(0.5f, 1.0f));
    if (D_001D545C == 0x10) {
        func_L01_00446760(&damage, emitter, flags, 50.0f, &push);
    } else {
        func_L01_00446760(&damage, emitter, flags, 1.0f, &push);
    }
    damage.f18 = 9;
    damage.f1A = emitter->class_id;
    if (pvars->relay != 0) {
        if (beam == 2 || beam == 3) {
            func_L04_0035A660(D_L19_001E1208, &D_L19_001DD880, pvars->relay);
        } else {
            pvars->relay->mode_flags &= 0xBFFF;
        }
    }
    if (func_L01_00366FC8()) {
        func_L04_0035A660(D_L19_001E1208, &D_L19_001DD880, D_001A71A0[0]);
    }
    clipped = 0;
    func_L01_003F3740(0);
    clip = 0;
    info->state = 0;
    func_L04_0035A528(segment, info);
    if (skip_refractor == 0) {
        switch (beam) {
        case 1:
        case 3:
            clip = func_L01_00367080(segment, &segment->end, &hit_point, &exit_point);
            if (clip != 0) {
                if (clip == 2) {
                    pvars->f0 = 1;
                    {
                        s32 off = beam * 16 + 8;
                        func_L01_00367260(emitter, beam, *(void **)((u8 *)D_L19_001DD838 + off), segment, &hit_point, -1);
                    }
                } else {
                    clipped = 1;
                }
            }
            break;
        case 0:
        case 2:
            clip = func_L01_00367080(segment, &segment->end, &hit_point, &exit_point);
            if (clip != 0) {
                if (clip == 2) {
                    pvars->f0 = 1;
                    {
                        s32 off = beam * 16 + 8;
                        func_L01_00367260(emitter, beam, *(void **)((u8 *)D_L19_001DD838 + off), segment, &hit_point, -1);
                    }
                    if (beam != 0) beam = 3; else beam = 1;
                    qcopy_0035A178(&pvars->beams[beam].start, &segment->start);
                    qcopy_0035A178(&segment->start, &exit_point);
                    qcopy_0035A178(&segment->end, &exit_point);
                    qcopy_0035A178(&pvars->beams[beam].end, &old_end);
                    func_L19_0035A178(emitter, pvars, beam, 1);
                    func_L04_0035A6A0(D_L19_001E1208, &D_L19_001DD880);
                    if (pvars->relay != 0 && beam != 2 && beam != 3) {
                        pvars->relay->mode_flags |= 0x4000;
                    }
                    func_L01_003F3768(0);
                    return;
                }
                clipped = 1;
                func_0038CE20(&segment->end, &direction, 0.01f);
                vec_add_ab(&segment->end, &segment->end, &hit_point);
                if (beam == 0) info->state = 5; else info->state = 6;
                if (clip & 2) skip_refractor = 1;
            }
            break;
        }
    }
    continue_past = 0;
    far_beam = 0;
    if (beam == 2 || beam == 3) far_beam = 1;
    qcopy_0035A178(&v40, &segment->start);
    qcopy_0035A178(&v50, &segment->end);
    for (tries = 0; tries < 5 && func_003D3CB0(&v40, &v50, 0, 0, &damage); tries++) {
        hit = &D_L19_001E8E40;
        target = hit->tgt;
        if (target == 0 || target->class_id == 0x1B92) {
            qcopy_0035A178(&segment->end, &hit->pos);
            info->state = 1;
            if (pvars->relay != 0 && far_beam) {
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
        if (target->class_id == 0x192F || target->class_id == 0x1930 || target->class_id == 0x1A77) {
            qcopy_0035A178(&v40, &hit->pos);
            if (func_L04_0035A660(D_L19_001E1208, &D_L19_001DD880, target) == 0) break;
            continue;
        }
        if (target->class_id == 0x1BA8) {
            Ob_0035A178 *t1;
            t1 = 0;
            func_L01_00456230(target, 1);
            linked = *(s32 *)hit->tgt->pvars;
            if (linked != -1) hit->tgt = (Ob_0035A178 *)(D_L19_001DF71C + (linked << 8));
            if ((pvars->f24 != -1 && (u8 *)hit->tgt == D_L19_001DF71C + (pvars->f24 << 8)) ||
                (pvars->f28 != -1 && (u8 *)hit->tgt == D_L19_001DF71C + (pvars->f28 << 8))) {
                t1 = D_L19_001E8E40.tgt;
            }
            if (t1 == 0) {
                qcopy_0035A178(&v40, &D_L19_001E8E40.pos);
                if (func_L04_0035A660(D_L19_001E1208, &D_L19_001DD880, D_L19_001E8E40.tgt) == 0) break;
                continue;
            }
            func_L04_00379CC0(t1, &receiver_point);
            if (func_L04_0035A5B8(segment, &receiver_point, &receiver_point)) {
                qcopy_0035A178(&segment->end, &receiver_point);
                pvars->receiver = t1;
                func_L04_0037A5B8(t1, emitter, 1);
                info->state = 3;
                break;
            }
            if (func_L04_0035A660(D_L19_001E1208, &D_L19_001DD880, t1) == 0) break;
            continue;
        }
        if (target->class_id == 0x1860 || target->class_id == 0x1751) {
            Ob_0035A178 *t2;
            s32 cuboid;
            t2 = 0;
            if (target->class_id == 0x1860) {
                owner = emitter->fB8;
                if (owner != 0 && (cuboid = *(s32 *)(owner->pvars + 0x13C)) != -1 &&
                    func_L01_0040E548(&owner->pos, D_L19_001DF800 + (cuboid << 7) + 0x30) > 1.6899998f) {
                    qcopy_0035A178(&v40, &hit->pos);
                    if (func_L04_0035A660(D_L19_001E1208, &D_L19_001DD880, hit->tgt) == 0) break;
                    continue;
                }
                if (pvars->f30 != 0) {
                    t2 = pvars->f30;
                } else if ((pvars->f24 != -1 && (u8 *)D_L19_001E8E40.tgt == D_L19_001DF71C + (pvars->f24 << 8)) ||
                           (pvars->f28 != -1 && (u8 *)D_L19_001E8E40.tgt == D_L19_001DF71C + (pvars->f28 << 8))) {
                    t2 = D_L19_001E8E40.tgt;
                }
            } else {
                b68 = target->pvars;
                cuboid = *(s32 *)(b68 + 0x13C);
                if (cuboid != -1 && func_L01_0040E548(&target->pos, D_L19_001DF800 + (cuboid << 7) + 0x30) > 1.6899998f) {
                    qcopy_0035A178(&v40, &hit->pos);
                    if (func_L04_0035A660(D_L19_001E1208, &D_L19_001DD880, hit->tgt) == 0) break;
                    continue;
                }
                t2 = 0;
                if ((pvars->f24 != -1 && *(u8 **)(b68 + 0x12C) == D_L19_001DF71C + (pvars->f24 << 8)) ||
                    (pvars->f28 != -1 && *(u8 **)(b68 + 0x12C) == D_L19_001DF71C + (pvars->f28 << 8))) {
                    t2 = *(Ob_0035A178 **)(b68 + 0x12C);
                }
            }
            if (t2 == 0) {
                qcopy_0035A178(&v40, &D_L19_001E8E40.pos);
                if (func_L04_0035A660(D_L19_001E1208, &D_L19_001DD880, D_L19_001E8E40.tgt) == 0) break;
                continue;
            }
            func_L04_00379CC0(t2, &receiver_point);
            if (func_L04_0035A5B8(segment, &receiver_point, &receiver_point)) {
                qcopy_0035A178(&segment->end, &receiver_point);
                pvars->receiver = t2;
                func_L04_0037A5B8(t2, emitter, 1);
                info->state = 3;
                break;
            }
            if (func_L04_0035A660(D_L19_001E1208, &D_L19_001DD880, t2) == 0) break;
            continue;
        }
        if (target->class_id == 0x185F) {
            if (target != pvars->relay) {
                if (func_L04_0035A660(D_L19_001E1208, &D_L19_001DD880, target) == 0) break;
                if (beam == 0 || beam == 2) {
                    continue_past = 1;
                    qcopy_0035A178(&segment->end, &hit->pos);
                    break;
                }
            }
            if (pvars->relay != 0 && (beam == 0 || beam == 1)) {
                info->state = 4;
                qcopy_0035A178(&segment->end, &pvars->relay->pos);
                break;
            }
            qcopy_0035A178(&v40, &D_L19_001E8E40.pos);
            if (func_L04_0035A660(D_L19_001E1208, &D_L19_001DD880, D_L19_001E8E40.tgt) == 0) break;
            continue;
        }
        if (!(target->mode_flags & 0x4000)) {
            qcopy_0035A178(&segment->end, &hit->pos);
            info->state = 1;
            if (pvars->relay != 0 && far_beam) {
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
        if (target == D_001A4BE0.hero) {
            if (func_L01_00366FC8()) {
                qcopy_0035A178(&v40, &hit->pos);
                if (func_L04_0035A660(D_L19_001E1208, &D_L19_001DD880, hit->tgt) == 0) break;
                continue;
            }
            if (hit->tgt == D_001A4BE0.hero) {
                if (func_L01_004C93D8() != 0.0f) {
                    if (beam == 0 || beam == 2) {
                        continue_past = 1;
                        qcopy_0035A178(&segment->end, &hit->pos);
                        break;
                    }
                    qcopy_0035A178(&v40, &hit->pos);
                    if (func_L04_0035A660(D_L19_001E1208, &D_L19_001DD880, hit->tgt) == 0) break;
                    continue;
                }
            }
        }
        if (beam == 0 || beam == 2) {
            continue_past = 1;
            qcopy_0035A178(&segment->end, &D_L19_001E8E40.pos);
            break;
        }
        qcopy_0035A178(&v40, &D_L19_001E8E40.pos);
        if (func_L04_0035A660(D_L19_001E1208, &D_L19_001DD880, D_L19_001E8E40.tgt) == 0) break;
        if (D_L19_001E8E40.tgt == D_001A4BE0.hero) {
            if (D_001A4BE0.f1DC >= 2) continue;
        } else if (func_003C4B50(D_L19_001E8E40.tgt) != 0 || ((u2 = D_L19_001E8E40.tgt->class_data) != 0 && u2[0x46] == 0x16)) {
            if (D_L19_001E8E40.tgt == info->last_hit && D_L19_001DF240 - info->last_hit_frame < 50) continue;
        } else {
            record = func_00382348(D_L19_001E8E40.tgt);
            if (record == 0) {
                if (D_L19_001E8E40.tgt == info->last_hit && D_L19_001DF240 - info->last_hit_frame < 50) continue;
            } else {
                if (record->f18 == emitter && record->f1C < 0x31) continue;
            }
        }
        info->last_hit = D_L19_001E8E40.tgt;
        info->last_hit_frame = D_L19_001DF240;
        func_L01_004AAC98(2, 0, D_L19_001E8E40.tgt, 0x1937);
    }
    if (clipped) {
        switch (beam) {
        case 1:
        case 3: {
            f32 a = func_0038CE68(&direction, &segment->end);
            if (a < func_0038CE68(&direction, &hit_point) + 0.01f) clipped = 0;
            break;
        }
        case 0:
        case 2:
            if (info->state != 5 && info->state != 6) clipped = 0;
            break;
        }
        if (clipped != 0 && beam == 0) {
            if (func_L04_0035B838(emitter, pvars, 1)) {
                if (D_001D545C == 0x10) {
                    func_L01_00367430(emitter, 50.0f);
                } else {
                    func_L01_00367430(emitter, 2.0f);
                }
            }
        }
    }
    if (info->state == 5 || info->state == 6 || continue_past) {
        if ((clip & 2) || continue_past) {
            trace_on = 1;
            if (beam == 0) beam = 1; else beam = 3;
            func_0038CE20(&pvars->beams[beam], &direction, -0.01f);
            if (continue_past != 0 || func_003D3CB0(&segment->end, &exit_point, 0, D_001A71A0[0], 0) != 0) {
                Ob_0035A178 *m = D_L19_001E8E40.tgt;
                if (m == 0 || !((m->mode_flags & 0x4000) || m->class_id == 0x1BA8 || m->class_id == 0x1860 || m->class_id == 0x185F)) {
                    trace_on = 0;
                } else {
                    vec_add_ba(&pvars->beams[beam].start, &pvars->beams[beam].start, &segment->end);
                }
            } else {
                vec_add_ba(&pvars->beams[beam].start, &pvars->beams[beam].start, &exit_point);
            }
            if (trace_on) {
                qcopy_0035A178(&pvars->beams[beam].end, &old_end);
                func_L19_0035A178(emitter, pvars, beam, skip_refractor);
            } else {
                qcopy_0035A178(&pvars->beams[beam].end, &pvars->beams[beam].start);
            }
        }
    }
    func_L04_0035A6A0(D_L19_001E1208, &D_L19_001DD880);
    if (pvars->relay != 0 && beam != 2 && beam != 3) {
        pvars->relay->mode_flags |= 0x4000;
    }
    func_L01_003F3768(0);
}
/* localdecomp:end func_L19_0035A178 */
