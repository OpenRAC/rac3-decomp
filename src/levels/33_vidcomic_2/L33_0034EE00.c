#include "common.h"

/* localdecomp:start func_L33_0034EE00 */
/* Caller aliases distinguish NTSC-U objects from other callers' same-name data. */
#include "vu0.h"
typedef int u128_t __attribute__((mode(TI)));

typedef struct {
    u8 pad0[4];
    s32 color;
    u8 roll;
    u8 pad9;
    s16 frames_left;
    f32 size;
    vu0_v4 pos;
} P_0034EE00;

typedef struct {
    u8 *owner;
    s32 w4;
    s16 lifetime;
    u16 flags;
    u8 b0C;
    u8 pad0D;
    u16 hE;
    f32 velocity_x;
    f32 velocity_z;
    s32 start_color;
    s32 w1C;
} Q_0034EE00;

extern f32 func_003824E0(f32, f32);
extern f32 func_0038DB48(f32);
extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038DB00(f32, f32);
extern void func_003C2F58(void *, s32, void *);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern s32 func_L30_0034DBA0(s32, s32);
extern f32 func_003C4088(f32, f32, f32);
extern s32 func_003D3CB0(void *, void *, s32, void *, s32);
extern void func_L33_00344F88(void *, s32);
extern void func_L33_003453C8(void *, void *);
extern void func_L30_0034CB68(void *, void *, s32, s32, void *, s32, f32, f32);
extern f32 func_L03_0034B148(s32, s32, f32);
extern s32 func_0038DBD8(s32, s32, f32);
extern f32 D_L33_001DD688;
__asm__(".extern D_L33_001DD688, 4");
extern f32 D_L33_001DD690;
__asm__(".extern D_L33_001DD690, 4");
extern f32 D_L33_001DD68C;
__asm__(".extern D_L33_001DD68C, 4");
extern f32 D_L33_001DD6AC;
__asm__(".extern D_L33_001DD6AC, 4");
extern f32 D_L33_001DD6BC_0034EE00;
__asm__(".extern D_L33_001DD6BC_0034EE00, 4");
extern f32 D_L33_001DD6B8;
__asm__(".extern D_L33_001DD6B8, 4");
extern f32 D_L33_001DD6A4;
__asm__(".extern D_L33_001DD6A4, 4");
extern f32 D_L33_001DD6C0_0034EE00;
__asm__(".extern D_L33_001DD6C0_0034EE00, 4");
extern f32 D_L33_001DD580;
__asm__(".extern D_L33_001DD580, 4");
extern f32 D_L33_001DD584;
__asm__(".extern D_L33_001DD584, 4");
extern s32 D_L33_001DD660_0034EE00[2];
__asm__(".extern D_L33_001DD660_0034EE00, 8");
extern s32 D_L33_001DD670_0034EE00[2];
__asm__(".extern D_L33_001DD670_0034EE00, 8");
extern s32 D_L33_001DD640_0034EE00[2];
__asm__(".extern D_L33_001DD640_0034EE00, 8");
extern s32 D_L33_001DD650_0034EE00[2];
__asm__(".extern D_L33_001DD650_0034EE00, 8");
extern f32 D_L33_001DD598;
__asm__(".extern D_L33_001DD598, 4");
extern f32 D_L33_001DD5E0_0034EE00;
__asm__(".extern D_L33_001DD5E0_0034EE00, 4");
extern f32 D_L33_001DD5E4_0034EE00;
__asm__(".extern D_L33_001DD5E4_0034EE00, 16");
extern f32 D_L33_001DD5E8_0034EE00;
__asm__(".extern D_L33_001DD5E8_0034EE00, 16");
extern s32 D_L33_001DD634;
__asm__(".extern D_L33_001DD634, 4");
extern f32 D_L33_001DD70C;
__asm__(".extern D_L33_001DD70C, 4");
extern f32 D_L33_001DD694;
__asm__(".extern D_L33_001DD694, 4");
typedef struct {
    u8 pad0[0x18];
    s32 w18;
    u8 pad1C[8];
    f32 f24;
} G_0034EE00;

extern G_0034EE00 D_L33_001E9600;

/* Particle update for a jet of damaging droplets: on the first frame launches from the owner's
   joint 1 in a random direction within a narrow spread, then flies, deflects off what it hits,
   damages the hero while still bright enough, and animates color, size and roll. */
