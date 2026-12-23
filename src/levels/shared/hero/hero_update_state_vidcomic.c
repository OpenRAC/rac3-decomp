#include "common.h"

/* localdecomp:start func_L30_004C4318 */
/* func_L30_004C4318: the hero's per-frame state machine on the vidcomic levels (family A2 member,
   7 places, docs/contributing/large-function-families.md): func_L01_004F5E98 plus this level's states 0x9A-0xAE
   (retail 004CC5C8-004CD224), from the staged near miss (Opus family A, 2026-11-08).
   Build needs: "-mvu0-use-vf0-vf2 -O2 -G8 -fopt-stack -mno-check-zero-division @ps2as" on this file,
   its config/levels/divs_nops.txt row (12th entry 0, as the root's), include/vu0.h (the vadd/vsub.xyz
   helpers, qzero(), fabs_asm() and sqrt_asm() at both sqrt.s of case 0x2B). The hero tunables are
   one small-data array (docs/build/globals.md).
   What made the last differences go away (both the order of the argument moves, which sched1
   keeps by insn order where its other ranks tie; EABI gives ints and floats their own registers,
   so only the order shows where a float sits among the ints of a prototype):
   - func_L01_004E63F0 takes its pointer last, (f32, f32, f32 *): at 0x9C/0xA1's second call the
     $a0 move then comes after $f13's, into the jal's delay slot, and $f13's into the beqz's.
   - func_L01_00476B98 takes its first float before its sixth int, (s32 x5, f32, s32, f32, f32):
     at 0xAD's call the 999.0 load then comes before the lw of $t1. The three other sites build
     as before, because there the float is ready before the hero pointer the lw needs.
   Other details that mattered:
   - func_L01_005110E8's int flag last in the prototype (s32, f32, f32, f32, s32): retail loads it
     after the floats at 0xA6's calls;
   - 0xAB's last-point offset through a local, iAB = (count - 1) * 16, else fold distributes it;
   - 0x9E's decrement through a local preset to 0.002f, raised to 0.004f;
   - the 0x27 group's lean calls func_L30_004BCB20 (the root's func_L01_004EE850 has no L30 place);
   - D_L30_001DBC4C is a $gp scalar: extern f32 plus `.extern D_L30_001DBC4C, 4`;
   - func_L01_00446780 returns s32 as its definition does. */
typedef int u128_t __attribute__((mode(TI)));
typedef union { u8 b[0x2600]; s8 c[0x2600]; s16 h[0x1300]; u16 uh[0x1300]; s32 i[0x980]; u32 u[0x980]; f32 f[0x980]; void *ptr[0x980]; long d[0x4C0]; u128_t q[0x260]; } Hero;
typedef struct { s32 x0[7]; s32 x1C; u8 x20[0xC0]; } LevelInfo;
typedef struct { s32 w[11]; } Rec2C;
typedef struct { u8 x0[0x18]; s32 x18; u8 x1C[0xD4]; } ItemDef;
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4;
extern s32 func_L01_00446780(s32, f32, s32, s32, f32, f32, s32, s32, s32);
extern void func_L30_004C0028(void);
extern void func_L01_004E60E8(void);
extern Hero *D_001D52FC;
extern u8 D_001425C0[];
extern ItemDef D_L30_002C3E80[];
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
extern s32 D_L30_001D673C;
extern s32 D_L30_001DF2C0;
extern s32 D_L30_001E0790;
extern s32 D_L30_001E0798;
extern u8 D_L30_001E22C0[];
extern u8 D_L30_001E22D8[];
extern u8 D_L30_001ED080[];
extern u8 D_L30_002F2EE0[];
extern Rec2C D_L30_002F4C70[];
extern u8 D_L30_002F4F90[];
extern s32 func_003D3CB0(s32, s32, s32, s32, s32);
extern s32 func_003D4D00(s32, s32, f32, s32, s32);
extern s32 func_0038CAD0(s32);
extern s32 func_0038CB00(s32);
extern void func_L01_004F4730(f32);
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
extern void func_L01_0046ADE0(s32, s32, f32);
extern void func_L01_004E9090(s32);
extern f32 func_L01_00443A18(f32, f32);
extern void func_L01_00466F50(s32, s32, s32, f32, f32);
extern s32 func_L01_00476B98(s32, s32, s32, s32, s32, f32, s32, f32, f32);
extern s32 func_L01_00476498(s32, s32, s32, s32, f32, s32);
extern s32 func_L01_00476440(s32, s32, s32, s32);
extern void func_L01_004F5540(void);
extern void func_L01_004F47F0(void);
extern void *func_003C24B0(s32, s32);
extern void func_003C7C38(void *);
extern s32 func_003A52A0(s32, s32, void *);
extern void func_0038D328(s32, s32);
extern void func_0038D5B0(s32, s32);
extern void func_0038D028(s32, s32, s32);
extern s32 func_L01_004461B8(f32 *, f32 *, f32, f32, f32);
extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038DB00(f32, f32);
extern f32 func_0038DBA0(f32, f32);
extern void func_003C2F58(s32, s32, s32);
extern s32 func_00382468(s32);
extern s32 func_00382498(s32, s32);
extern f32 func_003824E0(f32, f32);
extern void func_L01_00446760(s32, s32, s32, f32, s32);
extern void func_L01_00446A70(s32, s32, s32, s32, s32, f32);
extern f32 func_003C4138(s32, f32, f32);
extern f32 func_L01_004482A0(s32, s32, f32, f32, f32, f32);
extern f32 func_L01_00448340(s32, s32, s32, f32, f32, f32);
extern f32 func_L01_004485E0(s32, f32, f32);
extern void func_L01_00448690(s32, s32, f32, f32);
extern f32 func_L01_00448728(s32, f32, s32, f32, f32, f32, s32);
extern s32 func_003C4B50(s32);
extern void func_003C4BB0(s32, f32);
extern void func_00382760(s32, f32, f32, f32);
extern s32 func_L01_00468678(s32, s32, f32, f32, s32);
extern void func_003A4F28(s32);
extern void func_L01_004C67A0(s32, s32, void *, f32, f32, f32, f32);
extern void func_L01_004E4F30(s32, s32, f32);
extern void func_L01_004E5030(f32, f32, f32, f32);
extern f32 func_L01_004E5130(s32, s32);
extern void func_L01_004E5290(f32, f32, f32);
extern void func_L01_004E5748(s32, s32);
extern void func_L01_004E5840(s32, s32);
extern void func_L01_004E5A20(s32, s32);
extern void func_L01_004E5C08(s32, s32, s32);
extern void func_L01_004E5EB8(s32, s32, s32);
extern void func_L01_004E6390(f32, f32);
extern void func_L01_004E63A8(f32, f32);
extern void func_L01_004E63C0(f32, f32);
extern void func_L01_004E63D8(f32, f32);
extern void func_L01_004E7780(void);
extern s32 func_L01_004E9238(s32);
extern s32 func_L01_004606E8(s32, s32, s32, s32);
extern void func_L30_004CF4B0(s32, s32);
extern void func_L01_004F5AE8(void);
extern void func_L01_004F5810(void);

extern void func_L01_004EE400(void);
extern s32 func_L01_004EE7F8(f32);
extern s32 func_003A3BB8(s32, s32);
extern void func_L30_004BCB20(f32, s32);
extern void func_L01_004EEBA8(void);
extern void func_L01_004EEC98(f32, f32, f32);
extern void func_L01_004EEDD0(s32, f32, f32, f32);
extern void func_L01_004EEEC0(void);
extern void func_L01_004EF128(f32, f32);
extern void func_L01_004EF178(f32);
extern void func_L01_004EF238(s32);
extern void func_L01_004EF268(void);
extern void func_L01_004F0558(f32, f32);
extern f32 func_L01_004F05F0(s32);
extern void func_L01_004F1220(f32);
extern void func_L01_004F1638(void);
extern void func_L01_004F2880(f32, f32, f32);
extern void func_L01_004F2E68(void);
extern void func_L01_004F3BE0(void);
extern void func_L01_004F3F40(void);
extern f32 func_L01_004F4E20(s32, s32);
extern s32 func_L01_004F4E70(s32, s32);
extern void func_L01_004F4F18(s32, s32, s32);
extern s32 func_L01_004F52E0(f32, f32, f32);
extern s32 func_L01_005119E0(s32);
extern void func_L01_00505380(void);
extern s32 func_L01_00507268(void);
extern void func_L01_0050FB40(s32, s32, f32);
extern void func_L01_00510F08(s32, s32, f32);
extern void func_L01_005110E8(s32, f32, f32, f32, s32);
extern void func_L01_00511158(s32, s32, f32);
extern void func_L01_00511178(s32, s32, f32);
extern void func_L01_00511280(s32, s32, f32);
extern void func_L01_00511320(s32, s32);
extern f32 func_L01_00511408(s32);
extern f32 func_L01_005114B0(s32);
extern void func_L01_00511508(s32, s32, f32);
extern void func_L01_00511588(s32, s32, f32);
extern s32 func_L01_003F1F20(s32, s32);
extern s32 func_L01_0040E728(s32, s32, f32);
extern void func_L01_0044E468(s32, s32);
extern void func_L01_0044FB80(s32, s32, f32, f32, f32);
extern f32 func_L01_00460818(s32, s32);
extern s32 func_L01_004E8318(s32, s32, s32);
extern f32 D_L30_002EE300[];
extern f32 D_L30_001DBC94[] __attribute__((section(".sdata")));
extern s32 D_L30_001D66B0[2];
extern f32 func_0038CE68(s32, s32);
extern void func_L01_004F2E68(void);
extern void func_L01_004F3BE0(void);

extern f32 D_L30_001DA440[];
extern s32 func_L30_004AD910(s32);
extern void func_L30_004BD6C0(s32);

extern f32 D_L30_001DBC4C;
__asm__(".extern D_L30_001DBC4C, 4");
extern void func_L30_004E5598(void);
extern void func_L30_004E5158(void);
extern void func_L30_004E5F28(s32);
extern void func_L30_004E6E50(void);
extern s32 func_L01_004E63F0(f32, f32, f32 *);
#include "vu0.h"


/* The vidcomic levels' copy of hero_update_state (func_L01_004F5E98): one frame of the hero's
   movement, switched on his state (hero +0x25C4), setting his turn, speed, velocity, animation
   and effects, with extra states 0x9A-0xAE for these levels. At the end it clears the timers at
   +0x1C0 and +0x1C4 if the value at +0x25C8 or his animation sequence changed. */
