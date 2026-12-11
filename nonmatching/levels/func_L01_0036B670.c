/* k9/b3 retake4 (2026-12-10): still 37 (all ten rows are spill-slot offsets, ALIGNED 0), but only one
 * condition is left. Retail's slot order needs (13323 mod N) >= N-16, so N is 513 or 533 (0x40 wraps last).
 * At N = 533 it also needs &vars->v30's regno in 50..144 (vars = 117 is fine) and the ray counter l with
 * (l mod 533) in 193..288.
 * - l: this draft declares `s32 l` in a block opened before `can = 1;` and closed at the end of the function
 *   (regno 239). The same block closed right after the ray loop moves PRE's insertion into both shake arms
 *   (433 diff, whatever l's regno), and so does an extra `{ s32 k; for ... }` around the ray loop; closed at
 *   the end it is code-neutral. `s32 l` at function scope gets regno 122 (too low). With l early, the rows
 *   are a single rotation: only 0x40 is out of place.
 * - N: max_cuid = (insns in the .addressof dump) + 10. This draft has 1051 (N 531) and needs 1054..1057.
 *   `if (vars->i50 >= 0x42) fire = 1; else fire = 0;` gives +2 with identical code (retail's slti/xori).
 *   Flipping weapon-row reads 5, 6 and 9 (counting array/pointer-plus reads in the body: the i24 test, P.f1C
 *   and the f50 divide) to the array form gives 1055 = N 533. Slots are then right (2 $sp rows left), but those
 *   sites' own code changes (33 diff, 39 aligned rows). Count-neutral (1051, same code): every other row spelling
 *   ((&D[i])->, (*(D+i))., (i + D)->), De Morgan on the ray condition, (u32) range test, vu0_q copies, u8/s8/
 *   s16/u16 fire or can, early returns for phase 2/3, the stop-sound as an inline helper, `if (hit != 0)`, a
 *   local for (f32)(l + 1), a local for the random arg. Code-changing: a `kind` local (1050), tails duplicated
 *   into if/else arms (not cross-jumped back), the fire/can store-flag forms.
 * Next: find +3..+6 gcse-time insns that later passes remove (branchy forms like the fire if/else are
 * the only kind found so far), or a form of read 5, 6 or 9 that keeps the array form's count with the
 * pointer form's code. */
/* func_L01_0036B670 (charge-glove update). Near miss.
 * k9 (2026-12-10): 37 positional diffs at all 34 places (was 63/65), same length as retail. Needs the divs row
 * `func_L01_0036B670 2 2 2 0` in config/levels/divs_nops.txt (not committed while it is a near miss).
 * Every one of the 37 rows is the spill-slot order of the ten hoisted PRE pseudos (sp+0x40..0x150, &vars->v30,
 * and l + 1 of the ray loop); all code, registers and scheduling elsewhere match.
 * What closed it (rewritten after the matched sister weapon func_L01_00386B38, xgame_index 0.68):
 *  - shake block as the sister writes it: both arms store f2C, f20, f28, f38, f30 with their own constant
 *    (jump2 cross-jumps the tails): fixes the addiu order, 63 -> 61.
 *  - the weapon row as `(D_L01_002C5600_0036B670 + D_001425C0[0x27])->field` (the sister's pointer-plus form)
 *    in the charge-arm test and the hit loop: 61 -> 45; the packet set up in the sister's order (flags, i20,
 *    b18, b19, h1A, f1C, owner) with the same form for f1C: 45 -> 37.
 *  - neutral, kept because they are the sister's spelling: `vars->h8 != 0 || vars->hA != 0` (gives the same
 *    lwu as the old `unsigned long` temporary, which is gone), the stop-sound sequence written out at both
 *    sites, spark loops with block-scoped life/p and the random call as an argument, `for` ray loop with
 *    `(f32)(l + 1)` twice, `if (... == 0) can = 0;`, nested phase 2/3 tests instead of early returns, block
 *    `s32 id`, no unused locals, bangles from two row reads instead of a `kind` local.
 * Left: slot order = PRE reaching-reg order = expression hash-bucket order, (13259 + regno + offset) % N.
 * Measured with -dG: N = 529 now (max_cuid ~1057). Retail's order (0x50, 0x60, v30, 0xC0, l+1, 0x120, 0x130,
 * 0x140, 0x150, 0x40) needs N = 513 or 533 (h + 64 < N <= h + 80) AND the ray-loop counter's pseudo l with
 * (l mod N) in 193..288 (ties with 0x120 at 288 still order right); today l = 681. So retail had about +6..+10
 * RTL insns at gcse (533) or -34 (513), and l >= 726 (533) / 706 (513). Levers measured: a duplicated
 * cross-jumped tail adds insns and pseudos; a weapon-row read that cse merges adds ~13 pseudos and 0-1 insns;
 * statement order, inline helpers (pal_time lowers pseudos), loop forms, pad spelling are all neutral.
 * Not found: which natural source shape gives both.
 */
