#include "common.h"
#include "vu0.h"

typedef struct { u8 pad0[0x80]; vu0_v4 pos; } H_003C9768;

/* localdecomp:start func_L16_003C9768 */
/* func_L16_003C9768: Kerwan boss/enemy state machine (7348 bytes, level 16), matched by c5 from the
   retail asm state by state. Needs "-mvu0-use-vf0-vf2 ... @ps2as" on the file and the
   config/levels/divs_nops.txt line "func_L16_003C9768 1 0 0 1 0". Notes: the per-case locals
   (e5, ang8/ang8a, k, pp11/pp12) keep each case's own pseudo (lesson 3); the path-node lookups
   are a per-arm macro (NODE) or inline pointer helpers so the base is added first; "cur" is an
   unsigned long so the 0x218/0x214 compare loads with lwu. */
#include "vu0.h"
extern f32 func_003824E0(f32, f32);
extern f32 func_00382538(void);
extern f32 func_0038CEA8(void *);
extern f32 func_0038CF38(void *, void *);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern f32 func_0038D160(f32, f32);
extern f32 func_0038DBA0(f32, f32);
extern f32 func_L01_0040E570(void *, void *);
extern s32 func_L01_004561B8(u8 *);
extern s32 func_L01_004561E0(void *);
extern s32 func_00382468(s32);
extern s32 func_00382498(s32, s32);
extern s32 func_003A52A0(s32, s32, void *);
extern s32 func_L01_0044C108(void *);
extern s32 func_L01_00456250(void *);
extern void func_0038CE20(void *, void *, f32);
extern void func_0038CF68(void *, void *, f32);
extern void func_0038D000(void *, void *, void *);
extern void func_003C2F58(u8 *, s32, void *);
extern void func_003C3A10(void *, s32, s32, s32);
extern void func_L01_00456230(u8 *, s32);
extern s32 func_L03_00507030(void *);
extern f32 func_L01_004395E0(void *);
extern s32 func_L01_004450F0(void *, s32, s32);
extern s32 func_L01_0044E1B8(void *, f32);
extern s32 func_L16_003CB420(void *);
extern void func_L16_003CBBF0(u8 *a0);
extern s32  func_L16_003CBC88(void *, void *, f32, s32);
extern void func_L16_003CBF50(void *, f32 *, void *, f32 *, f32);
extern s32 func_L16_003CC0A8(void *);
extern s32 func_L16_003CC150(void *, f32 *);
extern s32 func_L16_003CC1A8(void *);
extern void *func_L16_003E6C48(void *, f32 *, f32, f32);
extern s32 func_L16_003E7280(void *, f32 *, void *, s32);
extern s32  func_L16_003E7300(void *, f32, f32 *, void *);
extern s32 func_L16_003E8580(void *, f32 *, f32 *, void *, f32, f32);

extern H_003C9768 D_001A4BE0;
extern s32 D_001A7430[];
extern s32 D_001A73E8[];
extern s16 D_001A4DBC[];
extern u8 D_1A4C60[];
extern s32 D_L16_001DFC40;
extern u8 *D_L16_001E015C;
extern f32 D_L16_001DE91C;
__asm__(".extern D_L16_001DE91C, 4");
extern f32 D_L16_001DE92C;
__asm__(".extern D_L16_001DE92C, 4");
extern f32 D_L16_001DE930;
__asm__(".extern D_L16_001DE930, 4");
extern f32 D_L16_001DE934;
__asm__(".extern D_L16_001DE934, 4");
extern f32 D_L16_001DE938;
__asm__(".extern D_L16_001DE938, 4");
extern f32 D_L16_001DE93C;
__asm__(".extern D_L16_001DE93C, 4");
extern f32 D_L16_001DE940;
__asm__(".extern D_L16_001DE940, 4");
extern f32 D_L16_001DE944;
__asm__(".extern D_L16_001DE944, 4");
extern f32 D_L16_001DE948;
__asm__(".extern D_L16_001DE948, 4");
extern f32 D_L16_001DE94C;
__asm__(".extern D_L16_001DE94C, 4");
extern s32 D_L16_001DE950;
__asm__(".extern D_L16_001DE950, 4");
extern s32 D_L16_001DE954;
__asm__(".extern D_L16_001DE954, 4");
extern s32 D_L16_001DE958;
__asm__(".extern D_L16_001DE958, 4");
extern s32 D_L16_001DE95C;
__asm__(".extern D_L16_001DE95C, 4");
extern f32 D_L16_001DE960;
__asm__(".extern D_L16_001DE960, 4");

#define U8(p, o) (((struct { u8 _p[o]; u8 v; } *)(p))->v)
#define U16(p, o) (((struct { u8 _p[o]; u16 v; } *)(p))->v)
#define S16(p, o) (((struct { u8 _p[o]; s16 v; } *)(p))->v)
#define S32(p, o) (((struct { u8 _p[o]; s32 v; } *)(p))->v)
#define U32(p, o) (((struct { u8 _p[o]; u32 v; } *)(p))->v)
#define F32(p, o) (((struct { u8 _p[o]; f32 v; } *)(p))->v)
#define P8(p, o) (((struct { u8 _p[o]; u8 *v; } *)(p))->v)
#define HX D_001A4BE0.pos.x
#define HY D_001A4BE0.pos.y
/* The pvars viewed as words, shifted by the destination anchor slot. */
static inline s32 *path_of(u8 *pvars) { return (s32 *)pvars + S16(pvars, 0x21A); }
/* The pvars viewed as words, shifted by two minus the boss's current anchor slot. */
static inline s32 *path2_of(u8 *pvars) { return (s32 *)pvars + (2 - S16(pvars, 0x212)); }
/* Address of word i from p. */
static inline s32 *ent(u8 *words, s32 index) { return (s32 *)words + index; }
#define NODE(st, s, i) (S16(st, s) != 0 ? D_L16_001E015C + (*ent((st) + 0x1FC, S16(st, i)) << 8) \
                                        : D_L16_001E015C + (*ent((st) + 0x1F0, S16(st, i)) << 8))

