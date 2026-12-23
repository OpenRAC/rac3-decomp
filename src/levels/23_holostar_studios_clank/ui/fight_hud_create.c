#include "common.h"
#include "structs/hero.h"
#include "vu0.h"
typedef struct { f32 x0, x4, x8, xC; } CameraOverride;
typedef int u128_t __attribute__((mode(TI)));
typedef struct {
    u8 pad0[0xC]; s32 iC; u8 pad10[0x1C - 0x10]; s32 i1C; f32 hero_health_ratio; f32 opponent_health_ratio;
    u8 pad28[0x44 - 0x28]; s32 i44; u8 pad48[0x50 - 0x48]; s32 i50; s32 i54; s32 i58; s32 i5C;
    u8 pad60[0x68 - 0x60]; s32 idle_line_timer; u8 pad6C[4]; f32 last_hero_position[4];
    u8 pad80[0x90 - 0x80]; s32 i90; s32 i94; s32 i98; u8 pad9C[0xD0 - 0x9C]; s32 line_sounds[36];
    s32 queued_line; s32 finished_line; s32 current_line; s32 i16C;
} Vars_003A31D8;
typedef struct { u8 pad[0x24]; s32 i24; u8 pad28[0x6C - 0x28]; s32 i6C; u8 pad70[6]; s16 h76; u8 pad78[0x94 - 0x78]; s32 i94; s16 h98; u8 pad9A[4]; s16 h9E; } G_003A31D8;
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4;
typedef struct { u8 pad0[0x30]; V4 pos; u8 pad40[0x40]; } Node_3A2068;
typedef struct { u8 pad0[0x34]; u16 h34; u8 pad36[0x98 - 0x36]; s32 i98; } M10_3A2068;
typedef struct {
    u8 pad0[8]; s32 i8; s32 iC; M10_3A2068 *p10; s32 i14; s32 i18; u8 pad1C[4]; f32 hero_health_ratio; f32 opponent_health_ratio;
    u8 pad28[0x30 - 0x28]; s32 i30; u8 pad34[0x3C - 0x34]; s32 i3C; u8 pad40[0x64 - 0x40]; s32 hold_timer;
    u8 pad68[0x80 - 0x68]; s32 i80; s32 i84; s32 i88; s32 i8C; s32 i90; u8 pad94[0xB4 - 0x94];
    s32 iB4; s32 iB8; u8 padBC[4]; s32 iC0; s32 iC4; s32 iC8; s32 iCC; u8 padD0[0x160 - 0xD0];
    s32 queued_line; s32 finished_line; s32 current_line; u8 pad16C[0x17C - 0x16C]; s32 i17C;
} Vars_003A2068;

extern s32 D_L23_001DDF9C;
__asm__(".extern D_L23_001DDF9C, 4");
extern s32 D_L23_001DDFA0;
__asm__(".extern D_L23_001DDFA0, 4");

/* localdecomp:start func_L23_003A2068 */
extern s32 D_L23_001D6694;
__asm__(".extern D_L23_001D6694, 16");
extern s32 D_L23_001D6690;
__asm__(".extern D_L23_001D6690, 16");
extern s32 D_001D545C;
__asm__(".extern D_001D545C, 16");
extern u8 D_001BBC40[][16];
extern s32 D_00142C60[];
__asm__(".extern D_00142C60, 16");
extern u8 D_001426E0[];
extern struct Hero D_001A4BE0;
extern u8 D_L23_001E8540[];
extern f32 D_L23_001D6720;
__asm__(".extern D_L23_001D6720, 16");
extern f32 D_L23_001DEA50;
__asm__(".extern D_L23_001DEA50, 16");
extern s32 D_L23_001DEC94;
__asm__(".extern D_L23_001DEC94, 16");
extern Node_3A2068 *D_L23_001DF240;
__asm__(".extern D_L23_001DF240, 16");

extern s32 func_L01_004561E0(void *);
extern s32 func_L01_004561B8(void *);
extern s32 func_L01_00456250(void *);
extern s32 func_L01_00456500(void *, s32);
extern void func_L23_003A2A08(u8 *);
extern void func_L23_003A4008(u8 *);
extern void func_L23_0039B990(u8 *, V4);
extern void func_L01_005162B0(void *);
extern void func_L23_003B44E8(void *);
extern void func_L23_003B6D78(s32);
extern void func_L01_003F5498(s32, f32);
extern void func_L23_003D8628(s32, s32, f32);
extern s32 func_00392B20(void *, s32);
extern s32 func_00392C78(void *);
extern void func_00392DF0(s32, s32);
extern void func_0039EC28(s32, s32);
extern s32 func_0039EF28(void);
extern void func_L01_0043B510(s32);
extern u8 *func_00382348(void *);
extern void func_L03_004330B8(s32, s32);
extern f32 func_003C4138(f32 *, f32, f32);
extern void func_L01_0045F1E8(s32, s32);
extern s32 func_L01_0047B420(void);
extern void func_L01_004A3610(u8 *, u8 *);
extern void func_L01_004AA7E8(void *, s32);
extern s32 func_L01_004BA800(void);
extern void func_L01_004EDE10(void);
extern void func_L01_004450F0(void *, s32, s32);
void func_L23_003A3860(void *);
void func_L23_003A2E78(u8 *);
void func_L23_003A2EF0(u8 *);
void func_L23_003A2F68(void *, s32);
void func_L23_003A2FB8(void *);
void func_L23_003A3020(u8 *, u8 *);
void func_L23_003A31D8(u8 *);
void func_L23_003A3FC8(u8 *, s32);
extern u8 *D_L23_001DF15C;
__asm__(".extern D_L23_001DF15C, 16");
extern u8 D_001A4C60[];
extern G_003A31D8 D_001CCFD0;
extern s32 func_00382380(void *, s32, s32);
extern s32 func_00382498(s32, s32);

