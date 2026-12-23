#include "common.h"

typedef int u128_t __attribute__((mode(TI)));
typedef struct {
    u128_t v0, v1, v2;
    u128_t matrix[3];
} Local_51FC18;

typedef struct __attribute__((packed)) { s32 values[2]; } Pair;

/* localdecomp:start func_L39_0051FC18 */
extern u8 *func_003C24B0(s32, s32);
extern void func_0038D308(void *, void *);
extern void func_0038D278(void *);
extern void func_L39_005BC330(void *, void *, s32);
extern void func_0038CF68(void *, void *, f32);
extern void func_0038CE90(void *, void *, void *);
extern f32 func_0038CE68(void *, void *);
extern f32 func_0038D0B0(f32);
extern void func_0038CE20(void *, void *, f32);
extern f32 func_0038D098(f32);
extern void func_0038D810(void *, void *);
extern void func_0038D5F0(void *, void *, void *);

/* Spawns a class 0x1091 explosion moby at pos for owner a3, storing dir and a2 in its pvars and
   turning it to match the gravity up direction at that point. Returns it, or 0 if none is free. */
u8 *func_L39_0051FC18(u128_t *pos, u128_t *dir, s32 damage_value, u8 *owner)
{
    Local_51FC18 local;
    u8 *moby = func_003C24B0(0x1091, 0x80);
    u8 *pvars = *(u8 **)(moby + 0x68);
    u8 *up_axis;
    f32 half_angle;
    s16 header;

    if (moby != 0) {
        header = 0xFF;
        *(u16 *)(moby + 0x34) |= 0x100;
        moby[0x20] = 0;
        *(s16 *)(moby + 0x32) = header;
        moby[0x30] = header;
        *(u128_t *)(moby + 0x10) = *pos;
        *(u128_t *)pvars = *dir;
        *(s32 *)(pvars + 0x2C) = damage_value;
        *(u8 **)(pvars + 0x30) = owner;
        if (owner != 0)
            func_0038D308((moby + 0xC0), *(u8 **)(owner + 0x2524) + 0xF0);
        else
            func_0038D278((moby + 0xC0));
        func_L39_005BC330(moby + 0x10, &local.v2, 1);
        up_axis = moby + 0xE0;
        func_0038CF68(&local.v2, &local.v2, 1.0f);
        func_0038CE90(&local.v1, up_axis, &local.v2);
        half_angle = func_0038CE68(up_axis, &local.v2) * 0.5f;
        func_0038CE20(&local.v0, &local.v1, func_0038D0B0(half_angle));
        *(f32 *)((u8 *)&local.v0 + 12) = func_0038D098(half_angle);
        func_0038D810(&local.v0, local.matrix);
        func_0038D5F0((moby + 0xC0), local.matrix, (moby + 0xC0));
    }
    return moby;
}
/* localdecomp:end func_L39_0051FC18 */