void func_L30_004C4318(void) {
    f32 scratch_a[4] __attribute__((aligned(16)));
    f32 scratch_b[4] __attribute__((aligned(16)));
    f32 scratch_c[4] __attribute__((aligned(16)));
    f32 scratch_d[4] __attribute__((aligned(16)));
    f32 scratch_block[16] __attribute__((aligned(16)));
    s32 min_value;
    s32 speed_limit;

    s32 start_substate;
    s32 start_sequence;
    f32 turn_anim_rate;
    f32 decel_factor;
    f32 target_pitch;
    f32 stop_frames;
    f32 decel;
    s32 turn_sequence;
    s32 velocity;
    u32 state;
    u32 state_now;
    u8 sequence;
    void* anim_moby;
    void* hero_moby;

    start_substate = ((Hero *)D_001A4BE0)->i[0x25C8/4];
    hero_moby = ((Hero *)D_001A4BE0)->ptr[0x25C0/4];
    start_sequence = (s32) (*(u8 *)((u8 *)(hero_moby) + 0x43));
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
        if (((Hero *)D_001A4BE0)->b[0x25EA] != 0) {
            func_L01_004E5748(0xF, 0x1E);
        }
        if (((Hero *)D_001A4BE0)->b[0x1474] != 0) {
            func_L01_004F0558(0.7f, 0.0f);
        } else {
            func_L01_004F0558(0.5f, 0.040000003f);
        }
        func_L01_004F52E0(3.7f, 0.0f, 0.35f);
        func_L30_004BCB20(1.0f, 0);
        state = ((Hero *)D_001A4BE0)->u[0x25C4/4];
        if ((state == 1) || (state == 0x1D)) {
            if (((Hero *)D_001A4BE0)->b[0x25E5] != 0) {
                (*(u128_t*)scratch_a) = 0;
                scratch_a[0] = 1.0f;
                func_0038D000((s32) (((void*)D_001A4BE0) + 0x190), (s32)((u128_t*)scratch_a), (s32)&D_L30_001E22D8[0x368]);
                ((Hero *)D_001A4BE0)->f[0x1A0/4] = ((Hero *)D_L30_001E22D8)->f[0];
                func_L01_004EEDD0(0, 1.44f, 0.0f, 3.4906588f);
                if ((((Hero *)D_001A4BE0)->b[0x25EC] != 0) && (((Hero *)D_001A4BE0)->i[0x1B8/4] == 100)) {
                    if (((Hero *)D_001A7C10)->uh[0xD8/2] < 0xFFFF) {
                        ((Hero *)D_001A7C10)->uh[0xD8/2]++;
                    }
                    min_value = ((s32)D_001D4C38 * 5 + 2) / 6;
                    if (((Hero *)D_001A7C10)->u[0xDC/4] < min_value) {
                        ((Hero *)D_001A7C10)->u[0xDC/4] = min_value;
                    }
                    ((Hero *)D_001A7C10)->u[0xE0/4] = ((Hero *)D_001A7C10)->u[0xE0/4] | (1 << D_001D545C) | 0x80000000;
                }
            }
        }
        if (((Hero *)D_001A4BE0)->u[0x25C4/4] == 3) {
            if (func_L01_00507268() != 0) {
                break;
            }
        }
        if (((Hero *)D_001A4BE0)->u[0x25C4/4] == 4) {
            if ((((Hero *)D_001A4BE0)->f[0x2838/4] > 0.2f) || (sequence = (*(u8 *)((u8 *)(((Hero *)D_001A4BE0)->ptr[0x25C0/4]) + 0x43)), (sequence == 0xE)) || (sequence == 0xF)) {
                if (((Hero *)D_001A4BE0)->u[0x25C4/4] == 4) {
                    func_L01_004EEDD0(0, 0.0028800003f, 0.10080001f, 0.19896755f);
                }
                if (fabs_asm(((Hero *)D_001A4BE0)->f[0x1A4/4]) > 0.0069813174f) {
                    turn_sequence = ((Hero *)D_001A4BE0)->f[0x1A4/4] < 0.0f;
                    turn_sequence += 0xE;
                    if ((*(u8 *)((u8 *)(((Hero *)D_001A4BE0)->ptr[0x25C0/4]) + 0x43)) != turn_sequence) {
                        func_L01_0050FB40(turn_sequence, 0, 4.0f);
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
                        func_L01_0050FB40(0xD, 0, 6.0f);
                    }
                }
            }
        }
            state_now = ((Hero *)D_001A4BE0)->u[0x25C4/4];
            ((Hero *)D_001A4BE0)->f[0x1B0/4] = 0.0f;
            if (state_now == 3) {
                decel_factor = ((Hero *)D_001A4BE0)->f[0x17C/4] + 1.0f;
                if (decel_factor > 1.0f) {
                    decel_factor = 1.0f;
                }
                anim_moby = ((Hero *)D_001A4BE0)->ptr[0x25C0/4];
                decel = decel_factor * 0.0108f;
                ((Hero *)D_001A4BE0)->f[0x282C/4] = decel;
                if ((*(u8 *)((u8 *)(anim_moby) + 0x42)) == (*(u8 *)((u8 *)(anim_moby) + 0x43))) {
                    stop_frames = ((Hero *)D_001A4BE0)->f[0x174/4] / decel;
                    if ((stop_frames > 4.0f) && ((f32) (*(u8 *)((u8 *)(anim_moby) + 0x41)) < 5.5f)) {
                        func_L01_004E5030(13.0f, stop_frames, 0.5f, -1.0f);
                        if (((Hero *)D_001A4BE0)->f[0xC00/4] > 1.1f) {
                            ((Hero *)D_001A4BE0)->f[0xC00/4] = 1.1f;
                        }
                    } else if ((f32) (*(u8 *)((u8 *)(((Hero *)D_001A4BE0)->ptr[0x25C0/4]) + 0x41)) > 6.5f) {
                        ((Hero *)D_001A4BE0)->f[0xC00/4] = 1.0f;
                    }
                }
            } else if (state_now == 4) {
                decel = 0.0108f;
                if (((Hero *)D_001A4BE0)->b[0x1474] != 0) {
                    decel = 0.00068000006f;
                }
            } else {
                decel = 0.007080001f;
            }
            func_L01_004EF128(0.0f, decel);
            qzero((V4 *)(D_001A4BE0 + 0xF0));
            func_L01_004F4730(decel);
            if ((((Hero *)D_001A4BE0)->b[0x1479] != 0) && (D_00142CAD[0] != 0)) {
                velocity = (s32)(D_001A4BE0 + 0xF0);
                if (((Hero *)D_001A4BE0)->f[0x33C/4] > 0.2f) {
                    func_L01_00510F08(velocity, velocity + 0x30, 0.0088f);
                } else {
                    func_L01_00510F08((s32)(D_001A4BE0 + 0xF0), (s32)(D_001A4BE0 + 0xF0), 0.0216f);
                    if (((Hero *)D_001A4BE0)->i[0x35C/4] != 0) {
                        *(u128_t *)(&((Hero *)D_001A4BE0)->q[0x80/16]) = *(u128_t *)(&((Hero *)D_001A4BE0)->q[0x2F0/16]);
                        ((Hero *)D_001A4BE0)->f[0x33C/4] = 0.0f;
                        ((Hero *)D_001A4BE0)->h[0x36E/2] = 0;
                    }
                }
            } else {
                func_L30_004BD6C0(0);
                if (((Hero *)D_001A4BE0)->h[0x36E/2] == 0) {
                    func_L01_00510F08((s32) ((void*)D_001A4BE0) + 0xF0, (s32) ((void*)D_001A4BE0) + 0xF0, 0.0216f);
                } else {
                    func_L01_00510F08((s32) ((void*)D_001A4BE0) + 0xF0, (s32) ((void*)D_001A4BE0) + 0x130, 0.010000001f);
                    func_L01_004EF268();
                }
            }
        break;
    /* States 0x81 and 0x50: fade in an extra moby of class 0x52A that follows the hero's model,
       while he floats at the surface. */
    case 0x81:
        if (((Hero *)D_001A4BE0)->ptr[0x734/4] == 0) {
            ((Hero *)D_001A4BE0)->ptr[0x734/4] = func_003C24B0(0x52A, 0x80);
            if (((Hero *)D_001A4BE0)->ptr[0x734/4] == 0) {
                goto end81;
            }
            *(u128_t *)((u8 *)((Hero *)D_001A4BE0)->ptr[0x734/4] + 0x10) = ((Hero *)D_001A4BE0)->q[0x80/16];
            *(u128_t *)((u8 *)((Hero *)D_001A4BE0)->ptr[0x734/4] + 0xF0) = ((Hero *)D_001A4BE0)->q[0x90/16];
            *(s16 *)((u8 *)((Hero *)D_001A4BE0)->ptr[0x734/4] + 0x32) = 0x40;
            *(u8 *)((u8 *)((Hero *)D_001A4BE0)->ptr[0x734/4] + 0x31) = 1;
            *(u8 *)((u8 *)((Hero *)D_001A4BE0)->ptr[0x734/4] + 0x30) = 0;
            *(u8 *)((u8 *)((Hero *)D_001A4BE0)->ptr[0x734/4] + 0x23) = 0;
            *(u16 *)((u8 *)((Hero *)D_001A4BE0)->ptr[0x734/4] + 0x34) |= 0x800;
            func_003C7C38(((Hero *)D_001A4BE0)->ptr[0x734/4]);
            func_003A52A0(0, 0, ((Hero *)D_001A4BE0)->ptr[0x734/4]);
            if (((Hero *)D_001A4BE0)->ptr[0x734/4] == 0) {
                goto end81;
            }
        }
        *(u8 *)((u8 *)((Hero *)D_001A4BE0)->ptr[0x734/4] + 0x23) += 6;
        if (*(u8 *)((u8 *)((Hero *)D_001A4BE0)->ptr[0x734/4] + 0x23) > 0x80) {
            *(u8 *)((u8 *)((Hero *)D_001A4BE0)->ptr[0x734/4] + 0x23) = 0x80;
        }
        *(u128_t *)((u8 *)((Hero *)D_001A4BE0)->ptr[0x734/4] + 0x10) = *(u128_t *)((u8 *)((Hero *)D_001A4BE0)->ptr[0x25C0/4] + 0x10);
        *(u128_t *)((u8 *)((Hero *)D_001A4BE0)->ptr[0x734/4] + 0xF0) = *(u128_t *)((u8 *)((Hero *)D_001A4BE0)->ptr[0x25C0/4] + 0xF0);
        func_003C7C38(((Hero *)D_001A4BE0)->ptr[0x734/4]);
    end81:
        ((Hero *)D_001A4BE0)->i[0xF8/4] = 0;
        func_L01_0040E728((s32)(D_001A4BE0 + 0xF0), (s32)(D_001A4BE0 + 0xF0), func_0038CED8((s32)(D_001A4BE0 + 0xF0)) * 0.90400004f);
        func_L01_00505380();
        break;
    case 0x50:
        if (((Hero *)D_001A4BE0)->ptr[0x734/4] == 0) {
            ((Hero *)D_001A4BE0)->ptr[0x734/4] = func_003C24B0(0x52A, 0x80);
            if (((Hero *)D_001A4BE0)->ptr[0x734/4] == 0) {
                goto end50;
            }
            *(f32 *)((u8 *)((Hero *)D_001A4BE0)->ptr[0x734/4] + 0x2C) *= 0.5f;
            *(u128_t *)((u8 *)((Hero *)D_001A4BE0)->ptr[0x734/4] + 0x10) = ((Hero *)D_001A4BE0)->q[0x80/16];
            *(u128_t *)((u8 *)((Hero *)D_001A4BE0)->ptr[0x734/4] + 0xF0) = ((Hero *)D_001A4BE0)->q[0x90/16];
            *(s16 *)((u8 *)((Hero *)D_001A4BE0)->ptr[0x734/4] + 0x32) = 0x40;
            *(u8 *)((u8 *)((Hero *)D_001A4BE0)->ptr[0x734/4] + 0x31) = 1;
            *(u8 *)((u8 *)((Hero *)D_001A4BE0)->ptr[0x734/4] + 0x30) = 0;
            *(u8 *)((u8 *)((Hero *)D_001A4BE0)->ptr[0x734/4] + 0x23) = 0;
            *(u16 *)((u8 *)((Hero *)D_001A4BE0)->ptr[0x734/4] + 0x34) |= 0x800;
            func_003C7C38(((Hero *)D_001A4BE0)->ptr[0x734/4]);
            func_003A52A0(0, 0, ((Hero *)D_001A4BE0)->ptr[0x734/4]);
            if (((Hero *)D_001A4BE0)->ptr[0x734/4] == 0) {
                goto end50;
            }
        }
        *(u8 *)((u8 *)((Hero *)D_001A4BE0)->ptr[0x734/4] + 0x23) += 6;
        if (*(u8 *)((u8 *)((Hero *)D_001A4BE0)->ptr[0x734/4] + 0x23) > 0x80) {
            *(u8 *)((u8 *)((Hero *)D_001A4BE0)->ptr[0x734/4] + 0x23) = 0x80;
        }
        *(u128_t *)((u8 *)((Hero *)D_001A4BE0)->ptr[0x734/4] + 0x10) = *(u128_t *)((u8 *)((Hero *)D_001A4BE0)->ptr[0x25C0/4] + 0x10);
        *(u128_t *)((u8 *)((Hero *)D_001A4BE0)->ptr[0x734/4] + 0xF0) = *(u128_t *)((u8 *)((Hero *)D_001A4BE0)->ptr[0x25C0/4] + 0xF0);
        func_003C7C38(((Hero *)D_001A4BE0)->ptr[0x734/4]);
    end50:
        ((Hero *)D_001A4BE0)->i[0xF8/4] = 0;
        func_L01_0040E728((s32)(D_001A4BE0 + 0xF0), (s32)(D_001A4BE0 + 0xF0), func_0038CED8((s32)(D_001A4BE0 + 0xF0)) * 0.90400004f);
        func_L01_00505380();
        break;
    /* States 0x32-0x34, probably swimming under water: two buttons pitch him up and down, and he
       gives off bubbles. */
    case 0x32:
    case 0x33:
    case 0x34:
        {
        f32 pitch_rate_cap;
        s32 swim_state;
        f32 velocity_length;
        f32 button_pressure;
        f32 swim_speed;
        f32 old_pitch;
        f32 pitch_change;
        f32 dir_pitch;
        f32 target_roll;
        s32 min_frames;
        s32 max_frames;
        s32 tA2;
        void *attachment;
        s32 i;
        if (((Hero *)D_001A4BE0)->u[0x25C4/4] == 0x34) {
            if (((Hero *)D_001A4BE0)->i[0x1B8/4] >= 0x3B) {
                (*(u16*)&D_001A7F08) = 0xFFFF;
            }
            func_L01_004F4F18(5, (s32) ((Hero *)D_001A4BE0)->ptr[0x25C0/4], 0xF);
            func_L01_003F1F20(0x16, 0);
        } else {
            {
            s32 swim_sound_slot = ((Hero *)D_001A4BE0)->i[0x27A0/4];
            if (swim_sound_slot != -1) {
                u8 *voice = (u8 *)D_001A30B0 + (swim_sound_slot << 7);
                if (*(void **)(voice + 0xDC) == ((Hero *)D_001A4BE0)->ptr[0x25C0/4]) {
                    if (*(u8 *)(voice + 0xD0) != 0) {
                        func_003A4F28(swim_sound_slot);
                    }
                }
            }
            }
            ((Hero *)D_001A4BE0)->i[0x27A0/4] = -1;
        }
        if (((Hero *)D_001A4BE0)->h[0x9CA/2] != 0) {
            s32 effect_count;
            func_0038CB00((s32) (((void*)D_001A4BE0) + 0x9CA));
            effect_count = (s32) ((u16) ((Hero *)D_001A4BE0)->h[0x9CA/2] << 0x10) >> 0x12;
            func_L01_004E5C08((effect_count >= 9) ? 8 : effect_count, 0, 0);
        }
        if ((((Hero *)D_001A4BE0)->u[0x25C4/4] == 0x32) && (((Hero *)D_001A4BE0)->i[0xC0C/4] == 0)) {
            f32 swim_frame = ((Hero *)D_001A4BE0)->f[0xC18/4];
            if (swim_frame > 0.0f) {
                if (swim_frame < 10.0f) {
                    func_L01_004E5C08(4, 1, 0);
                }
            }
        }
        if (((Hero *)D_001A4BE0)->u[0x25C4/4] == 0x33) {
            if (((Hero *)D_001A4BE0)->i[0x25D0/4] == 0x34) {
                s32 surface_frames = ((Hero *)D_001A4BE0)->i[0x1B8/4];
                if (surface_frames < 0xC) {
                    func_L01_004E5C08(((s32) (0x11 - surface_frames) / 3) + 1, 1, 0);
                }
            }
        }
        {
        s32 substate = ((Hero *)D_001A4BE0)->i[0x25C8/4];
        if (substate == 1) {
            s32 kick_frames;
            if (((Hero *)D_001A4BE0)->i[0x1B8/4] == substate) {
                func_L01_004E5EB8(3, 0x10, 0);
                if (D_L30_001E0790 != 0) {
                    func_L01_004C67A0(D_L30_001E0790, D_L30_001E0798, 0, ((Hero *)D_001A4BE0)->f[0x80/4], ((Hero *)D_001A4BE0)->f[0x84/4], 0.4f, -0.3f);
                }
                ((Hero *)D_001A4BE0)->h[0x9CA/2] = 0x3A;
            }
            kick_frames = ((Hero *)D_001A4BE0)->i[0x9A0/4] + 1;
            ((Hero *)D_001A4BE0)->i[0x9A0/4] = kick_frames;
            if (kick_frames >= 0x22) {
                ((Hero *)D_001A4BE0)->i[0x25C8/4] = 0;
            }
        }
        }
        {
        f32 x128;
        f32 x12C;
        target_pitch = 0.0f;
        pitch_rate_cap = 0.013962635f;
        if (D_001D52FC->f[0x128/4] < D_001D52FC->f[0x12C/4]) {
            button_pressure = D_001D52FC->f[0x12C/4];
        } else {
            button_pressure = D_001D52FC->f[0x128/4];
        }
        pitch_rate_cap += button_pressure * 0.010471976f;
        if (((D_001D52FC->d[0x1A0/8] & 0xC0) == 0x80) || (((Hero *)D_001A4BE0)->i[0x25C8/4] == 1)) {
            target_pitch = D_001D52FC->f[0x12C/4] * 1.5f;
            if (target_pitch > 1.0f) {
                target_pitch = 1.0f;
            }
            if (target_pitch < 0.2f) {
                target_pitch = 0.2f;
            }
            if (D_001D52FC->i[0x1DC/4] != 0x79) {
                s32 hold_frames_b = ((Hero *)D_001A4BE0)->uh[0x9C2/2] + 1;
                ((Hero *)D_001A4BE0)->uh[0x9C0/2] = 0;
                target_pitch = (f32) (s16) hold_frames_b * 0.5f / 17.0f + 0.5f;
                ((Hero *)D_001A4BE0)->uh[0x9C2/2] = hold_frames_b;
                if (target_pitch > 1.0f) {
                    target_pitch = 1.0f;
                }
            }
            if ((((Hero *)D_001A4BE0)->i[0x25C8/4] == 1) && (target_pitch < 0.35f)) {
                target_pitch = 0.35f;
            }
            target_pitch = target_pitch * 1.3613569f;
        } else if (D_001D52FC->i[0x1A0/4] & 0x40) {
            target_pitch = D_001D52FC->f[0x128/4] * 1.5f;
            if (target_pitch > 1.0f) {
                target_pitch = 1.0f;
            }
            if (target_pitch < 0.2f) {
                target_pitch = 0.2f;
            }
            if (D_001D52FC->i[0x1DC/4] != 0x79) {
                s32 hold_frames_a = ((Hero *)D_001A4BE0)->uh[0x9C0/2] + 1;
                ((Hero *)D_001A4BE0)->uh[0x9C2/2] = 0;
                ((Hero *)D_001A4BE0)->uh[0x9C0/2] = hold_frames_a;
                target_pitch = (f32) (s16) hold_frames_a * 0.5f / 17.0f + 0.5f;
                if (target_pitch > 1.0f) {
                    target_pitch = 1.0f;
                }
            }
            target_pitch = target_pitch * -1.3613569f;
        } else {
            ((Hero *)D_001A4BE0)->uh[0x9C0/2] = 0;
            ((Hero *)D_001A4BE0)->uh[0x9C2/2] = 0;
        }
        }
        if (D_001D52FC->i[0x1A0/4] & 0x40) {
            ((Hero *)D_001A4BE0)->uh[0x9CE/2]++;
            if (D_001D52FC->f[0x128/4] > 0.75f) {
                s32 full_press_frames = ((Hero *)D_001A4BE0)->uh[0x9CC/2] + 1;
                ((Hero *)D_001A4BE0)->uh[0x9CC/2] = full_press_frames;
                if ((s16) full_press_frames >= 0x4C) {
                    if (((Hero *)D_001A7C10)->uh[0x84/2] < 0xFFFF) {
                        ((Hero *)D_001A7C10)->uh[0x84/2]++;
                    }
                }
                min_value = ((s32)D_001D4C38 * 5 + 2) / 6;
                if (((Hero *)D_001A7C10)->u[0x88/4] < min_value) {
                    ((Hero *)D_001A7C10)->u[0x88/4] = min_value;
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
            if ((D_L30_001DF2C0 - ((Hero *)D_001A4BE0)->i[0x9D4/4]) < 0x3A) {
                ((Hero *)D_001A4BE0)->i[0x9D0/4]++;
            }
            ((Hero *)D_001A4BE0)->i[0x9D4/4] = D_L30_001DF2C0;
        }
        if (((Hero *)D_001A4BE0)->h[0x9CE/2] >= 0x3B) {
            ((Hero *)D_001A4BE0)->i[0x9D0/4] = 0;
        }
        if (D_001D52FC->i[0x1A0/4] & 0x80) {
            ((Hero *)D_001A4BE0)->i[0x9D0/4] = 0;
        }
        if (((Hero *)D_001A4BE0)->u[0x25C4/4] == 0x33) {
            target_pitch = 0.0f;
        }
        old_pitch = ((Hero *)D_001A4BE0)->f[0x94/4];
        func_L01_00448728((s32) (D_001A4BE0 + 0x94), target_pitch, (s32) (D_001A4BE0 + 0x9A8), 0.0216f, 0.28800002f, pitch_rate_cap, 0);
        pitch_change = func_0038DB00(((Hero *)D_001A4BE0)->f[0x94/4], old_pitch);
        func_L30_004BCB20(1.0f, 0);
        func_L01_004EEDD0(0, 0.01008f, 0.115200005f, 0.10471976f);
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
        f32 speed_scale;
        f32 min_scale;
        speed_scale = ((Hero *)D_001A4BE0)->f[0x2838/4];
        if ((D_001D52FC->i[0x1A0/4] & 0xC0) || (((Hero *)D_001A4BE0)->i[0x25C8/4] == 1)) {
            if (speed_scale < 1.0f) {
                speed_scale = 1.0f;
            }
        }
        if (((Hero *)D_001A4BE0)->f[0x2838/4] > 0.15f) {
            min_scale = 0.35f;
            if (((Hero *)D_001A4BE0)->u[0x25C4/4] == 0x34) {
                min_scale = 0.4f;
            }
            if (speed_scale < min_scale) {
                speed_scale = min_scale;
            }
        }
        if ((((Hero *)D_001A4BE0)->u[0x25C4/4] != 0x34) || !(D_001D52FC->i[0x1A0/4] & 0xA)) {
            ((Hero *)D_001A4BE0)->f[0x1B0/4] = ((Hero *)D_001A4BE0)->f[0x1B0/4] * speed_scale;
        }
        }
        if (func_0038CAD0((s32)(D_001A4BE0 + 0x9B0)) != 0) {
            Hero *hero_data = (Hero *)D_001A4BE0;
            func_003C2F58((s32) ((Hero *)D_001A4BE0)->ptr[0x25C0/4], 4, (s32)scratch_a);
            (*(u128_t*)scratch_c) = 0;
            scratch_c[0] = 0.4f;
            func_0038D000((s32)scratch_c, (s32)scratch_c, (s32) (((Hero *)D_001A4BE0)->ptr[0x25C0/4] + 0xC0));
            vec_add_ba((V4 *)scratch_a, (V4 *)scratch_a, (V4 *)scratch_c);
            *(u128_t *)(scratch_b) = *(u128_t *)(&((Hero *)D_001A4BE0)->q[0x110/16]);
            func_0038CF68((s32)scratch_c, (s32)scratch_c, 0.030000001f);
            vec_add_ab((V4 *)scratch_b, (V4 *)scratch_b, (V4 *)scratch_c);
            scratch_b[2] += 0.040000003f;
            func_L01_00468678((s32)scratch_a, (s32)scratch_b, 25200.0f, -1.0f, 0x88A0A0A0);
            if ((f32) func_00382468(100) < 40.0f) {
                min_frames = 3;
                max_frames = 9;
            } else {
                min_frames = 0x21;
                max_frames = 0x4B;
            }
            hero_data->i[0x9B0/4] = func_00382498(min_frames, max_frames);
        }
        if (((Hero *)D_001A4BE0)->u[0x25C4/4] == 0x34) {
            if (func_0038CB00((s32) (D_001A4BE0 + 0x9B8)) != 0) {
                attachment = ((Hero *)D_001A4BE0)->ptr[0x12F0/4];
                if (attachment != 0) {
                    if (*(s16 *)((u8 *)attachment + 0xAA) == 0x261) {
                        for (i = 0; i < 4; i++) {
                            func_003C2F58((s32) attachment, i % 2, (s32)scratch_a);
                            (*(u128_t*)scratch_c) = 0;
                            scratch_c[0] = -0.15f;
                            func_0038D000((s32)scratch_c, (s32)scratch_c, (s32) (((Hero *)D_001A4BE0)->ptr[0x25C0/4] + 0xC0));
                            vec_add_ab((V4 *)scratch_a, (V4 *)scratch_a, (V4 *)scratch_c);
                            scratch_a[0] += func_003824E0(0.0f, 0.03f);
                            scratch_a[1] += func_003824E0(0.0f, 0.03f);
                            scratch_a[2] += func_003824E0(0.0f, 0.03f);
                            *(u128_t *)(scratch_b) = *(u128_t *)(&((Hero *)D_001A4BE0)->q[0x110/16]);
                            func_L01_0044FB80((s32)scratch_b, (s32)scratch_b, -0.015000001f, ((Hero *)D_001A4BE0)->f[0x98/4], ((Hero *)D_001A4BE0)->f[0x94/4]);
                            ((Hero *)D_001A4BE0)->h[0x9B8/2] = (0.14000002f - ((Hero *)D_001A4BE0)->f[0x1B4/4]) / 0.14000002f * 4.0f;
                            func_L01_00468678((s32)scratch_a, (s32)scratch_b, func_003824E0(6300.0f, 9450.0f), -1.0f, 0x88A0A0A0);
                        }
                    }
                }
            }
        }
        if (((Hero *)D_001A4BE0)->u[0x25C4/4] == 0x34) {
            func_L01_004EF128(0.0052000005f, 0.0032000002f);
        } else {
            func_L01_004EF128(0.0028000001f, 0.0016000001f);
        }
        dir_pitch = func_0038DAB8(-((Hero *)D_001A4BE0)->f[0x94/4], 0.0f);
        swim_state = ((Hero *)D_001A4BE0)->u[0x25C4/4];
        if (swim_state == 0x34) {
            func_00382760((s32)D_001A4BE0 + 0xF0, ((Hero *)D_001A4BE0)->f[0x1B4/4], ((Hero *)D_001A4BE0)->f[0x98/4], dir_pitch);
        } else if (swim_state == 0x32) {
            swim_speed = ((Hero *)D_001A4BE0)->f[0x1B4/4] * func_L01_004E5130((s32)D_L30_002F4F90, 0x1E) * 5.0f;
            if ((((Hero *)D_001A4BE0)->i[0x25D0/4] == 0x34) && (((Hero *)D_001A4BE0)->i[0x1B8/4] < 0xC) && (swim_speed < 0.09f)) {
                swim_speed = 0.09f;
            }
            func_00382760((s32)(D_001A4BE0 + 0xF0), swim_speed, ((Hero *)D_001A4BE0)->f[0x98/4], dir_pitch);
        } else if (swim_state == 0x33) {
            velocity_length = func_0038CEA8((s32) (D_001A4BE0 + 0x160));
            if (((Hero *)D_001A4BE0)->i[0x25D0/4] == 0x34) {
                func_003C4138((s32) &velocity_length, 0.0f, 0.0032000002f);
            } else {
                func_003C4138((s32) &velocity_length, 0.0f, 0.0016000001f);
            }
            func_0038CF68((s32)(D_001A4BE0 + 0x160), (s32)(D_001A4BE0 + 0x160), velocity_length);
            *(u128_t *)(&((Hero *)D_001A4BE0)->q[0xF0/16]) = *(u128_t *)(&((Hero *)D_001A4BE0)->q[0x160/16]);
        }
        func_L30_004BD6C0(0);
        target_roll = ((Hero *)D_001A4BE0)->f[0x9AC/4] * func_0038D098(dir_pitch) * -7.0f;
        func_L01_00448728((s32) (D_001A4BE0 + 0x90), target_roll, (s32) (D_001A4BE0 + 0x9A4), 0.007f, 0.17f, 0.024434611f, 0);
        func_L01_004E63A8(0.009f, 0.22f);
        func_L01_004E63C0(0.04f, 0.2f);
        func_L01_004E63D8(0.02f, 0.2f);
        {
        f32 spring_pitch = pitch_change * 47.0f;
        f32 spring_yaw;
        f32 spring_roll;
        ((Hero *)D_L30_002F2EE0)->f[0x114/4] = spring_pitch;
        ((Hero *)D_L30_002F2EE0)->f[0x118/4] = target_roll * 1.5f;
        ((Hero *)D_L30_002F2EE0)->f[0x110/4] = target_roll * 1.4f;
        if (spring_pitch > 0.87266463f) {
            ((Hero *)D_L30_002F2EE0)->f[0x114/4] = 0.87266463f;
        } else if (spring_pitch < -0.87266463f) {
            ((Hero *)D_L30_002F2EE0)->f[0x114/4] = -0.87266463f;
        }
        spring_yaw = pitch_change * 40.0f;
        spring_roll = target_roll * 1.1f;
        ((Hero *)D_L30_002F2EE0)->f[0x364/4] = 0.03f;
        ((Hero *)D_L30_002F2EE0)->f[0x368/4] = 0.22f;
        ((Hero *)D_L30_002F2EE0)->f[0x324/4] = spring_yaw;
        ((Hero *)D_L30_002F2EE0)->f[0x328/4] = spring_roll;
        ((Hero *)D_L30_002F2EE0)->f[0x414/4] = 0.03f;
        ((Hero *)D_L30_002F2EE0)->f[0x418/4] = 0.22f;
        ((Hero *)D_L30_002F2EE0)->f[0x3D4/4] = spring_yaw;
        ((Hero *)D_L30_002F2EE0)->f[0x3D8/4] = spring_roll;
        }
        }
        break;
    case 0x78:
        {
        s32 surface_effect_count;
        surface_effect_count = 0xA - (((Hero *)D_001A4BE0)->i[0x1B8/4] / 3);
        func_L01_004E5C08((surface_effect_count >= 9) ? 8 : surface_effect_count, 0, 0);
        ((Hero *)D_001A4BE0)->f[0xF8/4] = 0.0f;
        func_L01_0040E728((s32)D_001A4BE0 + 0xF0, (s32)D_001A4BE0 + 0xF0, func_0038CED8((s32)D_001A4BE0 + 0xF0) * 0.90400004f);
        func_L30_004BD6C0(0);
        }
        break;
    case 0x77:
        func_L01_004E5748(0xF, 0x1E);
        ((Hero *)D_001A4BE0)->f[0xF8/4] = 0.0f;
        func_L01_0040E728((s32)D_001A4BE0 + 0xF0, (s32)D_001A4BE0 + 0xF0, func_0038CED8((s32)D_001A4BE0 + 0xF0) * 0.90400004f);
        func_L30_004BD6C0(0);
        func_L01_00505380();
        break;
    case 0x6C:
    case 0x84:
        {
        f32 drift_speed;
        s32 bubble_frames;
        drift_speed = func_0038CEA8((s32)(D_001A4BE0 + 0x160));
        func_003C4138((s32)&drift_speed, 0.0f, 0.0016000001f);
        func_0038CF68((s32)(D_001A4BE0 + 0x160), (s32)(D_001A4BE0 + 0x160), drift_speed);
        *(u128_t *)(&((Hero *)D_001A4BE0)->q[0xF0/16]) = *(u128_t *)(&((Hero *)D_001A4BE0)->q[0x160/16]);
        if (func_0038CAD0((s32)(D_001A4BE0 + 0x9B0)) == 2) {
            func_003C2F58((s32) ((Hero *)D_001A4BE0)->ptr[0x25C0/4], 4, (s32)scratch_a);
            (*(u128_t*)scratch_c) = 0;
            scratch_c[0] = 0.4f;
            func_0038D000((s32)scratch_c, (s32)scratch_c, (s32) (((Hero *)D_001A4BE0)->ptr[0x25C0/4] + 0xC0));
            vec_add_ba((V4 *)scratch_a, (V4 *)scratch_a, (V4 *)scratch_c);
            *(u128_t *)(scratch_b) = *(u128_t *)(&((Hero *)D_001A4BE0)->q[0x110/16]);
            func_0038CF68((s32)scratch_c, (s32)scratch_c, 0.030000001f);
            vec_add_ab((V4 *)scratch_b, (V4 *)scratch_b, (V4 *)scratch_c);
            scratch_b[2] += 0.040000003f;
            func_L01_00468678((s32)scratch_a, (s32)scratch_b, 25200.0f, -1.0f, 0x88A0A0A0);
            bubble_frames = ((Hero *)D_001A4BE0)->i[0x1B8/4];
            if (bubble_frames < 0x21) {
                ((Hero *)D_001A4BE0)->i[0x9B0/4] = func_00382498(2, 4) + (((Hero *)D_001A4BE0)->i[0x1B8/4] / 5);
            } else if (bubble_frames >= 0x3B) {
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
        s32 slide_effect_count;
        f32 slide_speed;
        f32 slide_frame;
        if (((Hero *)D_001A4BE0)->u[0x25C4/4] == 0x36) {
            func_L01_004E5748(0xF, 0x1E);
        }
        if (((Hero *)D_001A4BE0)->f[0x174/4] > 0.030000001f) {
            func_L01_004E5A20(4, 0xC);
        }
        if ((((Hero *)D_001A4BE0)->u[0x25C4/4] == 0x35) && (((Hero *)D_001A4BE0)->f[0x174/4] > 0.020000001f)) {
            func_L01_004E5840(0, 1);
        }
        if (((Hero *)D_001A4BE0)->h[0x9CA/2] != 0) {
            ((Hero *)D_001A4BE0)->h[0x9CA/2] -= 1;
            slide_effect_count = ((Hero *)D_001A4BE0)->h[0x9CA/2] >> 3;
            func_L01_004E5C08((slide_effect_count >= 7) ? 6 : slide_effect_count, 0, 0);
        }
        ((Hero *)D_001A4BE0)->f[0xC00/4] = 0.6f;
        func_L30_004BCB20(0.060000002f, 0);
        if ((D_001D52FC->i[0x1D4/4] == 0) && (((Hero *)D_001A4BE0)->f[0x1B0/4] < 0.030000001f)) {
            ((Hero *)D_001A4BE0)->f[0x1B0/4] = 0.030000001f;
        }
        func_L01_004EEDD0(0, 0.01008f, 0.115200005f, 0.10471976f);
        func_0038CAD0((s32)(D_001A4BE0 + 0x728));
        if (((Hero *)D_001A4BE0)->u[0x25C4/4] == 0x35) {
            if ((D_001D52FC->i[0x1D4/4] != 0) && (((Hero *)D_001A4BE0)->i[0x728/4] != 0)) {
                ((Hero *)D_001A4BE0)->f[0x1B0/4] = 0.060000002f;
            }
            if (fabs_asm(((Hero *)D_001A4BE0)->f[0x1A8/4]) > 0.7853982f) {
                ((Hero *)D_001A4BE0)->f[0x1B0/4] = 0.0f;
            }
            func_L01_004EF128(0.0016000001f, 0.002f);
            slide_speed = ((Hero *)D_001A4BE0)->f[0x1B4/4] * func_L01_004E5130((s32)D_L30_002F4F90, 0x1E) * 5.5f;
            ((Hero *)D_001A4BE0)->f[0xF0/4] = func_0038D098(((Hero *)D_001A4BE0)->f[0x98/4]) * slide_speed;
            {
            f32 slide_velocity_y = func_0038D0B0(((Hero *)D_001A4BE0)->f[0x98/4]) * slide_speed;
            ((Hero *)D_001A4BE0)->f[0xF8/4] = 0.0f;
            ((Hero *)D_001A4BE0)->f[0xF4/4] = slide_velocity_y;
            }
        } else {
            ((Hero *)D_001A4BE0)->f[0x1B4/4] = 0.0f;
            qzero((V4 *)(D_001A4BE0 + 0xF0));
        }
        if ((((Hero *)D_001A4BE0)->u[0x25C4/4] == 0x35) && (((Hero *)D_001A4BE0)->i[0xC0C/4] == 0)) {
            slide_frame = ((Hero *)D_001A4BE0)->f[0xC18/4];
            if ((slide_frame > 0.0f) && (slide_frame < 10.0f)) {
                func_L01_004E5C08(4, 1, 0);
            }
        }
        func_L01_004F4730(0.00168f);
        func_L30_004BD6C0(0);
        func_L01_00505380();
        }
        break;
    case 0x2F:
        {
        s32 anim;
        s32 blend;
        anim = -1;
        blend = 0;
        if (((Hero *)D_001A4BE0)->b[0x1474] != 0) {
            func_L01_004F0558(0.7f, 0.0f);
        } else {
            func_L01_004F0558(0.5f, 0.040000003f);
        }
        func_L01_004F52E0(3.7f, 0.0f, 0.35f);
        func_L30_004BCB20(1.0f, 0);
        func_L01_004EF128(0.007080001f, 0.007080001f);
        qzero((V4 *)(D_001A4BE0 + 0xF0));
        func_L01_004F4730(0.007080001f);
        if (((Hero *)D_001A4BE0)->h[0x36E/2] != 0) {
            func_L01_00510F08((s32)(D_001A4BE0 + 0xF0), (s32)(D_001A4BE0 + 0xF0) + 0x20, 0.010000001f);
            func_L01_004EF268();
        } else {
            func_L01_00510F08((s32)(D_001A4BE0 + 0xF0), (s32)(D_001A4BE0 + 0xF0), 0.0216f);
        }
        if ((anim != -1) && (*(u8 *)((u8 *)((Hero *)D_001A4BE0)->ptr[0x25C0/4] + 0x42) != 0x31)) {
            func_L01_0050FB40(anim, 0, (f32) blend);
        } else if ((*(u8 *)((u8 *)((Hero *)D_001A4BE0)->ptr[0x25C0/4] + 0x60) & 2) && (*(u8 *)((u8 *)((Hero *)D_001A4BE0)->ptr[0x25C0/4] + 0x42) == 0x31)) {
            func_L01_0050FB40(func_L30_004AD910(0), 0, 4.0f);
        }
        }
        break;
    case 0x8F:
    case 0x90:
        func_L01_004F52E0(3.7f, 0.0f, 0.35f);
        ((Hero *)D_001A4BE0)->f[0x1B0/4] = 0.0f;
        func_L01_004EF128(0.007080001f, 0.007080001f);
        qzero((V4 *)(D_001A4BE0 + 0xF0));
        func_L01_004F4730(0.007080001f);
        if (((Hero *)D_001A4BE0)->h[0x36E/2] != 0) {
            func_L01_00510F08((s32)(D_001A4BE0 + 0xF0), (s32)(D_001A4BE0 + 0x120), 0.0088f);
            func_L01_004EF268();
        } else {
            func_L01_00510F08((s32)(D_001A4BE0 + 0xF0), (s32)(D_001A4BE0 + 0xF0), 0.0216f);
        }
        if (((Hero *)D_001A4BE0)->ptr[0xA90/4] != 0) {
            ((Hero *)D_001A4BE0)->f[0x1A0/4] = func_0038D160(*(f32 *)((u8 *)((Hero *)D_001A4BE0)->ptr[0xA90/4] + 0x10) - *(f32 *)((u8 *)hero_moby + 0x10), *(f32 *)((u8 *)((Hero *)D_001A4BE0)->ptr[0xA90/4] + 0x14) - *(f32 *)((u8 *)hero_moby + 0x14));
            func_L01_004EEDD0(0, 0.028800001f, 0.21600002f, 0.12566371f);
        }
        break;
    case 0x23:
        func_L01_004F52E0(3.7f, 0.0f, 0.35f);
        ((Hero *)D_001A4BE0)->f[0x1B0/4] = 0.0f;
        func_L01_004EF128(0.007080001f, 0.007080001f);
        qzero((V4 *)(D_001A4BE0 + 0xF0));
        func_L01_004F4730(0.007080001f);
        if (((Hero *)D_001A4BE0)->h[0x36E/2] != 0) {
            func_L01_00510F08((s32)(D_001A4BE0 + 0xF0), (s32)(D_001A4BE0 + 0x120), 0.0088f);
            func_L01_004EF268();
        } else {
            func_L01_00510F08((s32)(D_001A4BE0 + 0xF0), (s32)(D_001A4BE0 + 0xF0), 0.0216f);
        }
        if (((Hero *)D_001A4BE0)->ptr[0xA24/4] != 0) {
            ((Hero *)D_001A4BE0)->f[0x1A0/4] = func_0038D160(*(f32 *)((u8 *)((Hero *)D_001A4BE0)->ptr[0xA24/4] + 0x10) - *(f32 *)((u8 *)hero_moby + 0x10), *(f32 *)((u8 *)((Hero *)D_001A4BE0)->ptr[0xA24/4] + 0x14) - *(f32 *)((u8 *)hero_moby + 0x14));
            func_L01_004EEDD0(0, 0.028800001f, 0.21600002f, 0.12566371f);
        }
        break;
    /* States 0x24 and 0x25 move him relative to the moby at hero +0xA24, probably a swingshot
       target. */
    case 0x24:
        {
        f32 target_distance;
        f32 target_yaw;
        f32 hit_time;
        f32 hit_time2;
        s32 pull_stage;
        *(u128_t *)scratch_a = *(u128_t *)((u8 *)((Hero *)D_001A4BE0)->ptr[0xA24/4] + 0x10);
        target_distance = func_0038CF00((s32)(D_001A4BE0 + 0x80), (s32)scratch_a);
        ((Hero *)D_001A4BE0)->f[0xA30/4] = target_distance;
        ((Hero *)D_001A4BE0)->f[0xA2C/4] = 50.0f;
        if (((Hero *)D_001A4BE0)->f[0xA20/4] > 0.0f) {
            ((Hero *)D_001A4BE0)->f[0xA2C/4] = target_distance / ((Hero *)D_001A4BE0)->f[0x170/4];
        }
        pull_stage = ((Hero *)D_001A4BE0)->i[0x25C8/4];
        if (pull_stage == 0) {
            func_003C4138((s32)(D_001A4BE0 + 0xA20), 0.54f, 0.032f);
            target_yaw = func_0038D160(*(f32 *)((u8 *)((Hero *)D_001A4BE0)->ptr[0xA24/4] + 0x10) - *(f32 *)((u8 *)hero_moby + 0x10), *(f32 *)((u8 *)((Hero *)D_001A4BE0)->ptr[0xA24/4] + 0x14) - *(f32 *)((u8 *)hero_moby + 0x14));
            if (((Hero *)D_001A4BE0)->i[0x3C0/4] != 0) {
                if (func_0038DBA0(((Hero *)D_001A4BE0)->f[0x98/4], target_yaw) > 1.5707964f) {
                    target_yaw = func_0038DAB8(target_yaw, 3.1415927f);
                }
            }
            ((Hero *)D_001A4BE0)->f[0x1A0/4] = target_yaw;
            func_L01_004EEDD0(0, 0.0432f, 0.21600002f, 0.14660767f);
        } else if (pull_stage == 1) {
            func_003C4138((s32)(D_001A4BE0 + 0xA20), 0.0f, 0.016800001f);
        }
        if ((func_L01_004461B8(&hit_time, &hit_time2, -0.008400001f, ((Hero *)D_001A4BE0)->f[0xA20/4], -(((Hero *)D_001A4BE0)->f[0xA30/4] - 1.9f)) > 0) && (hit_time > 0.0f)) {
            ((Hero *)D_001A4BE0)->f[0xA2C/4] = hit_time;
            ((Hero *)D_001A4BE0)->i[0x25C8/4] = 1;
        }
        ((Hero *)D_001A4BE0)->h[0x226/2] = 3;
        if (((Hero *)D_001A4BE0)->f[0xA2C/4] < 17.0f) {
            ((Hero *)D_001A4BE0)->i[0xA34/4] = 1;
        }
        if (((Hero *)D_001A4BE0)->i[0xA34/4] != 0) {
            func_L01_00448690((s32)(D_001A4BE0 + 0x94), 0, 0.0f, 0.07679449f);
        } else {
            f32 pull_pitch = func_0038DAB8(-func_0038D160(func_0038CF38((s32)(D_001A4BE0 + 0x80), (s32)scratch_a), scratch_a[2] - ((Hero *)D_001A4BE0)->f[0x88/4]), 1.5707964f);
            func_L01_00448690((s32)(D_001A4BE0 + 0x94), 0, pull_pitch, 0.12915437f);
        }
        scratch_c[0] = func_0038D098(func_0038DAB8(((Hero *)D_001A4BE0)->f[0x98/4], -1.5707964f)) * -0.57f;
        scratch_c[1] = func_0038D0B0(func_0038DAB8(((Hero *)D_001A4BE0)->f[0x98/4], -1.5707964f)) * -0.57f;
        *(s32 *)&scratch_c[2] = 0;
        vec_add_ba((V4 *)scratch_c, (V4 *)scratch_c, (V4 *)(D_001A4BE0 + 0x80));
        vec_sub_ab((V4 *)scratch_b, (V4 *)((u8 *)((Hero *)D_001A4BE0)->ptr[0xA24/4] + 0x10), (V4 *)scratch_c);
        func_0038CF68((s32)(D_001A4BE0 + 0xF0), (s32)scratch_b, ((Hero *)D_001A4BE0)->f[0xA20/4]);
        if (((Hero *)D_001A4BE0)->f[0xA2C/4] < 25.0f) {
            ((Hero *)D_001A4BE0)->f[0xF8/4] = ((Hero *)D_001A4BE0)->f[0xF8/4] - (25.0f - ((Hero *)D_001A4BE0)->f[0xA2C/4]) * 0.011600001f;
        }
        }
        break;
    case 0x25:
        func_003C4138((s32)(D_001A4BE0 + 0xA3C), ((Hero *)D_001A4BE0)->f[0xA40/4], 0.20000002f);
        *(u128_t *)(D_001A4BE0 + 0xF0) = *(u128_t *)(D_001A4BE0 + 0x110);
        func_0038CE20((s32)(D_001A4BE0 + 0xF0), (s32)(D_001A4BE0 + 0xF0), 0.9f);
        ((Hero *)D_001A4BE0)->f[0xF8/4] = ((Hero *)D_001A4BE0)->f[0xF8/4] - 0.006f;
        *(u128_t *)scratch_a = *(u128_t *)((u8 *)((Hero *)D_001A4BE0)->ptr[0xA24/4] + 0x10);
        ((Hero *)D_001A4BE0)->f[0xA30/4] = func_0038CF00((s32)(D_001A4BE0 + 0x80), (s32)scratch_a);
        vec_add_ba((V4 *)scratch_b, (V4 *)(D_001A4BE0 + 0x80), (V4 *)(D_001A4BE0 + 0xF0));
        vec_sub_ba((V4 *)scratch_d, (V4 *)scratch_b, (V4 *)scratch_a);
        func_0038CF68((s32)scratch_d, (s32)scratch_d, ((Hero *)D_001A4BE0)->f[0xA3C/4]);
        vec_add_ba((V4 *)scratch_c, (V4 *)scratch_a, (V4 *)scratch_d);
        vec_sub_ab((V4 *)(D_001A4BE0 + 0xF0), (V4 *)scratch_c, (V4 *)(D_001A4BE0 + 0x80));
        break;
    /* Swinging on a rope from the moby at hero +0xA54. */
    case 0x2B:
        {
        f32 old_z_velocity;
        f32 swing_angle;
        f32 push_speed;
        f32 old_rope_length;
        f32 swing_velocity_length;
        f32 swing_speed_xy;
        s32 below_anchor;
        s32 forward_swing;
        s32 swing_dir;
        void *anchor_moby;
        void *anchor_pvars;
        f32 min_speed;
        f32 side_yaw;
        f32 inverse_matrix[16] __attribute__((aligned(16)));
        f32 rope_offset[4] __attribute__((aligned(16)));
        f32 hand_pos[4] __attribute__((aligned(16)));
        if ((((Hero *)D_001A4BE0)->i[0xC08/4] & 2) && ((*(u8 *)((u8 *)hero_moby + 0x43)) == 0x2F)) {
            func_L01_0050FB40(0x30, 0xA, 10.0f);
            ((Hero *)D_001A4BE0)->f[0xC00/4] = 0.3f;
        }
        anchor_moby = ((Hero *)D_001A4BE0)->ptr[0xA54/4];
        old_z_velocity = ((Hero *)D_001A4BE0)->f[0xF8/4];
        if (anchor_moby != 0) {
            if ((*(void **)((u8 *)anchor_moby + 0x68) != 0) && (*(s32 *)((u8 *)*(void **)((u8 *)anchor_moby + 0x68) + 0x34) != 0)) {
                swing_angle = *(f32 *)((u8 *)anchor_moby + 0xF8);
                if (func_0038DBA0(swing_angle, ((Hero *)D_001A4BE0)->f[0x98/4]) > 90.0f) {
                    swing_angle = func_0038DAB8(swing_angle, 3.1415927f);
                }
                func_L01_00448728((s32)(D_001A4BE0 + 0xA6C), swing_angle, (s32)(D_001A4BE0 + 0xA78), 0.028800001f, 0.43200004f, 0.0f, 0);
            }
        }
        ((Hero *)D_001A4BE0)->f[0x1A0/4] = ((Hero *)D_001A4BE0)->f[0xA6C/4];
        func_L01_004EEDD0(0, 0.028800001f, 0.43200004f, 0.09424779f);
        vec_sub_ba((V4 *)scratch_a, (V4 *)((u8 *)((Hero *)D_001A4BE0)->ptr[0xA54/4] + 0x10), (V4 *)(D_001A4BE0 + 0x80));
        func_0038CF68((s32)scratch_a, (s32)scratch_a, 1.0f);
        if (scratch_a[2] < 0.23f) {
            scratch_a[2] = 0.23f;
        }
        qzero((V4 *)scratch_c);
        scratch_c[2] = ((Hero *)D_001A4BE0)->f[0x98/4];
        func_0038D328((s32)scratch_block, (s32)scratch_c);
        func_0038D5B0((s32)inverse_matrix, (s32)scratch_block);
        func_0038D028((s32)scratch_a, (s32)scratch_a, (s32)inverse_matrix);
        scratch_b[0] = -func_0038D160(sqrt_asm(scratch_a[0] * scratch_a[0] + scratch_a[2] * scratch_a[2]), scratch_a[1]);
        scratch_b[1] = func_0038D160(scratch_a[2], scratch_a[0]);
        func_L01_00448728((s32)(D_001A4BE0 + 0x94), scratch_b[1], (s32)(D_001A4BE0 + 0xA4), 0.057600003f, 0.28800002f, 0.19198623f, 0);
        func_L01_00448728((s32)(D_001A4BE0 + 0x90), scratch_b[0], (s32)(D_001A4BE0 + 0xA0), 0.057600003f, 0.28800002f, 0.19198623f, 0);
        below_anchor = ((Hero *)D_001A4BE0)->f[0x88/4] < *(f32 *)((u8 *)((Hero *)D_001A4BE0)->ptr[0xA54/4] + 0x18);
        if (((Hero *)D_001A4BE0)->h[0xA5C/2] != 0) {
            if ((below_anchor != 0) && (((Hero *)D_001A4BE0)->i[0x1B8/4] >= 0x22) && (((Hero *)D_001A4BE0)->f[0x2838/4] > 0.25f)) {
                func_L30_004BCB20(1.0f, 0);
                push_speed = ((Hero *)D_001A4BE0)->f[0x2838/4] * 0.0042000003f;
                if (push_speed > 0.10000001f) {
                    push_speed = 0.10000001f;
                }
                scratch_d[0] = func_0038D098(((Hero *)D_001A4BE0)->f[0x1A0/4]) * push_speed;
                scratch_d[1] = func_0038D0B0(((Hero *)D_001A4BE0)->f[0x1A0/4]) * push_speed;
                *(s32 *)&scratch_d[2] = 0;
                vec_add_ab((V4 *)(D_001A4BE0 + 0xF0), (V4 *)(D_001A4BE0 + 0xF0), (V4 *)scratch_d);
            }
            if (((Hero *)D_001A4BE0)->h[0xA5C/2] != 0) {
                if ((func_0038CF38((s32)(D_001A4BE0 + 0x80), (s32)((u8 *)((Hero *)D_001A4BE0)->ptr[0xA54/4] + 0x10)) < (((Hero *)D_001A4BE0)->f[0xA60/4] * 1.57f)) || (((Hero *)D_001A4BE0)->f[0x33C/4] > 1.5f)) {
                    func_L01_00510F08((s32)(D_001A4BE0 + 0xF0), (s32)(D_001A4BE0 + 0x110), 0.016f);
                    if ((((Hero *)D_001A4BE0)->h[0xA7E/2] != 0) && (func_L01_005114B0((s32)(D_001A4BE0 + 0xF0)) > 0.0f)) {
                        vec_sub_ab((V4 *)scratch_d, (V4 *)(D_001A4BE0 + 0x80), (V4 *)((u8 *)((Hero *)D_001A4BE0)->ptr[0xA54/4] + 0x10));
                        func_L01_00510F08((s32)(D_001A4BE0 + 0xF0), (s32)(D_001A4BE0 + 0xF0), 0.0228f);
                    }
                }
                push_speed = func_0038CEA8((s32)D_001A4CD0) * 0.0003f;
                func_0038CE20((s32)scratch_d, (s32)D_001A4CD0, -1.0f);
                func_0038CF68((s32)scratch_d, (s32)scratch_d, push_speed);
                vec_add_ab((V4 *)D_001A4CD0, (V4 *)D_001A4CD0, (V4 *)scratch_d);
            }
        }
        if (((Hero *)D_001A4BE0)->ptr[0xA54/4] != 0) {
            anchor_pvars = *(void **)((u8 *)((Hero *)D_001A4BE0)->ptr[0xA54/4] + 0x68);
            if (anchor_pvars != 0) {
                swing_velocity_length = func_0038CEA8((s32)(D_001A4BE0 + 0xF0));
                if (((Hero *)anchor_pvars)->f[0xC/4] < swing_velocity_length) {
                    func_003C4138((s32)&swing_velocity_length, ((Hero *)anchor_pvars)->f[0xC/4], 0.006f);
                    func_0038CF68((s32)(D_001A4BE0 + 0xF0), (s32)(D_001A4BE0 + 0xF0), swing_velocity_length);
                }
            }
        }
        side_yaw = func_0038DAB8(((Hero *)D_001A4BE0)->f[0x98/4], -1.5707964f);
        hand_pos[0] = func_0038D098(side_yaw) * 0.15f;
        hand_pos[1] = func_0038D0B0(side_yaw) * 0.15f;
        *(s32 *)&hand_pos[2] = 0;
        vec_add_ba((V4 *)hand_pos, (V4 *)hand_pos, (V4 *)(D_001A4BE0 + 0x80));
        vec_add_ba((V4 *)scratch_d, (V4 *)hand_pos, (V4 *)(D_001A4BE0 + 0xF0));
        vec_sub_ba((V4 *)rope_offset, (V4 *)scratch_d, (V4 *)((u8 *)((Hero *)D_001A4BE0)->ptr[0xA54/4] + 0x10));
        func_0038CF68((s32)rope_offset, (s32)rope_offset, ((Hero *)D_001A4BE0)->f[0xA64/4]);
        vec_add_ba((V4 *)scratch_d, (V4 *)((u8 *)((Hero *)D_001A4BE0)->ptr[0xA54/4] + 0x10), (V4 *)rope_offset);
        vec_sub_ab((V4 *)(D_001A4BE0 + 0xF0), (V4 *)scratch_d, (V4 *)hand_pos);
        old_rope_length = ((Hero *)D_001A4BE0)->f[0xA64/4];
        func_L01_004482A0((s32)(D_001A4BE0 + 0xA64), (s32)(D_001A4BE0 + 0xA68), ((Hero *)D_001A4BE0)->f[0xA60/4], ((Hero *)D_001A4BE0)->f[0xA84/4], ((Hero *)D_001A4BE0)->f[0xA88/4], ((Hero *)D_001A4BE0)->f[0xA8C/4]);
        old_rope_length = ((Hero *)D_001A4BE0)->f[0xA64/4] - old_rope_length;
        if (((Hero *)D_001A4BE0)->f[0xA64/4] < func_0038CEA8((s32)rope_offset)) {
            func_0038CF68((s32)rope_offset, (s32)rope_offset, old_rope_length);
            vec_add_ab((V4 *)(D_001A4BE0 + 0x80), (V4 *)(D_001A4BE0 + 0x80), (V4 *)rope_offset);
        }
        if ((((Hero *)D_001A4BE0)->h[0xA7E/2] != 0) && (below_anchor != 0)) {
            min_speed = 0.28000003f;
            swing_speed_xy = func_0038CED8((s32)(D_001A4BE0 + 0xF0));
            if (swing_speed_xy < min_speed) {
                func_L01_004482A0((s32)&swing_speed_xy, (s32)(D_001A4BE0 + 0xA74), min_speed, 0.06768f, 0.43200004f, 0.0f);
                scratch_d[0] = func_0038D098(((Hero *)D_001A4BE0)->f[0xA6C/4]) * ((Hero *)D_001A4BE0)->f[0xA74/4];
                scratch_d[1] = func_0038D0B0(((Hero *)D_001A4BE0)->f[0xA6C/4]) * ((Hero *)D_001A4BE0)->f[0xA74/4];
                scratch_d[2] = 0.0f;
                vec_add_ab((V4 *)(D_001A4BE0 + 0xF0), (V4 *)(D_001A4BE0 + 0xF0), (V4 *)scratch_d);
            }
        }
        if ((((Hero *)D_001A4BE0)->h[0xA5C/2] != 0) && (((Hero *)D_001A4BE0)->h[0x36E/2] != 0) && (((old_z_velocity < 0.0f) && (((Hero *)D_001A4BE0)->f[0xF8/4] > 0.0f)) || (((Hero *)D_001A4BE0)->h[0xA7C/2] != 0))) {
            ((Hero *)D_001A4BE0)->h[0xA7E/2] = 0;
            swing_angle = sqrt_asm(((Hero *)D_001A4BE0)->f[0xA60/4] / ((Hero *)D_001A4BE0)->f[0xA70/4]) * 3.1415927f;
            swing_dir = ((Hero *)D_001A4BE0)->h[0xA7C/2];
            if (swing_dir != 0) {
                forward_swing = swing_dir == 1;
            } else {
                *(u128_t *)scratch_d = ((Hero *)D_001A4BE0)->q[0x110/16];
                forward_swing = func_L01_004F05F0((s32)scratch_d) > 0.0f;
            }
            if (forward_swing != 0) {
                if ((*(u8 *)((u8 *)hero_moby + 0x43)) != 0x30) {
                    func_L01_0050FB40(0x30, 6, 14.0f);
                    ((Hero *)D_001A4BE0)->h[0xA7C/2] = 1;
                } else if (*(u8 *)((u8 *)((Hero *)D_001A4BE0)->ptr[0x25C0/4] + 0x42) == *(u8 *)((u8 *)((Hero *)D_001A4BE0)->ptr[0x25C0/4] + 0x43)) {
                    func_L01_004E5030(42.0f, swing_angle, 0.5f, -1.0f);
                    ((Hero *)D_001A4BE0)->h[0xA7C/2] = 0;
                }
            } else if ((*(u8 *)((u8 *)hero_moby + 0x43)) != 0x30) {
                func_L01_0050FB40(0x30, 0x15, 7.0f);
                ((Hero *)D_001A4BE0)->h[0xA7C/2] = 2;
            } else if (*(u8 *)((u8 *)((Hero *)D_001A4BE0)->ptr[0x25C0/4] + 0x42) == *(u8 *)((u8 *)((Hero *)D_001A4BE0)->ptr[0x25C0/4] + 0x43)) {
                func_L01_004E5030(12.0f, swing_angle, 0.5f, -1.0f);
                ((Hero *)D_001A4BE0)->h[0xA7C/2] = 0;
            }
        }
        }
        break;
    /* States 0x13-0x15 and 0x88 are probably melee attacks: they home on the target at hero
       +0xBC4. */
    case 0x14:
        {
        s32 keep_advancing;
        s32 force_advance;
        s32 rise_frames;
        s32 jump_frames;
        f32 rise_up_speed;
        f32 attack_distance;
        f32 rise_speed;
        f32 up_speed_now;
        f32 fall_cap;
        if ((((Hero *)D_001A4BE0)->i[0xC0C/4] != 0) || (((Hero *)D_001A4BE0)->f[0xC18/4] < (f32) D_L30_002F4C70[((Hero *)D_001A4BE0)->h[0xBDC/2]].w[0x18/4])) {
            ((Hero *)D_001A4BE0)->c[0x1219] = 2;
        }
        ((Hero *)D_001A4BE0)->f[0x1B0/4] = 0.0f;
        if (((Hero *)D_001A4BE0)->b[0x1474] != 0) {
            if (((Hero *)D_001A4BE0)->i[0xBC4/4] != 0) {
                f32 flat_target_distance = func_0038CF38((s32)(D_001A4BE0 + 0x80), ((Hero *)D_001A4BE0)->i[0xBC4/4] + 0x10);
                force_advance = 0;
                if ((((Hero *)D_001A4BE0)->b[0x1478] != 0) || (((Hero *)D_001A4BE0)->b[0x147D] != 0) || (((Hero *)D_001A4BE0)->b[0x1477] != 0)) {
                    force_advance = 1;
                }
                if (((flat_target_distance > 2.0f) && (flat_target_distance < 5.0f)) || (force_advance != 0)) {
                    ((Hero *)D_001A4BE0)->f[0x1B0/4] = 0.09f;
                }
                func_L01_004EF128(0.0016000001f, 0.0016000001f);
                ((Hero *)D_001A4BE0)->f[0xF0/4] = func_0038D098(((Hero *)D_001A4BE0)->f[0x98/4]) * ((Hero *)D_001A4BE0)->f[0x1B4/4];
                ((Hero *)D_001A4BE0)->f[0xF4/4] = func_0038D0B0(((Hero *)D_001A4BE0)->f[0x98/4]) * ((Hero *)D_001A4BE0)->f[0x1B4/4];
            } else {
                func_L01_004EF128(0.00080000004f, 0.00080000004f);
                func_L01_00511588((s32)(D_001A4BE0 + 0xF0), (s32)(D_001A4BE0 + 0xF0), ((Hero *)D_001A4BE0)->f[0x1B4/4]);
            }
        } else {
            keep_advancing = 0;
            if ((((Hero *)D_001A4BE0)->b[0x1478] != 0) || (((Hero *)D_001A4BE0)->b[0x1477] != 0) || (((Hero *)D_001A4BE0)->b[0x147D] != 0) || (((Hero *)D_001A4BE0)->f[0x33C/4] > 4.0f)) {
                keep_advancing = 1;
            }
            if (((Hero *)D_001A4BE0)->i[0xBC4/4] != 0) {
                vec_sub_ab((V4 *)scratch_a, (V4 *)(((Hero *)D_001A4BE0)->i[0xBC4/4] + 0x10), (V4 *)(D_001A4BE0 + 0x80));
                attack_distance = func_L01_00511408((s32)scratch_a);
                if (((attack_distance > 2.0f) && (attack_distance < 5.0f)) || (keep_advancing != 0)) {
                    ((Hero *)D_001A4BE0)->f[0x1B0/4] = 0.09f;
                }
                func_L01_004EF128(0.010000001f, 0.010000001f);
                func_0038CF68((s32)scratch_b, (s32)D_001A4BE0, ((Hero *)D_001A4BE0)->f[0x1B4/4]);
                func_L01_00511588((s32)(D_001A4BE0 + 0xF0), (s32)(D_001A4BE0 + 0xF0), 0.0f);
                vec_add_ab((V4 *)(D_001A4BE0 + 0xF0), (V4 *)(D_001A4BE0 + 0xF0), (V4 *)scratch_b);
            } else {
                if ((keep_advancing != 0) && (((Hero *)D_001A4BE0)->i[0x1B8/4] < 0x3A)) {
                    ((Hero *)D_001A4BE0)->f[0x1B0/4] = 0.09f;
                }
                func_L01_004EF128(0.006f, 0.006f);
                func_L01_00511588((s32)(D_001A4BE0 + 0xF0), (s32)(D_001A4BE0 + 0xF0), ((Hero *)D_001A4BE0)->f[0x1B4/4]);
            }
        }
        if ((((Hero *)D_001A4BE0)->i[0xBC8/4] != 0) || (((Hero *)D_001A4BE0)->i[0xBC4/4] != 0)) {
            ((Hero *)D_001A4BE0)->f[0x1A0/4] = ((Hero *)D_001A4BE0)->f[0xBCC/4];
            *(u128_t *)(&((Hero *)D_001A4BE0)->q[0x190/16]) = *(u128_t *)(&((Hero *)D_001A4BE0)->q[0xBA0/16]);
            func_L01_004EEDD0(0, 0.072000004f, 0.28800002f, 0.3385939f);
        } else if (((Hero *)D_001A4BE0)->f[0xC18/4] < 25.0f) {
            func_L01_004F2880(8.0f, 1.0471976f, 1.0471976f);
        }
        rise_speed = 0.15400001f;
        if (((Hero *)D_001A4BE0)->f[0x33C/4] > 2.25f) {
            rise_speed = 0.07700001f;
        } else if (((Hero *)D_001A4BE0)->f[0x33C/4] > 1.8f) {
            rise_speed = 0.10780001f;
        }
        if ((((Hero *)D_001A4BE0)->i[0xC0C/4] == 0) && (((Hero *)D_001A4BE0)->f[0xC18/4] > 23.5f) && (((Hero *)D_001A4BE0)->f[0x118/4] < 0.0f) && (((Hero *)D_001A4BE0)->h[0x36E/2] != 0)) {
            *(u128_t *)(scratch_a) = *(u128_t *)(&((Hero *)D_001A4BE0)->q[0x80/16]);
            func_L01_00511158((s32)scratch_a, (s32)scratch_a, -0.5f);
            func_0038CF68((s32)scratch_block, (s32)D_001A4BE0, 2.0f);
            func_L01_00446760((s32)scratch_b, (s32)((Hero *)D_001A4BE0)->ptr[0x25C0/4], 0x10000, 2.0f, (s32)scratch_block);
            scratch_b[3] = 5627.925f;
            (*(u8*)((u8*)scratch_c+9)) = 1;
            (*(u16*)((u8*)scratch_c+10)) = 0x47;
            (*(u8*)((u8*)scratch_c+8)) = 0;
            func_003D4D00((s32)scratch_a, 0x10, 0.4f, (s32)((Hero *)D_001A4BE0)->ptr[0x25C0/4], (s32)scratch_b);
        }
        if (func_L01_004EE7F8(25.7f) != 0) {
            func_L01_003F1F20(0x19, 0);
            ((Hero *)D_001A4BE0)->h[0x1FA/2] = 0x2A;
            if (D_00142CBA[0] != 0) {
                ((Hero *)D_L30_001E22C0)->i[0x2C/4] = 0;
                ((Hero *)D_L30_001E22C0)->i[0x48/4] = 0x19;
                ((Hero *)D_001A4BE0)->h[0x224/2] = 0x1D;
                ((Hero *)D_L30_001E22C0)->f[0x40/4] = 0.1f;
            }
        }
        rise_frames = 0xC;
        jump_frames = ((Hero *)D_001A4BE0)->i[0x1B8/4];
        if (jump_frames < 7) {
            up_speed_now = func_L01_005114B0((s32)(D_001A4BE0 + 0xF0));
            rise_up_speed = up_speed_now;
            func_003C4138((s32)&rise_up_speed, rise_speed, 0.060000002f);
            func_L01_00511508((s32)(D_001A4BE0 + 0xF0), (s32)(D_001A4BE0 + 0xF0), rise_up_speed);
        } else if (jump_frames > rise_frames) {
            func_L01_00510F08((s32)(D_001A4BE0 + 0xF0), (s32)(D_001A4BE0 + 0xF0), 0.052f);
            if (func_L01_005114B0((s32)(D_001A4BE0 + 0xF0)) < 0.0f) {
                ((Hero *)D_001A4BE0)->f[0xBE0/4] = 1.0f;
            }
            fall_cap = -0.74000007f;
            if (D_L30_001D673C != 0) {
                fall_cap = -1.4000001f;
            }
            if (func_L01_005114B0((s32)(D_001A4BE0 + 0xF0)) < fall_cap) {
                func_L01_00511508((s32)(D_001A4BE0 + 0xF0), (s32)(D_001A4BE0 + 0xF0), fall_cap);
            }
        }
        }
        break;
    case 0x15:
    case 0x88:
        {
        s32 short_turn;
        s32 go;
        f32 aim_yaw_error;
        f32 turn_distance;
        s32 held_item;
        ((Hero *)D_001A4BE0)->f[0x1B0/4] = 0.0f;
        if ((((Hero *)D_001A4BE0)->i[0xC0C/4] != 0) || (((Hero *)D_001A4BE0)->f[0xC18/4] < (f32) D_L30_002F4C70[((Hero *)D_001A4BE0)->h[0xBDC/2]].w[0x18/4])) {
            ((Hero *)D_001A4BE0)->c[0x1219] = 2;
        }
        go = (((Hero *)D_001A4BE0)->i[0x25D0/4] == 1) && (((Hero *)D_001A4BE0)->i[0x25D8/4] >= 0x12);
        if (go == 0) {
            if ((((Hero *)D_001A4BE0)->i[0xBC8/4] != 0) || (((Hero *)D_001A4BE0)->i[0xBC4/4] != 0)) {
                short_turn = 0;
                if (((Hero *)D_001A4BE0)->b[0x25F4] != 0) {
                    aim_yaw_error = func_L01_004F4E20((s32)(D_001A4BE0 + 0xBA0), 0);
                    turn_distance = func_L01_004F4E20((s32)(D_001A4BE0 + 0xBA0), 1);
                } else {
                    aim_yaw_error = func_0038DB00(((Hero *)D_001A4BE0)->f[0xBCC/4], ((Hero *)D_001A4BE0)->f[0x98/4]);
                    turn_distance = func_L01_004485E0(1, ((Hero *)D_001A4BE0)->f[0xBCC/4], ((Hero *)D_001A4BE0)->f[0x98/4]);
                }
                if (turn_distance < 4.363323f) {
                    short_turn = 1;
                }
                if (aim_yaw_error > 0.0f) {
                    ((Hero *)D_001A4BE0)->f[0xC00/4] = 1.0f / (turn_distance + 1.0f);
                }
                ((Hero *)D_001A4BE0)->f[0x1A0/4] = ((Hero *)D_001A4BE0)->f[0xBCC/4];
                *(u128_t *)(&((Hero *)D_001A4BE0)->q[0x190/16]) = *(u128_t *)(&((Hero *)D_001A4BE0)->q[0xBA0/16]);
                if (short_turn != 0) {
                    func_L01_004EEDD0(1, 0.08208001f, 0.28800002f, 0.3385939f);
                } else {
                    func_L01_004EEDD0(0, 0.08208001f, 0.28800002f, 0.3385939f);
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
                        func_L01_004F2880(14.0f, 0.5235988f, 0.7853982f);
                    }
                }
            }
        }
        if ((((Hero *)D_001A4BE0)->i[0xC0C/4] == 0) && (*(u8 *)((u8 *)((Hero *)D_001A4BE0)->ptr[0x25C0/4] + 0x43) == 0x1A) && (func_L01_004EE7F8(33.0f) != 0)) {
            if ((((Hero *)D_001A4BE0)->b[0x1474] != 0) && (((Hero *)D_001A4BE0)->f[0x170/4] < 0.040000003f)) {
                f32 forward_push = 0.026f;
                ((Hero *)D_001A4BE0)->f[0xF0/4] += func_0038D098(((Hero *)D_001A4BE0)->f[0x98/4]) * forward_push;
                ((Hero *)D_001A4BE0)->f[0xF4/4] += func_0038D0B0(((Hero *)D_001A4BE0)->f[0x98/4]) * forward_push;
                ((Hero *)D_001A4BE0)->q[0x140/16] = ((Hero *)D_001A4BE0)->q[0xF0/16];
            }
            if (((Hero *)D_001A4BE0)->u[0x25C4/4] == 0x15) {
            held_item = ((Hero *)D_001A4BE0)->i[0x1228/4];
            if ((held_item == 0x7F) && (func_L01_005119E0(-1) != 0)) {
                func_L01_004F5AE8();
            } else if ((held_item == 0x7F) && (((Hero *)D_001A4BE0)->i[0x1228/4] == held_item) && (func_L01_005119E0(-1) == 0)) {
                func_L30_004CF4B0(0, 1);
            } else {
                func_L01_004F5810();
            }
            }
        }
        if (((Hero *)D_001A4BE0)->b[0x1474] != 0) {
            if (func_L01_004EE7F8(84.0f) != 0) {
                f32 back_yaw = func_0038DAB8(((Hero *)D_001A4BE0)->f[0x98/4], 3.1415927f);
                f32 back_speed = 0.050000004f;
                if (D_001D52FC->i[0x1A0/4] & func_003A3BB8(8, 0)) {
                    back_speed = 0.060000002f;
                }
                ((Hero *)D_001A4BE0)->f[0xF0/4] += func_0038D098(back_yaw) * back_speed;
                ((Hero *)D_001A4BE0)->f[0xF4/4] += func_0038D0B0(back_yaw) * back_speed;
                ((Hero *)D_001A4BE0)->q[0x140/16] = ((Hero *)D_001A4BE0)->q[0xF0/16];
            }
            func_L01_004F47F0();
        } else {
        func_L01_004EF128(0.014800001f, 0.0112000005f);
        func_L01_004EF178(99999.0f);
        if (((Hero *)D_001A4BE0)->h[0x36E/2] != 0) {
            func_L01_00510F08((s32)(D_001A4BE0 + 0xF0), (s32)D_001A4BE0 + 0x130, 0.010000001f);
        } else {
            func_L01_00510F08((s32)D_001A4BE0 + 0xF0, (s32)D_001A4BE0 + 0xF0, 0.0216f);
        }
        }
        }
        break;
    case 0x13:
        {
        Rec2C *attack_info;
        s32 melee_target;
        f32 melee_distance;
        f32 lunge_range;
        f32 reach;
        f32 max_lunge_ratio;
        f32 lunge_ratio;
        f32 melee_yaw_error;
        f32 reach_gap;
        s32 do_aim;
        if ((((Hero *)D_001A4BE0)->i[0xC0C/4] != 0) || (((Hero *)D_001A4BE0)->f[0xC18/4] < (f32) D_L30_002F4C70[((Hero *)D_001A4BE0)->h[0xBDC/2]].w[0x20/4])) {
            ((Hero *)D_001A4BE0)->c[0x1219] = 2;
        }
        if (((Hero *)D_001A4BE0)->b[0x1474] != 0) {
            func_L01_004F47F0();
            break;
        }
        melee_target = ((Hero *)D_001A4BE0)->i[0xBC4/4];
        ((Hero *)D_001A4BE0)->f[0x1B0/4] = 0.0f;
        attack_info = &D_L30_002F4C70[((Hero *)D_001A4BE0)->h[0xBDC/2]];
        if ((melee_target != 0) && (((Hero *)D_001A4BE0)->i[0x1B8/4] < 3)) {
            melee_distance = func_0038CF38(melee_target + 0x10, (s32)D_001A4BE0 + 0x80);
            if (D_L30_001D673C != 0) {
                melee_distance = func_0038CF00(((Hero *)D_001A4BE0)->i[0xBC4/4] + 0x10, (s32)D_001A4BE0 + 0x80);
            }
            melee_distance = melee_distance - 0.5f;
            if (melee_distance < 0.0f) {
                melee_distance = 0.0f;
            }
            if (attack_info->w[1] == 0) {
                reach = 0.75f;
                lunge_range = 0.8f;
                max_lunge_ratio = 4.0f;
            } else if (attack_info->w[1] == 1) {
                reach = 0.6f;
                lunge_range = 1.7f;
                max_lunge_ratio = 4.0f;
            } else {
                reach = 1.3f;
                lunge_range = 1.7f;
                max_lunge_ratio = 1.9f;
            }
            if (((Hero *)D_001A4BE0)->i[0x234/4] != 0) {
                lunge_range *= 3.0f;
            }
            reach_gap = melee_distance - reach;
            if (fabs_asm(reach_gap) < lunge_range + 3.0f) {
                lunge_ratio = reach_gap / 0.9f;
                if (lunge_ratio > max_lunge_ratio) {
                    lunge_ratio = max_lunge_ratio;
                }
                if (((Hero *)D_001A4BE0)->i[0x234/4] != 0) {
                    lunge_ratio *= 2.5f;
                }
                if (lunge_ratio > 1.0f) {
                    ((Hero *)D_001A4BE0)->f[0xBD4/4] = lunge_ratio;
                }
            }
        }
        switch (attack_info->w[1]) {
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
                melee_yaw_error = func_L01_004F4E20((s32)D_001A4BE0 + 0xBA0, 0);
            } else {
                melee_yaw_error = func_0038DB00(((Hero *)D_001A4BE0)->f[0xBCC/4], ((Hero *)D_001A4BE0)->f[0x98/4]);
            }
            lunge_ratio = fabs_asm(melee_yaw_error);
            if ((attack_info->w[1] == 1) && (melee_yaw_error > 0.0f)) {
                ((Hero *)D_001A4BE0)->f[0xC00/4] = 1.0f / (lunge_ratio + 1.0f);
            }
            ((Hero *)D_001A4BE0)->f[0x1A0/4] = ((Hero *)D_001A4BE0)->f[0xBCC/4];
            *(u128_t *)(&((Hero *)D_001A4BE0)->q[0x190/16]) = *(u128_t *)(&((Hero *)D_001A4BE0)->q[0xBA0/16]);
            func_L01_004EEDD0(0, 0.072000004f, 0.28800002f, 0.3385939f);
        } else {
            do_aim = 1;
            if ((attack_info->w[1] == 1) && (((Hero *)D_001A4BE0)->i[0xC0C/4] == 0) && (((Hero *)D_001A4BE0)->f[0xC18/4] > 7.0f)) {
                do_aim = 0;
            }
            if (do_aim != 0) {
                func_L01_004F2880(5.0f, 0.7853982f, 0.7853982f);
            }
        }
        func_L01_004EF128(0.014800001f, 0.0112000005f);
        if (((Hero *)D_001A4BE0)->i[0xBC8/4] != 0) {
            if (((Hero *)D_001A4BE0)->b[0x25F4] != 0) {
                func_L01_004EF238((s32)D_001A4BE0 + 0xBA0);
            } else {
                func_L01_004EF178(((Hero *)D_001A4BE0)->f[0xBCC/4]);
            }
        } else {
            func_L01_004EF178(99999.0f);
        }
        if (((Hero *)D_001A4BE0)->h[0x36E/2] != 0) {
            func_L01_00510F08((s32)D_001A4BE0 + 0xF0, (s32)D_001A4BE0 + 0x130, 0.010000001f);
        } else {
            func_L01_00510F08((s32)D_001A4BE0 + 0xF0, (s32)D_001A4BE0 + 0xF0, 0.0216f);
        }
        func_L01_004F52E0(3.7f, 0.0f, 0.35f);
        }
        break;
    case 0x7C:
        func_003C4138((s32)(D_001A4BE0 + 0x1B4), 0.0f, 0.0096f);
        if (D_L30_001D673C != 0) {
            func_0038CF68((s32)(D_001A4BE0 + 0xF0), (s32)(D_001A4BE0 + 0xBB0), ((Hero *)D_001A4BE0)->f[0x1B4/4]);
            if (((Hero *)D_001A4BE0)->f[0x33C/4] > 0.0f) {
                func_L01_00510F08((s32)(D_001A4BE0 + 0xF0), (s32)(D_001A4BE0 + 0x130), 0.010000001f);
            } else {
                func_L01_00511508((s32)(D_001A4BE0 + 0xF0), (s32)(D_001A4BE0 + 0xF0), 0.0f);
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
        func_L01_004EEDD0(0, 0.072000004f, 0.28800002f, 0.3385939f);
        break;
    case 0x22:
        ((Hero *)D_001A4BE0)->f[0x1B0/4] = 0.0f;
        if (((Hero *)D_001A4BE0)->i[0xBC8/4] != 0) {
            ((Hero *)D_001A4BE0)->f[0x1A0/4] = ((Hero *)D_001A4BE0)->f[0xBCC/4];
            *(u128_t *)(&((Hero *)D_001A4BE0)->q[0x190/16]) = *(u128_t *)(&((Hero *)D_001A4BE0)->q[0xBA0/16]);
            func_L01_004EEDD0(0, 0.057600003f, 0.28800002f, 0.3385939f);
        } else {
            func_L01_004F2880(11.0f, 0.87266463f, -1.0f);
        }
        func_L01_004EF128(0.012f, 0.014f);
        func_L01_004EF178(99999.0f);
        if (((Hero *)D_001A4BE0)->h[0x36E/2] != 0) {
            func_L01_00510F08((s32)D_001A4BE0 + 0xF0, (s32)D_001A4BE0 + 0x110, 0.0216f);
            func_L01_004EF268();
        } else {
            func_L01_00510F08((s32)D_001A4BE0 + 0xF0, (s32)D_001A4BE0 + 0xF0, 0.0216f);
        }
        break;
    /* States 2 and 0x75: ordinary walking and running. */
    case 0x2:
    case 0x75:
        {
        s32 flag;
        f32 total_speed;
        f32 stick_angle;
        f32 accel_scale;
        f32 speed_limit;
        f32 decel_rate;
        f32 turn_left_abs;
        f32 turn_amount;
        f32 reverse_scale;
        f32 sharp_turn_scale;
        f32 accel;
        flag = 0;
        if ((((Hero *)D_001A4BE0)->b[0x1476] != 0) && (((Hero *)D_001A4BE0)->f[0x2848/4] < 0.25f)) {
            flag = 1;
        }
        if ((((Hero *)D_001A4BE0)->b[0x25EA] != 0) || (flag != 0)) {
            if (((Hero *)D_001A4BE0)->f[0x174/4] > 0.020000001f) {
                func_L01_004E5840(0, 2);
            }
            if (((Hero *)D_001A4BE0)->f[0x174/4] > 0.010000001f) {
                func_L01_004E5A20(2, 4);
            }
            func_L01_004E5C08(5, 2, 0);
        }
        if (!((((Hero *)D_001A4BE0)->h[0x1434/2] != 0) || ((((Hero *)D_001A4BE0)->i[0x16B0/4] == 1) && (func_L01_004606E8(0x28, 2, 0, 0) != 0)))) {
            if (((Hero *)D_001A4BE0)->f[0x174/4] < 0.034f) {
                ((Hero *)D_001A4BE0)->b[0x3EC] = 1;
                if (fabs_asm(((Hero *)D_001A4BE0)->f[0x1A8/4]) > 2.0943952f) {
                    if (((Hero *)D_001A4BE0)->f[0x2838/4] == 1.0f) {
                        ((Hero *)D_001A4BE0)->b[0x3EF] = 1;
                    }
                }
            }
            stick_angle = func_L01_00460818(1, 0);
            if (func_0038DBA0(stick_angle, func_L01_00460818(7, 0)) > 1.9198622f) {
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
            func_L01_004EEBA8();
            if ((func_L01_004E9238(0) == 9) && ((((Hero *)D_001A4BE0)->f[0x283C/4] == 1.0f) || (((Hero *)D_001A4BE0)->i[0x3F0/4] != 0)) && (((Hero *)D_001A4BE0)->b[0x25EB] == 0)) {
                *(u128_t *)(&((Hero *)D_001A4BE0)->q[0x3D0/16]) = *(u128_t *)(&((Hero *)D_001A4BE0)->q[0x190/16]);
                ((Hero *)D_001A4BE0)->f[0x3E8/4] = ((Hero *)D_001A4BE0)->f[0x1A0/4];
                ((Hero *)D_001A4BE0)->i[0x3F0/4] = 1;
            } else {
                *(u128_t *)(&((Hero *)D_001A4BE0)->q[0x3D0/16]) = *(u128_t *)(&((Hero *)D_001A4BE0)->q[0x0/16]);
                ((Hero *)D_001A4BE0)->f[0x3E8/4] = ((Hero *)D_001A4BE0)->f[0x98/4];
            }
        }
        if (((Hero *)D_001A4BE0)->f[0x9F0/4] > 0.0f) {
            func_L01_004F0558(0.7f, 0.0f);
            (*(u128_t*)scratch_a) = ((Hero *)D_001A4BE0)->q[0x9E0/16];
            total_speed = ((Hero *)D_001A4BE0)->f[0x1B0/4] + func_L01_004F05F0((s32)scratch_a);
            ((Hero *)D_001A4BE0)->f[0x1B0/4] = total_speed;
            if (total_speed < 0.014f) {
                ((Hero *)D_001A4BE0)->f[0x1B0/4] = 0.014f;
            }
            qzero((V4 *)(D_001A4BE0 + 0x9E0));
        }
        accel_scale = 1.0f;
        if ((((Hero *)D_001A4BE0)->h[0x1434/2] != 0) || ((((Hero *)D_001A4BE0)->i[0x16B0/4] == 1) && (func_L01_004606E8(0x28, 2, 0, 0) != 0))) {
            func_L01_004EE400();
        } else {
            ((Hero *)D_001A4BE0)->f[0x1438/4] = ((Hero *)D_001A4BE0)->f[0x98/4];
            *(u128_t *)(&((Hero *)D_001A4BE0)->q[0x1420/16]) = *(u128_t *)(&((Hero *)D_001A4BE0)->q[0x0/16]);
            if ((((Hero *)D_001A4BE0)->i[0x25C8/4] == 1) && (((Hero *)D_001A4BE0)->b[0x3EF] == 0) && (((Hero *)D_001A4BE0)->b[0x25EB] == 0)) {
                func_L01_004EEDD0(0, 0.053280003f, 0.1872f, 0.2443461f);
            } else {
                turn_left_abs = fabs_asm(((Hero *)D_001A4BE0)->f[0x1A8/4]);
                if (((((Hero *)D_001A4BE0)->f[0x2838/4] < 0.9f) || ((((Hero *)D_001A4BE0)->b[0x25EB] != 0) && (((Hero *)D_001A4BE0)->b[0x3EF] == 0))) && (turn_left_abs > 0.7853982f)) {
                    accel_scale = 0.0f;
                }
                func_L01_004EEEC0();
            }
        }
        func_L01_004F2E68();
        func_L01_004F3F40();
        if (((Hero *)D_001A4BE0)->b[0x3EF] != 0) {
            speed_limit = 0.12340001f - fabs_asm(((Hero *)D_001A4BE0)->f[0x1A8/4]) * 0.11000001f / 3.1415927f;
            if (speed_limit < 0.0f) {
                speed_limit = 0.0f;
            }
            if (speed_limit < ((Hero *)D_001A4BE0)->f[0x1B0/4]) {
                ((Hero *)D_001A4BE0)->f[0x1B0/4] = speed_limit;
            }
        }
        accel = accel_scale * 0.014800001f;
        decel_rate = 0.012f;
        if (((Hero *)D_001A4BE0)->b[0x3EF] != 0) {
            reverse_scale = 2.6179938f - ((Hero *)D_001A4BE0)->f[0x1A8/4];
            if (reverse_scale > 1.0f) {
                reverse_scale = 1.0f;
            }
            if (reverse_scale < 0.2f) {
                reverse_scale = 0.2f;
            }
            decel_rate = 0.0068000006f;
            ((Hero *)D_001A4BE0)->f[0x1B0/4] = ((Hero *)D_001A4BE0)->f[0x1B0/4] * reverse_scale;
        }
        turn_amount = fabs_asm(((Hero *)D_001A4BE0)->f[0x1A8/4]);
        if ((((Hero *)D_001A4BE0)->f[0x2838/4] < 0.75f) && (turn_amount > 0.61086524f)) {
            sharp_turn_scale = 1.0f - turn_amount * 0.4f;
            if (sharp_turn_scale < 0.0f) {
                sharp_turn_scale = 0.0f;
            }
            ((Hero *)D_001A4BE0)->f[0x1B0/4] = ((Hero *)D_001A4BE0)->f[0x1B0/4] * sharp_turn_scale;
        }
        func_L01_004EF128(accel, decel_rate);
        if ((((Hero *)D_001A4BE0)->b[0x3EC] != 0) || (((Hero *)D_001A4BE0)->h[0x1434/2] != 0) || ((((Hero *)D_001A4BE0)->i[0x16B0/4] == 1) && (func_L01_004606E8(0x28, 2, 0, 0) != 0))) {
            if (((Hero *)D_001A4BE0)->b[0x25F4] == 0) {
                if ((((Hero *)D_001A4BE0)->h[0x1434/2] != 0) || ((((Hero *)D_001A4BE0)->i[0x16B0/4] == 1) && (func_L01_004606E8(0x28, 2, 0, 0) != 0))) {
                    func_L01_004EF178(((Hero *)D_001A4BE0)->f[0x1438/4]);
                } else {
                    func_L01_004EF178(((Hero *)D_001A4BE0)->f[0x1A0/4]);
                }
            } else if ((((Hero *)D_001A4BE0)->h[0x1434/2] != 0) || ((((Hero *)D_001A4BE0)->i[0x16B0/4] == 1) && (func_L01_004606E8(0x28, 2, 0, 0) != 0))) {
                func_L01_004EF238((s32) (D_001A4BE0 + 0x1420));
            } else {
                func_L01_004EF238((s32) (D_001A4BE0 + 0x190));
            }
        } else {
            func_L01_004EF178(99999.0f);
        }
        func_L30_004BD6C0(0);
        if (((Hero *)D_001A4BE0)->h[0x214/2] != 0) {
            func_L01_004F52E0(5.0f, 0.2f, 0.35f);
        }
        if (((Hero *)D_001A4BE0)->h[0x36E/2] != 0) {
            func_L01_00510F08((s32)D_001A4BE0 + 0xF0, (s32)D_001A4BE0 + 0x130, 0.010000001f);
            func_L01_004EF268();
        } else {
            func_L01_00510F08((s32)D_001A4BE0 + 0xF0, (s32)D_001A4BE0 + 0xF0, 0.0216f);
        }
        }
        break;
    case 0x80:
        {
        f32 tilt;
        s32 launch_frames;
        s32 ramp_frames;
        s32 hit_count;
        s32 hit_index;
        f32 clamped_tilt;
        func_L01_004F4F18(4, (s32) ((Hero *)D_001A4BE0)->ptr[0x25C0/4], 0xD);
        func_L01_003F1F20(0x16, 0);
        func_L30_004BCB20(1.0f, 0);
        ((Hero *)D_001A4BE0)->f[0x1B0/4] = 0.23000002f;
        func_L01_004E4F30((s32)scratch_a, (s32) (D_001A4BE0 + 0x970), 0.24480002f);
        tilt = ((Hero *)D_001A4BE0)->f[0x2838/4] * 0.024434611f * scratch_a[0];
        if ((D_L30_001D673C == 0) && (((Hero *)D_001A4BE0)->i[0x1B8/4] < 0x32)) {
            ((Hero *)D_001A4BE0)->f[0x1B0/4] = 0.6f;
        }
        launch_frames = ((Hero *)D_001A4BE0)->i[0x1B8/4];
        ramp_frames = 0x2A;
        if (launch_frames < ramp_frames) {
            tilt *= (f32)launch_frames / (f32)ramp_frames;
        }
        if ((launch_frames >= 0x12) && (func_L01_004F52E0(2.5f, 0.0f, 1.5f) != 0)) {
            ((Hero *)D_001A4BE0)->i[0x984/4] = 1;
        }
        if (((Hero *)D_001A4BE0)->f[0x2838/4] > 0.2f) {
            func_L01_004EEC98(0.0f, 0.0f, tilt);
        }
        func_L01_004EF128(0.040000003f, 0.006f);
        func_L01_004EF178(99999.0f);
        if (D_L30_001D673C != 0) {
            *(u128_t *)(scratch_b) = *(u128_t *)(&((Hero *)D_001A4BE0)->q[0x2F0/16]);
            func_L01_00511158((s32)scratch_b, (s32)scratch_b, 0.17f);
            func_L01_00448340((s32) (D_001A4BE0 + 0x80), (s32)scratch_b, (s32) (D_001A4BE0 + 0x980), 0.057600003f, 0.43200004f, 0.15f);
        } else {
            func_L01_004482A0((s32) (D_001A4BE0 + 0x88), (s32) (D_001A4BE0 + 0x980), ((Hero *)D_001A4BE0)->f[0x338/4] + 0.17f, 0.057600003f, 0.43200004f, 0.15f);
        }
        func_0038CE20((s32)scratch_b, (s32)(D_001A4BE0 + 0x110), 3.0f);
        vec_add_ab((V4 *)scratch_b, (V4 *)scratch_b, (V4 *)(D_001A4BE0 + 0xE0));
        hit_count = func_003D4D00((s32)scratch_b, 0, 0.57f, (s32) ((Hero *)D_001A4BE0)->ptr[0x25C0/4], 0);
        if (hit_count != 0) {
            func_0038CE20((s32)scratch_c, (s32)(D_001A4BE0 + 0x110), 7.0f);
            for (hit_index = 0; hit_index < hit_count; hit_index++) {
                if (func_003C4B50(((s32 *)D_L30_001ED080)[hit_index]) != 0) {
                    func_L01_00446A70(((s32 *)D_L30_001ED080)[hit_index], (s32) ((Hero *)D_001A4BE0)->ptr[0x25C0/4], 0x10000, (s32) (D_001A4BE0 + 0x80), (s32)scratch_c, 1.0f);
                }
            }
        }
        func_L01_004E6390(0.024480002f, 0.43200004f);
        func_L01_004E63C0(0.036000002f, 0.43200004f);
        func_L01_004E63D8(0.0432f, 0.38880002f);
        clamped_tilt = tilt * 27.0f;
        if (clamped_tilt > 1.7f) {
            clamped_tilt = 1.7f;
        } else if (clamped_tilt < -1.7f) {
            clamped_tilt = -1.7f;
        }
        ((Hero *)D_L30_002F2EE0)->f[0x60/4] = -clamped_tilt;
        ((Hero *)D_L30_002F2EE0)->f[0x278/4] = clamped_tilt * 0.5f;
        ((Hero *)D_L30_002F2EE0)->f[0x1C8/4] = clamped_tilt * 0.5f;
        }
        break;
    case 0x2E:
        func_L01_004F47F0();
        if (!((((Hero *)D_001A4BE0)->h[0x1434/2] != 0) || ((((Hero *)D_001A4BE0)->i[0x16B0/4] == 1) && (func_L01_004606E8(0x28, 2, 0, 0) != 0)))) {
            f32 spring_damping;
            f32 spring_gain;
            f32 lean_turn;
            f32 slope_yaw;
            f32 slope_lean;
            spring_damping = 0.2f;
            spring_gain = 0.04f;
            func_L01_004E6390(spring_gain, spring_damping);
            func_L01_004E63A8(spring_gain, spring_damping);
            func_L01_004E63C0(spring_gain, spring_damping);
            func_L01_004E63D8(0.02f, spring_damping);
            if ((*(u8 *)((u8 *)hero_moby + 0x43)) == 0x32) {
                lean_turn = ((Hero *)D_001A4BE0)->f[0x1A8/4];
                if (lean_turn > 1.4f) {
                    lean_turn = 1.4f;
                } else if (lean_turn < -1.4f) {
                    lean_turn = -1.4f;
                }
                ((Hero *)D_L30_002F2EE0)->f[0x60/4] = lean_turn * -0.14f;
                ((Hero *)D_L30_002F2EE0)->f[0x118/4] = lean_turn * 0.3f;
                ((Hero *)D_L30_002F2EE0)->f[0x1C0/4] = lean_turn * -0.22f;
                ((Hero *)D_L30_002F2EE0)->f[0x278/4] = lean_turn * 0.4f;
                ((Hero *)D_L30_002F2EE0)->f[0x274/4] = fabs_asm(lean_turn) * -0.09f;
                ((Hero *)D_L30_002F2EE0)->f[0x270/4] = fabs_asm(lean_turn) * 0.08f;
            } else if ((*(u8 *)((u8 *)hero_moby + 0x43)) == 0x54) {
                slope_yaw = func_0038DAB8(func_0038DB00(func_0038D160(((Hero *)D_001A4BE0)->f[0x110/4], ((Hero *)D_001A4BE0)->f[0x114/4]), ((Hero *)D_001A4BE0)->f[0x98/4]), 3.1415927f);
                slope_lean = ((Hero *)D_001A4BE0)->f[0x174/4] / 0.060000002f * 0.34906584f;
                if (slope_lean > 0.43633232f) {
                    slope_lean = 0.43633232f;
                }
                {
                f32 lean_side = func_0038D098(slope_yaw) * slope_lean;
                f32 lean_forward = -func_0038D0B0(slope_yaw) * slope_lean;
                ((Hero *)D_L30_002F2EE0)->f[0x114/4] = lean_side;
                ((Hero *)D_L30_002F2EE0)->f[0x110/4] = lean_forward;
                }
            }
        }
        if (((Hero *)D_001A4BE0)->h[0x36E/2] != 0) {
            func_L01_00510F08((s32)D_001A4BE0 + 0xF0, (s32)D_001A4BE0 + 0x110, 0.010000001f);
        } else {
            ((Hero *)D_001A4BE0)->i[0xF8/4] = 0;
            func_L01_00510F08((s32)(D_001A4BE0 + 0xF0), (s32)(D_001A4BE0 + 0xF0), 0.060000002f);
        }
        break;
    case 0x30:
        {
        f32 old_yaw;
        f32 yaw_change;
        f32 bank;
        f32 fall_speed;
        func_L01_004F4F18(2, (s32)((Hero *)D_001A4BE0)->ptr[0x25C0/4], 6);
        func_L01_004E5C08(4, 2, 0);
        scratch_a[0] = ((Hero *)D_001A4BE0)->f[0x80/4] + func_003824E0(-0.25f, 0.25f);
        scratch_a[1] = ((Hero *)D_001A4BE0)->f[0x84/4] + func_003824E0(-0.25f, 0.25f);
        scratch_a[2] = ((Hero *)D_001A4BE0)->f[0x88/4] + func_003824E0(-0.1f, 0.4f);
        func_0038CE20((s32)scratch_b, (s32)(D_001A4BE0 + 0x110), 0.9f);
        scratch_b[0] += func_003824E0(-0.014f, 0.014f);
        scratch_b[1] += func_003824E0(-0.014f, 0.014f);
        scratch_b[2] += func_003824E0(0.020000001f, 0.040000003f);
        func_L01_0046ADE0((s32)scratch_a, (s32)scratch_b, func_003824E0(37800.0f, 75600.0f));
        ((Hero *)D_001A4BE0)->f[0x1A0/4] = ((Hero *)D_001A4BE0)->f[0xB20/4];
        old_yaw = ((Hero *)D_001A4BE0)->f[0x98/4];
        func_L01_004EEDD0(0, 0.04752f, 0.43200004f, 0.08377581f);
        yaw_change = func_0038DBA0(((Hero *)D_001A4BE0)->f[0x98/4], old_yaw);
        qzero((V4 *)(D_001A4BE0 + 0xF0));
        func_L01_004F4730(0.0028000001f);
        fall_speed = ((Hero *)D_001A4BE0)->f[0x118/4] - 0.020000001f;
        ((Hero *)D_001A4BE0)->f[0xF8/4] = fall_speed;
        if (fall_speed > -0.016f) {
            ((Hero *)D_001A4BE0)->f[0xF8/4] = -0.016f;
        }
        if (yaw_change > 0.02792527f) {
            yaw_change = 0.02792527f;
        }
        bank = yaw_change * 9.0f;
        func_L01_00448728((s32)(D_001A4BE0 + 0x90), bank * 0.5f, (s32)(D_001A4BE0 + 0xB34), 0.007f, 0.17f, 0.024434611f, 0);
        func_L01_00448728((s32)(D_001A4BE0 + 0x94), -((Hero *)D_001A4BE0)->f[0xB24/4], (s32)(D_001A4BE0 + 0xB38), 0.050400004f, 0.43200004f, 0.038397245f, 0);
        func_L01_004E63A8(0.009f, 0.22f);
        func_L01_004E63C0(0.04f, 0.2f);
        func_L01_004E63D8(0.02f, 0.2f);
        ((Hero *)D_L30_002F2EE0)->f[0x118/4] = bank * 2.1f;
        ((Hero *)D_L30_002F2EE0)->f[0x110/4] = bank * 3.5f;
        }
        break;
    /* States 0x27-0x2A and 0x3E follow splines, probably rail grinding; hero +0x600 is set while
       he changes rails. */
    case 0x27:
    case 0x28:
    case 0x29:
    case 0x2A:
    case 0x3E:
        {
        u32 rail_state;
        s32 rail_sound_slot;
        s32 rail_item;
        s32 item_flag;
        s32 can_lean;
        s32 leave_rail;
        s32 rail_end_frames;
        s32 probe_result;
        s32 n27;
        s32 rail_sequence;
        f32 a27;
        f32 r27;
        f32 rail_spring_damping;
        f32 x27;
        f32 advance_distance;
        f32 lean_target;
        f32 rail_pitch;
        f32 speed_adjust;
        f32 lL;
        s32 next_point;
        f32 rail_direction;
        f32 c578;
        s32 spFC;
        f32 probe_t;
        s32 ahead_segment;
        f32 ahead_t;
        f32 neg_offset_length;
        rail_state = ((Hero *)D_001A4BE0)->u[0x25C4/4];
        if (((u32)(rail_state - 0x28) >= 2U) && (rail_state != 0x3E)) {
            func_L01_004F4F18(0, (s32)((Hero *)D_001A4BE0)->ptr[0x25C0/4], 0);
        } else {
            rail_sound_slot = ((Hero *)D_001A4BE0)->i[0x278C/4];
            if (rail_sound_slot != -1) {
                u8 *voice = (u8 *)D_001A30B0 + (rail_sound_slot << 7);
                if ((*(void **)(voice + 0xDC) == ((Hero *)D_001A4BE0)->ptr[0x25C0/4]) && (*(u8 *)(voice + 0xD0) != 0)) {
                    func_003A4F28(rail_sound_slot);
                }
            }
            ((Hero *)D_001A4BE0)->i[0x278C/4] = -1;
        }
        rail_state = ((Hero *)D_001A4BE0)->u[0x25C4/4];
        if ((rail_state == 0x27) || (rail_state == 0x2A)) {
            f32 spark_yaw;
            f32 spark_speed;
            *(u128_t *)scratch_a = ((Hero *)D_001A4BE0)->q[0x80/16];
            spark_yaw = func_0038DAB8(((Hero *)D_001A4BE0)->f[0x5EC/4], func_L01_00443A18(0.0f, 0.5235988f));
            spark_speed = func_003824E0(0.080000006f, 0.14000002f);
            scratch_b[0] = func_0038D098(spark_yaw) * spark_speed;
            scratch_b[1] = func_0038D0B0(spark_yaw) * spark_speed;
            scratch_b[2] = 0.0f;
            scratch_b[2] = func_003824E0(0.060000002f, 0.10000001f);
            scratch_b[3] = -0.012f;
            func_L01_00466F50((s32)scratch_a, (s32)scratch_b, 0, -1.0f, 0.0f);
        }
        rail_item = ((Hero *)D_001A4BE0)->i[0x1228/4];
        item_flag = (((ItemDef *)D_L30_002C3E80)[D_001425C0[rail_item]].x18 != 0);
        if (rail_item == 0xB) {
            item_flag = 0;
        }
        can_lean = 0;
        if (item_flag != 0) {
            can_lean = ((Hero *)D_001A4BE0)->b[0x25EB] != 0;
        }
        func_L01_00476B98(((Hero *)D_001A4BE0)->i[0x5D0/4], (s32)(D_001A4BE0 + 0x80), (s32)(D_001A4BE0 + 0x570), (s32)(D_001A4BE0 + 0x5D4), (s32)(D_001A4BE0 + 0x5D8), 999.0f, ((Hero *)D_001A4BE0)->i[0x5F4/4], 2.0f, 2.5f);
        if (((Hero *)D_001A4BE0)->i[0x600/4] != 0) {
            func_L01_00476B98(((Hero *)D_001A4BE0)->i[0x604/4], (s32)(D_001A4BE0 + 0x80), (s32)(D_001A4BE0 + 0x5B0), (s32)(D_001A4BE0 + 0x608), (s32)(D_001A4BE0 + 0x60C), 999.0f, ((Hero *)D_001A4BE0)->i[0x610/4], 2.0f, 2.5f);
        }
        leave_rail = 0;
        if (((Hero *)D_001A4BE0)->f[0x33C/4] > 1.0699999f) {
            rail_state = ((Hero *)D_001A4BE0)->u[0x25C4/4];
            if ((rail_state != 0x28) && (rail_state != 0x3E) && (((Hero *)D_001A4BE0)->i[0x600/4] == 0)) {
                leave_rail = ((Hero *)D_001A4BE0)->i[0x1BC/4] >= 0x1A;
            }
        }
        if (leave_rail != 0) {
            ((Hero *)D_001A4BE0)->i[0x668/4]++;
        } else {
            ((Hero *)D_001A4BE0)->i[0x668/4] = 0;
        }
        rail_end_frames = ((Hero *)D_001A4BE0)->i[0x5E0/4];
        if (((rail_end_frames != 0) && ((((Hero *)D_001A4BE0)->i[0x5E0/4] = rail_end_frames + 1) != 0)) || (leave_rail != 0)) {
            *(u128_t *)(D_001A4BE0 + 0xF0) = *(u128_t *)(D_001A4BE0 + 0x120);
            if ((u32)(((Hero *)D_001A4BE0)->u[0x25C4/4] - 0x28) < 2U) {
                func_L01_004F1638();
                break;
            }
            if (func_0038CED8((s32)(D_001A4BE0 + 0xF0)) < 0.050000004f) {
                func_003C4138((s32)(D_001A4BE0 + 0x1B4), 0.080000006f, 0.016f);
                ((Hero *)D_001A4BE0)->f[0xF0/4] = func_0038D098(((Hero *)D_001A4BE0)->f[0x5EC/4]) * ((Hero *)D_001A4BE0)->f[0x1B4/4];
                ((Hero *)D_001A4BE0)->f[0xF4/4] = func_0038D0B0(((Hero *)D_001A4BE0)->f[0x5EC/4]) * ((Hero *)D_001A4BE0)->f[0x1B4/4];
            }
            ((Hero *)D_001A4BE0)->f[0xF8/4] = ((Hero *)D_001A4BE0)->f[0xF8/4] - 0.0088f;
            break;
        }
        rail_direction = (f32)((Hero *)D_001A4BE0)->i[0x5E8/4];
        advance_distance = ((Hero *)D_001A4BE0)->f[0x5E4/4] * rail_direction;
        if (((Hero *)D_001A4BE0)->u[0x25C4/4] == 0x3E) {
            advance_distance = ((Hero *)D_001A4BE0)->f[0x63C/4] * rail_direction;
        }
        func_L01_00476498(((Hero *)D_001A4BE0)->i[0x5D0/4], (s32)scratch_a, (s32)(D_001A4BE0 + 0x5D4), (s32)(D_001A4BE0 + 0x5D8), advance_distance, ((Hero *)D_001A4BE0)->i[0x5F4/4]);
        if (((Hero *)D_001A4BE0)->i[0x600/4] != 0) {
            func_L01_00476498(((Hero *)D_001A4BE0)->i[0x604/4], (s32)scratch_b, (s32)(D_001A4BE0 + 0x608), (s32)(D_001A4BE0 + 0x60C), advance_distance, ((Hero *)D_001A4BE0)->i[0x610/4]);
        }
        if (((Hero *)D_001A4BE0)->i[0x1BC/4] >= 0x4C) {
            f32 probe_distance = ((Hero *)D_001A4BE0)->f[0x170/4] * 25.333334f;
            f32 bend;
            *(u128_t *)scratch_c = ((Hero *)D_001A4BE0)->q[0x80/16];
            spFC = ((Hero *)D_001A4BE0)->i[0x5D4/4];
            probe_t = ((Hero *)D_001A4BE0)->f[0x5D8/4];
            probe_result = func_L01_00476498(((Hero *)D_001A4BE0)->i[0x5D0/4], (s32)scratch_c, (s32)&spFC, (s32)&probe_t, probe_distance, ((Hero *)D_001A4BE0)->i[0x5F4/4]);
            *(u128_t *)scratch_d = ((Hero *)D_001A4BE0)->q[0x80/16];
            spFC = ((Hero *)D_001A4BE0)->i[0x5D4/4];
            probe_t = ((Hero *)D_001A4BE0)->f[0x5D8/4];
            probe_result |= func_L01_00476498(((Hero *)D_001A4BE0)->i[0x5D0/4], (s32)scratch_d, (s32)&spFC, (s32)&probe_t, probe_distance + 0.1f, ((Hero *)D_001A4BE0)->i[0x5F4/4]);
            if (((probe_result == 0) || (((Hero *)D_001A4BE0)->i[0x5F4/4] != 0)) && (((Hero *)D_001A4BE0)->u[0x25C4/4] == 0x27)) {
                bend = func_0038DB00(((Hero *)D_001A4BE0)->f[0x5EC/4], func_0038D160(scratch_d[0] - scratch_c[0], scratch_d[1] - scratch_c[1])) * 0.47f;
                if (bend > 0.7853982f) {
                    bend = 0.7853982f;
                }
                if (bend < -0.7853982f) {
                    bend = -0.7853982f;
                }
                func_L01_004E6390(0.03f, 0.2f);
                if (((Hero *)D_001A4BE0)->i[0x5FC/4] != 0) {
                    ((Hero *)D_L30_002F2EE0)->f[0x64/4] = -bend;
                } else {
                    ((Hero *)D_L30_002F2EE0)->f[0x64/4] = bend;
                }
            }
        }
        rail_state = ((Hero *)D_001A4BE0)->u[0x25C4/4];
        if ((rail_state != 0x28) && (rail_state != 0x3E) && (rail_state != 0x29)) {
            ((Hero *)D_L30_002F2EE0)->f[0x60/4] = func_0038D160(func_0038CED8((s32)(D_001A4BE0 + 0x110)), ((Hero *)D_001A4BE0)->f[0x118/4]);
        }
        if (item_flag != 0) {
            rail_spring_damping = 0.43200004f;
            func_L01_004E63D8(0.024480002f, rail_spring_damping);
            func_L01_004E63A8(0.03888f, rail_spring_damping);
            func_L01_004E63C0(0.03888f, rail_spring_damping);
            if (((Hero *)D_001A4BE0)->i[0x648/4] != 0) {
                f32 aim_angle;
                vec_sub_ab((V4 *)scratch_c, (V4 *)(((Hero *)D_001A4BE0)->i[0x648/4] + 0x10), (V4 *)(D_001A4BE0 + 0x80));
                func_0038D000((s32)scratch_c, (s32)scratch_c, (s32)(D_001A4BE0 + 0x40));
                aim_angle = func_0038D160(scratch_c[0], scratch_c[1]);
                if ((*(u8 *)((u8 *)((Hero *)D_001A4BE0)->ptr[0x25C0/4] + 0x42)) == 0x2C) {
                    aim_angle = func_0038DB00(aim_angle, 1.5707964f);
                    ((Hero *)D_L30_002F2EE0)->f[0x278/4] = aim_angle * 0.3f;
                    ((Hero *)D_L30_002F2EE0)->f[0x1C8/4] = aim_angle * 0.2f;
                } else {
                    aim_angle = func_0038DB00(aim_angle, -1.5707964f);
                    ((Hero *)D_L30_002F2EE0)->f[0x278/4] = aim_angle * 0.3f;
                    ((Hero *)D_L30_002F2EE0)->f[0x1C8/4] = aim_angle * 0.5f;
                }
            } else {
                f32 twist_factor;
                f32 base_angle;
                rail_sequence = *(u8 *)((u8 *)((Hero *)D_001A4BE0)->ptr[0x25C0/4] + 0x43);
                if (rail_sequence == 0x2C) {
                    twist_factor = 1.7f;
                    base_angle = 0.7330383f;
                    ((Hero *)D_L30_002F2EE0)->f[0x278/4] = func_0038DAB8(-0.82030475f, ((Hero *)D_001A4BE0)->f[0x640/4]);
                    ((Hero *)D_L30_002F2EE0)->f[0x118/4] = func_0038DAB8(base_angle, ((Hero *)D_001A4BE0)->f[0x640/4] / twist_factor);
                    ((Hero *)D_L30_002F2EE0)->f[0x1C8/4] = func_0038DAB8(base_angle, ((Hero *)D_001A4BE0)->f[0x640/4] / twist_factor);
                } else if (rail_sequence == 0x43) {
                    twist_factor = 0.5f;
                    base_angle = -0.06981317f;
                    ((Hero *)D_L30_002F2EE0)->f[0x278/4] = func_0038DAB8(0.13962634f, ((Hero *)D_001A4BE0)->f[0x640/4]);
                    ((Hero *)D_L30_002F2EE0)->f[0x118/4] = func_0038DAB8(base_angle, ((Hero *)D_001A4BE0)->f[0x640/4] * twist_factor);
                    ((Hero *)D_L30_002F2EE0)->f[0x1C8/4] = func_0038DAB8(base_angle, ((Hero *)D_001A4BE0)->f[0x640/4] * twist_factor);
                } else if (rail_sequence == 0x42) {
                    twist_factor = 1.7f;
                    base_angle = 0.7330383f;
                    ((Hero *)D_L30_002F2EE0)->f[0x278/4] = func_0038DAB8(-0.82030475f, ((Hero *)D_001A4BE0)->f[0x640/4]);
                    ((Hero *)D_L30_002F2EE0)->f[0x118/4] = func_0038DAB8(base_angle, ((Hero *)D_001A4BE0)->f[0x640/4] / twist_factor);
                    ((Hero *)D_L30_002F2EE0)->f[0x1C8/4] = func_0038DAB8(base_angle, ((Hero *)D_001A4BE0)->f[0x640/4] / twist_factor);
                }
            }
        }
        next_point = func_L01_00476440(((Hero *)D_001A4BE0)->i[0x5D0/4], ((Hero *)D_001A4BE0)->i[0x5D4/4], ((Hero *)D_001A4BE0)->i[0x5E8/4], ((Hero *)D_001A4BE0)->i[0x5F4/4]);
        vec_sub_ba((V4 *)scratch_c, (V4 *)((u8 *)((Hero *)D_001A4BE0)->i[0x5D0/4] + next_point * 16 + 0x10), (V4 *)scratch_a);
        if (func_0038CEA8((s32)scratch_c) < 0.001f) {
            if (((Hero *)D_001A4BE0)->i[0x5D4/4] == next_point) {
                ((Hero *)D_001A4BE0)->i[0x5E0/4] = 1;
                break;
            }
        } else {
            ((Hero *)D_001A4BE0)->f[0x5EC/4] = func_0038D160(scratch_c[0], scratch_c[1]);
            ((Hero *)D_001A4BE0)->f[0x5F0/4] = func_0038D160(func_0038CED8((s32)scratch_c), scratch_c[2]);
        }
        ((Hero *)D_001A4BE0)->f[0x1A0/4] = func_0038DAB8(((Hero *)D_001A4BE0)->f[0x5EC/4], ((Hero *)D_001A4BE0)->f[0x5F8/4]);
        func_L01_004EEDD0(0, 0.0216f, 0.21600002f, 0.12566371f);
        rail_state = ((Hero *)D_001A4BE0)->u[0x25C4/4];
        if ((((u32)(rail_state - 0x28) < 2U) && (((Hero *)D_001A4BE0)->b[0x46C] == 0)) || (rail_state == 0x3E)) {
            if (((Hero *)D_001A4BE0)->i[0x634/4] != 0) {
                f32 switch_yaw;
                switch_yaw = func_0038D160(((Hero *)D_001A4BE0)->f[0x5C0/4] - ((Hero *)D_001A4BE0)->f[0x80/4], ((Hero *)D_001A4BE0)->f[0x5C4/4] - ((Hero *)D_001A4BE0)->f[0x84/4]);
                if (func_0038DBA0(((Hero *)D_001A4BE0)->f[0x98/4], switch_yaw) < 1.5707964f) {
                    ((Hero *)D_001A4BE0)->f[0x1A0/4] = switch_yaw;
                    func_L01_004EEDD0(0, 0.057600003f, 0.28800002f, 0.12566371f);
                }
            }
            if ((((Hero *)D_001A4BE0)->i[0x600/4] != 0) && (((Hero *)D_001A4BE0)->i[0x618/4] < 0x29)) {
                f32 rail_z;
                f32 hero_z;
                s32 switch_frames;
                switch_frames = ((Hero *)D_001A4BE0)->i[0x618/4] + 1;
                vec_sub_ba((V4 *)scratch_c, (V4 *)scratch_a, (V4 *)scratch_b);
                ((Hero *)D_001A4BE0)->i[0x618/4] = switch_frames;
                func_0038CE20((s32)scratch_c, (s32)scratch_c, (f32)switch_frames / 40.0f);
                vec_sub_ba((V4 *)scratch_d, (V4 *)scratch_a, (V4 *)scratch_b);
                func_0038CE20((s32)scratch_d, (s32)scratch_d, (f32)(((Hero *)D_001A4BE0)->i[0x618/4] - 1) / 40.0f);
                ((Hero *)D_001A4BE0)->f[0x88/4] = ((Hero *)D_001A4BE0)->f[0x88/4] + (scratch_c[2] - scratch_d[2]);
                vec_add_ba((V4 *)scratch_d, (V4 *)scratch_b, (V4 *)scratch_c);
                vec_sub_ab((V4 *)scratch_c, (V4 *)scratch_d, (V4 *)(D_001A4BE0 + 0x80));
                ((Hero *)D_001A4BE0)->f[0xF0/4] = scratch_c[0];
                ((Hero *)D_001A4BE0)->f[0xF4/4] = scratch_c[1];
                vec_sub_ab((V4 *)scratch_c, (V4 *)scratch_a, (V4 *)(D_001A4BE0 + 0x570));
                rail_z = ((Hero *)D_001A4BE0)->f[0x578/4];
                hero_z = ((Hero *)D_001A4BE0)->f[0x88/4] + scratch_c[2];
                ((Hero *)D_001A4BE0)->f[0x88/4] = hero_z;
                if (hero_z < rail_z) {
                    if (((Hero *)D_001A4BE0)->i[0x618/4] < 0x29) {
                        if (hero_z < rail_z) {
                            ((Hero *)D_001A4BE0)->f[0x88/4] = rail_z;
                        }
                    }
                }
            } else {
                vec_sub_ab((V4 *)scratch_c, (V4 *)scratch_a, (V4 *)(D_001A4BE0 + 0x570));
                ((Hero *)D_001A4BE0)->f[0xF0/4] = scratch_c[0];
                ((Hero *)D_001A4BE0)->f[0xF4/4] = scratch_c[1];
                ((Hero *)D_001A4BE0)->f[0x88/4] = ((Hero *)D_001A4BE0)->f[0x88/4] + scratch_c[2];
                vec_sub_ba((V4 *)scratch_d, (V4 *)(D_001A4BE0 + 0x570), (V4 *)(D_001A4BE0 + 0x80));
                scratch_d[2] = 0.0f;
                if (func_0038CEA8((s32)scratch_d) > 0.020000001f) {
                    func_0038CF68((s32)scratch_d, (s32)scratch_d, 0.020000001f);
                }
                ((Hero *)D_001A4BE0)->f[0x80/4] = ((Hero *)D_001A4BE0)->f[0x80/4] + scratch_d[0];
                ((Hero *)D_001A4BE0)->f[0x84/4] = ((Hero *)D_001A4BE0)->f[0x84/4] + scratch_d[1];
            }
            if (((Hero *)D_001A4BE0)->u[0x25C4/4] == 0x3E) {
                ((Hero *)D_001A4BE0)->f[0xF8/4] = ((Hero *)D_001A4BE0)->f[0xF8/4] - 0.0092f;
            } else {
                func_L01_004F1638();
            }
        } else {
            ((Hero *)D_001A4BE0)->i[0x600/4] = 0;
            lean_target = 0.0f;
            if ((((Hero *)D_001A4BE0)->f[0x2838/4] > 0.2f) && (can_lean != 0)) {
                func_L30_004BCB20(1.0f, 0);
                lean_target = func_0038DB00(((Hero *)D_001A4BE0)->f[0x1A0/4], ((Hero *)D_001A4BE0)->f[0x5EC/4]);
                if (lean_target > 0.7853982f) {
                    lean_target = 0.7853982f;
                } else if (lean_target < -0.7853982f) {
                    lean_target = -0.7853982f;
                }
            }
            func_L01_00448728((s32)(D_001A4BE0 + 0x640), lean_target, (s32)(D_001A4BE0 + 0x644), 0.0216f, 0.43200004f, 0.0f, 0);
            func_003C4138((s32)(D_001A4BE0 + 0x620), 0.24000001f, 0.006f);
            ahead_segment = ((Hero *)D_001A4BE0)->i[0x5D4/4];
            ahead_t = ((Hero *)D_001A4BE0)->f[0x5D8/4];
            *(u128_t *)scratch_c = ((Hero *)D_001A4BE0)->q[0x80/16];
            func_L01_00476498(((Hero *)D_001A4BE0)->i[0x5D0/4], (s32)scratch_c, (s32)&ahead_segment, (s32)&ahead_t, 0.3f, ((Hero *)D_001A4BE0)->i[0x5F4/4]);
            rail_pitch = func_0038D160(func_0038CF38((s32)(D_001A4BE0 + 0x570), (s32)scratch_c), scratch_c[2] - ((Hero *)D_001A4BE0)->f[0x578/4]);
            if (rail_pitch > 0.0f) {
                speed_adjust = rail_pitch * 1.9098593f * -0.050000004f;
                if (rail_pitch > 0.2617994f) {
                    ((Hero *)D_001A4BE0)->i[0x61C/4] = 0;
                } else if ((rail_pitch < 0.13962634f) && (((Hero *)D_001A4BE0)->i[0x61C/4] == 0)) {
                    ((Hero *)D_001A4BE0)->i[0x61C/4] = -1;
                }
            } else {
                speed_adjust = -rail_pitch * 2.864789f * 0.16000001f;
                if (rail_pitch < -0.19198622f) {
                    ((Hero *)D_001A4BE0)->i[0x61C/4] = 1;
                } else if ((rail_pitch > -0.12217305f) && (((Hero *)D_001A4BE0)->i[0x61C/4] == 1)) {
                    ((Hero *)D_001A4BE0)->i[0x61C/4] = -1;
                }
            }
            if (((Hero *)D_001A4BE0)->f[0x614/4] < speed_adjust) {
                func_003C4138((s32)(D_001A4BE0 + 0x614), speed_adjust, 0.0032000002f);
            } else {
                func_003C4138((s32)(D_001A4BE0 + 0x614), speed_adjust, 0.00080000004f);
            }
            if (((Hero *)D_001A4BE0)->f[0x614/4] > 0.24000001f) {
                ((Hero *)D_001A4BE0)->f[0x614/4] = 0.24000001f;
            }
            if (((Hero *)D_001A4BE0)->f[0x614/4] < -0.050000004f) {
                ((Hero *)D_001A4BE0)->f[0x614/4] = -0.050000004f;
            }
            ((Hero *)D_001A4BE0)->f[0x5E4/4] = ((Hero *)D_001A4BE0)->f[0x620/4] + ((Hero *)D_001A4BE0)->f[0x614/4];
            if (((Hero *)D_001A4BE0)->f[0x5E4/4] < 0.0f) {
                ((Hero *)D_001A4BE0)->f[0x5E4/4] = 0.0f;
            }
            do {
            vec_sub_ab((V4 *)(D_001A4BE0 + 0xF0), (V4 *)scratch_a, (V4 *)(D_001A4BE0 + 0x570));
            vec_sub_ba((V4 *)scratch_c, (V4 *)(D_001A4BE0 + 0x570), (V4 *)(D_001A4BE0 + 0x80));
            neg_offset_length = -func_0038CEA8((s32)scratch_c);
            func_L01_004482A0((s32)&neg_offset_length, (s32)(D_001A4BE0 + 0x64C), 0.0f, 0.0432f, 0.43200004f, 0.14000002f);
            {
            f32 offset_length = func_0038CEA8((s32)scratch_c);
            if (offset_length < ((Hero *)D_001A4BE0)->f[0x64C/4]) {
                ((Hero *)D_001A4BE0)->f[0x64C/4] = offset_length;
            }
            if (((Hero *)D_001A4BE0)->f[0x64C/4] < offset_length) {
                func_0038CF68((s32)scratch_c, (s32)scratch_c, ((Hero *)D_001A4BE0)->f[0x64C/4]);
            }
            }
            vec_add_ab((V4 *)(D_001A4BE0 + 0x80), (V4 *)(D_001A4BE0 + 0x80), (V4 *)scratch_c);
            } while (0);
            {
            f32 hero_z = ((Hero *)D_001A4BE0)->f[0x88/4];
            f32 rail_z = ((Hero *)D_001A4BE0)->f[0x578/4];
            if (hero_z < rail_z) {
                if (((Hero *)D_001A4BE0)->f[0x33C/4] < 1.0f) {
                    if (hero_z < rail_z) {
                        ((Hero *)D_001A4BE0)->f[0x88/4] = rail_z;
                    }
                }
            }
            }
        }
        if (((Hero *)D_001A4BE0)->u[0x25C4/4] == 0x2A) {
            if (((Hero *)D_001A4BE0)->i[0x1B8/4] < 0x11) {
                f32 throw_angle;
                throw_angle = func_0038DAB8(((Hero *)D_001A4BE0)->f[0x5EC/4], func_L01_00443A18(0.34906584f, 0.61086524f));
                scratch_block[4] = func_0038D098(throw_angle);
                scratch_block[5] = func_0038D0B0(throw_angle);
                scratch_block[6] = 0.0f;
                func_L01_00446760((s32)scratch_c, (s32)((Hero *)D_001A4BE0)->ptr[0x25C0/4], 0x10000, 1.0f, (s32)&scratch_block[4]);
                *(u128_t *)&scratch_block[8] = ((Hero *)D_001A4BE0)->q[0x80/16];
                scratch_block[10] += 0.6f;
                func_003D4D00((s32)&scratch_block[8], 0x10, 1.0f, (s32)((Hero *)D_001A4BE0)->ptr[0x25C0/4], (s32)scratch_c);
            }
        }
        }
        break;
    /* States 0x76 and 0xAD also follow a spline, held to it by a spring. */
    case 0x76:
        {
        s32 path_next_point;
        f32 trail_yaw;
        f32 trail_speed;
        f32 path_offset_length;
        f32 spFC;
        func_L01_004E9090((s32)scratch_a);
        if ((*(u8 *)((u8 *)((Hero *)D_001A4BE0)->ptr[0x25C0/4] + 0x43)) == 0x53) {
            if (D_001D545C != 2) {
                func_L01_004F4F18(0, (s32)((Hero *)D_001A4BE0)->ptr[0x25C0/4], 0);
            } else {
                func_L01_004F4F18(0, (s32)((Hero *)D_001A4BE0)->ptr[0x25C0/4], 0x17);
            }
            if (D_L30_001DF2C0 & 1) {
                *(u128_t *)scratch_b = *(u128_t *)scratch_a;
                func_0038CE20((s32)scratch_c, (s32)(D_001A4BE0 + 0x110), 0.4f);
                trail_yaw = func_0038DAB8(((Hero *)D_001A4BE0)->f[0x6B0/4], func_L01_00443A18(0.0f, 0.5235988f));
                trail_speed = func_003824E0(0.0f, 0.080000006f);
                scratch_c[0] += func_0038D098(trail_yaw) * trail_speed;
                scratch_c[1] += func_0038D0B0(trail_yaw) * trail_speed;
                scratch_c[2] = func_003824E0(0.060000002f, 0.10000001f);
                scratch_c[3] = -0.014f;
                func_L01_00466F50((s32)scratch_b, (s32)scratch_c, 0, -1.0f, 0.0f);
            }
        }
        func_L01_00476B98(((Hero *)D_001A4BE0)->i[0x690/4], (s32)scratch_a, (s32)(D_001A4BE0 + 0x670), (s32)(D_001A4BE0 + 0x694), (s32)(D_001A4BE0 + 0x698), 999.0f, ((Hero *)D_001A4BE0)->i[0x6AC/4], 8.0f, 2.5f);
        if (((Hero *)D_001A4BE0)->i[0x6A0/4] != 0) {
            ((Hero *)D_001A4BE0)->i[0x6A0/4]++;
            *(u128_t *)(D_001A4BE0 + 0xF0) = *(u128_t *)(D_001A4BE0 + 0x120);
            ((Hero *)D_001A4BE0)->f[0xF8/4] = ((Hero *)D_001A4BE0)->f[0xF8/4] - 0.0088f;
            break;
        }
        func_L01_00476498(((Hero *)D_001A4BE0)->i[0x690/4], (s32)scratch_b, (s32)(D_001A4BE0 + 0x694), (s32)(D_001A4BE0 + 0x698), ((Hero *)D_001A4BE0)->f[0x6A4/4], ((Hero *)D_001A4BE0)->i[0x6AC/4]);
        path_next_point = func_L01_00476440(((Hero *)D_001A4BE0)->i[0x690/4], ((Hero *)D_001A4BE0)->i[0x694/4], 1, ((Hero *)D_001A4BE0)->i[0x6AC/4]);
        vec_sub_ba((V4 *)scratch_c, (V4 *)((u8 *)((Hero *)D_001A4BE0)->i[0x690/4] + path_next_point * 16 + 0x10), (V4 *)scratch_b);
        if (func_0038CEA8((s32)scratch_c) < 0.001f) {
            if (((Hero *)D_001A4BE0)->i[0x694/4] == path_next_point) {
                ((Hero *)D_001A4BE0)->i[0x6A0/4] = 1;
                break;
            }
        } else {
            ((Hero *)D_001A4BE0)->f[0x6B0/4] = func_0038D160(scratch_c[0], scratch_c[1]);
            ((Hero *)D_001A4BE0)->f[0x6B4/4] = func_0038D160(func_0038CED8((s32)scratch_c), scratch_c[2]);
        }
        *(u128_t *)(D_001A4BE0 + 0x680) = *(u128_t *)scratch_c;
        ((Hero *)D_001A4BE0)->q[0x190/16] = *(u128_t *)scratch_c;
        ((Hero *)D_001A4BE0)->f[0x1A0/4] = ((Hero *)D_001A4BE0)->f[0x6B0/4];
        func_L01_004EEDD0(0, 0.02592f, 0.28800002f, 0.12915437f);
        func_003C4138((s32)(D_001A4BE0 + 0x6A4), 0.28000003f, 0.0036000002f);
        vec_sub_ab((V4 *)(D_001A4BE0 + 0xF0), (V4 *)scratch_b, (V4 *)(D_001A4BE0 + 0x670));
        vec_sub_ba((V4 *)scratch_c, (V4 *)(D_001A4BE0 + 0x670), (V4 *)scratch_a);
        spFC = -func_0038CEA8((s32)scratch_c);
        func_L01_004482A0((s32)&spFC, (s32)(D_001A4BE0 + 0x6B8), 0.0f, 0.072000004f, 0.43200004f, 0.20000002f);
        path_offset_length = func_0038CEA8((s32)scratch_c);
        if (path_offset_length < ((Hero *)D_001A4BE0)->f[0x6B8/4]) {
            ((Hero *)D_001A4BE0)->f[0x6B8/4] = path_offset_length;
        }
        if (((Hero *)D_001A4BE0)->f[0x6B8/4] < path_offset_length) {
            func_0038CF68((s32)scratch_c, (s32)scratch_c, ((Hero *)D_001A4BE0)->f[0x6B8/4]);
        }
        vec_add_ab((V4 *)(D_001A4BE0 + 0x80), (V4 *)(D_001A4BE0 + 0x80), (V4 *)scratch_c);
        }
        break;
    case 0x17:
    case 0x18:
        {
        vec_sub_ba((V4 *)(D_001A4BE0 + 0x190), (V4 *)(D_001A4BE0 + 0x510), (V4 *)(D_001A4BE0 + 0x500));
        ((Hero *)D_001A4BE0)->f[0x1A0/4] = func_0038D160(((Hero *)D_001A4BE0)->f[0x190/4], ((Hero *)D_001A4BE0)->f[0x194/4]);
        func_L01_004EEDD0(0, 0.057600003f, 0.28800002f, 0.12566371f);
        if (((Hero *)D_001A4BE0)->b[0x25F4] != 2) {
            func_L01_00448690((s32)(D_001A4BE0 + 0x94), 0, 0.0f, 0.09424779f);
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
        func_L01_004EEDD0(0, 0.028800001f, 0.28800002f, 0.09424779f);
        vec_sub_ab((V4 *)(D_001A4BE0 + 0xF0), (V4 *)(D_001A4BE0 + 0x500), (V4 *)(D_001A4BE0 + 0x80));
        func_003C4BB0((s32)(D_001A4BE0 + 0xF0), 0.034f);
        func_003C4138((s32)(D_001A4BE0 + 0x530), ((Hero *)D_001A4BE0)->f[0x88/4], 0.060000002f);
        }
        break;
    case 0x19:
    case 0x1A:
        {
        vec_sub_ba((V4 *)(D_001A4BE0 + 0x190), (V4 *)(D_001A4BE0 + 0x510), (V4 *)(D_001A4BE0 + 0x500));
        ((Hero *)D_001A4BE0)->f[0x1A0/4] = func_0038D160(((Hero *)D_001A4BE0)->f[0x190/4], ((Hero *)D_001A4BE0)->f[0x194/4]);
        func_L01_004EEDD0(0, 0.028800001f, 0.28800002f, 0.09424779f);
        vec_sub_ab((V4 *)(&scratch_block[8]), (V4 *)(D_001A4BE0 + 0x510), (V4 *)(D_001A4BE0 + 0x500));
        qzero((V4 *)(D_001A4BE0 + 0xF0));
        if (((Hero *)D_001A4BE0)->u[0x25C4/4] == 0x19) {
            func_0038CE90((s32)scratch_block, (s32)D_001A4BE0 + 0x2E0, (s32)(&scratch_block[8]));
        } else {
            func_0038CE90((s32)scratch_block, (s32)(&scratch_block[8]), (s32)D_001A4BE0 + 0x2E0);
        }
        func_0038CF68((s32)scratch_block, (s32)scratch_block, 0.2f);
        vec_add_ba((V4 *)(&scratch_block[4]), (V4 *)(D_001A4BE0 + 0x80), (V4 *)scratch_block);
        if (func_L01_004E8318((s32)D_001A4BE0 + 0x80, (s32)D_001A4BE0 + 0x90, 0) == 0) {
            break;
        }
        if (func_L01_004E8318((s32)(&scratch_block[4]), (s32)D_001A4BE0 + 0x90, (s32)scratch_a) != 0) {
            vec_sub_ba((V4 *)(D_001A4BE0 + 0xF0), (V4 *)scratch_a, (V4 *)(D_001A4BE0 + 0x80));
            func_0038CF68((s32)D_001A4BE0 + 0xF0, (s32)D_001A4BE0 + 0xF0, D_L30_001DA440[(s32)((Hero *)D_001A4BE0)->f[0xC18/4]] * 0.5f);
        }
        }
        break;
    case 0x6:
    case 0x2C:
        if (((Hero *)D_001A4BE0)->u[0x25C4/4] == 0x2C) {
            f32 p2C;
            p2C = 0.0f;
            if (((Hero *)D_001A4BE0)->f[0x33C/4] > 4.0f) {
                p2C = 0.43633232f;
            }
            *(u128_t *)scratch_a = ((Hero *)D_001A4BE0)->q[0x90/16];
            func_L01_00448728((s32)&scratch_a[1], p2C, (s32)(D_001A4BE0 + 0xA4), 0.028800001f, 0.43200004f, 0.05235988f, 0);
            func_L01_00448728((s32)scratch_a, 0.0f, (s32)(D_001A4BE0 + 0xA0), 0.028800001f, 0.43200004f, 0.05235988f, 0);
            func_L01_004E5290(((Hero *)D_001A4BE0)->f[0xA0/4], ((Hero *)D_001A4BE0)->f[0xA4/4], 0.0f);
            if (((Hero *)D_001A4BE0)->f[0x33C/4] > 1.0f) {
                ((Hero *)D_001A4BE0)->i[0x25C8/4] = 1;
            }
        }
        func_L01_004EEBA8();
        if (((Hero *)D_001A4BE0)->h[0x1E0/2] == 0) {
            func_L30_004C0028();
        }
        func_L01_004F2E68();
        func_L01_004F0558(0.7f, 0.0f);
        func_L01_00510F08((s32)D_001A4BE0 + 0xF0, (s32)D_001A4BE0 + 0xF0, ((Hero *)D_001A4BE0)->f[0xA00/4]);
        if (func_L01_005114B0((s32)D_001A4BE0 + 0xF0) < -1.0000001f) {
            func_L01_00511508((s32)D_001A4BE0 + 0xF0, (s32)D_001A4BE0 + 0xF0, -1.0000001f);
        }
        break;
    case 0x79:
        ((Hero *)D_001A4BE0)->c[0x25ED] = 1;
        func_003C4138((s32)D_001A4BE0 + 0xA08, ((Hero *)D_001A4BE0)->f[0xA10/4], 0.0034906587f);
        func_003C4138((s32)D_001A4BE0 + 0xA0C, ((Hero *)D_001A4BE0)->f[0xA14/4], 0.0034906587f);
        func_L01_004E5290(((Hero *)D_001A4BE0)->f[0xA08/4], ((Hero *)D_001A4BE0)->f[0xA0C/4], 0.0f);
        func_L01_0040E728((s32)D_001A4BE0 + 0xF0, (s32)D_001A4BE0 + 0xF0, func_0038CED8((s32)D_001A4BE0 + 0xF0) * 0.88f);
        func_L01_00510F08((s32)D_001A4BE0 + 0xF0, (s32)D_001A4BE0 + 0xF0, ((Hero *)D_001A4BE0)->f[0xA00/4]);
        if (func_L01_005114B0((s32)D_001A4BE0 + 0xF0) < -1.0000001f) {
            func_L01_00511508((s32)D_001A4BE0 + 0xF0, (s32)D_001A4BE0 + 0xF0, -1.0000001f);
        }
        break;
    case 0xB0:
        {
        f32 lean;
        f32 stick_lean;
        f32 tB0;
        f32 stick_yaw_error;
        f32 joint_gain;
        f32 joint_damping;
        f32 old_target_yaw;
        joint_damping = 0.25f;
        func_L30_004BCB20(0.16000001f, 0);
        joint_gain = 0.015f;
        old_target_yaw = ((Hero *)D_001A4BE0)->f[0x1A0/4];
        ((Hero *)D_001A4BE0)->f[0x1A0/4] = ((Hero *)D_L30_001E22D8)->f[0];
        func_L01_004EEDD0(0, 0.011520001f, 0.43200004f, 0.08726647f);
        ((Hero *)D_001A4BE0)->f[0x1A0/4] = old_target_yaw;
        func_L01_004F1220(0.006f);
        func_L01_004E6390(0.017f, 0.33f);
        func_L01_004E63A8(joint_gain, joint_damping);
        func_L01_004E63C0(joint_gain, joint_damping);
        func_L01_004E63D8(0.008f, joint_damping);
        lean = ((Hero *)D_001A4BE0)->f[0x1A8/4] * 0.7f;
        if (lean > 1.2f) {
            lean = 1.2f;
        } else if (lean < -1.2f) {
            lean = -1.2f;
        }
        ((Hero *)D_L30_002F2EE0)->f[0x60/4] = -lean * 0.52f;
        if (((Hero *)D_L30_002F2EE0)->f[0x60/4] > 0.28f) {
            ((Hero *)D_L30_002F2EE0)->f[0x60/4] = 0.28f;
        } else if (((Hero *)D_L30_002F2EE0)->f[0x60/4] < -0.28f) {
            ((Hero *)D_L30_002F2EE0)->f[0x60/4] = -0.28f;
        }
        ((Hero *)D_L30_002F2EE0)->f[0x278/4] = lean * 1.2f;
        ((Hero *)D_L30_002F2EE0)->f[0x118/4] = lean * 0.58f;
        ((Hero *)D_L30_002F2EE0)->f[0x1C0/4] = lean * -0.28f;
        if (((Hero *)D_L30_002F2EE0)->f[0x278/4] > 0.6f) {
            ((Hero *)D_L30_002F2EE0)->f[0x278/4] = 0.6f;
        } else if (((Hero *)D_L30_002F2EE0)->f[0x278/4] < -0.6f) {
            ((Hero *)D_L30_002F2EE0)->f[0x278/4] = -0.6f;
        }
        ((Hero *)D_L30_002F2EE0)->f[0x270/4] = fabs_asm(lean) * 0.16f;
        ((Hero *)D_L30_002F2EE0)->f[0x64/4] = func_0038DAB8(((Hero *)D_L30_002F2EE0)->f[0x64/4], -0.12217305f);
        if (((Hero *)D_001A4BE0)->f[0x2838/4] > 0.1f) {
            stick_yaw_error = func_0038DB00(((Hero *)D_001A4BE0)->f[0x1A0/4], ((Hero *)D_001A4BE0)->f[0x98/4]);
            stick_lean = ((Hero *)D_001A4BE0)->f[0x2838/4] * 0.61086524f;
            ((Hero *)D_L30_002F2EE0)->f[0x60/4] = -func_0038D0B0(stick_yaw_error) * stick_lean;
            ((Hero *)D_L30_002F2EE0)->f[0x64/4] = func_0038DAB8(((Hero *)D_L30_002F2EE0)->f[0x64/4], func_0038D098(stick_yaw_error) * stick_lean);
            if (((Hero *)D_L30_002F2EE0)->f[0x60/4] > 0.47123888f) {
                ((Hero *)D_L30_002F2EE0)->f[0x60/4] = 0.47123888f;
            } else if (((Hero *)D_L30_002F2EE0)->f[0x60/4] < -0.47123888f) {
                ((Hero *)D_L30_002F2EE0)->f[0x60/4] = -0.47123888f;
            }
            if (((Hero *)D_L30_002F2EE0)->f[0x64/4] > 0.47123888f) {
                ((Hero *)D_L30_002F2EE0)->f[0x64/4] = 0.47123888f;
            } else if (((Hero *)D_L30_002F2EE0)->f[0x64/4] < -0.47123888f) {
                ((Hero *)D_L30_002F2EE0)->f[0x64/4] = -0.47123888f;
            }
        }
        func_L01_00510F08((s32)D_001A4BE0 + 0xF0, (s32)D_001A4BE0 + 0xF0, 0.028f);
        if (func_L01_005114B0((s32)D_001A4BE0 + 0xF0) < -0.22000001f) {
            func_L01_00511508((s32)D_001A4BE0 + 0xF0, (s32)D_001A4BE0 + 0xF0, -0.22000001f);
        }
        }
        break;
    /* State 8 falls slowly while steering, probably gliding. */
    case 0x8:
        {
        f32 glide_speed;
        f32 fall_scale;
        f32 fall_scale_override;
        f32 glide_up_speed;
        if (func_L01_004E9238(3) == 2) {
            s32 glide_sound_slot = ((Hero *)D_001A4BE0)->i[0x279C/4];
            if (glide_sound_slot != -1) {
                u8 *voice = (u8 *)D_001A30B0 + (glide_sound_slot << 7);
                if ((*(void **)(voice + 0xDC) == ((Hero *)D_001A4BE0)->ptr[0x25C0/4]) && (*(u8 *)(voice + 0xD0) != 0)) {
                    func_003A4F28(glide_sound_slot);
                }
            }
            ((Hero *)D_001A4BE0)->i[0x279C/4] = -1;
            func_L01_004F4F18(3, (s32) ((Hero *)D_001A4BE0)->ptr[0x25C0/4], 2);
        } else {
            s32 other_sound_slot = ((Hero *)D_001A4BE0)->i[0x2798/4];
            if (other_sound_slot != -1) {
                u8 *voice = (u8 *)D_001A30B0 + (other_sound_slot << 7);
                if ((*(void **)(voice + 0xDC) == ((Hero *)D_001A4BE0)->ptr[0x25C0/4]) && (*(u8 *)(voice + 0xD0) != 0)) {
                    func_003A4F28(other_sound_slot);
                }
            }
            ((Hero *)D_001A4BE0)->i[0x2798/4] = -1;
            func_L01_004F4F18(4, (s32) ((Hero *)D_001A4BE0)->ptr[0x25C0/4], 0xD);
        }
        glide_speed = 0.060000002f;
        if (((Hero *)D_001A4BE0)->i[0x1318/4] == 3) {
            glide_speed = 0.10000001f;
        }
        fall_scale_override = ((Hero *)D_001A4BE0)->f[0x284C/4];
        fall_scale = 0.72f;
        if (fall_scale_override != 0.0f) {
            fall_scale = fall_scale_override;
        }
        glide_up_speed = func_L01_005114B0((s32)D_001A4BE0 + 0xF0);
        func_L30_004BCB20(glide_speed, 0);
        func_L01_004EEDD0(0, 0.036000002f, 0.43200004f, 0.25132743f);
        func_L01_004EF128(0.006f, 0.0028000001f);
        func_L01_004EF178(99999.0f);
        func_L01_004F2E68();
        func_L01_00511320((s32)D_001A4BE0 + 0xF0, (s32)D_001A4BE0 + 0xF0);
        func_L01_004482A0((s32)&glide_up_speed, (s32)D_001A4BE0 + 0xA18, -glide_speed * fall_scale, 0.036000002f, 0.43200004f, 0.34000003f);
        func_L01_00510F08((s32)D_001A4BE0 + 0xF0, (s32)D_001A4BE0 + 0xF0, -glide_up_speed);
        if (((Hero *)D_001A4BE0)->f[0x88/4] < ((Hero *)D_001A4BE0)->f[0x460/4]) {
            func_003C4138((s32)D_001A4BE0 + 0x460, ((Hero *)D_001A4BE0)->f[0x88/4], 0.080000006f);
        }
        func_L01_004E7780();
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
        s32 attack_end_frame;
        s32 attack_frames;
        s32 attack_state;
        f32 saved_speed;
        f32 swing_frame;
        f32 speed_cap;
        s32 swing_hit_count;
        s32 swing_hit_index;
        if ((((Hero *)D_001A4BE0)->u[0x25C4/4] == 0x1B) && (((Hero *)D_001A4BE0)->h[0x2884/2] == 0) && (((Hero *)D_001A4BE0)->i[0x1318/4] == 3)) {
            if (func_L01_004EE7F8(10.0f) != 0) {
                func_L01_004F4E70(4, 0);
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
                func_L30_004BCB20(0.12340001f, 0);
            }
            func_L30_004BCB20(((Hero *)D_001A4BE0)->f[0x474/4], 0);
        }
        if (((Hero *)D_001A4BE0)->u[0x25C4/4] == 0x12) {
            if (((Hero *)D_001A4BE0)->i[0x1B8/4] == 0x11) {
                func_L01_004E5EB8(3, 0x10, 1);
                if (D_L30_001E0790 != 0) {
                    func_L01_004C67A0(D_L30_001E0790, D_L30_001E0798, 0, ((Hero *)D_001A4BE0)->f[0x80/4], ((Hero *)D_001A4BE0)->f[0x84/4], 0.4f, 0.35f);
                }
            }
            swing_frame = ((Hero *)D_001A4BE0)->f[0xC18/4];
            if ((swing_frame >= 4.0f) && (swing_frame <= 7.0f)) {
                func_L01_004E5C08(7, 0, 0);
            }
        }
        attack_end_frame = ((Hero *)D_001A4BE0)->h[0x47C/2];
        attack_frames = ((Hero *)D_001A4BE0)->i[0x1B8/4];
        if (attack_frames == attack_end_frame) {
            *(u128_t *)(&((Hero *)D_001A4BE0)->q[0x430/16]) = *(u128_t *)(&((Hero *)D_001A4BE0)->q[0x80/16]);
        }
        if ((((Hero *)D_001A4BE0)->b[0x46C] != 0) || ((attack_frames < attack_end_frame) && (attack_state = ((Hero *)D_001A4BE0)->u[0x25C4/4], (attack_state != 0xB)) && (attack_state != 0x10) && (attack_state != 0xC) && (attack_state != 0x11) && (attack_state != 0x1B) && (attack_state != 0x48))) {
            if (((Hero *)D_001A4BE0)->h[0x4F8/2] != 0) {
                func_L01_004F47F0();
                if ((((Hero *)D_001A4BE0)->u[0x25C4/4] == 0xA) && (((Hero *)D_001A4BE0)->i[0x1B8/4] < 8) && (((Hero *)D_001A4BE0)->f[0x178/4] < 0.14000001f)) {
                    f32 push7 = 0.014f;
                    ((Hero *)D_001A4BE0)->f[0xF0/4] += func_0038D098(((Hero *)D_001A4BE0)->f[0x98/4]) * push7;
                    ((Hero *)D_001A4BE0)->f[0xF4/4] += func_0038D0B0(((Hero *)D_001A4BE0)->f[0x98/4]) * push7;
                    ((Hero *)D_001A4BE0)->q[0x140/16] = ((Hero *)D_001A4BE0)->q[0xF0/16];
                }
            } else {
            if (((Hero *)D_001A4BE0)->b[0x25E4] != 5) {
                func_L01_004EEDD0(0, 0.0216f, 0.28800002f, 0.30019665f);
            }
            saved_speed = ((Hero *)D_001A4BE0)->f[0x1B4/4];
            if (((Hero *)D_001A4BE0)->b[0x46C] >= 2) {
                ((Hero *)D_001A4BE0)->f[0x1B4/4] = saved_speed * 0.4f;
            }
            if ((((Hero *)D_001A4BE0)->h[0x1434/2] != 0) || ((((Hero *)D_001A4BE0)->i[0x16B0/4] == 1) && (func_L01_004606E8(0x28, 2, 0, 0) != 0))) {
                func_L01_004EF178(((Hero *)D_001A4BE0)->f[0x1438/4]);
            } else {
                func_L01_004EF178(99999.0f);
            }
            ((Hero *)D_001A4BE0)->f[0x1B4/4] = saved_speed;
            if (((Hero *)D_001A4BE0)->b[0x46C] != 1) {
                func_L01_004EF128(((Hero *)D_001A4BE0)->f[0x4D0/4], ((Hero *)D_001A4BE0)->f[0x4D4/4]);
            }
            if (((Hero *)D_001A4BE0)->b[0x46C] != 0) {
                if (D_001D52FC->i[0x1D4/4] != 0) {
                    if (((Hero *)D_001A4BE0)->h[0x36A/2] != 0) {
                        ((Hero *)D_001A4BE0)->f[0x1B4/4] = 0.0f;
                    }
                }
                if (((Hero *)D_001A4BE0)->b[0x46C] != 0) {
                    func_L01_004F4730(((Hero *)D_001A4BE0)->f[0x4D4/4]);
                }
            }
            func_L01_004F0558(0.5f, 0.040000003f);
            if (((Hero *)D_001A4BE0)->u[0x25C4/4] == 9) {
                s32 frames_9 = ((Hero *)D_001A4BE0)->i[0x1B8/4];
                if (frames_9 < (((Hero *)D_001A4BE0)->h[0x47C/2] + 3)) {
                    func_L01_00511178((s32)(D_001A4BE0 + 0xF0), (s32)(D_001A4BE0 + 0xF0), (f32) frames_9 * 0.0064000003f);
                }
            }
            if (((Hero *)D_001A4BE0)->u[0x25C4/4] == 0xA) {
                s32 frames_a = ((Hero *)D_001A4BE0)->i[0x1B8/4];
                if (frames_a < 0x1C) {
                    func_L01_00511178((s32)(D_001A4BE0 + 0xF0), (s32)(D_001A4BE0 + 0xF0), (f32) frames_a * 0.021200001f);
                }
            }
            if ((((Hero *)D_001A4BE0)->i[0x1B8/4] < 8) && (((Hero *)D_001A4BE0)->f[0x2838/4] > 0.2f)) {
                *(u128_t *)(scratch_a) = *(u128_t *)(&((Hero *)D_001A4BE0)->q[0x80/16]);
                func_L01_00511280((s32)scratch_a, (s32)scratch_a, 0.5f);
                func_L01_00511178((s32)scratch_b, (s32)scratch_a, 0.95f);
                if (func_003D3CB0((s32)scratch_a, (s32)scratch_b, 4, (s32) ((Hero *)D_001A4BE0)->ptr[0x25C0/4], 0) != 0) {
                    ((Hero *)D_001A4BE0)->h[0x4F4/2] = 1;
                }
            }
            }
        } else {
            func_L30_004C0028();
            if (((Hero *)D_001A4BE0)->u[0x25C4/4] == 0x12) {
                speed_cap = func_0038CED8((s32)(D_001A4BE0 + 0xF0));
                if (speed_cap > 0.07400001f) {
                    speed_cap = 0.07400001f;
                }
                func_0038CFB8((s32)(D_001A4BE0 + 0xF0), (s32)(D_001A4BE0 + 0xF0), speed_cap);
            }
        }
        {
        f32 ground_height = ((Hero *)D_001A4BE0)->f[0x338/4];
        f32 stored_height = ((Hero *)D_001A4BE0)->f[0x460/4];
        if (stored_height < ground_height) {
            f32 raised_height = stored_height + 0.120000005f;
            ((Hero *)D_001A4BE0)->f[0x460/4] = raised_height;
            if (ground_height < raised_height) {
                ((Hero *)D_001A4BE0)->f[0x460/4] = ground_height;
            }
        }
        }
        {
        f32 hero_z = ((Hero *)D_001A4BE0)->f[0x88/4];
        if (hero_z < ((Hero *)D_001A4BE0)->f[0x460/4]) {
            ((Hero *)D_001A4BE0)->f[0x460/4] = hero_z;
        }
        }
        if ((((Hero *)D_001A4BE0)->h[0x47C/2] < ((Hero *)D_001A4BE0)->i[0x1B8/4]) && (func_L01_005114B0((s32)(D_001A4BE0 + 0xF0)) < 0.001f) && ((((Hero *)D_001A4BE0)->b[0x46D] == 0) || (((Hero *)D_001A4BE0)->i[0x1B8/4] > ((Hero *)D_001A4BE0)->i[0x404/4])) && ((((Hero *)D_001A4BE0)->u[0x25C4/4] != 0xE) || (((Hero *)D_001A4BE0)->i[0x1B8/4] >= 0xF))) {
            f32 a428 = ((Hero *)D_001A4BE0)->f[0x428/4];
            ((Hero *)D_001A4BE0)->b[0x46E] = 1;
            if (a428 != 0.0f) {
                ((Hero *)D_001A4BE0)->f[0x4F0/4] = a428;
            }
        }
        if (((Hero *)D_001A4BE0)->b[0x25E4] == 0) {
            func_L01_004F2E68();
        }
        if (((Hero *)D_001A4BE0)->b[0x25E4] == 1) {
            func_L01_004F3BE0();
        }
        attack_state = ((Hero *)D_001A4BE0)->u[0x25C4/4];
        if ((attack_state == 0x10) || (attack_state == 0xD)) {
            if (D_001439F4[0] != 2) {
                func_L01_0044E468((s32)(D_001A4BE0 + 0x1B90), (((Hero *)D_001A4BE0)->i[0x1B8/4] < 0xB) ? 0 : 2);
            }
        }
        if (((Hero *)D_001A4BE0)->u[0x25C4/4] == 0x86) {
            func_L01_0044E468((s32)(D_001A4BE0 + 0x1B90), (((Hero *)D_001A4BE0)->i[0x1B8/4] < 0xC) ? 0 : 2);
        }
        if ((((Hero *)D_001A4BE0)->u[0x25C4/4] == 0x10) && (((Hero *)D_001A4BE0)->i[0x1B8/4] >= 8) && (((Hero *)D_001A4BE0)->f[0xC18/4] < 28.0f)) {
            func_L01_005110E8((s32)scratch_a, 0.8f, 0.0f, 0.3f, 1);
            swing_hit_count = func_003D4D00((s32)scratch_a, 0, 0.9f, (s32) ((Hero *)D_001A4BE0)->ptr[0x25C0/4], 0);
            if (swing_hit_count != 0) {
                func_0038CE20((s32)scratch_b, (s32)D_001A4BE0 + 0x110, 7.0f);
                for (swing_hit_index = 0; swing_hit_index < swing_hit_count; swing_hit_index++) {
                    if (func_003C4B50(((s32 *)D_L30_001ED080)[swing_hit_index]) != 0) {
                        func_L01_00446A70(((s32 *)D_L30_001ED080)[swing_hit_index], (s32) ((Hero *)D_001A4BE0)->ptr[0x25C0/4], 0x10000, (s32)D_001A4BE0 + 0x80, (s32)scratch_b, 1.0f);
                    }
                }
            }
        }
        if ((((Hero *)D_001A4BE0)->u[0x25C4/4] == 0x38) && (((Hero *)D_001A4BE0)->b[0x46E] == 0) && (((Hero *)D_001A4BE0)->f[0xF8/4] > 0.030000001f)) {
            func_L01_004E60E8();
        }
        func_L01_004F1638();
        func_L01_004E7780();
        }
        break;
    case 0x16:
    case 0xB1:
        {
        f32 brake_speed;
        f32 brake_step;
        brake_speed = func_L01_00511408((s32)(D_001A4BE0 + 0xF0));
        brake_step = 0.0016000001f;
        if ((((Hero *)D_001A4BE0)->h[0x36E/2] == 0) && (((Hero *)D_001A4BE0)->i[0x1B8/4] >= 9)) {
            brake_step = 0.004f;
        }
        brake_speed = brake_speed - brake_step;
        if (brake_speed < 0.0f) {
            brake_speed = 0.0f;
        }
        if (((Hero *)D_001A4BE0)->b[0x1479] != 0) {
            func_L01_004F52E0(3.7f, 0.0f, 0.35f);
        }
        func_L01_00511588((s32)D_001A4BE0 + 0xF0, (s32)D_001A4BE0 + 0xF0, brake_speed);
        func_L01_00510F08((s32)D_001A4BE0 + 0xF0, (s32)D_001A4BE0 + 0xF0, 0.004f);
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
        f32 pull_distance;
        f32 pull_accel_scale;
        s32 nearby_count;
        s32 nearby_index;
        void *nearby_moby;
        vec_sub_ab((V4 *)scratch_a, (V4 *)(D_001A4BE0 + 0x1B40), (V4 *)(D_001A4BE0 + 0x80));
        ((Hero *)D_001A4BE0)->f[0x1A0/4] = func_0038D160(scratch_a[0], scratch_a[1]);
        if (D_L30_001D673C != 0) {
            pull_distance = func_0038CEA8((s32)scratch_a);
        } else {
            pull_distance = func_0038CED8((s32)scratch_a);
        }
        if (pull_distance > 0.3f) {
            if (D_L30_001D673C != 0) {
                Hero *gravity_hero = (Hero *)D_001A4BE0;
                gravity_hero->f[0x2838/4] = 1.0f;
                *(u128_t *)(&gravity_hero->q[0x190/16]) = *(u128_t *)(&gravity_hero->q[0x1B60/16]);
                gravity_hero->f[0x1B0/4] = pull_distance;
                if (pull_distance < D_L30_001DBC94[2]) {
                    gravity_hero->f[0x1B0/4] = D_L30_001DBC94[1] * 0.020000001f;
                } else {
                    gravity_hero->f[0x1B0/4] = D_L30_001DBC94[5] * 0.020000001f;
                }
            } else {
                Hero *flat_hero = (Hero *)D_001A4BE0;
                flat_hero->f[0x2838/4] = 1.0f;
                flat_hero->f[0x1A0/4] = func_0038D160(scratch_a[0], scratch_a[1]);
                flat_hero->f[0x1B0/4] = pull_distance;
                if (pull_distance < D_L30_001DBC94[2]) {
                    flat_hero->f[0x1B0/4] = D_L30_001DBC94[1] * 0.020000001f;
                } else {
                    flat_hero->f[0x1B0/4] = D_L30_001DBC94[5] * 0.020000001f;
                }
            }
            if (((Hero *)D_001A4BE0)->b[0x25E4] == 1) {
                ((Hero *)D_001A4BE0)->f[0x1B0/4] = 0.018000001f;
            }
        } else {
            if (D_L30_001D673C != 0) {
                ((Hero *)D_001A4BE0)->f[0x2838/4] = 1.0f;
                *(u128_t *)(&((Hero *)D_001A4BE0)->q[0x190/16]) = *(u128_t *)(&((Hero *)D_001A4BE0)->q[0x1B60/16]);
                ((Hero *)D_001A4BE0)->f[0x1B0/4] = 0.0f;
            } else {
                ((Hero *)D_001A4BE0)->f[0x2838/4] = 1.0f;
                ((Hero *)D_001A4BE0)->f[0x1A0/4] = ((Hero *)D_001A4BE0)->f[0x1B4C/4];
                ((Hero *)D_001A4BE0)->f[0x1B0/4] = 0.0f;
            }
        }
        pull_accel_scale = 1.0f;
        if (((Hero *)D_001A4BE0)->b[0x25E4] == 3) {
            func_L01_004EEDD0(0, 0.0432f, 0.43200004f, 0.16406097f);
        } else if (((Hero *)D_001A4BE0)->b[0x25E4] == 1) {
            func_L01_004EEDD0(0, 0.0432f, 0.43200004f, 0.15707964f);
        } else if (((Hero *)D_001A4BE0)->b[0x25E4] == 0) {
            func_L01_004EEDD0(0, 0.0432f, 0.43200004f, 0.15707964f);
        }
        if (((Hero *)D_001A4BE0)->b[0x25E4] == 0) {
            func_L01_004F2E68();
        }
        func_L01_004EF128(pull_accel_scale * 0.014800001f, 0.012f);
        if (D_L30_001D673C != 0) {
            func_L01_004EF238((s32)(D_001A4BE0 + 0x190));
        } else {
            func_L01_004EF178(99999.0f);
        }
        if (((Hero *)D_001A4BE0)->b[0x25E4] == 0) {
            func_L30_004BD6C0(0);
        }
        if (((Hero *)D_001A4BE0)->h[0x36E/2] != 0) {
            func_L01_00510F08((s32)D_001A4BE0 + 0xF0, (s32)D_001A4BE0 + 0x110, 0.010000001f);
            func_L01_004EF268();
        } else {
            func_L01_00510F08((s32)D_001A4BE0 + 0xF0, (s32)D_001A4BE0 + 0xF0, 0.0216f);
        }
        *(u128_t *)scratch_b = *(u128_t *)(&((Hero *)D_001A4BE0)->q[0xE0/16]);
        nearby_count = func_003D4D00((s32)scratch_b, 0, ((Hero *)D_001A4BE0)->f[0x284/4] + 0.2f, (s32) ((Hero *)D_001A4BE0)->ptr[0x25C0/4], 0);
        for (nearby_index = 0; nearby_index < nearby_count; nearby_index++) {
            nearby_moby = ((void **)D_L30_001ED080)[nearby_index];
            if ((nearby_moby != 0) && (*(s16 *)((u8 *)nearby_moby + 0xAA) == 0xCB)) {
                func_L01_00446A70((s32)nearby_moby, (s32) ((Hero *)D_001A4BE0)->ptr[0x25C0/4], 0x10000, (s32)D_001A4BE0 + 0xE0, (s32)D_L30_001D66B0, 100.0f);
            }
        }
        }
        break;
    case 0x67:
        vec_sub_ab((V4 *)scratch_a, (V4 *)(D_001A4BE0 + 0x1B40), (V4 *)(D_001A4BE0 + 0x80));
        if (func_0038CE68((s32)scratch_a, (s32)(D_001A4BE0 + 0x160)) < 0.0f) {
            qzero((V4 *)(D_001A4BE0 + 0x160));
        }
        qzero((V4 *)(D_001A4BE0 + 0xF0));
        func_L01_004F4730(0.0108f);
        func_L30_004BD6C0(0);
        if (((Hero *)D_001A4BE0)->h[0x36E/2] != 0) {
            func_L01_00510F08((s32)D_001A4BE0 + 0xF0, (s32)D_001A4BE0 + 0x110, 0.010000001f);
            func_L01_004EF268();
        } else {
            func_L01_00510F08((s32)D_001A4BE0 + 0xF0, (s32)D_001A4BE0 + 0xF0, 0.0216f);
        }
        break;
    case 0x68:
        qzero((V4 *)(D_001A4BE0 + 0xF0));
        ((Hero *)D_001A4BE0)->i[0x1B4/4] = 0;
        func_L01_004EF178(99999.0f);
        if (((Hero *)D_001A4BE0)->b[0x25E4] == 0) {
            func_L30_004BD6C0(0);
        }
        if (((Hero *)D_001A4BE0)->h[0x36E/2] != 0) {
            func_L01_00510F08((s32)D_001A4BE0 + 0xF0, (s32)D_001A4BE0 + 0x110, 0.010000001f);
            func_L01_004EF268();
        } else {
            func_L01_00510F08((s32)D_001A4BE0 + 0xF0, (s32)D_001A4BE0 + 0xF0, 0.0216f);
        }
        break;
    case 0x6A:
        qzero((V4 *)D_001A4CD0);
        if (((Hero *)(D_001A4CD0 - 0xF0))->f[0x354/4] - ((Hero *)(D_001A4CD0 - 0xF0))->f[0x88/4] > (f32)((Hero *)(D_001A4CD0 - 0xF0))->i[0x1B70/4] * 0.5f) {
            func_L01_00511320((s32)D_001A4CD0, (s32)D_001A4CD0);
            func_L01_00510F08((s32)D_001A4CD0, (s32)D_001A4CD0, 0.0050000004f);
        } else {
            func_L01_00511320((s32)D_001A4CD0, (s32)D_001A4CD0);
            func_L01_00510F08((s32)D_001A4CD0, (s32)D_001A4CD0, 0.020000001f);
        }
        break;
    case 0x7D:
        qzero((V4 *)D_001A4CD0);
        func_L01_00511320((s32)D_001A4CD0, (s32)D_001A4CD0);
        func_L01_00510F08((s32)D_001A4CD0, (s32)D_001A4CD0, 0.020000001f);
        break;
    case 0x7E:
        func_L01_004F5540();
        qzero((V4 *)D_001A4CD0);
        func_L01_00511320((s32)D_001A4CD0, (s32)D_001A4CD0);
        func_L01_00510F08((s32)D_001A4CD0, (s32)D_001A4CD0, 0.020000001f);
        break;
    case 0x7F:
        qzero((V4 *)D_001A4CD0);
        ((f32 *)D_001A4CD0)[2] = -0.007f;
        break;
    case 0x3F:
    case 0x43:
        func_L01_004F52E0(3.7f, 0.0f, 0.35f);
        func_L30_004BCB20(1.0f, 0);
        ((Hero *)D_001A4BE0)->f[0x1B0/4] = 0.0f;
        func_L01_004EF128(0.0f, 0.00504f);
        qzero((V4 *)(D_001A4BE0 + 0xF0));
        func_L30_004BD6C0(0);
        if (((Hero *)D_001A4BE0)->h[0x36E/2] != 0) {
            func_L01_00510F08((s32)D_001A4BE0 + 0xF0, (s32)D_001A4BE0 + 0x130, 0.010000001f);
            func_L01_004EF268();
        } else {
            func_L01_00510F08((s32)D_001A4BE0 + 0xF0, (s32)D_001A4BE0 + 0xF0, 0.0216f);
        }
        break;
    case 0x4D:
        {
        Rec2C *combo_info;
        s32 combo_target;
        f32 combo_distance;
        s32 hand_point;
        f32 lunge_speed;
        combo_target = ((Hero *)D_001A4BE0)->i[0xBC4/4];
        combo_info = &D_L30_002F4C70[((Hero *)D_001A4BE0)->h[0xBDC/2]];
        ((Hero *)D_001A4BE0)->f[0x1B0/4] = 0.0f;
        lunge_speed = 0.09f;
        if (combo_target != 0) {
            combo_distance = func_0038CF38((s32)D_001A4BE0 + 0x80, combo_target + 0x10);
            if (combo_distance > 1.1f) {
                lunge_speed = 0.15f;
            }
            if (combo_distance > 0.7f) {
                lunge_speed = 0.11400001f;
            }
        }
        if (combo_info->w[1] == 0) {
            if (((Hero *)D_001A4BE0)->f[0xC18/4] < 7.5f) {
                ((Hero *)D_001A4BE0)->f[0x1B0/4] = lunge_speed;
            }
        } else if (combo_info->w[1] == 1) {
            if (((Hero *)D_001A4BE0)->f[0xC18/4] < 7.5f) {
                ((Hero *)D_001A4BE0)->f[0x1B0/4] = lunge_speed;
            }
        }
        if ((((Hero *)D_001A4BE0)->i[0xC0C/4] == 0) && ((f32)combo_info->w[7] <= ((Hero *)D_001A4BE0)->f[0xC18/4]) && (((Hero *)D_001A4BE0)->f[0xC18/4] <= (f32)combo_info->w[8])) {
            hand_point = 2;
            if (combo_info->w[1] == 1) {
                hand_point = 0;
            }
            func_003C2F58((s32)((Hero *)D_001A4BE0)->ptr[0x25C0/4], hand_point, (s32)scratch_b);
            func_003C2F58((s32)((Hero *)D_001A4BE0)->ptr[0x25C0/4], hand_point | 1, (s32)scratch_c);
            vec_add_ab((V4 *)scratch_a, (V4 *)scratch_b, (V4 *)scratch_c);
            func_0038CE20((s32)scratch_a, (s32)scratch_a, 0.5f);
            func_L01_00446780((s32)((Hero *)D_001A4BE0)->ptr[0x25C0/4], 0.25f, (s32)scratch_a, 0x10000, 1.0f, 1.0f, 0, 1, 0);
        }
        func_003C4138((s32)D_001A4BE0 + 0xC00, 1.0f, 0.2f);
        if ((((Hero *)D_001A4BE0)->i[0xBC8/4] != 0) || (((Hero *)D_001A4BE0)->i[0xBC4/4] != 0)) {
            ((Hero *)D_001A4BE0)->f[0x1A0/4] = ((Hero *)D_001A4BE0)->f[0xBCC/4];
            func_L01_004EEDD0(0, 0.072000004f, 0.28800002f, 0.3385939f);
        } else {
            func_L01_004F2880(3.0f, 0.7853982f, 0.7853982f);
        }
        func_L01_004EF128(0.014800001f, 0.0112000005f);
        if (((Hero *)D_001A4BE0)->i[0xBC8/4] != 0) {
            if (((Hero *)D_001A4BE0)->b[0x25F4] == 2) {
                func_L01_004EF238((s32)D_001A4BE0 + 0xBA0);
            } else {
                func_L01_004EF178(((Hero *)D_001A4BE0)->f[0xBCC/4]);
            }
        } else {
            func_L01_004EF178(99999.0f);
        }
        if (((Hero *)D_001A4BE0)->h[0x36E/2] != 0) {
            ((Hero *)D_001A4BE0)->f[0xF8/4] = ((Hero *)D_001A4BE0)->f[0x118/4] - 0.010000001f;
            func_L01_004EF268();
        } else {
            ((Hero *)D_001A4BE0)->f[0xF8/4] = ((Hero *)D_001A4BE0)->f[0xF8/4] - 0.0216f;
        }
        func_L01_004F52E0(0.7f, 0.0f, 0.3f);
        }
        break;
    case 0x4B:
        func_L30_004BCB20(0.040000003f, 0);
        func_L01_004EEDD0(0, 0.057600003f, 0.28800002f, 0.19896755f);
        func_L01_004EF128(0.006f, 0.0028000001f);
        func_L01_004EF178(99999.0f);
        func_L01_00511320((s32)(D_001A4BE0 + 0xF0), (s32)(D_001A4BE0 + 0xF0));
        func_L01_00510F08((s32)(D_001A4BE0 + 0xF0), (s32)(D_001A4BE0 + 0xF0), 0.028800003f);
        break;
    case 0x4E:
        ((Hero *)D_001A4BE0)->f[0x1A0/4] = ((Hero *)D_001A4BE0)->f[0x34C/4];
        ((Hero *)D_001A4BE0)->f[0x1B0/4] = 0.11000001f;
        func_L01_004F1220(0.010000001f);
        func_L01_00510F08((s32)D_001A4BE0 + 0xF0, (s32)D_001A4BE0 + 0x130, 0.0072000003f);
        break;
    case 0x4F:
        qzero((V4 *)(D_001A4BE0 + 0xF0));
        func_L01_00510F08((s32)(D_001A4BE0 + 0xF0), (s32)(D_001A4BE0 + 0xF0), 0.0048f);
        break;
    case 0x41:
        func_L30_004BCB20(0.06600001f, 0);
        if (((Hero *)D_001A4BE0)->h[0x1E0/2] == 0) {
            func_L30_004C0028();
        }
        func_L01_00510F08((s32)D_001A4BE0 + 0xF0, (s32)D_001A4BE0 + 0xF0, 0.0048f);
        if (((Hero *)D_001A4BE0)->f[0xF8/4] < -0.20000002f) {
            ((Hero *)D_001A4BE0)->f[0xF8/4] = -0.20000002f;
        }
        break;
    case 0x44:
        if (((Hero *)D_001A4BE0)->f[0xF8/4] > 0.0f) {
            func_L01_004E5290(0.0f, 0.25132743f, 0.0f);
        }
        func_L01_00510F08((s32)D_001A4BE0 + 0xF0, (s32)D_001A4BE0 + 0xF0, 0.008f);
        break;
    case 0x40:
    case 0x4C:
        {
        f32 turn_gain;
        f32 turn_rate_cap;
        f32 air_stick_angle;
        f32 reverse_speed_cap;
        func_L30_004BCB20(0.06600001f, 0);
        turn_rate_cap = 0.19896755f;
        turn_gain = 0.04752f;
        if (((Hero *)D_001A4BE0)->b[0x3EF] != 0) {
            turn_rate_cap = 0.23387413f;
            turn_gain = 0.053280003f;
        }
        func_L01_004EEDD0(0, turn_gain, 0.21600002f, turn_rate_cap);
        func_L01_004EF128(0.014800001f, 0.012f);
        if (((Hero *)D_001A4BE0)->f[0x174/4] < 0.014f) {
            ((Hero *)D_001A4BE0)->b[0x3EC] = 1;
            if ((fabs_asm(((Hero *)D_001A4BE0)->f[0x1A8/4]) > 1.7453293f) && (((Hero *)D_001A4BE0)->f[0x2838/4] > 0.8f)) {
                ((Hero *)D_001A4BE0)->b[0x3EF] = 1;
            }
        }
        air_stick_angle = func_L01_00460818(0, 0);
        if (func_0038DBA0(air_stick_angle, func_L01_00460818(2, 0)) > 2.6179938f) {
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
                reverse_speed_cap = 0.06600001f - fabs_asm(((Hero *)D_001A4BE0)->f[0x1A8/4]) * 0.080000006f / 3.1415927f;
                if (reverse_speed_cap < 0.0f) {
                    reverse_speed_cap = 0.0f;
                }
                if (reverse_speed_cap < ((Hero *)D_001A4BE0)->f[0x1B0/4]) {
                    ((Hero *)D_001A4BE0)->f[0x1B0/4] = reverse_speed_cap;
                }
            }
        }
        if (((Hero *)D_001A4BE0)->b[0x3EC] != 0) {
            func_L01_004EF178(((Hero *)D_001A4BE0)->f[0x1A0/4]);
        } else {
            func_L01_004EF178(99999.0f);
        }
        func_L30_004BD6C0(0);
        if (((Hero *)D_001A4BE0)->h[0x36E/2] != 0) {
            func_L01_00510F08((s32)D_001A4BE0 + 0xF0, (s32)D_001A4BE0 + 0x130, 0.010000001f);
            func_L01_004EF268();
        } else {
            func_L01_00510F08((s32)D_001A4BE0 + 0xF0, (s32)D_001A4BE0 + 0xF0, 0.0216f);
        }
        }
        break;
    case 0x42:
        {
        f32 slowed_speed;
        slowed_speed = func_0038CED8((s32)(D_001A4BE0 + 0xF0));
        if (((Hero *)D_001A4BE0)->h[0x36E/2] != 0) {
            slowed_speed *= 0.94f;
        } else {
            slowed_speed *= 0.76f;
        }
        func_L01_0040E728((s32)(D_001A4BE0 + 0xF0), (s32)(D_001A4BE0 + 0xF0), slowed_speed);
        ((Hero *)D_001A4BE0)->i[0xF8/4] = 0;
        if (((Hero *)D_001A4BE0)->h[0x36E/2] != 0) {
            func_L01_00510F08((s32)(D_001A4BE0 + 0xF0), (s32)(D_001A4BE0 + 0xF0) + 0x30, 0.0088f);
        } else {
            func_L01_00510F08((s32)(D_001A4BE0 + 0xF0), (s32)(D_001A4BE0 + 0xF0), 0.004f);
        }
        }
        break;
    case 0x49:
    case 0x4A:
        {
        ((Hero *)D_001A4BE0)->f[0xC00/4] = 1.3f;
        vec_sub_ba((V4 *)(D_001A4BE0 + 0x190), (V4 *)(D_001A4BE0 + 0x510), (V4 *)(D_001A4BE0 + 0x500));
        ((Hero *)D_001A4BE0)->f[0x1A0/4] = func_0038D160(((Hero *)D_001A4BE0)->f[0x190/4], ((Hero *)D_001A4BE0)->f[0x194/4]);
        func_L01_004EEDD0(0, 0.028800001f, 0.28800002f, 0.09424779f);
        vec_sub_ab((V4 *)(&scratch_block[8]), (V4 *)(D_001A4BE0 + 0x510), (V4 *)(D_001A4BE0 + 0x500));
        qzero((V4 *)(D_001A4BE0 + 0xF0));
        if (((Hero *)D_001A4BE0)->u[0x25C4/4] == 0x49) {
            func_0038CE90((s32)scratch_block, (s32)D_001A4BE0 + 0x2E0, (s32)(&scratch_block[8]));
        } else {
            func_0038CE90((s32)scratch_block, (s32)(&scratch_block[8]), (s32)D_001A4BE0 + 0x2E0);
        }
        func_0038CF68((s32)scratch_block, (s32)scratch_block, 0.2f);
        vec_add_ba((V4 *)(&scratch_block[4]), (V4 *)(D_001A4BE0 + 0x80), (V4 *)scratch_block);
        if (func_L01_004E8318((s32)D_001A4BE0 + 0x80, (s32)D_001A4BE0 + 0x90, 0) == 0) {
            break;
        }
        if (func_L01_004E8318((s32)(&scratch_block[4]), (s32)D_001A4BE0 + 0x90, (s32)scratch_a) != 0) {
            vec_sub_ba((V4 *)(D_001A4BE0 + 0xF0), (V4 *)scratch_a, (V4 *)(D_001A4BE0 + 0x80));
            func_0038CF68((s32)D_001A4BE0 + 0xF0, (s32)D_001A4BE0 + 0xF0, D_L30_002EE300[(s32)((Hero *)D_001A4BE0)->f[0xC18/4]] * 0.5f);
        }
        }
        break;
    /* States 0x9A-0xAE belong to the vidcomic levels; several hold him facing along one axis
       (yaw 0 or pi). */
    case 0x9D:
        qzero((V4 *)(D_001A4BE0 + 0xF0));
        func_L30_004BD6C0(0);
        if (((Hero *)D_001A4BE0)->h[0x36E/2] != 0) {
            func_L01_00510F08((s32)D_001A4BE0 + 0xF0, (s32)D_001A4BE0 + 0x130, 0.010000001f);
            func_L01_004EF268();
        } else {
            func_L01_00510F08((s32)D_001A4BE0 + 0xF0, (s32)D_001A4BE0 + 0xF0, 0.0216f);
        }
        func_L30_004E5598();
        func_L30_004E5158();
        func_L01_004F52E0(2.0f, 0.0f, 1.4f);
        break;
    case 0x9A:
    case 0x9F:
    case 0xA0:
    case 0xA3:
    case 0xAE:
        if (func_0038DBA0(((Hero *)D_001A4BE0)->f[0x98/4], 0.0f) < 1.5707964f) {
            ((Hero *)D_001A4BE0)->f[0x1A0/4] = 0.0f;
        } else {
            ((Hero *)D_001A4BE0)->f[0x1A0/4] = 3.1415927f;
        }
        func_L01_004EEDD0(0, 0.08208001f, 0.38880002f, 0.47822025f);
        func_L01_004F52E0(3.7f, 0.0f, 0.35f);
        func_L30_004BCB20(1.0f, 0);
        ((Hero *)D_001A4BE0)->f[0x1B0/4] = 0.0f;
        func_L01_004EF128(0.0f, 0.00504f);
        qzero((V4 *)(D_001A4BE0 + 0xF0));
        func_L30_004BD6C0(0);
        if (((Hero *)D_001A4BE0)->h[0x36E/2] != 0) {
            func_L01_00510F08((s32)D_001A4BE0 + 0xF0, (s32)D_001A4BE0 + 0x130, 0.010000001f);
            func_L01_004EF268();
        } else {
            func_L01_00510F08((s32)D_001A4BE0 + 0xF0, (s32)D_001A4BE0 + 0xF0, 0.0216f);
        }
        break;
    case 0xAB:
        {
        f32 climb_speed;
        f32 climb_stick;
        s32 climb_dir;
        func_003C4138((s32)(D_001A4BE0 + 0x80), *(f32 *)((u8 *)((Hero *)D_001A4BE0)->ptr[0x1B30/4] + 0x10), 0.22000001f);
        climb_stick = ((Hero *)D_001A4BE0)->f[0x2264/4];
        qzero((V4 *)(D_001A4BE0 + 0xF0));
        climb_speed = D_L30_001DBC4C * 0.020000001f;
        climb_dir = 0;
        if (fabs_asm(climb_stick) > 0.3f) {
            if (climb_stick > 0.0f) {
                s32 *path_points;
                s32 iAB;
                ((Hero *)D_001A4BE0)->f[0xF8/4] = climb_speed;
                path_points = (s32 *)((Hero *)D_001A4BE0)->ptr[0x1B30/4];
                climb_dir = 1;
                iAB = (path_points[0] - 1) * 16;
                if (*(f32 *)((u8 *)path_points + iAB + 0x18) - 0.1f < ((Hero *)D_001A4BE0)->f[0x88/4]) {
                    ((Hero *)D_001A4BE0)->f[0xF8/4] = 0.0f;
                }
            } else {
                climb_dir = -1;
                ((Hero *)D_001A4BE0)->f[0xF8/4] = -climb_speed * 2.0f;
            }
        }
        if (climb_dir == 0) {
            u8 climb_sequence = *(u8 *)((u8 *)((Hero *)D_001A4BE0)->ptr[0x25C0/4] + 0x43);
            if ((climb_sequence != 0x36) && (climb_sequence != 0x3D)) {
                func_L01_0050FB40(0x36, 0, 7.0f);
            }
            if (((Hero *)D_001A4BE0)->i[0xC08/4] & 2) {
                if (*(u8 *)((u8 *)((Hero *)D_001A4BE0)->ptr[0x25C0/4] + 0x43) == 0x36) {
                    if (func_00382498(0, 100) > 0x46) {
                        func_L01_0050FB40(0x3D, 0, 9.0f);
                    }
                } else {
                    if (func_00382498(0, 100) > 0x46) {
                        func_L01_0050FB40(0x36, 0, 9.0f);
                    }
                }
            }
        } else if (climb_dir == 1) {
            if (*(u8 *)((u8 *)((Hero *)D_001A4BE0)->ptr[0x25C0/4] + 0x43) != 0x37) {
                func_L01_0050FB40(0x37, 7, 4.0f);
            }
        } else if (climb_dir == -1) {
            if (*(u8 *)((u8 *)((Hero *)D_001A4BE0)->ptr[0x25C0/4] + 0x43) != 0x37) {
                func_L01_0050FB40(0x39, 7, 4.0f);
            }
        }
        }
        break;
    case 0xAD:
        {
        s32 ad_next_point;
        f32 path_length;
        f32 path_neg_length;
        func_L30_004E5F28((s32)scratch_a);
        func_L01_00476B98(((Hero *)D_001A4BE0)->i[0x690/4], (s32)scratch_a, (s32)(D_001A4BE0 + 0x670), (s32)(D_001A4BE0 + 0x694), (s32)(D_001A4BE0 + 0x698), 999.0f, ((Hero *)D_001A4BE0)->i[0x6AC/4], 8.0f, 2.5f);
        if (((Hero *)D_001A4BE0)->i[0x6A0/4] != 0) {
            ((Hero *)D_001A4BE0)->i[0x6A0/4]++;
            *(u128_t *)(D_001A4BE0 + 0xF0) = *(u128_t *)(D_001A4BE0 + 0x120);
            ((Hero *)D_001A4BE0)->f[0xF8/4] = ((Hero *)D_001A4BE0)->f[0xF8/4] - 0.0088f;
            break;
        }
        func_L01_00476498(((Hero *)D_001A4BE0)->i[0x690/4], (s32)scratch_b, (s32)(D_001A4BE0 + 0x694), (s32)(D_001A4BE0 + 0x698), ((Hero *)D_001A4BE0)->f[0x6A4/4], ((Hero *)D_001A4BE0)->i[0x6AC/4]);
        ad_next_point = func_L01_00476440(((Hero *)D_001A4BE0)->i[0x690/4], ((Hero *)D_001A4BE0)->i[0x694/4], 1, ((Hero *)D_001A4BE0)->i[0x6AC/4]);
        vec_sub_ba((V4 *)scratch_c, (V4 *)((u8 *)((Hero *)D_001A4BE0)->i[0x690/4] + ad_next_point * 16 + 0x10), (V4 *)scratch_b);
        if (func_0038CEA8((s32)scratch_c) < 0.001f) {
            if (((Hero *)D_001A4BE0)->i[0x694/4] == ad_next_point) {
                ((Hero *)D_001A4BE0)->i[0x6A0/4] = 1;
                break;
            }
        } else {
            ((Hero *)D_001A4BE0)->f[0x6B0/4] = func_0038D160(scratch_c[0], scratch_c[1]);
            ((Hero *)D_001A4BE0)->f[0x6B4/4] = func_0038D160(func_0038CED8((s32)scratch_c), scratch_c[2]);
        }
        ((Hero *)D_001A4BE0)->f[0x1A0/4] = ((Hero *)D_001A4BE0)->f[0x6B0/4];
        func_L01_004EEDD0(0, 0.053280003f, 0.28800002f, 0.19896755f);
        func_003C4138((s32)(D_001A4BE0 + 0x6A4), 0.36f, 0.0036000002f);
        vec_sub_ab((V4 *)(D_001A4BE0 + 0xF0), (V4 *)scratch_b, (V4 *)(D_001A4BE0 + 0x670));
        vec_sub_ba((V4 *)scratch_c, (V4 *)(D_001A4BE0 + 0x670), (V4 *)scratch_a);
        path_neg_length = -func_0038CEA8((s32)scratch_c);
        func_L01_004482A0((s32)&path_neg_length, (s32)(D_001A4BE0 + 0x6B8), 0.0f, 0.08208001f, 0.28800002f, 0.40000004f);
        path_length = func_0038CEA8((s32)scratch_c);
        if (path_length < ((Hero *)D_001A4BE0)->f[0x6B8/4]) {
            ((Hero *)D_001A4BE0)->f[0x6B8/4] = path_length;
        }
        if (((Hero *)D_001A4BE0)->f[0x6B8/4] < path_length) {
            func_0038CF68((s32)scratch_c, (s32)scratch_c, ((Hero *)D_001A4BE0)->f[0x6B8/4]);
        }
        vec_add_ab((V4 *)(D_001A4BE0 + 0x80), (V4 *)(D_001A4BE0 + 0x80), (V4 *)scratch_c);
        }
        break;
    case 0xA8:
    case 0xA9:
        ((Hero *)D_001A4BE0)->h[0x1B2A/2] = 2;
        vec_sub_ba((V4 *)(D_001A4BE0 + 0x190), (V4 *)(D_001A4BE0 + 0x510), (V4 *)(D_001A4BE0 + 0x500));
        ((Hero *)D_001A4BE0)->f[0x1A0/4] = func_0038D160(((Hero *)D_001A4BE0)->f[0x190/4], ((Hero *)D_001A4BE0)->f[0x194/4]);
        func_L01_004EEDD0(0, 0.057600003f, 0.28800002f, 0.12566371f);
        if (((Hero *)D_001A4BE0)->b[0x25F4] != 2) {
            func_L01_00448690((s32)(D_001A4BE0 + 0x94), 0, 0.0f, 0.09424779f);
        }
        vec_sub_ab((V4 *)(D_001A4BE0 + 0xF0), (V4 *)(D_001A4BE0 + 0x500), (V4 *)(D_001A4BE0 + 0x80));
        func_003C4BB0((s32)(D_001A4BE0 + 0xF0), 0.080000006f);
        func_003C4138((s32)(D_001A4BE0 + 0x530), ((Hero *)D_001A4BE0)->f[0x88/4], 0.060000002f);
        break;
    case 0x9C:
    case 0xA1:
        {
        f32 wall_distance;
        f32 max_fall_speed;
        func_L30_004BCB20(0.18f, 0);
        if (((Hero *)D_001A4BE0)->h[0x1E0/2] == 0) {
            func_L30_004BCB20(0.18f, 0);
            func_L01_004F1220(0.028f);
        }
        if (((Hero *)D_001A4BE0)->h[0x1B3E/2] != 0) {
            func_L01_00510F08((s32)D_001A4BE0 + 0xF0, (s32)D_001A4BE0 + 0xF0, 0.0044f);
        } else {
            func_L01_00510F08((s32)D_001A4BE0 + 0xF0, (s32)D_001A4BE0 + 0xF0, 0.0228f);
        }
        if ((((Hero *)D_001A4BE0)->f[0x33C/4] > 0.4f) || (((Hero *)D_001A4BE0)->f[0xF8/4] > 0.0f)) {
            if ((*(u8 *)((u8 *)((Hero *)D_001A4BE0)->ptr[0x25C0/4] + 0x43) != 0x3A) || ((((Hero *)D_001A4BE0)->i[0xC0C/4] == 0) && (((Hero *)D_001A4BE0)->f[0xC18/4] > 27.0f))) {
                if (func_L01_004606E8(0x80, 7, 0, 0) != 0) {
                    func_L30_004E6E50();
                }
            }
        }
        if (*(u8 *)((u8 *)((Hero *)D_001A4BE0)->ptr[0x25C0/4] + 0x43) != 0x3A) {
            if ((func_L01_004E63F0(2.5f, 2.0f, &wall_distance) != 0) && (func_L01_004E63F0(0.5f, 2.0f, &wall_distance) != 0) && (wall_distance < 0.1f) && (((Hero *)D_001A4BE0)->b[0x2A7] != 0) && (((Hero *)D_001A4BE0)->f[0x2838/4] > 0.8f)) {
                ((Hero *)D_001A4BE0)->h[0x1B3E/2] = 1;
            } else {
                ((Hero *)D_001A4BE0)->h[0x1B3E/2] = 0;
            }
            if (((Hero *)D_001A4BE0)->h[0x1B3E/2] != 0) {
                if (*(u8 *)((u8 *)((Hero *)D_001A4BE0)->ptr[0x25C0/4] + 0x43) != 0x2A) {
                    func_L01_0050FB40(0x2A, 0, 6.0f);
                }
            } else {
                if (*(u8 *)((u8 *)((Hero *)D_001A4BE0)->ptr[0x25C0/4] + 0x43) != 0x2D) {
                    func_L01_0050FB40(0x2D, 0, 7.0f);
                }
            }
        }
        max_fall_speed = -0.6f;
        if (((Hero *)D_001A4BE0)->h[0x1B3E/2] != 0) {
            max_fall_speed = -0.20000002f;
        }
        if (((Hero *)D_001A4BE0)->f[0xF8/4] < max_fall_speed) {
            ((Hero *)D_001A4BE0)->f[0xF8/4] = max_fall_speed;
        }
        }
        break;
    case 0x9B:
        func_L30_004BCB20(0.18f, 0);
        func_L01_004EEDD0(0, 0.08208001f, 0.38880002f, 0.47822025f);
        func_L01_004EF128(0.040000003f, 0.040000003f);
        func_L01_004EF178(((Hero *)D_001A4BE0)->f[0x1A0/4]);
        if (((Hero *)D_001A4BE0)->h[0x36E/2] != 0) {
            func_L01_00510F08((s32)D_001A4BE0 + 0xF0, (s32)D_001A4BE0 + 0x130, 0.010000001f);
            func_L01_004EF268();
        } else {
            func_L01_00510F08((s32)D_001A4BE0 + 0xF0, (s32)D_001A4BE0 + 0xF0, 0.0216f);
        }
        break;
    case 0xA6:
        {
        f32 charge_decel;
        ((Hero *)D_001A4BE0)->f[0x1B0/4] = 0.54f;
        ((Hero *)D_001A4BE0)->h[0x1B20/2] = 0;
        func_L01_005110E8((s32)scratch_b, 2.7f, 0.0f, 0.5f, 1);
        func_L01_005110E8((s32)scratch_a, 2.7f, 0.0f, 2.2f, 1);
        if (func_003D3CB0((s32)scratch_b, (s32)scratch_a, 2, 0, 0) != 0) {
            ((Hero *)D_001A4BE0)->h[0x1B20/2] = 1;
        }
        charge_decel = 0.028f;
        if (((Hero *)D_001A4BE0)->i[0x1B8/4] >= 5) {
            func_L01_005110E8((s32)scratch_a, 2.7f, 0.0f, 0.5f, 1);
            func_L01_005110E8((s32)scratch_b, 2.7f, 0.0f, -1.0f, 1);
            if (func_003D3CB0((s32)scratch_a, (s32)scratch_b, 2, 0, 0) == 0) {
                ((Hero *)D_001A4BE0)->f[0x1B0/4] = 0.0f;
                charge_decel = 0.068f;
            }
        }
        if (func_L01_004F52E0(1.5f, 0.0f, 1.0f) != 0) {
            ((Hero *)D_001A4BE0)->h[0x1B22/2] = 1;
        }
        if ((((Hero *)D_001A4BE0)->i[0x1B8/4] >= 7) && (((Hero *)D_001A4BE0)->b[0x2A7] != 0) && (((Hero *)D_001A4BE0)->f[0x170/4] < 0.010000001f)) {
            ((Hero *)D_001A4BE0)->h[0x1B22/2] = 1;
        }
        if ((((Hero *)D_001A4BE0)->h[0x1B20/2] == 0) && (((Hero *)D_001A4BE0)->i[0x1B8/4] >= 7)) {
            ((Hero *)D_001A4BE0)->f[0x1B0/4] = 0.0f;
        }
        func_L01_004EF128(0.22800002f, charge_decel);
        func_L01_004EF178(((Hero *)D_001A4BE0)->f[0x98/4]);
        if (((Hero *)D_001A4BE0)->h[0x36E/2] != 0) {
            func_L01_00510F08((s32)D_001A4BE0 + 0xF0, (s32)D_001A4BE0 + 0x130, 0.010000001f);
            func_L01_004EF268();
        } else {
            func_L01_00510F08((s32)D_001A4BE0 + 0xF0, (s32)D_001A4BE0 + 0xF0, 0.0216f);
        }
        }
        break;
    case 0x9E:
        {
        f32 skid_speed;
        f32 skid_step;
        skid_speed = func_L01_00511408((s32)(D_001A4BE0 + 0xF0));
        skid_step = 0.002f;
        if ((((Hero *)D_001A4BE0)->h[0x36E/2] == 0) && (((Hero *)D_001A4BE0)->i[0x1B8/4] >= 9)) {
            skid_step = 0.004f;
        }
        skid_speed -= skid_step;
        if (skid_speed < 0.0f) {
            skid_speed = 0.0f;
        }
        func_L01_00511588((s32)(D_001A4BE0 + 0xF0), (s32)(D_001A4BE0 + 0xF0), skid_speed);
        if (((Hero *)D_001A4BE0)->h[0x36E/2] != 0) {
            func_L01_00510F08((s32)D_001A4BE0 + 0xF0, (s32)D_001A4BE0 + 0x130, 0.016f);
            func_L01_004EF268();
        } else {
            ((Hero *)D_001A4BE0)->f[0xF8/4] = -0.012f;
        }
        }
        break;
    case 0x51:
    case 0x56:
    case 0x59:
        func_L01_004F52E0(3.7f, 0.0f, 0.35f);
        func_L30_004BCB20(1.0f, 0);
        ((Hero *)D_001A4BE0)->f[0x1B0/4] = 0.0f;
        func_L01_004EF128(0.0f, 0.007080001f);
        qzero((V4 *)(D_001A4BE0 + 0xF0));
        func_L01_004F4730(0.007080001f);
        func_L30_004BD6C0(0);
        if (((Hero *)D_001A4BE0)->h[0x36E/2] != 0) {
            func_L01_00510F08((s32)D_001A4BE0 + 0xF0, (s32)D_001A4BE0 + 0x130, 0.010000001f);
            func_L01_004EF268();
        } else {
            func_L01_00510F08((s32)D_001A4BE0 + 0xF0, (s32)D_001A4BE0 + 0xF0, 0.0216f);
        }
        break;
    case 0x57:
    case 0x7B:
        ((Hero *)D_001A4BE0)->f[0x1A0/4] = ((Hero *)D_001A4BE0)->f[0x34C/4];
        ((Hero *)D_001A4BE0)->f[0x1B0/4] = 0.11000001f;
        func_L01_004F1220(0.010000001f);
        func_L01_00510F08((s32)(D_001A4BE0 + 0xF0), (s32)D_001A4BE0 + 0x130, 0.0072000003f);
        break;
    case 0x58:
        qzero((V4 *)(D_001A4BE0 + 0xF0));
        break;
    case 0x53:
        func_L30_004BCB20(0.10000001f, 0);
        if (((Hero *)D_001A4BE0)->h[0x1E0/2] == 0) {
            func_L30_004C0028();
        }
        if (((Hero *)D_001A4BE0)->h[0x202/2] >= 0x12) {
            func_L01_00446780((s32)((Hero *)D_001A4BE0)->ptr[0x25C0/4], 1.0f, (s32)D_001A4BE0 + 0x80, 0xA, 1.0f, 1.0f, 0, 1, 0);
        }
        func_L01_00510F08((s32)D_001A4BE0 + 0xF0, (s32)D_001A4BE0 + 0xF0, 0.008400001f);
        if (((Hero *)D_001A4BE0)->f[0xF8/4] < -0.3f) {
            ((Hero *)D_001A4BE0)->f[0xF8/4] = -0.3f;
        }
        break;
    case 0x52:
        {
        f32 yaw_error_abs;
        f32 air_accel_scale;
        f32 stick_amount;
        yaw_error_abs = func_0038DBA0(((Hero *)D_001A4BE0)->f[0x98/4], ((Hero *)D_001A4BE0)->f[0x1A0/4]);
        func_L30_004BCB20(0.10000001f, 0);
        if (((Hero *)D_001A4BE0)->f[0x1B0/4] < 0.055000007f) {
            ((Hero *)D_001A4BE0)->f[0x1B0/4] = 0.055000007f;
        }
        air_accel_scale = 1.0f;
        air_accel_scale -= yaw_error_abs * 0.3f;
        stick_amount = ((Hero *)D_001A4BE0)->f[0x2838/4] + 0.35f;
        if (air_accel_scale < 0.0f) {
            air_accel_scale = 0.0f;
        }
        func_L01_004EEDD0(0, stick_amount * 0.050400004f, 0.14400001f, stick_amount * 0.16406097f);
        func_L01_004EF128(air_accel_scale * 0.014800001f, 0.012f);
        if ((((Hero *)D_001A4BE0)->b[0x3EC] != 0) && (((Hero *)D_001A4BE0)->h[0x368/2] == 0)) {
            func_L01_004EF178(((Hero *)D_001A4BE0)->f[0x1A0/4]);
        } else {
            func_L01_004EF178(99999.0f);
        }
        func_L30_004BD6C0(0);
        if (((Hero *)D_001A4BE0)->h[0x36E/2] != 0) {
            func_L01_00510F08((s32)D_001A4BE0 + 0xF0, (s32)D_001A4BE0 + 0x130, 0.010000001f);
            func_L01_004EF268();
        } else {
            func_L01_00510F08((s32)D_001A4BE0 + 0xF0, (s32)D_001A4BE0 + 0xF0, 0.0216f);
        }
        }
        break;
    case 0x55:
        {
        f32 damped_speed;
        damped_speed = func_0038CED8((s32)(D_001A4BE0 + 0xF0));
        if (((Hero *)D_001A4BE0)->h[0x36E/2] != 0) {
            damped_speed *= 0.98800004f;
        } else {
            damped_speed *= 0.90400004f;
        }
        func_L01_0040E728((s32)(D_001A4BE0 + 0xF0), (s32)(D_001A4BE0 + 0xF0), damped_speed);
        ((Hero *)D_001A4BE0)->i[0xF8/4] = 0;
        if (((Hero *)D_001A4BE0)->h[0x36E/2] != 0) {
            func_L01_00510F08((s32)(D_001A4BE0 + 0xF0), (s32)(D_001A4BE0 + 0xF0) + 0x30, 0.0088f);
        } else {
            func_L01_00510F08((s32)(D_001A4BE0 + 0xF0), (s32)(D_001A4BE0 + 0xF0), 0.004f);
        }
        }
        break;
    case 0x37:
        if (*(u8 *)((u8 *)((Hero *)D_001A4BE0)->ptr[0x25C0/4] + 0x43) == 0x3F) {
            func_L01_004EEDD0(0, 0.19728f, 0.36f, 0.2443461f);
        } else {
            func_L01_004EEDD0(0, 1.44f, 0.14400001f, 0.4886922f);
        }
        break;
    case 0x3C:
    case 0x64:
    case 0x65:
        qzero((V4 *)(D_001A4BE0 + 0xF0));
        break;
    }
    if (start_substate != ((Hero *)D_001A4BE0)->i[0x25C8/4]) {
        ((Hero *)D_001A4BE0)->i[0x1C0/4] = 0;
    }
    if (start_sequence != (*(u8 *)((u8 *)(hero_moby) + 0x43))) {
        ((Hero *)D_001A4BE0)->i[0x1C4/4] = 0;
    }
}


/* localdecomp:end func_L30_004C4318 */