/* Update of the fight controller moby (probably a boss fight): runs the intro, the two phases
   with their voice lines, health bars and arena events, and the ending that sets the progress
   flags and changes level. */
void func_L23_003A2068(u8 *moby)
{
    Vars_003A2068 *vars = *(Vars_003A2068 **)(moby + 0x68);
    s32 talk_count;
    u8 *p;
    f32 ratio;
    unsigned long flags;
    V4 pos;

    if (D_L23_001D6694 == 1 || D_L23_001D6694 == 2 || D_L23_001D6690 == 1 || D_L23_001D6690 == 2)
        return;
    if (moby[0x95] == 0 && func_L01_004561E0(moby)) {
        func_L23_003A2A08(moby);
        func_L23_003A3FC8(moby, 0);
    }
    if (moby[0x20] == 0) {
        if (D_001BBC40[D_001D545C][vars->i14] & 0x80)
            func_L01_004450F0(moby, 5, 2);
        else
            func_L01_004450F0(moby, 1, 1);
    }
    switch (moby[0x95]) {
    case 2:
        if (func_L01_004561E0(moby)) {
            func_L23_003A2EF0(moby);
            func_L23_003A3FC8(moby, 1);
        }
        func_L23_003A4008(moby);
        break;
    case 1:
        if (func_L01_004561E0(moby)) {
            func_L23_003A2E78(moby);
            func_L23_003A3FC8(moby, 0);
        }
        break;
    }
    switch (moby[0x20]) {
    case 1:
        flags = D_00142C60[0];
        if (!((flags >> 2) & 1) && func_00392B20(D_L23_001E8540, 0xC2)) {
            func_00392C78(D_L23_001E8540);
            D_L23_001D6720 = 2.0f;
            vars->i30 = 1;
            break;
        }
        func_L23_003A2F68(moby, 500);
        func_L01_004450F0(moby, 2, -1);
        break;
    case 2:
        if (func_L01_004561B8(moby)) {
            talk_count = D_L23_001DDF9C++;
            switch (talk_count) {
            case 0: if (0x12 != vars->current_line && 0x12 != vars->finished_line) vars->queued_line = 0x12; break;
            case 2: if (0x1F != vars->current_line && 0x1F != vars->finished_line) vars->queued_line = 0x1F; break;
            case 4: if (0x20 != vars->current_line && 0x20 != vars->finished_line) vars->queued_line = 0x20; break;
            case 6: if (0x21 != vars->current_line && 0x21 != vars->finished_line) vars->queued_line = 0x21; break;
            case 11: if (0x1E != vars->current_line && 0x1E != vars->finished_line) vars->queued_line = 0x1E; break;
            default: if (0x1D != vars->current_line && 0x1D != vars->finished_line) vars->queued_line = 0x1D; break;
            }
        }
        if (func_00382380(D_001A4C60, vars->iB8, 0))
            *(f32 *)(D_001A4C60 + 0x19DC) = 0.61086524f;
        else
            *(f32 *)(D_001A4C60 + 0x19DC) = 0.0f;
        *(s32 *)(*(u8 **)(D_L23_001DF15C + vars->i80 * 0x100 + 0x68) + 0xC) =
            func_L01_00456250(D_L23_001DF15C + vars->i84 * 0x100);
        if (vars->finished_line == 0 || vars->finished_line == 1 || (vars->hold_timer >= 2 && vars->hold_timer < 10)) {
            func_L23_003A2FB8(moby);
            func_L23_003B6D78(vars->i90);
            vars->finished_line = -1;
            vars->current_line = -1;
        }
        if (__builtin_fabsf(D_001A4BE0.pos.z - D_L23_001DF240[vars->iC8].pos.z) < 1.0f &&
            __builtin_fabsf(*(f32 *)(D_L23_001DF15C + vars->i8 * 0x100 + 0x18) - D_L23_001DF240[vars->iC4].pos.z) < 1.0f) {
            if (func_00382380(&D_001A4BE0.pos, vars->iC0, 0)) {
                p = D_L23_001DF15C + (vars->i8 << 8);
                pos = D_L23_001DF240[vars->iC4].pos;
                func_L23_0039B990(p, pos);
            } else {
                p = D_L23_001DF15C + (vars->i8 << 8);
                pos = D_L23_001DF240[vars->iCC].pos;
                func_L23_0039B990(p, pos);
            }
        }
        if (vars->i8C >= 0 && func_00382380(D_001A4C60, vars->i8C, 0)) {
            func_L03_004330B8(vars->i88, 1);
            vars->i8C = -1;
        }
        if (vars->finished_line == 0x17)
            func_L01_004450F0(moby, 4, -1);
        if (func_L01_00456500(D_001A4C60, vars->iB4))
            func_L01_004450F0(moby, 3, -1);
        break;
    case 3:
        func_L23_003A2F68(moby, 2);
        if (D_L23_001DEA50 < 1.0f) {
            func_003C4138(&D_L23_001DEA50, 1.0f, 0.05f);
        } else {
            *(s16 *)((u8 *)&D_001A4BE0 + 0x22A) = 0;
            if (func_L01_004561B8(moby)) {
                s32 k;

                if (D_001CCFD0.h76 != 6 && D_001CCFD0.h76 != 7) D_001CCFD0.h76 = 5;
                if (D_001CCFD0.h9E != 6 && D_001CCFD0.h9E != 7) D_001CCFD0.h9E = 5;
                k = func_00382498(8, 0xC);
                if (k != vars->current_line && k != vars->finished_line) vars->queued_line = k;
            }
            if (vars->queued_line == -1 && vars->current_line == -1)
                func_L01_004EDE10();
        }
        break;
    case 4:
        if (func_L01_004561B8(moby))
            func_L23_003D8628(0, 1, 17.0f);
        if (1.0f <= D_L23_001DEA50) {
            func_L01_0043B510(vars->i14);
            func_L01_004450F0(moby, 5, 2);
            D_001426E0[0xC2] = 1;
            func_L01_004A3610(D_001A4C60, D_001A4C60 + 0x10);
            func_0039EC28(0, -1);
        }
        break;
    case 5:
        if (func_L01_004561B8(moby)) {
            func_L01_003F5498(0, 12.0f);
            func_L01_0045F1E8(vars->i17C, -1);
            vars->p10->h34 |= 0x41;
            vars->p10->h34 &= ~0x1000;
            vars->p10->i98 = 0;
            func_L01_004AA7E8(vars->p10, 1);
            func_L23_003A2F68(moby, 500);
        }
        func_L01_004450F0(moby, 6, -1);
        break;
    case 6:
        p = func_00382348(D_L23_001DF15C + (vars->iC << 8));
        if (p != 0 && *(s16 *)(p + 4) != 0) {
            ratio = *(f32 *)p / (f32)*(s16 *)(p + 4);
            if (ratio < 0.0f) ratio = 0.0f;
        } else {
            ratio = 1.0f;
        }
        vars->opponent_health_ratio = ratio;
        ratio = (f32)*(s32 *)((u8 *)&D_001A4BE0 + 0x1A84) / 1500.0f;
        if (ratio < 0.0f) ratio = 0.0f;
        vars->hero_health_ratio = ratio;
        if (func_L01_004561B8(moby)) {
            talk_count = D_L23_001DDFA0++;
            switch (talk_count) {
            case 0: if (0x10 != vars->current_line && 0x10 != vars->finished_line) vars->queued_line = 0x10; break;
            case 2: if (0x1F != vars->current_line && 0x1F != vars->finished_line) vars->queued_line = 0x1F; break;
            case 4: if (0x20 != vars->current_line && 0x20 != vars->finished_line) vars->queued_line = 0x20; break;
            case 6: if (0x21 != vars->current_line && 0x21 != vars->finished_line) vars->queued_line = 0x21; break;
            case 11: if (0x1E != vars->current_line && 0x1E != vars->finished_line) vars->queued_line = 0x1E; break;
            default: if (0x1D != vars->current_line && 0x1D != vars->finished_line) vars->queued_line = 0x1D; break;
            }
        }
        if (vars->finished_line == 0 || vars->finished_line == 1 || (vars->hold_timer >= 2 && vars->hold_timer < 10)) {
            func_L23_003A2FB8(moby);
            func_L23_003B44E8(D_L23_001DF15C + (vars->iC << 8));
            vars->finished_line = -1;
            vars->current_line = -1;
        }
        if (vars->hero_health_ratio < 0.0f)
            func_L01_004450F0(moby, 7, -1);
        if (vars->finished_line == 0x1B)
            func_L01_004450F0(moby, 8, -1);
        func_L23_003A3020(moby, D_L23_001DF15C + (vars->iC << 8));
        break;
    case 7:
        func_L23_003A2F68(moby, 2);
        if (D_L23_001DEA50 < 1.0f) {
            func_003C4138(&D_L23_001DEA50, 1.0f, 0.05f);
        } else {
            *(s16 *)((u8 *)&D_001A4BE0 + 0x22A) = 0;
            if (func_L01_004561B8(moby)) {
                s32 k;

                if (D_001CCFD0.h76 != 6 && D_001CCFD0.h76 != 7) D_001CCFD0.h76 = 5;
                if (D_001CCFD0.h9E != 6 && D_001CCFD0.h9E != 7) D_001CCFD0.h9E = 5;
                k = func_00382498(8, 0xC);
                if (k != vars->current_line && k != vars->finished_line) vars->queued_line = k;
            }
            if (vars->queued_line == -1 && vars->current_line == -1)
                func_L01_004EDE10();
        }
        break;
    case 8:
        if (func_L01_004561B8(moby))
            func_L01_005162B0(moby);
        if (*(u16 *)(moby + 0x96) > 300) {
            if (!(D_00142C60[0] & 1) && func_00392B20(D_L23_001E8540, 0xC0)) {
                func_00392B20(D_L23_001E8540, 0xC1);
                func_00392C78(D_L23_001E8540);
                D_L23_001DEC94 = 0;
                vars->i3C = 1;
            } else if (!func_L01_004BA800()) {
                D_L23_001DEC94 = 2;
                D_001426E0[0x32] = 1;
                func_0039EF28();
                func_L01_0043B510(vars->i18);
                func_L01_0047B420();
                func_00392DF0(0xD, 1);
                func_L01_004450F0(moby, 9, -1);
            }
        }
        break;
    }
    func_L23_003A31D8(moby);
    func_L23_003A3860(moby);
}
/* localdecomp:end func_L23_003A2068 */

