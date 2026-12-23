#include "common.h"

/* localdecomp:start func_L39_00541F78 */
#include "vu0.h"
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_00541F78;
typedef struct { u8 p0[0x14]; s32 x14; u8 x18; u8 x19; u16 x1A; u8 p1C[0xC]; s32 x28; u8 p2C[0x4]; } S_00541F78;
typedef struct { V_00541F78 v; s32 owner; f32 damage; u8 p18[0xC]; s32 age; s32 x28; s32 damage_flags; s32 shooter_id; u8 p34[4]; f32 x38; f32 x3C; } M_00541F78;
typedef struct { u8 p0[0x10]; V_00541F78 pos; u8 b20; u8 p21[0x89]; u16 xAA; u8 pAC[0x14]; u8 xC0[0x10]; u8 xD0[0x10]; u8 xE0[0x10]; } O_00541F78;
typedef struct { u8 p0[0x18]; s32 x18; u8 p1C[4]; u8 x20[0x10]; } G_00541F78;
extern u8 *D_L39_0024CE1C;
extern G_00541F78 D_L39_0025F740;
extern void func_L01_00446760(void *, void *, s32, f32, void *);
extern void func_L39_005FFDF8(s32);
extern s32 func_003D3CB0(void *, void *, s32, void *, void *);
extern void func_L39_005FFE78(void);
extern void func_0038CE20(void *, void *, f32);
extern void func_003D4D00(void *, s32, void *, void *, f32);
extern void func_L01_004450F0(void *, s32, s32);
extern void func_003C2880(void *);
extern void func_0038D890(void *, void *, void *, f32);
extern void func_L01_00404A10(void *, void *);
extern void func_L04_00354AE8(f32, void *, u32, u32, u32, u32, u32);
extern void func_L04_00355678(void);

/* Update of an energy bolt: moves it, damages what it hits (skipping its owner when a shooter id
   is set), bursts in state 1, and removes it after 57 frames. */
void func_L39_00541F78(O_00541F78 *moby) {
    M_00541F78 *pvars = *(M_00541F78 **)((u8 *)moby + 0x68);
    u8 *skip_moby = (u8 *)moby;
    V_00541F78 next_pos; S_00541F78 damage_record; V_00541F78 push; S_00541F78 hit_record;
    s32 hit, a;
    void *p;

    if ((u32)pvars->shooter_id != 0xFFFFFFFF) {
        skip_moby = (u8 *)pvars->owner;
    }
    pvars->age = pvars->age + 1;
    if (pvars->age >= 0x3A) {
        func_003C2880(moby);
        return;
    }
    switch (moby->b20) {
    case 0:
        pvars->x38 = pvars->x38 + pvars->x3C;
        vec_add_ba(&next_pos, &moby->pos, pvars);
        func_L01_00446760(&damage_record, moby, pvars->damage_flags, pvars->damage, pvars);
        damage_record.x1A = moby->xAA;
        damage_record.x28 = pvars->shooter_id;
        damage_record.x18 = 0;
        damage_record.x19 = 1;
        a = -1; if (D_L39_0024CE1C != 0) { a = *(s32 *)(D_L39_0024CE1C + 0x2548); }
        func_L39_005FFDF8(a);
        hit = func_003D3CB0(&moby->pos, &next_pos, 0, skip_moby, &damage_record);
        func_L39_005FFE78();
        if (hit != 0) {
            if (D_L39_0025F740.x18 != 0) {
                if (D_L39_0025F740.x18 != pvars->owner) {
                    push = pvars->v;
                    func_0038CE20(&push, &push, 2.0f);
                    skip_moby = D_L39_0025F740.x20;
                    push.w = 5627.9248f;
                    func_L01_00446760(&hit_record, moby, pvars->damage_flags, pvars->damage, &push);
                    hit_record.x19 = 1;
                    hit_record.x1A = moby->xAA;
                    hit_record.x14 = 0x10001;
                    hit_record.x18 = 0;
                    hit_record.x28 = pvars->shooter_id;
                    a = -1; if (D_L39_0024CE1C != 0) { a = *(s32 *)(D_L39_0024CE1C + 0x2548); }
                    func_L39_005FFDF8(a);
                    func_003D4D00(skip_moby, 0, moby, &hit_record, 1.0f);
                    func_L39_005FFE78();
                    func_L01_004450F0(moby, 1, -1);
                    return;
                }
            } else {
                push = pvars->v;
                func_0038CE20(&push, &push, 3.0f);
                p = D_L39_0025F740.x20;
                push.w = 5627.9248f;
                func_L01_00446760(&hit_record, moby, pvars->damage_flags, pvars->damage, &push);
                hit_record.x19 = 1;
                hit_record.x1A = moby->xAA;
                hit_record.x18 = 0;
                hit_record.x28 = pvars->shooter_id;
                a = -1; if (D_L39_0024CE1C != 0) { a = *(s32 *)(D_L39_0024CE1C + 0x2548); }
                func_L39_005FFDF8(a);
                func_003D4D00(p, 0, skip_moby, &hit_record, 2.0f);
                func_L39_005FFE78();
                func_L01_004450F0(moby, 1, -1);
                return;
            }
        }
        moby->pos = next_pos;
        func_0038CE20(&push, pvars, -0.5f);
        qzero(&hit_record);
        break;
    case 1:
        func_L04_00354AE8(5.85f, (u8 *)moby + 0x10, 0x803B0612, 0x80DA5615, 0x64FFFFFF, 0x507030FF, 0x320000FF);
        func_003C2880(moby);
        return;
    default:
        break;
    }
    func_0038D890(moby->xE0, moby->xE0, moby->xD0, 0.0f);
    func_0038D890(moby->xC0, moby->xC0, moby->xD0, 0.0f);
    func_L01_00404A10(func_L04_00355678, moby);
}
/* localdecomp:end func_L39_00541F78 */