void func_L33_0034EE00(u8 *particle, u8 *particle_data) {
    P_0034EE00 *droplet = (P_0034EE00 *)particle;
    Q_0034EE00 *data = (Q_0034EE00 *)particle_data;
    vu0_v4 next_position;
    vu0_v4 offset;
    vu0_v4 motion;
    u8 *owner;
    u8 *pvars;
    s32 active;
    f32 base_roll;
    f32 roll_range;
    f32 end_size;

    if (data == 0) return;
    owner = data->owner;
    pvars = *(u8 **)(owner + 0x68);
    active = data->w4;
    if (owner == 0) return;
    if (active == 0) return;

    base_roll = (f32)(data->hE & 0xFF);
    roll_range = D_L33_001DD688 * (f32)data->lifetime * (f32)(data->hE >> 8) * 0.00390625f;
    end_size = func_003C4088(D_L33_001DD690, D_L33_001DD68C, (f32)data->b0C * 0.00390625f);

    if (data->flags & 1) {
        f32 spread_angle;
        f32 speed;
        f32 ring_angle;

        spread_angle = func_0038DAB8(*(f32 *)(pvars + 0xA0), func_003824E0(-D_L33_001DD6AC, D_L33_001DD6AC));
        speed = func_003824E0(D_L33_001DD6BC_0034EE00, D_L33_001DD6B8);
        ring_angle = func_0038DB48(func_003824E0(0.0f, 6.2831855f));
        func_003C2F58(owner, 1, &droplet->pos);
        offset.x = func_0038D098(ring_angle) * D_L33_001DD6A4;
        offset.z = func_0038D0B0(ring_angle) * D_L33_001DD6A4;
        offset.y = 0.0f;
        vec_add_ab(&droplet->pos, &droplet->pos, &offset);
        droplet->pos.y += D_L33_001DD6C0_0034EE00;
        data->velocity_x = speed * func_0038D098(spread_angle);
        if (fabs_asm(func_0038DB00(D_L33_001DD580, *(f32 *)(owner + 0xF8))) < fabs_asm(func_0038DB00(D_L33_001DD584, *(f32 *)(owner + 0xF8)))) {
            data->velocity_x = -data->velocity_x;
        }
        data->velocity_z = speed * func_0038D0B0(spread_angle);
        data->start_color = func_L30_0034DBA0(D_L33_001DD670_0034EE00[*(s32 *)(pvars + 0xA4)], D_L33_001DD660_0034EE00[*(s32 *)(pvars + 0xA4)]);
        *(s32 *)((u8 *)data + 0x1C) = func_L30_0034DBA0(D_L33_001DD650_0034EE00[*(s32 *)(pvars + 0xA4)], D_L33_001DD640_0034EE00[*(s32 *)(pvars + 0xA4)]);
        droplet->frames_left = data->lifetime = data->lifetime + (s32)(D_L33_001DD598 / speed);
    }

    *(u128_t *)&next_position = *(u128_t *)&droplet->pos;
    next_position.x += data->velocity_x;
    next_position.z += data->velocity_z;
    if (func_003D3CB0(&droplet->pos, &next_position, 1, owner, 0) != 0 && D_L33_001E9600.w18 != 0) {
        f32 z = next_position.z;
        f32 deflect = data->velocity_x * 0.74f;

        next_position.x = droplet->pos.x + deflect;
        next_position.z = (droplet->pos.y <= D_L33_001E9600.f24) ? z - deflect : z + deflect;
        func_L33_00344F88(&offset, data->w1C);
        offset.x += D_L33_001DD5E0_0034EE00;
        offset.y += D_L33_001DD5E4_0034EE00;
        offset.z += D_L33_001DD5E8_0034EE00;
        func_L33_003453C8(&data->w1C, &offset);
        vec_sub_ab(&motion, &next_position, &droplet->pos);
        if (D_L33_001DD634 < ((u8 *)droplet)[7]) {
            func_L30_0034CB68(data->owner, &motion, 1, -1, &droplet->pos, 0, (f32)pvars[0x24], D_L33_001DD70C);
        }
    }
    *(u128_t *)&droplet->pos = *(u128_t *)&next_position;
    droplet->size = func_003C4088(D_L33_001DD694, end_size, func_L03_0034B148(droplet->frames_left, data->lifetime, 0.0f));
    droplet->color = func_0038DBD8(data->start_color, data->w1C, func_L03_0034B148(droplet->frames_left, data->lifetime, 0.0f));
    droplet->roll = (s32)func_003C4088(base_roll, base_roll + roll_range, func_L03_0034B148(droplet->frames_left, data->lifetime, 0.0f)) % 256;
}
/* localdecomp:end func_L33_0034EE00 */

/* localdecomp:start func_L33_0034F250 */
/* Caller aliases distinguish NTSC-U objects from other callers' same-name data. */
#include "vu0.h"
typedef struct {
    u8 pad0[4];
    s32 color;
    u8 roll;
    u8 pad9;
    s16 frames_left;
    f32 size;
    vu0_v4 pos;
} P_0034F250;

typedef struct {
    u8 *owner;
    s32 w4;
    s16 lifetime;
    u16 flags;
    u8 padC[2];
    u16 hE;
    u8 pad10[8];
    f32 velocity_x;
    f32 velocity_z;
} Q_0034F250;

