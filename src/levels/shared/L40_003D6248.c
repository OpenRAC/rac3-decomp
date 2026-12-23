#include "common.h"

/* declared by functions of L40_003D61D8.c, which this file was cut from */
typedef struct { s32 id; s32 pad[5]; } Ent_003D6040;

/* localdecomp:start func_L40_003D6248 */
#include "vu0.h"
typedef struct {
    u8 pad0[0x18];
    s32 f18;
    u8 pad1C[4];
    vu0_v4 f20;
} S_003D6248;
extern S_003D6248 D_L40_0025B980;
__asm__(".extern D_L40_00241120, 16");
extern s32 *D_L40_00241120;
__asm__(".extern D_L40_00246984, 4");
extern f32 D_L40_00246984;
extern s32 func_L40_003D5710(u8 *);
extern void func_003C2880(void *);
extern void func_0038CF68(void *, void *, f32);
extern s32 func_003D3CB0(void *, void *, s32, void *, s32);
extern s32 func_L39_0066C828(void *, s32, s32);
extern void func_L01_004450F0(void *, s32, s32);
extern s32 func_L01_004561B8(u8 *);
extern f32 func_0038DAB8(f32, f32);
extern void func_003C4840(f32 *out, u8 *axis, f32 angle);
extern void func_0038D850(void *out, void *a, void *b);
extern void func_003C48A8(void *, void *);
extern u8 *func_L39_0061BF38(s32);
extern f32 func_L01_0040E548(void *, void *);
extern s32 func_L40_003D5840(u8 *, u8 *);
extern void func_L40_003D65A8(u8 *);

/* ammo_pickup_update: the ammo pickup's moby update: state 0 drops it to the ground, scales it and copies the row of the pickup table (func_L40_003D61D8),
 * then makes its guber; state 1 floats and spins it, and in range of a local player that can take it (func_L40_003D5840) hides it and goes to
 * state 2; state 2 waits 0x4C frames then shows it again; state 3 waits for the animation.
 * @param moby the pickup moby */
void func_L40_003D6248(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0x68);
    vu0_v4 ray_start;
    vu0_v4 ray_end;
    Ent_003D6040 *pickup_row;
    s32 i;
    u8 *hero;

    switch (*(u8 *)(moby + 0x20)) {
    case 0:
        if (func_L40_003D5710(moby) == 0) {
            func_003C2880(moby);
            break;
        }
        func_0038CF68(&ray_start, moby + 0xE0, 0.5f);
        vec_add_ba(&ray_start, &ray_start, moby + 0x10);
        func_0038CF68(&ray_end, moby + 0xE0, -20.0f);
        vec_add_ab(&ray_end, &ray_end, moby + 0x10);
        if (func_003D3CB0(&ray_start, &ray_end, 2, 0, 0) != 0 && D_L40_0025B980.f18 == 0) {
            func_0038CF68(moby + 0x10, moby + 0xE0, 0.75f);
            vec_add_ba(moby + 0x10, moby + 0x10, &D_L40_0025B980.f20);
        }
        *(f32 *)(moby + 0x2C) = *(f32 *)(*(u8 **)(moby + 0x24) + 0x24) * 1.5f;
        *(s32 *)(vars + 0x18) = 0;
        *(s32 *)(vars + 0x14) *= 1000;
        pickup_row = func_L40_003D61D8(*(s16 *)(moby + 0xAA));
        *(s32 *)(vars + 0x10) = pickup_row->pad[0];
        *(s32 *)(vars + 0x20) = pickup_row->pad[1];
        *(s32 *)(vars + 0x24) = pickup_row->pad[2];
        *(s32 *)(vars + 0x28) = pickup_row->pad[3];
        *(s32 *)(vars + 0x2C) = pickup_row->pad[4];
        func_L39_0066C828(moby, -1, 1);
        func_L01_004450F0(moby, 1, -1);
        break;
    case 1:
        if (func_L01_004561B8(moby) != 0) {
            *(u16 *)(moby + 0x34) &= ~0x41;
        }
        if (*(f32 *)(moby + 0xF0) == 0.0f && *(f32 *)(moby + 0xF4) == 0.0f) {
            *(f32 *)(moby + 0xF8) = func_0038DAB8(*(f32 *)(moby + 0xF8), 0.0942477882f);
        } else {
            func_003C4840((f32 *)&ray_start, moby + 0xE0, 0.0942477882f);
            func_0038D850(moby + 0xC0, moby + 0xC0, &ray_start);
            func_0038D850(moby + 0xD0, moby + 0xD0, &ray_start);
            func_003C48A8(moby + 0xC0, moby + 0xF0);
        }
        if (*(u8 *)(moby + 0x31) != 0) {
            func_L40_003D65A8(moby);
        }
        for (i = 0; i < *D_L40_00241120; i++) {
            hero = func_L39_0061BF38(i);
            if (hero == 0) {
                continue;
            }
            if (func_L01_0040E548(hero + 0xA0, moby + 0x10) < D_L40_00246984 && func_L40_003D5840(hero, moby) != 0) {
                *(u16 *)(moby + 0x34) |= 0x41;
                func_L01_004450F0(moby, 2, -1);
                break;
            }
        }
        break;
    case 2:
        if (++*(u16 *)(moby + 0x96) >= 0x4C) {
            *(u16 *)(moby + 0x34) &= ~0x41;
            func_L01_004450F0(moby, 1, -1);
        }
        break;
    case 3:
        if (func_L01_004561B8(moby) != 0) {
            *(u16 *)(moby + 0x34) |= 0x41;
        }
        break;
    }
}
/* localdecomp:end func_L40_003D6248 */

