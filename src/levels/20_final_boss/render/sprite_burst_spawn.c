#include "common.h"

typedef struct Vars_3F4A78 {
    u8 pad0[0x10];
    u8 slot[2][0x10];
    u8 pad30[0xA0 - 0x30];
    s32 wA0;
} Vars_3F4A78;

/* localdecomp:start func_L20_003F45B8 */
#include "vu0.h"
typedef int u128_003F45B8 __attribute__((mode(TI)));
__asm__(".extern D_L20_001DF458, 1");
__asm__(".extern D_L20_001DF459, 1");
__asm__(".extern D_L20_001DF45A, 1");
__asm__(".extern D_L20_001DF45B, 1");
__asm__(".extern D_L20_001DF45C, 4");
__asm__(".extern D_L20_001DF460, 4");
extern u8 D_L20_001DF458;
extern u8 D_L20_001DF459;
extern u8 D_L20_001DF45A;
extern u8 D_L20_001DF45B;
extern f32 D_L20_001DF45C;
extern s32 D_L20_001DF460;
extern u8 D_00220258[];
extern s32 func_00382468(s32);
extern s32 func_00382498(s32, s32);
extern f32 func_003824E0(f32, f32);
extern void func_L20_003F4520(s32 *, s32 *, s32 *, s32 *);
extern void func_0038CF68(void *, void *, f32);
extern void func_0038CE20(void *, void *, f32);
extern u8 *func_L01_004713C8(void *, void *, s32, u32, s32, s32, s32, f32, f32, f32, s32);
/* Spawns count sprite particles at pos, flying along dir with a random sideways x jitter, in two
   colors chosen by sel. Now and then (one call in D_L20_001DF460) it uses a larger alternative
   texture and color set instead. */
void func_L20_003F45B8(vu0_v4 *pos, s32 life, s32 count, s32 sel, void *dir, f32 speed, f32 start_size, f32 end_size, f32 gravity, f32 spread) {
    vu0_v4 velocity;
    vu0_v4 x_axis;
    vu0_v4 jitter;
    s32 color_a;
    s32 color_b;
    s32 color_flag;
    s32 is_alternate;
    u8 start_alpha;
    u8 end_alpha;
    s32 i;
    s32 color;
    u8 *particle;
    start_alpha = D_L20_001DF458;
    end_alpha = D_L20_001DF459;
    is_alternate = func_00382468(D_L20_001DF460) == 0;
    if (is_alternate) {
        sel = 4;
        start_size *= D_L20_001DF45C;
        end_size *= D_L20_001DF45C;
        start_alpha = D_L20_001DF45A;
        end_alpha = D_L20_001DF45B;
    }
    func_L20_003F4520(&sel, &color_a, &color_b, &color_flag);
    *(u128_003F45B8 *)&x_axis = 0;
    x_axis.x = 1.0f;
    for (i = 0; i < count; i++) {
        u8 *effects = D_00220258;
        func_0038CF68(&velocity, dir, speed * 0.020000001f);
        func_0038CE20(&jitter, &x_axis, func_003824E0(0.2f, spread) * 0.020000001f);
        vec_add_ab(&velocity, &jitter, &velocity);
        color = func_00382468(2) ? color_b : color_a;
        particle = func_L01_004713C8(pos, &velocity, life, color, func_00382498(-2, 2), start_alpha, end_alpha, start_size * 210000.0f, end_size * 210000.0f, gravity * 0.00040000002f, 4);
        if (particle != 0) {
            particle[2] = is_alternate ? (*(u8 **)(effects + 0x184))[4] : (*(u8 **)(effects + 0x10))[0];
            particle[3] = 0x44;
        }
    }
}
/* localdecomp:end func_L20_003F45B8 */

/* localdecomp:start func_L20_003F47E8 */
#include "vu0.h"
typedef int u128_003F47E8 __attribute__((mode(TI)));
extern f32 func_003824E0(f32, f32);
extern void func_L20_003F45B8(vu0_v4 *, s32, s32, s32, void *, f32, f32, f32, f32, f32);
/* Calls the sprite burst at a random offset from pos: up to spread either way in x and y and
   between 0 and height in z. The other arguments are passed through. */
void func_L20_003F47E8(void *pos, s32 life, s32 count, s32 sel, void *dir, f32 speed, f32 start_size, f32 end_size, f32 spread, f32 height, f32 gravity, f32 jitter) {
    vu0_v4 burst_pos;
    vu0_v4 offset;
    *(u128_003F47E8 *)&offset = 0;
    offset.x = func_003824E0(-spread, spread);
    offset.y = func_003824E0(-spread, spread);
    offset.z = func_003824E0(0.0f, height);
    burst_pos = offset;
    vec_add_ba(&burst_pos, &burst_pos, pos);
    func_L20_003F45B8(&burst_pos, life, count, sel, dir, speed, start_size, end_size, gravity, jitter);
}
/* localdecomp:end func_L20_003F47E8 */

/* localdecomp:start func_L20_003F4918 */
#include "vu0.h"
extern void func_L01_00443B88(f32 *, f32, f32);
__asm__(".extern D_L20_001DF02C, 4");
__asm__(".extern D_L20_001DF030, 4");
extern u32 D_L20_001DF02C;
extern u32 D_L20_001DF030;
/* from rac3-decomp's func_L01_00395288 (its `high` branch, one rock, colours of case 0x2A) */
void func_L20_003F4918(void *position) {
    vu0_v4 velocity;
    f32 size;
    u32 color;
    u8 *particle;
    func_L01_00443B88(&velocity.x, 0.020000001f, 0.050000004f);
    velocity.z = fabs_asm(velocity.z) + func_003824E0(7.0f, 10.5f) * 0.020000001f;
    size = func_003824E0(0.06f, 0.22f);
    color = func_00382468(3) ? D_L20_001DF02C : D_L20_001DF030;
    color = func_00382468(3) ? 0x263438 : 0x273538;
    particle = func_L01_004713C8(
        position, &velocity, (func_00382498(90, 150) * 5 + 2) / 6, color, -2, 0x7F, 0x7F, size * 210000.0f, size * 210000.0f, 0.0062400005f, 0);
    if (particle != 0) {
        particle[2] = (*(u8 **)(D_00220258 + 0x184))[func_00382468(3) + 10];
        particle[3] = 0x44;
    }
}
/* localdecomp:end func_L20_003F4918 */
