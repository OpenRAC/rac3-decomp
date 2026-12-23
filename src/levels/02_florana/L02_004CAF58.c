#include "common.h"

/* localdecomp:start func_L02_004CAF58 */
/* func_L02_004CAF58: Florana's per-frame hero state machine (family A1 member, docs/prep/FAMILIES.md),
   a 178-way switch on the state at D_001A4BE0+0x25C4 (Opus family A, 2026-11-08): the Tyhrranosis
   member func_L09_0050E198 (this level is its twin to a few opcodes) plus Florana's 0x76 and 0x7E,
   written from retail.
   Build needs: "-mvu0-use-vf0-vf2 ... @ps2as" on this file, its config/levels/divs_nops.txt row
   and include/vu0.h (vadd/vsub.xyz, qzero(), fabs_asm() at every abs.s, sqrt_asm() at both sqrt.s
   of case 0x2B). The level's hero tunables are one small-data array (docs/GLOBALS.md).
   Beyond the L09 member's fixes (its header lists them):
   - 0x76 stores q[0x680] through the address D_001A4BE0 + 0x680 first: retail anchors the rest of
     the state on that address (lui/addiu, then the hero base as its -0x680), which a q[] store
     through the hero base never gives; the register allocation of the whole function follows;
   - func_L01_00476498's float parameter fifth (the caller's argument loads come out in retail's
     order with it there);
   - the 0x7 group's 0x38 check (func_L01_004E60E8) before func_L01_004F1638. */
typedef int u128_t __attribute__((mode(TI)));
typedef union { u8 b[0x2600]; s8 c[0x2600]; s16 h[0x1300]; u16 uh[0x1300]; s32 i[0x980]; u32 u[0x980]; f32 f[0x980]; void *ptr[0x980]; long d[0x4C0]; u128_t q[0x260]; } Hero;
typedef struct { s32 x0[7]; s32 x1C; u8 x20[0xC0]; } LevelInfo;
typedef struct { s32 w[11]; } Rec2C;
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4;
extern void func_L01_00446780(s32, f32, s32, s32, f32, f32, s32, s32, s32);
extern void func_L02_004C7118(void);
extern void func_L01_004E60E8(void);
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
extern s32 D_L02_001D673C;
extern s32 D_L02_001DE4C0;
extern s32 D_L02_001DFA10;
extern s32 D_L02_001DFA18;
extern u8 D_L02_001E1300[];
extern u8 D_L02_001E1318[];
extern u8 D_L02_001EC0C0[];
extern u8 D_L02_002F1F80[];
extern Rec2C D_L02_002F3D10[];
extern u8 D_L02_002F4030[];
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
extern void func_L01_004E9090(s32);
extern f32 func_L01_00443A18(f32, f32);
extern void func_L01_00466F50(s32, s32, s32, f32, f32);
extern void func_L01_00476B98(s32, s32, s32, s32, s32, s32, f32, f32, f32);
extern void func_L01_00476498(s32, s32, s32, s32, f32, s32);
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
extern void func_L02_004D36C0(s32, s32);
extern void func_L01_004F5AE8(void);
extern void func_L01_004F5810(void);

extern void func_L01_004EE400(void);
extern s32 func_L01_004EE7F8(f32);
extern s32 func_003A3BB8(s32, s32);
extern void func_L01_004EE850(f32, s32);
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
extern void func_L01_005110E8(s32, s32, f32, f32, f32);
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
extern s32 func_L02_004BDFD8(s32, s32, s32);
extern f32 D_L02_002ED580[];
extern f32 D_L02_001DBCC4[] __attribute__((section(".sdata")));
extern s32 D_L02_001D66B0[2];
extern f32 func_0038CE68(s32, s32);
extern void func_L01_004F2E68(void);
extern void func_L01_004F3BE0(void);

extern f32 D_L02_001DA480[];
extern s32 func_L02_004B6308(s32);
extern void func_L02_004C4938(s32);

#include "vu0.h"


/* Runs one frame of the hero's current state on Florana: depending on the state number (+0x25C4)
   it picks animations, turns and accelerates him, applies gravity and slopes, and spawns
   effects. It zeroes the timer at +0x1C0 when the sub-state changed during the frame, and the
   one at +0x1C4 when the animation changed. */