/* localdecomp:start func_L40_003D65A8 */
/* The code of func_L39_005614B0 with the two colours read from the moby's vars (+0x28, +0x2C)
 * instead of constants. As there: fabs_asm keeps abs.s out of the jal delay slot, the callee
 * returns s32 (unused), and the $gp floats carry .extern size hints. */
#include "vu0.h"
extern u32 D_L40_0024112C;
extern f32 D_L40_00246988;
__asm__(".extern D_L40_00246988, 4");
extern f32 D_L40_0024698C;
__asm__(".extern D_L40_0024698C, 4");
extern s32 D_L40_00246990;
__asm__(".extern D_L40_00246990, 4");
extern s32 D_L40_00246994;
__asm__(".extern D_L40_00246994, 4");
extern void func_0038CE20(f32 *, f32 *, f32);
extern s32 func_0038DBD8(s32, s32, f32);
extern s32 func_L39_005CDCF0(f32 *, s32, u8, s32, s32, s32, s32, s32, f32);

/* ammo_pickup_draw_sparkles: draws four rotating sparkles around a pickup (same code as func_L39_005614B0, but with the two colours read from the pVar +0x28/+0x2C).
 * @param moby the pickup moby */
void func_L40_003D65A8(u8 *moby) {
    f32 position[4];
    s32 i;
    s32 t;
    s32 color;
    s32 angle;
    u8 *vars = *(u8 **)(moby + 0x68);

    func_0038CE20(position, (f32 *)moby, 0.0009765625f);
    for (i = 0; i < 4; i++) {
        t = ((s32)((D_L40_0024112C + i * 20) & 0xFF) * 5 + 2) / 6;
        color = func_0038DBD8(*(s32 *)(vars + 0x28), *(s32 *)(vars + 0x2C), fabs_asm(0.5f - (f32)(212 - t) / 212.0f));
        angle = *(u8 *)&D_L40_0024112C;
        if (i & 2) {
            angle = angle * 2;
        }
        if (i & 1) {
            angle = 255 - angle;
        }
        func_L39_005CDCF0(position, color, angle, D_L40_00246994, D_L40_00246990, 2, 0, 0,
                          (D_L40_00246988 + (f32)i * D_L40_0024698C) * (*(f32 *)(moby + 0x2C) / ((f32 *)*(u8 **)(moby + 0x24))[9]));
    }
}
/* localdecomp:end func_L40_003D65A8 */
