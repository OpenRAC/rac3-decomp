#include "common.h"

/* localdecomp:start func_L09_00316710 */
typedef int u128_t __attribute__((mode(TI)));
typedef struct VT_316710 {
    void (*f0)(void);
    u8 pad4[0x24];
    void (*f28)(u8 *, s32, s32);
    void (*f2C)(u8 *);
    u8 pad30[0x1C];
    s32 (*f4C)(u8 *);
} VT_316710;
typedef struct Z_316710 {
    u8 objectives_done, report_pending, target_chunk, radar_created;
    u8 pad4[4];
    s32 f8;
    s32 flythrough;
    s32 sinking_mobys[2];
    s32 f18;
    s32 f1C;
    s32 f20;
    s32 chunk_cuboid;
    s32 f28;
    s32 f2C;
    s32 intro_timer;
    s32 f34;
    s32 f38;
    s32 f3C;
    s32 f40;
    s32 f44;
    s32 f48;
    s32 f4C;
    s32 f50;
    s32 music_track_a;
    s32 music_track_b;
    s32 f5C;
    s32 f60;
    u8 f64;
    u8 pad65[7];
    s32 report_progress_flag;
    s32 report_checkpoint_cuboid;
    s32 report_save_offset;
} Z_316710;
typedef struct { u8 pad[0x18]; f32 f18; } F18_316710;
typedef struct { u8 pad[0x6BC]; s32 f6BC; } V_316710;
typedef struct { u8 pad[0x68]; V_316710 *vars; u8 pad6C[0x94]; } M_316710;
typedef struct X_316710 { u8 pad[0x3C]; s16 h3C; u8 pad3E[0xA]; s16 h48; } X_316710;
typedef struct K_316710 { u8 pad[0x18]; u8 intro_seen; u8 all_done; u8 pad1A[2]; u8 objective_done[4]; u8 pad20[0x1D]; u8 f3D; u8 pad3E[0x94]; u8 fD2; } K_316710;

extern s32 D_001D545C;
extern u8 D_001BBC40[];
extern u8 D_001A4C60[];
typedef struct { u8 p0[0x80]; u8 f80[0x10]; u8 f90[0x10]; u8 p_a0[0x25C4 - 0xA0]; s32 f25C4; u8 p25C8[0x2850 - 0x25C8]; s32 f2850; } H_316710;
extern H_316710 D_001A4BE0;
extern K_316710 D_001426E0;
/* D_142BA0 and D_143D70 are spelled as retail's assembly of this function names them (lui %hi(D_142BA0),
 * addiu %lo(D_143D70)); 32 matched files spell D_142BA0 so, among them level 09's L09_004B6B18.c. gcse needs
 * this spelling: hash_expr_1 hashes a SYMBOL_REF by its name ("Different hash values may cause expressions to
 * be recorded in different orders and thus different registers to be used"), pre_delete creates the reaching
 * registers of the four hoisted high halves in bucket order, and global_alloc, for which all four have
 * priority 0 (update_equiv_regs doubles the live length per REG_EQUIV set: 18-20 sets), takes them in regno
 * order: s5, s6, s7, fp. Buckets (of 453): D_142BA0 222, D_L09_001F2EC0 266, D_143D70 426, D_001BBC40 429,
 * retail's order; D_00142BA0 292 and D_00143D70 43 put 142BA0 in s7 and 143D70 in s5. A spelling of an
 * address chosen for what gcse does with it: L31_003480E0.c (D_001A4C60_x). */
/* FAKEMATCH: D_142BA0 (not D_00142BA0) and D_143D70 (not D_00143D70) are spelled for gcse's name hash, which
 * orders the four hoisted highs into retail's registers (see above). */
