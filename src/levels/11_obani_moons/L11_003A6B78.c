#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L11_003A6B78 */
__asm__(".extern D_L11_001DEA54, 16");
extern f32 D_L11_001DEA54;
extern void func_L01_004AA7E8(void *, s32);

/* Hides the moby and stops its sounds unless the gravity center's Y is 200 (probably meaning the
   hero is on one particular moon); otherwise shows it with its class's collision. */
void func_L11_003A6B78(u8 *moby)
{
    u8 *moby_class;

    if (D_L11_001DEA54 != 200.0f) {
        *(s32 *)(moby + 0x98) = 0;
        *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x41) & 0xEFFF;
        func_L01_004AA7E8(moby, 1);
    } else {
        moby_class = *(u8 **)(moby + 0x24);
        *(u16 *)(moby + 0x34) &= 0xFFBE;
        *(u16 *)(moby + 0x34) |= *(u16 *)(moby_class + 0x44) & 0x1000;
        *(s32 *)(moby + 0x98) = *(s32 *)(moby_class + 0x10);
    }
}
/* localdecomp:end func_L11_003A6B78 */

/* localdecomp:start func_L11_003A6BF8 */
typedef int q_3A6BF8 __attribute__((mode(TI)));
typedef struct { u8 pad0[0x35C]; u8 *f35C; s32 f360; } G_3A6BF8;
extern G_3A6BF8 D_001A4BE0;
extern void func_L01_004450F0(u8 *, s32, s32);
extern void func_003C48A8(void *, void *);
extern void func_003C4DA8(void *, void *, void *, void *);
extern void func_L01_00459C50(s32);

/* Update of a moving platform: records its motion for moving collision, and awards skill point
   0xE while the hero stands on a moby of class 0x1B93. */
void func_L11_003A6BF8(u8 *moby)
{
    u8 *pvars = *(u8 **)(moby + 0x68);
    vu0_v4 movement;
    G_3A6BF8 *hero;

    if (moby[0x20] == 0) {
        *(s32 *)(pvars + 0x6C) |= 1;
        func_L01_004450F0(moby, 1, -1);
        *(q_3A6BF8 *)(pvars + 0x70) = *(q_3A6BF8 *)(moby + 0x10);
        *(q_3A6BF8 *)(pvars + 0x80) = *(q_3A6BF8 *)(moby + 0x10);
        return;
    }
    vec_sub_ba(&movement, moby + 0x10, pvars + 0x70);
    func_003C48A8(moby + 0xC0, moby + 0xF0);
    func_003C4DA8(pvars + 0x30, &movement, pvars + 0x80, moby + 0xF0);
    *(q_3A6BF8 *)(pvars + 0x70) = *(q_3A6BF8 *)(moby + 0x10);
    *(q_3A6BF8 *)(pvars + 0x80) = *(q_3A6BF8 *)(moby + 0xF0);
    hero = &D_001A4BE0;
    if (hero->f360 != 0 && hero->f35C != 0 && *(s16 *)(hero->f35C + 0xAA) == 0x1B93) {
        func_L01_00459C50(0xE);
    }
}
/* localdecomp:end func_L11_003A6BF8 */

/* localdecomp:start func_L11_003A6CE0 */
__asm__(".extern D_L11_001D66B0, 16");
extern u8 D_L11_001D66B0;
extern u8 D_001A30B0[];
extern u16 D_001A8C40[];
extern s32 func_L01_004AA710(void *, s32);
extern s32 func_003A52A0(s32, s32, void *);
extern void func_00382580(void *, f32, f32);
extern u8 *func_L01_0046B458(void *, s32, f32, f32, s32, s32, s32, void *, f32, s32);
extern s32 func_L01_00456250(void *);

/* Keeps the moby's looping sound playing and emits two sparkles near it every 8 frames. When
   triggered it sets D_001A8C40 to 0xFFFF. */
void func_L11_003A6CE0(u8 *moby)
{
    s32 *pvars = *(s32 **)(moby + 0x68);
    vu0_v4 position;
    s32 sound_slot;
    u8 *e;
    s32 t;

    if (func_L01_004AA710(moby, pvars[1]) == 0) {
        sound_slot = pvars[1];
        if (sound_slot == -1) {
            goto spawn;
        }
        e = D_001A30B0 + (sound_slot << 7);
        if (*(u8 **)(e + 0xDC) != moby || e[0xD0] == 0) {
spawn:
            pvars[1] = func_003A52A0(0, 4, moby);
        }
    }
    t = *(u16 *)(moby + 0x96) + 1;
    *(u16 *)(moby + 0x96) = t;
    if ((u16)t >= 8) {
        func_00382580(&position, 3.0f, 3.0f);
        vec_add_ba(&position, moby + 0x10, &position);
        func_L01_0046B458(&position, 0x21, 6.0f, 0.0f, 0xFFFF0707, 0, 3, &D_L11_001D66B0, 0.0f, 0);
        func_L01_0046B458(&position, 0x21, 3.0f, 0.0f, 0x9F7F7F7F, 0, -3, &D_L11_001D66B0, 0.0f, 0);
        *(u16 *)(moby + 0x96) = 0;
    }
    if (func_L01_00456250(moby) != 0) {
        D_001A8C40[0] = 0xFFFF;
    }
}
/* localdecomp:end func_L11_003A6CE0 */
