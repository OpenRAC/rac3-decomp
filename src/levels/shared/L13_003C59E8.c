#include "common.h"

/* localdecomp:start func_L13_003C59E8 */
extern s32 func_003A52A0(s32, s32, void *);
extern void func_0038CE20(void *, void *, f32);
extern void func_L01_00451FE0(void *, s32, void *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);
extern void func_L01_00450DE8(void *, void *, f32, f32, f32);
extern void func_L01_00446748(void *, void *, s32, f32);
extern s32 func_003D4D00(void *, s32, f32, void *, void *);
extern void *func_L04_00325460(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, s32, s32, s32, s32);
extern u8 *func_L01_00452460(void *, s32, s32);

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_003C59E8;
typedef struct {
    u8 pad[0x18];
    u8 a;
    u8 b;
    u16 c;
    s32 d[5];
} Hit_003C59E8;

/* Effects of the slot machine breaking: a sound and debris, and when the explode flag is set
   also a damaging blast and an explosion. Finally spawns moby class 0x1EF5 at the machine. */
void func_L13_003C59E8(u8 *moby) {
    u8 *pvars;
    V4_003C59E8 debris_velocity;
    V4_003C59E8 blast_pos;
    Hit_003C59E8 damage_info;

    pvars = *(u8 **)(moby + 0x68);
    func_003A52A0(4, 0, moby);
    func_0038CE20(&debris_velocity, moby + 0xE0, 0.120000005f);
    func_L01_00451FE0(moby, 0x7FF, &debris_velocity, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
    if (*(s32 *)(pvars + 0x250)) {
        func_L01_00450DE8(moby, &blast_pos, 0.0f, 0.0f, 1.5f);
        func_L01_00446748(&damage_info, moby, 0x1010001, *(s32 *)(pvars + 0x254) ? 2.0f : 10.0f);
        damage_info.a = 2;
        damage_info.b = 1;
        damage_info.c = *(u16 *)(moby + 0xAA);
        func_003D4D00(&blast_pos, 0x10, 3.0f, moby, &damage_info);
        func_L04_00325460(moby + 0x10, 1, 0x19, 0x14, 0x14, 0x14, 0x2D, 0, 1.0f, 20.0f, 1, 1, 0, 0);
    }
    func_L01_00452460(moby, 0x1EF5, 0x20);
}
/* localdecomp:end func_L13_003C59E8 */