/* Per-frame update of a Kerwan boss: after the shared upkeep (func_L16_003CB420), runs its state
   machine, in which it moves between anchor mobys, throws energy balls, fires bursts of shots,
   taunts, flinches and dies. */
void func_L16_003C9768(u8 *moby) {
    u8 *pvars;
    u8 *moby_class;
    s32 i, k;
    s32 ok;
    s32 near_target, want_move, want_melee, want_attack, throw_four, shoot, pick_node, same_as_current;
    f32 dist_next, dist_other, charge_start_frame, charge_end_frame, flight_frames, charge, late_charge, target_yaw, throw_speed;
    f32 throw_yaw, flat_speed, scatter_yaw, scatter_radius, dist_first, dist_last, shot_frames;
    unsigned long cur;
    u8 *node_moby, *dest_moby, *pos;
    void **balls, **pp11, **pp12;
    s32 i11, i12;
    vu0_v4 muzzle_pos, v10, v20, v30;
    if (func_L01_0044C108(moby + 0x10) == 0) {
        return;
    }
    pvars = P8(moby, 0x68);
    func_L16_003CB420(moby);
    switch (U8(moby, 0x95)) {
    case 0:
        break;
    case 1:
        if (func_L01_004561E0(moby) != 0) {
            S32(pvars, 0x220) = D_001A7430[0];
            S32(pvars, 0x224) = 0;
        }
        break;
    case 2:
        moby_class = P8(moby, 0x24);
        *(u16 *)(moby + 0x34) &= ~0x41;
        *(u16 *)(moby + 0x34) |= *(u16 *)(moby_class + 0x44) & 0x1000;
        *(s32 *)(moby + 0x98) = *(s32 *)(moby_class + 0x10);
        *(u16 *)(moby + 0x34) &= ~0x80;
        break;
    }
    switch (U8(moby, 0x20)) {
    case 2:
        if (func_L01_004561B8(moby) != 0) {
            if (S32(pvars, 0x1BC) == 2) {
                F32(pvars, 0x198) = D_L16_001DE91C;
                if (U8(moby, 0x43) != 6) {
                    func_003C3A10(moby, 6, 0, 10);
                }
            } else if (U8(moby, 0x43) != 0) {
                func_003C3A10(moby, 0, 0, 10);
            }
        }
        func_L16_003CBC88(moby, moby + 0x10, F32(moby, 0xF8), -1);
        func_L01_004450F0(moby, 10, 2);
        break;
    case 3:
        if (func_L01_004561B8(moby) != 0) {
            if (S32(pvars, 0x1BC) != 2) {
                if (U8(moby, 0x43) != 5) {
                    func_003C3A10(moby, 5, 0, 0x11);
                }
                F32(moby, 0x48) = D_L16_001DE944;
            } else if (U8(moby, 0x43) != 6) {
                func_003C3A10(moby, 6, 0, 10);
            }
        }
        if (U8(moby, 0x43) == 5) {
            if (func_L01_0044E1B8(moby, D_L16_001DE940) != 0) {
                F32(moby, 0x48) = D_L16_001DE948;
                S32(pvars, 0x1BC) = 2;
                S32(pvars, 0x198) = 0;
            } else if ((U8(moby, 0x60) & 2) && U8(moby, 0x42) == U8(moby, 0x43) && U8(moby, 0x42) != 6) {
                func_003C3A10(moby, 6, 0, 0);
            }
        }
        func_L16_003CBC88(moby, moby + 0x10, F32(moby, 0xF8), -1);
        if (U8(moby, 0x43) == 6 && U8(moby, 0x42) == U8(moby, 0x43)) {
            func_L01_004450F0(moby, U8(moby, 0x94), -1);
        }
        break;
    case 4:
        if (func_L01_004561B8(moby) != 0) {
            if (S32(pvars, 0x1BC) != 2 && U8(moby, 0x43) != 0) {
                func_003C3A10(moby, 0, func_00382468(U8(P8(P8(moby, 0x24), 0x48), 0x10)), 10);
            }
        }
        ok = 0;
        if (S32(pvars, 0x1BC) == 2 && func_L01_0040E570(moby + 0x10, pvars + 0x260) < 1.0f) {
            ok = 1;
        }
        if (ok) {
            if (U8(moby, 0x43) != 10) {
                func_003C3A10(moby, 10, 0, 10);
            }
            F32(moby, 0x48) = D_L16_001DE94C;
            S32(pvars, 0x1BC) = 0;
        }
        if (S32(pvars, 0x1BC) == 2) {
            func_L16_003CBC88(moby, pvars + 0x260, func_0038D160(HX - F32(moby, 0x10), HY - F32(moby, 0x14)), -1);
        } else {
            func_L16_003CBC88(moby, moby + 0x10, func_0038D160(HX - F32(moby, 0x10), HY - F32(moby, 0x14)), -1);
        }
        if (U8(moby, 0x43) == 10 && (U8(moby, 0x60) & 2) && U8(moby, 0x42) == U8(moby, 0x43)) {
            func_003C3A10(moby, 0, func_00382468(U8(P8(P8(moby, 0x24), 0x48), 0x10)), 10);
        }
        if (U8(moby, 0x43) == 0 && U8(moby, 0x42) == 0) {
            func_L01_004450F0(moby, U8(moby, 0x94), -1);
        }
        break;
    case 6:
        if (func_L01_004561B8(moby) != 0) {
            S32(pvars, 0x198) = 0;
            S32(pvars, 0x1BC) = 2;
            if (U8(moby, 0x43) != 6) {
                func_003C3A10(moby, 6, 0, 8);
            }
            S32(pvars, 0x250) = 0;
            F32(pvars, 0x258) = 1.618f;
            S32(pvars, 0x254) = 0;
        }
        if (S16(pvars, 0x218) != 0) {
            node_moby = D_L16_001E015C + (S32(path_of(pvars), 0x1FC) << 8);
        } else {
            node_moby = D_L16_001E015C + (S32(path_of(pvars), 0x1F0) << 8);
        }
        func_0038D000(pvars + 0x260, pvars + 0x250, node_moby + 0xC0);
        vec_add_ba(pvars + 0x260, pvars + 0x260, node_moby + 0x10);
        func_L16_003CBC88(moby, pvars + 0x260, func_0038D160(HX - F32(moby, 0x10), HY - F32(moby, 0x14)), -1);
        if (func_L01_0040E570(moby + 0x10, pvars + 0x260) < 5.0f) {
            func_L01_004450F0(moby, 7, 2);
        }
        break;
    case 7:
        if (func_L01_004561B8(moby) != 0) {
            if (S32(pvars, 0x1BC) == 2) {
                F32(pvars, 0x198) = D_L16_001DE91C;
                if (U8(moby, 0x43) != 6) {
                    func_003C3A10(moby, 6, 0, 10);
                }
            } else if ((S32(pvars, 0x1B8) == 2 && S32(pvars, 0x1D4) >= 0x65) || (S32(pvars, 0x1B8) == 1 && S32(pvars, 0x1D8) >= 0x65)
                       || S32(pvars, 0x1B0) != 0) {
                if (U8(moby, 0x43) != 1) {
                    func_003C3A10(moby, 1, 0, 10);
                }
            } else if (U8(moby, 0x43) != 0) {
                func_003C3A10(moby, 0, 0, 10);
            }
        }
        if (U8(moby, 0x42) == U8(moby, 0x43) && U8(moby, 0x42) == 1 && (U8(moby, 0x60) & 2)) {
            func_003C3A10(moby, 0, 0, 10);
            S32(pvars, 0x1B0) = 0;
        }
        if (S32(pvars, 0x1B8) == 0) {
            S32(pvars, 0x1B8) = 2;
        }
        target_yaw = func_0038D160(HX - F32(moby, 0x10), HY - F32(moby, 0x14));
        if (S32(pvars, 0x1BC) == 2) {
            func_L16_003CBC88(moby, pvars + 0x260, target_yaw, -1);
        } else {
            func_L16_003CBC88(moby, moby + 0x10, target_yaw, -1);
        }
        near_target = 0;
        if (S32(pvars, 0x1BC) == 2 && func_L01_0040E570(moby + 0x10, pvars + 0x260) < 1.0f) {
            near_target = 1;
        }
        want_move = 0;
        if (S32(pvars, 0x1B0) == 0) {
            cur = U32(pvars, 0x218);
            if (cur == U32(pvars, 0x214) || D_L16_001DE95C < S32(pvars, 0x1AC)) {
                want_move = 1;
            }
            if (S32(pvars, 0x1B8) == 2 && U8(moby, 0x94) != 5) {
                if (S16(pvars, 0x216) == 1) {
                    dist_next = func_L01_0040E570(&D_001A4BE0.pos, (S16(pvars, 0x218) != 0 ? D_L16_001E015C + (S32(path_of(pvars), 0x1FC) << 8)
                                                                                 : D_L16_001E015C + (S32(path_of(pvars), 0x1F0) << 8)) + 0x10);
                    dist_other = func_L01_0040E570(&D_001A4BE0.pos, (S16(pvars, 0x210) == 0 ? D_L16_001E015C + (S32(path2_of(pvars), 0x1F0) << 8)
                                                                                  : D_L16_001E015C + (S32(path2_of(pvars), 0x1FC) << 8)) + 0x10);
                    if (dist_next < dist_other) {
                        want_move = 1;
                    }
                } else if (S16(pvars, 0x212) != 2 - S16(pvars, 0x216)) {
                    want_move = 1;
                }
            }
            if (S32(pvars, 0x190) == 2 && S32(pvars, 0x1B0) == 0) {
                if ((near_target && U8(moby, 0x94) != 5) || S32(pvars, 0x1BC) == 0) {
                    want_move = 1;
                }
            }
        }
        want_melee = 0;
        if (want_move == 0) {
            if ((S32(pvars, 0x190) == 1 && near_target) || (S32(pvars, 0x190) == 3 && near_target && func_00382468(2) != 0)) {
                want_melee = 1;
            }
            if (S32(pvars, 0x1B0) != 0 && near_target) {
                want_melee = 1;
            }
        }
        want_attack = 0;
        if (want_move == 0 && want_melee == 0 && S32(pvars, 0x1B0) == 0) {
            if (S32(pvars, 0x1B8) == 2) {
                want_attack = S32(pvars, 0x1D4) < 1;
            }
            if (S32(pvars, 0x1B8) == 1 && S32(pvars, 0x1D8) <= 0) {
                want_attack = 1;
            }
            if (func_0038DBA0(target_yaw, F32(moby, 0xF8)) > 0.017453292f) {
                want_attack = 0;
            }
            if (S32(pvars, 0x1BC) == 2) {
                if (S32(pvars, 0x190) == 1) {
                    want_attack = 0;
                }
                if (!near_target && S32(pvars, 0x1B8) == 2) {
                    want_attack = 0;
                }
            }
        }
        if (S32(pvars, 0x224) != 0) {
            func_L01_004450F0(moby, 10, -1);
        } else if (want_melee) {
            func_L01_004450F0(moby, 4, -1);
        } else if (want_move) {
            func_L01_004450F0(moby, 5, -1);
        } else if (want_attack) {
            if (S32(pvars, 0x1B8) == 2) {
                func_L01_004450F0(moby, 8, -1);
            } else if (S32(pvars, 0x1B8) == 1) {
                func_L01_004450F0(moby, 9, -1);
            }
        }
        break;
    case 8:
        if (S32(pvars, 0x1E0) == 0) {
            throw_four = 0;
            if (S32(pvars, 0x190) == 3) {
                throw_four = func_00382468(2) != 0;
            }
            S32(pvars, 0x1DC) = 1;
            S32(pvars, 0x1E0) = throw_four ? 2 : 3;
            S32(pvars, 0x1D0) = throw_four;
        }
        if (func_L01_004561B8(moby) != 0) {
            if (S32(pvars, 0x1BC) == 2) {
                if (U8(moby, 0x43) != 8) {
                    func_003C3A10(moby, 8, 0, 10);
                }
            } else if (U8(moby, 0x43) != 12) {
                func_003C3A10(moby, 12, 0, 10);
            }
        }
        if (U8(moby, 0x42) == U8(moby, 0x43)) {
            if (S32(pvars, 0x1C0) == 0 && S32(pvars, 0x1C4) == 0 && S32(pvars, 0x1C8) == 0 && S32(pvars, 0x1CC) == 0) {
                if (func_L01_0044E1B8(moby, S32(pvars, 0x1BC) == 2 ? 14.0f : 5.0f) != 0) {
                    F32(moby, 0x48) = S32(pvars, 0x1D0) != 0 ? D_L16_001DE930 : D_L16_001DE92C;
                    func_003C2F58(moby, 4, &v10);
                    func_003C2F58(moby, 5, &v20);
                    vec_add_ab(&muzzle_pos, &v10, &v20);
                    func_0038CE20(&muzzle_pos, &muzzle_pos, 0.5f);
                    if (S32(pvars, 0x1D0) != 0) {
                        P8(pvars, 0x1C0) = func_L16_003E6C48(moby, (f32 *)&muzzle_pos, 0.333f, U8(pvars, 0x56));
                        P8(pvars, 0x1C4) = func_L16_003E6C48(moby, (f32 *)&muzzle_pos, 0.333f, U8(pvars, 0x56));
                        P8(pvars, 0x1C8) = func_L16_003E6C48(moby, (f32 *)&muzzle_pos, 0.333f, U8(pvars, 0x56));
                        P8(pvars, 0x1CC) = func_L16_003E6C48(moby, (f32 *)&muzzle_pos, 0.333f, U8(pvars, 0x56));
                    } else {
                        P8(pvars, 0x1C0) = func_L16_003E6C48(moby, (f32 *)&muzzle_pos, 1.0f, U8(pvars, 0x55));
                        P8(pvars, 0x1C4) = 0;
                        P8(pvars, 0x1C8) = 0;
                        P8(pvars, 0x1CC) = 0;
                    }
                } else if (func_L01_0044E1B8(moby, 35.0f) != 0) {
                    if (--S32(pvars, 0x1E0) == 0) {
                        S32(pvars, 0x1D4) = D_L16_001DE958;
                        S32(pvars, 0x1D8) = *(s32 *)(pvars + 0x1D8) > 0x31 ? *(s32 *)(pvars + 0x1D8) : 0x32;
                        S32(pvars, 0x1B8) = 1;
                        S32(pvars, 0x1B0) = 1;
                    } else {
                        S32(pvars, 0x1D4) = 0x32;
                    }
                    if (F32(pvars, 0x1A0) < 0.0f) {
                        F32(pvars, 0x1A0) = 0.0f;
                    }
                    func_L01_004450F0(moby, 7, -1);
                }
            } else {
                if (func_L01_0044E1B8(moby, S32(pvars, 0x1BC) == 2 ? 15.0f : 7.0f) != 0) {
                    func_003A52A0(0, 0, moby);
                }
                charge_start_frame = S32(pvars, 0x1BC) == 2 ? 14.0f : 5.0f;
                charge_end_frame = S32(pvars, 0x1BC) == 2 ? 21.0f : 15.0f;
                charge = (func_L01_004395E0(moby) - charge_start_frame) / (charge_end_frame - charge_start_frame);
                if (charge > 1.0f) {
                    charge = 1.0f;
                } else if (charge < 0.0f) {
                    charge = 0.0f;
                }
                func_003C2F58(moby, 4, &v10);
                func_003C2F58(moby, 5, &v20);
                vec_add_ab(&muzzle_pos, &v10, &v20);
                func_0038CE20(&muzzle_pos, &muzzle_pos, 0.5f);
                balls = (void **)(pvars + 0x1C0);
                for (i = 0; i < 4; i++) {
                    if (balls[i] != 0) {
                        func_L16_003E7300(balls[i], charge, (f32 *)&muzzle_pos, pvars + 0x240);
                    }
                }
                if (charge >= 1.0f || S32(pvars, 0x1D0) != 0) {
                    for (k = 0; k < (S32(pvars, 0x1D0) != 0 ? 4 : 1); k++) {
                        if (S32(pvars, 0x1D0) != 0) {
                            late_charge = (charge - 0.5f) + (charge - 0.5f);
                            if (late_charge < 0.0f || (s32)(late_charge * 3.0f + 0.1f) < k) {
                                continue;
                            }
                        }
                        if (balls[k] != 0) {
                            func_L16_003E7300(balls[k], 1.0f, (f32 *)&muzzle_pos, pvars + 0x240);
                            vec_sub_ab(&v20, moby + 0x10, &D_001A4BE0.pos);
                            if (S32(pvars, 0x1D0) != 0) {
                                func_0038CF68(&v20, &v20, func_0038CEA8(&v20) * 0.5f < D_L16_001DE938 ? func_0038CEA8(&v20) * 0.5f : D_L16_001DE938);
                                scatter_yaw = func_00382538();
                                scatter_radius = func_003824E0(0.0f, D_L16_001DE938);
                                v30.x = func_0038D098(scatter_yaw) * scatter_radius;
                                v30.y = func_0038D0B0(scatter_yaw) * scatter_radius;
                                v30.z = 0.0f;
                                vec_add_ab(&v20, &v20, &v30);
                            } else {
                                func_0038CF68(&v20, &v20, func_0038CEA8(&v20) * 0.5f < D_L16_001DE938 ? func_0038CEA8(&v20) * 0.5f : D_L16_001DE938);
                            }
                            vec_add_ab(&v10, &D_001A4BE0.pos, &v20);
                            throw_speed = D_L16_001DE934;
                            if (S32(pvars, 0x1D0) != 0) {
                                throw_speed *= func_003824E0(0.8f, 1.4f);
                            }
                            flight_frames = func_0038CF38((u8 *)balls[k] + 0x10, &v10) / throw_speed;
                            func_L16_003CBF50(moby, (f32 *)&v10, pvars + 0x240, (f32 *)&v10, flight_frames);
                            v10.z = F32(NODE(pvars, 0x214, 0x216), 0x18) + 2.618f;
                            throw_yaw = func_0038D160(v10.x - F32(moby, 0x10), v10.y - F32(moby, 0x14));
                            flat_speed = func_0038CF38((u8 *)balls[k] + 0x10, &v10) / flight_frames;
                            v20.x = func_0038D098(throw_yaw) * flat_speed;
                            v20.y = func_0038D0B0(throw_yaw) * flat_speed;
                            *(s32 *)&v20.z = 0;
                            v20.z = -fabs_asm(F32(balls[k], 0x18) - v10.z) / flight_frames;
                            vec_add_ab(&v20, &v20, pvars + 0x240);
                            func_L16_003E7280(balls[k], (f32 *)&v20, pvars + 0x240, NODE(pvars, 0x214, 0x216));
                            balls[k] = 0;
                            if (S32(pvars, 0x1D0) == 0 || k == 3) {
                                F32(moby, 0x48) = 1.0f;
                            }
                        }
                    }
                }
            }
        }
        func_L16_003CBC88(moby, moby + 0x10, F32(moby, 0xF8), -1);
        break;
    case 9:
        if (S32(pvars, 0x1E0) == 0) {
            S32(pvars, 0x1DC) = 0;
            S32(pvars, 0x1E0) = 4;
        }
        if (S32(pvars, 0x1DC) == 0) {
            func_L16_003CC0A8(moby);
            S32(pvars, 0x1DC) = 20;
            F32(pvars, 0x1EC) = D_L16_001DE93C;
        }
        if (func_L01_004561B8(moby) != 0) {
            if (S32(pvars, 0x1BC) == 2) {
                if (U8(moby, 0x43) != 7) {
                    func_003C3A10(moby, 7, 0, 10);
                }
            } else if (U8(moby, 0x43) != 11) {
                func_003C3A10(moby, 11, 0, 10);
            }
            F32(moby, 0x48) = D_L16_001DE960;
        }
        pos = moby + 0x10;
        *(vu0_q *)&muzzle_pos = *(vu0_q *)pos;
        muzzle_pos.z += 5.0f;
        F32(pvars, 0x354) = F32(pvars, 0x2D4) = -func_0038D160(func_0038CF38(&muzzle_pos, &D_001A4BE0.pos), D_001A4BE0.pos.z - muzzle_pos.z);
        if (S32(pvars, 0x1BC) == 2) {
            pos = pvars + 0x260;
            func_L16_003CBC88(moby, pos, func_0038D160(HX - F32(moby, 0x10), HY - F32(moby, 0x14)), -1);
        } else {
            func_L16_003CBC88(moby, pos, F32(moby, 0xF8), -1);
        }
        shoot = 0;
        if (U8(moby, 0x42) == U8(moby, 0x43)) {
            if (func_L01_0044E1B8(moby, S32(pvars, 0x1BC) == 2 ? 8.0f : 6.5f) != 0) {
                func_003C2F58(moby, 2, &muzzle_pos);
                shoot = 1;
            } else if (func_L01_0044E1B8(moby, 0.5f) != 0) {
                func_003C2F58(moby, 3, &muzzle_pos);
                shoot = 1;
            }
        }
        if (shoot) {
            func_L16_003CC150(moby, (f32 *)&v20);
            vec_sub_ba(&v30, moby + 0x10, &v20);
            func_0038CF68(&v30, &v30, F32(pvars, 0x1EC));
            vec_add_ab(&v20, &v20, &v30);
            shot_frames = func_0038CF38(&muzzle_pos, &v20) / 0.80000007f;
            func_L16_003CBF50(moby, (f32 *)&v20, pvars + 0x240, (f32 *)&v10, shot_frames);
            func_L16_003E8580(moby, (f32 *)&muzzle_pos, (f32 *)&v10, pvars + 0x240, 0.5f, U8(pvars, 0x54));
            F32(pvars, 0x1EC) -= 1.0f;
            if (--S32(pvars, 0x1DC) == 0) {
                if (--S32(pvars, 0x1E0) == 0) {
                    S32(pvars, 0x1D8) = D_L16_001DE954;
                    S32(pvars, 0x1B8) = 2;
                    S32(pvars, 0x1D4) = *(s32 *)(pvars + 0x1D4) > 0x31 ? *(s32 *)(pvars + 0x1D4) : 0x32;
                    S32(pvars, 0x1B0) = 1;
                } else {
                    S32(pvars, 0x1D8) = 0x4B;
                }
                if (F32(pvars, 0x1A0) < 0.0f) {
                    F32(pvars, 0x1A0) = 0.0f;
                }
                func_L01_004450F0(moby, 7, -1);
            }
        }
        break;
    case 5:
        pick_node = 0;
        if (func_L01_004561B8(moby) != 0) {
            if (U8(moby, 0x94) == 4) {
                func_L01_004450F0(moby, 7, -1);
            } else if (S32(pvars, 0x1BC) != 2) {
                func_L01_004450F0(moby, 3, -1);
            } else {
                cur = U32(pvars, 0x210);
                if (cur == U32(pvars, 0x214)
                    || (S16(pvars, 0x210) != S16(pvars, 0x214) && abs_asm(S16(pvars, 0x212) - S16(pvars, 0x216)) == 2)
                    || U8(moby, 0x94) == 3 || U8(moby, 0x94) == 7) {
                    pick_node = 1;
                }
                if (U8(moby, 0x43) != 6) {
                    func_003C3A10(moby, 6, func_00382468(U8(P8(P8(moby, 0x24), 0x60), 0x10)), 10);
                }
            }
        }
        if (S32(pvars, 0x1B8) == 2) {
            if (pick_node) {
                if (S32(pvars, 0x1E8) != 0) {
                    S16(pvars, 0x218) = 1 - U16(pvars, 0x214);
                } else {
                    S16(pvars, 0x218) = U16(pvars, 0x210);
                }
                if (S16(pvars, 0x216) == 1) {
                    dist_first = func_L01_0040E570(&D_001A4BE0.pos, D_L16_001E015C + ((S16(pvars, 0x218) == 0 ? S32(pvars, 0x1F0) : S32(pvars, 0x1FC)) << 8) + 0x10);
                    dist_last = func_L01_0040E570(&D_001A4BE0.pos, D_L16_001E015C + ((S16(pvars, 0x218) == 0 ? S32(pvars, 0x1F8) : S32(pvars, 0x204)) << 8) + 0x10);
                    S16(pvars, 0x21A) = dist_first < dist_last ? 2 : 0;
                } else {
                    S16(pvars, 0x21A) = 2 - U16(pvars, 0x216);
                }
                F32(pvars, 0x250) = S16(pvars, 0x21A) < S16(pvars, 0x216) ? 6.0f : -6.0f;
                F32(pvars, 0x258) = 1.618f;
                S32(pvars, 0x254) = 0;
                if (S16(pvars, 0x218) != 0) {
                    dest_moby = D_L16_001E015C + (S32(path_of(pvars), 0x1FC) << 8);
                } else {
                    dest_moby = D_L16_001E015C + (S32(path_of(pvars), 0x1F0) << 8);
                }
                func_0038D000(pvars + 0x260, pvars + 0x250, dest_moby + 0xC0);
                vec_add_ba(pvars + 0x260, pvars + 0x260, dest_moby + 0x10);
            }
        } else {
            if (pick_node) {
                do {
                    S16(pvars, 0x218) = S32(pvars, 0x1E8) != 0 ? func_00382498(0, 1) : 0;
                    S16(pvars, 0x21A) = func_00382498(0, 2);
                    F32(pvars, 0x250) = func_003824E0(-6.0f, 6.0f);
                    F32(pvars, 0x258) = 1.618f;
                    S32(pvars, 0x254) = 0;
                    same_as_current = 0;
                    if (NODE(pvars, 0x218, 0x21A) == NODE(pvars, 0x210, 0x212) || NODE(pvars, 0x218, 0x21A) == NODE(pvars, 0x214, 0x216)) {
                        same_as_current = 1;
                    }
                    pick_node = same_as_current;
                } while (pick_node);
            }
            if (S16(pvars, 0x218) != 0) {
                dest_moby = D_L16_001E015C + (S32(path_of(pvars), 0x1FC) << 8);
            } else {
                dest_moby = D_L16_001E015C + (S32(path_of(pvars), 0x1F0) << 8);
            }
            func_0038D000(pvars + 0x260, pvars + 0x250, dest_moby + 0xC0);
            vec_add_ba(pvars + 0x260, pvars + 0x260, dest_moby + 0x10);
        }
        if (S32(pvars, 0x1BC) == 2) {
            func_L16_003CBC88(moby, pvars + 0x260, func_0038D160(HX - F32(moby, 0x10), HY - F32(moby, 0x14)), -1);
            if (S32(pvars, 0x190) != 1 && S32(pvars, 0x1B8) == 1) {
                func_L01_004450F0(moby, 7, -1);
            } else if (func_L01_0040E570(moby + 0x10, pvars + 0x260) < 1.0f) {
                if (S32(pvars, 0x190) == 1 || (S32(pvars, 0x190) == 3 && func_00382468(2) != 0)) {
                    func_L01_004450F0(moby, 4, -1);
                } else {
                    func_L01_004450F0(moby, 7, -1);
                }
            }
        } else {
            func_L16_003CBC88(moby, moby + 0x10, F32(moby, 0xF8), -1);
        }
        break;
    case 10:
        if (func_L01_004561B8(moby) != 0) {
            if (S32(pvars, 0x1BC) == 2) {
                func_L01_004450F0(moby, 4, -1);
            } else {
                if (U8(moby, 0x43) != 2) {
                    func_003C3A10(moby, 2, 0, 10);
                }
                S32(pvars, 0x224) = 0;
                S32(pvars, 0x1B0) = 0;
                S32(pvars, 0x1E4) = D_L16_001DE950;
                D_001A73E8[0] = 0;
            }
        }
        if (U8(moby, 0x43) == 2 && U8(moby, 0x42) == U8(moby, 0x43) && (U8(moby, 0x60) & 2)) {
            func_L01_004450F0(moby, 7, -1);
        }
        func_L16_003CBC88(moby, moby + 0x10, F32(moby, 0xF8), -1);
        break;
    case 11:
        if (func_L01_004561B8(moby) != 0) {
            pp11 = (void **)(pvars + 0x1C0);
            for (i11 = 0; i11 < 4; i11++) {
                if (*pp11 != 0) {
                    func_L03_00507030(*pp11);
                    *pp11 = 0;
                }
                pp11++;
            }
            if (S32(pvars, 0x1BC) == 2) {
                if (U8(moby, 0x43) != 9) {
                    func_003C3A10(moby, 9, 0, 7);
                }
            } else if (U8(moby, 0x43) != 13) {
                func_003C3A10(moby, 13, 0, 7);
            }
        }
        S32(pvars, 0x19C) = D_L16_001DFC40 + 2;
        if ((U8(moby, 0x43) == 9 && func_L01_0044E1B8(moby, 32.0f) != 0)
            || (U8(moby, 0x43) == 13 && func_L01_0044E1B8(moby, 25.0f) != 0)) {
            switch (U8(moby, 0x95)) {
            case 1:
                func_L01_004450F0(moby, 2, -1);
            case 2:
                func_L01_004450F0(moby, 5, -1);
            }
        }
        func_L16_003CBC88(moby, moby + 0x10, F32(moby, 0xF8), -1);
        break;
    case 12:
        if (func_L01_004561B8(moby) != 0) {
            pp12 = (void **)(pvars + 0x1C0);
            for (i12 = 0; i12 < 4; i12++) {
                if (*pp12 != 0) {
                    func_L03_00507030(*pp12);
                    *pp12 = 0;
                }
                pp12++;
            }
            if (U8(moby, 0x43) != 14) {
                func_003C3A10(moby, 14, 0, 10);
            }
        }
        if (func_L01_00456250(moby) == 0) {
            D_001A4DBC[0] = 2;
        }
        if ((U8(moby, 0x60) & 2) && U8(moby, 0x42) == U8(moby, 0x43)) {
            S32(moby, 0x48) = 0;
            func_L01_00456230(moby, 1);
        }
        func_L16_003CBC88(moby, moby + 0x10, F32(moby, 0xF8), -1);
        break;
    case 1:
        break;
    }
    func_L16_003CC1A8(moby);
    func_L16_003CBBF0(moby);
}
/* localdecomp:end func_L16_003C9768 */

