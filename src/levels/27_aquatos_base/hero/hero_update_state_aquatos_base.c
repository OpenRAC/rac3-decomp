#include "common.h"

/* localdecomp:start func_L27_004CA9C8 */
/* func_L27_004CA9C8: the hero's per-frame state machine, small variant (family A1 root,
   docs/contributing/large-function-families.md), a 178-way switch on the state at
   D_001A4BE0+0x25C4.  21992 bytes, one function, one prologue/epilogue.

   PROVENANCE.  Ported from the matched A1 root src/levels/08_aquatos/L08_004D6580.c (which
   matches retail byte for byte) by aligning the two level-27/level-08 retail bodies: they are
   0.991 the same instruction stream (retail-to-retail: L27 has 44 instructions L08 lacks and
   lacks 50 L08 has).  tools/align.py + tools/relmap.py in the scratch directory produced the
   name map; tools/port.py + tools/port2.py applied it.  What had to change beyond the names:

   - Group 0x00/0x01/... (0x4CAA48): L08 starts it with an `if (b[0x25EA]) func_004BBAE0(0xF,0x1E);`
     that level 27 does not have.
   - Case 0x02/0x75 (0x4CD378): L08 starts it with the `flag`/`b[0x1476]`/`b[0x25EA]` lead-in
     (0xB0 bytes) that level 27 does not have; level 27 starts at the `h[0x1434]` test.
   - Cases 0x6A (0x4CF108) and 0x7D (0x4CF180) exist only in level 27; both were written from
     the level-27 asm in the surrounding style `(s32)D_001A4BE0 + 0xF0`.
   - Two data symbols resolve to another base than the address splat prints at the use site:
     the hero tunables array is D_001DBD84[] (the `%hi` at the reference is 8 higher), and the
     level-27 object that L08 names D_L08_001E1D58 is D_001E1698 (its uses are +0x368 / -0x368
     around it, i.e. 0x001E1A00 and 0x001E1688).

   BUILD NEEDS (repo files, not edited here):
   - config/levels/text_parts.txt:1632 needs "@ps2as -mvu0-use-vf0-vf2" added (whole file):
     @ps2as because retail builds every float constant inline lui/ori/mtc1 and leaves the $gp
     loads in delay slots (the default assembler gives 4959 diff, the GNU as 4960); the VU0 flag
     because include/vu0.h's helpers use "j" (without it cc1 fails: vf17 spilled for VU_REGS).
   - config/levels/divs_nops.txt:38 currently reads "2 0 2 0 0 2 0 1 0 2 0 2" and must read
     "2 0 2 0 0 2 0 0 0 2 0 2": the 8th div.s follows an mtc1 directly, and Ps2EeAs adds that
     mtc1-hazard nop itself (Matching-Patterns, "div.s right after mtc1 under @ps2as"), so the
     table entry is retail's count (1) minus one.  With the wrong entry the check reports 3210
     diff through a one-word shift from 0x4CB390 on.
   - include/vu0.h: qzero() 19 times (the `sq $0` stores), fabs_asm() 19 times (every abs.s),
     vec_sub_ab/ba and vec_add_ab/ba (28 VU0 triples).  No other asm, no volatile, no #define.
   - The level's hero tunables are one small-data array, D_001DBD84[] (docs/build/globals.md).
   Notes carried from the L08 file (still true here):
   - Callee prototypes with the float parameters where the original had them.  The EABI gives
     ints and floats their own registers, so the order is invisible to the callee, but the caller
     loads its argument registers in prototype order, which is what the scheduler keeps on ties:
     func_0041E820 (ptr, f, ptr, int, f, f, int, int, int; as src/levels/shared/L01_004463D0.c
     declares it), func_003D4D00 (ptr, int, f, ptr, int; as src/levels/01_veldin/L01_003B8190.c),
     func_0041E800 (ptr, ptr, int, f, ptr), func_0043F380 (ptr, ptr, f, f, int) and
     func_004207F8 (ptr, f, ptr, f, f, f, int).
   - qzero() as a macro (include/vu0.h): two identical `qzero(p); break;` case tails stay apart.
   - Statement order where sched2 emits independent stores in reverse (0x14, 0x2, 0x32, 0x80),
     a fresh local where a reused variable pinned a register (0x13, 0x35, 0x40), and duplicated
     tail statements where retail cross-jumps them (0x66). */
typedef int u128_t __attribute__((mode(TI)));
typedef union { u8 b[0x2600]; s8 c[0x2600]; s16 h[0x1300]; u16 uh[0x1300]; s32 i[0x980]; u32 u[0x980]; f32 f[0x980]; void *ptr[0x980]; long d[0x4C0]; u128_t q[0x260]; } Hero;
typedef struct { s32 x0[7]; s32 x1C; u8 x20[0xC0]; } LevelInfo;
typedef struct { s32 w[11]; } Rec2C;
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4;
extern void func_0041E820(s32, f32, s32, s32, f32, f32, s32, s32, s32);
extern void func_004C7210(void);
extern Hero *D_001D52FC;
extern u8 D_001A30B0[];
extern char D_001A4BE0[];
extern char D_001A4CD0[];
extern char D_001A7C10[];
extern u8 D_001A7F08[];
extern u32 D_001D4C38;
extern s32 D_001D545C;
extern u8 D_00142CAD[];
extern u8 D_001439F4[];
extern u8 D_00142CBA[];
extern s32 D_001D673C;
extern s32 D_001DE8C0;
extern s32 D_001DFD90;
extern s32 D_001DFD98;
extern u8 D_001E1680[];
extern u8 D_001E1698[];
extern u8 D_001EC440[];
extern u8 D_002F6CC0[];
extern Rec2C D_002F8A50[];
extern u8 D_002F8D70[];
extern s32 func_003D3CB0(s32, s32, s32, s32, s32);
extern s32 func_003D4D00(s32, s32, f32, s32, s32);
extern s32 func_0038CAD0(s32);
extern s32 func_0038CB00(s32);
extern void func_004C9A80(f32);
extern void func_0038D000(s32, s32, s32);
extern void func_0038CE20(s32, s32, f32);
extern void func_0038CE90(s32, s32, s32);
extern f32 func_0038CEA8(s32);
extern f32 func_0038CED8(s32);
extern f32 func_0038CF38(s32, s32);
extern f32 func_0038CF00(s32, s32);
extern void func_0038CF68(s32, s32, f32);
extern void func_0038CFB8(s32, s32, f32);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern f32 func_0038D160(f32, f32);
extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038DB00(f32, f32);
extern f32 func_0038DBA0(f32, f32);
extern void func_003C2F58(s32, s32, s32);
extern s32 func_00382468(s32);
extern s32 func_00382498(s32, s32);
extern f32 func_003824E0(f32, f32);
extern void func_0041E800(s32, s32, s32, f32, s32);
extern void func_0041EB10(s32, s32, s32, s32, s32, f32);
extern f32 func_003C4138(s32, f32, f32);
extern f32 func_00420370(s32, s32, f32, f32, f32, f32);
extern f32 func_00420410(s32, s32, s32, f32, f32, f32);
extern f32 func_004206B0(s32, f32, f32);
extern void func_00420760(s32, s32, f32, f32);
extern f32 func_004207F8(s32, f32, s32, f32, f32, f32, s32);
extern s32 func_003C4B50(s32);
extern void func_003C4BB0(s32, f32);
extern void func_00382760(s32, f32, f32, f32);
extern s32 func_0043F380(s32, s32, f32, f32, s32);
extern void func_003A4F28(s32);
extern void func_0049CCB8(s32, s32, void *, f32, f32, f32, f32);
extern void func_004BB2C8(s32, s32, f32);
extern void func_004BB3C8(f32, f32, f32, f32);
extern f32 func_004BB4C8(s32, s32);
extern void func_004BB628(f32, f32, f32);
extern void func_004BBAE0(s32, s32);
extern void func_004BBBD8(s32, s32);
extern void func_004BBDB8(s32, s32);
extern void func_004BBFA0(s32, s32, s32);
extern void func_004BC250(s32, s32, s32);
extern void func_004BC480(f32, f32);
extern void func_004BC498(f32, f32);
extern void func_004BC4B0(f32, f32);
extern void func_004BC4C8(f32, f32);
extern void func_004BD870(void);
extern s32 func_004BEA50(s32);
extern s32 func_004373F0(s32, s32, s32, s32);
extern void func_004D1568(s32, s32);
extern void func_004CA618(void);
extern void func_004CA340(void);

extern void func_004C3B20(void);
extern s32 func_004C3F18(f32);
extern void func_004C3F70(f32, s32);
extern void func_004C42C8(void);
extern void func_004C4368(f32, f32, f32);
extern void func_004C44A0(s32, f32, f32, f32);
extern void func_004C4590(void);
extern void func_004C47F8(f32, f32);
extern void func_004C4848(f32);
extern void func_004C4908(s32);
extern void func_004C4938(void);
extern void func_004C5BC0(f32, f32);
extern f32 func_004C5C58(s32);
extern void func_004C67B0(f32);
extern void func_004C6BC0(void);
extern void func_004C7BD0(f32, f32, f32);
extern void func_004C81B8(void);
extern void func_004C8F30(void);
extern void func_004C9290(void);
extern f32 func_004C9B40(s32, s32);
extern s32 func_004C9B90(s32, s32);
extern void func_004C9C38(s32, s32, s32);
extern s32 func_004CA000(f32, f32, f32);
extern s32 func_004E02C8(s32);
extern void func_004D5780(void);
extern s32 func_004D7448(void);
extern void func_004DE428(s32, s32, f32);
extern void func_004DF7F0(s32, s32, f32);
extern void func_004DF9D0(s32, s32, f32, f32, f32);
extern void func_004DFA40(s32, s32, f32);
extern void func_004DFA60(s32, s32, f32);
extern void func_004DFB68(s32, s32, f32);
extern void func_004DFC08(s32, s32);
extern f32 func_004DFCF0(s32);
extern f32 func_004DFD98(s32);
extern void func_004DFDF0(s32, s32, f32);
extern void func_004DFE70(s32, s32, f32);
extern s32 func_003CC0E0(s32, s32);
extern s32 func_003E7DA0(s32, s32, f32);
extern void func_00426510(s32, s32);
extern void func_00427CE8(s32, s32, f32, f32, f32);
extern f32 func_00437520(s32, s32);
extern s32 func_004BE168(s32, s32, s32);
extern f32 D_002F2380[];
extern f32 D_001DBD84[] __attribute__((section(".sdata")));
extern s32 D_001D66B0[2];
extern f32 func_0038CE68(s32, s32);
extern void func_004C81B8(void);
extern void func_004C8F30(void);

extern f32 D_001DA540[];
extern s32 func_004B6260(s32);
extern void func_004C4A78(s32);

#include "vu0.h"

