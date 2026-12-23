#include "common.h"

/* localdecomp:start func_L21_00338DF8 */
extern s16 *D_L21_0021B860[];
extern u8 *D_L21_001DED9C;
__asm__(".extern D_L21_001DED9C, 16");
extern s32 D_L21_001DEDD8;
extern s32 D_L21_001E065C;
__asm__(".extern D_L21_001E065C, 4");
extern s32 D_L21_001E0658;
__asm__(".extern D_L21_001E0658, 4");
extern s32 func_L21_003AB490(void *arg0);
extern s32 func_00382468(s32);
extern void func_L21_003AB440(void *arg0, s32 arg1);
extern void func_L03_003B1998(s32 a0);

/* Walks the moby group (vars +0x34), lists the members func_L21_003AB490 rejects, and
   when the moby's byte +0x20 changes from a value other than 0 and 1 runs
   func_L21_003AB440 on a random half of them; then, when the listed share is above the
   ratio in the vars of entity (vars +0x24), func_L03_003B1998 on one of them at random. */
void func_L21_00338DF8(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    u8 *boss_pvars;
    u16 *member_ref;
    u8 *member;
    s32 alive_indices[0x34];
    s32 member_count;
    s32 alive_count;
    s32 k;
    s32 phase;
    s32 last_phase;
    s32 phase_changed;

    member_count = 0;
    alive_count = 0;
    boss_pvars = *(u8 **)(D_L21_001DED9C + (*(s32 *)(pvars + 0x24) << 8) + 0x68);
    member_ref = ((u16 * *)&D_L21_0021B860)[*(s32 *)(pvars + 0x34)];
    while ((*(s32 *)(pvars + 0x34) & 0xFF) != 0xFF && *(s32 *)(pvars + 0x34) <= D_L21_001DEDD8 && member_ref != 0 &&
           ((s16)member_ref[-1] >= 0 || member_ref == ((u16 * *)&D_L21_0021B860)[*(s32 *)(pvars + 0x34)])) {
        member = D_L21_001DED9C + ((*member_ref & 0x7FFF) << 8);
        if (member == 0) break;
        if (func_L21_003AB490(member) == 0) {
            alive_indices[alive_count++] = member_count;
        }
        member_count++;
        member_ref++;
    }
    if (alive_count == 0) {
        return;
    }
    phase_changed = 0;
    if (D_L21_001E065C == 0) {
        D_L21_001E0658 = moby[0x20];
        D_L21_001E065C = 1;
    }
    phase = moby[0x20];
    last_phase = D_L21_001E0658;
    if (phase != last_phase) {
        phase_changed = last_phase != 0;
        if (last_phase == 1) {
            phase_changed = 0;
        }
    }
    D_L21_001E0658 = phase;
    if (phase_changed) {
        for (k = 0; k < alive_count; k++) {
            if (func_00382468(2) == 0) {
                u16 *row = ((u16 * *)&D_L21_0021B860)[*(s32 *)(pvars + 0x34)] + alive_indices[k];
                member = D_L21_001DED9C + ((*row & 0x7FFF) << 8);
                func_L21_003AB440(member, func_00382468(5));
            }
        }
    }
    if (*(f32 *)(boss_pvars + 0x30) / *(s16 *)(boss_pvars + 0x34) < (f32)alive_count / (f32)member_count) {
        u16 *row;
        s32 *q;
        q = &alive_indices[func_00382468(alive_count)];
        row = ((u16 * *)&D_L21_0021B860)[*(s32 *)(pvars + 0x34)] + *q;
        member = D_L21_001DED9C + ((*row & 0x7FFF) << 8);
        func_L03_003B1998((s32)member);
    }
}
/* localdecomp:end func_L21_00338DF8 */

/* localdecomp:start func_L21_00339088 */
extern s16 *D_L21_0021B860[];
extern u8 *D_L21_001DED9C;
__asm__(".extern D_L21_001DED9C, 16");
extern s32 D_L21_001DEDD8;
extern void func_L02_003A02D8(u8 *, s32);

/* Calls func_L02_003A02D8 with 0 on every member of the group whose id is at pvars +0x3C. */
void func_L21_00339088(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    s16 *member_ref = D_L21_0021B860[*(s32 *)(pvars + 0x3C)];
    u8 *member;
    s32 i;

    while (i = *(s32 *)(pvars + 0x3C), (u8)i != 0xFF && i <= D_L21_001DEDD8 && member_ref != 0 && (member_ref[-1] >= 0 || member_ref == D_L21_0021B860[i])) {
        member = D_L21_001DED9C + ((*(u16 *)member_ref & 0x7FFF) << 8);
        if (member == 0) {
            break;
        }
        func_L02_003A02D8(member, 0);
        member_ref++;
    }
}
/* localdecomp:end func_L21_00339088 */

/* localdecomp:start func_L21_00339148 */
extern void func_L01_003E8BD0(s32, s32, f32, f32);
extern void func_L01_003E8D48(s32, f32);

/* Sets the camera distance to 7 units and tilts it by 20 degrees. */
void func_L21_00339148(void) {
    func_L01_003E8BD0(0, 0, 7.0f, 0.003f);
    func_L01_003E8D48(0, 0.34906584f);
}
/* localdecomp:end func_L21_00339148 */