extern u32 D_142BA0[];
extern s32 D_143D70[]; /* FAKEMATCH: spelling chosen for gcse's name hash (see D_142BA0) */
extern s16 D_001426A0[];
extern X_316710 D_001CCFD0;
extern s32 D_L09_001F2EC0[4];
extern u8 *D_L09_001E009C;
extern u8 *D_L09_001E0180;
extern f32 D_L09_001DF9D0;
extern s32 D_L09_001DFBC0;
extern u8 *D_L09_0016C580[];
extern u8 *D_001DC710;
__asm__(".extern D_001DC710, 4");
__asm__(".extern D_001D98E0, 4");
extern f32 D_001D98E0;
typedef struct { s32 a; s32 b; } S_DFC10;
extern S_DFC10 D_001DFC10;
extern s32 D_001A71A4[];
extern s32 D_001D4C38;
extern s32 D_001A7DD0[];
extern u32 D_001A8090[];
extern u32 D_001A8420[];
extern u32 D_001A8AE0[];
extern u32 D_001A7F28[];
extern u32 D_001A8D08[];
extern s32 D_L09_00236780[4];
extern u8 D_L09_00239C40[];
extern u8 D_001D9870[8];
extern u8 D_001D9880[8];
extern u8 D_001D9890[8];
extern u8 D_001D98A0[8];
extern u8 D_001D98B0[8];
extern u8 D_001D98C0[8];
extern u8 D_001D98D0[8];

extern s32 func_00382380(void *, s32, s32);
extern void func_L01_00445130(u8 *, s32, s32);
extern void func_L01_004450F0(u8 *, s32, s32);
extern void func_L01_00445188(u8 *, u8);
extern void func_L01_004B0EE0(void);
extern s32 func_L01_004561B8(u8 *);
extern void func_L01_00456230(void *, s32);
extern VT_316710 *func_L01_0043B568(s32, s32, s32);
extern s32 func_0038CAD0(void *);
extern void func_L03_003B1DD0(u8 *);
extern void func_L01_003EC9E0(s32);
extern s32 func_L01_003ECA10(s32);
extern s32 func_L01_004AADE8(s32, s32, void *, s32);
extern s32 func_0039EF28(void);
extern f32 func_L01_0040E548(void *, void *);
extern void func_0038D308(void *, void *);
extern void func_003C6680(void *, void *, s32, s32, void *, void *, void *, void *, void *, void *, void *);
extern void func_L01_0043B510(s32);
extern void func_L01_004A3610(void *, void *);
extern s32 func_L01_004BA800(void);
extern void func_L01_0042B068(s32, s32);
extern s32 func_L01_00513EF0(void);
extern void func_L01_0041A5B0(s32, s32);
extern s32 func_L01_00456500(void *, s32);
extern void func_L01_0045F1E8(s32, s32);
extern void func_L09_004C6668(u8 *, f32, s32, s32, s32);
extern void func_L01_004F50C8(void *, void *, s32, s32);
extern void func_L09_003175C8(void);
extern void func_L09_00317798(void);
extern void func_L09_003177B8(void *, void *);

static __inline__ s32 game_bit(s32 n) {
    u32 w = D_142BA0[(u32)n >> 2];
    return (w & (1 << (n & 0x1F))) != 0;
}
/* Update for the moby that runs this level's four-part objective. Its state covers the intro
   flythrough, counting the objectives done, the all-done reward (two mobys sink 20 units) and a
   fade that loads another chunk. It also picks the music by chunk, offers help messages and
   creates or frees the on-screen radar. */