extern s32 D_L23_001DF198;
__asm__(".extern D_L23_001DF198, 16");
extern u16 *D_L23_0021C0E0[];
extern u8 *D_L23_001E001C;
__asm__(".extern D_L23_001E001C, 16");
extern u16 **D_L23_001D6764;
__asm__(".extern D_L23_001D6764, 16");
extern s32 D_L23_001D6768;
__asm__(".extern D_L23_001D6768, 16");
extern s32 func_L23_003A9C40(s32);
extern s32 func_L23_003B1230(s32);
extern void func_L23_003B12C8(s32);
extern s32 func_L23_003BB510(s32);
extern void func_L23_003BB5A8(s32);
extern s32 func_L23_003B54A0(s32);
extern s32 func_L23_003BA5D8(s32);
extern s32 func_L23_003BB0B8(s32);
extern s32 func_L23_003B98A8(s32);
extern void func_L23_003B9940(s32);
extern void func_L23_003A38C8(u8 *);

typedef struct {
    u8 pad0[0x10]; s32 i10; u8 pad14[0x1C - 0x14]; s32 i1C; f32 f20; f32 f24; s32 i28; s32 i2C;
    s32 i30; s32 i34; s32 i38; s32 i3C; u8 pad40[0x48 - 0x40]; s32 i48; s32 i4C;
    u8 pad50[0x64 - 0x50]; s32 i64; s32 i68; u8 pad6C[4]; u128_t q70; u8 pad80[0xA0 - 0x80];
    s32 iA0; s32 iA4; s32 iA8; s32 iAC; s32 iB0; u8 padB4[0x160 - 0xB4];
    s32 i160; s32 i164; s32 i168; s32 i16C; s32 i170; f32 f174;
} Vars_003A2A08;

