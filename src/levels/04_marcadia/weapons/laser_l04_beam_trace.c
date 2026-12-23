#include "common.h"

/* localdecomp:start func_L04_0035A6E0 */
#include "vu0.h"

typedef struct { vu0_v4 a; vu0_v4 b; vu0_v4 c; } Ent_0035A6E0;
typedef struct { s32 st; s32 pad4; void *f8; s32 fC; } Inf_0035A6E0;
typedef struct Ob_0035A6E0 {
    u8 pad0[0x10];
    vu0_v4 pos;
    u8 *f20;
    u8 *f24;
    u8 pad28[0xC];
    u16 f34;
    u8 pad36[0x68 - 0x36];
    u8 *f68;
    u8 pad6C[0xAA - 0x6C];
    s16 fAA;
    u8 padAC[4];
    u8 fB0;
    u8 padB1[7];
    struct Ob_0035A6E0 *fB8;
} Ob_0035A6E0;
typedef struct { u8 pad0[0x18]; Ob_0035A6E0 *f18; s16 f1C; } R_0035A6E0;
typedef struct {
    s32 f0;
    Ob_0035A6E0 *f4;
    Ob_0035A6E0 *f8;
    u8 pad0C[0x10];
    s32 f1C;
    u8 pad20[4];
    s32 f24;
    s32 f28;
    u8 pad2C[4];
    Ob_0035A6E0 *f30;
    s32 f34;
    u8 pad38[0x50 - 0x38];
    Ent_0035A6E0 ent[4];
    Inf_0035A6E0 inf[4];
} S_0035A6E0;
typedef struct {
    vu0_v4 v;
    u8 pad10[8];
    u8 f18;
    u8 pad19;
    u16 f1A;
    u8 pad1C[0x30 - 0x1C];
} Hit_0035A6E0;
typedef struct { u8 pad0[0x18]; Ob_0035A6E0 *tgt; u8 pad1C[4]; vu0_v4 pos; } H_0035A6E0;
typedef struct { u8 pad0[0x1DC]; s16 f1DC; u8 pad1DE[0x25C0 - 0x1DE]; Ob_0035A6E0 *hero; } G_0035A6E0;

extern H_0035A6E0 D_L04_001E9580;
extern G_0035A6E0 D_001A4BE0;
extern s32 D_001D545C;
extern s32 D_L04_001DF940;
extern u8 *D_L04_001DFE80;
extern u8 *D_L04_001DFD9C;
extern Ob_0035A6E0 *D_001A71A0[];
extern u8 D_001BBC40[];
extern u8 D_001BBB18[];
__asm__(".extern D_L04_001E1848, 4");
extern u8 *D_L04_001E1848[] __attribute__((section(".sdata")));
__asm__(".extern D_L04_001DD560, 4");
extern s32 D_L04_001DD560;
__asm__(".extern D_L04_001DD518, 4");
extern void *D_L04_001DD518[] __attribute__((section(".sdata")));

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
extern R_0035A6E0 *func_00382348(void *);
extern s32 func_L01_004AAC98(s32, s32, void *, s32);
extern s32 func_L04_0035B838(void *, void *, s32);
extern void func_L01_00367430(void *, f32);
extern void func_L01_00456230(void *, s32);

/* Copies a 16-byte vector as one quadword. */
static __inline__ void qcopy_0035A6E0(void *dest, void *src) { *(vu0_q *)dest = *(vu0_q *)src; }

/* Traces one segment of a laser beam (0 is the emitter's beam and 2 the relay's; 1 and 3 carry
   their continuations past the Refractor or a target). Clips it against the Refractor's sphere,
   then follows up to five collision hits: it passes through some mobys, lights receivers, ends
   on walls and relays, and hits what else it meets. skip_gadget leaves the sphere test out. */