void func_L27_004CA9C8(void) {
    f32 point[4] __attribute__((aligned(16)));
    f32 work_vec[4] __attribute__((aligned(16)));
    f32 offset_vec[4] __attribute__((aligned(16)));
    f32 damage_record[4] __attribute__((aligned(16)));
    f32 side_vec[4] __attribute__((aligned(16)));
    f32 side_point[4] __attribute__((aligned(16)));
    f32 hang_to_lip[4] __attribute__((aligned(16)));
    s32 stat_time;
    s32 speed_cap;

    s32 substate_before;
    s32 sequence_before;
    f32 turn_anim_rate;
    f32 decel_scale;
    f32 pitch_target;
    f32 stop_frames;
    f32 decel;
    s32 turn_sequence;
    s32 intended_vel;
    u32 state_now;
    u32 state_after;
    u8 sequence;
    void* body_moby;
    void* body_moby_before;

    substate_before = ((Hero *)D_001A4BE0)->i[0x25C8/4];
    body_moby_before = ((Hero *)D_001A4BE0)->ptr[0x25C0/4];
    sequence_before = (s32) (*(u8 *)((u8 *)(body_moby_before) + 0x43));
    switch (((Hero *)D_001A4BE0)->u[0x25C4/4]) {                              /* switch 1 */
    case 0x0:
    case 0x1:
    case 0x3:
    case 0x4:
    case 0x1C:
    case 0x1D:
    case 0x1E:
    case 0x39:
    case 0x72:
    case 0x74:
    case 0x82:
        func_004C5BC0(0.5f, 0.040000003f);
        func_004CA000(3.7f, 0.0f, 0.35f);
        func_004C3F70(1.0f, 0);
        state_now = ((Hero *)D_001A4BE0)->u[0x25C4/4];
        if ((state_now == 1) || (state_now == 0x1D)) {
            if (((Hero *)D_001A4BE0)->b[0x25E5] != 0) {
                (*(u128_t*)point) = 0;
                point[0] = 1.0f;
                func_0038D000((s32) (((void*)D_001A4BE0) + 0x190), (s32)((u128_t*)point), (s32)&D_001E1698[0x368]);
                ((Hero *)D_001A4BE0)->f[0x1A0/4] = ((Hero *)D_001E1698)->f[0];
                func_004C44A0(0, 1.44f, 0.0f, 3.4906588f);
                if ((((Hero *)D_001A4BE0)->b[0x25EC] != 0) && (((Hero *)D_001A4BE0)->i[0x1B8/4] == 100)) {
                    if (((Hero *)D_001A7C10)->uh[0xD8/2] < 0xFFFF) {
                        ((Hero *)D_001A7C10)->uh[0xD8/2]++;
                    }
                    stat_time = ((s32)D_001D4C38 * 5 + 2) / 6;
                    if (((Hero *)D_001A7C10)->u[0xDC/4] < stat_time) {
                        ((Hero *)D_001A7C10)->u[0xDC/4] = stat_time;
                    }
                    ((Hero *)D_001A7C10)->u[0xE0/4] = ((Hero *)D_001A7C10)->u[0xE0/4] | (1 << D_001D545C) | 0x80000000;
                }
            }
        }
        if (((Hero *)D_001A4BE0)->u[0x25C4/4] == 3) {
            if (func_004D7448() != 0) {
                break;
            }
        }
        if (((Hero *)D_001A4BE0)->u[0x25C4/4] == 4) {
            if ((((Hero *)D_001A4BE0)->f[0x2838/4] > 0.2f) || (sequence = (*(u8 *)((u8 *)(((Hero *)D_001A4BE0)->ptr[0x25C0/4]) + 0x43)), (sequence == 0xE)) || (sequence == 0xF)) {
                if (((Hero *)D_001A4BE0)->u[0x25C4/4] == 4) {
                    func_004C44A0(0, 0.0028800003f, 0.10080001f, 0.19896755f);
                }
                if (fabs_asm(((Hero *)D_001A4BE0)->f[0x1A4/4]) > 0.0069813174f) {
                    turn_sequence = ((Hero *)D_001A4BE0)->f[0x1A4/4] < 0.0f;
                    turn_sequence += 0xE;
                    if ((*(u8 *)((u8 *)(((Hero *)D_001A4BE0)->ptr[0x25C0/4]) + 0x43)) != turn_sequence) {
                        func_004DE428(turn_sequence, 0, 4.0f);
                    }
                    turn_anim_rate = fabs_asm(((Hero *)D_001A4BE0)->f[0x1A4/4]) * 5.0f / 6.0f / 0.06632252f;
                    ((Hero *)D_001A4BE0)->f[0xC00/4] = turn_anim_rate;
                    if (turn_anim_rate < 0.55f) {
                        ((Hero *)D_001A4BE0)->f[0xC00/4] = 0.55f;
                    }
                    if (((Hero *)D_001A4BE0)->f[0xC00/4] > 2.5f) {
                        ((Hero *)D_001A4BE0)->f[0xC00/4] = 2.5f;
                    }
                } else if (((Hero *)D_001A4BE0)->f[0x1A4/4] == 0.0f) {
                    if ((*(u8 *)((u8 *)(((Hero *)D_001A4BE0)->ptr[0x25C0/4]) + 0x43)) != 0xD) {
                        func_004DE428(0xD, 0, 6.0f);
                    }
                }
            }
        }
            state_after = ((Hero *)D_001A4BE0)->u[0x25C4/4];
            ((Hero *)D_001A4BE0)->f[0x1B0/4] = 0.0f;
            if (state_after == 3) {
                decel_scale = ((Hero *)D_001A4BE0)->f[0x17C/4] + 1.0f;
                if (decel_scale > 1.0f) {
                    decel_scale = 1.0f;
                }
                body_moby = ((Hero *)D_001A4BE0)->ptr[0x25C0/4];
                decel = decel_scale * 0.0108f;
                ((Hero *)D_001A4BE0)->f[0x282C/4] = decel;
                if ((*(u8 *)((u8 *)(body_moby) + 0x42)) == (*(u8 *)((u8 *)(body_moby) + 0x43))) {
                    stop_frames = ((Hero *)D_001A4BE0)->f[0x174/4] / decel;
                    if ((stop_frames > 4.0f) && ((f32) (*(u8 *)((u8 *)(body_moby) + 0x41)) < 5.5f)) {
                        func_004BB3C8(13.0f, stop_frames, 0.5f, -1.0f);
                        if (((Hero *)D_001A4BE0)->f[0xC00/4] > 1.1f) {
                            ((Hero *)D_001A4BE0)->f[0xC00/4] = 1.1f;
                        }
                    } else if ((f32) (*(u8 *)((u8 *)(((Hero *)D_001A4BE0)->ptr[0x25C0/4]) + 0x41)) > 6.5f) {
                        ((Hero *)D_001A4BE0)->f[0xC00/4] = 1.0f;
                    }
                }
            } else {
                decel = (state_after == 4) ? 0.0108f : 0.007080001f;
            }
            func_004C47F8(0.0f, decel);
            qzero((V4 *)(D_001A4BE0 + 0xF0));
            func_004C9A80(decel);
            if ((((Hero *)D_001A4BE0)->b[0x1479] != 0) && (D_00142CAD[0] != 0)) {
                intended_vel = (s32)(D_001A4BE0 + 0xF0);
                if (((Hero *)D_001A4BE0)->f[0x33C/4] > 0.2f) {
                    func_004DF7F0(intended_vel, intended_vel + 0x30, 0.0088f);
                } else {
                    func_004DF7F0((s32)(D_001A4BE0 + 0xF0), (s32)(D_001A4BE0 + 0xF0), 0.0216f);
                    if (((Hero *)D_001A4BE0)->i[0x35C/4] != 0) {
                        *(u128_t *)(&((Hero *)D_001A4BE0)->q[0x80/16]) = *(u128_t *)(&((Hero *)D_001A4BE0)->q[0x2F0/16]);
                        ((Hero *)D_001A4BE0)->f[0x33C/4] = 0.0f;
                        ((Hero *)D_001A4BE0)->h[0x36E/2] = 0;
                    }
                }
            } else {
                func_004C4A78(0);
                if (((Hero *)D_001A4BE0)->h[0x36E/2] == 0) {
                    func_004DF7F0((s32) ((void*)D_001A4BE0) + 0xF0, (s32) ((void*)D_001A4BE0) + 0xF0, 0.0216f);
                } else {
                    func_004DF7F0((s32) ((void*)D_001A4BE0) + 0xF0, (s32) ((void*)D_001A4BE0) + 0x130, 0.010000001f);
                    func_004C4938();
                }
            }
        break;
    /* States 0x32 to 0x34 are the underwater ones: Square and Cross set the pitch, and bubbles
       come off the hero on a random timer. */
    case 0x32:
    case 0x33:
    case 0x34:
        {
        f32 pitch_rate_cap;
        s32 swim_state;
        f32 swim_speed;
        f32 max_pressure;
        f32 stroke_speed;
        f32 old_pitch;
        f32 pitch_change;
        f32 move_pitch;
        f32 roll_target;
        s32 bubble_wait_min;
        s32 bubble_wait_max;
        s32 tA2;
        void *back_moby;
        s32 i;
        if (((Hero *)D_001A4BE0)->u[0x25C4/4] == 0x34) {
            if (((Hero *)D_001A4BE0)->i[0x1B8/4] >= 0x3B) {
                (*(u16*)&D_001A7F08) = 0xFFFF;
            }
            func_004C9C38(5, (s32) ((Hero *)D_001A4BE0)->ptr[0x25C0/4], 0xF);
            func_003CC0E0(0x16, 0);
        } else {
            {
            s32 sound_slot = ((Hero *)D_001A4BE0)->i[0x27A0/4];
            if (sound_slot != -1) {
                u8 *sound_entry = (u8 *)D_001A30B0 + (sound_slot << 7);
                if (*(void **)(sound_entry + 0xDC) == ((Hero *)D_001A4BE0)->ptr[0x25C0/4]) {
                    if (*(u8 *)(sound_entry + 0xD0) != 0) {
                        func_003A4F28(sound_slot);
                    }
                }
            }
            }
            ((Hero *)D_001A4BE0)->i[0x27A0/4] = -1;
        }
        if (((Hero *)D_001A4BE0)->h[0x9CA/2] != 0) {
            s32 effect_level;
            func_0038CB00((s32) (((void*)D_001A4BE0) + 0x9CA));
            effect_level = (s32) ((u16) ((Hero *)D_001A4BE0)->h[0x9CA/2] << 0x10) >> 0x12;
            func_004BBFA0((effect_level >= 9) ? 8 : effect_level, 0, 0);
        }
        if ((((Hero *)D_001A4BE0)->u[0x25C4/4] == 0x32) && (((Hero *)D_001A4BE0)->i[0xC0C/4] == 0)) {
            f32 anim_frame = ((Hero *)D_001A4BE0)->f[0xC18/4];
            if (anim_frame > 0.0f) {
                if (anim_frame < 10.0f) {
                    func_004BBFA0(4, 1, 0);
                }
            }
        }
        if (((Hero *)D_001A4BE0)->u[0x25C4/4] == 0x33) {
            if (((Hero *)D_001A4BE0)->i[0x25D0/4] == 0x34) {
                s32 state_frames = ((Hero *)D_001A4BE0)->i[0x1B8/4];
                if (state_frames < 0xC) {
                    func_004BBFA0(((s32) (0x11 - state_frames) / 3) + 1, 1, 0);
                }
            }
        }
        {
        s32 substate_now = ((Hero *)D_001A4BE0)->i[0x25C8/4];
        if (substate_now == 1) {
            s32 dash_frames;
            if (((Hero *)D_001A4BE0)->i[0x1B8/4] == substate_now) {
                func_004BC250(3, 0x10, 0);
                if (D_001DFD90 != 0) {
                    func_0049CCB8(D_001DFD90, D_001DFD98, 0, ((Hero *)D_001A4BE0)->f[0x80/4], ((Hero *)D_001A4BE0)->f[0x84/4], 0.4f, -0.3f);
                }
                ((Hero *)D_001A4BE0)->h[0x9CA/2] = 0x3A;
            }
            dash_frames = ((Hero *)D_001A4BE0)->i[0x9A0/4] + 1;
            ((Hero *)D_001A4BE0)->i[0x9A0/4] = dash_frames;
            if (dash_frames >= 0x22) {
                ((Hero *)D_001A4BE0)->i[0x25C8/4] = 0;
            }
        }
        }
        {
        f32 x128;
        f32 x12C;
        pitch_target = 0.0f;
        pitch_rate_cap = 0.013962635f;
        if (D_001D52FC->f[0x128/4] < D_001D52FC->f[0x12C/4]) {
            max_pressure = D_001D52FC->f[0x12C/4];
        } else {
            max_pressure = D_001D52FC->f[0x128/4];
        }
        pitch_rate_cap += max_pressure * 0.010471976f;
        if (((D_001D52FC->d[0x1A0/8] & 0xC0) == 0x80) || (((Hero *)D_001A4BE0)->i[0x25C8/4] == 1)) {
            pitch_target = D_001D52FC->f[0x12C/4] * 1.5f;
            if (pitch_target > 1.0f) {
                pitch_target = 1.0f;
            }
            if (pitch_target < 0.2f) {
                pitch_target = 0.2f;
            }
            if (D_001D52FC->i[0x1DC/4] != 0x79) {
                s32 square_frames = ((Hero *)D_001A4BE0)->uh[0x9C2/2] + 1;
                ((Hero *)D_001A4BE0)->uh[0x9C0/2] = 0;
                pitch_target = (f32) (s16) square_frames * 0.5f / 17.0f + 0.5f;
                ((Hero *)D_001A4BE0)->uh[0x9C2/2] = square_frames;
                if (pitch_target > 1.0f) {
                    pitch_target = 1.0f;
                }
            }
            if ((((Hero *)D_001A4BE0)->i[0x25C8/4] == 1) && (pitch_target < 0.35f)) {
                pitch_target = 0.35f;
            }
            pitch_target = pitch_target * 1.3613569f;
        } else if (D_001D52FC->i[0x1A0/4] & 0x40) {
            pitch_target = D_001D52FC->f[0x128/4] * 1.5f;
            if (pitch_target > 1.0f) {
                pitch_target = 1.0f;
            }
            if (pitch_target < 0.2f) {
                pitch_target = 0.2f;
            }
            if (D_001D52FC->i[0x1DC/4] != 0x79) {
                s32 cross_frames = ((Hero *)D_001A4BE0)->uh[0x9C0/2] + 1;
                ((Hero *)D_001A4BE0)->uh[0x9C2/2] = 0;
                ((Hero *)D_001A4BE0)->uh[0x9C0/2] = cross_frames;
                pitch_target = (f32) (s16) cross_frames * 0.5f / 17.0f + 0.5f;
                if (pitch_target > 1.0f) {
                    pitch_target = 1.0f;
                }
            }
            pitch_target = pitch_target * -1.3613569f;
        } else {
            ((Hero *)D_001A4BE0)->uh[0x9C0/2] = 0;
            ((Hero *)D_001A4BE0)->uh[0x9C2/2] = 0;
        }
        }
        if (D_001D52FC->i[0x1A0/4] & 0x40) {
            ((Hero *)D_001A4BE0)->uh[0x9CE/2]++;
            if (D_001D52FC->f[0x128/4] > 0.75f) {
                s32 hard_press_frames = ((Hero *)D_001A4BE0)->uh[0x9CC/2] + 1;
                ((Hero *)D_001A4BE0)->uh[0x9CC/2] = hard_press_frames;
                if ((s16) hard_press_frames >= 0x4C) {
                    if (((Hero *)D_001A7C10)->uh[0x84/2] < 0xFFFF) {
                        ((Hero *)D_001A7C10)->uh[0x84/2]++;
                    }
                }
                stat_time = ((s32)D_001D4C38 * 5 + 2) / 6;
                if (((Hero *)D_001A7C10)->u[0x88/4] < stat_time) {
                    ((Hero *)D_001A7C10)->u[0x88/4] = stat_time;
                }
                ((Hero *)D_001A7C10)->u[0x8C/4] = ((Hero *)D_001A7C10)->u[0x8C/4] | (1 << D_001D545C) | 0x80000000;
            } else {
                ((Hero *)D_001A4BE0)->uh[0x9CC/2] = 0;
            }
        } else {
            ((Hero *)D_001A4BE0)->uh[0x9CE/2] = 0;
            ((Hero *)D_001A4BE0)->uh[0x9CC/2] = 0;
        }
        if (D_001D52FC->i[0x1A4/4] & 0x40) {
            if ((D_001DE8C0 - ((Hero *)D_001A4BE0)->i[0x9D4/4]) < 0x3A) {
                ((Hero *)D_001A4BE0)->i[0x9D0/4]++;
            }
            ((Hero *)D_001A4BE0)->i[0x9D4/4] = D_001DE8C0;
        }
        if (((Hero *)D_001A4BE0)->h[0x9CE/2] >= 0x3B) {
            ((Hero *)D_001A4BE0)->i[0x9D0/4] = 0;
        }
        if (D_001D52FC->i[0x1A0/4] & 0x80) {
            ((Hero *)D_001A4BE0)->i[0x9D0/4] = 0;
        }
        if (((Hero *)D_001A4BE0)->u[0x25C4/4] == 0x33) {
            pitch_target = 0.0f;
        }
        old_pitch = ((Hero *)D_001A4BE0)->f[0x94/4];
        func_004207F8((s32) (D_001A4BE0 + 0x94), pitch_target, (s32) (D_001A4BE0 + 0x9A8), 0.0216f, 0.28800002f, pitch_rate_cap, 0);
        pitch_change = func_0038DB00(((Hero *)D_001A4BE0)->f[0x94/4], old_pitch);
        func_004C3F70(1.0f, 0);
        func_004C44A0(0, 0.01008f, 0.115200005f, 0.10471976f);
        ((Hero *)D_001A4BE0)->f[0x9AC/4] = ((Hero *)D_001A4BE0)->f[0x1A4/4];
        func_0038CAD0((s32) (D_001A4BE0 + 0x9B4));
        if (((Hero *)D_001A4BE0)->i[0x25C8/4] == 1) {
            ((Hero *)D_001A4BE0)->f[0x1B0/4] = 0.120000005f;
        } else if (((Hero *)D_001A4BE0)->u[0x25C4/4] == 0x34) {
            if (D_001D52FC->i[0x1A0/4] & 0xA) {
                ((Hero *)D_001A4BE0)->f[0x1B0/4] = 0.14000002f;
            } else {
                ((Hero *)D_001A4BE0)->f[0x1B0/4] = 0.056000005f;
            }
        } else {
            ((Hero *)D_001A4BE0)->f[0x1B0/4] = 0.060000002f;
        }
        {
        f32 input_scale;
        f32 min_scale;
        input_scale = ((Hero *)D_001A4BE0)->f[0x2838/4];
        if ((D_001D52FC->i[0x1A0/4] & 0xC0) || (((Hero *)D_001A4BE0)->i[0x25C8/4] == 1)) {
            if (input_scale < 1.0f) {
                input_scale = 1.0f;
            }
        }
        if (((Hero *)D_001A4BE0)->f[0x2838/4] > 0.15f) {
            min_scale = 0.35f;
            if (((Hero *)D_001A4BE0)->u[0x25C4/4] == 0x34) {
                min_scale = 0.4f;
            }
            if (input_scale < min_scale) {
                input_scale = min_scale;
            }
        }
        if ((((Hero *)D_001A4BE0)->u[0x25C4/4] != 0x34) || !(D_001D52FC->i[0x1A0/4] & 0xA)) {
            ((Hero *)D_001A4BE0)->f[0x1B0/4] = ((Hero *)D_001A4BE0)->f[0x1B0/4] * input_scale;
        }
        }
        if (func_0038CAD0((s32)(D_001A4BE0 + 0x9B0)) != 0) {
            Hero *hero = (Hero *)D_001A4BE0;
            func_003C2F58((s32) ((Hero *)D_001A4BE0)->ptr[0x25C0/4], 4, (s32)point);
            (*(u128_t*)offset_vec) = 0;
            offset_vec[0] = 0.4f;
            func_0038D000((s32)offset_vec, (s32)offset_vec, (s32) (((Hero *)D_001A4BE0)->ptr[0x25C0/4] + 0xC0));
            vec_add_ba((V4 *)point, (V4 *)point, (V4 *)offset_vec);
            *(u128_t *)(work_vec) = *(u128_t *)(&((Hero *)D_001A4BE0)->q[0x110/16]);
            func_0038CF68((s32)offset_vec, (s32)offset_vec, 0.030000001f);
            vec_add_ab((V4 *)work_vec, (V4 *)work_vec, (V4 *)offset_vec);
            work_vec[2] += 0.040000003f;
            func_0043F380((s32)point, (s32)work_vec, 25200.0f, -1.0f, 0x88A0A0A0);
            if ((f32) func_00382468(100) < 40.0f) {
                bubble_wait_min = 3;
                bubble_wait_max = 9;
            } else {
                bubble_wait_min = 0x21;
                bubble_wait_max = 0x4B;
            }
            hero->i[0x9B0/4] = func_00382498(bubble_wait_min, bubble_wait_max);
        }
        if (((Hero *)D_001A4BE0)->u[0x25C4/4] == 0x34) {
            if (func_0038CB00((s32) (D_001A4BE0 + 0x9B8)) != 0) {
                back_moby = ((Hero *)D_001A4BE0)->ptr[0x12F0/4];
                if (back_moby != 0) {
                    if (*(s16 *)((u8 *)back_moby + 0xAA) == 0x261) {
                        for (i = 0; i < 4; i++) {
                            func_003C2F58((s32) back_moby, i % 2, (s32)point);
                            (*(u128_t*)offset_vec) = 0;
                            offset_vec[0] = -0.15f;
                            func_0038D000((s32)offset_vec, (s32)offset_vec, (s32) (((Hero *)D_001A4BE0)->ptr[0x25C0/4] + 0xC0));
                            vec_add_ab((V4 *)point, (V4 *)point, (V4 *)offset_vec);
                            point[0] += func_003824E0(0.0f, 0.03f);
                            point[1] += func_003824E0(0.0f, 0.03f);
                            point[2] += func_003824E0(0.0f, 0.03f);
                            *(u128_t *)(work_vec) = *(u128_t *)(&((Hero *)D_001A4BE0)->q[0x110/16]);
                            func_00427CE8((s32)work_vec, (s32)work_vec, -0.015000001f, ((Hero *)D_001A4BE0)->f[0x98/4], ((Hero *)D_001A4BE0)->f[0x94/4]);
                            ((Hero *)D_001A4BE0)->h[0x9B8/2] = (0.14000002f - ((Hero *)D_001A4BE0)->f[0x1B4/4]) / 0.14000002f * 4.0f;
                            func_0043F380((s32)point, (s32)work_vec, func_003824E0(6300.0f, 9450.0f), -1.0f, 0x88A0A0A0);
                        }
                    }
                }
            }
        }
        if (((Hero *)D_001A4BE0)->u[0x25C4/4] == 0x34) {
            func_004C47F8(0.0052000005f, 0.0032000002f);
        } else {
            func_004C47F8(0.0028000001f, 0.0016000001f);
        }
        move_pitch = func_0038DAB8(-((Hero *)D_001A4BE0)->f[0x94/4], 0.0f);
        swim_state = ((Hero *)D_001A4BE0)->u[0x25C4/4];
        if (swim_state == 0x34) {
            func_00382760((s32)D_001A4BE0 + 0xF0, ((Hero *)D_001A4BE0)->f[0x1B4/4], ((Hero *)D_001A4BE0)->f[0x98/4], move_pitch);
        } else if (swim_state == 0x32) {
            stroke_speed = ((Hero *)D_001A4BE0)->f[0x1B4/4] * func_004BB4C8((s32)D_002F8D70, 0x1E) * 5.0f;
            if ((((Hero *)D_001A4BE0)->i[0x25D0/4] == 0x34) && (((Hero *)D_001A4BE0)->i[0x1B8/4] < 0xC) && (stroke_speed < 0.09f)) {
                stroke_speed = 0.09f;
            }
            func_00382760((s32)(D_001A4BE0 + 0xF0), stroke_speed, ((Hero *)D_001A4BE0)->f[0x98/4], move_pitch);
        } else if (swim_state == 0x33) {
            swim_speed = func_0038CEA8((s32) (D_001A4BE0 + 0x160));
            if (((Hero *)D_001A4BE0)->i[0x25D0/4] == 0x34) {
                func_003C4138((s32) &swim_speed, 0.0f, 0.0032000002f);
            } else {
                func_003C4138((s32) &swim_speed, 0.0f, 0.0016000001f);
            }
            func_0038CF68((s32)(D_001A4BE0 + 0x160), (s32)(D_001A4BE0 + 0x160), swim_speed);
            *(u128_t *)(&((Hero *)D_001A4BE0)->q[0xF0/16]) = *(u128_t *)(&((Hero *)D_001A4BE0)->q[0x160/16]);
        }
        func_004C4A78(0);
        roll_target = ((Hero *)D_001A4BE0)->f[0x9AC/4] * func_0038D098(move_pitch) * -7.0f;
        func_004207F8((s32) (D_001A4BE0 + 0x90), roll_target, (s32) (D_001A4BE0 + 0x9A4), 0.007f, 0.17f, 0.024434611f, 0);
        func_004BC498(0.009f, 0.22f);
        func_004BC4B0(0.04f, 0.2f);
        func_004BC4C8(0.02f, 0.2f);
        {
        f32 joint_pitch = pitch_change * 47.0f;
        f32 joint_pitch_2;
        f32 joint_roll;
        ((Hero *)D_002F6CC0)->f[0x114/4] = joint_pitch;
        ((Hero *)D_002F6CC0)->f[0x118/4] = roll_target * 1.5f;
        ((Hero *)D_002F6CC0)->f[0x110/4] = roll_target * 1.4f;
        if (joint_pitch > 0.87266463f) {
            ((Hero *)D_002F6CC0)->f[0x114/4] = 0.87266463f;
        } else if (joint_pitch < -0.87266463f) {
            ((Hero *)D_002F6CC0)->f[0x114/4] = -0.87266463f;
        }
        joint_pitch_2 = pitch_change * 40.0f;
        joint_roll = roll_target * 1.1f;
        ((Hero *)D_002F6CC0)->f[0x364/4] = 0.03f;
        ((Hero *)D_002F6CC0)->f[0x368/4] = 0.22f;
        ((Hero *)D_002F6CC0)->f[0x324/4] = joint_pitch_2;
        ((Hero *)D_002F6CC0)->f[0x328/4] = joint_roll;
        ((Hero *)D_002F6CC0)->f[0x414/4] = 0.03f;
        ((Hero *)D_002F6CC0)->f[0x418/4] = 0.22f;
        ((Hero *)D_002F6CC0)->f[0x3D4/4] = joint_pitch_2;
        ((Hero *)D_002F6CC0)->f[0x3D8/4] = joint_roll;
        }
        }
        break;
    case 0x78:
        {
        s32 effect_strength;
        effect_strength = 0xA - (((Hero *)D_001A4BE0)->i[0x1B8/4] / 3);
        func_004BBFA0((effect_strength >= 9) ? 8 : effect_strength, 0, 0);
        ((Hero *)D_001A4BE0)->f[0xF8/4] = 0.0f;
        func_003E7DA0((s32)D_001A4BE0 + 0xF0, (s32)D_001A4BE0 + 0xF0, func_0038CED8((s32)D_001A4BE0 + 0xF0) * 0.90400004f);
        func_004C4A78(0);
        }
        break;
    case 0x77:
        func_004BBAE0(0xF, 0x1E);
        ((Hero *)D_001A4BE0)->f[0xF8/4] = 0.0f;
        func_003E7DA0((s32)D_001A4BE0 + 0xF0, (s32)D_001A4BE0 + 0xF0, func_0038CED8((s32)D_001A4BE0 + 0xF0) * 0.90400004f);
        func_004C4A78(0);
        func_004D5780();
        break;
    case 0x6C:
    case 0x84:
        {
        f32 swim_speed_now;
        s32 hit_frames;
        swim_speed_now = func_0038CEA8((s32)(D_001A4BE0 + 0x160));
        func_003C4138((s32)&swim_speed_now, 0.0f, 0.0016000001f);
        func_0038CF68((s32)(D_001A4BE0 + 0x160), (s32)(D_001A4BE0 + 0x160), swim_speed_now);
        *(u128_t *)(&((Hero *)D_001A4BE0)->q[0xF0/16]) = *(u128_t *)(&((Hero *)D_001A4BE0)->q[0x160/16]);
        if (func_0038CAD0((s32)(D_001A4BE0 + 0x9B0)) == 2) {
            func_003C2F58((s32) ((Hero *)D_001A4BE0)->ptr[0x25C0/4], 4, (s32)point);
            (*(u128_t*)offset_vec) = 0;
            offset_vec[0] = 0.4f;
            func_0038D000((s32)offset_vec, (s32)offset_vec, (s32) (((Hero *)D_001A4BE0)->ptr[0x25C0/4] + 0xC0));
            vec_add_ba((V4 *)point, (V4 *)point, (V4 *)offset_vec);
            *(u128_t *)(work_vec) = *(u128_t *)(&((Hero *)D_001A4BE0)->q[0x110/16]);
            func_0038CF68((s32)offset_vec, (s32)offset_vec, 0.030000001f);
            vec_add_ab((V4 *)work_vec, (V4 *)work_vec, (V4 *)offset_vec);
            work_vec[2] += 0.040000003f;
            func_0043F380((s32)point, (s32)work_vec, 25200.0f, -1.0f, 0x88A0A0A0);
            hit_frames = ((Hero *)D_001A4BE0)->i[0x1B8/4];
            if (hit_frames < 0x21) {
                ((Hero *)D_001A4BE0)->i[0x9B0/4] = func_00382498(2, 4) + (((Hero *)D_001A4BE0)->i[0x1B8/4] / 5);
            } else if (hit_frames >= 0x3B) {
                ((Hero *)D_001A4BE0)->i[0x9B0/4] = func_00382498(8, 0x11);
            }
        }
        if (((Hero *)D_001A4BE0)->f[0x9BC/4] > 0.0f) {
            ((Hero *)D_001A4BE0)->f[0x9BC/4] = 0.0f;
        }
        func_003C4138((s32)D_001A4BE0 + 0x9BC, -0.030000001f, 0.0006f);
        ((Hero *)D_001A4BE0)->f[0xF8/4] = ((Hero *)D_001A4BE0)->f[0x9BC/4];
        }
        break;
    case 0x35:
    case 0x36:
        {
        s32 splash_level;
        f32 surface_speed;
        f32 surface_frame;
        if (((Hero *)D_001A4BE0)->u[0x25C4/4] == 0x36) {
            func_004BBAE0(0xF, 0x1E);
        }
        if (((Hero *)D_001A4BE0)->f[0x174/4] > 0.030000001f) {
            func_004BBDB8(4, 0xC);
        }
        if ((((Hero *)D_001A4BE0)->u[0x25C4/4] == 0x35) && (((Hero *)D_001A4BE0)->f[0x174/4] > 0.020000001f)) {
            func_004BBBD8(0, 1);
        }
        if (((Hero *)D_001A4BE0)->h[0x9CA/2] != 0) {
            ((Hero *)D_001A4BE0)->h[0x9CA/2] -= 1;
            splash_level = ((Hero *)D_001A4BE0)->h[0x9CA/2] >> 3;
            func_004BBFA0((splash_level >= 7) ? 6 : splash_level, 0, 0);
        }
        ((Hero *)D_001A4BE0)->f[0xC00/4] = 0.6f;
        func_004C3F70(0.060000002f, 0);
        if ((D_001D52FC->i[0x1D4/4] == 0) && (((Hero *)D_001A4BE0)->f[0x1B0/4] < 0.030000001f)) {
            ((Hero *)D_001A4BE0)->f[0x1B0/4] = 0.030000001f;
        }
        func_004C44A0(0, 0.01008f, 0.115200005f, 0.10471976f);
        func_0038CAD0((s32)(D_001A4BE0 + 0x728));
        if (((Hero *)D_001A4BE0)->u[0x25C4/4] == 0x35) {
            if ((D_001D52FC->i[0x1D4/4] != 0) && (((Hero *)D_001A4BE0)->i[0x728/4] != 0)) {
                ((Hero *)D_001A4BE0)->f[0x1B0/4] = 0.060000002f;
            }
            if (fabs_asm(((Hero *)D_001A4BE0)->f[0x1A8/4]) > 0.7853982f) {
                ((Hero *)D_001A4BE0)->f[0x1B0/4] = 0.0f;
            }
            func_004C47F8(0.0016000001f, 0.002f);
            surface_speed = ((Hero *)D_001A4BE0)->f[0x1B4/4] * func_004BB4C8((s32)D_002F8D70, 0x1E) * 5.5f;
            ((Hero *)D_001A4BE0)->f[0xF0/4] = func_0038D098(((Hero *)D_001A4BE0)->f[0x98/4]) * surface_speed;
            {
            f32 velocity_y = func_0038D0B0(((Hero *)D_001A4BE0)->f[0x98/4]) * surface_speed;
            ((Hero *)D_001A4BE0)->f[0xF8/4] = 0.0f;
            ((Hero *)D_001A4BE0)->f[0xF4/4] = velocity_y;
            }
        } else {
            ((Hero *)D_001A4BE0)->f[0x1B4/4] = 0.0f;
            qzero((V4 *)(D_001A4BE0 + 0xF0));
        }
        if ((((Hero *)D_001A4BE0)->u[0x25C4/4] == 0x35) && (((Hero *)D_001A4BE0)->i[0xC0C/4] == 0)) {
            surface_frame = ((Hero *)D_001A4BE0)->f[0xC18/4];
            if ((surface_frame > 0.0f) && (surface_frame < 10.0f)) {
                func_004BBFA0(4, 1, 0);
            }
        }
        func_004C9A80(0.00168f);
        func_004C4A78(0);
        func_004D5780();
        }
        break;
    case 0x2F:
        {
        s32 new_sequence;
        s32 blend_frames;
        new_sequence = -1;
        blend_frames = 0;
        if (((Hero *)D_001A4BE0)->b[0x1474] != 0) {
            func_004C5BC0(0.7f, 0.0f);
        } else {
            func_004C5BC0(0.5f, 0.040000003f);
        }
        func_004CA000(3.7f, 0.0f, 0.35f);
        func_004C3F70(1.0f, 0);
        func_004C47F8(0.007080001f, 0.007080001f);
        qzero((V4 *)(D_001A4BE0 + 0xF0));
        func_004C9A80(0.007080001f);
        if (((Hero *)D_001A4BE0)->h[0x36E/2] != 0) {
            func_004DF7F0((s32)(D_001A4BE0 + 0xF0), (s32)(D_001A4BE0 + 0xF0) + 0x20, 0.010000001f);
            func_004C4938();
        } else {
            func_004DF7F0((s32)(D_001A4BE0 + 0xF0), (s32)(D_001A4BE0 + 0xF0), 0.0216f);
        }
        if ((new_sequence != -1) && (*(u8 *)((u8 *)((Hero *)D_001A4BE0)->ptr[0x25C0/4] + 0x42) != 0x31)) {
            func_004DE428(new_sequence, 0, (f32) blend_frames);
        } else if ((*(u8 *)((u8 *)((Hero *)D_001A4BE0)->ptr[0x25C0/4] + 0x60) & 2) && (*(u8 *)((u8 *)((Hero *)D_001A4BE0)->ptr[0x25C0/4] + 0x42) == 0x31)) {
            func_004DE428(func_004B6260(0), 0, 4.0f);
        }
        }
        break;
    /* Jump attack. */
    case 0x14:
        {
        s32 hit;
        s32 push_frames;
        s32 attack_frames;
        f32 up_speed;
        f32 target_distance;
        f32 rise_speed;
        f32 up_speed_now;
        f32 max_fall_speed;
        if ((((Hero *)D_001A4BE0)->i[0xC0C/4] != 0) || (((Hero *)D_001A4BE0)->f[0xC18/4] < (f32) D_002F8A50[((Hero *)D_001A4BE0)->h[0xBDC/2]].w[0x18/4])) {
            ((Hero *)D_001A4BE0)->c[0x1219] = 2;
        }
        hit = 0;
        ((Hero *)D_001A4BE0)->f[0x1B0/4] = 0.0f;
        if ((((Hero *)D_001A4BE0)->b[0x1478] != 0) || (((Hero *)D_001A4BE0)->b[0x1477] != 0) || (((Hero *)D_001A4BE0)->b[0x147D] != 0) || (((Hero *)D_001A4BE0)->f[0x33C/4] > 4.0f)) {
            hit = 1;
        }
        if (((Hero *)D_001A4BE0)->i[0xBC4/4] != 0) {
            vec_sub_ab((V4 *)point, (V4 *)(((Hero *)D_001A4BE0)->i[0xBC4/4] + 0x10), (V4 *)(D_001A4BE0 + 0x80));
            target_distance = func_004DFCF0((s32)point);
            if (((target_distance > 2.0f) && (target_distance < 5.0f)) || (hit != 0)) {
                ((Hero *)D_001A4BE0)->f[0x1B0/4] = 0.09f;
            }
            func_004C47F8(0.010000001f, 0.010000001f);
            func_0038CF68((s32)work_vec, (s32)D_001A4BE0, ((Hero *)D_001A4BE0)->f[0x1B4/4]);
            func_004DFE70((s32)(D_001A4BE0 + 0xF0), (s32)(D_001A4BE0 + 0xF0), 0.0f);
            vec_add_ab((V4 *)(D_001A4BE0 + 0xF0), (V4 *)(D_001A4BE0 + 0xF0), (V4 *)work_vec);
        } else {
            if ((hit != 0) && (((Hero *)D_001A4BE0)->i[0x1B8/4] < 0x3A)) {
                ((Hero *)D_001A4BE0)->f[0x1B0/4] = 0.09f;
            }
            func_004C47F8(0.006f, 0.006f);
            func_004DFE70((s32)(D_001A4BE0 + 0xF0), (s32)(D_001A4BE0 + 0xF0), ((Hero *)D_001A4BE0)->f[0x1B4/4]);
        }
        if ((((Hero *)D_001A4BE0)->i[0xBC8/4] != 0) || (((Hero *)D_001A4BE0)->i[0xBC4/4] != 0)) {
            ((Hero *)D_001A4BE0)->f[0x1A0/4] = ((Hero *)D_001A4BE0)->f[0xBCC/4];
            *(u128_t *)(&((Hero *)D_001A4BE0)->q[0x190/16]) = *(u128_t *)(&((Hero *)D_001A4BE0)->q[0xBA0/16]);
            func_004C44A0(0, 0.072000004f, 0.28800002f, 0.3385939f);
        } else if (((Hero *)D_001A4BE0)->f[0xC18/4] < 25.0f) {
            func_004C7BD0(8.0f, 1.0471976f, 1.0471976f);
        }
        rise_speed = 0.15400001f;
        if (((Hero *)D_001A4BE0)->f[0x33C/4] > 2.25f) {
            rise_speed = 0.07700001f;
        } else if (((Hero *)D_001A4BE0)->f[0x33C/4] > 1.8f) {
            rise_speed = 0.10780001f;
        }
        if ((((Hero *)D_001A4BE0)->i[0xC0C/4] == 0) && (((Hero *)D_001A4BE0)->f[0xC18/4] > 23.5f) && (((Hero *)D_001A4BE0)->f[0x118/4] < 0.0f) && (((Hero *)D_001A4BE0)->h[0x36E/2] != 0)) {
            *(u128_t *)(point) = *(u128_t *)(&((Hero *)D_001A4BE0)->q[0x80/16]);
            func_004DFA40((s32)point, (s32)point, -0.5f);
            func_0038CF68((s32)work_vec, (s32)D_001A4BE0, 2.0f);
            func_0041E800((s32)damage_record, (s32)((Hero *)D_001A4BE0)->ptr[0x25C0/4], 0x10000, 2.0f, (s32)work_vec);
            damage_record[3] = 5627.925f;
            (*(u8*)((u8*)side_vec+9)) = 1;
            (*(u16*)((u8*)side_vec+10)) = 0x47;
            (*(u8*)((u8*)side_vec+8)) = 0;
            func_003D4D00((s32)point, 0x10, 0.4f, (s32)((Hero *)D_001A4BE0)->ptr[0x25C0/4], (s32)damage_record);
        }
        if (func_004C3F18(25.7f) != 0) {
            func_003CC0E0(0x19, 0);
            ((Hero *)D_001A4BE0)->h[0x1FA/2] = 0x2A;
            if (D_00142CBA[0] != 0) {
                ((Hero *)D_001E1680)->i[0x2C/4] = 0;
                ((Hero *)D_001E1680)->i[0x48/4] = 0x19;
                ((Hero *)D_001A4BE0)->h[0x224/2] = 0x1D;
                ((Hero *)D_001E1680)->f[0x40/4] = 0.1f;
            }
        }
        push_frames = 0xC;
        attack_frames = ((Hero *)D_001A4BE0)->i[0x1B8/4];
        if (attack_frames < 7) {
            up_speed_now = func_004DFD98((s32)(D_001A4BE0 + 0xF0));
            up_speed = up_speed_now;
            func_003C4138((s32)&up_speed, rise_speed, 0.060000002f);
            func_004DFDF0((s32)(D_001A4BE0 + 0xF0), (s32)(D_001A4BE0 + 0xF0), up_speed);
        } else if (attack_frames > push_frames) {
            func_004DF7F0((s32)(D_001A4BE0 + 0xF0), (s32)(D_001A4BE0 + 0xF0), 0.052f);
            if (func_004DFD98((s32)(D_001A4BE0 + 0xF0)) < 0.0f) {
                ((Hero *)D_001A4BE0)->f[0xBE0/4] = 1.0f;
            }
            max_fall_speed = -0.74000007f;
            if (D_001D673C != 0) {
                max_fall_speed = -1.4000001f;
            }
            if (func_004DFD98((s32)(D_001A4BE0 + 0xF0)) < max_fall_speed) {
                func_004DFDF0((s32)(D_001A4BE0 + 0xF0), (s32)(D_001A4BE0 + 0xF0), max_fall_speed);
            }
        }
        }
        break;
    /* Thrown wrench (with state 0x88); hand item 0x7F is the Plasma Whip. */
    case 0x15:
    case 0x88:
        {
        s32 near;
        s32 go;
        f32 yaw_diff;
        f32 turn_angle;
        s32 hand_item;
        ((Hero *)D_001A4BE0)->f[0x1B0/4] = 0.0f;
        if ((((Hero *)D_001A4BE0)->i[0xC0C/4] != 0) || (((Hero *)D_001A4BE0)->f[0xC18/4] < (f32) D_002F8A50[((Hero *)D_001A4BE0)->h[0xBDC/2]].w[0x18/4])) {
            ((Hero *)D_001A4BE0)->c[0x1219] = 2;
        }
        go = (((Hero *)D_001A4BE0)->i[0x25D0/4] == 1) && (((Hero *)D_001A4BE0)->i[0x25D8/4] >= 0x12);
        if (go == 0) {
            if ((((Hero *)D_001A4BE0)->i[0xBC8/4] != 0) || (((Hero *)D_001A4BE0)->i[0xBC4/4] != 0)) {
                near = 0;
                if (((Hero *)D_001A4BE0)->b[0x25F4] != 0) {
                    yaw_diff = func_004C9B40((s32)(D_001A4BE0 + 0xBA0), 0);
                    turn_angle = func_004C9B40((s32)(D_001A4BE0 + 0xBA0), 1);
                } else {
                    yaw_diff = func_0038DB00(((Hero *)D_001A4BE0)->f[0xBCC/4], ((Hero *)D_001A4BE0)->f[0x98/4]);
                    turn_angle = func_004206B0(1, ((Hero *)D_001A4BE0)->f[0xBCC/4], ((Hero *)D_001A4BE0)->f[0x98/4]);
                }
                if (turn_angle < 4.363323f) {
                    near = 1;
                }
                if (yaw_diff > 0.0f) {
                    ((Hero *)D_001A4BE0)->f[0xC00/4] = 1.0f / (turn_angle + 1.0f);
                }
                ((Hero *)D_001A4BE0)->f[0x1A0/4] = ((Hero *)D_001A4BE0)->f[0xBCC/4];
                *(u128_t *)(&((Hero *)D_001A4BE0)->q[0x190/16]) = *(u128_t *)(&((Hero *)D_001A4BE0)->q[0xBA0/16]);
                if (near != 0) {
                    func_004C44A0(1, 0.08208001f, 0.28800002f, 0.3385939f);
                } else {
                    func_004C44A0(0, 0.08208001f, 0.28800002f, 0.3385939f);
                }
            } else {
                go = 1;
                if ((((Hero *)D_001A4BE0)->u[0x25C4/4] == 0x88) && (((Hero *)D_001A4BE0)->i[0x1B8/4] >= 0xA)) {
                    go = 0;
                } else if ((((Hero *)D_001A4BE0)->i[0xC0C/4] == 0) && (((Hero *)D_001A4BE0)->f[0xC18/4] > 6.0f)) {
                    go = 0;
                }
                if (go != 0) {
                    if (((Hero *)D_001A4BE0)->u[0x25C4/4] == 0x15) {
                        func_004C7BD0(14.0f, 0.5235988f, 0.7853982f);
                    }
                }
            }
        }
        if ((((Hero *)D_001A4BE0)->i[0xC0C/4] == 0) && (*(u8 *)((u8 *)((Hero *)D_001A4BE0)->ptr[0x25C0/4] + 0x43) == 0x1A) && (func_004C3F18(33.0f) != 0) && (((Hero *)D_001A4BE0)->u[0x25C4/4] == 0x15)) {
            hand_item = ((Hero *)D_001A4BE0)->i[0x1228/4];
            if ((hand_item == 0x7F) && (func_004E02C8(-1) != 0)) {
                func_004CA618();
            } else if ((hand_item == 0x7F) && (((Hero *)D_001A4BE0)->i[0x1228/4] == hand_item) && (func_004E02C8(-1) == 0)) {
                func_004D1568(0, 1);
            } else {
                func_004CA340();
            }
        }
        func_004C47F8(0.014800001f, 0.0112000005f);
        func_004C4848(99999.0f);
        if (((Hero *)D_001A4BE0)->h[0x36E/2] != 0) {
            func_004DF7F0((s32)(D_001A4BE0 + 0xF0), (s32)D_001A4BE0 + 0x130, 0.010000001f);
        } else {
            func_004DF7F0((s32)D_001A4BE0 + 0xF0, (s32)D_001A4BE0 + 0xF0, 0.0216f);
        }
        }
        break;
    /* Wrench combo: the attack table row sets how far and when each swing lunges. */
    case 0x13:
        {
        Rec2C *attack_row;
        s32 target_moby;
        f32 target_gap;
        f32 lunge_window;
        f32 reach;
        f32 max_lunge;
        f32 lunge_scale;
        f32 aim_yaw_diff;
        f32 reach_error;
        s32 auto_aim;
        if ((((Hero *)D_001A4BE0)->i[0xC0C/4] != 0) || (((Hero *)D_001A4BE0)->f[0xC18/4] < (f32) D_002F8A50[((Hero *)D_001A4BE0)->h[0xBDC/2]].w[0x20/4])) {
            ((Hero *)D_001A4BE0)->c[0x1219] = 2;
        }
        target_moby = ((Hero *)D_001A4BE0)->i[0xBC4/4];
        ((Hero *)D_001A4BE0)->f[0x1B0/4] = 0.0f;
        attack_row = &D_002F8A50[((Hero *)D_001A4BE0)->h[0xBDC/2]];
        if ((target_moby != 0) && (((Hero *)D_001A4BE0)->i[0x1B8/4] < 3)) {
            target_gap = func_0038CF38(target_moby + 0x10, (s32)D_001A4BE0 + 0x80);
            if (D_001D673C != 0) {
                target_gap = func_0038CF00(((Hero *)D_001A4BE0)->i[0xBC4/4] + 0x10, (s32)D_001A4BE0 + 0x80);
            }
            target_gap = target_gap - 0.5f;
            if (target_gap < 0.0f) {
                target_gap = 0.0f;
            }
            if (attack_row->w[1] == 0) {
                reach = 0.75f;
                lunge_window = 0.8f;
                max_lunge = 4.0f;
            } else if (attack_row->w[1] == 1) {
                reach = 0.6f;
                lunge_window = 1.7f;
                max_lunge = 4.0f;
            } else {
                reach = 1.3f;
                lunge_window = 1.7f;
                max_lunge = 1.9f;
            }
            if (((Hero *)D_001A4BE0)->i[0x234/4] != 0) {
                lunge_window *= 3.0f;
            }
            reach_error = target_gap - reach;
            if (fabs_asm(reach_error) < lunge_window + 3.0f) {
                lunge_scale = reach_error / 0.9f;
                if (lunge_scale > max_lunge) {
                    lunge_scale = max_lunge;
                }
                if (((Hero *)D_001A4BE0)->i[0x234/4] != 0) {
                    lunge_scale *= 2.5f;
                }
                if (lunge_scale > 1.0f) {
                    ((Hero *)D_001A4BE0)->f[0xBD4/4] = lunge_scale;
                }
            }
        }
        switch (attack_row->w[1]) {
        case 0:
            if (((Hero *)D_001A4BE0)->f[0xC18/4] < 18.0f) {
                ((Hero *)D_001A4BE0)->f[0x1B0/4] = ((Hero *)D_001A4BE0)->f[0xBD4/4] * 0.08800001f;
            }
            break;
        case 1:
            if ((((Hero *)D_001A4BE0)->i[0xC0C/4] != 0) || (((Hero *)D_001A4BE0)->f[0xC18/4] < 9.0f)) {
                if (((Hero *)D_001A4BE0)->f[0xC18/4] > 8.0f) {
                    ((Hero *)D_001A4BE0)->f[0x1B0/4] = ((Hero *)D_001A4BE0)->f[0xBD4/4] * 0.060000002f;
                } else if (((Hero *)D_001A4BE0)->f[0xC18/4] > 7.0f) {
                    ((Hero *)D_001A4BE0)->f[0x1B0/4] = ((Hero *)D_001A4BE0)->f[0xBD4/4] * 0.09f;
                } else {
                    ((Hero *)D_001A4BE0)->f[0x1B0/4] = ((Hero *)D_001A4BE0)->f[0xBD4/4] * 0.11400001f;
                }
            }
            break;
        case 2:
            if ((((Hero *)D_001A4BE0)->i[0xC0C/4] != 0) || (((Hero *)D_001A4BE0)->f[0xC18/4] < 12.0f)) {
                ((Hero *)D_001A4BE0)->f[0x1B0/4] = ((Hero *)D_001A4BE0)->f[0xBD4/4] * 0.07400001f;
            }
            break;
        }
        func_003C4138((s32)D_001A4BE0 + 0xC00, 1.0f, 0.2f);
        if ((((Hero *)D_001A4BE0)->i[0xBC8/4] != 0) || (((Hero *)D_001A4BE0)->i[0xBC4/4] != 0)) {
            if (((Hero *)D_001A4BE0)->b[0x25F4] != 0) {
                aim_yaw_diff = func_004C9B40((s32)D_001A4BE0 + 0xBA0, 0);
            } else {
                aim_yaw_diff = func_0038DB00(((Hero *)D_001A4BE0)->f[0xBCC/4], ((Hero *)D_001A4BE0)->f[0x98/4]);
            }
            lunge_scale = fabs_asm(aim_yaw_diff);
            if ((attack_row->w[1] == 1) && (aim_yaw_diff > 0.0f)) {
                ((Hero *)D_001A4BE0)->f[0xC00/4] = 1.0f / (lunge_scale + 1.0f);
            }
            ((Hero *)D_001A4BE0)->f[0x1A0/4] = ((Hero *)D_001A4BE0)->f[0xBCC/4];
            *(u128_t *)(&((Hero *)D_001A4BE0)->q[0x190/16]) = *(u128_t *)(&((Hero *)D_001A4BE0)->q[0xBA0/16]);
            func_004C44A0(0, 0.072000004f, 0.28800002f, 0.3385939f);
        } else {
            auto_aim = 1;
            if ((attack_row->w[1] == 1) && (((Hero *)D_001A4BE0)->i[0xC0C/4] == 0) && (((Hero *)D_001A4BE0)->f[0xC18/4] > 7.0f)) {
                auto_aim = 0;
            }
            if (auto_aim != 0) {
                func_004C7BD0(5.0f, 0.7853982f, 0.7853982f);
            }
        }
        func_004C47F8(0.014800001f, 0.0112000005f);
        if (((Hero *)D_001A4BE0)->i[0xBC8/4] != 0) {
            if (((Hero *)D_001A4BE0)->b[0x25F4] != 0) {
                func_004C4908((s32)D_001A4BE0 + 0xBA0);
            } else {
                func_004C4848(((Hero *)D_001A4BE0)->f[0xBCC/4]);
            }
        } else {
            func_004C4848(99999.0f);
        }
        if (((Hero *)D_001A4BE0)->h[0x36E/2] != 0) {
            func_004DF7F0((s32)D_001A4BE0 + 0xF0, (s32)D_001A4BE0 + 0x130, 0.010000001f);
        } else {
            func_004DF7F0((s32)D_001A4BE0 + 0xF0, (s32)D_001A4BE0 + 0xF0, 0.0216f);
        }
        func_004CA000(3.7f, 0.0f, 0.35f);
        }
        break;
    case 0x7C:
        func_003C4138((s32)(D_001A4BE0 + 0x1B4), 0.0f, 0.0096f);
        if (D_001D673C != 0) {
            func_0038CF68((s32)(D_001A4BE0 + 0xF0), (s32)(D_001A4BE0 + 0xBB0), ((Hero *)D_001A4BE0)->f[0x1B4/4]);
            if (((Hero *)D_001A4BE0)->f[0x33C/4] > 0.0f) {
                func_004DF7F0((s32)(D_001A4BE0 + 0xF0), (s32)(D_001A4BE0 + 0x130), 0.010000001f);
            } else {
                func_004DFDF0((s32)(D_001A4BE0 + 0xF0), (s32)(D_001A4BE0 + 0xF0), 0.0f);
            }
            func_0038CE20((s32)(D_001A4BE0 + 0x190), (s32)(D_001A4BE0 + 0x190) + 0xA20, -1.0f);
        } else {
            ((Hero *)D_001A4BE0)->f[0xF0/4] = func_0038D098(((Hero *)D_001A4BE0)->f[0xBD0/4]) * ((Hero *)D_001A4BE0)->f[0x1B4/4];
            ((Hero *)D_001A4BE0)->f[0xF4/4] = func_0038D0B0(((Hero *)D_001A4BE0)->f[0xBD0/4]) * ((Hero *)D_001A4BE0)->f[0x1B4/4];
            if (((Hero *)D_001A4BE0)->f[0x33C/4] > 0.0f) {
                ((Hero *)D_001A4BE0)->f[0xF8/4] = ((Hero *)D_001A4BE0)->f[0x128/4] - 0.010000001f;
            } else {
                ((Hero *)D_001A4BE0)->f[0xF8/4] = 0.0f;
            }
            ((Hero *)D_001A4BE0)->f[0x1A0/4] = func_0038DAB8(((Hero *)D_001A4BE0)->f[0xBD0/4], 3.1415927f);
        }
        func_004C44A0(0, 0.072000004f, 0.28800002f, 0.3385939f);
        break;
    case 0x22:
        ((Hero *)D_001A4BE0)->f[0x1B0/4] = 0.0f;
        if (((Hero *)D_001A4BE0)->i[0xBC8/4] != 0) {
            ((Hero *)D_001A4BE0)->f[0x1A0/4] = ((Hero *)D_001A4BE0)->f[0xBCC/4];
            *(u128_t *)(&((Hero *)D_001A4BE0)->q[0x190/16]) = *(u128_t *)(&((Hero *)D_001A4BE0)->q[0xBA0/16]);
            func_004C44A0(0, 0.057600003f, 0.28800002f, 0.3385939f);
        } else {
            func_004C7BD0(11.0f, 0.87266463f, -1.0f);
        }
        func_004C47F8(0.012f, 0.014f);
        func_004C4848(99999.0f);
        if (((Hero *)D_001A4BE0)->h[0x36E/2] != 0) {
            func_004DF7F0((s32)D_001A4BE0 + 0xF0, (s32)D_001A4BE0 + 0x110, 0.0216f);
            func_004C4938();
        } else {
            func_004DF7F0((s32)D_001A4BE0 + 0xF0, (s32)D_001A4BE0 + 0xF0, 0.0216f);
        }
        break;
    /* Walk, and wading (0x75). */
    case 0x2:
    case 0x75:
        {
        f32 slope_speed_target;
        f32 stick_angle;
        f32 accel_scale;
        f32 speed_cap;
        f32 walk_brake;
        f32 turn_left_abs;
        f32 turn_left_size;
        f32 skid_factor;
        f32 turn_factor;
        f32 walk_accel;
        if (!((((Hero *)D_001A4BE0)->h[0x1434/2] != 0) || ((((Hero *)D_001A4BE0)->i[0x16B0/4] == 1) && (func_004373F0(0x28, 2, 0, 0) != 0)))) {
            if (((Hero *)D_001A4BE0)->f[0x174/4] < 0.034f) {
                ((Hero *)D_001A4BE0)->b[0x3EC] = 1;
                if (fabs_asm(((Hero *)D_001A4BE0)->f[0x1A8/4]) > 2.0943952f) {
                    if (((Hero *)D_001A4BE0)->f[0x2838/4] == 1.0f) {
                        ((Hero *)D_001A4BE0)->b[0x3EF] = 1;
                    }
                }
            }
            stick_angle = func_00437520(1, 0);
            if (func_0038DBA0(stick_angle, func_00437520(7, 0)) > 1.9198622f) {
                if (fabs_asm(((Hero *)D_001A4BE0)->f[0x1A8/4]) > 1.2217305f) {
                    if (((Hero *)D_001A4BE0)->f[0x2838/4] == 1.0f) {
                        ((Hero *)D_001A4BE0)->b[0x3EF] = 1;
                        ((Hero *)D_001A4BE0)->b[0x3EC] = 1;
                    }
                }
            }
            if (fabs_asm(((Hero *)D_001A4BE0)->f[0x1A8/4]) < 0.08726646f) {
                ((Hero *)D_001A4BE0)->b[0x3EC] = 0;
            }
        }
        if ((((Hero *)D_001A4BE0)->i[0x1E8/4] < 2) && (fabs_asm(((Hero *)D_001A4BE0)->f[0x1A8/4]) > 1.5707964f) && (((Hero *)D_001A4BE0)->b[0x1436] != 0)) {
            ((Hero *)D_001A4BE0)->b[0x3EF] = 1;
            ((Hero *)D_001A4BE0)->b[0x3EC] = 1;
        }
        if ((((Hero *)D_001A4BE0)->b[0x3EF] != 0) && (fabs_asm(((Hero *)D_001A4BE0)->f[0x1A8/4]) < 0.06981317f)) {
            ((Hero *)D_001A4BE0)->b[0x3EF] = 0;
        }
        if (((Hero *)D_001A4BE0)->f[0x2838/4] < 0.2f) {
            if (((Hero *)D_001A4BE0)->i[0x3F0/4] != 0) {
                ((Hero *)D_001A4BE0)->b[0x3EF] = 1;
            }
            *(u128_t *)(&((Hero *)D_001A4BE0)->q[0x190/16]) = *(u128_t *)(&((Hero *)D_001A4BE0)->q[0x3D0/16]);
            ((Hero *)D_001A4BE0)->f[0x1A0/4] = ((Hero *)D_001A4BE0)->f[0x3E8/4];
            ((Hero *)D_001A4BE0)->f[0x1B0/4] = 0.0f;
        } else {
            func_004C42C8();
            if ((func_004BEA50(0) == 9) && ((((Hero *)D_001A4BE0)->f[0x283C/4] == 1.0f) || (((Hero *)D_001A4BE0)->i[0x3F0/4] != 0)) && (((Hero *)D_001A4BE0)->b[0x25EB] == 0)) {
                *(u128_t *)(&((Hero *)D_001A4BE0)->q[0x3D0/16]) = *(u128_t *)(&((Hero *)D_001A4BE0)->q[0x190/16]);
                ((Hero *)D_001A4BE0)->f[0x3E8/4] = ((Hero *)D_001A4BE0)->f[0x1A0/4];
                ((Hero *)D_001A4BE0)->i[0x3F0/4] = 1;
            } else {
                *(u128_t *)(&((Hero *)D_001A4BE0)->q[0x3D0/16]) = *(u128_t *)(&((Hero *)D_001A4BE0)->q[0x0/16]);
                ((Hero *)D_001A4BE0)->f[0x3E8/4] = ((Hero *)D_001A4BE0)->f[0x98/4];
            }
        }
        if (((Hero *)D_001A4BE0)->f[0x9F0/4] > 0.0f) {
            func_004C5BC0(0.7f, 0.0f);
            (*(u128_t*)point) = ((Hero *)D_001A4BE0)->q[0x9E0/16];
            slope_speed_target = ((Hero *)D_001A4BE0)->f[0x1B0/4] + func_004C5C58((s32)point);
            ((Hero *)D_001A4BE0)->f[0x1B0/4] = slope_speed_target;
            if (slope_speed_target < 0.014f) {
                ((Hero *)D_001A4BE0)->f[0x1B0/4] = 0.014f;
            }
            qzero((V4 *)(D_001A4BE0 + 0x9E0));
        }
        accel_scale = 1.0f;
        if ((((Hero *)D_001A4BE0)->h[0x1434/2] != 0) || ((((Hero *)D_001A4BE0)->i[0x16B0/4] == 1) && (func_004373F0(0x28, 2, 0, 0) != 0))) {
            func_004C3B20();
        } else {
            ((Hero *)D_001A4BE0)->f[0x1438/4] = ((Hero *)D_001A4BE0)->f[0x98/4];
            *(u128_t *)(&((Hero *)D_001A4BE0)->q[0x1420/16]) = *(u128_t *)(&((Hero *)D_001A4BE0)->q[0x0/16]);
            if ((((Hero *)D_001A4BE0)->i[0x25C8/4] == 1) && (((Hero *)D_001A4BE0)->b[0x3EF] == 0) && (((Hero *)D_001A4BE0)->b[0x25EB] == 0)) {
                func_004C44A0(0, 0.053280003f, 0.1872f, 0.2443461f);
            } else {
                turn_left_abs = fabs_asm(((Hero *)D_001A4BE0)->f[0x1A8/4]);
                if (((((Hero *)D_001A4BE0)->f[0x2838/4] < 0.9f) || ((((Hero *)D_001A4BE0)->b[0x25EB] != 0) && (((Hero *)D_001A4BE0)->b[0x3EF] == 0))) && (turn_left_abs > 0.7853982f)) {
                    accel_scale = 0.0f;
                }
                func_004C4590();
            }
        }
        func_004C81B8();
        func_004C9290();
        if (((Hero *)D_001A4BE0)->b[0x3EF] != 0) {
            speed_cap = 0.12340001f - fabs_asm(((Hero *)D_001A4BE0)->f[0x1A8/4]) * 0.11000001f / 3.1415927f;
            if (speed_cap < 0.0f) {
                speed_cap = 0.0f;
            }
            if (speed_cap < ((Hero *)D_001A4BE0)->f[0x1B0/4]) {
                ((Hero *)D_001A4BE0)->f[0x1B0/4] = speed_cap;
            }
        }
        walk_accel = accel_scale * 0.014800001f;
        walk_brake = 0.012f;
        if (((Hero *)D_001A4BE0)->b[0x3EF] != 0) {
            skid_factor = 2.6179938f - ((Hero *)D_001A4BE0)->f[0x1A8/4];
            if (skid_factor > 1.0f) {
                skid_factor = 1.0f;
            }
            if (skid_factor < 0.2f) {
                skid_factor = 0.2f;
            }
            walk_brake = 0.0068000006f;
            ((Hero *)D_001A4BE0)->f[0x1B0/4] = ((Hero *)D_001A4BE0)->f[0x1B0/4] * skid_factor;
        }
        turn_left_size = fabs_asm(((Hero *)D_001A4BE0)->f[0x1A8/4]);
        if ((((Hero *)D_001A4BE0)->f[0x2838/4] < 0.75f) && (turn_left_size > 0.61086524f)) {
            turn_factor = 1.0f - turn_left_size * 0.4f;
            if (turn_factor < 0.0f) {
                turn_factor = 0.0f;
            }
            ((Hero *)D_001A4BE0)->f[0x1B0/4] = ((Hero *)D_001A4BE0)->f[0x1B0/4] * turn_factor;
        }
        func_004C47F8(walk_accel, walk_brake);
        if ((((Hero *)D_001A4BE0)->b[0x3EC] != 0) || (((Hero *)D_001A4BE0)->h[0x1434/2] != 0) || ((((Hero *)D_001A4BE0)->i[0x16B0/4] == 1) && (func_004373F0(0x28, 2, 0, 0) != 0))) {
            if (((Hero *)D_001A4BE0)->b[0x25F4] == 0) {
                if ((((Hero *)D_001A4BE0)->h[0x1434/2] != 0) || ((((Hero *)D_001A4BE0)->i[0x16B0/4] == 1) && (func_004373F0(0x28, 2, 0, 0) != 0))) {
                    func_004C4848(((Hero *)D_001A4BE0)->f[0x1438/4]);
                } else {
                    func_004C4848(((Hero *)D_001A4BE0)->f[0x1A0/4]);
                }
            } else if ((((Hero *)D_001A4BE0)->h[0x1434/2] != 0) || ((((Hero *)D_001A4BE0)->i[0x16B0/4] == 1) && (func_004373F0(0x28, 2, 0, 0) != 0))) {
                func_004C4908((s32) (D_001A4BE0 + 0x1420));
            } else {
                func_004C4908((s32) (D_001A4BE0 + 0x190));
            }
        } else {
            func_004C4848(99999.0f);
        }
        func_004C4A78(0);
        if (((Hero *)D_001A4BE0)->h[0x214/2] != 0) {
            func_004CA000(5.0f, 0.2f, 0.35f);
        }
        if (((Hero *)D_001A4BE0)->h[0x36E/2] != 0) {
            func_004DF7F0((s32)D_001A4BE0 + 0xF0, (s32)D_001A4BE0 + 0x130, 0.010000001f);
            func_004C4938();
        } else {
            func_004DF7F0((s32)D_001A4BE0 + 0xF0, (s32)D_001A4BE0 + 0xF0, 0.0216f);
        }
        }
        break;
    case 0x80:
        {
        f32 tilt;
        s32 state_time;
        s32 ramp_frames;
        s32 touched_count;
        s32 i80;
        f32 lean;
        func_004C9C38(4, (s32) ((Hero *)D_001A4BE0)->ptr[0x25C0/4], 0xD);
        func_003CC0E0(0x16, 0);
        func_004C3F70(1.0f, 0);
        ((Hero *)D_001A4BE0)->f[0x1B0/4] = 0.23000002f;
        func_004BB2C8((s32)point, (s32) (D_001A4BE0 + 0x970), 0.24480002f);
        tilt = ((Hero *)D_001A4BE0)->f[0x2838/4] * 0.024434611f * point[0];
        if ((D_001D673C == 0) && (((Hero *)D_001A4BE0)->i[0x1B8/4] < 0x32)) {
            ((Hero *)D_001A4BE0)->f[0x1B0/4] = 0.6f;
        }
        state_time = ((Hero *)D_001A4BE0)->i[0x1B8/4];
        ramp_frames = 0x2A;
        if (state_time < ramp_frames) {
            tilt *= (f32)state_time / (f32)ramp_frames;
        }
        if ((state_time >= 0x12) && (func_004CA000(2.5f, 0.0f, 1.5f) != 0)) {
            ((Hero *)D_001A4BE0)->i[0x984/4] = 1;
        }
        if (((Hero *)D_001A4BE0)->f[0x2838/4] > 0.2f) {
            func_004C4368(0.0f, 0.0f, tilt);
        }
        func_004C47F8(0.040000003f, 0.006f);
        func_004C4848(99999.0f);
        if (D_001D673C != 0) {
            *(u128_t *)(work_vec) = *(u128_t *)(&((Hero *)D_001A4BE0)->q[0x2F0/16]);
            func_004DFA40((s32)work_vec, (s32)work_vec, 0.17f);
            func_00420410((s32) (D_001A4BE0 + 0x80), (s32)work_vec, (s32) (D_001A4BE0 + 0x980), 0.057600003f, 0.43200004f, 0.15f);
        } else {
            func_00420370((s32) (D_001A4BE0 + 0x88), (s32) (D_001A4BE0 + 0x980), ((Hero *)D_001A4BE0)->f[0x338/4] + 0.17f, 0.057600003f, 0.43200004f, 0.15f);
        }
        func_0038CE20((s32)work_vec, (s32)(D_001A4BE0 + 0x110), 3.0f);
        vec_add_ab((V4 *)work_vec, (V4 *)work_vec, (V4 *)(D_001A4BE0 + 0xE0));
        touched_count = func_003D4D00((s32)work_vec, 0, 0.57f, (s32) ((Hero *)D_001A4BE0)->ptr[0x25C0/4], 0);
        if (touched_count != 0) {
            func_0038CE20((s32)offset_vec, (s32)(D_001A4BE0 + 0x110), 7.0f);
            for (i80 = 0; i80 < touched_count; i80++) {
                if (func_003C4B50(((s32 *)D_001EC440)[i80]) != 0) {
                    func_0041EB10(((s32 *)D_001EC440)[i80], (s32) ((Hero *)D_001A4BE0)->ptr[0x25C0/4], 0x10000, (s32) (D_001A4BE0 + 0x80), (s32)offset_vec, 1.0f);
                }
            }
        }
        func_004BC480(0.024480002f, 0.43200004f);
        func_004BC4B0(0.036000002f, 0.43200004f);
        func_004BC4C8(0.0432f, 0.38880002f);
        lean = tilt * 27.0f;
        if (lean > 1.7f) {
            lean = 1.7f;
        } else if (lean < -1.7f) {
            lean = -1.7f;
        }
        ((Hero *)D_002F6CC0)->f[0x60/4] = -lean;
        ((Hero *)D_002F6CC0)->f[0x278/4] = lean * 0.5f;
        ((Hero *)D_002F6CC0)->f[0x1C8/4] = lean * 0.5f;
        }
        break;
    case 0x17:
    case 0x18:
        {
        vec_sub_ba((V4 *)(D_001A4BE0 + 0x190), (V4 *)(D_001A4BE0 + 0x510), (V4 *)(D_001A4BE0 + 0x500));
        ((Hero *)D_001A4BE0)->f[0x1A0/4] = func_0038D160(((Hero *)D_001A4BE0)->f[0x190/4], ((Hero *)D_001A4BE0)->f[0x194/4]);
        func_004C44A0(0, 0.057600003f, 0.28800002f, 0.12566371f);
        if (((Hero *)D_001A4BE0)->b[0x25F4] != 2) {
            func_00420760((s32)(D_001A4BE0 + 0x94), 0, 0.0f, 0.09424779f);
        }
        vec_sub_ab((V4 *)(D_001A4BE0 + 0xF0), (V4 *)(D_001A4BE0 + 0x500), (V4 *)(D_001A4BE0 + 0x80));
        func_003C4BB0((s32)(D_001A4BE0 + 0xF0), 0.080000006f);
        func_003C4138((s32)(D_001A4BE0 + 0x530), ((Hero *)D_001A4BE0)->f[0x88/4], 0.060000002f);
        }
        break;
    case 0x46:
    case 0x47:
        {
        vec_sub_ba((V4 *)(D_001A4BE0 + 0x190), (V4 *)(D_001A4BE0 + 0x510), (V4 *)(D_001A4BE0 + 0x500));
        ((Hero *)D_001A4BE0)->f[0x1A0/4] = func_0038D160(((Hero *)D_001A4BE0)->f[0x190/4], ((Hero *)D_001A4BE0)->f[0x194/4]);
        func_004C44A0(0, 0.028800001f, 0.28800002f, 0.09424779f);
        vec_sub_ab((V4 *)(D_001A4BE0 + 0xF0), (V4 *)(D_001A4BE0 + 0x500), (V4 *)(D_001A4BE0 + 0x80));
        func_003C4BB0((s32)(D_001A4BE0 + 0xF0), 0.034f);
        func_003C4138((s32)(D_001A4BE0 + 0x530), ((Hero *)D_001A4BE0)->f[0x88/4], 0.060000002f);
        }
        break;
    /* Probably the ledge shimmy left and right: the step is taken sideways along the ledge, and
       only if a ledge is found there too. */
    case 0x19:
    case 0x1A:
        {
        vec_sub_ba((V4 *)(D_001A4BE0 + 0x190), (V4 *)(D_001A4BE0 + 0x510), (V4 *)(D_001A4BE0 + 0x500));
        ((Hero *)D_001A4BE0)->f[0x1A0/4] = func_0038D160(((Hero *)D_001A4BE0)->f[0x190/4], ((Hero *)D_001A4BE0)->f[0x194/4]);
        func_004C44A0(0, 0.028800001f, 0.28800002f, 0.09424779f);
        vec_sub_ab((V4 *)hang_to_lip, (V4 *)(D_001A4BE0 + 0x510), (V4 *)(D_001A4BE0 + 0x500));
        qzero((V4 *)(D_001A4BE0 + 0xF0));
        if (((Hero *)D_001A4BE0)->u[0x25C4/4] == 0x19) {
            func_0038CE90((s32)side_vec, (s32)D_001A4BE0 + 0x2E0, (s32)hang_to_lip);
        } else {
            func_0038CE90((s32)side_vec, (s32)hang_to_lip, (s32)D_001A4BE0 + 0x2E0);
        }
        func_0038CF68((s32)side_vec, (s32)side_vec, 0.2f);
        vec_add_ba((V4 *)side_point, (V4 *)(D_001A4BE0 + 0x80), (V4 *)side_vec);
        if (func_004BE168((s32)D_001A4BE0 + 0x80, (s32)D_001A4BE0 + 0x90, 0) == 0) {
            break;
        }
        if (func_004BE168((s32)side_point, (s32)D_001A4BE0 + 0x90, (s32)point) != 0) {
            vec_sub_ba((V4 *)(D_001A4BE0 + 0xF0), (V4 *)point, (V4 *)(D_001A4BE0 + 0x80));
            func_0038CF68((s32)D_001A4BE0 + 0xF0, (s32)D_001A4BE0 + 0xF0, D_001DA540[(s32)((Hero *)D_001A4BE0)->f[0xC18/4]] * 0.5f);
        }
        }
        break;
    case 0x6:
    case 0x2C:
        func_004C42C8();
        if (((Hero *)D_001A4BE0)->h[0x1E0/2] == 0) {
            func_004C7210();
        }
        func_004C81B8();
        func_004C5BC0(0.7f, 0.0f);
        func_004DF7F0((s32)D_001A4BE0 + 0xF0, (s32)D_001A4BE0 + 0xF0, ((Hero *)D_001A4BE0)->f[0xA00/4]);
        if (func_004DFD98((s32)D_001A4BE0 + 0xF0) < -1.0000001f) {
            func_004DFDF0((s32)D_001A4BE0 + 0xF0, (s32)D_001A4BE0 + 0xF0, -1.0000001f);
        }
        break;
    case 0x79:
        ((Hero *)D_001A4BE0)->c[0x25ED] = 1;
        func_003C4138((s32)D_001A4BE0 + 0xA08, ((Hero *)D_001A4BE0)->f[0xA10/4], 0.0034906587f);
        func_003C4138((s32)D_001A4BE0 + 0xA0C, ((Hero *)D_001A4BE0)->f[0xA14/4], 0.0034906587f);
        func_004BB628(((Hero *)D_001A4BE0)->f[0xA08/4], ((Hero *)D_001A4BE0)->f[0xA0C/4], 0.0f);
        func_003E7DA0((s32)D_001A4BE0 + 0xF0, (s32)D_001A4BE0 + 0xF0, func_0038CED8((s32)D_001A4BE0 + 0xF0) * 0.88f);
        func_004DF7F0((s32)D_001A4BE0 + 0xF0, (s32)D_001A4BE0 + 0xF0, ((Hero *)D_001A4BE0)->f[0xA00/4]);
        if (func_004DFD98((s32)D_001A4BE0 + 0xF0) < -1.0000001f) {
            func_004DFDF0((s32)D_001A4BE0 + 0xF0, (s32)D_001A4BE0 + 0xF0, -1.0000001f);
        }
        break;
    /* Glide: a spring pulls the up speed towards a steady sink rate. */
    case 0x8:
        {
        f32 glide_speed;
        f32 sink_ratio;
        f32 sink_override;
        f32 glide_up_speed;
        if (func_004BEA50(3) == 2) {
            s32 heli_sound_slot = ((Hero *)D_001A4BE0)->i[0x279C/4];
            if (heli_sound_slot != -1) {
                u8 *sound_entry = (u8 *)D_001A30B0 + (heli_sound_slot << 7);
                if ((*(void **)(sound_entry + 0xDC) == ((Hero *)D_001A4BE0)->ptr[0x25C0/4]) && (*(u8 *)(sound_entry + 0xD0) != 0)) {
                    func_003A4F28(heli_sound_slot);
                }
            }
            ((Hero *)D_001A4BE0)->i[0x279C/4] = -1;
            func_004C9C38(3, (s32) ((Hero *)D_001A4BE0)->ptr[0x25C0/4], 2);
        } else {
            s32 pack_sound_slot = ((Hero *)D_001A4BE0)->i[0x2798/4];
            if (pack_sound_slot != -1) {
                u8 *sound_entry = (u8 *)D_001A30B0 + (pack_sound_slot << 7);
                if ((*(void **)(sound_entry + 0xDC) == ((Hero *)D_001A4BE0)->ptr[0x25C0/4]) && (*(u8 *)(sound_entry + 0xD0) != 0)) {
                    func_003A4F28(pack_sound_slot);
                }
            }
            ((Hero *)D_001A4BE0)->i[0x2798/4] = -1;
            func_004C9C38(4, (s32) ((Hero *)D_001A4BE0)->ptr[0x25C0/4], 0xD);
        }
        glide_speed = 0.060000002f;
        if (((Hero *)D_001A4BE0)->i[0x1318/4] == 3) {
            glide_speed = 0.10000001f;
        }
        sink_override = ((Hero *)D_001A4BE0)->f[0x284C/4];
        sink_ratio = 0.72f;
        if (sink_override != 0.0f) {
            sink_ratio = sink_override;
        }
        glide_up_speed = func_004DFD98((s32)D_001A4BE0 + 0xF0);
        func_004C3F70(glide_speed, 0);
        func_004C44A0(0, 0.036000002f, 0.43200004f, 0.25132743f);
        func_004C47F8(0.006f, 0.0028000001f);
        func_004C4848(99999.0f);
        func_004C81B8();
        func_004DFC08((s32)D_001A4BE0 + 0xF0, (s32)D_001A4BE0 + 0xF0);
        func_00420370((s32)&glide_up_speed, (s32)D_001A4BE0 + 0xA18, -glide_speed * sink_ratio, 0.036000002f, 0.43200004f, 0.34000003f);
        func_004DF7F0((s32)D_001A4BE0 + 0xF0, (s32)D_001A4BE0 + 0xF0, -glide_up_speed);
        if (((Hero *)D_001A4BE0)->f[0x88/4] < ((Hero *)D_001A4BE0)->f[0x460/4]) {
            func_003C4138((s32)D_001A4BE0 + 0x460, ((Hero *)D_001A4BE0)->f[0x88/4], 0.080000006f);
        }
        func_004BD870();
        }
        break;
    case 0x7:
    case 0x9:
    case 0xA:
    case 0xB:
    case 0xC:
    case 0xD:
    case 0xE:
    case 0xF:
    case 0x10:
    case 0x11:
    case 0x12:
    case 0x1B:
    case 0x38:
    case 0x45:
    case 0x48:
    case 0x54:
    case 0x5F:
    case 0x69:
    case 0x6B:
    case 0x73:
    case 0x86:
    case 0xA2:
    case 0xA7:
    case 0xAC:
        {
        s32 jump_push_frames;
        s32 jump_frames;
        s32 jump_state;
        f32 saved_speed;
        f32 water_jump_frame;
        f32 horizontal_speed;
        s32 hit_count;
        s32 i7;
        if ((((Hero *)D_001A4BE0)->u[0x25C4/4] == 0x1B) && (((Hero *)D_001A4BE0)->h[0x2884/2] == 0) && (((Hero *)D_001A4BE0)->i[0x1318/4] == 3)) {
            if (func_004C3F18(10.0f) != 0) {
                func_004C9B90(4, 0);
            }
        }
        if ((((Hero *)D_001A4BE0)->h[0x4F8/2] != 0) && (((Hero *)D_001A4BE0)->b[0x1474] != 0)) {
            ((Hero *)D_001A4BE0)->f[0x1B0/4] = ((Hero *)D_001A4BE0)->f[0x1B4/4];
        } else if (((Hero *)D_001A4BE0)->u[0x25C4/4] == 0x69) {
            ((Hero *)D_001A4BE0)->f[0x1B0/4] = ((Hero *)D_001A4BE0)->f[0x1B4/4];
            if ((((Hero *)D_001A4BE0)->b[0x46C] != 0) && (((Hero *)D_001A4BE0)->f[0x1B4/4] > 0.12340001f)) {
                ((Hero *)D_001A4BE0)->f[0x1B0/4] = 0.12340001f;
            }
        } else {
            if (((Hero *)D_001A4BE0)->b[0x46C] != 0) {
                func_004C3F70(0.12340001f, 0);
            }
            func_004C3F70(((Hero *)D_001A4BE0)->f[0x474/4], 0);
        }
        if (((Hero *)D_001A4BE0)->u[0x25C4/4] == 0x12) {
            if (((Hero *)D_001A4BE0)->i[0x1B8/4] == 0x11) {
                func_004BC250(3, 0x10, 1);
                if (D_001DFD90 != 0) {
                    func_0049CCB8(D_001DFD90, D_001DFD98, 0, ((Hero *)D_001A4BE0)->f[0x80/4], ((Hero *)D_001A4BE0)->f[0x84/4], 0.4f, 0.35f);
                }
            }
            water_jump_frame = ((Hero *)D_001A4BE0)->f[0xC18/4];
            if ((water_jump_frame >= 4.0f) && (water_jump_frame <= 7.0f)) {
                func_004BBFA0(7, 0, 0);
            }
        }
        jump_push_frames = ((Hero *)D_001A4BE0)->h[0x47C/2];
        jump_frames = ((Hero *)D_001A4BE0)->i[0x1B8/4];
        if (jump_frames == jump_push_frames) {
            *(u128_t *)(&((Hero *)D_001A4BE0)->q[0x430/16]) = *(u128_t *)(&((Hero *)D_001A4BE0)->q[0x80/16]);
        }
        if ((((Hero *)D_001A4BE0)->b[0x46C] != 0) || ((jump_frames < jump_push_frames) && (jump_state = ((Hero *)D_001A4BE0)->u[0x25C4/4], (jump_state != 0xB)) && (jump_state != 0x10) && (jump_state != 0xC) && (jump_state != 0x11) && (jump_state != 0x1B) && (jump_state != 0x48))) {
            if (((Hero *)D_001A4BE0)->b[0x25E4] != 5) {
                func_004C44A0(0, 0.0216f, 0.28800002f, 0.30019665f);
            }
            saved_speed = ((Hero *)D_001A4BE0)->f[0x1B4/4];
            if (((Hero *)D_001A4BE0)->b[0x46C] >= 2) {
                ((Hero *)D_001A4BE0)->f[0x1B4/4] = saved_speed * 0.4f;
            }
            if ((((Hero *)D_001A4BE0)->h[0x1434/2] != 0) || ((((Hero *)D_001A4BE0)->i[0x16B0/4] == 1) && (func_004373F0(0x28, 2, 0, 0) != 0))) {
                func_004C4848(((Hero *)D_001A4BE0)->f[0x1438/4]);
            } else {
                func_004C4848(99999.0f);
            }
            ((Hero *)D_001A4BE0)->f[0x1B4/4] = saved_speed;
            if (((Hero *)D_001A4BE0)->b[0x46C] != 1) {
                func_004C47F8(((Hero *)D_001A4BE0)->f[0x4D0/4], ((Hero *)D_001A4BE0)->f[0x4D4/4]);
            }
            if (((Hero *)D_001A4BE0)->b[0x46C] != 0) {
                if (D_001D52FC->i[0x1D4/4] != 0) {
                    if (((Hero *)D_001A4BE0)->h[0x36A/2] != 0) {
                        ((Hero *)D_001A4BE0)->f[0x1B4/4] = 0.0f;
                    }
                }
                if (((Hero *)D_001A4BE0)->b[0x46C] != 0) {
                    func_004C9A80(((Hero *)D_001A4BE0)->f[0x4D4/4]);
                }
            }
            func_004C5BC0(0.5f, 0.040000003f);
            if (((Hero *)D_001A4BE0)->u[0x25C4/4] == 9) {
                s32 run_jump_frames = ((Hero *)D_001A4BE0)->i[0x1B8/4];
                if (run_jump_frames < (((Hero *)D_001A4BE0)->h[0x47C/2] + 3)) {
                    func_004DFA60((s32)(D_001A4BE0 + 0xF0), (s32)(D_001A4BE0 + 0xF0), (f32) run_jump_frames * 0.0064000003f);
                }
            }
            if (((Hero *)D_001A4BE0)->u[0x25C4/4] == 0xA) {
                s32 long_jump_frames = ((Hero *)D_001A4BE0)->i[0x1B8/4];
                if (long_jump_frames < 0x1C) {
                    func_004DFA60((s32)(D_001A4BE0 + 0xF0), (s32)(D_001A4BE0 + 0xF0), (f32) long_jump_frames * 0.021200001f);
                }
            }
            if ((((Hero *)D_001A4BE0)->i[0x1B8/4] < 8) && (((Hero *)D_001A4BE0)->f[0x2838/4] > 0.2f)) {
                *(u128_t *)(point) = *(u128_t *)(&((Hero *)D_001A4BE0)->q[0x80/16]);
                func_004DFB68((s32)point, (s32)point, 0.5f);
                func_004DFA60((s32)work_vec, (s32)point, 0.95f);
                if (func_003D3CB0((s32)point, (s32)work_vec, 4, (s32) ((Hero *)D_001A4BE0)->ptr[0x25C0/4], 0) != 0) {
                    ((Hero *)D_001A4BE0)->h[0x4F4/2] = 1;
                }
            }
        } else {
            func_004C7210();
            if (((Hero *)D_001A4BE0)->u[0x25C4/4] == 0x12) {
                horizontal_speed = func_0038CED8((s32)(D_001A4BE0 + 0xF0));
                if (horizontal_speed > 0.07400001f) {
                    horizontal_speed = 0.07400001f;
                }
                func_0038CFB8((s32)(D_001A4BE0 + 0xF0), (s32)(D_001A4BE0 + 0xF0), horizontal_speed);
            }
        }
        {
        f32 ground_z = ((Hero *)D_001A4BE0)->f[0x338/4];
        f32 eased_z = ((Hero *)D_001A4BE0)->f[0x460/4];
        if (eased_z < ground_z) {
            f32 next_z = eased_z + 0.120000005f;
            ((Hero *)D_001A4BE0)->f[0x460/4] = next_z;
            if (ground_z < next_z) {
                ((Hero *)D_001A4BE0)->f[0x460/4] = ground_z;
            }
        }
        }
        {
        f32 pos_z = ((Hero *)D_001A4BE0)->f[0x88/4];
        if (pos_z < ((Hero *)D_001A4BE0)->f[0x460/4]) {
            ((Hero *)D_001A4BE0)->f[0x460/4] = pos_z;
        }
        }
        if ((((Hero *)D_001A4BE0)->h[0x47C/2] < ((Hero *)D_001A4BE0)->i[0x1B8/4]) && (func_004DFD98((s32)(D_001A4BE0 + 0xF0)) < 0.001f) && ((((Hero *)D_001A4BE0)->b[0x46D] == 0) || (((Hero *)D_001A4BE0)->i[0x1B8/4] > ((Hero *)D_001A4BE0)->i[0x404/4])) && ((((Hero *)D_001A4BE0)->u[0x25C4/4] != 0xE) || (((Hero *)D_001A4BE0)->i[0x1B8/4] >= 0xF))) {
            f32 apex_gravity = ((Hero *)D_001A4BE0)->f[0x428/4];
            ((Hero *)D_001A4BE0)->b[0x46E] = 1;
            if (apex_gravity != 0.0f) {
                ((Hero *)D_001A4BE0)->f[0x4F0/4] = apex_gravity;
            }
        }
        if (((Hero *)D_001A4BE0)->b[0x25E4] == 0) {
            func_004C81B8();
        }
        if (((Hero *)D_001A4BE0)->b[0x25E4] == 1) {
            func_004C8F30();
        }
        jump_state = ((Hero *)D_001A4BE0)->u[0x25C4/4];
        if ((jump_state == 0x10) || (jump_state == 0xD)) {
            if (D_001439F4[0] != 2) {
                func_00426510((s32)(D_001A4BE0 + 0x1B90), (((Hero *)D_001A4BE0)->i[0x1B8/4] < 0xB) ? 0 : 2);
            }
        }
        if (((Hero *)D_001A4BE0)->u[0x25C4/4] == 0x86) {
            func_00426510((s32)(D_001A4BE0 + 0x1B90), (((Hero *)D_001A4BE0)->i[0x1B8/4] < 0xC) ? 0 : 2);
        }
        if ((((Hero *)D_001A4BE0)->u[0x25C4/4] == 0x10) && (((Hero *)D_001A4BE0)->i[0x1B8/4] >= 8) && (((Hero *)D_001A4BE0)->f[0xC18/4] < 28.0f)) {
            func_004DF9D0((s32)point, 1, 0.8f, 0.0f, 0.3f);
            hit_count = func_003D4D00((s32)point, 0, 0.9f, (s32) ((Hero *)D_001A4BE0)->ptr[0x25C0/4], 0);
            if (hit_count != 0) {
                func_0038CE20((s32)work_vec, (s32)D_001A4BE0 + 0x110, 7.0f);
                for (i7 = 0; i7 < hit_count; i7++) {
                    if (func_003C4B50(((s32 *)D_001EC440)[i7]) != 0) {
                        func_0041EB10(((s32 *)D_001EC440)[i7], (s32) ((Hero *)D_001A4BE0)->ptr[0x25C0/4], 0x10000, (s32)D_001A4BE0 + 0x80, (s32)work_vec, 1.0f);
                    }
                }
            }
        }
        func_004C6BC0();
        func_004BD870();
        }
        break;
    case 0x16:
    case 0xB1:
        {
        f32 knockback_speed;
        f32 knockback_decel;
        knockback_speed = func_004DFCF0((s32)(D_001A4BE0 + 0xF0));
        knockback_decel = 0.0016000001f;
        if ((((Hero *)D_001A4BE0)->h[0x36E/2] == 0) && (((Hero *)D_001A4BE0)->i[0x1B8/4] >= 9)) {
            knockback_decel = 0.004f;
        }
        knockback_speed = knockback_speed - knockback_decel;
        if (knockback_speed < 0.0f) {
            knockback_speed = 0.0f;
        }
        if (((Hero *)D_001A4BE0)->b[0x1479] != 0) {
            func_004CA000(3.7f, 0.0f, 0.35f);
        }
        func_004DFE70((s32)D_001A4BE0 + 0xF0, (s32)D_001A4BE0 + 0xF0, knockback_speed);
        func_004DF7F0((s32)D_001A4BE0 + 0xF0, (s32)D_001A4BE0 + 0xF0, 0.004f);
        }
        break;
    case 0x91:
        qzero((V4 *)(D_001A4BE0 + 0xF0));
        if (((Hero *)D_001A4BE0)->h[0x36E/2] != 0) {
            ((Hero *)D_001A4BE0)->f[0xF8/4] = -0.46000004f;
        }
        break;
    case 0x66:
        {
        f32 goal_distance;
        f32 goal_accel_scale;
        s32 near_count;
        s32 i66;
        void *near_moby;
        vec_sub_ab((V4 *)point, (V4 *)(D_001A4BE0 + 0x1B40), (V4 *)(D_001A4BE0 + 0x80));
        ((Hero *)D_001A4BE0)->f[0x1A0/4] = func_0038D160(point[0], point[1]);
        if (D_001D673C != 0) {
            goal_distance = func_0038CEA8((s32)point);
        } else {
            goal_distance = func_0038CED8((s32)point);
        }
        if (goal_distance > 0.3f) {
            if (D_001D673C != 0) {
                Hero *hero_gravity = (Hero *)D_001A4BE0;
                hero_gravity->f[0x2838/4] = 1.0f;
                *(u128_t *)(&hero_gravity->q[0x190/16]) = *(u128_t *)(&hero_gravity->q[0x1B60/16]);
                hero_gravity->f[0x1B0/4] = goal_distance;
                if (goal_distance < D_001DBD84[2]) {
                    hero_gravity->f[0x1B0/4] = D_001DBD84[1] * 0.020000001f;
                } else {
                    hero_gravity->f[0x1B0/4] = D_001DBD84[5] * 0.020000001f;
                }
            } else {
                Hero *hero_flat = (Hero *)D_001A4BE0;
                hero_flat->f[0x2838/4] = 1.0f;
                hero_flat->f[0x1A0/4] = func_0038D160(point[0], point[1]);
                hero_flat->f[0x1B0/4] = goal_distance;
                if (goal_distance < D_001DBD84[2]) {
                    hero_flat->f[0x1B0/4] = D_001DBD84[1] * 0.020000001f;
                } else {
                    hero_flat->f[0x1B0/4] = D_001DBD84[5] * 0.020000001f;
                }
            }
            if (((Hero *)D_001A4BE0)->b[0x25E4] == 1) {
                ((Hero *)D_001A4BE0)->f[0x1B0/4] = 0.018000001f;
            }
        } else {
            if (D_001D673C != 0) {
                ((Hero *)D_001A4BE0)->f[0x2838/4] = 1.0f;
                *(u128_t *)(&((Hero *)D_001A4BE0)->q[0x190/16]) = *(u128_t *)(&((Hero *)D_001A4BE0)->q[0x1B60/16]);
                ((Hero *)D_001A4BE0)->f[0x1B0/4] = 0.0f;
            } else {
                ((Hero *)D_001A4BE0)->f[0x2838/4] = 1.0f;
                ((Hero *)D_001A4BE0)->f[0x1A0/4] = ((Hero *)D_001A4BE0)->f[0x1B4C/4];
                ((Hero *)D_001A4BE0)->f[0x1B0/4] = 0.0f;
            }
        }
        goal_accel_scale = 1.0f;
        if (((Hero *)D_001A4BE0)->b[0x25E4] == 3) {
            func_004C44A0(0, 0.0432f, 0.43200004f, 0.16406097f);
        } else if (((Hero *)D_001A4BE0)->b[0x25E4] == 1) {
            func_004C44A0(0, 0.0432f, 0.43200004f, 0.15707964f);
        } else if (((Hero *)D_001A4BE0)->b[0x25E4] == 0) {
            func_004C44A0(0, 0.0432f, 0.43200004f, 0.15707964f);
        }
        if (((Hero *)D_001A4BE0)->b[0x25E4] == 0) {
            func_004C81B8();
        }
        func_004C47F8(goal_accel_scale * 0.014800001f, 0.012f);
        if (D_001D673C != 0) {
            func_004C4908((s32)(D_001A4BE0 + 0x190));
        } else {
            func_004C4848(99999.0f);
        }
        if (((Hero *)D_001A4BE0)->b[0x25E4] == 0) {
            func_004C4A78(0);
        }
        if (((Hero *)D_001A4BE0)->h[0x36E/2] != 0) {
            func_004DF7F0((s32)D_001A4BE0 + 0xF0, (s32)D_001A4BE0 + 0x110, 0.010000001f);
            func_004C4938();
        } else {
            func_004DF7F0((s32)D_001A4BE0 + 0xF0, (s32)D_001A4BE0 + 0xF0, 0.0216f);
        }
        *(u128_t *)work_vec = *(u128_t *)(&((Hero *)D_001A4BE0)->q[0xE0/16]);
        near_count = func_003D4D00((s32)work_vec, 0, ((Hero *)D_001A4BE0)->f[0x284/4] + 0.2f, (s32) ((Hero *)D_001A4BE0)->ptr[0x25C0/4], 0);
        for (i66 = 0; i66 < near_count; i66++) {
            near_moby = ((void **)D_001EC440)[i66];
            if ((near_moby != 0) && (*(s16 *)((u8 *)near_moby + 0xAA) == 0xCB)) {
                func_0041EB10((s32)near_moby, (s32) ((Hero *)D_001A4BE0)->ptr[0x25C0/4], 0x10000, (s32)D_001A4BE0 + 0xE0, (s32)D_001D66B0, 100.0f);
            }
        }
        }
        break;
    case 0x67:
        vec_sub_ab((V4 *)point, (V4 *)(D_001A4BE0 + 0x1B40), (V4 *)(D_001A4BE0 + 0x80));
        if (func_0038CE68((s32)point, (s32)(D_001A4BE0 + 0x160)) < 0.0f) {
            qzero((V4 *)(D_001A4BE0 + 0x160));
        }
        qzero((V4 *)(D_001A4BE0 + 0xF0));
        func_004C9A80(0.0108f);
        func_004C4A78(0);
        if (((Hero *)D_001A4BE0)->h[0x36E/2] != 0) {
            func_004DF7F0((s32)D_001A4BE0 + 0xF0, (s32)D_001A4BE0 + 0x110, 0.010000001f);
            func_004C4938();
        } else {
            func_004DF7F0((s32)D_001A4BE0 + 0xF0, (s32)D_001A4BE0 + 0xF0, 0.0216f);
        }
        break;
    case 0x68:
        qzero((V4 *)(D_001A4BE0 + 0xF0));
        ((Hero *)D_001A4BE0)->i[0x1B4/4] = 0;
        func_004C4848(99999.0f);
        if (((Hero *)D_001A4BE0)->b[0x25E4] == 0) {
            func_004C4A78(0);
        }
        if (((Hero *)D_001A4BE0)->h[0x36E/2] != 0) {
            func_004DF7F0((s32)D_001A4BE0 + 0xF0, (s32)D_001A4BE0 + 0x110, 0.010000001f);
            func_004C4938();
        } else {
            func_004DF7F0((s32)D_001A4BE0 + 0xF0, (s32)D_001A4BE0 + 0xF0, 0.0216f);
        }
        break;
    case 0x6A:
        {
        f32 bubble_wait_min;
        f32 bubble_wait_max;
        qzero((V4 *)(D_001A4BE0 + 0xF0));
        bubble_wait_min = ((Hero *)D_001A4BE0)->f[0x354/4];
        bubble_wait_max = ((Hero *)D_001A4BE0)->f[0x88/4];
        if ((0.5f * (f32)((Hero *)D_001A4BE0)->i[0x1B70/4]) < (bubble_wait_min - bubble_wait_max)) {
            func_004DFC08((s32)D_001A4BE0 + 0xF0, (s32)D_001A4BE0 + 0xF0);
            func_004DF7F0((s32)D_001A4BE0 + 0xF0, (s32)D_001A4BE0 + 0xF0, 0.0050000004f);
        } else {
            func_004DFC08((s32)D_001A4BE0 + 0xF0, (s32)D_001A4BE0 + 0xF0);
            func_004DF7F0((s32)D_001A4BE0 + 0xF0, (s32)D_001A4BE0 + 0xF0, 0.020000001f);
        }
        }
        break;
    case 0x7D:
        qzero((V4 *)(D_001A4BE0 + 0xF0));
        func_004DFC08((s32)D_001A4BE0 + 0xF0, (s32)D_001A4BE0 + 0xF0);
        func_004DF7F0((s32)D_001A4BE0 + 0xF0, (s32)D_001A4BE0 + 0xF0, 0.020000001f);
        break;
    case 0x3F:
    case 0x43:
        func_004CA000(3.7f, 0.0f, 0.35f);
        func_004C3F70(1.0f, 0);
        ((Hero *)D_001A4BE0)->f[0x1B0/4] = 0.0f;
        func_004C47F8(0.0f, 0.00504f);
        qzero((V4 *)(D_001A4BE0 + 0xF0));
        func_004C4A78(0);
        if (((Hero *)D_001A4BE0)->h[0x36E/2] != 0) {
            func_004DF7F0((s32)D_001A4BE0 + 0xF0, (s32)D_001A4BE0 + 0x130, 0.010000001f);
            func_004C4938();
        } else {
            func_004DF7F0((s32)D_001A4BE0 + 0xF0, (s32)D_001A4BE0 + 0xF0, 0.0216f);
        }
        break;
    case 0x4D:
        {
        Rec2C *move_row;
        s32 lunge_target;
        f32 lunge_distance;
        s32 hand_point;
        f32 lunge_speed;
        lunge_target = ((Hero *)D_001A4BE0)->i[0xBC4/4];
        move_row = &D_002F8A50[((Hero *)D_001A4BE0)->h[0xBDC/2]];
        ((Hero *)D_001A4BE0)->f[0x1B0/4] = 0.0f;
        lunge_speed = 0.09f;
        if (lunge_target != 0) {
            lunge_distance = func_0038CF38((s32)D_001A4BE0 + 0x80, lunge_target + 0x10);
            if (lunge_distance > 1.1f) {
                lunge_speed = 0.15f;
            }
            if (lunge_distance > 0.7f) {
                lunge_speed = 0.11400001f;
            }
        }
        if (move_row->w[1] == 0) {
            if (((Hero *)D_001A4BE0)->f[0xC18/4] < 7.5f) {
                ((Hero *)D_001A4BE0)->f[0x1B0/4] = lunge_speed;
            }
        } else if (move_row->w[1] == 1) {
            if (((Hero *)D_001A4BE0)->f[0xC18/4] < 7.5f) {
                ((Hero *)D_001A4BE0)->f[0x1B0/4] = lunge_speed;
            }
        }
        if ((((Hero *)D_001A4BE0)->i[0xC0C/4] == 0) && ((f32)move_row->w[7] <= ((Hero *)D_001A4BE0)->f[0xC18/4]) && (((Hero *)D_001A4BE0)->f[0xC18/4] <= (f32)move_row->w[8])) {
            hand_point = 2;
            if (move_row->w[1] == 1) {
                hand_point = 0;
            }
            func_003C2F58((s32)((Hero *)D_001A4BE0)->ptr[0x25C0/4], hand_point, (s32)work_vec);
            func_003C2F58((s32)((Hero *)D_001A4BE0)->ptr[0x25C0/4], hand_point | 1, (s32)offset_vec);
            vec_add_ab((V4 *)point, (V4 *)work_vec, (V4 *)offset_vec);
            func_0038CE20((s32)point, (s32)point, 0.5f);
            func_0041E820((s32)((Hero *)D_001A4BE0)->ptr[0x25C0/4], 0.25f, (s32)point, 0x10000, 1.0f, 1.0f, 0, 1, 0);
        }
        func_003C4138((s32)D_001A4BE0 + 0xC00, 1.0f, 0.2f);
        if ((((Hero *)D_001A4BE0)->i[0xBC8/4] != 0) || (((Hero *)D_001A4BE0)->i[0xBC4/4] != 0)) {
            ((Hero *)D_001A4BE0)->f[0x1A0/4] = ((Hero *)D_001A4BE0)->f[0xBCC/4];
            func_004C44A0(0, 0.072000004f, 0.28800002f, 0.3385939f);
        } else {
            func_004C7BD0(3.0f, 0.7853982f, 0.7853982f);
        }
        func_004C47F8(0.014800001f, 0.0112000005f);
        if (((Hero *)D_001A4BE0)->i[0xBC8/4] != 0) {
            if (((Hero *)D_001A4BE0)->b[0x25F4] == 2) {
                func_004C4908((s32)D_001A4BE0 + 0xBA0);
            } else {
                func_004C4848(((Hero *)D_001A4BE0)->f[0xBCC/4]);
            }
        } else {
            func_004C4848(99999.0f);
        }
        if (((Hero *)D_001A4BE0)->h[0x36E/2] != 0) {
            ((Hero *)D_001A4BE0)->f[0xF8/4] = ((Hero *)D_001A4BE0)->f[0x118/4] - 0.010000001f;
            func_004C4938();
        } else {
            ((Hero *)D_001A4BE0)->f[0xF8/4] = ((Hero *)D_001A4BE0)->f[0xF8/4] - 0.0216f;
        }
        func_004CA000(0.7f, 0.0f, 0.3f);
        }
        break;
    case 0x4B:
        func_004C3F70(0.040000003f, 0);
        func_004C44A0(0, 0.057600003f, 0.28800002f, 0.19896755f);
        func_004C47F8(0.006f, 0.0028000001f);
        func_004C4848(99999.0f);
        func_004DFC08((s32)(D_001A4BE0 + 0xF0), (s32)(D_001A4BE0 + 0xF0));
        func_004DF7F0((s32)(D_001A4BE0 + 0xF0), (s32)(D_001A4BE0 + 0xF0), 0.028800003f);
        break;
    case 0x4E:
    case 0x7B:
        ((Hero *)D_001A4BE0)->f[0x1A0/4] = ((Hero *)D_001A4BE0)->f[0x34C/4];
        ((Hero *)D_001A4BE0)->f[0x1B0/4] = 0.11000001f;
        func_004C67B0(0.010000001f);
        func_004DF7F0((s32)D_001A4BE0 + 0xF0, (s32)D_001A4BE0 + 0x130, 0.0072000003f);
        break;
    case 0x4F:
        qzero((V4 *)(D_001A4BE0 + 0xF0));
        func_004DF7F0((s32)(D_001A4BE0 + 0xF0), (s32)(D_001A4BE0 + 0xF0), 0.0048f);
        break;
    case 0x41:
        func_004C3F70(0.06600001f, 0);
        if (((Hero *)D_001A4BE0)->h[0x1E0/2] == 0) {
            func_004C7210();
        }
        func_004DF7F0((s32)D_001A4BE0 + 0xF0, (s32)D_001A4BE0 + 0xF0, 0.0048f);
        if (((Hero *)D_001A4BE0)->f[0xF8/4] < -0.20000002f) {
            ((Hero *)D_001A4BE0)->f[0xF8/4] = -0.20000002f;
        }
        break;
    case 0x44:
        if (((Hero *)D_001A4BE0)->f[0xF8/4] > 0.0f) {
            func_004BB628(0.0f, 0.25132743f, 0.0f);
        }
        func_004DF7F0((s32)D_001A4BE0 + 0xF0, (s32)D_001A4BE0 + 0xF0, 0.008f);
        break;
    case 0x40:
    case 0x4C:
        {
        f32 turn_gain;
        f32 turn_cap;
        f32 stick_angle_now;
        f32 skid_speed_cap;
        func_004C3F70(0.06600001f, 0);
        turn_cap = 0.19896755f;
        turn_gain = 0.04752f;
        if (((Hero *)D_001A4BE0)->b[0x3EF] != 0) {
            turn_cap = 0.23387413f;
            turn_gain = 0.053280003f;
        }
        func_004C44A0(0, turn_gain, 0.21600002f, turn_cap);
        func_004C47F8(0.014800001f, 0.012f);
        if (((Hero *)D_001A4BE0)->f[0x174/4] < 0.014f) {
            ((Hero *)D_001A4BE0)->b[0x3EC] = 1;
            if ((fabs_asm(((Hero *)D_001A4BE0)->f[0x1A8/4]) > 1.7453293f) && (((Hero *)D_001A4BE0)->f[0x2838/4] > 0.8f)) {
                ((Hero *)D_001A4BE0)->b[0x3EF] = 1;
            }
        }
        stick_angle_now = func_00437520(0, 0);
        if (func_0038DBA0(stick_angle_now, func_00437520(2, 0)) > 2.6179938f) {
            if ((fabs_asm(((Hero *)D_001A4BE0)->f[0x1A8/4]) > 1.2217305f) && (((Hero *)D_001A4BE0)->f[0x2838/4] > 0.8f)) {
                ((Hero *)D_001A4BE0)->b[0x3EF] = 1;
                ((Hero *)D_001A4BE0)->b[0x3EC] = 1;
            }
        }
        if (fabs_asm(((Hero *)D_001A4BE0)->f[0x1A8/4]) < 0.08726646f) {
            ((Hero *)D_001A4BE0)->b[0x3EC] = 0;
        }
        if (((Hero *)D_001A4BE0)->b[0x3EF] != 0) {
            if (fabs_asm(((Hero *)D_001A4BE0)->f[0x1A8/4]) < 0.06981317f) {
                ((Hero *)D_001A4BE0)->b[0x3EF] = 0;
            }
            if (((Hero *)D_001A4BE0)->b[0x3EF] != 0) {
                skid_speed_cap = 0.06600001f - fabs_asm(((Hero *)D_001A4BE0)->f[0x1A8/4]) * 0.080000006f / 3.1415927f;
                if (skid_speed_cap < 0.0f) {
                    skid_speed_cap = 0.0f;
                }
                if (skid_speed_cap < ((Hero *)D_001A4BE0)->f[0x1B0/4]) {
                    ((Hero *)D_001A4BE0)->f[0x1B0/4] = skid_speed_cap;
                }
            }
        }
        if (((Hero *)D_001A4BE0)->b[0x3EC] != 0) {
            func_004C4848(((Hero *)D_001A4BE0)->f[0x1A0/4]);
        } else {
            func_004C4848(99999.0f);
        }
        func_004C4A78(0);
        if (((Hero *)D_001A4BE0)->h[0x36E/2] != 0) {
            func_004DF7F0((s32)D_001A4BE0 + 0xF0, (s32)D_001A4BE0 + 0x130, 0.010000001f);
            func_004C4938();
        } else {
            func_004DF7F0((s32)D_001A4BE0 + 0xF0, (s32)D_001A4BE0 + 0xF0, 0.0216f);
        }
        }
        break;
    case 0x42:
        {
        f32 slide_speed;
        slide_speed = func_0038CED8((s32)(D_001A4BE0 + 0xF0));
        if (((Hero *)D_001A4BE0)->h[0x36E/2] != 0) {
            slide_speed *= 0.94f;
        } else {
            slide_speed *= 0.76f;
        }
        func_003E7DA0((s32)(D_001A4BE0 + 0xF0), (s32)(D_001A4BE0 + 0xF0), slide_speed);
        ((Hero *)D_001A4BE0)->i[0xF8/4] = 0;
        if (((Hero *)D_001A4BE0)->h[0x36E/2] != 0) {
            func_004DF7F0((s32)(D_001A4BE0 + 0xF0), (s32)(D_001A4BE0 + 0xF0) + 0x30, 0.0088f);
        } else {
            func_004DF7F0((s32)(D_001A4BE0 + 0xF0), (s32)(D_001A4BE0 + 0xF0), 0.004f);
        }
        }
        break;
    case 0x49:
    case 0x4A:
        {
        ((Hero *)D_001A4BE0)->f[0xC00/4] = 1.3f;
        vec_sub_ba((V4 *)(D_001A4BE0 + 0x190), (V4 *)(D_001A4BE0 + 0x510), (V4 *)(D_001A4BE0 + 0x500));
        ((Hero *)D_001A4BE0)->f[0x1A0/4] = func_0038D160(((Hero *)D_001A4BE0)->f[0x190/4], ((Hero *)D_001A4BE0)->f[0x194/4]);
        func_004C44A0(0, 0.028800001f, 0.28800002f, 0.09424779f);
        vec_sub_ab((V4 *)hang_to_lip, (V4 *)(D_001A4BE0 + 0x510), (V4 *)(D_001A4BE0 + 0x500));
        qzero((V4 *)(D_001A4BE0 + 0xF0));
        if (((Hero *)D_001A4BE0)->u[0x25C4/4] == 0x49) {
            func_0038CE90((s32)side_vec, (s32)D_001A4BE0 + 0x2E0, (s32)hang_to_lip);
        } else {
            func_0038CE90((s32)side_vec, (s32)hang_to_lip, (s32)D_001A4BE0 + 0x2E0);
        }
        func_0038CF68((s32)side_vec, (s32)side_vec, 0.2f);
        vec_add_ba((V4 *)side_point, (V4 *)(D_001A4BE0 + 0x80), (V4 *)side_vec);
        if (func_004BE168((s32)D_001A4BE0 + 0x80, (s32)D_001A4BE0 + 0x90, 0) == 0) {
            break;
        }
        if (func_004BE168((s32)side_point, (s32)D_001A4BE0 + 0x90, (s32)point) != 0) {
            vec_sub_ba((V4 *)(D_001A4BE0 + 0xF0), (V4 *)point, (V4 *)(D_001A4BE0 + 0x80));
            func_0038CF68((s32)D_001A4BE0 + 0xF0, (s32)D_001A4BE0 + 0xF0, D_002F2380[(s32)((Hero *)D_001A4BE0)->f[0xC18/4]] * 0.5f);
        }
        }
        break;
    case 0x51:
    case 0x56:
    case 0x59:
        func_004CA000(3.7f, 0.0f, 0.35f);
        func_004C3F70(1.0f, 0);
        ((Hero *)D_001A4BE0)->f[0x1B0/4] = 0.0f;
        func_004C47F8(0.0f, 0.007080001f);
        qzero((V4 *)(D_001A4BE0 + 0xF0));
        func_004C9A80(0.007080001f);
        func_004C4A78(0);
        if (((Hero *)D_001A4BE0)->h[0x36E/2] != 0) {
            func_004DF7F0((s32)D_001A4BE0 + 0xF0, (s32)D_001A4BE0 + 0x130, 0.010000001f);
            func_004C4938();
        } else {
            func_004DF7F0((s32)D_001A4BE0 + 0xF0, (s32)D_001A4BE0 + 0xF0, 0.0216f);
        }
        break;
    case 0x57:
        ((Hero *)D_001A4BE0)->f[0x1A0/4] = ((Hero *)D_001A4BE0)->f[0x34C/4];
        ((Hero *)D_001A4BE0)->f[0x1B0/4] = 0.11000001f;
        func_004C67B0(0.010000001f);
        func_004DF7F0((s32)(D_001A4BE0 + 0xF0), (s32)D_001A4BE0 + 0x130, 0.0072000003f);
        break;
    case 0x58:
        qzero((V4 *)(D_001A4BE0 + 0xF0));
        break;
    case 0x53:
        func_004C3F70(0.10000001f, 0);
        if (((Hero *)D_001A4BE0)->h[0x1E0/2] == 0) {
            func_004C7210();
        }
        if (((Hero *)D_001A4BE0)->h[0x202/2] >= 0x12) {
            func_0041E820((s32)((Hero *)D_001A4BE0)->ptr[0x25C0/4], 1.0f, (s32)D_001A4BE0 + 0x80, 0xA, 1.0f, 1.0f, 0, 1, 0);
        }
        func_004DF7F0((s32)D_001A4BE0 + 0xF0, (s32)D_001A4BE0 + 0xF0, 0.008400001f);
        if (((Hero *)D_001A4BE0)->f[0xF8/4] < -0.3f) {
            ((Hero *)D_001A4BE0)->f[0xF8/4] = -0.3f;
        }
        break;
    case 0x52:
        {
        f32 turn_amount;
        f32 accel_factor;
        f32 stick_factor;
        turn_amount = func_0038DBA0(((Hero *)D_001A4BE0)->f[0x98/4], ((Hero *)D_001A4BE0)->f[0x1A0/4]);
        func_004C3F70(0.10000001f, 0);
        if (((Hero *)D_001A4BE0)->f[0x1B0/4] < 0.055000007f) {
            ((Hero *)D_001A4BE0)->f[0x1B0/4] = 0.055000007f;
        }
        accel_factor = 1.0f;
        accel_factor -= turn_amount * 0.3f;
        stick_factor = ((Hero *)D_001A4BE0)->f[0x2838/4] + 0.35f;
        if (accel_factor < 0.0f) {
            accel_factor = 0.0f;
        }
        func_004C44A0(0, stick_factor * 0.050400004f, 0.14400001f, stick_factor * 0.16406097f);
        func_004C47F8(accel_factor * 0.014800001f, 0.012f);
        if ((((Hero *)D_001A4BE0)->b[0x3EC] != 0) && (((Hero *)D_001A4BE0)->h[0x368/2] == 0)) {
            func_004C4848(((Hero *)D_001A4BE0)->f[0x1A0/4]);
        } else {
            func_004C4848(99999.0f);
        }
        func_004C4A78(0);
        if (((Hero *)D_001A4BE0)->h[0x36E/2] != 0) {
            func_004DF7F0((s32)D_001A4BE0 + 0xF0, (s32)D_001A4BE0 + 0x130, 0.010000001f);
            func_004C4938();
        } else {
            func_004DF7F0((s32)D_001A4BE0 + 0xF0, (s32)D_001A4BE0 + 0xF0, 0.0216f);
        }
        }
        break;
    case 0x55:
        {
        f32 coast_speed;
        coast_speed = func_0038CED8((s32)(D_001A4BE0 + 0xF0));
        if (((Hero *)D_001A4BE0)->h[0x36E/2] != 0) {
            coast_speed *= 0.98800004f;
        } else {
            coast_speed *= 0.90400004f;
        }
        func_003E7DA0((s32)(D_001A4BE0 + 0xF0), (s32)(D_001A4BE0 + 0xF0), coast_speed);
        ((Hero *)D_001A4BE0)->i[0xF8/4] = 0;
        if (((Hero *)D_001A4BE0)->h[0x36E/2] != 0) {
            func_004DF7F0((s32)(D_001A4BE0 + 0xF0), (s32)(D_001A4BE0 + 0xF0) + 0x30, 0.0088f);
        } else {
            func_004DF7F0((s32)(D_001A4BE0 + 0xF0), (s32)(D_001A4BE0 + 0xF0), 0.004f);
        }
        }
        break;
    case 0x3C:
    case 0x64:
    case 0x65:
        qzero((V4 *)(D_001A4BE0 + 0xF0));
        break;
    }
    if (substate_before != ((Hero *)D_001A4BE0)->i[0x25C8/4]) {
        ((Hero *)D_001A4BE0)->i[0x1C0/4] = 0;
    }
    if (sequence_before != (*(u8 *)((u8 *)(body_moby_before) + 0x43))) {
        ((Hero *)D_001A4BE0)->i[0x1C4/4] = 0;
    }
}
/* localdecomp:end func_L27_004CA9C8 */
