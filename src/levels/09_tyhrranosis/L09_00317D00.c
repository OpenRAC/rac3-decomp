#include "common.h"

/* declared by functions of L09_00317798.c, which this file was cut from */
extern u8 *D_L09_001E009C;
extern void func_L09_00317D00(void);

/* localdecomp:start func_L09_00317D00 */
#include "vu0.h"

typedef struct { u8 _p0[0x25C0]; u8 *x25C0; s32 x25C4; } H_00317D00;
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_00317D00;
typedef struct { V_00317D00 r[3]; } M_00317D00;
typedef struct { s32 c[4]; f32 x, y; } S_00317D00;

extern u8 *D_L09_001DC710;
__asm__(".extern D_L09_001DC710, 4");
extern H_00317D00 D_001A4BE0;
extern V_00317D00 D_L09_001E2F10;
extern s32 D_L09_001DC71C;
__asm__(".extern D_L09_001DC71C, 16");
extern s32 D_001D4BC0;
__asm__(".extern D_001D4BC0, 16");
extern s32 D_001D4BC4;
__asm__(".extern D_001D4BC4, 16");
extern u8 *D_L09_001E009C_sda __attribute__((section(".sdata")));
extern u8 *D_L09_001E009C;
__asm__(".extern D_L09_001E009C, 16");
extern s32 D_L09_001E00D8_sda __attribute__((section(".sdata")));
extern u16 *D_L09_0021CDA0[];
extern u32 D_00142BA0[];
extern u8 D_0014271D[];
extern long func_00389598(s32);
extern void func_0038D308(void *, void *);
extern void func_0038CE90(void *, void *, void *);
extern void func_0038CF68(void *, void *, f32);
extern void func_0038D5F0(void *, void *, void *);
extern void func_L01_0040EE50(void *, void *);
extern s32 func_00396968(s32, s32);
extern void func_003972A0(s32, void *, f32, f32, f32, f32, f32);
extern void func_L09_00317890(void *, s32, void *, void *, long);
extern void func_L09_00317B20(void *, void *, long);

/* Draws the radar: the dial, then a blip for the moby in pvar +0x68 (unless the hero is in state
   0x31), one for each live moby of the group in pvar +0x04, and the fixed marker when its flag
   is set. */
void func_L09_00317D00(void) {
    V_00317D00 hero_up;
    V_00317D00 angles;
    M_00317D00 angle_matrix;
    V_00317D00 radar_matrix;
    V_00317D00 reference_axis;
    V_00317D00 up_row;
    S_00317D00 dial;
    u8 *pvars = *(u8 **)(D_L09_001DC710 + 0x68);
    long texture = func_00389598(0x3B);
    f32 screen_width, screen_height;
    f32 half_width, half_height;
    s32 color;
    s32 moby_index;
    u16 *member;
    u8 *target;

    qzero(&angles);
    angles.z = -1.57079637f;
    func_0038D308(&angle_matrix, &angles);
    hero_up = *(V_00317D00 *)(D_001A4BE0.x25C0 + 0xE0);
    reference_axis = D_L09_001E2F10;
    up_row = hero_up;
    /* radar_matrix, reference_axis and up_row are used together as the three rows of one matrix. */
    func_0038CE90(&radar_matrix, &reference_axis, &up_row);
    func_0038CF68(&radar_matrix, &radar_matrix, 1.0f);
    func_0038D5F0(&radar_matrix, &radar_matrix, &angle_matrix);
    func_L01_0040EE50(&radar_matrix, &radar_matrix);
    screen_width = (f32)D_001D4BC0;
    screen_height = (f32)D_001D4BC4;
    color = D_L09_001DC71C;
    dial.c[3] = color;
    dial.c[2] = color;
    dial.c[1] = color;
    dial.c[0] = color;
    dial.x = screen_width * 0.86650002f;
    dial.y = screen_height * 0.838999987f;
    half_width = screen_width * 0.0130000003f;
    half_height = screen_height * 0.0160000008f;
    func_003972A0(func_00396968(0xE99A, 3), &dial, dial.x, dial.y, half_width, half_height, 0.0f);

    if (D_001A4BE0.x25C4 != 0x31) {
        moby_index = *(s32 *)(pvars + 0x68);
        if (moby_index != -1) {
            target = D_L09_001E009C_sda + (moby_index << 8);
            if (target != 0 && target[0x20] != 0xFE && target[0x20] != 0xFD) {
                func_L09_00317890(target, 1, &hero_up, &radar_matrix, texture);
            }
        }
    }

    for (member = D_L09_0021CDA0[*(s32 *)(pvars + 4)];
         (*(s32 *)(pvars + 4) & 0xFF) != 0xFF && *(s32 *)(pvars + 4) <= D_L09_001E00D8_sda && member != 0 &&
         ((s16)member[-1] >= 0 || member == D_L09_0021CDA0[*(s32 *)(pvars + 4)]);
         member++) {
        u8 *member_moby = D_L09_001E009C + ((*member & 0x7FFF) << 8);
        if (member_moby == 0) {
            break;
        }
        if (member_moby[0x20] == 0xFE) {
            continue;
        }
        if (member_moby[0x20] == 0xFD) {
            continue;
        }
        func_L09_00317890(member_moby, 3, &hero_up, &radar_matrix, texture);
    }

    if ((D_00142BA0[0x94 / 4] & 0x800000) && D_0014271D[0] == 0) {
        func_L09_00317B20(&hero_up, &radar_matrix, texture);
    }
}
/* localdecomp:end func_L09_00317D00 */