/* localdecomp:start func_L16_003CB420 */
#include "vu0.h"
extern u8 D_001DE970_sda;
__asm__(".extern D_001DE970_sda, 1");
extern s32 D_001DE96C_sda;
__asm__(".extern D_001DE96C_sda, 4");
extern u8 *D_001E015C_sda;
__asm__(".extern D_001E015C_sda, 4");
typedef struct { u8 pad[0x144]; void *owner; s32 timer; } Manager_003CB420;
extern Manager_003CB420 D_L16_001E2B80;
typedef struct {u8 pad[0x20]; void *source; u8 pad28[8]; f32 damage;} Hit_003CB420;
typedef struct {u8 pad0[0x35C]; void *node; u8 pad1[0x25C0-0x360]; s32 clock; u8 pad2[0x2850-0x25C4]; s32 count;} Hero_003CB420;
typedef struct {
    u8 pad30[48];
    s16 f30;
    u8 pad37[5];
    u8 f37;
    u8 pad40[8];
    f32 f40;
    s16 f44;
    u8 pad57[17];
    u8 f57;
    u8 pad108[176];
    void *f108;
    u8 pad180[116];
    s32 f180;
    s16 f184;
    u8 pad190[10];
    s32 f190;
    u8 pad19c[8];
    s32 f19c;
    f32 f1a0;
    void * f1a4;
    void * f1a8;
    s32 f1ac;
    u8 pad1bc[12];
    s32 f1bc;
    u8 pad1e4[36];
    s32 f1e4;
    u8 pad1f0[8];
    s32 f1f0[3];
    s32 f1fc[3];
    u8 pad20c[4];
    s32 f20c;
    s16 f210;
    s16 f212;
    s16 f214;
    s16 f216;
    s16 f218;
    s16 f21a;
    u8 pad220[4];
    s32 f220;
    s32 f224;
} State_003CB420;
/* Shared upkeep of the Kerwan boss each frame: initializes it, applies hits (with a flinch once
   enough damage has built up), sends it back to an anchor moby when it has strayed far, sets the
   fight phase from its health, shows the boss health bar, and tracks which anchor mobys the hero
   and the boss are on. */