/* localdecomp:start func_L23_003A2A08 */
/* Sets the fight up: moves the mobys of four groups to the points chosen by the level's
   condition checks, empties the first group, resets the controller's variables and creates the
   HUD. */
void func_L23_003A2A08(u8 *moby)
{
    Vars_003A2A08 *vars = *(Vars_003A2A08 **)(moby + 0x68);
    u16 *p0;
    u16 *p1;
    u16 *p2;
    u16 *p3;
    u16 *p;
    u8 *member;
    s32 i;
    s32 ff;

    if (vars->i48 >= 0 && vars->i48 <= D_L23_001DF198) {
        p0 = D_L23_0021C0E0[vars->i48];
        p1 = D_L23_0021C0E0[vars->i4C];
        p2 = D_L23_0021C0E0[vars->i28];
        p3 = D_L23_0021C0E0[vars->i2C];
        for (i = 0; i < D_L23_001D6768; i++) {
            if (func_L23_003A9C40(i)) {
                if (p0 == 0)
                    continue;
{
                u8 *m0 = D_L23_001DF15C + ((*p0 & 0x7FFF) << 8);
                *(u128_t *)(m0 + 0x10) = *(u128_t *)(D_L23_001E001C + 0x30 + ((*D_L23_001D6764[i] & 0x7FFF) << 6));
                **(s32 **)(m0 + 0x68) = i;
                if ((s16)*p0 < 0)
                    p0 = 0;
                else
                    p0++;
                }
            }
            if (func_L23_003B1230(i))
                func_L23_003B12C8(i);
            if (func_L23_003BB510(i))
                func_L23_003BB5A8(i);
            if (func_L23_003B54A0(i)) {
                if (p1 == 0)
                    continue;
{
                u8 *m1 = D_L23_001DF15C + ((*p1 & 0x7FFF) << 8);
                *(u128_t *)(m1 + 0x10) = *(u128_t *)(D_L23_001E001C + 0x30 + ((*D_L23_001D6764[i] & 0x7FFF) << 6));
                **(s32 **)(m1 + 0x68) = i;
                if ((s16)*p1 < 0)
                    p1 = 0;
                else
                    p1++;
                }
            } else if (func_L23_003BA5D8(i)) {
                if (p2 == 0)
                    continue;
{
                u8 *m2 = D_L23_001DF15C + ((*p2 & 0x7FFF) << 8);
                *(u128_t *)(m2 + 0x10) = *(u128_t *)(D_L23_001E001C + 0x30 + ((*D_L23_001D6764[i] & 0x7FFF) << 6));
                **(s32 **)(m2 + 0x68) = i;
                if ((s16)*p2 < 0)
                    p2 = 0;
                else
                    p2++;
                }
            } else if (func_L23_003BB0B8(i)) {
                if (p3 == 0)
                    continue;
{
                u8 *m3 = D_L23_001DF15C + ((*p3 & 0x7FFF) << 8);
                *(u128_t *)(m3 + 0x10) = *(u128_t *)(D_L23_001E001C + 0x30 + ((*D_L23_001D6764[i] & 0x7FFF) << 6));
                **(s32 **)(m3 + 0x68) = i;
                if ((s16)*p3 < 0)
                    p3 = 0;
                else
                    p3++;
                }
            }
            if (func_L23_003B98A8(i))
                func_L23_003B9940(i);
        }
        ff = 0xFF;
        p = D_L23_0021C0E0[vars->i48];
        while ((vars->i48 & 0xFF) != ff && vars->i48 <= D_L23_001DF198 && p != 0 &&
               ((s16)p[-1] >= 0 || p == D_L23_0021C0E0[vars->i48])) {
            member = D_L23_001DF15C + ((*p & 0x7FFF) << 8);
            if (member == 0)
                break;
            member[0x21] = 0xFF;
            p++;
        }
        D_L23_0021C0E0[vars->i48] = 0;
    }
    vars->i10 = 0;
    vars->i30 = D_L23_001DDF9C > 0;
    vars->iA4 = -1;
    vars->iA8 = -1;
    vars->i160 = -1;
    vars->i164 = -1;
    vars->i168 = -1;
    vars->i38 = D_L23_001DDFA0 > 0;
    vars->i34 = 0;
    vars->i3C = 0;
    vars->iA0 = 0;
    vars->iAC = 0;
    vars->i68 = 0;
    vars->i64 = 0;
    vars->i10 = (s32)D_001A4BE0.hero_moby;
    vars->i1C = 0;
    vars->iB0 = 0;
    vars->i170 = 0;
    vars->i16C = -1;
    vars->f24 = 1.0f;
    vars->f20 = 1.0f;
    vars->f174 = 1.0f;
    qzero(&vars->q70);
    func_L23_003A38C8(moby);
}
/* localdecomp:end func_L23_003A2A08 */

/* localdecomp:start func_L23_003A2E78 */
extern u8 *D_L23_001DF15C;
__asm__(".extern D_L23_001DF15C, 16");
extern s32 D_001DBD14;
__asm__(".extern D_001DBD14, 16");
extern void func_L23_004CF590(s32, s32, void *);
extern void func_L01_004F50C8(void *a, void *b, s32 c, s32 d);

/* Gives the player control of the first linked moby (body kind 1, action 0x3F) and teleports the
   hero to it. */