/* localdecomp:start func_L39_005422E8 */
typedef int u128_t __attribute__((mode(TI)));
extern u8 *func_003C24B0(s32, s32);
extern f32 func_0038CEA8(void *);
extern f32 func_0038CED8(void *);
extern f32 func_0038D160(f32, f32);
extern f32 func_0038DAB8(f32, f32);
extern void func_0038D308(void *, void *);
extern f32 func_L39_005B4410(f32, f32);
extern u8 *func_L01_0046B458(u8 *position, s32 life, f32 size, f32 start_size, s32 colour, s32 roll_kind, s32 spin, void *velocity, f32 unk, s32 delay);
extern s32 func_L39_005F33E0(s32, s32, s32);
extern u8 D_L39_00242930[8];
__asm__(".extern D_L39_0024AE8C, 4");
__asm__(".extern D_L39_0024AE90, 4");
__asm__(".extern D_L39_0024AE94, 4");
__asm__(".extern D_L39_0024AE98, 4");
extern s32 D_L39_0024AE8C;
extern s32 D_L39_0024AE90;
extern s32 D_L39_0024AE94;
extern s32 D_L39_0024AE98;

/* Fires an energy bolt (class 0xEA7) from a position with a velocity, turned to face along it,
   with two sparkles and the class's sound 0; returns the moby, or 0. color_set 1 picks the
   second pair of trail colors. */
u8 *func_L39_005422E8(u8 *source, f32 damage, f32 *velocity, u128_t *position, s32 damage_flags, s32 shooter_id, s32 a5, s32 color_set) {
    u8 *bolt;
    u8 *pvars;
    f32 flash_size;
    f32 h;
    s32 n;
    f32 z;
    unsigned long t;

    n = 10;
    bolt = func_003C24B0(0xEA7, 0x80);
    if (bolt != 0) {
        bolt[0x30] = 0xFF;
        *(s16 *)(bolt + 0x32) = 0xFF;
        bolt[0x31] = 1;
        bolt[0x20] = 0;
        pvars = *(u8 **)(bolt + 0x68);
        t = *(unsigned long *)(source + 0x38);
        *(unsigned long *)(bolt + 0x38) = t;
        *(u128_t *)(bolt + 0x10) = *position;
        *(u128_t *)pvars = *(u128_t *)velocity;
        *(u8 **)(pvars + 0x10) = source;
        *(f32 *)(pvars + 0x14) = damage;
        *(f32 *)(pvars + 0x20) = 0.15f;
        *(u16 *)(bolt + 0x34) |= 0x208;
        *(s32 *)(pvars + 0x2C) = damage_flags;
        *(s32 *)(pvars + 0x30) = shooter_id;
        pvars[0x34] = a5;
        h = func_0038CEA8(velocity) * 0.8f;
        *(f32 *)(pvars + 0x3C) = h;
        *(f32 *)(pvars + 0x38) = -h;
        *(f32 *)(bolt + 0xF8) = func_0038DAB8(func_0038D160(velocity[0], velocity[1]), 1.5707964f);
        *(f32 *)(bolt + 0xF0) = -func_0038D160(func_0038CED8(velocity), velocity[2]);
        func_0038D308(bolt + 0xC0, bolt + 0xF0);
        *(u16 *)(bolt + 0x34) |= 0x100;
        bolt[0x23] = 0x80;
        *(f32 *)(bolt + 0x2C) = 0.0725f;
        *(s32 *)(pvars + 0x24) = 0;
        flash_size = func_L39_005B4410(1.5f, 3.0f);
        switch (color_set) {
        case 1: {
            s32 x = D_L39_0024AE94;
            s32 y = D_L39_0024AE98;
            *(s32 *)(pvars + 0x40) = x;
            *(s32 *)(pvars + 0x44) = y;
            *(s32 *)(pvars + 0x48) = x;
            break;
        }
        case 0:
        default: {
            s32 c0 = D_L39_0024AE8C;
            s32 c1 = D_L39_0024AE90;
            *(s32 *)(pvars + 0x40) = c0;
            *(s32 *)(pvars + 0x44) = c1;
            *(s32 *)(pvars + 0x48) = 0x80803010;
            break;
        }
        }
        *(s32 *)(pvars + 0x4C) = color_set;
        z = 0.0f;
        func_L01_0046B458(bolt + 0x10, 12, flash_size * 0.3f, flash_size, *(s32 *)(pvars + 0x48), 0, n, D_L39_00242930, z, 0);
        func_L01_0046B458(bolt + 0x10, 12, flash_size * 0.04f, flash_size * 0.4f, -1, 1, -n, D_L39_00242930, z, 0);
        func_L39_005F33E0(0, 0, (s32)bolt);
    }
    return bolt;
}
/* localdecomp:end func_L39_005422E8 */