extern f32 func_003824E0(f32, f32);
extern f32 func_0038DB48(f32);
extern void func_003C2F58(void *, s32, void *);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern s32 func_L30_0034DBA0(s32, s32);
extern f32 func_003C4088(f32, f32, f32);
extern void func_L33_00344F88(void *, s32);
extern void func_L33_003453C8(void *, void *);
extern f32 func_L03_0034B148(s32, s32, f32);
extern f32 D_L33_001DD704;
__asm__(".extern D_L33_001DD704, 4");
extern f32 D_L33_001DD700;
__asm__(".extern D_L33_001DD700, 4");
extern f32 D_L33_001DD6F8;
__asm__(".extern D_L33_001DD6F8, 4");
extern s32 D_L33_001DD6C4_0034F250;
__asm__(".extern D_L33_001DD6C4_0034F250, 4");
extern s32 D_L33_001DD6C8;
__asm__(".extern D_L33_001DD6C8, 4");
extern s32 D_L33_001DD760;
__asm__(".extern D_L33_001DD760, 4");
extern f32 D_L33_001DD6E8_0034F250;
__asm__(".extern D_L33_001DD6E8_0034F250, 4");
extern f32 D_L33_001DD6EC;
__asm__(".extern D_L33_001DD6EC, 4");
extern f32 D_L33_001DD6D4;
__asm__(".extern D_L33_001DD6D4, 4");
extern f32 D_L33_001DD708;
__asm__(".extern D_L33_001DD708, 4");
extern f32 D_L33_001DD6D0;
__asm__(".extern D_L33_001DD6D0, 4");
extern f32 D_L33_001DD6CC;
__asm__(".extern D_L33_001DD6CC, 4");
extern f32 D_L33_001DD6E4;
__asm__(".extern D_L33_001DD6E4, 4");

/* Particle update for the spitter's charge-up effect (probably): starts on a small ring round
   joint 1, drifts with acceleration along z while shrinking and fading, and rolls. */
void func_L33_0034F250(u8 *particle, u8 *particle_data) {
    P_0034F250 *spark = (P_0034F250 *)particle;
    Q_0034F250 *data = (Q_0034F250 *)particle_data;
    vu0_v4 color;
    vu0_v4 offset;
    u8 *owner;
    u8 *pvars;
    s32 n;
    s32 active;
    s32 n2;

    if (data == 0) return;
    owner = data->owner;
    pvars = *(u8 **)(owner + 0x68);
    active = data->w4;
    if (owner == 0) return;
    if (active == 0) return;

    if (data->flags & 1) {
        f32 heading;
        f32 ring_angle;
        f32 speed;

        heading = func_0038DB48(func_003824E0(0.0f, 6.2831855f));
        speed = func_003824E0(D_L33_001DD704, D_L33_001DD700);
        ring_angle = func_0038DB48(func_003824E0(0.0f, 6.2831855f));
        func_003C2F58(owner, 1, &spark->pos);
        offset.x = func_0038D098(ring_angle) * D_L33_001DD6F8;
        offset.z = func_0038D0B0(ring_angle) * D_L33_001DD6F8;
        offset.y = 0.0f;
        vec_add_ab(&spark->pos, &spark->pos, &offset);
        data->velocity_x = speed * func_0038D098(heading);
        data->velocity_z = speed * func_0038D0B0(heading);
        spark->color = func_L30_0034DBA0(D_L33_001DD6C4_0034F250, D_L33_001DD6C8);
        spark->size = func_003C4088(D_L33_001DD6E8_0034F250, D_L33_001DD6EC, (f32)*(s32 *)(pvars + 0xA8) / (f32)D_L33_001DD760);
    }

    spark->pos.x += data->velocity_x;
    data->velocity_z += D_L33_001DD6D4;
    spark->pos.z += data->velocity_z;
    n = spark->frames_left;
    spark->size *= 1.0f - D_L33_001DD708 * (1.0f - (f32)n / (f32)(n + 1));
    func_L33_00344F88(&color, spark->color);
    n2 = spark->frames_left;
    color.x *= D_L33_001DD6D0;
    color.y *= D_L33_001DD6CC;
    color.w *= (f32)n2 / (f32)(n2 + 1);
    func_L33_003453C8(&spark->color, &color);
    {
        f32 base_roll = (f32)(data->hE & 0xFF);
        f32 roll_rate = (f32)(data->hE >> 8);
        f32 roll_range = D_L33_001DD6E4 * (f32)data->lifetime * roll_rate * 0.00390625f;
        spark->roll = (s32)func_003C4088(base_roll, base_roll + roll_range, func_L03_0034B148(spark->frames_left, data->lifetime, 0.0f)) % 256;
    }
}
/* localdecomp:end func_L33_0034F250 */