void func_L23_003A2E78(u8 *controller) {
    s32 *vars = *(s32 **)(controller + 0x68);
    u8 *body;

    func_L23_004CF590(1, 0x3F, D_L23_001DF15C + (*vars << 8));
    body = D_L23_001DF15C + (*vars << 8);
    func_L01_004F50C8(body + 0x10, body + 0xF0, -1, 1);
    D_001DBD14 = 1;
}
/* localdecomp:end func_L23_003A2E78 */

/* localdecomp:start func_L23_003A2EF0 */
extern s32 func_L01_0047B3D8(void);
extern void func_L01_004D8820(u8);
extern void func_L23_004CF590(s32, s32, void *);
extern void func_L01_004F50C8(void *, void *, s32, s32);
extern u8 *D_L23_001DF15C;
__asm__(".extern D_L23_001DF15C, 16");

/* Gives the player control of the second linked moby (body kind 2, action 0x5A) and teleports
   the hero to it. */
void func_L23_003A2EF0(u8 *controller)
{
    u8 *vars = *(u8 **)(controller + 0x68);
    u8 *body;

    func_L01_0047B3D8();
    func_L01_004D8820(1);
    func_L23_004CF590(2, 0x5A, D_L23_001DF15C + (*(s32 *)(vars + 4) << 8));
    body = D_L23_001DF15C + (*(s32 *)(vars + 4) << 8);
    func_L01_004F50C8(body + 0x10, body + 0xF0, -1, 1);
}
/* localdecomp:end func_L23_003A2EF0 */

/* localdecomp:start func_L23_003A2F68 */
void func_L23_004E3428(s32, s32);
extern s32 D_001A71A4[];

/* Puts the player into action 0x74 (probably a held, no-control state) and sets the controller's
   hold timer to the given number of frames. */
void func_L23_003A2F68(void *controller, s32 frames) {
    void *vars;

    vars = *(void **)((u8 *)controller + 0x68);
    if (D_001A71A4[0] != 0x74) {
        func_L23_004E3428(0x74, 1);
    }
    *(s32 *)((u8 *)vars + 0x64) = frames;
}
/* localdecomp:end func_L23_003A2F68 */

/* localdecomp:start func_L23_003A2FB8 */
/* Ends the hold: if the player is in action 0x74, returns them to action 0x3F or 0x5A by the
   controller's phase, and clears the timer. */
void func_L23_003A2FB8(void *controller) {
    void *vars;

    vars = *(void **)((u8 *)controller + 0x68);
    if (D_001A71A4[0] == 0x74) {
        if (*(u8 *)((u8 *)controller + 0x95) == 1) {
            func_L23_004E3428(0x3F, 1);
        } else {
            func_L23_004E3428(0x5A, 1);
        }
    }
    *(s32 *)((u8 *)vars + 0x64) = 0;
}
/* localdecomp:end func_L23_003A2FB8 */

/* localdecomp:start func_L23_003A3020 */
extern f32 D_L23_001DDFA4;
__asm__(".extern D_L23_001DDFA4, 4");
extern f32 D_L23_001DDFA8;
__asm__(".extern D_L23_001DDFA8, 4");
extern f32 D_L23_001DDFAC;
__asm__(".extern D_L23_001DDFAC, 4");
extern f32 D_L23_001DDFB0;
__asm__(".extern D_L23_001DDFB0, 4");
extern s32 func_L01_003F2A50(s32, s32);
extern void func_L16_00402D30(s32, s32);
extern void func_L01_003F2AF8(s32, s32);

/* Maintains the fight's camera override: creates it while the hero is in state 0x5F or the
   opponent is in its mode 3, fades its settings to -1 otherwise, and removes it once unused. */
void func_L23_003A3020(u8 *controller, u8 *opponent)
{
    u8 *vars = *(u8 **)(controller + 0x68);
    u8 *opponent_vars = *(u8 **)(opponent + 0x68);
    CameraOverride *camera;

    if (D_001A71A4[0] == 0x5F) {
        if (*(s32 *)(vars + 0xB0) == 0) {
            *(s32 *)(vars + 0xB0) = func_L01_003F2A50(0, 5);
            if (*(s32 *)(vars + 0xB0) == 0)
                goto next;
        }
        ((CameraOverride *)*(s32 *)(vars + 0xB0))->xC = D_L23_001DDFB0;
        func_L16_00402D30(0, *(s32 *)(vars + 0xB0));
    } else if (*(s32 *)(vars + 0xB0) != 0) {
        ((CameraOverride *)*(s32 *)(vars + 0xB0))->xC = -1.0f;
    }
next:
    if (*(s32 *)(opponent_vars + 0x300) == 3 && opponent[0x95] != 2 && controller[0x20] == 6 && opponent != 0 &&
        opponent[0x20] != 0xFE && opponent[0x20] != 0xFD) {
        if (*(s32 *)(vars + 0xB0) == 0) {
            *(s32 *)(vars + 0xB0) = func_L01_003F2A50(0, 5);
            if (*(s32 *)(vars + 0xB0) == 0)
                return;
        }
        ((CameraOverride *)*(s32 *)(vars + 0xB0))->x4 = D_L23_001DDFAC;
        ((CameraOverride *)*(s32 *)(vars + 0xB0))->x8 = D_L23_001DDFA4;
        ((CameraOverride *)*(s32 *)(vars + 0xB0))->x0 = D_L23_001DDFA8;
        func_L16_00402D30(0, *(s32 *)(vars + 0xB0));
    } else {
        if (*(s32 *)(vars + 0xB0) == 0)
            return;
        ((CameraOverride *)*(s32 *)(vars + 0xB0))->x4 = -1.0f;
        ((CameraOverride *)*(s32 *)(vars + 0xB0))->x8 = -1.0f;
        ((CameraOverride *)*(s32 *)(vars + 0xB0))->x0 = -1.0f;
    }
    camera = (CameraOverride *)*(s32 *)(vars + 0xB0);
    if (camera != 0 && camera->xC < 0.0f && camera->x4 < 0.0f) {
        func_L01_003F2AF8(0, (s32)camera);
        *(s32 *)(vars + 0xB0) = 0;
    }
}
/* localdecomp:end func_L23_003A3020 */