/* localdecomp:start func_L21_00339190 */
typedef int u128_00339190 __attribute__((mode(TI)));
extern u8 D_L21_001DCF40;
__asm__(".extern D_L21_001DCF40, 4");
extern f32 func_0038CF38(void *, void *);
extern s32 func_L05_0043F7E0(void *, void *, void *, void *, void *, void *, void *, f32);

/* func_L05_0043F7E0 takes a float (in $f12) after its seven pointers: retail loads the
   9.0f of the range test straight into $f12 because the same value is that argument. */
void func_L21_00339190(u8 *moby, f32 *target, s32 collide) {
    u8 *position = moby + 0x10;
    f32 hit_point[4] __attribute__((aligned(16)));
    f32 clamped[4] __attribute__((aligned(16)));
    f32 a;
    f32 b;

    if (func_0038CF38(position, &D_L21_001DCF40) < 9.0f) {
        return;
    }
    if (collide == 0) {
        *(u128_00339190 *)(moby + 0x10) = *(u128_00339190 *)target;
        return;
    }
    if (func_L05_0043F7E0(hit_point, clamped, &a, &b, &D_L21_001DCF40, position, &D_L21_001DCF40, 9.0f) != 1) {
        return;
    }
    clamped[2] = target[2];
    *(u128_00339190 *)(moby + 0x10) = *(u128_00339190 *)clamped;
}
/* localdecomp:end func_L21_00339190 */

/* localdecomp:start func_L21_00339248 */
/* Returns 1 if the moby's state is 6. */
s32 func_L21_00339248(void *moby) {
    return (*(u8 *)((u8 *)moby + 0x20)) == 6;
}
/* localdecomp:end func_L21_00339248 */

/* localdecomp:start func_L21_00339258 */
extern void func_L01_00445170(u8 *a, u8 v);

/* Starts line idx from the moby's table at pvars +0x80 (probably a voice line), unless it was
   already used and force is 0, or the moby is already in a substate. Returns 1 if it started. */
s32 func_L21_00339258(u8 *moby, s32 line, s32 force) {
    u8 *pvars;
    s32 *line_ref;
    s32 used_mask;

    if (moby == 0) {
        return 0;
    }
    pvars = *(u8 **)(moby + 0x68);
    if (moby[0x95] != 0 || line == -1) {
        *(s32 *)(pvars + 0xCC) = -1;
        return 0;
    }
    line_ref = (s32 *)(pvars + 0x80);
    line_ref += line;
    used_mask = line << 1;
    if (force != 0 || !(*(s32 *)(pvars + 0x1C) & used_mask)) {
        *(s32 *)(pvars + 0xCC) = *line_ref;
        *(s32 *)(pvars + 0x1C) |= used_mask;
        func_L01_00445170(moby, 1);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L21_00339258 */

/* localdecomp:start func_L21_003392E0 */
typedef struct {
    u8 pad0[0x24];
    s32 i24;
    u8 pad28[0x6C - 0x28];
    s32 i6C;
    u8 pad70[6];
    s16 h76;
    u8 pad78[0x94 - 0x78];
    s32 i94;
    s16 h98;
    u8 pad9A[4];
    s16 h9E;
} G_003392E0;
extern G_003392E0 D_001CCFD0;
extern void func_L01_00445170(u8 *a, u8 v);

/* If the moby is in a substate, clears its current line and returns it to substate 0. When
   certain fields of D_001CCFD0 are set, it first forces the halfwords at +0x76 and +0x9E there
   to 5 (unless they are 6 or 7). Returns 1 if the moby was in a substate. */
s32 func_L21_003392E0(u8 *moby) {
    u8 *pvars;
    u16 *state_words;

    if (moby == 0) {
        return 0;
    }
    pvars = *(u8 **)(moby + 0x68);
    if (moby[0x95] != 0) {
        if (D_001CCFD0.i6C != 0 || D_001CCFD0.i24 != -1 || D_001CCFD0.i94 != 0 ||
            (D_001CCFD0.h76 == 0 && D_001CCFD0.h9E == 3 && D_001CCFD0.h98 < 0x1B58)) {
            state_words = (u16 *)&D_001CCFD0;
            if ((u16)(state_words[0x76 / 2] - 6) >= 2) state_words[0x76 / 2] = 5;
            if ((u16)(state_words[0x9E / 2] - 6) >= 2) state_words[0x9E / 2] = 5;
        }
        *(s32 *)(pvars + 0xCC) = -1;
        func_L01_00445170(moby, 0);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L21_003392E0 */

/* localdecomp:start func_L21_003393C0 */
/* Whether the moby is set up (vars +0xCC is not -1) and its busy byte (+0x95) is clear.
   Same shape as func_L01_00335EF8: a 64-bit `long` result that the int comparison is
   widened into with a register copy. */
long func_L21_003393C0(u8 *moby) {
    long result;

    if (moby == 0) {
        return 0;
    }
    result = 0;
    if (*(s32 *)(*(u8 **)(moby + 0x68) + 0xCC) != -1) {
        s32 clear = moby[0x95] == 0;
        result = clear;
    }
    return result;
}
/* localdecomp:end func_L21_003393C0 */
