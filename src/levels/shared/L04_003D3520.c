#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L04_003D3520 */
typedef void (*Fn_L04_003D3520)(u8 *);

extern u8 D_001A30B0[];
extern void func_003A4F28(s32);
extern Fn_L04_003D3520 *func_L01_0043B548(s32, s32);
extern void func_0038CE20(void *, void *, f32);
extern s32 func_L01_003303B8(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_003C3A10(void *, s32, s32, s32);
extern void func_L01_004450F0(void *, s32, s32);

/* Destroys the mountable object: stops its sound, spawns an explosion and changes its animation
   and state. In state 2 (hero mounted) it sets a delay of 180 frames at pvar +0x98 unless class
   0x19E1's handler says otherwise. */
void func_L04_003D3520(u8 *moby, u8 *pvars) {
    vu0_v4 blast_pos;
    s32 sound_index;
    u8 *sound_slot;

    sound_index = *(s32 *)(pvars + 0xBC);
    if (sound_index != -1) {
        sound_slot = D_001A30B0 + (sound_index << 7);
        if (*(u8 **)(sound_slot + 0xDC) == moby && sound_slot[0xD0] != 0) {
            func_003A4F28(sound_index);
        }
    }
    *(s32 *)(pvars + 0xBC) = -1;
    if (moby[0x20] == 2) {
        *(s32 *)(pvars + 0x90) = 1;
        if (*(s32 *)(pvars + 0x70) != 0 && ((s32 (*)(u8 *))func_L01_0043B548(0x19E1, 0x6C)[18])(moby) != 0) {
            *(s32 *)(pvars + 0x98) = 0;
        } else {
            *(s32 *)(pvars + 0x98) = 0xB4;
        }
        func_0038CE20(&blast_pos, moby + 0xC0, 5.0f);
        vec_add_ab(&blast_pos, &blast_pos, moby + 0x10);
        func_L01_003303B8(&blast_pos, 1, 0x19, 0x14, 0x14, 0x14, 0x2D, 2, 1.0f, 0.0f, 0.0f, 2.0f,
                          1, 1, 1, 0, 1, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF,
                          0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
        func_003C3A10(moby, 3, 0, 1);
        func_L01_004450F0(moby, 5, -1);
    } else {
        *(s32 *)(pvars + 0x98) = 0;
        func_L01_003303B8(moby + 0x10, 1, 0x19, 0x14, 0x14, 0x14, 0x2D, 2, 1.0f, 0.0f, 0.0f, 2.0f,
                          1, 1, 1, 0, 1, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF,
                          0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
        func_003C3A10(moby, 0, 0, 1);
        func_L01_004450F0(moby, 5, -1);
    }
    if (*(s32 *)(pvars + 0x70) != 0) {
        func_L01_0043B548(0x19E1, 0x6C)[1](moby);
    }
}
/* localdecomp:end func_L04_003D3520 */

/* localdecomp:start func_L04_003D37F8 */
typedef int Q_003D37F8 __attribute__((mode(TI)));
typedef struct { f32 x,y,z,w; } __attribute__((aligned(16))) V_003D37F8;
extern s32 D_L04_001DF940;
extern f32 func_L01_00443A18(f32, f32);
extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern f32 func_003824E0(f32, f32);
extern s32 func_00382498(s32, s32);
extern void func_0038CE20(void *, void *, f32);
extern void func_L01_004668A0(void *, void *, s32, s32, s32, f32);

/* Every other frame, emits a smoke puff from a random point around the moby, rising with a small
   random velocity and a random grey tint; the source angle wanders from call to call. */
void func_L04_003D37F8(u8 *moby, u8 *pvars) {
    V_003D37F8 pos, velocity, offset;
    s32 grey, color;
    f32 size;
    V_003D37F8 *velocity_ptr;
    if (!(D_L04_001DF940 & 1)) {
        *(f32 *)(pvars + 0x9C) = func_0038DAB8(*(f32 *)(pvars + 0x9C), func_L01_00443A18(0.052359879f, 0.104719758f));
        *(Q_003D37F8 *)&pos = *(Q_003D37F8 *)(moby + 0x10);
        pos.z += 1.0f;
        pos.x += func_0038D098(*(f32 *)(pvars + 0x9C)) * func_L01_00443A18(0.5f, 1.0f);
        pos.y += func_0038D0B0(*(f32 *)(pvars + 0x9C)) * func_L01_00443A18(0.5f, 1.0f);
        if (*(s32 *)(pvars + 0x90)) {
            func_0038CE20(&offset, moby + 0xC0, 3.0f);
            vec_add_ab(&pos, &offset, &pos);
        }
        velocity.x = func_0038D098(*(f32 *)(pvars + 0x9C)) * (func_003824E0(0.5f, 2.0f) * 0.020000001f);
        velocity.y = func_0038D0B0(*(f32 *)(pvars + 0x9C)) * (func_003824E0(0.5f, 2.0f) * 0.020000001f);
        velocity.z = 0.0f;
        velocity.z = func_003824E0(0.040000003f, 0.100000009f);
        grey = func_00382498(0x10, 0x20);
        color = (grey << 16) | 0x80000000 | (grey << 8) | grey;
        velocity_ptr = &velocity;
        size = func_003824E0(3.0f, 5.0f) * 210000.0f;
        func_L01_004668A0(&pos, velocity_ptr, color, 0x101010, (func_00382498(0x50, 0x78) * 5 + 2) / 6, size);
    }
}
/* localdecomp:end func_L04_003D37F8 */

/* localdecomp:start func_L04_003D3A30 */
typedef struct {
    u8 pad0[0x1C];
    s32 w1C;
    u8 pad20[0x54 - 0x20];
    u8 b54;
    u8 pad55[0x70 - 0x55];
    s32 w70;
} S_003D3A30;
typedef struct {
    u8 pad0[0x80];
    u8 b80;
    u8 b81;
    u8 b82;
    u8 pad83[0xD0 - 0x83];
    s32 wD0;
    s32 wD4;
} D_003D3A30;
typedef struct {
    u8 pad0[0x43];
    u8 b43;
    u8 pad44[0x68 - 0x44];
    void *w68;
} M_003D3A30;

/* Copies settings from another moby's pvars into this one's: a byte at +0x54 and, depending on
   the type word at +0x1C, three mode bytes and an id. Restarts animation 0 if a different one is
   playing. */
void func_L04_003D3A30(M_003D3A30 *moby, M_003D3A30 *source) {
    S_003D3A30 *source_vars = source->w68;
    D_003D3A30 *vars = moby->w68;
    s32 type;
    vars->b80 = source_vars->b54;
    type = source_vars->w1C;
    if (type == 2) {
        vars->b81 = 1;
        vars->b82 = 1;
        vars->wD0 = -1;
        vars->wD4 = 0;
    } else if (type == 3) {
        vars->b82 = 2;
        vars->wD0 = source_vars->w70;
        vars->wD4 = 0;
    } else {
        vars->b81 = *(u8 *)&source_vars->w1C;
        vars->wD0 = -1;
        vars->b82 = 0;
        vars->wD4 = 0;
    }
    if (moby->b43) {
        func_003C3A10(moby, 0, 0, 0);
    }
}
/* localdecomp:end func_L04_003D3A30 */

/* localdecomp:start func_L04_003D3AC8 */
typedef void (*Fn_003CF2A0)(u8 *);
extern Fn_003CF2A0 *func_L01_0043B548(s32, s32);
typedef struct { u8 pad0[0x10]; s32 w10; } Q_3D3AC8;
typedef struct { u8 pad0[0x24]; Q_3D3AC8 *w24; u8 pad28[0x98 - 0x28]; s32 w98; } R_3D3AC8;
typedef struct {
    u8 pad0[0x19E0];
    s32 w19E0;
    u8 pad19E4[0x25C0 - 0x19E4];
    R_3D3AC8 *w25C0;
    u8 pad25C4[0x25E5 - 0x25C4];
    u8 b25E5;
} G_3D3AC8;
typedef struct { u8 pad0[0x20]; u8 b20; u8 padBC[0xBC - 0x21]; u8 bBC; } M_3D3AC8;
extern G_3D3AC8 D_001A4BE0;
__asm__(".extern D_001A4BE0, 16");
extern void func_L01_003EB5E0(s32, s32);
extern void func_L04_003D3EE0(void);
extern void func_L04_0050CB28(s32, s32);
extern void func_L01_004450F0(void *, s32, s32);
extern void func_L01_00456230(void *, s32);
extern void func_003C3A10(void *, s32, s32, s32);
/* If the hero is on the mountable object (state 2), takes him off: ends the scripted camera,
   releases its HUD, restores hero state and resets the object to state 1. Always runs class
   0x19E1's handler afterwards. */
void func_L04_003D3AC8(M_3D3AC8 *moby) {
    u8 state = moby->b20;
    if (state == 2) {
        func_L01_003EB5E0(0, 0);
        func_L04_003D3EE0();
        D_001A4BE0.w25C0->w98 = D_001A4BE0.w25C0->w24->w10;
        D_001A4BE0.b25E5 = 0;
        func_L04_0050CB28(0, 1);
        D_001A4BE0.w19E0 = 0;
        moby->bBC = state;
        func_L01_004450F0(moby, 1, -1);
        func_L01_00456230(moby, 0);
        func_003C3A10(moby, 0, 0, 1);
    }
    (*func_L01_0043B548(0x19E1, 0x6C))((u8 *)moby);
}
/* localdecomp:end func_L04_003D3AC8 */

/* localdecomp:start func_L04_003D3B90 */
extern f32 D_L04_001DEBDC_003D3B90;
extern f32 D_L04_001DEBE0_003D3B90;
extern f32 D_L04_001DEBE4_003D3B90;
extern f32 D_L04_001DEBE8_003D3B90;
extern f32 D_L04_001DEBEC_003D3B90;
extern f32 D_L04_001DEBF0_003D3B90;
extern f32 D_L04_001DEBF4_003D3B90;
extern f32 D_L04_001DEBF8_003D3B90;
extern f32 D_L04_001DEBFC_003D3B90;
extern f32 D_L04_001DEC00_003D3B90;
extern f32 D_L04_001DEC08_003D3B90;
extern s32 D_L04_001DEC0C_003D3B90;
extern s32 D_L04_001DEC10_003D3B90;
__asm__(".extern D_L04_001DEBDC_003D3B90, 4");
__asm__(".extern D_L04_001DEBE0_003D3B90, 4");
__asm__(".extern D_L04_001DEBE4_003D3B90, 4");
__asm__(".extern D_L04_001DEBE8_003D3B90, 4");
__asm__(".extern D_L04_001DEBEC_003D3B90, 4");
__asm__(".extern D_L04_001DEBF0_003D3B90, 4");
__asm__(".extern D_L04_001DEBF4_003D3B90, 4");
__asm__(".extern D_L04_001DEBF8_003D3B90, 4");
__asm__(".extern D_L04_001DEBFC_003D3B90, 4");
__asm__(".extern D_L04_001DEC00_003D3B90, 4");
__asm__(".extern D_L04_001DEC08_003D3B90, 4");
__asm__(".extern D_L04_001DEC0C_003D3B90, 4");
__asm__(".extern D_L04_001DEC10_003D3B90, 4");
extern void func_L01_00521C88_003D3B90(s32);
extern s32 func_003B5060(s32);
extern s32 func_003E51F8(s32);
extern s32 func_L01_00516470_003D3B90(s32, f32, f32);
extern void func_L01_00517538_003D3B90(s32 a0, f32 a1, f32 a2);
extern s32 func_L01_005170B8_003D3B90(s32, s32);
extern void func_L01_00516B90_003D3B90(s32, s32, s32);
extern void func_003EA610(s32);
extern void func_L01_00516640_003D3B90(s32, f32, f32);
extern void func_L01_00517340_003D3B90(s32, s32, s32, s32, s32);
extern s32 func_L01_00517190_003D3B90(s32, s32);
extern s32 func_003E8630(s32, s32);
extern s32 func_003E8348(s32, s32);

/* Builds the mounted object's HUD: a container (GUI id 0x490000) holding six child elements,
   with positions, sizes and colors taken from tuning globals, and assigns it to GUI slot 13. */
void func_L04_003D3B90(void)
{
    func_L01_00521C88_003D3B90(1);
    func_003B5060(0x490000);

    func_003E51F8(0x490001);
    func_L01_00516470_003D3B90(0x490001, D_L04_001DEBDC_003D3B90, D_L04_001DEBF4_003D3B90);
    func_L01_00517538_003D3B90(0x490001, D_L04_001DEBE0_003D3B90, D_L04_001DEBE4_003D3B90);
    func_L01_005170B8_003D3B90(0x490001, 0x331465B7);
    func_L01_00516B90_003D3B90(0x490001, 3, 3);

    func_003EA610(0x490002);
    func_L01_00516470_003D3B90(0x490002, D_L04_001DEBDC_003D3B90, D_L04_001DEBF4_003D3B90);
    func_L01_00517538_003D3B90(0x490002, D_L04_001DEBE0_003D3B90, D_L04_001DEBE4_003D3B90);
    func_L01_00516640_003D3B90(0x490002, D_L04_001DEBE8_003D3B90, D_L04_001DEBEC_003D3B90);
    func_L01_005170B8_003D3B90(0x490002, 0x332299DE);
    func_L01_00516B90_003D3B90(0x490002, 3, 3);

    func_003EA610(0x490003);
    func_L01_00516470_003D3B90(0x490003, D_L04_001DEBF0_003D3B90, D_L04_001DEBF4_003D3B90);
    func_L01_00517538_003D3B90(0x490003, D_L04_001DEBFC_003D3B90, D_L04_001DEBF8_003D3B90);
    func_L01_00516640_003D3B90(0x490003, D_L04_001DEBE8_003D3B90, D_L04_001DEBEC_003D3B90);
    func_L01_005170B8_003D3B90(0x490003, 0x332299DE);
    func_L01_00516B90_003D3B90(0x490003, 1, 3);

    func_003E51F8(0x490004);
    func_L01_00516470_003D3B90(0x490004, D_L04_001DEBDC_003D3B90 - D_L04_001DEC00_003D3B90, D_L04_001DEBF4_003D3B90);
    func_L01_00517538_003D3B90(0x490004, 0.0f, D_L04_001DEBF8_003D3B90);
    func_L01_005170B8_003D3B90(0x490004, 0x706EC8FF);
    func_L01_00516B90_003D3B90(0x490004, 2, 3);
    func_L01_00517340_003D3B90(0x490004, D_L04_001DEC10_003D3B90, D_L04_001DEC0C_003D3B90, D_L04_001DEC10_003D3B90, D_L04_001DEC0C_003D3B90);

    func_003E51F8(0x490005);
    func_L01_00516470_003D3B90(0x490005, D_L04_001DEBDC_003D3B90 + D_L04_001DEC00_003D3B90, D_L04_001DEBF4_003D3B90);
    func_L01_00517538_003D3B90(0x490005, 0.0f, D_L04_001DEBF8_003D3B90);
    func_L01_005170B8_003D3B90(0x490005, 0x706EC8FF);
    func_L01_00516B90_003D3B90(0x490005, 1, 3);
    func_L01_00517340_003D3B90(0x490005, D_L04_001DEC0C_003D3B90, D_L04_001DEC10_003D3B90, D_L04_001DEC0C_003D3B90, D_L04_001DEC10_003D3B90);

    func_003E51F8(0x490006);
    func_L01_00516470_003D3B90(0x490006, D_L04_001DEBDC_003D3B90, D_L04_001DEBF4_003D3B90);
    func_L01_00517538_003D3B90(0x490006, D_L04_001DEC08_003D3B90, D_L04_001DEBF8_003D3B90);
    func_L01_005170B8_003D3B90(0x490006, 0x706EC8FF);
    func_L01_00516B90_003D3B90(0x490006, 3, 3);
    func_L01_00517190_003D3B90(0x490006, 0xED42);

    func_003E8630(0x490000, 0x490001);
    func_003E8630(0x490000, 0x490002);
    func_003E8630(0x490000, 0x490003);
    func_003E8630(0x490000, 0x490004);
    func_003E8630(0x490000, 0x490005);
    func_003E8630(0x490000, 0x490006);
    func_003E8348(13, 0x490000);
    func_L01_00521C88_003D3B90(0);
}
/* localdecomp:end func_L04_003D3B90 */

/* localdecomp:start func_L04_003D3EE0 */
extern void func_L01_00517918(s32);
/* Releases GUI slot 13, removing the mounted object's HUD. */
void func_L04_003D3EE0(void) {
    func_L01_00517918(13);
}
/* localdecomp:end func_L04_003D3EE0 */

/* localdecomp:start func_L04_003D3F00 */
__asm__(".extern D_L04_001DEC04, 4");
extern f32 D_L04_001DEC04;
__asm__(".extern D_L04_001DEBF8, 4");
extern f32 D_L04_001DEBF8;
extern void func_L01_00517538(s32 a0, f32 a1, f32 a2);

/* Sets the width of HUD elements 0x490004 and 0x490005 to the remaining health fraction (pvar
   +0x30 over +0x34). */
void func_L04_003D3F00(void *unused, u8 *pvars)
{
    f32 health_fraction = *(f32 *)(pvars + 48) / (f32)*(s16 *)(pvars + 52);

    func_L01_00517538(0x490004, D_L04_001DEC04 * health_fraction, D_L04_001DEBF8);
    func_L01_00517538(0x490005, D_L04_001DEC04 * health_fraction, D_L04_001DEBF8);
}
/* localdecomp:end func_L04_003D3F00 */

/* localdecomp:start func_L04_003D3F68 */
__asm__(".extern D_L04_001DEBA4, 4");
extern f32 D_L04_001DEBA4;
__asm__(".extern D_L04_001DEBA8, 4");
extern f32 D_L04_001DEBA8;

/* Places the moby at pvar +0xD4 a fixed distance and height from a point, along the heading of
   the given moby, and gives it the same heading. */
void func_L04_003D3F68(u8 *moby, u8 *pvars, void *origin) {
    vu0_v4 offset;
    offset.x = func_0038D098(*(f32 *)(moby + 0xF8)) * D_L04_001DEBA4;
    offset.y = func_0038D0B0(*(f32 *)(moby + 0xF8)) * D_L04_001DEBA4;
    offset.z = 0.0f;
    offset.z += D_L04_001DEBA8;
    vec_add_ab(*(u8 **)(pvars + 0xD4) + 0x10, origin, &offset);
    *(f32 *)(*(u8 **)(pvars + 0xD4) + 0xF8) = *(f32 *)(moby + 0xF8);
}
/* localdecomp:end func_L04_003D3F68 */