/* localdecomp:start func_L23_003A31D8 */
extern u8 D_001A4C60[];
extern u8 *D_L23_001DF15C;
__asm__(".extern D_L23_001DF15C, 16");
extern G_003A31D8 D_001CCFD0;
extern s32 func_00382380(void *, s32, s32);
extern s32 func_L01_00445AD0(s32, s32, s32);
extern f32 func_L01_0040E570(void *, void *);
extern s32 func_0038CAD0(void *);
extern s32 func_00382498(s32, s32);
extern void func_003A2B68(s32, s32);
extern void func_003A1798(void);

/* Chooses the fight's voice lines from the hero's position, group progress, the opponent's state
   and the health difference, then starts the queued line when the voice stream is idle. */
void func_L23_003A31D8(u8 *controller)
{
    Vars_003A31D8 *vars = *(Vars_003A31D8 **)(controller + 0x68);
    s32 line;
    s32 t;
    f32 health_lead;

    if (controller[0x95] == 1) {
        if (vars->finished_line == 0x12) {
            if (vars->current_line != 1 && vars->finished_line != 1) vars->queued_line = 1;
            vars->finished_line = -1;
        }
        if ((u32)(vars->finished_line - 0x1D) < 5) {
            if (vars->current_line != 0 && vars->finished_line != 0) vars->queued_line = 0;
            vars->finished_line = -1;
        }
        if (vars->i50 >= 0 && func_00382380(D_001A4C60, vars->i50, 0) != 0) {
            if (vars->current_line != 2 && vars->finished_line != 2) vars->queued_line = 2;
            vars->i50 = -1;
        }
        if (vars->i54 >= 0 && func_00382380(D_001A4C60, vars->i54, 0) != 0) {
            if (vars->current_line != 3 && vars->finished_line != 3) vars->queued_line = 3;
            vars->i54 = -1;
        }
        if (vars->i58 >= 0 && func_00382380(D_001A4C60, vars->i58, 0) != 0 && func_L01_00445AD0(vars->i94, -1, 0) == 0) {
            if (vars->current_line != 7 && vars->finished_line != 7) vars->queued_line = 7;
            vars->i58 = -1;
        }
        if (vars->i5C >= 0 && func_00382380(D_001A4C60, vars->i5C, 0) != 0) {
            if (vars->current_line != 0x14 && vars->finished_line != 0x14) vars->queued_line = 0x14;
            vars->i5C = -1;
        }
        if (vars->i98 >= 0 && func_L01_00445AD0(vars->i98, -1, 0) == 0) {
            if (vars->current_line != 6 && vars->finished_line != 6) vars->queued_line = 6;
            vars->i98 = -1;
        }
        if (vars->i90 >= 0 && func_L01_00445AD0(vars->i90, -1, 0) == 0) {
            if (vars->current_line != 0x1C && vars->finished_line != 0x1C) vars->queued_line = 0x1C;
            vars->i90 = -1;
        }
        if (func_L01_0040E570(D_001A4C60, vars->last_hero_position) > 2.0f) {
            *(u128_t *)vars->last_hero_position = *(u128_t *)D_001A4C60;
            vars->idle_line_timer = func_00382498(500, 1000);
        } else if (func_0038CAD0(&vars->idle_line_timer) != 0) {
            line = func_00382498(0xE, 0xF);
            if (line != vars->current_line && line != vars->finished_line) vars->queued_line = line;
            vars->idle_line_timer = 1500;
        }
        if (vars->i44 >= 0 && func_00382380(D_001A4C60, vars->i44, 0) != 0) {
            if (vars->current_line != 0x17 && vars->finished_line != 0x17) vars->queued_line = 0x17;
            vars->i44 = -1;
        }
    } else if (controller[0x95] == 2) {
        if (vars->finished_line == 0x10) {
            if (vars->current_line != 1 && vars->finished_line != 1) vars->queued_line = 1;
            vars->finished_line = -1;
        }
        if ((u32)(vars->finished_line - 0x1D) < 5) {
            if (vars->current_line != 0 && vars->finished_line != 0) vars->queued_line = 0;
            vars->finished_line = -1;
        }
        t = *(s32 *)(*(u8 **)(D_L23_001DF15C + vars->iC * 0x100 + 0x68) + 0x390);
        if (t != vars->i16C) {
            if (t == 2) {
                if (vars->current_line != 4 && vars->finished_line != 4) vars->queued_line = 4;
            }
            if (t == 3) {
                if (vars->current_line != 0x11 && vars->finished_line != 0x11) vars->queued_line = 0x11;
            }
            if (t == 5) {
                if (vars->current_line != 5 && vars->finished_line != 5) vars->queued_line = 5;
            }
            if (t == 7) {
                if (vars->current_line != 0x13 && vars->finished_line != 0x13) vars->queued_line = 0x13;
            }
            vars->i16C = t;
        }
        if (vars->opponent_health_ratio <= 0.0f) {
            if (vars->current_line != 0x1B && vars->finished_line != 0x1B) vars->queued_line = 0x1B;
        } else {
            health_lead = vars->opponent_health_ratio - vars->hero_health_ratio;
            if (health_lead > 0.5f && vars->i1C < 5) {
                if (vars->current_line != 0x1A && vars->finished_line != 0x1A) vars->queued_line = 0x1A;
                vars->i1C = 5;
            } else if (health_lead > 0.4f && vars->i1C < 4) {
                if (vars->current_line != 0x16 && vars->finished_line != 0x16) vars->queued_line = 0x16;
                vars->i1C = 4;
            } else if (health_lead > 0.3f && vars->i1C < 3) {
                if (vars->current_line != 0x15 && vars->finished_line != 0x15) vars->queued_line = 0x15;
                vars->i1C = 3;
            } else if (health_lead > 0.2f && vars->i1C < 2) {
                if (vars->current_line != 0x19 && vars->finished_line != 0x19) vars->queued_line = 0x19;
                vars->i1C = 4;
            } else if (health_lead > 0.4f && vars->i1C < 1) {
                if (vars->current_line != 0x18 && vars->finished_line != 0x18) vars->queued_line = 0x18;
                vars->i1C = 1;
            }
        }
    }
    if (D_001CCFD0.i6C == 0 && D_001CCFD0.i24 == -1 && D_001CCFD0.i94 == 0) {
        if (vars->current_line >= 0) {
            vars->finished_line = vars->current_line;
            vars->current_line = -1;
        }
        t = vars->queued_line;
        if (t >= 0) {
            vars->queued_line = -1;
            vars->current_line = t;
            func_003A2B68((vars->line_sounds[t] & 0x3FFF) + 6000, 0);
        }
    }
    if (D_001CCFD0.h76 == 0 && D_001CCFD0.h9E == 3 && D_001CCFD0.h98 < 0x1B58) {
        func_003A1798();
    }
}
/* localdecomp:end func_L23_003A31D8 */