s32 func_L16_003CB420(void *self) {
    extern void func_L16_003CBA28(void *);
    extern Hit_003CB420 *func_L01_00447490(void *, s32, s32);
    extern s32 func_L01_0044CE88(void *);
    extern void func_003C4A40(void *, void *);
    extern s32 func_L01_004450F0(void *, s32, s32);
    extern s32 func_L01_004443E8(void *, s32, s32);
    extern void func_L02_003FB148(s32, s32, f32);
    extern void func_L01_0044ABD0(void *, void *);
    extern void func_L01_0044E820(void *, s32);
    extern void func_L01_00456BD0(void *, s32);
    extern u8 *func_003C4D58(void *);
    u8 *moby = self;
    State_003CB420 *pvars = *(State_003CB420 **)(moby+0x68);
    u8 *e, *collision;
    s32 i, j, best_group, best_index, state, node;
    s32 *path, *path2, *path3, *path4;
    f32 dist, best_dist, health_fraction;
    if (moby[0x20] == 0) func_L16_003CBA28(moby);
    if (!D_001DE970_sda && moby[0x95]) { D_001DE970_sda=1; D_001DE96C_sda++; }
    e=(u8 *)func_L01_00447490(moby,-1,0);
    if (e) {
        if (D_L16_001DFC40 >= pvars->f19c && moby[0x20]!=11 && moby[0x95]!=3 && moby[0x95]!=0) {
            if (((Hit_003CB420 *)e)->source) pvars->f57=func_L01_0044CE88(((Hit_003CB420 *)e)->source);
            pvars->f40-=((Hit_003CB420 *)e)->damage;
            pvars->f19c=D_L16_001DFC40+8;
            pvars->f37=255;
            func_003C4A40(moby,(u8 *)pvars+0x30);
            pvars->f1a0+=((Hit_003CB420 *)e)->damage;
            if (pvars->f1a0 >= (f32)pvars->f44/10.0f) {
                func_L01_004450F0(moby,11,-1);
                pvars->f1a0=-1000.0f;
            }
        }
        moby[0xA8]=255;
    }
    if ((D_L16_001DFC40&31)==(((s32)moby>>8)&31) && moby[0x20]!=8 && moby[0x20]!=9) {
        best_group=-1; best_index=-1; best_dist=1000000.0f;
        for(i=0;i<3;i++) {
            dist=func_L01_0040E570(moby+0x10,D_L16_001E015C+(pvars->f1f0[i]<<8)+0x10);
            if(dist<best_dist) {best_dist=dist;best_group=0;best_index=i;}
            dist=func_L01_0040E570(moby+0x10,D_L16_001E015C+(pvars->f1fc[i]<<8)+0x10);
            if(dist<best_dist) {best_dist=dist;best_group=1;best_index=i;}
        }
        if(best_dist>400.0f) {pvars->f218=best_group;pvars->f21a=best_index;func_L01_004450F0(moby,6,-1);}
    }
    health_fraction=pvars->f40/(f32)pvars->f44;
    if(health_fraction<=0.0f) {
        if(pvars->f1bc==0) {
            if(moby[0x95]!=3) func_L01_004443E8(moby,0x200,3);
            func_L01_004450F0(moby,12,3);
        } else func_L01_004450F0(moby,4,-1);
    }
    if(health_fraction>0.666f) pvars->f190=1; else if(health_fraction>0.333f) pvars->f190=2; else pvars->f190=3;
    if(pvars->f1bc==2) {
        if(pvars->f218) e=D_001E015C_sda+(pvars->f1fc[pvars->f21a]<<8);
        else e=D_001E015C_sda+(pvars->f1f0[pvars->f21a]<<8);
        func_0038D000((u8 *)pvars+0x260,(u8 *)pvars+0x250,e+0xC0);
        vec_add_ba((u8 *)pvars+0x260,(u8 *)pvars+0x260,e+0x10);
    }
    if(((Hero_003CB420 *)&D_001A4BE0)->count<pvars->f220 && pvars->f1e4<=0) pvars->f224=1;
    pvars->f220=((Hero_003CB420 *)&D_001A4BE0)->count;
    if(moby[0x95] && moby[0x95]!=3) {
        func_L02_003FB148(4,0,health_fraction<0.0f?0.0f:health_fraction);
        if(!D_L16_001E2B80.owner) {D_L16_001E2B80.owner=moby;D_L16_001E2B80.timer=0;}
    } else if(D_L16_001E2B80.owner==moby) D_L16_001E2B80.owner=0;
    func_L01_0044ABD0(moby,(u8 *)pvars+0x30);
    if(!pvars->f30) func_L01_0044E820(moby,pvars->f20c);
    func_L01_00456BD0(moby,3);
    qzero((u8 *)pvars+0x2D0);qzero((u8 *)pvars+0x350);
    pvars->f180=((Hero_003CB420 *)&D_001A4BE0)->clock;
    pvars->f184=1;
    if(pvars->f108) pvars->f1a4=pvars->f108;
    if(pvars->f1a4) {
        for(j=0;j<3;j++) {
            if(((Hero_003CB420 *)&D_001A4BE0)->node==D_L16_001E015C+(pvars->f1f0[j]<<8)) {pvars->f214=0;pvars->f216=j;}
            else if(((Hero_003CB420 *)&D_001A4BE0)->node==D_L16_001E015C+(pvars->f1fc[j]<<8)) {pvars->f214=1;pvars->f216=j;}
            if(pvars->f1a4==D_L16_001E015C+(pvars->f1f0[j]<<8)) {pvars->f210=0;pvars->f212=j;}
            else if(pvars->f1a4==D_L16_001E015C+(pvars->f1fc[j]<<8)) {pvars->f210=1;pvars->f212=j;}
        }
        if(pvars->f21a==-1) pvars->f21a=pvars->f212;
        if(pvars->f218==-1) pvars->f218=pvars->f210;
        collision=func_003C4D58(pvars->f1a4);
        if(collision) *(vu0_q *)((u8 *)pvars+0x240)=*(vu0_q *)(collision+0x10);
        if(pvars->f1a8!=pvars->f1a4) {pvars->f1a8=pvars->f1a4;pvars->f1ac=0;}
    }
}
/* localdecomp:end func_L16_003CB420 */
