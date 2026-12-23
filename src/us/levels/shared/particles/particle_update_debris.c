/* NTSC-U counterpart of func_L01_00475910 (src/levels/shared/L01_00472C98.c). */
#include "common.h"
#include "vu0.h"
extern u8 func_0037E208(s32, s32);
extern s32 func_0037E1D8(s32);
extern s32 func_003894A0(s32, s32, f32);
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
extern s32 func_003883C8(void *);
extern void func_003C7CE0(u8 *);
extern void func_L01_004C6EC8(void *, void *);
#include "vu0.h"
extern u8 func_0037E208(s32, s32);
#include "vu0.h"
extern s32 func_003883C8(void *p);
extern void func_003C7CE0(u8 *a0);
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
extern s32 func_003883C8(void *p);
extern void func_003C7CE0(u8 *a0);
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "structs/hero.h"
extern struct Hero D_001A4BE0;
extern s32 func_003883C8(void *p);
extern void func_003C7CE0(u8 *);
extern s32 func_003894A0(s32, s32, f32);
extern u8 *D_L01_00221174_00472100[];


/* localdecomp:start func_L01_00472100 */
#include "vu0.h"
#include "structs/hero.h"
extern struct Hero D_001A4BE0;
typedef struct { u8 pad[0x140]; f32 x, y; } View_00475910;
extern u8 D_L01_001E2900[];
extern u8 *D_L01_00221174_00472100[];
void func_L01_00472100(u8 *p) {
    extern void func_L01_004C6EC8(void *, void *);
    extern s32 func_003894A0(s32, s32, f32);
    extern f32 func_00388A28(f32, f32);
    extern f32 func_L01_00440918(f32, f32);
    extern f32 func_00389380(f32, f32);
    extern f32 func_00388960(f32);
    extern f32 func_00388978(f32);
    extern u8 func_0037E208(s32, s32);
    extern s32 func_0037E1D8(s32);
    extern u8 *func_L01_0046DCB8(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
    extern s32 func_003883C8(void *);
    extern void func_003C7CE0(u8 *);
    f32 pos[4], vel[4];
    f32 *velocity;
    u8 *s = p + 0x20;
    u8 *created;
    f32 angle, random;
    s32 life, spin;
    func_L01_004C6EC8(p + 0x10, p + 0x10);
    if (s[0x1C] == 0) {
        *(s32 *)(p + 4) = func_003894A0(0x7F232323, 0x7F373737, (f32)*(s16 *)(p + 0xA) * *(f32 *)(s + 0x10));
    } else if (s[0x1C] == 1) {
        if (*(f32 *)(p + 0x18) > *(f32 *)(s + 0x14)) {
            __asm__("lqc2 $vf1, %0\n\tlqc2 $vf2, %1\n\tvadd.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, %0"
                : "+m"(*(vu0_v4 *)(p + 0x10)) : "m"(*(vu0_v4 *)(p + 0x20)) : "vf1", "vf2");
            *(f32 *)(s + 8) -= *(f32 *)(s + 0xC);
        } else if (s[0x1D]) {
            angle = func_00388A28(D_001A4BE0.pos.x - ((View_00475910 *)D_L01_001E2900)->x, D_001A4BE0.pos.y - ((View_00475910 *)D_L01_001E2900)->y);
            func_L01_00440918(1.0f, 2.0f);
            pos[0] = *(f32 *)(p + 0x10) + func_L01_00440918(0.0f, 0.15f);
            pos[1] = *(f32 *)(p + 0x14) + func_L01_00440918(0.0f, 0.15f);
            pos[2] = *(f32 *)(p + 0x18) + 0.1f;
            random = func_00389380(angle, func_L01_00440918(0.0f, -6.2831855f));
            vel[0] = func_00388960(random) * 0.0333333351f;
            vel[1] = func_00388978(random) * 0.0333333351f;
            velocity = vel;
            vel[2] = 0.0f;
            life = (func_0037E208(10, 30));
            spin = func_0037E208(-2, -4);
            created = func_L01_0046DCB8(pos, velocity, life, 0x202020, spin, 127, 0, 189000.0f, 84000.0f, 0.0f, 0);
            if (created) {
                created[2] = D_L01_00221174_00472100[0][0];
                created[3] = func_0037E1D8(6) ? 72 : 68;
            }
            s[0x1D] = 0;
        }
    } else if (s[0x1C] == 2) {
        *(s32 *)(p + 4) = func_003894A0(0x00232323, 0x7F232323, (f32)*(s16 *)(p + 0xA) * *(f32 *)(s + 0x10));
    }
    if (func_003883C8(p + 0xA) && s[0x1C] == 0) {
        s[0x1C] = 1;
        *(s16 *)(p + 0xA) = 300;
    } else if (func_003883C8(p + 0xA) && s[0x1C] == 1) {
        s[0x1C] = 2;
        *(s16 *)(p + 0xA) = 150;
        *(f32 *)(s + 0x10) = 0.00666666683f;
    } else if (func_003883C8(p + 0xA) && s[0x1C] == 2) {
        func_003C7CE0(p);
    }
}
/* localdecomp:end func_L01_00472100 */