void func_L02_004CAF58(void) {
    f32 vec_a[4] __attribute__((aligned(16)));
    f32 vec_b[4] __attribute__((aligned(16)));
    f32 vec_c[4] __attribute__((aligned(16)));
    f32 vec_d[4] __attribute__((aligned(16)));
    f32 work_mtx[16] __attribute__((aligned(16)));
    s32 scaled_time;
    s32 speed_cap;

    s32 entry_sub_state;
    s32 entry_sequence;
    f32 anim_rate;
    f32 decel_scale;
    f32 pitch_target;
    f32 ticks_to_stop;
    f32 decel;
    s32 turn_sequence;
    s32 velocity;
    u32 cur_state;
    u32 move_state;
    u8 sequence;
    void* body_moby;
    void* hero_moby;

    entry_sub_state = ((Hero *)D_001A4BE0)->i[0x25C8/4];
    hero_moby = ((Hero *)D_001A4BE0)->ptr[0x25C0/4];
    entry_sequence = (s32) (*(u8 *)((u8 *)(hero_moby) + 0x43));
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
        func_L01_004EE850(1.0f, 0);
        cur_state = ((Hero *)D_001A4BE0)->u[0x25C4/4];
        if ((cur_state == 1) || (cur_state == 0x1D)) {
            if (((Hero *)D_001A4BE0)->b[0x25E5] != 0) {
                (*(u128_t*)vec_a) = 0;
                vec_a[0] = 1.0f;
                func_0038D000((s32) (((void*)D_001A4BE0) + 0x190), (s32)((u128_t*)vec_a), (s32)&D_L02_001E1318[0x368]);
                ((Hero *)D_001A4BE0)->f[0x1A0/4] = ((Hero *)D_L02_001E1318)->f[0];
                func_L01_004EEDD0(0, 1.44f, 0.0f, 3.4906588f);
                if ((((Hero *)D_001A4BE0)->b[0x25EC] != 0) && (((Hero *)D_001A4BE0)->i[0x1B8/4] == 100)) {
                    if (((Hero *)D_001A7C10)->uh[0xD8/2] < 0xFFFF) {
                        ((Hero *)D_001A7C10)->uh[0xD8/2]++;
                    }
                    scaled_time = ((s32)D_001D4C38 * 5 + 2) / 6;
                    if (((Hero *)D_001A7C10)->u[0xDC/4] < scaled_time) {
                        ((Hero *)D_001A7C10)->u[0xDC/4] = scaled_time;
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
                    anim_rate = fabs_asm(((Hero *)D_001A4BE0)->f[0x1A4/4]) * 5.0f / 6.0f / 0.06632252f;
                    ((Hero *)D_001A4BE0)->f[0xC00/4] = anim_rate;
                    if (anim_rate < 0.55f) {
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
            move_state = ((Hero *)D_001A4BE0)->u[0x25C4/4];
            ((Hero *)D_001A4BE0)->f[0x1B0/4] = 0.0f;
            if (move_state == 3) {
                decel_scale = ((Hero *)D_001A4BE0)->f[0x17C/4] + 1.0f;
                if (decel_scale > 1.0f) {
                    decel_scale = 1.0f;
                }
                body_moby = ((Hero *)D_001A4BE0)->ptr[0x25C0/4];
                decel = decel_scale * 0.0108f;
                ((Hero *)D_001A4BE0)->f[0x282C/4] = decel;
                if ((*(u8 *)((u8 *)(body_moby) + 0x42)) == (*(u8 *)((u8 *)(body_moby) + 0x43))) {
                    ticks_to_stop = ((Hero *)D_001A4BE0)->f[0x174/4] / decel;
                    if ((ticks_to_stop > 4.0f) && ((f32) (*(u8 *)((u8 *)(body_moby) + 0x41)) < 5.5f)) {
                        func_L01_004E5030(13.0f, ticks_to_stop, 0.5f, -1.0f);
                        if (((Hero *)D_001A4BE0)->f[0xC00/4] > 1.1f) {
                            ((Hero *)D_001A4BE0)->f[0xC00/4] = 1.1f;
                        }
                    } else if ((f32) (*(u8 *)((u8 *)(((Hero *)D_001A4BE0)->ptr[0x25C0/4]) + 0x41)) > 6.5f) {
                        ((Hero *)D_001A4BE0)->f[0xC00/4] = 1.0f;
                    }
                }
            } else if (move_state == 4) {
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
                func_L02_004C4938(0);
                if (((Hero *)D_001A4BE0)->h[0x36E/2] == 0) {
                    func_L01_00510F08((s32) ((void*)D_001A4BE0) + 0xF0, (s32) ((void*)D_001A4BE0) + 0xF0, 0.0216f);
                } else {
                    func_L01_00510F08((s32) ((void*)D_001A4BE0) + 0xF0, (s32) ((void*)D_001A4BE0) + 0x130, 0.010000001f);
                    func_L01_004EF268();
                }
            }
        break;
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
    /* States 0x32 to 0x34 are probably underwater swimming: the face buttons pitch the hero up
       to about 78 degrees and particles rise off him. */
    case 0x32:
    case 0x33:
    case 0x34:
        {
        f32 pitch_rate_cap;
        s32 swim_state;
        f32 drift_speed_now;
        f32 strongest_press;
        f32 glide_speed;
        f32 old_pitch;
        f32 pitch_change;
        f32 neg_pitch;
        f32 roll_target;
        s32 delay_min;
        s32 delay_max;
        s32 tA2;
        void *gear_moby;
        s32 i;
        if (((Hero *)D_001A4BE0)->u[0x25C4/4] == 0x34) {
            if (((Hero *)D_001A4BE0)->i[0x1B8/4] >= 0x3B) {
                (*(u16*)&D_001A7F08) = 0xFFFF;
            }
            func_L01_004F4F18(5, (s32) ((Hero *)D_001A4BE0)->ptr[0x25C0/4], 0xF);
            func_L01_003F1F20(0x16, 0);
        } else {
            {
            s32 sound_slot = ((Hero *)D_001A4BE0)->i[0x27A0/4];
            if (sound_slot != -1) {
                u8 *sound_record = (u8 *)D_001A30B0 + (sound_slot << 7);
                if (*(void **)(sound_record + 0xDC) == ((Hero *)D_001A4BE0)->ptr[0x25C0/4]) {
                    if (*(u8 *)(sound_record + 0xD0) != 0) {
                        func_003A4F28(sound_slot);
                    }
                }
            }
            }
            ((Hero *)D_001A4BE0)->i[0x27A0/4] = -1;
        }
        if (((Hero *)D_001A4BE0)->h[0x9CA/2] != 0) {
            s32 bubble_count;
            func_0038CB00((s32) (((void*)D_001A4BE0) + 0x9CA));
            bubble_count = (s32) ((u16) ((Hero *)D_001A4BE0)->h[0x9CA/2] << 0x10) >> 0x12;
            func_L01_004E5C08((bubble_count >= 9) ? 8 : bubble_count, 0, 0);
        }
        if ((((Hero *)D_001A4BE0)->u[0x25C4/4] == 0x32) && (((Hero *)D_001A4BE0)->i[0xC0C/4] == 0)) {
            f32 height_above_ground = ((Hero *)D_001A4BE0)->f[0xC18/4];
            if (height_above_ground > 0.0f) {
                if (height_above_ground < 10.0f) {
                    func_L01_004E5C08(4, 1, 0);
                }
            }
        }
        if (((Hero *)D_001A4BE0)->u[0x25C4/4] == 0x33) {
            if (((Hero *)D_001A4BE0)->i[0x25D0/4] == 0x34) {
                s32 ticks_in_state = ((Hero *)D_001A4BE0)->i[0x1B8/4];
                if (ticks_in_state < 0xC) {
                    func_L01_004E5C08(((s32) (0x11 - ticks_in_state) / 3) + 1, 1, 0);
                }
            }
        }
        {
        s32 sub_state = ((Hero *)D_001A4BE0)->i[0x25C8/4];
        if (sub_state == 1) {
            s32 surface_ticks;
            if (((Hero *)D_001A4BE0)->i[0x1B8/4] == sub_state) {
                func_L01_004E5EB8(3, 0x10, 0);
                if (D_L02_001DFA10 != 0) {
                    func_L01_004C67A0(D_L02_001DFA10, D_L02_001DFA18, 0, ((Hero *)D_001A4BE0)->f[0x80/4], ((Hero *)D_001A4BE0)->f[0x84/4], 0.4f, -0.3f);
                }
                ((Hero *)D_001A4BE0)->h[0x9CA/2] = 0x3A;
            }
            surface_ticks = ((Hero *)D_001A4BE0)->i[0x9A0/4] + 1;
            ((Hero *)D_001A4BE0)->i[0x9A0/4] = surface_ticks;
            if (surface_ticks >= 0x22) {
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
            strongest_press = D_001D52FC->f[0x12C/4];
        } else {
            strongest_press = D_001D52FC->f[0x128/4];
        }
        pitch_rate_cap += strongest_press * 0.010471976f;
        if (((D_001D52FC->d[0x1A0/8] & 0xC0) == 0x80) || (((Hero *)D_001A4BE0)->i[0x25C8/4] == 1)) {
            pitch_target = D_001D52FC->f[0x12C/4] * 1.5f;
            if (pitch_target > 1.0f) {
                pitch_target = 1.0f;
            }
            if (pitch_target < 0.2f) {
                pitch_target = 0.2f;
            }
            if (D_001D52FC->i[0x1DC/4] != 0x79) {
                s32 positive_hold_ticks = ((Hero *)D_001A4BE0)->uh[0x9C2/2] + 1;
                ((Hero *)D_001A4BE0)->uh[0x9C0/2] = 0;
                pitch_target = (f32) (s16) positive_hold_ticks * 0.5f / 17.0f + 0.5f;
                ((Hero *)D_001A4BE0)->uh[0x9C2/2] = positive_hold_ticks;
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
                s32 negative_hold_ticks = ((Hero *)D_001A4BE0)->uh[0x9C0/2] + 1;
                ((Hero *)D_001A4BE0)->uh[0x9C2/2] = 0;
                ((Hero *)D_001A4BE0)->uh[0x9C0/2] = negative_hold_ticks;
                pitch_target = (f32) (s16) negative_hold_ticks * 0.5f / 17.0f + 0.5f;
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
                s32 hard_press_ticks = ((Hero *)D_001A4BE0)->uh[0x9CC/2] + 1;
                ((Hero *)D_001A4BE0)->uh[0x9CC/2] = hard_press_ticks;
                if ((s16) hard_press_ticks >= 0x4C) {
                    if (((Hero *)D_001A7C10)->uh[0x84/2] < 0xFFFF) {
                        ((Hero *)D_001A7C10)->uh[0x84/2]++;
                    }
                }
                scaled_time = ((s32)D_001D4C38 * 5 + 2) / 6;
                if (((Hero *)D_001A7C10)->u[0x88/4] < scaled_time) {
                    ((Hero *)D_001A7C10)->u[0x88/4] = scaled_time;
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
            if ((D_L02_001DE4C0 - ((Hero *)D_001A4BE0)->i[0x9D4/4]) < 0x3A) {
                ((Hero *)D_001A4BE0)->i[0x9D0/4]++;
            }
            ((Hero *)D_001A4BE0)->i[0x9D4/4] = D_L02_001DE4C0;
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
        func_L01_00448728((s32) (D_001A4BE0 + 0x94), pitch_target, (s32) (D_001A4BE0 + 0x9A8), 0.0216f, 0.28800002f, pitch_rate_cap, 0);
        pitch_change = func_0038DB00(((Hero *)D_001A4BE0)->f[0x94/4], old_pitch);
        func_L01_004EE850(1.0f, 0);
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
            Hero *hero = (Hero *)D_001A4BE0;
            func_003C2F58((s32) ((Hero *)D_001A4BE0)->ptr[0x25C0/4], 4, (s32)vec_a);
            (*(u128_t*)vec_c) = 0;
            vec_c[0] = 0.4f;
            func_0038D000((s32)vec_c, (s32)vec_c, (s32) (((Hero *)D_001A4BE0)->ptr[0x25C0/4] + 0xC0));
            vec_add_ba((V4 *)vec_a, (V4 *)vec_a, (V4 *)vec_c);
            *(u128_t *)(vec_b) = *(u128_t *)(&((Hero *)D_001A4BE0)->q[0x110/16]);
            func_0038CF68((s32)vec_c, (s32)vec_c, 0.030000001f);
            vec_add_ab((V4 *)vec_b, (V4 *)vec_b, (V4 *)vec_c);
            vec_b[2] += 0.040000003f;
            func_L01_00468678((s32)vec_a, (s32)vec_b, 25200.0f, -1.0f, 0x88A0A0A0);
            if ((f32) func_00382468(100) < 40.0f) {
                delay_min = 3;
                delay_max = 9;
            } else {
                delay_min = 0x21;
                delay_max = 0x4B;
            }
            hero->i[0x9B0/4] = func_00382498(delay_min, delay_max);
        }
        if (((Hero *)D_001A4BE0)->u[0x25C4/4] == 0x34) {
            if (func_0038CB00((s32) (D_001A4BE0 + 0x9B8)) != 0) {
                gear_moby = ((Hero *)D_001A4BE0)->ptr[0x12F0/4];
                if (gear_moby != 0) {
                    if (*(s16 *)((u8 *)gear_moby + 0xAA) == 0x261) {
                        for (i = 0; i < 4; i++) {
                            func_003C2F58((s32) gear_moby, i % 2, (s32)vec_a);
                            (*(u128_t*)vec_c) = 0;
                            vec_c[0] = -0.15f;
                            func_0038D000((s32)vec_c, (s32)vec_c, (s32) (((Hero *)D_001A4BE0)->ptr[0x25C0/4] + 0xC0));
                            vec_add_ab((V4 *)vec_a, (V4 *)vec_a, (V4 *)vec_c);
                            vec_a[0] += func_003824E0(0.0f, 0.03f);
                            vec_a[1] += func_003824E0(0.0f, 0.03f);
                            vec_a[2] += func_003824E0(0.0f, 0.03f);
                            *(u128_t *)(vec_b) = *(u128_t *)(&((Hero *)D_001A4BE0)->q[0x110/16]);
                            func_L01_0044FB80((s32)vec_b, (s32)vec_b, -0.015000001f, ((Hero *)D_001A4BE0)->f[0x98/4], ((Hero *)D_001A4BE0)->f[0x94/4]);
                            ((Hero *)D_001A4BE0)->h[0x9B8/2] = (0.14000002f - ((Hero *)D_001A4BE0)->f[0x1B4/4]) / 0.14000002f * 4.0f;
                            func_L01_00468678((s32)vec_a, (s32)vec_b, func_003824E0(6300.0f, 9450.0f), -1.0f, 0x88A0A0A0);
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
        neg_pitch = func_0038DAB8(-((Hero *)D_001A4BE0)->f[0x94/4], 0.0f);
        swim_state = ((Hero *)D_001A4BE0)->u[0x25C4/4];
        if (swim_state == 0x34) {
            func_00382760((s32)D_001A4BE0 + 0xF0, ((Hero *)D_001A4BE0)->f[0x1B4/4], ((Hero *)D_001A4BE0)->f[0x98/4], neg_pitch);
        } else if (swim_state == 0x32) {
            glide_speed = ((Hero *)D_001A4BE0)->f[0x1B4/4] * func_L01_004E5130((s32)D_L02_002F4030, 0x1E) * 5.0f;
            if ((((Hero *)D_001A4BE0)->i[0x25D0/4] == 0x34) && (((Hero *)D_001A4BE0)->i[0x1B8/4] < 0xC) && (glide_speed < 0.09f)) {
                glide_speed = 0.09f;
            }
            func_00382760((s32)(D_001A4BE0 + 0xF0), glide_speed, ((Hero *)D_001A4BE0)->f[0x98/4], neg_pitch);
        } else if (swim_state == 0x33) {
            drift_speed_now = func_0038CEA8((s32) (D_001A4BE0 + 0x160));
            if (((Hero *)D_001A4BE0)->i[0x25D0/4] == 0x34) {
                func_003C4138((s32) &drift_speed_now, 0.0f, 0.0032000002f);
            } else {
                func_003C4138((s32) &drift_speed_now, 0.0f, 0.0016000001f);
            }
            func_0038CF68((s32)(D_001A4BE0 + 0x160), (s32)(D_001A4BE0 + 0x160), drift_speed_now);
            *(u128_t *)(&((Hero *)D_001A4BE0)->q[0xF0/16]) = *(u128_t *)(&((Hero *)D_001A4BE0)->q[0x160/16]);
        }
        func_L02_004C4938(0);
        roll_target = ((Hero *)D_001A4BE0)->f[0x9AC/4] * func_0038D098(neg_pitch) * -7.0f;
        func_L01_00448728((s32) (D_001A4BE0 + 0x90), roll_target, (s32) (D_001A4BE0 + 0x9A4), 0.007f, 0.17f, 0.024434611f, 0);
        func_L01_004E63A8(0.009f, 0.22f);
        func_L01_004E63C0(0.04f, 0.2f);
        func_L01_004E63D8(0.02f, 0.2f);
        {
        f32 bend_pitch = pitch_change * 47.0f;
        f32 bend_yaw;
        f32 bend_roll;
        ((Hero *)D_L02_002F1F80)->f[0x114/4] = bend_pitch;
        ((Hero *)D_L02_002F1F80)->f[0x118/4] = roll_target * 1.5f;
        ((Hero *)D_L02_002F1F80)->f[0x110/4] = roll_target * 1.4f;
        if (bend_pitch > 0.87266463f) {
            ((Hero *)D_L02_002F1F80)->f[0x114/4] = 0.87266463f;
        } else if (bend_pitch < -0.87266463f) {
            ((Hero *)D_L02_002F1F80)->f[0x114/4] = -0.87266463f;
        }
        bend_yaw = pitch_change * 40.0f;
        bend_roll = roll_target * 1.1f;
        ((Hero *)D_L02_002F1F80)->f[0x364/4] = 0.03f;
        ((Hero *)D_L02_002F1F80)->f[0x368/4] = 0.22f;
        ((Hero *)D_L02_002F1F80)->f[0x324/4] = bend_yaw;
        ((Hero *)D_L02_002F1F80)->f[0x328/4] = bend_roll;
        ((Hero *)D_L02_002F1F80)->f[0x414/4] = 0.03f;
        ((Hero *)D_L02_002F1F80)->f[0x418/4] = 0.22f;
        ((Hero *)D_L02_002F1F80)->f[0x3D4/4] = bend_yaw;
        ((Hero *)D_L02_002F1F80)->f[0x3D8/4] = bend_roll;
        }
        }
        break;
    case 0x78:
        {
        s32 particle_count;
        particle_count = 0xA - (((Hero *)D_001A4BE0)->i[0x1B8/4] / 3);
        func_L01_004E5C08((particle_count >= 9) ? 8 : particle_count, 0, 0);
        ((Hero *)D_001A4BE0)->f[0xF8/4] = 0.0f;
        func_L01_0040E728((s32)D_001A4BE0 + 0xF0, (s32)D_001A4BE0 + 0xF0, func_0038CED8((s32)D_001A4BE0 + 0xF0) * 0.90400004f);
        func_L02_004C4938(0);
        }
        break;
    case 0x77:
        func_L01_004E5748(0xF, 0x1E);
        ((Hero *)D_001A4BE0)->f[0xF8/4] = 0.0f;
        func_L01_0040E728((s32)D_001A4BE0 + 0xF0, (s32)D_001A4BE0 + 0xF0, func_0038CED8((s32)D_001A4BE0 + 0xF0) * 0.90400004f);
        func_L02_004C4938(0);
        func_L01_00505380();
        break;
    case 0x6C:
    case 0x84:
        {
        f32 drift_speed;
        s32 state_ticks;
        drift_speed = func_0038CEA8((s32)(D_001A4BE0 + 0x160));
        func_003C4138((s32)&drift_speed, 0.0f, 0.0016000001f);
        func_0038CF68((s32)(D_001A4BE0 + 0x160), (s32)(D_001A4BE0 + 0x160), drift_speed);
        *(u128_t *)(&((Hero *)D_001A4BE0)->q[0xF0/16]) = *(u128_t *)(&((Hero *)D_001A4BE0)->q[0x160/16]);
        if (func_0038CAD0((s32)(D_001A4BE0 + 0x9B0)) == 2) {
            func_003C2F58((s32) ((Hero *)D_001A4BE0)->ptr[0x25C0/4], 4, (s32)vec_a);
            (*(u128_t*)vec_c) = 0;
            vec_c[0] = 0.4f;
            func_0038D000((s32)vec_c, (s32)vec_c, (s32) (((Hero *)D_001A4BE0)->ptr[0x25C0/4] + 0xC0));
            vec_add_ba((V4 *)vec_a, (V4 *)vec_a, (V4 *)vec_c);
            *(u128_t *)(vec_b) = *(u128_t *)(&((Hero *)D_001A4BE0)->q[0x110/16]);
            func_0038CF68((s32)vec_c, (s32)vec_c, 0.030000001f);
            vec_add_ab((V4 *)vec_b, (V4 *)vec_b, (V4 *)vec_c);
            vec_b[2] += 0.040000003f;
            func_L01_00468678((s32)vec_a, (s32)vec_b, 25200.0f, -1.0f, 0x88A0A0A0);
            state_ticks = ((Hero *)D_001A4BE0)->i[0x1B8/4];
            if (state_ticks < 0x21) {
                ((Hero *)D_001A4BE0)->i[0x9B0/4] = func_00382498(2, 4) + (((Hero *)D_001A4BE0)->i[0x1B8/4] / 5);
            } else if (state_ticks >= 0x3B) {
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
        s32 spray_count;
        f32 swim_speed;
        f32 floor_distance;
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
            spray_count = ((Hero *)D_001A4BE0)->h[0x9CA/2] >> 3;
            func_L01_004E5C08((spray_count >= 7) ? 6 : spray_count, 0, 0);
        }
        ((Hero *)D_001A4BE0)->f[0xC00/4] = 0.6f;
        func_L01_004EE850(0.060000002f, 0);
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
            swim_speed = ((Hero *)D_001A4BE0)->f[0x1B4/4] * func_L01_004E5130((s32)D_L02_002F4030, 0x1E) * 5.5f;
            ((Hero *)D_001A4BE0)->f[0xF0/4] = func_0038D098(((Hero *)D_001A4BE0)->f[0x98/4]) * swim_speed;
            {
            f32 swim_speed_y = func_0038D0B0(((Hero *)D_001A4BE0)->f[0x98/4]) * swim_speed;
            ((Hero *)D_001A4BE0)->f[0xF8/4] = 0.0f;
            ((Hero *)D_001A4BE0)->f[0xF4/4] = swim_speed_y;
            }
        } else {
            ((Hero *)D_001A4BE0)->f[0x1B4/4] = 0.0f;
            qzero((V4 *)(D_001A4BE0 + 0xF0));
        }
        if ((((Hero *)D_001A4BE0)->u[0x25C4/4] == 0x35) && (((Hero *)D_001A4BE0)->i[0xC0C/4] == 0)) {
            floor_distance = ((Hero *)D_001A4BE0)->f[0xC18/4];
            if ((floor_distance > 0.0f) && (floor_distance < 10.0f)) {
                func_L01_004E5C08(4, 1, 0);
            }
        }
        func_L01_004F4730(0.00168f);
        func_L02_004C4938(0);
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
        func_L01_004EE850(1.0f, 0);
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
            func_L01_0050FB40(func_L02_004B6308(0), 0, 4.0f);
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
    case 0x24:
        {
        f32 target_distance;
        f32 target_yaw;
        f32 arrive_ticks;
        f32 other_root;
        s32 pull_phase;
        *(u128_t *)vec_a = *(u128_t *)((u8 *)((Hero *)D_001A4BE0)->ptr[0xA24/4] + 0x10);
        target_distance = func_0038CF00((s32)(D_001A4BE0 + 0x80), (s32)vec_a);
        ((Hero *)D_001A4BE0)->f[0xA30/4] = target_distance;
        ((Hero *)D_001A4BE0)->f[0xA2C/4] = 50.0f;
        if (((Hero *)D_001A4BE0)->f[0xA20/4] > 0.0f) {
            ((Hero *)D_001A4BE0)->f[0xA2C/4] = target_distance / ((Hero *)D_001A4BE0)->f[0x170/4];
        }
        pull_phase = ((Hero *)D_001A4BE0)->i[0x25C8/4];
        if (pull_phase == 0) {
            func_003C4138((s32)(D_001A4BE0 + 0xA20), 0.54f, 0.032f);
            target_yaw = func_0038D160(*(f32 *)((u8 *)((Hero *)D_001A4BE0)->ptr[0xA24/4] + 0x10) - *(f32 *)((u8 *)hero_moby + 0x10), *(f32 *)((u8 *)((Hero *)D_001A4BE0)->ptr[0xA24/4] + 0x14) - *(f32 *)((u8 *)hero_moby + 0x14));
            if (((Hero *)D_001A4BE0)->i[0x3C0/4] != 0) {
                if (func_0038DBA0(((Hero *)D_001A4BE0)->f[0x98/4], target_yaw) > 1.5707964f) {
                    target_yaw = func_0038DAB8(target_yaw, 3.1415927f);
                }
            }
            ((Hero *)D_001A4BE0)->f[0x1A0/4] = target_yaw;
            func_L01_004EEDD0(0, 0.0432f, 0.21600002f, 0.14660767f);
        } else if (pull_phase == 1) {
            func_003C4138((s32)(D_001A4BE0 + 0xA20), 0.0f, 0.016800001f);
        }
        if ((func_L01_004461B8(&arrive_ticks, &other_root, -0.008400001f, ((Hero *)D_001A4BE0)->f[0xA20/4], -(((Hero *)D_001A4BE0)->f[0xA30/4] - 1.9f)) > 0) && (arrive_ticks > 0.0f)) {
            ((Hero *)D_001A4BE0)->f[0xA2C/4] = arrive_ticks;
            ((Hero *)D_001A4BE0)->i[0x25C8/4] = 1;
        }
        ((Hero *)D_001A4BE0)->h[0x226/2] = 3;
        if (((Hero *)D_001A4BE0)->f[0xA2C/4] < 17.0f) {
            ((Hero *)D_001A4BE0)->i[0xA34/4] = 1;
        }
        if (((Hero *)D_001A4BE0)->i[0xA34/4] != 0) {
            func_L01_00448690((s32)(D_001A4BE0 + 0x94), 0, 0.0f, 0.07679449f);
        } else {
            f32 aim_pitch = func_0038DAB8(-func_0038D160(func_0038CF38((s32)(D_001A4BE0 + 0x80), (s32)vec_a), vec_a[2] - ((Hero *)D_001A4BE0)->f[0x88/4]), 1.5707964f);
            func_L01_00448690((s32)(D_001A4BE0 + 0x94), 0, aim_pitch, 0.12915437f);
        }
        vec_c[0] = func_0038D098(func_0038DAB8(((Hero *)D_001A4BE0)->f[0x98/4], -1.5707964f)) * -0.57f;
        vec_c[1] = func_0038D0B0(func_0038DAB8(((Hero *)D_001A4BE0)->f[0x98/4], -1.5707964f)) * -0.57f;
        *(s32 *)&vec_c[2] = 0;
        vec_add_ba((V4 *)vec_c, (V4 *)vec_c, (V4 *)(D_001A4BE0 + 0x80));
        vec_sub_ab((V4 *)vec_b, (V4 *)((u8 *)((Hero *)D_001A4BE0)->ptr[0xA24/4] + 0x10), (V4 *)vec_c);
        func_0038CF68((s32)(D_001A4BE0 + 0xF0), (s32)vec_b, ((Hero *)D_001A4BE0)->f[0xA20/4]);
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
        *(u128_t *)vec_a = *(u128_t *)((u8 *)((Hero *)D_001A4BE0)->ptr[0xA24/4] + 0x10);
        ((Hero *)D_001A4BE0)->f[0xA30/4] = func_0038CF00((s32)(D_001A4BE0 + 0x80), (s32)vec_a);
        vec_add_ba((V4 *)vec_b, (V4 *)(D_001A4BE0 + 0x80), (V4 *)(D_001A4BE0 + 0xF0));
        vec_sub_ba((V4 *)vec_d, (V4 *)vec_b, (V4 *)vec_a);
        func_0038CF68((s32)vec_d, (s32)vec_d, ((Hero *)D_001A4BE0)->f[0xA3C/4]);
        vec_add_ba((V4 *)vec_c, (V4 *)vec_a, (V4 *)vec_d);
        vec_sub_ab((V4 *)(D_001A4BE0 + 0xF0), (V4 *)vec_c, (V4 *)(D_001A4BE0 + 0x80));
        break;
    /* Swinging from an anchor moby, probably on the swingshot: a damped rope length, with a push
       timed to half a pendulum period. */
    case 0x2B:
        {
        f32 old_up_velocity;
        f32 yaw_or_ticks;
        f32 pull_rate;
        f32 length_change;
        f32 swing_speed;
        f32 planar_speed_now;
        s32 below_anchor;
        s32 swinging_forward;
        s32 swing_anim_phase;
        void *anchor_moby;
        void *anchor_pvars;
        f32 min_planar_speed;
        f32 side_yaw;
        f32 inverse_rotation[16] __attribute__((aligned(16)));
        f32 rope[4] __attribute__((aligned(16)));
        f32 hand_offset[4] __attribute__((aligned(16)));
        if ((((Hero *)D_001A4BE0)->i[0xC08/4] & 2) && ((*(u8 *)((u8 *)hero_moby + 0x43)) == 0x2F)) {
            func_L01_0050FB40(0x30, 0xA, 10.0f);
            ((Hero *)D_001A4BE0)->f[0xC00/4] = 0.3f;
        }
        anchor_moby = ((Hero *)D_001A4BE0)->ptr[0xA54/4];
        old_up_velocity = ((Hero *)D_001A4BE0)->f[0xF8/4];
        if (anchor_moby != 0) {
            if ((*(void **)((u8 *)anchor_moby + 0x68) != 0) && (*(s32 *)((u8 *)*(void **)((u8 *)anchor_moby + 0x68) + 0x34) != 0)) {
                yaw_or_ticks = *(f32 *)((u8 *)anchor_moby + 0xF8);
                if (func_0038DBA0(yaw_or_ticks, ((Hero *)D_001A4BE0)->f[0x98/4]) > 90.0f) {
                    yaw_or_ticks = func_0038DAB8(yaw_or_ticks, 3.1415927f);
                }
                func_L01_00448728((s32)(D_001A4BE0 + 0xA6C), yaw_or_ticks, (s32)(D_001A4BE0 + 0xA78), 0.028800001f, 0.43200004f, 0.0f, 0);
            }
        }
        ((Hero *)D_001A4BE0)->f[0x1A0/4] = ((Hero *)D_001A4BE0)->f[0xA6C/4];
        func_L01_004EEDD0(0, 0.028800001f, 0.43200004f, 0.09424779f);
        vec_sub_ba((V4 *)vec_a, (V4 *)((u8 *)((Hero *)D_001A4BE0)->ptr[0xA54/4] + 0x10), (V4 *)(D_001A4BE0 + 0x80));
        func_0038CF68((s32)vec_a, (s32)vec_a, 1.0f);
        if (vec_a[2] < 0.23f) {
            vec_a[2] = 0.23f;
        }
        qzero((V4 *)vec_c);
        vec_c[2] = ((Hero *)D_001A4BE0)->f[0x98/4];
        func_0038D328((s32)work_mtx, (s32)vec_c);
        func_0038D5B0((s32)inverse_rotation, (s32)work_mtx);
        func_0038D028((s32)vec_a, (s32)vec_a, (s32)inverse_rotation);
        vec_b[0] = -func_0038D160(sqrt_asm(vec_a[0] * vec_a[0] + vec_a[2] * vec_a[2]), vec_a[1]);
        vec_b[1] = func_0038D160(vec_a[2], vec_a[0]);
        func_L01_00448728((s32)(D_001A4BE0 + 0x94), vec_b[1], (s32)(D_001A4BE0 + 0xA4), 0.057600003f, 0.28800002f, 0.19198623f, 0);
        func_L01_00448728((s32)(D_001A4BE0 + 0x90), vec_b[0], (s32)(D_001A4BE0 + 0xA0), 0.057600003f, 0.28800002f, 0.19198623f, 0);
        below_anchor = ((Hero *)D_001A4BE0)->f[0x88/4] < *(f32 *)((u8 *)((Hero *)D_001A4BE0)->ptr[0xA54/4] + 0x18);
        if (((Hero *)D_001A4BE0)->h[0xA5C/2] != 0) {
            if ((below_anchor != 0) && (((Hero *)D_001A4BE0)->i[0x1B8/4] >= 0x22) && (((Hero *)D_001A4BE0)->f[0x2838/4] > 0.25f)) {
                func_L01_004EE850(1.0f, 0);
                pull_rate = ((Hero *)D_001A4BE0)->f[0x2838/4] * 0.0042000003f;
                if (pull_rate > 0.10000001f) {
                    pull_rate = 0.10000001f;
                }
                vec_d[0] = func_0038D098(((Hero *)D_001A4BE0)->f[0x1A0/4]) * pull_rate;
                vec_d[1] = func_0038D0B0(((Hero *)D_001A4BE0)->f[0x1A0/4]) * pull_rate;
                *(s32 *)&vec_d[2] = 0;
                vec_add_ab((V4 *)(D_001A4BE0 + 0xF0), (V4 *)(D_001A4BE0 + 0xF0), (V4 *)vec_d);
            }
            if (((Hero *)D_001A4BE0)->h[0xA5C/2] != 0) {
                if ((func_0038CF38((s32)(D_001A4BE0 + 0x80), (s32)((u8 *)((Hero *)D_001A4BE0)->ptr[0xA54/4] + 0x10)) < (((Hero *)D_001A4BE0)->f[0xA60/4] * 1.57f)) || (((Hero *)D_001A4BE0)->f[0x33C/4] > 1.5f)) {
                    func_L01_00510F08((s32)(D_001A4BE0 + 0xF0), (s32)(D_001A4BE0 + 0x110), 0.016f);
                    if ((((Hero *)D_001A4BE0)->h[0xA7E/2] != 0) && (func_L01_005114B0((s32)(D_001A4BE0 + 0xF0)) > 0.0f)) {
                        vec_sub_ab((V4 *)vec_d, (V4 *)(D_001A4BE0 + 0x80), (V4 *)((u8 *)((Hero *)D_001A4BE0)->ptr[0xA54/4] + 0x10));
                        func_L01_00510F08((s32)(D_001A4BE0 + 0xF0), (s32)(D_001A4BE0 + 0xF0), 0.0228f);
                    }
                }
                pull_rate = func_0038CEA8((s32)D_001A4CD0) * 0.0003f;
                func_0038CE20((s32)vec_d, (s32)D_001A4CD0, -1.0f);
                func_0038CF68((s32)vec_d, (s32)vec_d, pull_rate);
                vec_add_ab((V4 *)D_001A4CD0, (V4 *)D_001A4CD0, (V4 *)vec_d);
            }
        }
        if (((Hero *)D_001A4BE0)->ptr[0xA54/4] != 0) {
            anchor_pvars = *(void **)((u8 *)((Hero *)D_001A4BE0)->ptr[0xA54/4] + 0x68);
            if (anchor_pvars != 0) {
                swing_speed = func_0038CEA8((s32)(D_001A4BE0 + 0xF0));
                if (((Hero *)anchor_pvars)->f[0xC/4] < swing_speed) {
                    func_003C4138((s32)&swing_speed, ((Hero *)anchor_pvars)->f[0xC/4], 0.006f);
                    func_0038CF68((s32)(D_001A4BE0 + 0xF0), (s32)(D_001A4BE0 + 0xF0), swing_speed);
                }
            }
        }
        side_yaw = func_0038DAB8(((Hero *)D_001A4BE0)->f[0x98/4], -1.5707964f);
        hand_offset[0] = func_0038D098(side_yaw) * 0.15f;
        hand_offset[1] = func_0038D0B0(side_yaw) * 0.15f;
        *(s32 *)&hand_offset[2] = 0;
        vec_add_ba((V4 *)hand_offset, (V4 *)hand_offset, (V4 *)(D_001A4BE0 + 0x80));
        vec_add_ba((V4 *)vec_d, (V4 *)hand_offset, (V4 *)(D_001A4BE0 + 0xF0));
        vec_sub_ba((V4 *)rope, (V4 *)vec_d, (V4 *)((u8 *)((Hero *)D_001A4BE0)->ptr[0xA54/4] + 0x10));
        func_0038CF68((s32)rope, (s32)rope, ((Hero *)D_001A4BE0)->f[0xA64/4]);
        vec_add_ba((V4 *)vec_d, (V4 *)((u8 *)((Hero *)D_001A4BE0)->ptr[0xA54/4] + 0x10), (V4 *)rope);
        vec_sub_ab((V4 *)(D_001A4BE0 + 0xF0), (V4 *)vec_d, (V4 *)hand_offset);
        length_change = ((Hero *)D_001A4BE0)->f[0xA64/4];
        func_L01_004482A0((s32)(D_001A4BE0 + 0xA64), (s32)(D_001A4BE0 + 0xA68), ((Hero *)D_001A4BE0)->f[0xA60/4], ((Hero *)D_001A4BE0)->f[0xA84/4], ((Hero *)D_001A4BE0)->f[0xA88/4], ((Hero *)D_001A4BE0)->f[0xA8C/4]);
        length_change = ((Hero *)D_001A4BE0)->f[0xA64/4] - length_change;
        if (((Hero *)D_001A4BE0)->f[0xA64/4] < func_0038CEA8((s32)rope)) {
            func_0038CF68((s32)rope, (s32)rope, length_change);
            vec_add_ab((V4 *)(D_001A4BE0 + 0x80), (V4 *)(D_001A4BE0 + 0x80), (V4 *)rope);
        }
        if ((((Hero *)D_001A4BE0)->h[0xA7E/2] != 0) && (below_anchor != 0)) {
            min_planar_speed = 0.28000003f;
            planar_speed_now = func_0038CED8((s32)(D_001A4BE0 + 0xF0));
            if (planar_speed_now < min_planar_speed) {
                func_L01_004482A0((s32)&planar_speed_now, (s32)(D_001A4BE0 + 0xA74), min_planar_speed, 0.06768f, 0.43200004f, 0.0f);
                vec_d[0] = func_0038D098(((Hero *)D_001A4BE0)->f[0xA6C/4]) * ((Hero *)D_001A4BE0)->f[0xA74/4];
                vec_d[1] = func_0038D0B0(((Hero *)D_001A4BE0)->f[0xA6C/4]) * ((Hero *)D_001A4BE0)->f[0xA74/4];
                vec_d[2] = 0.0f;
                vec_add_ab((V4 *)(D_001A4BE0 + 0xF0), (V4 *)(D_001A4BE0 + 0xF0), (V4 *)vec_d);
            }
        }
        if ((((Hero *)D_001A4BE0)->h[0xA5C/2] != 0) && (((Hero *)D_001A4BE0)->h[0x36E/2] != 0) && (((old_up_velocity < 0.0f) && (((Hero *)D_001A4BE0)->f[0xF8/4] > 0.0f)) || (((Hero *)D_001A4BE0)->h[0xA7C/2] != 0))) {
            ((Hero *)D_001A4BE0)->h[0xA7E/2] = 0;
            yaw_or_ticks = sqrt_asm(((Hero *)D_001A4BE0)->f[0xA60/4] / ((Hero *)D_001A4BE0)->f[0xA70/4]) * 3.1415927f;
            swing_anim_phase = ((Hero *)D_001A4BE0)->h[0xA7C/2];
            if (swing_anim_phase != 0) {
                swinging_forward = swing_anim_phase == 1;
            } else {
                *(u128_t *)vec_d = ((Hero *)D_001A4BE0)->q[0x110/16];
                swinging_forward = func_L01_004F05F0((s32)vec_d) > 0.0f;
            }
            if (swinging_forward != 0) {
                if ((*(u8 *)((u8 *)hero_moby + 0x43)) != 0x30) {
                    func_L01_0050FB40(0x30, 6, 14.0f);
                    ((Hero *)D_001A4BE0)->h[0xA7C/2] = 1;
                } else if (*(u8 *)((u8 *)((Hero *)D_001A4BE0)->ptr[0x25C0/4] + 0x42) == *(u8 *)((u8 *)((Hero *)D_001A4BE0)->ptr[0x25C0/4] + 0x43)) {
                    func_L01_004E5030(42.0f, yaw_or_ticks, 0.5f, -1.0f);
                    ((Hero *)D_001A4BE0)->h[0xA7C/2] = 0;
                }
            } else if ((*(u8 *)((u8 *)hero_moby + 0x43)) != 0x30) {
                func_L01_0050FB40(0x30, 0x15, 7.0f);
                ((Hero *)D_001A4BE0)->h[0xA7C/2] = 2;
            } else if (*(u8 *)((u8 *)((Hero *)D_001A4BE0)->ptr[0x25C0/4] + 0x42) == *(u8 *)((u8 *)((Hero *)D_001A4BE0)->ptr[0x25C0/4] + 0x43)) {
                func_L01_004E5030(12.0f, yaw_or_ticks, 0.5f, -1.0f);
                ((Hero *)D_001A4BE0)->h[0xA7C/2] = 0;
            }
        }
        }
        break;
    case 0x14:
        {
        s32 hit;
        s32 contact;
        s32 rise_end_tick;
        s32 jump_ticks;
        f32 new_up_speed;
        f32 goal_distance;
        f32 rise;
        f32 up_speed;
        f32 cap;
        if ((((Hero *)D_001A4BE0)->i[0xC0C/4] != 0) || (((Hero *)D_001A4BE0)->f[0xC18/4] < (f32) D_L02_002F3D10[((Hero *)D_001A4BE0)->h[0xBDC/2]].w[0x18/4])) {
            ((Hero *)D_001A4BE0)->c[0x1219] = 2;
        }
        ((Hero *)D_001A4BE0)->f[0x1B0/4] = 0.0f;
        if (((Hero *)D_001A4BE0)->b[0x1474] != 0) {
            if (((Hero *)D_001A4BE0)->i[0xBC4/4] != 0) {
                f32 planar_distance = func_0038CF38((s32)(D_001A4BE0 + 0x80), ((Hero *)D_001A4BE0)->i[0xBC4/4] + 0x10);
                contact = 0;
                if ((((Hero *)D_001A4BE0)->b[0x1478] != 0) || (((Hero *)D_001A4BE0)->b[0x147D] != 0) || (((Hero *)D_001A4BE0)->b[0x1477] != 0)) {
                    contact = 1;
                }
                if (((planar_distance > 2.0f) && (planar_distance < 5.0f)) || (contact != 0)) {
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
            hit = 0;
            if ((((Hero *)D_001A4BE0)->b[0x1478] != 0) || (((Hero *)D_001A4BE0)->b[0x1477] != 0) || (((Hero *)D_001A4BE0)->b[0x147D] != 0) || (((Hero *)D_001A4BE0)->f[0x33C/4] > 4.0f)) {
                hit = 1;
            }
            if (((Hero *)D_001A4BE0)->i[0xBC4/4] != 0) {
                vec_sub_ab((V4 *)vec_a, (V4 *)(((Hero *)D_001A4BE0)->i[0xBC4/4] + 0x10), (V4 *)(D_001A4BE0 + 0x80));
                goal_distance = func_L01_00511408((s32)vec_a);
                if (((goal_distance > 2.0f) && (goal_distance < 5.0f)) || (hit != 0)) {
                    ((Hero *)D_001A4BE0)->f[0x1B0/4] = 0.09f;
                }
                func_L01_004EF128(0.010000001f, 0.010000001f);
                func_0038CF68((s32)vec_b, (s32)D_001A4BE0, ((Hero *)D_001A4BE0)->f[0x1B4/4]);
                func_L01_00511588((s32)(D_001A4BE0 + 0xF0), (s32)(D_001A4BE0 + 0xF0), 0.0f);
                vec_add_ab((V4 *)(D_001A4BE0 + 0xF0), (V4 *)(D_001A4BE0 + 0xF0), (V4 *)vec_b);
            } else {
                if ((hit != 0) && (((Hero *)D_001A4BE0)->i[0x1B8/4] < 0x3A)) {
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
        rise = 0.15400001f;
        if (((Hero *)D_001A4BE0)->f[0x33C/4] > 2.25f) {
            rise = 0.07700001f;
        } else if (((Hero *)D_001A4BE0)->f[0x33C/4] > 1.8f) {
            rise = 0.10780001f;
        }
        if ((((Hero *)D_001A4BE0)->i[0xC0C/4] == 0) && (((Hero *)D_001A4BE0)->f[0xC18/4] > 23.5f) && (((Hero *)D_001A4BE0)->f[0x118/4] < 0.0f) && (((Hero *)D_001A4BE0)->h[0x36E/2] != 0)) {
            *(u128_t *)(vec_a) = *(u128_t *)(&((Hero *)D_001A4BE0)->q[0x80/16]);
            func_L01_00511158((s32)vec_a, (s32)vec_a, -0.5f);
            func_0038CF68((s32)work_mtx, (s32)D_001A4BE0, 2.0f);
            func_L01_00446760((s32)vec_b, (s32)((Hero *)D_001A4BE0)->ptr[0x25C0/4], 0x10000, 2.0f, (s32)work_mtx);
            vec_b[3] = 5627.925f;
            (*(u8*)((u8*)vec_c+9)) = 1;
            (*(u16*)((u8*)vec_c+10)) = 0x47;
            (*(u8*)((u8*)vec_c+8)) = 0;
            func_003D4D00((s32)vec_a, 0x10, 0.4f, (s32)((Hero *)D_001A4BE0)->ptr[0x25C0/4], (s32)vec_b);
        }
        if (func_L01_004EE7F8(25.7f) != 0) {
            func_L01_003F1F20(0x19, 0);
            ((Hero *)D_001A4BE0)->h[0x1FA/2] = 0x2A;
            if (D_00142CBA[0] != 0) {
                ((Hero *)D_L02_001E1300)->i[0x2C/4] = 0;
                ((Hero *)D_L02_001E1300)->i[0x48/4] = 0x19;
                ((Hero *)D_001A4BE0)->h[0x224/2] = 0x1D;
                ((Hero *)D_L02_001E1300)->f[0x40/4] = 0.1f;
            }
        }
        rise_end_tick = 0xC;
        jump_ticks = ((Hero *)D_001A4BE0)->i[0x1B8/4];
        if (jump_ticks < 7) {
            up_speed = func_L01_005114B0((s32)(D_001A4BE0 + 0xF0));
            new_up_speed = up_speed;
            func_003C4138((s32)&new_up_speed, rise, 0.060000002f);
            func_L01_00511508((s32)(D_001A4BE0 + 0xF0), (s32)(D_001A4BE0 + 0xF0), new_up_speed);
        } else if (jump_ticks > rise_end_tick) {
            func_L01_00510F08((s32)(D_001A4BE0 + 0xF0), (s32)(D_001A4BE0 + 0xF0), 0.052f);
            if (func_L01_005114B0((s32)(D_001A4BE0 + 0xF0)) < 0.0f) {
                ((Hero *)D_001A4BE0)->f[0xBE0/4] = 1.0f;
            }
            cap = -0.74000007f;
            if (D_L02_001D673C != 0) {
                cap = -1.4000001f;
            }
            if (func_L01_005114B0((s32)(D_001A4BE0 + 0xF0)) < cap) {
                func_L01_00511508((s32)(D_001A4BE0 + 0xF0), (s32)(D_001A4BE0 + 0xF0), cap);
            }
        }
        }
        break;
    case 0x15:
    case 0x88:
        {
        s32 near;
        s32 go;
        f32 yaw_delta;
        f32 yaw_distance;
        s32 held_item;
        ((Hero *)D_001A4BE0)->f[0x1B0/4] = 0.0f;
        if ((((Hero *)D_001A4BE0)->i[0xC0C/4] != 0) || (((Hero *)D_001A4BE0)->f[0xC18/4] < (f32) D_L02_002F3D10[((Hero *)D_001A4BE0)->h[0xBDC/2]].w[0x18/4])) {
            ((Hero *)D_001A4BE0)->c[0x1219] = 2;
        }
        go = (((Hero *)D_001A4BE0)->i[0x25D0/4] == 1) && (((Hero *)D_001A4BE0)->i[0x25D8/4] >= 0x12);
        if (go == 0) {
            if ((((Hero *)D_001A4BE0)->i[0xBC8/4] != 0) || (((Hero *)D_001A4BE0)->i[0xBC4/4] != 0)) {
                near = 0;
                if (((Hero *)D_001A4BE0)->b[0x25F4] != 0) {
                    yaw_delta = func_L01_004F4E20((s32)(D_001A4BE0 + 0xBA0), 0);
                    yaw_distance = func_L01_004F4E20((s32)(D_001A4BE0 + 0xBA0), 1);
                } else {
                    yaw_delta = func_0038DB00(((Hero *)D_001A4BE0)->f[0xBCC/4], ((Hero *)D_001A4BE0)->f[0x98/4]);
                    yaw_distance = func_L01_004485E0(1, ((Hero *)D_001A4BE0)->f[0xBCC/4], ((Hero *)D_001A4BE0)->f[0x98/4]);
                }
                if (yaw_distance < 4.363323f) {
                    near = 1;
                }
                if (yaw_delta > 0.0f) {
                    ((Hero *)D_001A4BE0)->f[0xC00/4] = 1.0f / (yaw_distance + 1.0f);
                }
                ((Hero *)D_001A4BE0)->f[0x1A0/4] = ((Hero *)D_001A4BE0)->f[0xBCC/4];
                *(u128_t *)(&((Hero *)D_001A4BE0)->q[0x190/16]) = *(u128_t *)(&((Hero *)D_001A4BE0)->q[0xBA0/16]);
                if (near != 0) {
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
                f32 push = 0.026f;
                ((Hero *)D_001A4BE0)->f[0xF0/4] += func_0038D098(((Hero *)D_001A4BE0)->f[0x98/4]) * push;
                ((Hero *)D_001A4BE0)->f[0xF4/4] += func_0038D0B0(((Hero *)D_001A4BE0)->f[0x98/4]) * push;
                ((Hero *)D_001A4BE0)->q[0x140/16] = ((Hero *)D_001A4BE0)->q[0xF0/16];
            }
            if (((Hero *)D_001A4BE0)->u[0x25C4/4] == 0x15) {
            held_item = ((Hero *)D_001A4BE0)->i[0x1228/4];
            if ((held_item == 0x7F) && (func_L01_005119E0(-1) != 0)) {
                func_L01_004F5AE8();
            } else if ((held_item == 0x7F) && (((Hero *)D_001A4BE0)->i[0x1228/4] == held_item) && (func_L01_005119E0(-1) == 0)) {
                func_L02_004D36C0(0, 1);
            } else {
                func_L01_004F5810();
            }
            }
        }
        if (((Hero *)D_001A4BE0)->b[0x1474] != 0) {
            if (func_L01_004EE7F8(84.0f) != 0) {
                f32 back_yaw = func_0038DAB8(((Hero *)D_001A4BE0)->f[0x98/4], 3.1415927f);
                f32 back_push = 0.050000004f;
                if (D_001D52FC->i[0x1A0/4] & func_003A3BB8(8, 0)) {
                    back_push = 0.060000002f;
                }
                ((Hero *)D_001A4BE0)->f[0xF0/4] += func_0038D098(back_yaw) * back_push;
                ((Hero *)D_001A4BE0)->f[0xF4/4] += func_0038D0B0(back_yaw) * back_push;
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
        Rec2C *attack_record;
        s32 target_moby;
        f32 target_gap;
        f32 gap_window;
        f32 reach;
        f32 max_boost;
        f32 boost;
        f32 yaw_diff;
        f32 gap_error;
        s32 should_aim;
        if ((((Hero *)D_001A4BE0)->i[0xC0C/4] != 0) || (((Hero *)D_001A4BE0)->f[0xC18/4] < (f32) D_L02_002F3D10[((Hero *)D_001A4BE0)->h[0xBDC/2]].w[0x20/4])) {
            ((Hero *)D_001A4BE0)->c[0x1219] = 2;
        }
        if (((Hero *)D_001A4BE0)->b[0x1474] != 0) {
            func_L01_004F47F0();
            break;
        }
        target_moby = ((Hero *)D_001A4BE0)->i[0xBC4/4];
        ((Hero *)D_001A4BE0)->f[0x1B0/4] = 0.0f;
        attack_record = &D_L02_002F3D10[((Hero *)D_001A4BE0)->h[0xBDC/2]];
        if ((target_moby != 0) && (((Hero *)D_001A4BE0)->i[0x1B8/4] < 3)) {
            target_gap = func_0038CF38(target_moby + 0x10, (s32)D_001A4BE0 + 0x80);
            if (D_L02_001D673C != 0) {
                target_gap = func_0038CF00(((Hero *)D_001A4BE0)->i[0xBC4/4] + 0x10, (s32)D_001A4BE0 + 0x80);
            }
            target_gap = target_gap - 0.5f;
            if (target_gap < 0.0f) {
                target_gap = 0.0f;
            }
            if (attack_record->w[1] == 0) {
                reach = 0.75f;
                gap_window = 0.8f;
                max_boost = 4.0f;
            } else if (attack_record->w[1] == 1) {
                reach = 0.6f;
                gap_window = 1.7f;
                max_boost = 4.0f;
            } else {
                reach = 1.3f;
                gap_window = 1.7f;
                max_boost = 1.9f;
            }
            if (((Hero *)D_001A4BE0)->i[0x234/4] != 0) {
                gap_window *= 3.0f;
            }
            gap_error = target_gap - reach;
            if (fabs_asm(gap_error) < gap_window + 3.0f) {
                boost = gap_error / 0.9f;
                if (boost > max_boost) {
                    boost = max_boost;
                }
                if (((Hero *)D_001A4BE0)->i[0x234/4] != 0) {
                    boost *= 2.5f;
                }
                if (boost > 1.0f) {
                    ((Hero *)D_001A4BE0)->f[0xBD4/4] = boost;
                }
            }
        }
        switch (attack_record->w[1]) {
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
                yaw_diff = func_L01_004F4E20((s32)D_001A4BE0 + 0xBA0, 0);
            } else {
                yaw_diff = func_0038DB00(((Hero *)D_001A4BE0)->f[0xBCC/4], ((Hero *)D_001A4BE0)->f[0x98/4]);
            }
            boost = fabs_asm(yaw_diff);
            if ((attack_record->w[1] == 1) && (yaw_diff > 0.0f)) {
                ((Hero *)D_001A4BE0)->f[0xC00/4] = 1.0f / (boost + 1.0f);
            }
            ((Hero *)D_001A4BE0)->f[0x1A0/4] = ((Hero *)D_001A4BE0)->f[0xBCC/4];
            *(u128_t *)(&((Hero *)D_001A4BE0)->q[0x190/16]) = *(u128_t *)(&((Hero *)D_001A4BE0)->q[0xBA0/16]);
            func_L01_004EEDD0(0, 0.072000004f, 0.28800002f, 0.3385939f);
        } else {
            should_aim = 1;
            if ((attack_record->w[1] == 1) && (((Hero *)D_001A4BE0)->i[0xC0C/4] == 0) && (((Hero *)D_001A4BE0)->f[0xC18/4] > 7.0f)) {
                should_aim = 0;
            }
            if (should_aim != 0) {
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
        if (D_L02_001D673C != 0) {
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
    case 0x2:
    case 0x75:
        {
        s32 flag;
        f32 new_speed;
        f32 first_stick_angle;
        f32 scale;
        f32 speed_cap;
        f32 decel_rate;
        f32 abs_turn;
        f32 abs_turn_now;
        f32 turn_scale;
        f32 slow_turn_scale;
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
            first_stick_angle = func_L01_00460818(1, 0);
            if (func_0038DBA0(first_stick_angle, func_L01_00460818(7, 0)) > 1.9198622f) {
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
            (*(u128_t*)vec_a) = ((Hero *)D_001A4BE0)->q[0x9E0/16];
            new_speed = ((Hero *)D_001A4BE0)->f[0x1B0/4] + func_L01_004F05F0((s32)vec_a);
            ((Hero *)D_001A4BE0)->f[0x1B0/4] = new_speed;
            if (new_speed < 0.014f) {
                ((Hero *)D_001A4BE0)->f[0x1B0/4] = 0.014f;
            }
            qzero((V4 *)(D_001A4BE0 + 0x9E0));
        }
        scale = 1.0f;
        if ((((Hero *)D_001A4BE0)->h[0x1434/2] != 0) || ((((Hero *)D_001A4BE0)->i[0x16B0/4] == 1) && (func_L01_004606E8(0x28, 2, 0, 0) != 0))) {
            func_L01_004EE400();
        } else {
            ((Hero *)D_001A4BE0)->f[0x1438/4] = ((Hero *)D_001A4BE0)->f[0x98/4];
            *(u128_t *)(&((Hero *)D_001A4BE0)->q[0x1420/16]) = *(u128_t *)(&((Hero *)D_001A4BE0)->q[0x0/16]);
            if ((((Hero *)D_001A4BE0)->i[0x25C8/4] == 1) && (((Hero *)D_001A4BE0)->b[0x3EF] == 0) && (((Hero *)D_001A4BE0)->b[0x25EB] == 0)) {
                func_L01_004EEDD0(0, 0.053280003f, 0.1872f, 0.2443461f);
            } else {
                abs_turn = fabs_asm(((Hero *)D_001A4BE0)->f[0x1A8/4]);
                if (((((Hero *)D_001A4BE0)->f[0x2838/4] < 0.9f) || ((((Hero *)D_001A4BE0)->b[0x25EB] != 0) && (((Hero *)D_001A4BE0)->b[0x3EF] == 0))) && (abs_turn > 0.7853982f)) {
                    scale = 0.0f;
                }
                func_L01_004EEEC0();
            }
        }
        func_L01_004F2E68();
        func_L01_004F3F40();
        if (((Hero *)D_001A4BE0)->b[0x3EF] != 0) {
            speed_cap = 0.12340001f - fabs_asm(((Hero *)D_001A4BE0)->f[0x1A8/4]) * 0.11000001f / 3.1415927f;
            if (speed_cap < 0.0f) {
                speed_cap = 0.0f;
            }
            if (speed_cap < ((Hero *)D_001A4BE0)->f[0x1B0/4]) {
                ((Hero *)D_001A4BE0)->f[0x1B0/4] = speed_cap;
            }
        }
        accel = scale * 0.014800001f;
        decel_rate = 0.012f;
        if (((Hero *)D_001A4BE0)->b[0x3EF] != 0) {
            turn_scale = 2.6179938f - ((Hero *)D_001A4BE0)->f[0x1A8/4];
            if (turn_scale > 1.0f) {
                turn_scale = 1.0f;
            }
            if (turn_scale < 0.2f) {
                turn_scale = 0.2f;
            }
            decel_rate = 0.0068000006f;
            ((Hero *)D_001A4BE0)->f[0x1B0/4] = ((Hero *)D_001A4BE0)->f[0x1B0/4] * turn_scale;
        }
        abs_turn_now = fabs_asm(((Hero *)D_001A4BE0)->f[0x1A8/4]);
        if ((((Hero *)D_001A4BE0)->f[0x2838/4] < 0.75f) && (abs_turn_now > 0.61086524f)) {
            slow_turn_scale = 1.0f - abs_turn_now * 0.4f;
            if (slow_turn_scale < 0.0f) {
                slow_turn_scale = 0.0f;
            }
            ((Hero *)D_001A4BE0)->f[0x1B0/4] = ((Hero *)D_001A4BE0)->f[0x1B0/4] * slow_turn_scale;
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
        func_L02_004C4938(0);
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
        s32 elapsed_state_ticks;
        s32 tilt_ramp_ticks;
        s32 hit_count;
        s32 hit_index;
        f32 lean;
        func_L01_004F4F18(4, (s32) ((Hero *)D_001A4BE0)->ptr[0x25C0/4], 0xD);
        func_L01_003F1F20(0x16, 0);
        func_L01_004EE850(1.0f, 0);
        ((Hero *)D_001A4BE0)->f[0x1B0/4] = 0.23000002f;
        func_L01_004E4F30((s32)vec_a, (s32) (D_001A4BE0 + 0x970), 0.24480002f);
        tilt = ((Hero *)D_001A4BE0)->f[0x2838/4] * 0.024434611f * vec_a[0];
        if ((D_L02_001D673C == 0) && (((Hero *)D_001A4BE0)->i[0x1B8/4] < 0x32)) {
            ((Hero *)D_001A4BE0)->f[0x1B0/4] = 0.6f;
        }
        elapsed_state_ticks = ((Hero *)D_001A4BE0)->i[0x1B8/4];
        tilt_ramp_ticks = 0x2A;
        if (elapsed_state_ticks < tilt_ramp_ticks) {
            tilt *= (f32)elapsed_state_ticks / (f32)tilt_ramp_ticks;
        }
        if ((elapsed_state_ticks >= 0x12) && (func_L01_004F52E0(2.5f, 0.0f, 1.5f) != 0)) {
            ((Hero *)D_001A4BE0)->i[0x984/4] = 1;
        }
        if (((Hero *)D_001A4BE0)->f[0x2838/4] > 0.2f) {
            func_L01_004EEC98(0.0f, 0.0f, tilt);
        }
        func_L01_004EF128(0.040000003f, 0.006f);
        func_L01_004EF178(99999.0f);
        if (D_L02_001D673C != 0) {
            *(u128_t *)(vec_b) = *(u128_t *)(&((Hero *)D_001A4BE0)->q[0x2F0/16]);
            func_L01_00511158((s32)vec_b, (s32)vec_b, 0.17f);
            func_L01_00448340((s32) (D_001A4BE0 + 0x80), (s32)vec_b, (s32) (D_001A4BE0 + 0x980), 0.057600003f, 0.43200004f, 0.15f);
        } else {
            func_L01_004482A0((s32) (D_001A4BE0 + 0x88), (s32) (D_001A4BE0 + 0x980), ((Hero *)D_001A4BE0)->f[0x338/4] + 0.17f, 0.057600003f, 0.43200004f, 0.15f);
        }
        func_0038CE20((s32)vec_b, (s32)(D_001A4BE0 + 0x110), 3.0f);
        vec_add_ab((V4 *)vec_b, (V4 *)vec_b, (V4 *)(D_001A4BE0 + 0xE0));
        hit_count = func_003D4D00((s32)vec_b, 0, 0.57f, (s32) ((Hero *)D_001A4BE0)->ptr[0x25C0/4], 0);
        if (hit_count != 0) {
            func_0038CE20((s32)vec_c, (s32)(D_001A4BE0 + 0x110), 7.0f);
            for (hit_index = 0; hit_index < hit_count; hit_index++) {
                if (func_003C4B50(((s32 *)D_L02_001EC0C0)[hit_index]) != 0) {
                    func_L01_00446A70(((s32 *)D_L02_001EC0C0)[hit_index], (s32) ((Hero *)D_001A4BE0)->ptr[0x25C0/4], 0x10000, (s32) (D_001A4BE0 + 0x80), (s32)vec_c, 1.0f);
                }
            }
        }
        func_L01_004E6390(0.024480002f, 0.43200004f);
        func_L01_004E63C0(0.036000002f, 0.43200004f);
        func_L01_004E63D8(0.0432f, 0.38880002f);
        lean = tilt * 27.0f;
        if (lean > 1.7f) {
            lean = 1.7f;
        } else if (lean < -1.7f) {
            lean = -1.7f;
        }
        ((Hero *)D_L02_002F1F80)->f[0x60/4] = -lean;
        ((Hero *)D_L02_002F1F80)->f[0x278/4] = lean * 0.5f;
        ((Hero *)D_L02_002F1F80)->f[0x1C8/4] = lean * 0.5f;
        }
        break;
    case 0x2E:
        func_L01_004F47F0();
        if (!((((Hero *)D_001A4BE0)->h[0x1434/2] != 0) || ((((Hero *)D_001A4BE0)->i[0x16B0/4] == 1) && (func_L01_004606E8(0x28, 2, 0, 0) != 0)))) {
            f32 damping;
            f32 gain;
            f32 turn_lean;
            f32 slope_yaw;
            f32 lean_amount;
            damping = 0.2f;
            gain = 0.04f;
            func_L01_004E6390(gain, damping);
            func_L01_004E63A8(gain, damping);
            func_L01_004E63C0(gain, damping);
            func_L01_004E63D8(0.02f, damping);
            if ((*(u8 *)((u8 *)hero_moby + 0x43)) == 0x32) {
                turn_lean = ((Hero *)D_001A4BE0)->f[0x1A8/4];
                if (turn_lean > 1.4f) {
                    turn_lean = 1.4f;
                } else if (turn_lean < -1.4f) {
                    turn_lean = -1.4f;
                }
                ((Hero *)D_L02_002F1F80)->f[0x60/4] = turn_lean * -0.14f;
                ((Hero *)D_L02_002F1F80)->f[0x118/4] = turn_lean * 0.3f;
                ((Hero *)D_L02_002F1F80)->f[0x1C0/4] = turn_lean * -0.22f;
                ((Hero *)D_L02_002F1F80)->f[0x278/4] = turn_lean * 0.4f;
                ((Hero *)D_L02_002F1F80)->f[0x274/4] = fabs_asm(turn_lean) * -0.09f;
                ((Hero *)D_L02_002F1F80)->f[0x270/4] = fabs_asm(turn_lean) * 0.08f;
            } else if ((*(u8 *)((u8 *)hero_moby + 0x43)) == 0x54) {
                slope_yaw = func_0038DAB8(func_0038DB00(func_0038D160(((Hero *)D_001A4BE0)->f[0x110/4], ((Hero *)D_001A4BE0)->f[0x114/4]), ((Hero *)D_001A4BE0)->f[0x98/4]), 3.1415927f);
                lean_amount = ((Hero *)D_001A4BE0)->f[0x174/4] / 0.060000002f * 0.34906584f;
                if (lean_amount > 0.43633232f) {
                    lean_amount = 0.43633232f;
                }
                {
                f32 lean_pitch = func_0038D098(slope_yaw) * lean_amount;
                f32 lean_roll = -func_0038D0B0(slope_yaw) * lean_amount;
                ((Hero *)D_L02_002F1F80)->f[0x114/4] = lean_pitch;
                ((Hero *)D_L02_002F1F80)->f[0x110/4] = lean_roll;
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
    /* Riding a spline, probably a grind rail: the hero is steered to a point moving along it. */
    case 0x76:
        {
        s32 next_node;
        f32 spray_angle;
        f32 spray_radius;
        f32 offset_length;
        f32 offset_spring;
        func_L01_004E9090((s32)vec_a);
        if ((*(u8 *)((u8 *)((Hero *)D_001A4BE0)->ptr[0x25C0/4] + 0x43)) == 0x53) {
            if (D_001D545C != 2) {
                func_L01_004F4F18(0, (s32)((Hero *)D_001A4BE0)->ptr[0x25C0/4], 0);
            } else {
                func_L01_004F4F18(0, (s32)((Hero *)D_001A4BE0)->ptr[0x25C0/4], 0x17);
            }
            if (D_L02_001DE4C0 & 1) {
                *(u128_t *)vec_b = *(u128_t *)vec_a;
                func_0038CE20((s32)vec_c, (s32)(D_001A4BE0 + 0x110), 0.4f);
                spray_angle = func_0038DAB8(((Hero *)D_001A4BE0)->f[0x6B0/4], func_L01_00443A18(0.0f, 0.5235988f));
                spray_radius = func_003824E0(0.0f, 0.080000006f);
                vec_c[0] += func_0038D098(spray_angle) * spray_radius;
                vec_c[1] += func_0038D0B0(spray_angle) * spray_radius;
                vec_c[2] = func_003824E0(0.060000002f, 0.10000001f);
                vec_c[3] = -0.014f;
                func_L01_00466F50((s32)vec_b, (s32)vec_c, 0, -1.0f, 0.0f);
            }
        }
        func_L01_00476B98(((Hero *)D_001A4BE0)->i[0x690/4], (s32)vec_a, (s32)(D_001A4BE0 + 0x670), (s32)(D_001A4BE0 + 0x694), (s32)(D_001A4BE0 + 0x698), ((Hero *)D_001A4BE0)->i[0x6AC/4], 999.0f, 8.0f, 2.5f);
        if (((Hero *)D_001A4BE0)->i[0x6A0/4] != 0) {
            ((Hero *)D_001A4BE0)->i[0x6A0/4]++;
            *(u128_t *)(D_001A4BE0 + 0xF0) = *(u128_t *)(D_001A4BE0 + 0x120);
            ((Hero *)D_001A4BE0)->f[0xF8/4] = ((Hero *)D_001A4BE0)->f[0xF8/4] - 0.0088f;
            break;
        }
        func_L01_00476498(((Hero *)D_001A4BE0)->i[0x690/4], (s32)vec_b, (s32)(D_001A4BE0 + 0x694), (s32)(D_001A4BE0 + 0x698), ((Hero *)D_001A4BE0)->f[0x6A4/4], ((Hero *)D_001A4BE0)->i[0x6AC/4]);
        next_node = func_L01_00476440(((Hero *)D_001A4BE0)->i[0x690/4], ((Hero *)D_001A4BE0)->i[0x694/4], 1, ((Hero *)D_001A4BE0)->i[0x6AC/4]);
        vec_sub_ba((V4 *)vec_c, (V4 *)((u8 *)((Hero *)D_001A4BE0)->i[0x690/4] + next_node * 16 + 0x10), (V4 *)vec_b);
        if (func_0038CEA8((s32)vec_c) < 0.001f) {
            if (((Hero *)D_001A4BE0)->i[0x694/4] == next_node) {
                ((Hero *)D_001A4BE0)->i[0x6A0/4] = 1;
                break;
            }
        } else {
            ((Hero *)D_001A4BE0)->f[0x6B0/4] = func_0038D160(vec_c[0], vec_c[1]);
            ((Hero *)D_001A4BE0)->f[0x6B4/4] = func_0038D160(func_0038CED8((s32)vec_c), vec_c[2]);
        }
        *(u128_t *)(D_001A4BE0 + 0x680) = *(u128_t *)vec_c;
        ((Hero *)D_001A4BE0)->q[0x190/16] = *(u128_t *)vec_c;
        ((Hero *)D_001A4BE0)->f[0x1A0/4] = ((Hero *)D_001A4BE0)->f[0x6B0/4];
        func_L01_004EEDD0(0, 0.02592f, 0.28800002f, 0.12915437f);
        func_003C4138((s32)(D_001A4BE0 + 0x6A4), 0.28000003f, 0.0036000002f);
        vec_sub_ab((V4 *)(D_001A4BE0 + 0xF0), (V4 *)vec_b, (V4 *)(D_001A4BE0 + 0x670));
        vec_sub_ba((V4 *)vec_c, (V4 *)(D_001A4BE0 + 0x670), (V4 *)vec_a);
        offset_spring = -func_0038CEA8((s32)vec_c);
        func_L01_004482A0((s32)&offset_spring, (s32)(D_001A4BE0 + 0x6B8), 0.0f, 0.072000004f, 0.43200004f, 0.20000002f);
        offset_length = func_0038CEA8((s32)vec_c);
        if (offset_length < ((Hero *)D_001A4BE0)->f[0x6B8/4]) {
            ((Hero *)D_001A4BE0)->f[0x6B8/4] = offset_length;
        }
        if (((Hero *)D_001A4BE0)->f[0x6B8/4] < offset_length) {
            func_0038CF68((s32)vec_c, (s32)vec_c, ((Hero *)D_001A4BE0)->f[0x6B8/4]);
        }
        vec_add_ab((V4 *)(D_001A4BE0 + 0x80), (V4 *)(D_001A4BE0 + 0x80), (V4 *)vec_c);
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
    case 0x19:
    case 0x1A:
        {
        vec_sub_ba((V4 *)(D_001A4BE0 + 0x190), (V4 *)(D_001A4BE0 + 0x510), (V4 *)(D_001A4BE0 + 0x500));
        ((Hero *)D_001A4BE0)->f[0x1A0/4] = func_0038D160(((Hero *)D_001A4BE0)->f[0x190/4], ((Hero *)D_001A4BE0)->f[0x194/4]);
        func_L01_004EEDD0(0, 0.028800001f, 0.28800002f, 0.09424779f);
        vec_sub_ab((V4 *)(&work_mtx[8]), (V4 *)(D_001A4BE0 + 0x510), (V4 *)(D_001A4BE0 + 0x500));
        qzero((V4 *)(D_001A4BE0 + 0xF0));
        if (((Hero *)D_001A4BE0)->u[0x25C4/4] == 0x19) {
            func_0038CE90((s32)work_mtx, (s32)D_001A4BE0 + 0x2E0, (s32)(&work_mtx[8]));
        } else {
            func_0038CE90((s32)work_mtx, (s32)(&work_mtx[8]), (s32)D_001A4BE0 + 0x2E0);
        }
        func_0038CF68((s32)work_mtx, (s32)work_mtx, 0.2f);
        vec_add_ba((V4 *)(&work_mtx[4]), (V4 *)(D_001A4BE0 + 0x80), (V4 *)work_mtx);
        if (func_L02_004BDFD8((s32)D_001A4BE0 + 0x80, (s32)D_001A4BE0 + 0x90, 0) == 0) {
            break;
        }
        if (func_L02_004BDFD8((s32)(&work_mtx[4]), (s32)D_001A4BE0 + 0x90, (s32)vec_a) != 0) {
            vec_sub_ba((V4 *)(D_001A4BE0 + 0xF0), (V4 *)vec_a, (V4 *)(D_001A4BE0 + 0x80));
            func_0038CF68((s32)D_001A4BE0 + 0xF0, (s32)D_001A4BE0 + 0xF0, D_L02_001DA480[(s32)((Hero *)D_001A4BE0)->f[0xC18/4]] * 0.5f);
        }
        }
        break;
    case 0x7B:
        ((Hero *)D_001A4BE0)->f[0x1A0/4] = ((Hero *)D_001A4BE0)->f[0x34C/4];
        ((Hero *)D_001A4BE0)->f[0x1B0/4] = 0.11000001f;
        func_L01_004F1220(0.010000001f);
        func_L01_00510F08((s32)D_001A4BE0 + 0xF0, (s32)D_001A4BE0 + 0x130, 0.0072000003f);
        break;
    case 0x6:
    case 0x2C:
        if (((Hero *)D_001A4BE0)->u[0x25C4/4] == 0x2C) {
            f32 tip_angle;
            tip_angle = 0.0f;
            if (((Hero *)D_001A4BE0)->f[0x33C/4] > 4.0f) {
                tip_angle = 0.43633232f;
            }
            *(u128_t *)vec_a = ((Hero *)D_001A4BE0)->q[0x90/16];
            func_L01_00448728((s32)&vec_a[1], tip_angle, (s32)(D_001A4BE0 + 0xA4), 0.028800001f, 0.43200004f, 0.05235988f, 0);
            func_L01_00448728((s32)vec_a, 0.0f, (s32)(D_001A4BE0 + 0xA0), 0.028800001f, 0.43200004f, 0.05235988f, 0);
            func_L01_004E5290(((Hero *)D_001A4BE0)->f[0xA0/4], ((Hero *)D_001A4BE0)->f[0xA4/4], 0.0f);
            if (((Hero *)D_001A4BE0)->f[0x33C/4] > 1.0f) {
                ((Hero *)D_001A4BE0)->i[0x25C8/4] = 1;
            }
        }
        func_L01_004EEBA8();
        if (((Hero *)D_001A4BE0)->h[0x1E0/2] == 0) {
            func_L02_004C7118();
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
        f32 body_lean;
        f32 stick_lean;
        f32 tB0;
        f32 yaw_offset;
        f32 spring_gain;
        f32 spring_damping;
        f32 saved_yaw;
        spring_damping = 0.25f;
        func_L01_004EE850(0.16000001f, 0);
        spring_gain = 0.015f;
        saved_yaw = ((Hero *)D_001A4BE0)->f[0x1A0/4];
        ((Hero *)D_001A4BE0)->f[0x1A0/4] = ((Hero *)D_L02_001E1318)->f[0];
        func_L01_004EEDD0(0, 0.011520001f, 0.43200004f, 0.08726647f);
        ((Hero *)D_001A4BE0)->f[0x1A0/4] = saved_yaw;
        func_L01_004F1220(0.006f);
        func_L01_004E6390(0.017f, 0.33f);
        func_L01_004E63A8(spring_gain, spring_damping);
        func_L01_004E63C0(spring_gain, spring_damping);
        func_L01_004E63D8(0.008f, spring_damping);
        body_lean = ((Hero *)D_001A4BE0)->f[0x1A8/4] * 0.7f;
        if (body_lean > 1.2f) {
            body_lean = 1.2f;
        } else if (body_lean < -1.2f) {
            body_lean = -1.2f;
        }
        ((Hero *)D_L02_002F1F80)->f[0x60/4] = -body_lean * 0.52f;
        if (((Hero *)D_L02_002F1F80)->f[0x60/4] > 0.28f) {
            ((Hero *)D_L02_002F1F80)->f[0x60/4] = 0.28f;
        } else if (((Hero *)D_L02_002F1F80)->f[0x60/4] < -0.28f) {
            ((Hero *)D_L02_002F1F80)->f[0x60/4] = -0.28f;
        }
        ((Hero *)D_L02_002F1F80)->f[0x278/4] = body_lean * 1.2f;
        ((Hero *)D_L02_002F1F80)->f[0x118/4] = body_lean * 0.58f;
        ((Hero *)D_L02_002F1F80)->f[0x1C0/4] = body_lean * -0.28f;
        if (((Hero *)D_L02_002F1F80)->f[0x278/4] > 0.6f) {
            ((Hero *)D_L02_002F1F80)->f[0x278/4] = 0.6f;
        } else if (((Hero *)D_L02_002F1F80)->f[0x278/4] < -0.6f) {
            ((Hero *)D_L02_002F1F80)->f[0x278/4] = -0.6f;
        }
        ((Hero *)D_L02_002F1F80)->f[0x270/4] = fabs_asm(body_lean) * 0.16f;
        ((Hero *)D_L02_002F1F80)->f[0x64/4] = func_0038DAB8(((Hero *)D_L02_002F1F80)->f[0x64/4], -0.12217305f);
        if (((Hero *)D_001A4BE0)->f[0x2838/4] > 0.1f) {
            yaw_offset = func_0038DB00(((Hero *)D_001A4BE0)->f[0x1A0/4], ((Hero *)D_001A4BE0)->f[0x98/4]);
            stick_lean = ((Hero *)D_001A4BE0)->f[0x2838/4] * 0.61086524f;
            ((Hero *)D_L02_002F1F80)->f[0x60/4] = -func_0038D0B0(yaw_offset) * stick_lean;
            ((Hero *)D_L02_002F1F80)->f[0x64/4] = func_0038DAB8(((Hero *)D_L02_002F1F80)->f[0x64/4], func_0038D098(yaw_offset) * stick_lean);
            if (((Hero *)D_L02_002F1F80)->f[0x60/4] > 0.47123888f) {
                ((Hero *)D_L02_002F1F80)->f[0x60/4] = 0.47123888f;
            } else if (((Hero *)D_L02_002F1F80)->f[0x60/4] < -0.47123888f) {
                ((Hero *)D_L02_002F1F80)->f[0x60/4] = -0.47123888f;
            }
            if (((Hero *)D_L02_002F1F80)->f[0x64/4] > 0.47123888f) {
                ((Hero *)D_L02_002F1F80)->f[0x64/4] = 0.47123888f;
            } else if (((Hero *)D_L02_002F1F80)->f[0x64/4] < -0.47123888f) {
                ((Hero *)D_L02_002F1F80)->f[0x64/4] = -0.47123888f;
            }
        }
        func_L01_00510F08((s32)D_001A4BE0 + 0xF0, (s32)D_001A4BE0 + 0xF0, 0.028f);
        if (func_L01_005114B0((s32)D_001A4BE0 + 0xF0) < -0.22000001f) {
            func_L01_00511508((s32)D_001A4BE0 + 0xF0, (s32)D_001A4BE0 + 0xF0, -0.22000001f);
        }
        }
        break;
    case 0x8:
        {
        f32 base_speed;
        f32 fall_scale;
        f32 fall_override;
        f32 up_velocity;
        if (func_L01_004E9238(3) == 2) {
            s32 first_sound_slot = ((Hero *)D_001A4BE0)->i[0x279C/4];
            if (first_sound_slot != -1) {
                u8 *sound_record = (u8 *)D_001A30B0 + (first_sound_slot << 7);
                if ((*(void **)(sound_record + 0xDC) == ((Hero *)D_001A4BE0)->ptr[0x25C0/4]) && (*(u8 *)(sound_record + 0xD0) != 0)) {
                    func_003A4F28(first_sound_slot);
                }
            }
            ((Hero *)D_001A4BE0)->i[0x279C/4] = -1;
            func_L01_004F4F18(3, (s32) ((Hero *)D_001A4BE0)->ptr[0x25C0/4], 2);
        } else {
            s32 second_sound_slot = ((Hero *)D_001A4BE0)->i[0x2798/4];
            if (second_sound_slot != -1) {
                u8 *sound_record = (u8 *)D_001A30B0 + (second_sound_slot << 7);
                if ((*(void **)(sound_record + 0xDC) == ((Hero *)D_001A4BE0)->ptr[0x25C0/4]) && (*(u8 *)(sound_record + 0xD0) != 0)) {
                    func_003A4F28(second_sound_slot);
                }
            }
            ((Hero *)D_001A4BE0)->i[0x2798/4] = -1;
            func_L01_004F4F18(4, (s32) ((Hero *)D_001A4BE0)->ptr[0x25C0/4], 0xD);
        }
        base_speed = 0.060000002f;
        if (((Hero *)D_001A4BE0)->i[0x1318/4] == 3) {
            base_speed = 0.10000001f;
        }
        fall_override = ((Hero *)D_001A4BE0)->f[0x284C/4];
        fall_scale = 0.72f;
        if (fall_override != 0.0f) {
            fall_scale = fall_override;
        }
        up_velocity = func_L01_005114B0((s32)D_001A4BE0 + 0xF0);
        func_L01_004EE850(base_speed, 0);
        func_L01_004EEDD0(0, 0.036000002f, 0.43200004f, 0.25132743f);
        func_L01_004EF128(0.006f, 0.0028000001f);
        func_L01_004EF178(99999.0f);
        func_L01_004F2E68();
        func_L01_00511320((s32)D_001A4BE0 + 0xF0, (s32)D_001A4BE0 + 0xF0);
        func_L01_004482A0((s32)&up_velocity, (s32)D_001A4BE0 + 0xA18, -base_speed * fall_scale, 0.036000002f, 0.43200004f, 0.34000003f);
        func_L01_00510F08((s32)D_001A4BE0 + 0xF0, (s32)D_001A4BE0 + 0xF0, -up_velocity);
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
        s32 startup_ticks;
        s32 elapsed_ticks;
        s32 ground_state;
        f32 saved_target_speed;
        f32 ground_height;
        f32 max_planar_speed;
        s32 struck_count;
        s32 struck_index;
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
                func_L01_004EE850(0.12340001f, 0);
            }
            func_L01_004EE850(((Hero *)D_001A4BE0)->f[0x474/4], 0);
        }
        if (((Hero *)D_001A4BE0)->u[0x25C4/4] == 0x12) {
            if (((Hero *)D_001A4BE0)->i[0x1B8/4] == 0x11) {
                func_L01_004E5EB8(3, 0x10, 1);
                if (D_L02_001DFA10 != 0) {
                    func_L01_004C67A0(D_L02_001DFA10, D_L02_001DFA18, 0, ((Hero *)D_001A4BE0)->f[0x80/4], ((Hero *)D_001A4BE0)->f[0x84/4], 0.4f, 0.35f);
                }
            }
            ground_height = ((Hero *)D_001A4BE0)->f[0xC18/4];
            if ((ground_height >= 4.0f) && (ground_height <= 7.0f)) {
                func_L01_004E5C08(7, 0, 0);
            }
        }
        startup_ticks = ((Hero *)D_001A4BE0)->h[0x47C/2];
        elapsed_ticks = ((Hero *)D_001A4BE0)->i[0x1B8/4];
        if (elapsed_ticks == startup_ticks) {
            *(u128_t *)(&((Hero *)D_001A4BE0)->q[0x430/16]) = *(u128_t *)(&((Hero *)D_001A4BE0)->q[0x80/16]);
        }
        if ((((Hero *)D_001A4BE0)->b[0x46C] != 0) || ((elapsed_ticks < startup_ticks) && (ground_state = ((Hero *)D_001A4BE0)->u[0x25C4/4], (ground_state != 0xB)) && (ground_state != 0x10) && (ground_state != 0xC) && (ground_state != 0x11) && (ground_state != 0x1B) && (ground_state != 0x48))) {
            if (((Hero *)D_001A4BE0)->h[0x4F8/2] != 0) {
                func_L01_004F47F0();
                if ((((Hero *)D_001A4BE0)->u[0x25C4/4] == 0xA) && (((Hero *)D_001A4BE0)->i[0x1B8/4] < 8) && (((Hero *)D_001A4BE0)->f[0x178/4] < 0.14000001f)) {
                    f32 step_push = 0.014f;
                    ((Hero *)D_001A4BE0)->f[0xF0/4] += func_0038D098(((Hero *)D_001A4BE0)->f[0x98/4]) * step_push;
                    ((Hero *)D_001A4BE0)->f[0xF4/4] += func_0038D0B0(((Hero *)D_001A4BE0)->f[0x98/4]) * step_push;
                    ((Hero *)D_001A4BE0)->q[0x140/16] = ((Hero *)D_001A4BE0)->q[0xF0/16];
                }
            } else {
            if (((Hero *)D_001A4BE0)->b[0x25E4] != 5) {
                func_L01_004EEDD0(0, 0.0216f, 0.28800002f, 0.30019665f);
            }
            saved_target_speed = ((Hero *)D_001A4BE0)->f[0x1B4/4];
            if (((Hero *)D_001A4BE0)->b[0x46C] >= 2) {
                ((Hero *)D_001A4BE0)->f[0x1B4/4] = saved_target_speed * 0.4f;
            }
            if ((((Hero *)D_001A4BE0)->h[0x1434/2] != 0) || ((((Hero *)D_001A4BE0)->i[0x16B0/4] == 1) && (func_L01_004606E8(0x28, 2, 0, 0) != 0))) {
                func_L01_004EF178(((Hero *)D_001A4BE0)->f[0x1438/4]);
            } else {
                func_L01_004EF178(99999.0f);
            }
            ((Hero *)D_001A4BE0)->f[0x1B4/4] = saved_target_speed;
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
                s32 early_ticks = ((Hero *)D_001A4BE0)->i[0x1B8/4];
                if (early_ticks < (((Hero *)D_001A4BE0)->h[0x47C/2] + 3)) {
                    func_L01_00511178((s32)(D_001A4BE0 + 0xF0), (s32)(D_001A4BE0 + 0xF0), (f32) early_ticks * 0.0064000003f);
                }
            }
            if (((Hero *)D_001A4BE0)->u[0x25C4/4] == 0xA) {
                s32 push_ticks = ((Hero *)D_001A4BE0)->i[0x1B8/4];
                if (push_ticks < 0x1C) {
                    func_L01_00511178((s32)(D_001A4BE0 + 0xF0), (s32)(D_001A4BE0 + 0xF0), (f32) push_ticks * 0.021200001f);
                }
            }
            if ((((Hero *)D_001A4BE0)->i[0x1B8/4] < 8) && (((Hero *)D_001A4BE0)->f[0x2838/4] > 0.2f)) {
                *(u128_t *)(vec_a) = *(u128_t *)(&((Hero *)D_001A4BE0)->q[0x80/16]);
                func_L01_00511280((s32)vec_a, (s32)vec_a, 0.5f);
                func_L01_00511178((s32)vec_b, (s32)vec_a, 0.95f);
                if (func_003D3CB0((s32)vec_a, (s32)vec_b, 4, (s32) ((Hero *)D_001A4BE0)->ptr[0x25C0/4], 0) != 0) {
                    ((Hero *)D_001A4BE0)->h[0x4F4/2] = 1;
                }
            }
            }
        } else {
            func_L02_004C7118();
            if (((Hero *)D_001A4BE0)->u[0x25C4/4] == 0x12) {
                max_planar_speed = func_0038CED8((s32)(D_001A4BE0 + 0xF0));
                if (max_planar_speed > 0.07400001f) {
                    max_planar_speed = 0.07400001f;
                }
                func_0038CFB8((s32)(D_001A4BE0 + 0xF0), (s32)(D_001A4BE0 + 0xF0), max_planar_speed);
            }
        }
        {
        f32 floor_z = ((Hero *)D_001A4BE0)->f[0x338/4];
        f32 tracked_z = ((Hero *)D_001A4BE0)->f[0x460/4];
        if (tracked_z < floor_z) {
            f32 raised_z = tracked_z + 0.120000005f;
            ((Hero *)D_001A4BE0)->f[0x460/4] = raised_z;
            if (floor_z < raised_z) {
                ((Hero *)D_001A4BE0)->f[0x460/4] = floor_z;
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
            f32 stored_speed = ((Hero *)D_001A4BE0)->f[0x428/4];
            ((Hero *)D_001A4BE0)->b[0x46E] = 1;
            if (stored_speed != 0.0f) {
                ((Hero *)D_001A4BE0)->f[0x4F0/4] = stored_speed;
            }
        }
        if (((Hero *)D_001A4BE0)->b[0x25E4] == 0) {
            func_L01_004F2E68();
        }
        ground_state = ((Hero *)D_001A4BE0)->u[0x25C4/4];
        if ((ground_state == 0x10) || (ground_state == 0xD)) {
            if (D_001439F4[0] != 2) {
                func_L01_0044E468((s32)(D_001A4BE0 + 0x1B90), (((Hero *)D_001A4BE0)->i[0x1B8/4] < 0xB) ? 0 : 2);
            }
        }
        if (((Hero *)D_001A4BE0)->u[0x25C4/4] == 0x86) {
            func_L01_0044E468((s32)(D_001A4BE0 + 0x1B90), (((Hero *)D_001A4BE0)->i[0x1B8/4] < 0xC) ? 0 : 2);
        }
        if ((((Hero *)D_001A4BE0)->u[0x25C4/4] == 0x10) && (((Hero *)D_001A4BE0)->i[0x1B8/4] >= 8) && (((Hero *)D_001A4BE0)->f[0xC18/4] < 28.0f)) {
            func_L01_005110E8((s32)vec_a, 1, 0.8f, 0.0f, 0.3f);
            struck_count = func_003D4D00((s32)vec_a, 0, 0.9f, (s32) ((Hero *)D_001A4BE0)->ptr[0x25C0/4], 0);
            if (struck_count != 0) {
                func_0038CE20((s32)vec_b, (s32)D_001A4BE0 + 0x110, 7.0f);
                for (struck_index = 0; struck_index < struck_count; struck_index++) {
                    if (func_003C4B50(((s32 *)D_L02_001EC0C0)[struck_index]) != 0) {
                        func_L01_00446A70(((s32 *)D_L02_001EC0C0)[struck_index], (s32) ((Hero *)D_001A4BE0)->ptr[0x25C0/4], 0x10000, (s32)D_001A4BE0 + 0x80, (s32)vec_b, 1.0f);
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
        f32 planar_speed;
        f32 slowdown;
        planar_speed = func_L01_00511408((s32)(D_001A4BE0 + 0xF0));
        slowdown = 0.0016000001f;
        if ((((Hero *)D_001A4BE0)->h[0x36E/2] == 0) && (((Hero *)D_001A4BE0)->i[0x1B8/4] >= 9)) {
            slowdown = 0.004f;
        }
        planar_speed = planar_speed - slowdown;
        if (planar_speed < 0.0f) {
            planar_speed = 0.0f;
        }
        if (((Hero *)D_001A4BE0)->b[0x1479] != 0) {
            func_L01_004F52E0(3.7f, 0.0f, 0.35f);
        }
        func_L01_00511588((s32)D_001A4BE0 + 0xF0, (s32)D_001A4BE0 + 0xF0, planar_speed);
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
        f32 move_length;
        f32 accel_scale;
        s32 touched_count;
        s32 touched_index;
        void *touched_moby;
        vec_sub_ab((V4 *)vec_a, (V4 *)(D_001A4BE0 + 0x1B40), (V4 *)(D_001A4BE0 + 0x80));
        ((Hero *)D_001A4BE0)->f[0x1A0/4] = func_0038D160(vec_a[0], vec_a[1]);
        if (D_L02_001D673C != 0) {
            move_length = func_0038CEA8((s32)vec_a);
        } else {
            move_length = func_0038CED8((s32)vec_a);
        }
        if (move_length > 0.3f) {
            if (D_L02_001D673C != 0) {
                Hero *hero_tilted = (Hero *)D_001A4BE0;
                hero_tilted->f[0x2838/4] = 1.0f;
                *(u128_t *)(&hero_tilted->q[0x190/16]) = *(u128_t *)(&hero_tilted->q[0x1B60/16]);
                hero_tilted->f[0x1B0/4] = move_length;
                if (move_length < D_L02_001DBCC4[2]) {
                    hero_tilted->f[0x1B0/4] = D_L02_001DBCC4[1] * 0.020000001f;
                } else {
                    hero_tilted->f[0x1B0/4] = D_L02_001DBCC4[5] * 0.020000001f;
                }
            } else {
                Hero *hero_flat = (Hero *)D_001A4BE0;
                hero_flat->f[0x2838/4] = 1.0f;
                hero_flat->f[0x1A0/4] = func_0038D160(vec_a[0], vec_a[1]);
                hero_flat->f[0x1B0/4] = move_length;
                if (move_length < D_L02_001DBCC4[2]) {
                    hero_flat->f[0x1B0/4] = D_L02_001DBCC4[1] * 0.020000001f;
                } else {
                    hero_flat->f[0x1B0/4] = D_L02_001DBCC4[5] * 0.020000001f;
                }
            }
            if (((Hero *)D_001A4BE0)->b[0x25E4] == 1) {
                ((Hero *)D_001A4BE0)->f[0x1B0/4] = 0.018000001f;
            }
        } else {
            if (D_L02_001D673C != 0) {
                ((Hero *)D_001A4BE0)->f[0x2838/4] = 1.0f;
                *(u128_t *)(&((Hero *)D_001A4BE0)->q[0x190/16]) = *(u128_t *)(&((Hero *)D_001A4BE0)->q[0x1B60/16]);
                ((Hero *)D_001A4BE0)->f[0x1B0/4] = 0.0f;
            } else {
                ((Hero *)D_001A4BE0)->f[0x2838/4] = 1.0f;
                ((Hero *)D_001A4BE0)->f[0x1A0/4] = ((Hero *)D_001A4BE0)->f[0x1B4C/4];
                ((Hero *)D_001A4BE0)->f[0x1B0/4] = 0.0f;
            }
        }
        accel_scale = 1.0f;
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
        func_L01_004EF128(accel_scale * 0.014800001f, 0.012f);
        if (D_L02_001D673C != 0) {
            func_L01_004EF238((s32)(D_001A4BE0 + 0x190));
        } else {
            func_L01_004EF178(99999.0f);
        }
        if (((Hero *)D_001A4BE0)->b[0x25E4] == 0) {
            func_L02_004C4938(0);
        }
        if (((Hero *)D_001A4BE0)->h[0x36E/2] != 0) {
            func_L01_00510F08((s32)D_001A4BE0 + 0xF0, (s32)D_001A4BE0 + 0x110, 0.010000001f);
            func_L01_004EF268();
        } else {
            func_L01_00510F08((s32)D_001A4BE0 + 0xF0, (s32)D_001A4BE0 + 0xF0, 0.0216f);
        }
        *(u128_t *)vec_b = *(u128_t *)(&((Hero *)D_001A4BE0)->q[0xE0/16]);
        touched_count = func_003D4D00((s32)vec_b, 0, ((Hero *)D_001A4BE0)->f[0x284/4] + 0.2f, (s32) ((Hero *)D_001A4BE0)->ptr[0x25C0/4], 0);
        for (touched_index = 0; touched_index < touched_count; touched_index++) {
            touched_moby = ((void **)D_L02_001EC0C0)[touched_index];
            if ((touched_moby != 0) && (*(s16 *)((u8 *)touched_moby + 0xAA) == 0xCB)) {
                func_L01_00446A70((s32)touched_moby, (s32) ((Hero *)D_001A4BE0)->ptr[0x25C0/4], 0x10000, (s32)D_001A4BE0 + 0xE0, (s32)D_L02_001D66B0, 100.0f);
            }
        }
        }
        break;
    case 0x67:
        vec_sub_ab((V4 *)vec_a, (V4 *)(D_001A4BE0 + 0x1B40), (V4 *)(D_001A4BE0 + 0x80));
        if (func_0038CE68((s32)vec_a, (s32)(D_001A4BE0 + 0x160)) < 0.0f) {
            qzero((V4 *)(D_001A4BE0 + 0x160));
        }
        qzero((V4 *)(D_001A4BE0 + 0xF0));
        func_L01_004F4730(0.0108f);
        func_L02_004C4938(0);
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
            func_L02_004C4938(0);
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
    case 0x51:
    case 0x56:
    case 0x59:
        func_L01_004F52E0(3.7f, 0.0f, 0.35f);
        func_L01_004EE850(1.0f, 0);
        ((Hero *)D_001A4BE0)->f[0x1B0/4] = 0.0f;
        func_L01_004EF128(0.0f, 0.007080001f);
        qzero((V4 *)(D_001A4BE0 + 0xF0));
        func_L01_004F4730(0.007080001f);
        func_L02_004C4938(0);
        if (((Hero *)D_001A4BE0)->h[0x36E/2] != 0) {
            func_L01_00510F08((s32)D_001A4BE0 + 0xF0, (s32)D_001A4BE0 + 0x130, 0.010000001f);
            func_L01_004EF268();
        } else {
            func_L01_00510F08((s32)D_001A4BE0 + 0xF0, (s32)D_001A4BE0 + 0xF0, 0.0216f);
        }
        break;
    case 0x57:
        ((Hero *)D_001A4BE0)->f[0x1A0/4] = ((Hero *)D_001A4BE0)->f[0x34C/4];
        ((Hero *)D_001A4BE0)->f[0x1B0/4] = 0.11000001f;
        func_L01_004F1220(0.010000001f);
        func_L01_00510F08((s32)(D_001A4BE0 + 0xF0), (s32)D_001A4BE0 + 0x130, 0.0072000003f);
        break;
    case 0x58:
        qzero((V4 *)(D_001A4BE0 + 0xF0));
        break;
    case 0x53:
        func_L01_004EE850(0.10000001f, 0);
        if (((Hero *)D_001A4BE0)->h[0x1E0/2] == 0) {
            func_L02_004C7118();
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
        f32 turn_gap;
        f32 accel_factor;
        f32 turn_strength;
        turn_gap = func_0038DBA0(((Hero *)D_001A4BE0)->f[0x98/4], ((Hero *)D_001A4BE0)->f[0x1A0/4]);
        func_L01_004EE850(0.10000001f, 0);
        if (((Hero *)D_001A4BE0)->f[0x1B0/4] < 0.055000007f) {
            ((Hero *)D_001A4BE0)->f[0x1B0/4] = 0.055000007f;
        }
        accel_factor = 1.0f;
        accel_factor -= turn_gap * 0.3f;
        turn_strength = ((Hero *)D_001A4BE0)->f[0x2838/4] + 0.35f;
        if (accel_factor < 0.0f) {
            accel_factor = 0.0f;
        }
        func_L01_004EEDD0(0, turn_strength * 0.050400004f, 0.14400001f, turn_strength * 0.16406097f);
        func_L01_004EF128(accel_factor * 0.014800001f, 0.012f);
        if ((((Hero *)D_001A4BE0)->b[0x3EC] != 0) && (((Hero *)D_001A4BE0)->h[0x368/2] == 0)) {
            func_L01_004EF178(((Hero *)D_001A4BE0)->f[0x1A0/4]);
        } else {
            func_L01_004EF178(99999.0f);
        }
        func_L02_004C4938(0);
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
        f32 slide_speed;
        slide_speed = func_0038CED8((s32)(D_001A4BE0 + 0xF0));
        if (((Hero *)D_001A4BE0)->h[0x36E/2] != 0) {
            slide_speed *= 0.98800004f;
        } else {
            slide_speed *= 0.90400004f;
        }
        func_L01_0040E728((s32)(D_001A4BE0 + 0xF0), (s32)(D_001A4BE0 + 0xF0), slide_speed);
        ((Hero *)D_001A4BE0)->i[0xF8/4] = 0;
        if (((Hero *)D_001A4BE0)->h[0x36E/2] != 0) {
            func_L01_00510F08((s32)(D_001A4BE0 + 0xF0), (s32)(D_001A4BE0 + 0xF0) + 0x30, 0.0088f);
        } else {
            func_L01_00510F08((s32)(D_001A4BE0 + 0xF0), (s32)(D_001A4BE0 + 0xF0), 0.004f);
        }
        }
        break;
    case 0x3C:
    case 0x64:
    case 0x65:
        qzero((V4 *)(D_001A4BE0 + 0xF0));
        break;
    }
    /* Restart the sub-state and animation timers when the sub-state or animation changed this
       frame. */
    if (entry_sub_state != ((Hero *)D_001A4BE0)->i[0x25C8/4]) {
        ((Hero *)D_001A4BE0)->i[0x1C0/4] = 0;
    }
    if (entry_sequence != (*(u8 *)((u8 *)(hero_moby) + 0x43))) {
        ((Hero *)D_001A4BE0)->i[0x1C4/4] = 0;
    }
}

/* localdecomp:end func_L02_004CAF58 */