/* Earlier history (w7d, wave 14 r57) is in git log for this file. */
#include "common.h"

/* localdecomp:start func_L01_0036B670 */
#include "vu0.h"
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) Vec_0036B670;
typedef struct {
    Vec_0036B670 vec;
    u8 *owner;
    s32 flags;
    u8 b18;
    u8 b19;
    u16 h1A;
    f32 f1C;
    s32 i20;
} Packet_0036B670;
typedef struct {
    u8 pad0[0x20];
    u8 phase;
    u8 pad21[0x7C - 0x21];
    s16 bangles;
} Moby_0036B670;
typedef struct {
    f32 f00;
    s16 h4;
    s16 h6;
    s16 h8;
    s16 hA;
    f32 f0C;
    Vec_0036B670 pos10;
    f32 f20;
    f32 f24;
    f32 f28;
    f32 f2C;
    Vec_0036B670 v30;
    s32 i40;
    f32 f44;
    s32 i48;
    s32 i4C;
    s32 i50;
    s32 i54;
    s32 i58;
    s32 i5C;
} Vars_0036B670;
typedef struct {
    u8 pad0[0xBD8];
    u8 *fBD8;
    u8 pad0BDC[0x1210 - 0xBDC];
    s32 fire_button;
    u8 pad1214[0x1220 - 0x1214];
    s32 f1220;
    u8 pad1224[0x1430 - 0x1224];
    u8 *f1430;
    u8 pad1434[0x16B0 - 0x1434];
    s32 f16B0;
    u8 pad16B4[0x16D4 - 0x16B4];
    s32 f16D4;
    s32 f16D8;
    u8 pad16DC[0x25C0 - 0x16DC];
    u8 *camera;
    s32 state;
    u8 pad25C8[4];
    s32 f25CC;
    u8 pad25D0[0x25E9 - 0x25D0];
    u8 b25E9;
    u8 pad25EA[0x25ED - 0x25EA];
    u8 no_firing;
    u8 pad25EE[0x2874 - 0x25EE];
    s16 h2874;
    u8 pad2876[0x28BC - 0x2876];
    s32 f28BC;
} Hero_0036B670;
typedef struct { u8 pad0[0x1A0]; s32 w1A0; s32 w1A4; } Pad_0036B670;
typedef struct { u8 p0; u8 kind; u8 p2[0x22]; s32 i24; u8 p28[0x50 - 0x28]; f32 f50; u8 p54[0x6C - 0x54]; f32 f6C; u8 p70[0xF0 - 0x70]; } Row_0036B670;
typedef struct { u8 pad[0x1A0]; u8 *p1A0; } T_221098_0036B670;
typedef struct { u8 pad[0xD0]; u8 bD0; u8 padD1[0xDC - 0xD1]; u8 *wDC; u8 padE0[0x80 - 0x60]; } Slot_0036B670;
extern Hero_0036B670 D_001A4BE0_0036B670;
extern Pad_0036B670 *D_001D52FC_0036B670;
extern Row_0036B670 D_L01_002C5600_0036B670[];
extern u8 D_001425C0[];
extern u8 D_00142A60[];
extern s32 D_L01_001D6694;
__asm__(".extern D_L01_001D6694, 4");
extern s32 D_L01_001D6694_0036B670;
extern s32 D_001D545C;
extern s32 D_L01_001D7BE0;
__asm__(".extern D_L01_001D7BE0, 4");
extern u8 D_L01_001D66B0_0036B670[8];
extern T_221098_0036B670 D_L01_00221098_0036B670;
extern u8 D_001A30B0[];
extern u8 D_L01_002B38C0[];
extern u8 *D_L01_001EEA80[];
extern Vec_0036B670 D_L01_001E29E0_0036B670[];
typedef struct { u8 p0[0x20]; f32 f20; u8 p24[4]; s32 f28; s32 f2C; f32 f30; u8 p34[4]; s32 f38; } Shake_0036B670;
extern Shake_0036B670 D_L01_001E2A40_0036B670;
extern s32 D_L01_001E1D14;
__asm__(".extern D_L01_001E1D14, 4");
extern s32 D_L01_001E1D18;
__asm__(".extern D_L01_001E1D18, 4");
extern s32 D_L01_001E1D1C;
extern s32 D_L01_001E1D14_0036B670;
extern s32 D_L01_001E1D18_0036B670;
extern s32 D_L01_001DD810;
__asm__(".extern D_L01_001DD810, 4");
extern s32 D_L01_001DD814;
__asm__(".extern D_L01_001DD814, 4");
extern s32 D_L01_001DD818;
__asm__(".extern D_L01_001DD818, 4");
extern s32 D_L01_001DD81C;
__asm__(".extern D_L01_001DD81C, 4");
extern s32 D_L01_001DD820;
__asm__(".extern D_L01_001DD820, 4");
extern s32 D_L01_001DD844;
__asm__(".extern D_L01_001DD844, 4");
extern s32 D_L01_001DD84C;
__asm__(".extern D_L01_001DD84C, 4");
extern s32 D_L01_001DD850;
__asm__(".extern D_L01_001DD850, 4");
extern f32 D_L01_001DD858;
__asm__(".extern D_L01_001DD858, 4");
extern f32 D_L01_001DD85C;
__asm__(".extern D_L01_001DD85C, 4");
extern f32 D_L01_001DD860;
__asm__(".extern D_L01_001DD860, 4");
extern f32 D_L01_001DD864;
__asm__(".extern D_L01_001DD864, 4");
void func_L01_0036B670(Moby_0036B670 *moby) {
    extern s32 func_0038CB00(s16 *);
    extern s32 func_0038CAD0(s32 *);
    extern s32 func_003A52A0(s32, s32, void *);
    extern void func_L01_005003D0(s32, s32);
    extern void func_L01_0040E050(void *);
    extern s32 func_L01_004CB1F0(f32, f32);
    extern void func_L01_003F6F20(s32, void *, s32, void *, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32);
    extern s32 func_L01_005119E0(s32);
    extern void func_003C2F58(s32, s32, void *);
    extern s32 func_L01_004AA710(void *, s32);
    extern s32 func_00382498(s32, s32);
    extern u8 *func_L01_004713C8(void *, void *, s32, s32, s32, s32, s32, s32, f32, f32, f32);
    extern s32 func_L01_005118D0(s32, s32);
    extern void func_L01_004EA7D8(s32);
    extern s32 func_L01_003F2058(void *, s32);
    extern f32 func_00382538(void);
    extern void func_L01_003F2278(s32, s32);
    extern void func_L01_00404A10(void *, void *);
    extern void func_L01_0036D018(void *);
    extern void func_L01_0036DB20(s32);
    extern void func_L01_0036D8C8(u8 *);
    extern void func_L01_00457588(void *, void *, void *, f32);
    extern void func_L01_0036CB08();
    extern void func_0038CE20(void *, void *, f32);
    extern s32 func_003D4D00(void *, s32, void *, s32, f32);
    extern void func_L01_00446978(void *, void *);
    extern void func_L01_0034C9F0(void *, s32, void *);
    extern void func_0038CF68(void *dst, void *src, f32 s);
    extern f32 func_003824E0(f32, f32);
    extern void func_0038D890(void *, void *, void *, f32);
    extern void func_003A4F28(s32);
    extern u8 *func_L01_0036C828(u8 *, vu0_v4 *, vu0_v4 *, f32 *, f32);
    Packet_0036B670 P;
    Vec_0036B670 V30, V40, V50;
    u8 *arr60[23];
    s32 arrC0[23];
    Vec_0036B670 V120, V130, V140, V150;
    Vars_0036B670 *vars = *(Vars_0036B670 **)((u8 *)moby + 0x68);
    s32 can, fire, nhit, count;
    u8 *hit;
    f32 f20;

    if (moby->phase == 0) {
        moby->phase = 1;
        vars->h8 = 0;
        vars->hA = 0;
        vars->i4C = -1;
        vars->i58 = -1;
        vars->i50 = 0;
        D_L01_001E1D1C = 0;
    }
    if (D_L01_002C5600_0036B670[D_001425C0[0x27]].kind >= 2)
        D_00142A60[0x27] |= 0x20;
    if (D_L01_002C5600_0036B670[D_001425C0[0x27]].kind >= 3)
        D_00142A60[0x27] |= 2;
    if (D_L01_002C5600_0036B670[D_001425C0[0x27]].kind >= 2)
        moby->bangles = 3;
    else if (D_L01_002C5600_0036B670[D_001425C0[0x27]].kind == 1)
        moby->bangles = 2;
    if (D_001A4BE0_0036B670.f1430)
        D_001A4BE0_0036B670.fBD8 = D_001A4BE0_0036B670.f1430;
    if (D_L01_001DD84C) {
        if (func_0038CB00(&vars->h4)) {
            D_L01_001DD84C = 0;
            func_003A52A0(2, 0, moby);
        }
    }
    if (moby->phase == 6) {
        if (func_0038CAD0(&vars->i5C))
            moby->phase = 1;
    }
    if (D_001A4BE0_0036B670.state == 1)
        func_L01_005003D0(0x1D, 1);
    func_L01_0040E050(vars);
    if (D_001A4BE0_0036B670.state == 0x1D || D_001A4BE0_0036B670.f16B0) {
        s32 id = func_L01_004CB1F0(0.949999988079071f, 150.0f);
        func_L01_003F6F20(0, moby, id, 0, 0x5B, -1, 4, 1.0f, 1.5707963705062866f, 90.0f, 0.5f, 0.5f,
                          D_L01_001DD860, D_L01_001DD864);
    } else {
        D_001A4BE0_0036B670.f16D4 = 0;
        D_001A4BE0_0036B670.f16D8 = 0;
    }
    {
    s32 l;
    can = 1;
    if (D_001A4BE0_0036B670.state == 0x1D) {
        if (func_0038CAD0(&D_001A4BE0_0036B670.f28BC) == 0)
            can = 0;
    } else
        D_001A4BE0_0036B670.f28BC = 0x21;
    if (D_001A4BE0_0036B670.state == 0x74 || D_L01_001D6694) {
        vars->i50 = 0;
        vars->i54 = 0;
    }

    if (D_L01_002C5600_0036B670[D_001425C0[0x27]].kind != 0) {
        if ((D_001D52FC_0036B670->w1A0 & D_001A4BE0_0036B670.fire_button) && func_L01_005119E0(-1) && !D_001A4BE0_0036B670.no_firing
            && !D_L01_001D6694_0036B670 && D_001A4BE0_0036B670.state != 0x74) {
            if ((u32)vars->i50 < 0x14) {
                fire = 1;
            } else {
                fire = 0;
            }

            vars->i50 = vars->i50 + 1;
            func_003C2F58((s32)moby, 0, &vars->pos10);
            if (func_L01_004AA710(moby, vars->i58) == 0)
                vars->i58 = func_003A52A0(4, 4, moby);
            if (vars->i50 >= 0x42) {
                vars->i54 = 1;
                {
                    s32 i;
                for (i = 0; i < 2; i++) {
                    s32 life = (func_00382498(10, 20) * 5 + 2) / 6;
                    u8 *p = func_L01_004713C8(&vars->pos10, D_L01_001D66B0_0036B670, life, 0x965050, func_00382498(-1, -3), 0x40, 0, 0,
                                              42000.0f, 178500.0f, -0.0004000000189989805f);
                    if (p != 0)
                        p[2] = D_L01_00221098_0036B670.p1A0[func_00382498(0, 3)];
                }
                }
            } else {
                {
                    s32 j;
                for (j = 0; j < 2; j++) {
                    s32 life = (func_00382498(10, 20) * 5 + 2) / 6;
                    u32 col = ((vars->i50 + 0x20) << 16) | 0x8000 | (0xFF - vars->i50 / 2);
                    u8 *p = func_L01_004713C8(&vars->pos10, D_L01_001D66B0_0036B670, life, col, func_00382498(-1, -3), vars->i50 / 3, 0, 0,
                                              21000.0f, 115500.0f, -0.0004000000189989805f);
                    if (p != 0)
                        p[2] = D_L01_00221098_0036B670.p1A0[func_00382498(0, 3)];
                }
                }
            }
        } else {
            if ((D_001D52FC_0036B670->w1A4 & D_001A4BE0_0036B670.fire_button) && !func_L01_005119E0(-1))
                func_003A52A0(3, 0, moby);
            if (vars->i50 >= 0x42) fire = 1; else fire = 0;
            vars->i50 = 0;
            if (vars->i58 != -1) {
                u8 *e = D_001A30B0 + vars->i58 * 128;
                if (*(Moby_0036B670 **)(e + 0xDC) == moby && e[0xD0] != 0) {
                    func_003A4F28(vars->i58);
                }
            }
            vars->i58 = -1;
        }
    } else {
        if ((D_001D52FC_0036B670->w1A0 & D_001A4BE0_0036B670.fire_button) || ((D_001D52FC_0036B670->w1A0 & 8) && D_001A4BE0_0036B670.state == 0x1D)) fire = 1; else fire = 0;
    }

    if (fire && !D_001A4BE0_0036B670.no_firing && moby->phase == 1 && vars->f00 == 0.0f && D_001A4BE0_0036B670.f1220 >= 0x13
        && can && !D_L01_001D6694 && D_001A4BE0_0036B670.state != 0x74) {
        if (func_L01_005119E0(-1)) {
            if (*(u8 *)(D_001A4BE0_0036B670.camera + 0x43) == (D_L01_002C5600_0036B670 + D_001425C0[0x27])->i24
                || D_001A4BE0_0036B670.f25CC != 0 || D_001A4BE0_0036B670.h2874 != 0) {
                vars->h6 = (D_L01_001DD810 * 5 + 2) / 6;
                vars->h8 = (D_L01_001DD818 * 5 + 2) / 6;
                vars->hA = (D_L01_001DD820 * 5 + 2) / 6;
                vars->i48 = 1;
            } else {
                vars->h6 = 2;
                vars->h8 = (D_L01_001DD814 * 5 + 2) / 6;
                vars->hA = (D_L01_001DD81C * 5 + 2) / 6;
                vars->i48 = 0;
            }
            func_L01_005118D0(-1, 1);
            D_L01_001E1D14 = 1;
            func_L01_004EA7D8(-1);
            vars->i4C = func_L01_003F2058(D_L01_002B38C0, 0);
            moby->phase = 2;
            vars->f0C = func_00382538();
            if (vars->i54) {
                D_L01_001E1D1C = 0x11;
                D_L01_001DD858 = 1.0f;
                D_L01_001DD85C = 1.0f;
                D_L01_001E1D18 = (D_L01_001DD850 * 5 + 2) / 6;
            } else {
                D_L01_001E1D1C = 0;
                D_L01_001E1D18_0036B670 = 0;
            }
            vars->f20 = 1.0f / (f32)vars->h8;
            vars->f24 = 1.0f / (f32)vars->hA;
            vars->f28 = func_00382538();
            vars->f2C = func_00382538();
            vars->i40 = (D_L01_001DD844 * 5 + 2) / 6;
            vars->f44 = 1.0f / (f32)vars->i40;
        } else {
            if ((D_001D52FC_0036B670->w1A4 & D_001A4BE0_0036B670.fire_button) || D_L01_001E1D14_0036B670 == 1) {
                func_003A52A0(3, 0, moby);
                D_L01_001E1D14_0036B670 = 0;
            }
        }
        if (!(((D_001D52FC_0036B670->w1A0 & D_001A4BE0_0036B670.fire_button)
               || ((D_001D52FC_0036B670->w1A0 & 8) && D_001A4BE0_0036B670.state == 0x1D))
              && func_L01_005119E0(-1) && D_001A4BE0_0036B670.b25E9)) {
            if (vars->i4C >= 0) {
                func_L01_003F2278(vars->i4C, 0);
                vars->i4C = -1;
            }
        }
    }
    if (vars->h6 == 0) {
        func_0038CB00(&vars->hA);
        func_0038CB00(&vars->h8);
        func_0038CAD0(&vars->i40);
        if (vars->h8 != 0 || vars->hA != 0)
            func_L01_00404A10(func_L01_0036D018, moby);
    }
    if (func_0038CAD0(&D_L01_001E1D18_0036B670) == 0)
        func_L01_00404A10(func_L01_0036DB20, moby);
    if (func_0038CAD0(&D_L01_001E1D1C) == 0) {
        if (D_L01_001E1D1C >= 0xD) {
            D_L01_001DD858 = D_L01_001DD858 + 0.5f;
            D_L01_001DD85C = D_L01_001DD85C + 0.30000001192092896f;
        } else {
            D_L01_001DD858 = D_L01_001DD858 - 0.30000001192092896f;
            D_L01_001DD85C = D_L01_001DD85C - 0.20000000298023224f;
        }
        func_L01_00404A10(func_L01_0036D8C8, moby);
    }
    if (moby->phase == 2 || moby->phase == 3) {
    if (func_0038CB00(&vars->h6) != 0) {
    if (D_001A4BE0_0036B670.fBD8) {
        func_L01_00457588(D_001A4BE0_0036B670.fBD8, &vars->pos10, (u8 *)&D_001A4BE0_0036B670 + 0x6F0, 1.0f);
        *(Vec_0036B670 *)((u8 *)&D_001A4BE0_0036B670 + 0x6C0) = *(Vec_0036B670 *)((u8 *)&D_001A4BE0_0036B670 + 0x6F0);
    }
    if (moby->phase == 2) {
        moby->phase = 3;
        func_003C2F58((s32)moby, 0, &vars->pos10);
        func_L01_0036CB08(moby, &vars->pos10);
        vars->v30 = *(Vec_0036B670 *)((u8 *)&D_001A4BE0_0036B670 + 0x6F0);
        func_L01_00404A10(func_L01_0036D018, moby);
        func_003A52A0(0, 0, moby);
        if (vars->i48) {
            D_L01_001E2A40_0036B670.f2C = 0;
            D_L01_001E2A40_0036B670.f20 = 0.09f;
            D_L01_001E2A40_0036B670.f28 = 0x19;
            D_L01_001E2A40_0036B670.f38 = 0x19;
            D_L01_001E2A40_0036B670.f30 = 0.09f;
        } else {
            D_L01_001E2A40_0036B670.f2C = 0;
            D_L01_001E2A40_0036B670.f20 = 0.04f;
            D_L01_001E2A40_0036B670.f28 = 0x19;
            D_L01_001E2A40_0036B670.f38 = 0x19;
            D_L01_001E2A40_0036B670.f30 = 0.04f;
        }

    } else {
    moby->phase = 6;
    D_L01_001DD84C = 1;
    vars->h4 = 0x2A;
    vars->i5C = 0x11;
    P.flags = 0x10000;
    P.i20 = 1;
    P.b18 = 3;
    P.b19 = 2;
    P.h1A = *(u16 *)((u8 *)moby + 0xAA);
    P.f1C = (D_L01_002C5600_0036B670 + D_001425C0[0x27])->f6C;
    P.owner = (u8 *)moby;
    if (vars->i54)
        P.f1C = P.f1C * 3.0f;
    {
    for (l = 0; l < 4 && (!((D_L01_001D7BE0 >= 0 && D_L01_001D7BE0 < 9) || D_001D545C == 8 || D_001D545C == 0x1C || D_001D545C == 0x16) || l < 1); l++) {
        s32 k;
        func_0038CE20(&V30, (u8 *)moby + 0xD0, (f32)(l + 1) * -1.350000023841858f);
        vec_add_ab(&V30, &V30, (Vec_0036B670 *)((u8 *)moby + 0x10));
        func_0038CE20(&V40, (u8 *)moby + 0xC0, (f32)(l + 1) * -0.17499999701976776f);
        vec_add_ab(&V30, &V30, &V40);
        count = func_003D4D00(&V30, 1, D_001A4BE0_0036B670.camera, 0, (f32)l * 0.25f + 1.5f);
        for (k = 0; k < count; k++) {
            if (D_L01_001EEA80[k] != D_001A4BE0_0036B670.camera) {
                func_0038CE20(&P, (u8 *)moby + 0xD0, -1.75f);
                P.vec.w = 5627.9248046875f;
                func_L01_00446978(D_L01_001EEA80[k], &P);
                if ((D_L01_002C5600_0036B670 + D_001425C0[0x27])->kind != 0)
                    func_L01_0034C9F0(D_L01_001EEA80[k], 0x27, moby);
            }
        }
    }
    }
    func_003C2F58((s32)moby, 0, &V50);
    if (D_001A4BE0_0036B670.h2874 == 1) {
        func_0038CE20(&V30, (u8 *)moby + 0xD0, -1.0f);
        func_0038CE20(&V40, (u8 *)moby + 0xC0, -1.0f);
    } else if (D_001A4BE0_0036B670.f16B0 == 1) {
        V30 = D_L01_001E29E0_0036B670[0];
        V40 = D_L01_001E29E0_0036B670[1];
    } else {
        V30 = *(Vec_0036B670 *)((u8 *)&D_001A4BE0_0036B670 + 0x6C0);
        V40 = *(Vec_0036B670 *)((u8 *)&D_001A4BE0_0036B670 + 0x6D0);

    }
    vars->v30 = V30;
    nhit = 0;
    {
        s32 n;
    for (n = 0; n < 23; n++) {
        arr60[n] = 0;
        arrC0[n] = 0;
    }
    }
    {
        s32 o;
    for (o = 0; o < 20; o++) {
        func_0038CF68(&V130, &V40, 1.0f);
        func_0038CF68(&V120, &vars->v30, 1.0f);
        f20 = func_003824E0(0.0f, -17.0f) * 0.01745329238474369f;
        func_0038D890(&V140, &V120, &V130, f20);
        func_0038D890(&V140, &V140, &V120, func_003824E0(-170.0f, 170.0f) * 0.01745329238474369f);
        func_0038CE20(&V140, &V140, 32.0f);
        vec_add_ab(&V150, &V50, &V140);
        hit = func_L01_0036C828((u8 *)moby, (vu0_v4 *)&V50, (vu0_v4 *)&V150, (f32 *)&P, f20);
        if (hit) {
            arrC0[nhit] = *(s32 *)(hit + 0x98);
            arr60[nhit] = hit;
            *(s32 *)(hit + 0x98) = 0;
            nhit++;
        }
    }
    }
    {
        s32 q;
    for (q = 0; q < 3; q++) {
        func_0038CF68(&V130, &V40, 1.0f);
        func_0038CF68(&V120, &vars->v30, 1.0f);
        func_0038D890(&V140, &V120, &V130, -0.2617993950843811f);
        func_0038D890(&V140, &V140, &V120, (f32)q * 0.3490658402442932f + -0.3490658402442932f);
        func_0038CE20(&V140, &V140, 32.0f);
        vec_add_ab(&V150, &V50, &V140);
        hit = func_L01_0036C828((u8 *)moby, (vu0_v4 *)&V50, (vu0_v4 *)&V150, (f32 *)&P, -0.2617993950843811f);
        if (hit) {
            arrC0[nhit] = *(s32 *)(hit + 0x98);
            arr60[nhit] = hit;
            *(s32 *)(hit + 0x98) = 0;
            nhit++;
        }
    }
    }
    {
        s32 u;
    for (u = 0; u < nhit; u++)
        *(s32 *)(arr60[u] + 0x98) = arrC0[u];
    }
    {
        if ((D_L01_002C5600_0036B670 + D_001425C0[0x27])->kind == 0)
            vars->f00 = 1.0f / (D_L01_002C5600_0036B670 + D_001425C0[0x27])->f50;
        else
            vars->f00 = 0.0f;
    }

    vars->i54 = 0;
    if (vars->i58 != -1) {
        u8 *e = D_001A30B0 + vars->i58 * 128;
        if (*(Moby_0036B670 **)(e + 0xDC) == moby && e[0xD0] != 0) {
            func_003A4F28(vars->i58);
        }
    }
    vars->i58 = -1;
}
}
}
    }
}
/* localdecomp:end func_L01_0036B670 */
