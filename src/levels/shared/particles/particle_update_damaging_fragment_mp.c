#include "common.h"

/* localdecomp:start func_L39_005D50A0 */
#include "vu0.h"

typedef int u128_005D50A0 __attribute__((mode(TI)));

typedef struct {
    f32 x, y, z;    /* 0x00 */
    f32 floor_z;    /* 0x0C */
    s32 source;     /* 0x10 */
    f32 start_size; /* 0x14 */
    f32 end_size;   /* 0x18 */
    u8 alpha;       /* 0x1C */
    u8 damages;     /* 0x1D */
    u8 shed_chance; /* 0x1E */
} S_005D50A0_sub;

typedef struct {
    u8 pad0[2];
    u8 texture;         /* 0x02 */
    u8 pad3;
    u32 color;     /* 0x04 */
    u8 roll;       /* 0x08 */
    u8 pad9;
    s16 life;           /* 0x0A */
    f32 size;           /* 0x0C */
    f32 pos[3];         /* 0x10 */
    f32 inv_life;       /* 0x1C */
    S_005D50A0_sub sub; /* 0x20 */
} S_005D50A0;

typedef struct {
    u8 pad[2];
    u8 f2;
    u8 f3;
} S_005D50A0_part;

typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) V_005D50A0;

extern s32 func_0038CB00(void *);
extern void func_003CD250(void *);
extern s32 func_L39_005B4398(s32);
extern s32 func_L39_005B43C8(s32, s32);
extern f32 func_L39_005B4410(f32, f32);
extern void func_003C4C18(f32 *v, f32 r);
extern f32 func_0038CED8(void *);
extern f32 func_0038D160(f32, f32);
extern f32 func_0038DAB8(f32, f32);
extern void func_00382760(void *, f32, f32, f32);
extern s32 func_003D4D00(void *, s32, void *, s32, f32);
extern S_005D50A0_part *func_L01_00475128(s32, void *, void *, u32, f32, f32, f32, s32, s32, s32, s32);

extern u8 D_001D7EC0_sda;
extern s32 D_001D7EBC_sda;
extern s32 D_001D7EB4_sda;
extern s32 D_001D7EB8_sda;
extern f32 D_001D7EA8_sda;
extern f32 D_001D7EAC_sda;
extern f32 D_001D7EB0_sda;
__asm__(".extern D_001D7EA8_sda, 4");
__asm__(".extern D_001D7EAC_sda, 4");
__asm__(".extern D_001D7EB0_sda, 4");
__asm__(".extern D_001D7EB4_sda, 4");
__asm__(".extern D_001D7EB8_sda, 4");

/* Updates a type 124 particle (probably a burning fragment): fades and resizes it over its life,
   moves it and settles it on its floor height, sometimes sheds smoke or sparks, and can damage
   what it touches while still visible. */
void func_L39_005D50A0(S_005D50A0 *particle) {
    S_005D50A0_sub *data;
    f32 inv_life;
    f32 life_frac;
    f32 radius;
    f32 floor_top;
    u8 alpha;
    S_005D50A0_part *child;
    s32 count;
    s32 i;
    V_005D50A0 spawn_pos;
    V_005D50A0 spawn_vel;

    if (func_0038CB00(&particle->life) != 0) {
        func_003CD250(particle);
        return;
    }
    data = &particle->sub;
    particle->roll += D_001D7EC0_sda;
    /* The quadword position adds below also overwrite this fourth word (1 over the total
       lifetime), so it is saved and put back. */
    inv_life = particle->inv_life;
    life_frac = (f32)particle->life * inv_life;
    alpha = (s32)((f32)data->alpha * life_frac);
    particle->color = (particle->color & 0xFFFFFF) | (alpha << 24);
    particle->size = data->end_size + (data->start_size - data->end_size) * life_frac;
    radius = particle->size / 500000.0f;
    if (0.0f < data->floor_z && data->z < 0.0f) {
        f32 dz;
        floor_top = data->floor_z + radius;
        dz = floor_top - particle->pos[2];
        if (data->z * 5.0f < dz) {
            data->z = dz / 5.0f;
        }
        __asm__ __volatile__(
            "lqc2 $vf1, %0\n"
            "lqc2 $vf2, %1\n"
            "vadd.xyz $vf1, $vf1, $vf2\n"
            "sqc2 $vf1, %0\n"
            : "+m"(*(V_005D50A0 *)particle->pos) : "m"(*(V_005D50A0 *)&particle->sub));
        if (particle->pos[2] < floor_top) {
            particle->pos[2] = floor_top;
        }
    } else {
        __asm__ __volatile__(
            "lqc2 $vf1, %0\n"
            "lqc2 $vf2, %1\n"
            "vadd.xyz $vf1, $vf1, $vf2\n"
            "sqc2 $vf1, %0\n"
            : "+m"(*(V_005D50A0 *)particle->pos) : "m"(*(V_005D50A0 *)data));
    }
    if (data->shed_chance != 0 && func_L39_005B4398(data->shed_chance) == 0) {
        if (func_L39_005B4398(D_001D7EBC_sda) == 0) {
            *(u128_005D50A0 *)&spawn_pos = 0;
            spawn_pos.z = radius * 0.20000002f;
            child = func_L01_00475128(data->source, particle->pos, &spawn_pos, ((s32)(life_frac * 64.0f) << 24) | 0x202020,
                                  0.0f, particle->size, particle->size * 0.8f, 0x21, 0, 0, 1);
            if (child != 0) {
                child->f3 = 0x44;
            }
        } else {
            V_005D50A0 *spawn_vel_ptr;
            f32 speed;
            f32 deg_to_rad;
            f32 yaw;
            f32 yaw2;
            f32 pitch;

            spawn_pos = *(V_005D50A0 *)particle->pos;
            func_003C4C18(&spawn_pos.x, radius);
            deg_to_rad = 0.017453292f;
            spawn_vel_ptr = &spawn_vel;
            speed = D_001D7EAC_sda * 1.2f * radius;
            yaw = func_0038D160(data->x, data->y);
            yaw2 = func_0038DAB8(yaw, func_L39_005B4410(-(D_001D7EB0_sda * deg_to_rad), D_001D7EB0_sda * deg_to_rad));
            pitch = func_0038D160(func_0038CED8(data), data->z);
            pitch = func_0038DAB8(pitch, func_L39_005B4410(0.0f, D_001D7EB0_sda * deg_to_rad));
            func_00382760(spawn_vel_ptr, speed, yaw2, pitch);
            count = func_L39_005B43C8((D_001D7EB4_sda * 5 + 2) / 6, (D_001D7EB8_sda * 5 + 2) / 6);
            child = func_L01_00475128(data->source, &spawn_pos, spawn_vel_ptr, particle->color, 0.0f, particle->size, particle->size * D_001D7EA8_sda, count, 0, 0, 0);
            if (child != 0) {
                child->f2 = particle->texture;
            }
        }
    }
    if (data->damages != 0 && alpha >= 15) {
        count = func_003D4D00(particle->pos, 1, (void *)data->source, 0, radius);
        for (i = 0; i < count; i++) {
        }
    }
    particle->inv_life = inv_life;
}
/* localdecomp:end func_L39_005D50A0 */