/* localdecomp:start func_L23_003A3860 */
extern s32 func_0038CAD0(void *);
void func_L23_003A2FB8(void *);
extern s32 D_001A71A4[];

/* Counts the controller's frame counter and hold timer, and ends the hold when the timer runs
   out. */
void func_L23_003A3860(void *controller) {
    u8 *vars;

    vars = *(u8 **)((u8 *)controller + 0x68);
    *(u16 *)((u8 *)controller + 0x96) += 1;
    func_0038CAD0(vars + 0x64);
    if (D_001A71A4[0] == 0x74 && *(s32 *)(vars + 0x64) <= 0) {
        func_L23_003A2FB8(controller);
    }
}
/* localdecomp:end func_L23_003A3860 */

/* localdecomp:start func_L23_003A38C8 */
extern f32 D_L23_001DDFCC;
__asm__(".extern D_L23_001DDFCC, 4");
extern f32 D_L23_001DDFD0;
__asm__(".extern D_L23_001DDFD0, 4");
extern f32 D_L23_001DDFD4;
__asm__(".extern D_L23_001DDFD4, 4");
extern f32 D_L23_001DDFD8;
__asm__(".extern D_L23_001DDFD8, 4");
extern f32 D_L23_001DDFDC;
__asm__(".extern D_L23_001DDFDC, 4");
extern f32 D_L23_001DDFE0;
__asm__(".extern D_L23_001DDFE0, 4");
extern f32 D_L23_001DDFE4;
__asm__(".extern D_L23_001DDFE4, 4");
extern f32 D_L23_001DDFE8;
__asm__(".extern D_L23_001DDFE8, 4");
extern f32 D_L23_001DDFEC;
__asm__(".extern D_L23_001DDFEC, 4");
extern f32 D_L23_001DDFF0;
__asm__(".extern D_L23_001DDFF0, 4");
extern f32 D_L23_001DDFF4;
__asm__(".extern D_L23_001DDFF4, 4");
extern f32 D_L23_001DDFF8;
__asm__(".extern D_L23_001DDFF8, 4");
extern f32 D_L23_001DDFFC;
__asm__(".extern D_L23_001DDFFC, 4");
extern f32 D_L23_001DE004;
__asm__(".extern D_L23_001DE004, 4");
extern f32 D_L23_001DE008;
__asm__(".extern D_L23_001DE008, 4");
extern f32 D_L23_001DE00C;
__asm__(".extern D_L23_001DE00C, 4");
extern f32 D_L23_001DE010;
__asm__(".extern D_L23_001DE010, 4");
extern char D_L23_001DE018[];
extern void func_L01_003EDD80(s32);
extern s32 func_003B5060(s32);
extern s32 func_003E8630(s32, s32);
extern s32 func_003E8EF0(s32, s32, s32, f32, f32, f32, f32, f32);
extern s32 func_003E51F8(s32);
extern s32 func_L01_00517538(s32, f32, f32);
extern s32 func_L01_005170B8(s32, s32);
extern s32 func_L01_00516B90(s32, s32, s32);
extern s32 func_L01_00516470(s32, f32, f32);
extern s32 func_L01_00517190(s32, s32);
extern s32 func_003EA778(s32);
extern s32 func_L01_00516FD8(s32, s32);
extern s32 func_L01_00518670(s32, s32, s32);
extern s32 func_003E8348(s32, s32);

/* Creates the fight HUD: container 0x730000 with the two health panels and a third counter
   panel, with their models, sprites and number texts. */