void func_L09_00316710(u8 *obj) {
    Z_316710 *pvars = *(Z_316710 **)(obj + 0x68);
    VT_316710 *vt;
    u8 *arrival_cuboid;
    u8 *pt;
    u8 *q;
    u8 *r;
    s32 chunk;
    s32 i;
    s32 radar_active;
    u8 *done_flag;
    u8 cuboid_position[16] __attribute__((aligned(16)));
    u8 cuboid_rotation[16] __attribute__((aligned(16)));

    if (pvars->chunk_cuboid != -1 && func_00382380(D_001A4C60, pvars->chunk_cuboid, 0) != 0) {
        pvars->target_chunk = 2;
        func_L01_00445130(obj, 5, -1);
    }
    /* States: 0 set up, 1 intro, 2 objectives in progress, 4 finished, 5 fade and load a chunk. */
    switch (obj[0x20]) {
    case 0:
        obj[0x30] = 0xFF;
        D_001DC710 = obj;
        pvars->radar_created = 0;
        pvars->f64 = 0;
        if (pvars->f50 != -1 && (D_001BBC40[pvars->f50 + D_001D545C * 16] & 0x80) == 0)
            func_L01_004B0EE0();
        func_L01_004450F0(obj, 1, -1);
        break;
    case 1:
        if (func_L01_004561B8(obj) != 0) {
            if (pvars->f50 != -1 && (D_001BBC40[pvars->f50 + D_001D545C * 16] & 0x80) == 0)
                func_L01_004B0EE0();
            if (D_001426E0.intro_seen != 0) {
                func_L01_004450F0(obj, 2, -1);
                break;
            }
            pvars->intro_timer = 0x53;
        }
        vt = func_L01_0043B568(0x1ADD, 0, 0x68);
        if (vt->f4C(D_L09_001E009C + (pvars->f60 << 8)) != 0 && (D_001BBC40[pvars->f50 + D_001D545C * 16] & 0x80) != 0 &&
            ((M_316710 *)D_L09_001E009C)[pvars->f60].vars->f6BC == 3)
            vt->f2C(D_L09_001E009C + (pvars->f60 << 8));
        func_L01_00456230(obj, pvars->objectives_done);
        if (pvars->objectives_done == 2) {
            if (D_001426E0.intro_seen == 0) {
                if (func_0038CAD0(&pvars->intro_timer) == 0)
                    break;
                if (pvars->f18 != -1) {
                    func_L03_003B1DD0(D_L09_001E009C + (pvars->f18 << 8));
                    func_L01_003EC9E0(pvars->flythrough);
                    func_L01_004AADE8(0x11, 4, 0, 8);
                    D_001DFC10.b = 0;
                }
                D_001426E0.intro_seen = 1;
                func_0039EF28();
            } else {
                if (func_L01_003ECA10(pvars->flythrough) == 0)
                    break;
                pvars->objectives_done = 0;
                vt = (VT_316710 *)(D_L09_001E0180 + (pvars->f34 << 7));
                D_001DFC10.b = 2;
                if (10000.0f < func_L01_0040E548(D_L09_0016C580[0] + 0x10, (u8 *)vt + 0x30)) {
                    *(u128_t *)(D_L09_0016C580[0] + 0x10) = *(u128_t *)((u8 *)vt + 0x30);
                    *(u128_t *)(D_L09_0016C580[0] + 0xF0) = *(u128_t *)((u8 *)vt + 0x70);
                    func_0038D308(D_L09_0016C580[0] + 0xC0, D_L09_0016C580[0] + 0xF0);
                    D_001D98E0 = *(f32 *)(D_L09_0016C580[0] + 0x18) + 0.4f;
                    func_003C6680(D_L09_0016C580[0], D_L09_00239C40, 0, 0, D_001D98A0, D_001D98B0, D_001D9870, D_001D98D0, D_001D98C0, D_001D9880, D_001D9890);
                }
                func_L01_004450F0(obj, 2, -1);
            }
        }
        break;
    case 2:
        if (func_L01_004561B8(obj) != 0) {
            if (D_001426E0.all_done != 0) {
                for (i = 0; i < 2; i++)
                    ((F18_316710 *)(D_L09_001E009C + (pvars->sinking_mobys[i] << 8)))->f18 = ((F18_316710 *)(D_L09_001E009C + (pvars->sinking_mobys[i] << 8)))->f18 - 20.0f;
                func_L01_004450F0(obj, 4, -1);
                break;
            }
            {
            s32 j;
            done_flag = D_001426E0.objective_done;
            for (j = 0; j < 4; j++) {
                if (*done_flag != 0)
                    pvars->objectives_done++;
                done_flag++;
            }
            }
        }
        if (pvars->f8 != -1 && ((M_316710 *)D_L09_001E009C)[pvars->f8].pad[0x20] == 3) {
            if (pvars->f64 == 0) {
                vt = func_L01_0043B568(0x1ADD, 0, 0x68);
                vt->f28(D_L09_001E009C + (pvars->f60 << 8), 0, 0);
                pvars->f64 = 1;
            }
        } else if (pvars->f64 != 0) {
            vt = func_L01_0043B568(0x1ADD, 0, 0x68);
            vt->f2C(D_L09_001E009C + (pvars->f60 << 8));
            pvars->f64 = 0;
        }
        func_L01_00456230(obj, pvars->objectives_done + 2);
        if (pvars->objectives_done == 4 && pvars->report_pending != 0 && D_001A4BE0.f2850 > 0 && D_001A4BE0.f25C4 != 0x6A && D_001A4BE0.f25C4 != 0x7D) {
            s32 gate_bit = game_bit(0x97);
            if (gate_bit == 0) {
                if (pvars->f1C != -1)
                    func_L01_00456230(D_L09_001E009C + (pvars->f1C << 8), 1);
            } else {
                /* A named lower bound, as in func_L20_003372C8 (LESSONS: "the lower bound is not a
                 * literal at expand time"). Retail tests `gate_bit` again here (beql $v0, $zero). With a
                 * literal (`gate_bit`, `on != 0`, `on == 1`, unsigned `on > 0`), cse1 folds the retest
                 * through the jump equivalence of the first test, or (== 1) keeps a bne against 1.
                 * With the bound in a register, cse1/cse2 cannot fold the set-on-less-than (cse.c
                 * find_comparison_args looks through EQ/NE only), and combine, whose LOG_LINK reaches
                 * the bound's set in this block, makes it a copy of `gate_bit` (nonzero_bits 1). */
                s32 lo = 0;
                if (gate_bit > lo && func_L01_004BA800() == 0) {
                    for (i = 0; i < 2; i++)
                        ((F18_316710 *)(D_L09_001E009C + (pvars->sinking_mobys[i] << 8)))->f18 = ((F18_316710 *)(D_L09_001E009C + (pvars->sinking_mobys[i] << 8)))->f18 - 20.0f;
                    if (pvars->report_progress_flag != -1)
                        func_L01_0043B510(pvars->report_progress_flag);
                    if (*(u8 *)((u8 *)&D_001426E0 + pvars->report_save_offset) == 0) {
                        *(u8 *)((u8 *)&D_001426E0 + pvars->report_save_offset) = 1;
                        func_0039EF28();
                    }
                    pvars->report_progress_flag = -1;
                    pvars->report_checkpoint_cuboid = -1;
                    pvars->report_save_offset = -1;
                    pvars->report_pending = 0;
                    pvars->objectives_done = 0;
                    D_001426E0.all_done = 1;
                    func_0039EF28();
                    func_L01_004A3610(D_001A4C60, D_001A4C60 + 0x10);
                    func_L01_004450F0(obj, 4, -1);
                }
            }
        } else if (pvars->report_pending != 0 && D_001A4BE0.f2850 > 0 && D_001A4BE0.f25C4 != 0x6A && D_001A4BE0.f25C4 != 0x7D) {
            if (pvars->report_progress_flag != -1)
                func_L01_0043B510(pvars->report_progress_flag);
            {
            u8 *b = (u8 *)&D_001426E0;
            done_flag = b + pvars->report_save_offset;
            }
            if (*done_flag == 0) {
                *done_flag = 1;
                func_0039EF28();
            }
            if (pvars->report_checkpoint_cuboid != -1) {
                u8 *checkpoint_cuboid = D_L09_001E0180 + (pvars->report_checkpoint_cuboid << 7);
                func_L01_004A3610(checkpoint_cuboid + 0x30, checkpoint_cuboid + 0x70);
            } else {
                func_L01_004A3610(D_001A4BE0.f80, D_001A4BE0.f90);
            }
            pvars->report_pending = 0;
            pvars->report_progress_flag = -1;
            pvars->report_checkpoint_cuboid = -1;
        }
        break;
    case 3:
        break;
    case 4:
        chunk = D_L09_001F2EC0[0];
        if (chunk == 1) {
            if (func_L01_004561B8(obj) != 0) {
                vt = func_L01_0043B568(0x1ADD, 0, 0x68);
                vt->f28(D_L09_001E009C + (pvars->f60 << 8), 2, 0);
                break;
            }
            if (D_L09_001F2EC0[0] == chunk)
                break;
        }
        func_L01_004450F0(obj, 4, -1);
        break;
    case 5:
        if (func_L01_004561B8(obj) != 0)
            obj[0xBC] = 0;
        if (obj[0xBC] == 0) {
            if (1.0f <= D_L09_001DF9D0) {
                D_L09_001DF9D0 = 1.5f;
                obj[0xBC] = obj[0xBC] + 1;
                if (pvars->target_chunk == 0) {
                    r = D_L09_001E0180 + (pvars->f28 << 7);
                    *(u128_t *)cuboid_position = *(u128_t *)(r + 0x30);
                    *(u128_t *)cuboid_rotation = *(u128_t *)(r + 0x70);
                } else {
                    r = D_L09_001E0180 + (pvars->f2C << 7);
                    *(u128_t *)cuboid_position = *(u128_t *)(r + 0x30);
                    *(u128_t *)cuboid_rotation = *(u128_t *)(r + 0x70);
                }
                func_L01_0042B068(pvars->target_chunk, 0);
                vt = func_L01_0043B568(0x1A5B, 0, 4);
                if (vt != 0) {
                    func_L01_0043B510(pvars->f38);
                    arrival_cuboid = D_L09_001E0180 + (pvars->f2C << 7);
                    func_L01_004A3610(arrival_cuboid + 0x30, arrival_cuboid + 0x70);
                    vt->f0();
                }
            } else {
                D_L09_001DF9D0 = D_L09_001DF9D0 + 0.060000002f;
            }
        } else {
            D_L09_001DF9D0 = D_L09_001DF9D0 - 0.060000002f;
            if (D_L09_001DF9D0 <= 0.0f) {
                D_L09_001DF9D0 = 0.0f;
                func_L01_004450F0(obj, obj[0x94], -1);
            }
        }
        break;
    }
    /* Outside state 5 the phase byte (+0xBC) follows the loaded chunk: phase 1 in chunk 2, phase
       2 in chunk 1. */
    switch (obj[0xBC]) {
    case 0:
        if (D_L09_001F2EC0[0] == 1)
            func_L01_00445188(obj, 2);
        else if (D_L09_001F2EC0[0] == 2)
            func_L01_00445188(obj, 1);
        break;
    case 1:
        if ((D_001CCFD0.h3C == -1 ? D_001CCFD0.h48 : D_001CCFD0.h3C) != pvars->music_track_a)
            func_L01_0045F1E8(pvars->music_track_a, -1);
        if (D_L09_001F2EC0[0] == 1)
            func_L01_00445188(obj, 2);
        break;
    case 2:
        if (((D_001CCFD0.h3C == -1 ? D_001CCFD0.h48 : D_001CCFD0.h3C) != pvars->music_track_b) && D_001426E0.f3D == 0) {
            func_L01_0045F1E8(pvars->music_track_b, -1);
        } else if (((D_001CCFD0.h3C == -1 ? D_001CCFD0.h48 : D_001CCFD0.h3C) != pvars->music_track_a) && D_001426E0.f3D != 0) {
            func_L01_0045F1E8(pvars->music_track_a, -1);
        }
        if (D_L09_001F2EC0[0] == 2)
            func_L01_00445188(obj, 1);
        break;
    }
    if (D_001BBC40[pvars->f50 + D_001D545C * 16] & 0x80) {
        if (D_L09_001DFBC0 < 5) {
            D_001426E0.fD2 = D_001426E0.fD2 | 1;
            func_0039EF28();
        }
    }
    if (D_001BBC40[pvars->f38 + D_001D545C * 16] & 0x80) {
        D_001426E0.fD2 = D_001426E0.fD2 | 2;
        func_0039EF28();
    }
radar_active = 1; if (D_L09_001F2EC0[0] != 2 || D_001426E0.f3D != 0 || D_001A71A4[0] == 0x74 || (D_142BA0[0x25] & 0x400000) == 0 || func_L01_004BA800() != 0) radar_active = 0;
    if (radar_active) {
        if (pvars->radar_created == 0) {
            func_L09_003175C8();
            pvars->radar_created = 1;
        }
        func_L09_003177B8(obj, pvars);
        if ((D_001A8090[0] & (1 << D_001D545C)) == 0)
            func_L01_0041A5B0(0xB91, 0x34);
    } else if (pvars->radar_created != 0) {
        func_L09_00317798();
        pvars->radar_created = 0;
    }
    if (D_143D70[D_001D545C] == 3 && func_L01_00513EF0() == 0 && (u32)((D_001D4C38 * 5 + 2) / 6 - D_001A7DD0[0]) > 0x2BF20 &&
        (D_001A8420[0] & (1 << D_001D545C)) == 0)
        func_L01_0041A5B0(0xCD7, 0x80);
    if (D_143D70[D_001D545C] == 5 && D_001426A0[0] < 2 && (D_001A8AE0[0] & (1 << D_001D545C)) == 0)
        func_L01_0041A5B0(0x140E, 0x110);
    if (pvars->f5C != -1 && func_L01_00456500(D_001A4C60, pvars->f5C) != 0 && (D_001A7F28[0] & (1 << D_001D545C)) == 0)
        func_L01_0041A5B0(0xB42, 0x16);
    if ((D_142BA0[0x26] & 0x1000000) != 0 && func_L01_004BA800() == 0 && (D_001A8D08[0] & (1 << D_001D545C)) == 0)
        func_L01_0041A5B0(0x169B, 0x13E);
    if (pvars->f38 != -1 && (D_001BBC40[pvars->f38 + D_001D545C * 16] & 0x80) != 0) {
        vt = (VT_316710 *)(D_L09_001E0180 + (pvars->f3C << 7));
        pt = D_L09_001E0180 + (pvars->f40 << 7);
        func_L09_004C6668(pt + 0x30, *(f32 *)(pt + 0x78), pvars->f44, pvars->f48, pvars->f4C);
        if (D_L09_001DFBC0 < 5) {
            if (D_L09_00236780[0] == 0) {
                if (D_L09_001F2EC0[0] != 2)
                    func_L01_0042B068(2, 0);
                func_L01_004F50C8((u8 *)vt + 0x30, (u8 *)vt + 0x70, 0, 1);
            }
        }
        pvars->f38 = -1;
    }
}
/* localdecomp:end func_L09_00316710 */

/* localdecomp:start func_L09_00317588 */
/* Adds one to the count in the first pvar byte of the objective moby. */
void func_L09_00317588(void *moby) {
    u8 *pvars;

    pvars = *(u8 **)((u8 *)moby + 0x68);
    *pvars += 1;
}
/* localdecomp:end func_L09_00317588 */

/* localdecomp:start func_L09_003175A0 */
/* Reports an objective to the objective moby: marks a report pending and records the checkpoint
   cuboid, progress flag and save-byte offset for its update to apply. Returns 4 minus the number
   done so far. */
s32 func_L09_003175A0(void *moby, s32 checkpoint_cuboid, s32 progress_flag, s32 save_offset) {
    void *pvars;

    pvars = *(void **)((u8 *)moby + 0x68);
    *(s8 *)((u8 *)pvars + 1) = 1;
    *(s32 *)((u8 *)pvars + 0x70) = checkpoint_cuboid;
    *(s32 *)((u8 *)pvars + 0x6C) = progress_flag;
    *(s32 *)((u8 *)pvars + 0x74) = save_offset;
    return 4 - (*(u8 *)pvars);
}
/* localdecomp:end func_L09_003175A0 */