void func_L04_0035A6E0(Ob_0035A6E0 *moby, S_0035A6E0 *pvars, s32 beam_index, s32 skip_gadget)
{
    vu0_v4 original_end, direction, up, push, from, to, entry, exit, receiver_point;
    Hit_0035A6E0 damage;
    Ent_0035A6E0 *beam = &pvars->ent[beam_index];
    Inf_0035A6E0 *hit = &pvars->inf[beam_index];
    H_0035A6E0 *contact;
    s32 tries, ends_at_sphere, clip, continue_past, is_relay_beam;
    s32 damage_flags;
    Ob_0035A6E0 *hit_moby, *carrier;
    R_0035A6E0 *record;
    u8 *hit_pvars;
    u8 *hit_class;
    s32 redirect_index, trace_again;

    qcopy_0035A6E0(&original_end, &beam->b);
    vec_sub_ba(&direction, &beam->b, &beam->a);
    func_0038CF68(&direction, &direction, 1.0f);
    damage_flags = 0x110001;
    if (beam_index == 2 || beam_index == 3) damage_flags += 0x100000;
    qzero(&up);
    up.z = 1.0f;
    func_0038CE90(&push, &direction, &up);
    func_0038CE20(&push, &push, func_L01_00443A18(0.5f, 1.0f));
    if (D_001D545C == 0x10) {
        func_L01_00446760(&damage, moby, damage_flags, 50.0f, &push);
    } else {
        func_L01_00446760(&damage, moby, damage_flags, 1.0f, &push);
    }
    damage.f18 = 9;
    damage.f1A = moby->fAA;
    if (pvars->f4 != 0) {
        if (beam_index == 2 || beam_index == 3) {
            func_L04_0035A660(D_L04_001E1848, &D_L04_001DD560, pvars->f4);
        } else {
            pvars->f4->f34 &= 0xBFFF;
        }
    }
    if (func_L01_00366FC8()) {
        func_L04_0035A660(D_L04_001E1848, &D_L04_001DD560, D_001A71A0[0]);
    }
    ends_at_sphere = 0;
    func_L01_003F3740(0);
    clip = 0;
    hit->st = 0;
    func_L04_0035A528(beam, hit);
    if (skip_gadget == 0) {
        switch (beam_index) {
        case 1:
        case 3:
            clip = func_L01_00367080(beam, &beam->b, &entry, &exit);
            if (clip != 0) {
                if (clip == 2) {
                    pvars->f0 = 1;
                    {
                        s32 off = beam_index * 16 + 8;
                        func_L01_00367260(moby, beam_index, *(void **)((u8 *)D_L04_001DD518 + off), beam, &entry, -1);
                    }
                } else {
                    ends_at_sphere = 1;
                }
            }
            break;
        case 0:
        case 2:
            clip = func_L01_00367080(beam, &beam->b, &entry, &exit);
            if (clip != 0) {
                if (clip == 2) {
                    pvars->f0 = 1;
                    {
                        s32 off = beam_index * 16 + 8;
                        func_L01_00367260(moby, beam_index, *(void **)((u8 *)D_L04_001DD518 + off), beam, &entry, -1);
                    }
                    if (beam_index != 0) beam_index = 3; else beam_index = 1;
                    qcopy_0035A6E0(&pvars->ent[beam_index].a, &beam->a);
                    qcopy_0035A6E0(&beam->a, &exit);
                    qcopy_0035A6E0(&beam->b, &exit);
                    qcopy_0035A6E0(&pvars->ent[beam_index].b, &original_end);
                    func_L04_0035A6E0(moby, pvars, beam_index, 1);
                    func_L04_0035A6A0(D_L04_001E1848, &D_L04_001DD560);
                    if (pvars->f4 != 0 && beam_index != 2 && beam_index != 3) {
                        pvars->f4->f34 |= 0x4000;
                    }
                    func_L01_003F3768(0);
                    return;
                }
                ends_at_sphere = 1;
                func_0038CE20(&beam->b, &direction, 0.01f);
                vec_add_ab(&beam->b, &beam->b, &entry);
                if (beam_index == 0) hit->st = 5; else hit->st = 6;
                if (clip & 2) skip_gadget = 1;
            }
            break;
        }
    }
    continue_past = 0;
    is_relay_beam = 0;
    if (beam_index == 2 || beam_index == 3) is_relay_beam = 1;
    qcopy_0035A6E0(&from, &beam->a);
    qcopy_0035A6E0(&to, &beam->b);
    for (tries = 0; tries < 5 && func_003D3CB0(&from, &to, 0, 0, &damage); tries++) {
        contact = &D_L04_001E9580;
        hit_moby = contact->tgt;
        if (hit_moby == 0 || hit_moby->fAA == 0x1B92) {
            qcopy_0035A6E0(&beam->b, &contact->pos);
            hit->st = 1;
            if (pvars->f4 != 0 && is_relay_beam) {
                if (pvars->f1C != 0) {
                    if (moby->fB0 != 0xFF) {
                        if (D_001BBC40[moby->fB0 + (D_001D545C << 4)] & 0x80) break;
                    }
                    if (pvars->f34 != -1) {
                        if (D_001BBB18[pvars->f34 + (D_001D545C << 3)] != 0) break;
                    }
                }
                func_L04_003796C8(pvars->f4);
            }
            break;
        }
        if (hit_moby->fAA == 0x192F || hit_moby->fAA == 0x1930 || hit_moby->fAA == 0x1A77) {
            qcopy_0035A6E0(&from, &contact->pos);
            if (func_L04_0035A660(D_L04_001E1848, &D_L04_001DD560, hit_moby) == 0) break;
            continue;
        }
        if (hit_moby->fAA == 0x1BA8) {
            Ob_0035A6E0 *t1;
            t1 = 0;
            func_L01_00456230(hit_moby, 1);
            redirect_index = *(s32 *)contact->tgt->f68;
            if (redirect_index != -1) contact->tgt = (Ob_0035A6E0 *)(D_L04_001DFD9C + (redirect_index << 8));
            if ((pvars->f24 != -1 && (u8 *)contact->tgt == D_L04_001DFD9C + (pvars->f24 << 8)) ||
                (pvars->f28 != -1 && (u8 *)contact->tgt == D_L04_001DFD9C + (pvars->f28 << 8))) {
                t1 = D_L04_001E9580.tgt;
            }
            if (t1 == 0) {
                qcopy_0035A6E0(&from, &D_L04_001E9580.pos);
                if (func_L04_0035A660(D_L04_001E1848, &D_L04_001DD560, D_L04_001E9580.tgt) == 0) break;
                continue;
            }
            func_L04_00379CC0(t1, &receiver_point);
            if (func_L04_0035A5B8(beam, &receiver_point, &receiver_point)) {
                qcopy_0035A6E0(&beam->b, &receiver_point);
                pvars->f8 = t1;
                func_L04_0037A5B8(t1, moby, 1);
                hit->st = 3;
                break;
            }
            if (func_L04_0035A660(D_L04_001E1848, &D_L04_001DD560, t1) == 0) break;
            continue;
        }
        if (hit_moby->fAA == 0x1860 || hit_moby->fAA == 0x1751) {
            Ob_0035A6E0 *t2;
            s32 n2;
            t2 = 0;
            if (hit_moby->fAA == 0x1860) {
                carrier = moby->fB8;
                if (carrier != 0 && (n2 = *(s32 *)(carrier->f68 + 0x13C)) != -1 &&
                    func_L01_0040E548(&carrier->pos, D_L04_001DFE80 + (n2 << 7) + 0x30) > 1.6899998f) {
                    qcopy_0035A6E0(&from, &contact->pos);
                    if (func_L04_0035A660(D_L04_001E1848, &D_L04_001DD560, contact->tgt) == 0) break;
                    continue;
                }
                if (pvars->f30 != 0) {
                    t2 = pvars->f30;
                } else if ((pvars->f24 != -1 && (u8 *)D_L04_001E9580.tgt == D_L04_001DFD9C + (pvars->f24 << 8)) ||
                           (pvars->f28 != -1 && (u8 *)D_L04_001E9580.tgt == D_L04_001DFD9C + (pvars->f28 << 8))) {
                    t2 = D_L04_001E9580.tgt;
                }
            } else {
                hit_pvars = hit_moby->f68;
                n2 = *(s32 *)(hit_pvars + 0x13C);
                if (n2 != -1 && func_L01_0040E548(&hit_moby->pos, D_L04_001DFE80 + (n2 << 7) + 0x30) > 1.6899998f) {
                    qcopy_0035A6E0(&from, &contact->pos);
                    if (func_L04_0035A660(D_L04_001E1848, &D_L04_001DD560, contact->tgt) == 0) break;
                    continue;
                }
                t2 = 0;
                if ((pvars->f24 != -1 && *(u8 **)(hit_pvars + 0x12C) == D_L04_001DFD9C + (pvars->f24 << 8)) ||
                    (pvars->f28 != -1 && *(u8 **)(hit_pvars + 0x12C) == D_L04_001DFD9C + (pvars->f28 << 8))) {
                    t2 = *(Ob_0035A6E0 **)(hit_pvars + 0x12C);
                }
            }
            if (t2 == 0) {
                qcopy_0035A6E0(&from, &D_L04_001E9580.pos);
                if (func_L04_0035A660(D_L04_001E1848, &D_L04_001DD560, D_L04_001E9580.tgt) == 0) break;
                continue;
            }
            func_L04_00379CC0(t2, &receiver_point);
            if (func_L04_0035A5B8(beam, &receiver_point, &receiver_point)) {
                qcopy_0035A6E0(&beam->b, &receiver_point);
                pvars->f8 = t2;
                func_L04_0037A5B8(t2, moby, 1);
                hit->st = 3;
                break;
            }
            if (func_L04_0035A660(D_L04_001E1848, &D_L04_001DD560, t2) == 0) break;
            continue;
        }
        if (hit_moby->fAA == 0x185F) {
            if (hit_moby != pvars->f4) {
                if (func_L04_0035A660(D_L04_001E1848, &D_L04_001DD560, hit_moby) == 0) break;
                if (beam_index == 0 || beam_index == 2) {
                    continue_past = 1;
                    qcopy_0035A6E0(&beam->b, &contact->pos);
                    break;
                }
            }
            if (pvars->f4 != 0 && (beam_index == 0 || beam_index == 1)) {
                hit->st = 4;
                qcopy_0035A6E0(&beam->b, &pvars->f4->pos);
                break;
            }
            qcopy_0035A6E0(&from, &D_L04_001E9580.pos);
            if (func_L04_0035A660(D_L04_001E1848, &D_L04_001DD560, D_L04_001E9580.tgt) == 0) break;
            continue;
        }
        if (!(hit_moby->f34 & 0x4000)) {
            qcopy_0035A6E0(&beam->b, &contact->pos);
            hit->st = 1;
            if (pvars->f4 != 0 && is_relay_beam) {
                if (pvars->f1C != 0) {
                    if (moby->fB0 != 0xFF) {
                        if (D_001BBC40[moby->fB0 + (D_001D545C << 4)] & 0x80) break;
                    }
                    if (pvars->f34 != -1) {
                        if (D_001BBB18[pvars->f34 + (D_001D545C << 3)] != 0) break;
                    }
                }
                func_L04_003796C8(pvars->f4);
            }
            break;
        }
        if (hit_moby == D_001A4BE0.hero) {
            if (func_L01_00366FC8()) {
                qcopy_0035A6E0(&from, &contact->pos);
                if (func_L04_0035A660(D_L04_001E1848, &D_L04_001DD560, contact->tgt) == 0) break;
                continue;
            }
            if (contact->tgt == D_001A4BE0.hero) {
                if (func_L01_004C93D8() != 0.0f) {
                    if (beam_index == 0 || beam_index == 2) {
                        continue_past = 1;
                        qcopy_0035A6E0(&beam->b, &contact->pos);
                        break;
                    }
                    qcopy_0035A6E0(&from, &contact->pos);
                    if (func_L04_0035A660(D_L04_001E1848, &D_L04_001DD560, contact->tgt) == 0) break;
                    continue;
                }
            }
        }
        if (beam_index == 0 || beam_index == 2) {
            continue_past = 1;
            qcopy_0035A6E0(&beam->b, &D_L04_001E9580.pos);
            break;
        }
        qcopy_0035A6E0(&from, &D_L04_001E9580.pos);
        if (func_L04_0035A660(D_L04_001E1848, &D_L04_001DD560, D_L04_001E9580.tgt) == 0) break;
        if (D_L04_001E9580.tgt == D_001A4BE0.hero) {
            if (D_001A4BE0.f1DC >= 2) continue;
        } else if (func_003C4B50(D_L04_001E9580.tgt) != 0 || ((hit_class = D_L04_001E9580.tgt->f24) != 0 && hit_class[0x46] == 0x16)) {
            /* The same moby is only hit again after 50 frames. */
            if (D_L04_001E9580.tgt == hit->f8 && D_L04_001DF940 - hit->fC < 50) continue;
        } else {
            record = func_00382348(D_L04_001E9580.tgt);
            if (record == 0) {
                if (D_L04_001E9580.tgt == hit->f8 && D_L04_001DF940 - hit->fC < 50) continue;
            } else {
                if (record->f18 == moby && record->f1C < 0x31) continue;
            }
        }
        hit->f8 = D_L04_001E9580.tgt;
        hit->fC = D_L04_001DF940;
        func_L01_004AAC98(2, 0, D_L04_001E9580.tgt, 0x1937);
    }
    if (ends_at_sphere) {
        switch (beam_index) {
        case 1:
        case 3: {
            f32 a = func_0038CE68(&direction, &beam->b);
            if (a < func_0038CE68(&direction, &entry) + 0.01f) ends_at_sphere = 0;
            break;
        }
        case 0:
        case 2:
            if (hit->st != 5 && hit->st != 6) ends_at_sphere = 0;
            break;
        }
        if (ends_at_sphere != 0 && beam_index == 0) {
            if (func_L04_0035B838(moby, pvars, 1)) {
                if (D_001D545C == 0x10) {
                    func_L01_00367430(moby, 50.0f);
                } else {
                    func_L01_00367430(moby, 2.0f);
                }
            }
        }
    }
    if (hit->st == 5 || hit->st == 6 || continue_past) {
        if ((clip & 2) || continue_past) {
            trace_again = 1;
            if (beam_index == 0) beam_index = 1; else beam_index = 3;
            func_0038CE20(&pvars->ent[beam_index], &direction, -0.01f);
            if (continue_past != 0 || func_003D3CB0(&beam->b, &exit, 0, D_001A71A0[0], 0) != 0) {
                Ob_0035A6E0 *m = D_L04_001E9580.tgt;
                if (m == 0 || !((m->f34 & 0x4000) || m->fAA == 0x1BA8 || m->fAA == 0x1860 || m->fAA == 0x185F)) {
                    trace_again = 0;
                } else {
                    vec_add_ba(&pvars->ent[beam_index].a, &pvars->ent[beam_index].a, &beam->b);
                }
            } else {
                vec_add_ba(&pvars->ent[beam_index].a, &pvars->ent[beam_index].a, &exit);
            }
            if (trace_again) {
                qcopy_0035A6E0(&pvars->ent[beam_index].b, &original_end);
                func_L04_0035A6E0(moby, pvars, beam_index, skip_gadget);
            } else {
                qcopy_0035A6E0(&pvars->ent[beam_index].b, &pvars->ent[beam_index].a);
            }
        }
    }
    func_L04_0035A6A0(D_L04_001E1848, &D_L04_001DD560);
    if (pvars->f4 != 0 && beam_index != 2 && beam_index != 3) {
        pvars->f4->f34 |= 0x4000;
    }
    func_L01_003F3768(0);
}
/* localdecomp:end func_L04_0035A6E0 */