void func_L23_003A38C8(u8 *controller)
{
    func_L01_003EDD80(0);
    func_003B5060(0x730000);
    func_003B5060(0x73000F);
    func_003E8630(0x730000, 0x73000F);
    func_003E8EF0(0x730010, 0x74, 0x331465B7, D_L23_001DDFD4 + D_L23_001DE004, D_L23_001DDFCC + D_L23_001DE008, D_L23_001DE00C, D_L23_001DE010, 0.0f);
    func_003E8630(0x73000F, 0x730010);
    func_003E8EF0(0x730011, 0x73, 0x332299DE, D_L23_001DDFD4 + D_L23_001DE004, D_L23_001DDFCC + D_L23_001DE008, D_L23_001DE00C, D_L23_001DE010, 0.0f);
    func_003E8630(0x73000F, 0x730011);
    func_003E8EF0(0x730012, 0x75, 0x8066CCFF, D_L23_001DDFD4 + D_L23_001DE004, D_L23_001DDFCC + D_L23_001DE008, D_L23_001DE00C, D_L23_001DE010, 0.0f);
    func_003E8630(0x73000F, 0x730012);
    func_003E8EF0(0x730001, 0x71, 0x331465B7, D_L23_001DDFD4, D_L23_001DDFCC, 1.0f, 1.0f, 0.0f);
    func_003E8630(0x730000, 0x730001);
    func_003E8EF0(0x730002, 0x72, 0x8066CCFF, D_L23_001DDFD4, D_L23_001DDFCC, 1.0f, 1.0f, 1.0f);
    func_003E8630(0x730000, 0x730002);
    func_003E8EF0(0x730003, 0x70, 0x332299DE, D_L23_001DDFD4, D_L23_001DDFCC, 1.0f, 1.0f, 0.0f);
    func_003E8630(0x730000, 0x730003);
    func_003E51F8(0x730004);
    func_L01_00517538(0x730004, D_L23_001DDFE0, D_L23_001DDFE0);
    func_L01_005170B8(0x730004, 0x8066CCFF);
    func_L01_00516B90(0x730004, 3, 3);
    func_L01_00516470(0x730004, D_L23_001DDFD4 + D_L23_001DDFE4, D_L23_001DDFCC + D_L23_001DDFE8);
    func_L01_00517190(0x730004, 0xED47);
    func_003E8630(0x730000, 0x730004);
    func_003EA778(0x730005);
    func_L01_005170B8(0x730005, 0x8066CCFF);
    func_L01_00517538(0x730005, 0.5f, 0.1f);
    func_L01_00516470(0x730005, D_L23_001DDFD4, D_L23_001DDFCC + 0.05f);
    func_L01_00516B90(0x730005, 3, 3);
    func_L01_00516FD8(0x730005, (s32)D_L23_001DE018);
    func_L01_00518670(0x730005, 1, 1);
    func_003E8EF0(0x730006, 0x71, 0x331465B7, D_L23_001DDFD0, D_L23_001DDFCC, -1.0f, 1.0f, 0.0f);
    func_003E8630(0x730000, 0x730006);
    func_003E8EF0(0x730007, 0x72, 0x8066CCFF, D_L23_001DDFD0, D_L23_001DDFCC, -1.0f, 1.0f, 1.0f);
    func_003E8630(0x730000, 0x730007);
    func_003E8EF0(0x730008, 0x70, 0x332299DE, D_L23_001DDFD0, D_L23_001DDFCC, -1.0f, 1.0f, 0.0f);
    func_003E8630(0x730000, 0x730008);
    func_003E51F8(0x730009);
    func_L01_00517538(0x730009, D_L23_001DDFE0, D_L23_001DDFE0);
    func_L01_005170B8(0x730009, 0x8066CCFF);
    func_L01_00516B90(0x730009, 3, 3);
    func_L01_00516470(0x730009, D_L23_001DDFD0 - D_L23_001DDFE4 + 0.004f, D_L23_001DDFCC + D_L23_001DDFE8 + 0.004f);
    func_L01_00517190(0x730009, 0xED46);
    func_003E8630(0x730000, 0x730009);
    func_003EA778(0x73000A);
    func_L01_005170B8(0x73000A, 0x8066CCFF);
    func_L01_00517538(0x73000A, 0.5f, 0.1f);
    func_L01_00516470(0x73000A, D_L23_001DDFD0, D_L23_001DDFCC + 0.05f);
    func_L01_00516B90(0x73000A, 3, 3);
    func_L01_00516FD8(0x73000A, (s32)D_L23_001DE018);
    func_L01_00518670(0x73000A, 1, 1);
    func_003E8EF0(0x73000B, 0x77, 0x331465B7, D_L23_001DDFD8, D_L23_001DDFDC, 1.0f, 1.0f, D_L23_001DDFFC);
    func_003E8630(0x730000, 0x73000B);
    func_003E8EF0(0x73000C, 0x76, 0x332299DE, D_L23_001DDFD8, D_L23_001DDFDC, 1.0f, 1.0f, D_L23_001DDFFC);
    func_003E8630(0x730000, 0x73000C);
    func_003E51F8(0x73000D);
    func_L01_00517538(0x73000D, D_L23_001DDFE0, D_L23_001DDFE0);
    func_L01_005170B8(0x73000D, 0x8066CCFF);
    func_L01_00516B90(0x73000D, 3, 3);
    func_L01_00516470(0x73000D, D_L23_001DDFD8 + D_L23_001DDFEC, D_L23_001DDFDC + D_L23_001DDFF0);
    func_L01_00517190(0x73000D, 0xED48);
    func_003E8630(0x730000, 0x73000D);
    func_003EA778(0x73000E);
    func_L01_005170B8(0x73000E, 0x8066CCFF);
    func_L01_00517538(0x73000E, D_L23_001DDFE0 * 5.0f, D_L23_001DDFE0);
    func_L01_00516470(0x73000E, D_L23_001DDFD8 + D_L23_001DDFF4, D_L23_001DDFDC + D_L23_001DDFF8);
    func_L01_00516B90(0x73000E, 1, 3);
    func_L01_00516FD8(0x73000E, (s32)D_L23_001DE018);
    func_L01_00518670(0x73000E, 1, 1);
    func_003E8630(0x730000, 0x73000E);
    func_003E8348(0, 0x730000);
}
/* localdecomp:end func_L23_003A38C8 */

/* localdecomp:start func_L23_003A3FC8 */
s32 func_L01_00516AA0(s32, s32, s32);

/* Shows or hides the fight HUD. */
void func_L23_003A3FC8(u8 *controller, s32 visible) {
    if (visible != 0) {
        func_L01_00516AA0(0x730000, 1, 1);
        return;
    }
    func_L01_00516AA0(0x730000, 1, 0);
}
/* localdecomp:end func_L23_003A3FC8 */
