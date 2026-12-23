#include "common.h"

typedef int Quad_3B4618 __attribute__((mode(TI)));

/* localdecomp:start func_L13_003B4618 */
/* PAL port of the NTSC-U match src/us/levels/func_L13_003B2720.c */

extern f32 D_L13_001DE8DC;
__asm__(".extern D_L13_001DE8DC, 4");
extern f32 D_L13_001D66B0[2];
__asm__(".extern D_L13_001D66B0, 16");
extern u8 *func_003C24B0(s32, s32);
extern void func_L01_0044A7D0(void *);
extern f32 func_0038D160(f32, f32);
extern f32 func_0038CED8(void *);
extern void func_L01_004AA7E8(void *, s32);
extern void func_003C7C38(void *);
extern void func_L01_004450F0(void *, s32, s32);
extern void func_L01_0046B458(f32 *, s32, s32, s32, s32, f32 *, f32, f32, f32, s32);

/* Spawns the Tyhrranoid shot moby (class 0x1BF4) at pos, turned to face dir, with the owner,
   shot type and one extra word stored for its update. Also leaves two sparkles at the spawn
   point. Returns the moby, or 0 if it could not be spawned. */
u8 *func_L13_003B4618(void *owner, void *pos, f32 *dir, u8 type, s32 extra_word) {
    u8 *moby;
    u8 *pvars;
    Quad_3B4618 spawn_pos;
    s32 full_byte;

    moby = func_003C24B0(0x1BF4, 0x40);
    if (moby != 0) {
        *(void **)(moby + 0xB8) = owner;
        pvars = *(u8 **)(moby + 0x68);
        full_byte = 0xFF;
        *(s16 *)(moby + 0x32) = full_byte;
        moby[0x30] = full_byte;
        moby[0x31] = 1;
        func_L01_0044A7D0(moby);
        spawn_pos = *(Quad_3B4618 *)pos;
        *(Quad_3B4618 *)(moby + 0x10) = spawn_pos;
        *(Quad_3B4618 *)(pvars + 0x10) = spawn_pos;
        *(f32 *)(moby + 0x2C) = *(f32 *)(*(u8 **)(moby + 0x24) + 0x24) * D_L13_001DE8DC;
        *(Quad_3B4618 *)pvars = *(Quad_3B4618 *)dir;
        *(f32 *)(moby + 0xF8) = func_0038D160(dir[0], dir[1]);
        *(f32 *)(moby + 0xF4) = -func_0038D160(func_0038CED8(dir), dir[2]);
        *(f32 *)(pvars + 0x2C) = 1.0f;
        pvars[0x24] = type;
        *(s32 *)(pvars + 0x20) = extra_word;
        pvars[0x25] = 67;
        *(f32 *)(pvars + 0x30) = 0.0f;
        *(s32 *)(pvars + 0x34) = 0;
        *(s32 *)(moby + 0x98) = 0;
        *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x41) & 0xEFFF;
        func_L01_004AA7E8(moby, 1);
        func_003C7C38(moby);
        func_L01_004450F0(moby, 1, -1);
        func_L01_0046B458((f32 *)(pvars + 0x10), 33, 0xAF076007, 0, 2, D_L13_001D66B0, 10.0f, 15.0f, 0.0f, 0);
        func_L01_0046B458((f32 *)(pvars + 0x10), 33, 0x7F7F7F7F, 0, 2, D_L13_001D66B0, 8.0f, 12.0f, 0.0f, 0);
    }
    return moby;
}
/* localdecomp:end func_L13_003B4618 */
