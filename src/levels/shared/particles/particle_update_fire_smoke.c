#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001d66b0.h"
#include "names/levels/single/d_l01_001d673c.h"
#include "names/levels/single/d_l01_001dfb40.h"
#include "names/levels/single/d_l01_0021f6c0.h"
#include "names/variants/levels/shared/particles/particle_update_fire_smoke.h"

typedef struct {
    s32 n;
    s32 done;
    s32 pad[2];
} SplineMeasureHeader;

/* localdecomp:start func_L01_00472C98 */
#include "vu0.h"
/* Update of particle type 0x6C: moves it by its acceleration direction and its eased velocity,
   spins it and blends color and size. In mode 0 it goes from color 0x103080 to its own color;
   when that life ends it runs 17 more frames in mode 1, fading out, and is then freed. */
void particle_update_fire_smoke(u8 *particle) {
    extern void vec_copy_unless_flag(void *, void *);
    extern s32 colour_lerp(s32, s32, f32);
    extern f32 float_squared(f32);
    extern void vec_scale(void *, void *, f32);
    extern void vec_set_length(void *, void *, f32);
    extern s32 timer_tick_short(void *);
    extern void particle_free(u8 *);
    vu0_v4 movement, acceleration, velocity, impulse;
    u8 *data = particle + 0x20;
    s32 velocity_data = (s32)particle + 0x30;
    s32 rgb, alpha, mode, spin_rate;
    f32 accel_start, accel_end, size_start_scale, size_end_scale, size_start, size_end, speed, age_fraction, accel_length;
    acceleration.w = 0.0f;
    acceleration.x = *(f32 *)(particle + 0x20);
    acceleration.y = *(f32 *)(data + 4);
    acceleration.z = *(f32 *)(data + 8);
    velocity.x = *(f32 *)(velocity_data + 0);
    velocity.y = *(f32 *)(velocity_data + 4);
    velocity.z = *(f32 *)(velocity_data + 8);
    velocity.w = 0.0f;
    size_start_scale = (f32)data[0x1E] * 0.0078125f;
    size_end_scale = (f32)data[0x1F] * 0.0078125f;
    accel_start = (f32)data[0x1C] * 0.0078125f;
    accel_end = (f32)data[0x1D] * 0.0078125f;
    rgb = data[0xC] & 15;
    rgb = rgb | ((rgb << 16) | (rgb << 8));
    alpha = (data[0xC] >> 4) | 0x70;
    spin_rate = data[0xD] >> 4;
    mode = data[0xD] & 15;
    speed = (f32)data[0xF] * 0.0078125f;
    size_start = size_start_scale * 210000.0f;
    size_end = size_end_scale * 210000.0f;

    vec_copy_unless_flag(particle + 0x10, particle + 0x10);
    age_fraction = 1.0f - (f32)*(s16 *)(particle + 0xA) / (f32)data[0xE];
    if (mode == 0) {
        *(s32 *)(particle + 4) = colour_lerp(0x103080, rgb, age_fraction) | (alpha << 24);
        *(f32 *)(particle + 0xC) = size_start + (size_end - size_start) * age_fraction;
        accel_length = accel_start + (accel_end - accel_start) * age_fraction;
        vec_scale(&movement, &velocity, speed * float_squared(age_fraction));
    } else {
        f32 fade = float_squared(age_fraction);
        accel_length = accel_end;
        *(s32 *)(particle + 4) = rgb | ((s32)((f32)alpha - (f32)alpha * fade) << 24);
        vec_scale(&movement, &velocity, speed);
    }
    vec_set_length(&impulse, &acceleration, accel_length);
    vec_add_ba(particle + 0x10, particle + 0x10, &impulse);
    vec_add_ab(particle + 0x10, &movement, particle + 0x10);
    particle[8] += spin_rate;
    if (timer_tick_short(particle + 0xA)) {
        if (mode == 0) {
            data[0xE] = 17;
            data[0xD] |= 1;
            *(s16 *)(particle + 0xA) = 17;
        } else particle_free(particle);
    }
}
/* localdecomp:end func_L01_00472C98 */

/* localdecomp:start func_L01_00472F58 */
typedef int Quad_472F58 __attribute__((mode(TI)));
typedef struct {
    Quad_472F58 velocity;          /* 0x20 */
    s32 alpha;                     /* 0x30: the alpha, kept until the colour is made */
} DarkeningSmokeDrift;
typedef struct {
    u8 type;                       /* 0x00 */
    s8 flags;                      /* 0x01 */
    u8 texture;                    /* 0x02 */
    u8 render;                     /* 0x03 */
    u32 rgba;                      /* 0x04 */
    u8 spin;                       /* 0x08 */
    u8 render2;                    /* 0x09 */
    s16 life;                      /* 0x0A */
    f32 size;                      /* 0x0C */
    Quad_472F58 position;          /* 0x10 */
    DarkeningSmokeDrift drift;            /* 0x20 */
} DarkeningSmokeParticle;
typedef struct {
    u8 pad_0[1];
    u8 level;                      /* 0x01: weapon level of the stream */
    u8 pad_2[0xEE];
} LavaSmokeWeaponRow;

extern LavaSmokeWeaponRow weapon_table_l01[];
extern u8 lava_gun_weapon_row[];
extern u8 *darkening_smoke_textures[];
/* a later block of the file declares it u8; the casts here read the full word */
extern u8 rand_int(s32, s32);
extern s32 rand_below(s32);
extern f32 rand_range(f32, f32);
extern s32 colour_lerp(s32, s32, f32);
extern DarkeningSmokeParticle *particle_alloc_00472F58(s32 type);

/* particle_spawn_darkening_smoke: a type 0x6D particle, the Lava Gun stream's smoke: it starts
 * orange (blue-shifted at V5) and darkens, its size scale x 2.5. */
DarkeningSmokeParticle *particle_spawn_darkening_smoke(Quad_472F58 *position, Quad_472F58 *velocity, f32 scale, s32 render) {
    DarkeningSmokeParticle *particle = particle_alloc_00472F58(0x6D);
    DarkeningSmokeDrift *drift;

    if (particle != 0) {
        drift = &particle->drift;
        particle->position = *position;
        particle->render = render;
        particle->flags = 0;
        particle->render2 = 0x44;
        particle->spin = rand_below(0xFF);
        particle->life = (((s32 (*)(s32, s32))rand_int)(5, 0x32) * 5 + 2) / 6;
        drift->velocity = *velocity;
        particle->size = scale * 210000.0f * 2.5f;
        if ((weapon_table_l01 + lava_gun_weapon_row[0])->level >= 4) {
            drift->alpha = ((s32 (*)(s32, s32))rand_int)(0xA0, 0xC0);
            particle->texture = *darkening_smoke_textures[0];
            particle->rgba = colour_lerp(0x803030, 0x7F7F7F, rand_range(0.0f, 0.5f)) | (drift->alpha << 24);
        } else {
            drift->alpha = ((s32 (*)(s32, s32))rand_int)(0x40, 0x80);
            particle->texture = *darkening_smoke_textures[0];
            particle->rgba = colour_lerp(0x103080, 0, rand_range(0.0f, 0.5f)) | (drift->alpha << 24);
        }
    }
    return particle;
}
/* localdecomp:end func_L01_00472F58 */

/* localdecomp:start func_L01_004730F8 */
#include "vu0.h"
extern u8 lava_gun_weapon_row[];
typedef struct { u8 pad0; u8 kind; u8 pad[0xEE]; } Entry_004730F8;
extern Entry_004730F8 weapon_table_l01_004730F8[];
/* Update of particle type 0x6D, the darkening smoke: it drifts and slows while growing, rises
   for red values under 32 and sinks otherwise, darkens towards black and loses alpha (twice as
   fast from weapon level 4). Freed at alpha 0. */
void particle_update_darkening_smoke(u8 *particle) {
    extern void vec_copy_unless_flag(void *, void *);
    extern void vec_scale(void *, void *, f32);
    extern void gravity_up(void *, void *);
    extern s32 colour_lerp(s32, s32, f32);
    extern void particle_free(u8 *);
    vu0_v4 up;
    u8 *drift;
    u8 *position;
    s32 red;
    u32 color;
    vec_copy_unless_flag(particle + 0x10, particle + 0x10);
    drift = particle + 0x20;
    if (((Entry_004730F8 *)((lava_gun_weapon_row[0] * 0xF0) + (s32)weapon_table_l01_004730F8))->kind >= 4) *(s32 *)(drift + 0x10) -= 2;
    else *(s32 *)(drift + 0x10) -= 1;
    if (*(s32 *)(drift + 0x10) < 0) *(s32 *)(drift + 0x10) = 0;
    particle[8]++;
    position = particle + 0x10;
    vec_add_ba(position, drift, position);
    *(f32 *)(particle + 0xC) += 1575.0f;
    vec_scale(drift, drift, 0.99f);
    gravity_up(position, &up);
    red = particle[4];
    if (red < 32) {
        vec_scale(&up, &up, 0.0015f);
        vec_add_ab(drift, drift, &up);
    } else {
        vec_scale(&up, &up, -0.00075f);
        vec_add_ab(drift, drift, &up);
    }
    color = *(u32 *)(particle + 4);
    color &= 0xFFFFFF;
    color = colour_lerp(color, 0, 0.025f);
    *(s32 *)(particle + 4) = color | (*(s32 *)(drift + 0x10) << 24);
    if (*(s32 *)(drift + 0x10) == 0) particle_free(particle);
}
/* localdecomp:end func_L01_004730F8 */

/* localdecomp:start func_L01_00473268 */
#include "vu0.h"
typedef int Q_00473268 __attribute__((mode(TI)));
typedef union { Q_00473268 q; f32 f[4]; } RisingSmokeVec;
extern u8 *rising_smoke_textures[];
/* Spawns a type 0x6E particle, a small gray puff that drifts along the level's up; returns it or
   0. A position w of -1 puts it 0.3 behind the object's local x axis instead. Lifetimes are in
   60 Hz frames, converted to 50 Hz. */
u8 *particle_spawn_rising_smoke(u8 *moby, u8 *position, s32 blend, s32 minlife, s32 maxlife, f32 scale)
{
    extern s32 rand_below(s32);
    extern f32 rand_range(f32, f32);
    extern void vec_rotate_by_matrix(void *, void *, void *);
    extern void gravity_up(void *, void *);
    extern void vec_scale(void *, void *, f32);
    RisingSmokeVec vec;
    u8 *particle=(u8 *)particle_alloc(110);
    u8 *data;
    s32 gray_rgb, gray;
    if (particle != 0) {
        particle[3]=blend;
        particle[1]=0;
        particle[9]=68;
        data=particle+32;
        particle[8]=rand_below(255);
        particle[2]=*rising_smoke_textures[0];
        *(s16 *)(particle+10)=(rand_int(minlife,maxlife)*5+2)/6;
        *(s32 *)(data+24)=*(s16 *)(particle+10);
        *(f32 *)(particle+12)=scale*3.0f*210000.0f;
        if (*(f32 *)(position+12)==-1.0f) {
            qzero(&vec);
            vec.f[3]=1.0f;
            vec.f[0]=-0.3f;
            vec_rotate_by_matrix(&vec,&vec,moby+192);
            __asm__("lqc2 $vf1, %1\n\tlqc2 $vf2, %2\n\tvadd.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, %0"
                : "=m"(*(RisingSmokeVec *)(particle+16)) : "m"(vec), "m"(*(RisingSmokeVec *)(moby+16)) : "vf1", "vf2");
        } else {
            *(Q_00473268 *)(particle+16)=*(Q_00473268 *)position;
        }
        *(f32 *)(particle+16)+=rand_range(-0.015f,0.015f);
        *(f32 *)(particle+20)+=rand_range(-0.015f,0.015f);
        *(f32 *)(particle+24)+=rand_range(-0.015f,0.015f);
        gravity_up(moby+16,&vec);
        vec_scale(data,&vec,rand_range(0.01f,0.015f));
        *(s32 *)(data+16)=rand_int(80,200);
        gray=rand_int(96,128);
        gray_rgb=gray+(gray<<8)+(gray<<16);
        *(s32 *)(data+20)=gray_rgb;
        *(s32 *)(particle+4)=gray_rgb|(*(s32 *)(data+16)<<24);
    }
    return particle;
}
/* localdecomp:end func_L01_00473268 */

/* localdecomp:start func_L01_004734A8 */
typedef struct { f32 x,y,z,w; } __attribute__((aligned(16))) V_004734A8;
/* Update of particle type 0x6E: fades alpha and color with the life left, spins, grows by a
   random amount, moves and slows, and is freed when its timer ends. */
void particle_update_rising_smoke(u8 *particle)
{
    extern s32 colour_lerp(s32, s32, f32);
    extern f32 rand_range(f32, f32);
    extern void vec_scale(void *, void *, f32);
    extern void vec_copy_unless_flag(void *, void *);
    extern void carry_vector_if_platform(void *, void *);
    extern s32 timer_tick_short(void *);
    extern void particle_free(u8 *);
    u8 *data = particle + 0x20;
    u8 *position = particle + 0x10;
    f32 life_fraction = (f32)*(s16 *)(particle + 0xA) / (f32)*(s32 *)(data + 0x18);
    s32 alpha = (s32)((f32)*(s32 *)(data + 0x10) * life_fraction);
    s32 color = colour_lerp(0, *(s32 *)(data + 0x14), life_fraction * 0.5f);
    particle[8]++;
    *(f32 *)(particle + 0xC) += rand_range(0.004f, 0.012f) * 210000.0f;
    __asm__("lqc2 $vf2, %1\n\tlqc2 $vf1, %0\n\tvadd.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, %0"
        : "+m"(*(V_004734A8 *)(particle + 0x10)) : "m"(*(V_004734A8 *)(particle + 0x20)) : "vf1", "vf2");
    vec_scale(data, data, 0.99f);
    vec_copy_unless_flag(position, position);
    carry_vector_if_platform(data, data);
    *(s32 *)(particle + 4) = color | (alpha << 24);
    if (timer_tick_short(particle + 0xA))
        particle_free(particle);
}
/* localdecomp:end func_L01_004734A8 */

/* localdecomp:start func_L01_004735F0 */
typedef int Quad_4735F0 __attribute__((mode(TI)));
typedef struct {
    u8 type;                       /* 0x00 */
    s8 flags;                      /* 0x01 */
    u8 texture;                    /* 0x02 */
    u8 render;                     /* 0x03 */
    u32 rgba;                      /* 0x04: R in the low byte */
    u8 spin;                       /* 0x08 */
    u8 render2;                    /* 0x09 */
    s16 life;                      /* 0x0A: frames */
    u32 end_rgba;                  /* 0x0C */
    Quad_4735F0 head;              /* 0x10: w is the half width */
    u8 pad_20[0xC];
    f32 drag;                      /* 0x2C: velocity kept a frame, 1.0 for none */
    Quad_4735F0 tail;              /* 0x30: w is the scale */
} RayParticle;

extern u8 *ray_particle_textures[];
/* `particle_alloc`, under an alias: a later block declares it with its own particle type */
extern RayParticle *particle_alloc_004735F0(s32 type);

/* particle_spawn_ray: a type 0x6F particle, a ray from head to tail for life frames: white at
 * 0x64 at scale 1, else blue (0x20, 0x20, 0xFF), added, half width scale x 0.013. */
RayParticle *particle_spawn_ray(Quad_4735F0 *head, Quad_4735F0 *tail, s32 life, f32 scale) {
    RayParticle *ray = particle_alloc_004735F0(0x6F);

    if (ray != 0) {
        if (scale != 1.0f) ray->rgba = 0x64FF2020;
        else ray->rgba = 0x64FFFFFF;
        ray->end_rgba = ray->rgba;
        ray->render2 = 0x22;
        ray->render = 0x48;
        ray->flags = 3;
        ray->texture = *ray_particle_textures[0];
        ray->tail = *tail;
        ((f32 *)&ray->tail)[3] = scale;
        ray->head = *head;
        ray->life = life;
        ((f32 *)&ray->head)[3] = scale * 0.013f;
        ray->drag = 1.0f;
        ray->spin = (u8)ray->life - 12;
    }
    return ray;
}
/* localdecomp:end func_L01_004735F0 */

/* localdecomp:start func_L01_004736F0 */
#include "vu0.h"
extern s32 timer_tick_short(void *);
extern void particle_free(u8 *);
extern void vec_set_length(void *, void *, f32);
extern void vec_copy_unless_flag(void *, void *);

/* Update of particle type 0x6F, the ray: moves the head by its velocity and sets the other end a
   fixed length behind it, fading both colors in the last frames. Freed when the timer ends. */
void particle_update_ray(RayParticle *ray) {
    vu0_v4 old_head;
    vu0_v4 trail;
    Quad_4735F0 *velocity = &ray->tail;
    s32 alpha;

    if (timer_tick_short(&ray->life)) {
        particle_free(ray);
    } else {
        ray->texture = *ray_particle_textures[0];
        *(Quad_4735F0 *)&old_head = ray->head;
        vec_add_ba(&ray->head, &ray->head, velocity);
        vec_sub_ab(&trail, &ray->head, &old_head);
        vec_set_length(&trail, &trail, ((f32 *)velocity)[3] * 1.35f);
        vec_sub_ba(ray->pad_20, &ray->head, &trail);
        vec_copy_unless_flag(&ray->head, &ray->head);
        vec_copy_unless_flag(ray->pad_20, ray->pad_20);
        if (ray->life < ray->spin) {
            alpha = (f32)ray->life / (f32)ray->spin * 127.0f;
            ray->rgba = (alpha << 24) | (ray->rgba & 0xFFFFFF);
            ray->end_rgba = (alpha << 24) | (ray->end_rgba & 0xFFFFFF);
        }
    }
}
/* localdecomp:end func_L01_004736F0 */

LINKER_REMNANT("asm/levels", func_L01_00473858);

/* localdecomp:start func_L01_00473860 */
#include "vu0.h"
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) Vector_00473860;
typedef struct {
    f32 vx, vy, vz, gravity, growth;
    u8 alpha, spin;
} RipplingDriftMotion;
typedef struct {
    u8 pad[4];
    s32 color;
    u8 spin, flags;
    s16 life;
    f32 size;
    Vector_00473860 position;
    RipplingDriftMotion motion;
} RipplingDriftParticle;
/* Update of particle type 0x70: adds its velocity under gravity, spins, grows and changes alpha.
   When the timer ends it is freed and, one time in ten, leaves a ripple behind. */
void particle_update_rippling_drift(u8 *raw_particle) {
    extern s32 timer_tick_short(void *);
    extern void particle_free(u8 *);
    extern s32 rand_below(s32);
    extern void particle_spawn_ripple(void *, f32, f32, s32, s32);
    extern void vec_copy_unless_flag(void *, void *);
    RipplingDriftParticle *particle = (RipplingDriftParticle *)raw_particle;
    RipplingDriftMotion *motion;
    Vector_00473860 velocity;
    if (timer_tick_short(&particle->life)) {
        particle_free(raw_particle);
        if (rand_below(10) == 1) {
            particle_spawn_ripple(&particle->position, 0.4f, 31500.001953125f, 0, -1);
        }
    } else {
        motion = &particle->motion;
        particle->color = (particle->color & 0xFFFFFF) | (((particle->color >> 24) + motion->alpha) << 24);
        velocity.x = motion->vx;
        velocity.y = motion->vy;
        velocity.z = motion->vz;
        velocity.w = 0.0f;
        {
            vu0_q qa, qb;
            __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(particle->position));
            __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(velocity));
            __asm__("vadd.xyz %0, %0, %1" : "+j"(qa) : "j"(qb));
            __asm__("sqc2 %1, %0" : "=m"(particle->position) : "j"(qa));
        }
        vec_copy_unless_flag(&particle->position, &particle->position);
        motion->vz -= motion->gravity;
        if (particle->position.w != 0.0f) {
            if (particle->position.w == 2.0f) {
                vec_copy_unless_flag(&particle->position, &particle->position);
            }
            particle->position.w = 2.0f;
        }
        particle->spin += motion->spin;
        particle->size += motion->growth;
    }
}
/* localdecomp:end func_L01_00473860 */

/* localdecomp:start func_L01_004739D0 */
/* Update of particle type 0x71: does nothing. */
void particle_update_empty_71(void) {

}
/* localdecomp:end func_L01_004739D0 */

/* localdecomp:start func_L01_004739D8 */
typedef int s128_00470258 __attribute__((mode(TI)));
typedef struct {
    s128_00470258 v;
    s32 f10;
    s32 f14;
    s16 f18;
    u8 f1A;
} LandingSparkData;
typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
    s32 f4;
    u8 f8;
    u8 f9;
    s16 fA;
    f32 fC;
    s128_00470258 f10;
    LandingSparkData sub;
} LandingSparkParticle;
extern u8 *particle_spark_textures[];
extern LandingSparkParticle *particle_alloc(s32);
extern u8 rand_int(s32, s32);
/* Spawns a type 0x72 particle at pos with a velocity, a start and end color, a life in frames, a
   landing mode (what happens where it hits) and a size. */
void func_L01_004739D8(s128_00470258 *pos, s128_00470258 *velocity, s32 start_color, s32 end_color, s16 life, u8 landing_mode, f32 size) {
    LandingSparkParticle *particle;
    LandingSparkData *data;
    particle = particle_alloc(114);
    if (particle != 0) {
        particle->f10 = *pos;
        particle->f9 = 68;
        particle->f3 = 72;
        particle->fC = size;
        particle->f1 = 0;
        particle->f8 = 0;
        particle->f2 = *particle_spark_textures[0];
        data = &particle->sub;
        particle->fA = life;
        data->f18 = life;
        particle->f4 = start_color;
        data->f10 = start_color;
        data->f14 = end_color;
        data->f1A = landing_mode;
        particle->f8 = rand_int(0, 255);
        data->v = *velocity;
    }
}
/* localdecomp:end func_L01_004739D8 */

/* localdecomp:start func_L01_00473AC8 */
typedef int Q_00473AC8 __attribute__((mode(TI)));
extern u8 *hero_moby[];
extern Q_00473AC8 coll_hit_point_l01[];
extern s32 level_custom_gravity;
extern vu0_v4 hero_gravity_down_00473AC8;
/* Update of particle type 0x72: falls (or follows the level's gravity) while blending its color.
   Where its path hits something it stops, grows to twice the size, brightens its color to full
   intensity and, by landing mode, makes a ripple or five smoke puffs. Freed when its life or
   size runs out or it leaves the world. */
void particle_update_landing_spark(LandingSparkParticle *particle) {
    extern void vec_copy_unless_flag(void *, void *);
    extern s32 coll_line(void *, void *, s32, u8 *, s32);
    extern s32 colour_lerp(s32, s32, f32);
    extern f32 rand_range(f32, f32);
    extern s32 rand_below(s32);
    extern f32 rand_range_signed(f32, f32);
    extern void particle_spawn_ripple(void *, f32, f32, s32, s32);
    extern void vec_scale(void *, void *, f32);
    extern u8 *particle_spawn_smoke(void *, f32, f32, f32, f32, s32, void *, u32, s32);
    extern void gravity_direction(void *, void *, s32);
    extern s32 timer_tick_short(void *);
    extern void particle_free(u8 *);
    vu0_v4 next_position, spawn_position, puff_velocity;
    LandingSparkData *data;
    u8 *bytes = (u8 *)particle;
    s32 hit;

    if (particle == 0) return;
    data = &particle->sub;
    vec_copy_unless_flag(&particle->f10, &particle->f10);
    particle->fC += -120.00001f;
    vec_add_ba(&next_position, &particle->f10, &data->v);
    hit = coll_line(&particle->f10, &next_position, 2, hero_moby[0], 0) != 0;
    particle->f4 = colour_lerp(data->f10, data->f14, 1.0f - (f32)particle->fA / (f32)data->f18);
    if (((f32 *)&data->v)[0] != 0.0f || ((f32 *)&data->v)[1] != 0.0f || ((f32 *)&data->v)[2] != 0.0f) {
        if (hit) {
            u8 r, g, b;
            u32 alpha;
            u8 max_channel;
            f32 scale;
            s32 color;
            particle->f10 = coll_hit_point_l01[0];
            qzero(&data->v);
            color = particle->f4;
            particle->fC += particle->fC;
            g = color >> 8;
            alpha = (u32)color >> 24;
            b = color >> 16;
            r = bytes[4];
            if (g < r) {
                max_channel = b < r ? r : b;
            } else {
                max_channel = b < g ? g : b;
            }
            scale = 255.0f / (f32)max_channel;
            data->f10 = (alpha << 24) | ((s32)((f32)(s32)b * scale) << 16) | ((s32)((f32)(s32)g * scale) << 8) |
                     (s32)((f32)(s32)r * scale);
            data->f18 = particle->fA;
            switch (data->f1A) {
            case 0: break;
            case 1: {
                vu0_v4 *pos = &spawn_position;
                f32 size;
                spawn_position.x = ((f32 *)&particle->f10)[0];
                spawn_position.y = ((f32 *)&particle->f10)[1];
                spawn_position.z = ((f32 *)&particle->f10)[2] + 0.01f;
                size = rand_range(0.01f, 0.15f);
                particle_spawn_ripple(pos, size, 5250.0f, 0, ((rand_below(6) + 20) << 24) | 0xFF8040);
                break;
            }
            case 2: {
                vu0_v4 *pos = &spawn_position;
                vu0_v4 *vel = &puff_velocity;
                s32 i, spin;
                u8 *created;
                f32 speed, size;
                spawn_position.x = ((f32 *)&particle->f10)[0];
                spawn_position.y = ((f32 *)&particle->f10)[1];
                spawn_position.z = ((f32 *)&particle->f10)[2] + 0.02f;
                for (i = 0; i < 5; i++) {
                    speed = rand_range(0.1f, 0.2f) * 0.020000001f;
                    vec_scale(vel, &hero_gravity_down_00473AC8, -speed);
                    spin = (s32)rand_range_signed(1.0f, 2.0f);
                    size = rand_range(0.15f, 0.25f) * 210000.0f;
                    created = particle_spawn_smoke(pos, 0.0f, 1.0f, 1.01f, size, spin, vel, 0x7F202020, 0);
                    if (created) {
                        u8 *extra = created + 0x20;
                        created[3] = 0x44;
                        *(s16 *)(created + 10) = 75;
                        created[9] = 0x44;
                        *(f32 *)(extra + 0x1C) = 4.0f;
                        *(s32 *)(extra + 4) = 3;
                        extra[10] = 48;
                        extra[11] = created[10];
                    }
                }
                break;
            }
            }
        } else {
            particle->f10 = *(Q_00473AC8 *)&next_position;
            if (level_custom_gravity) {
                f32 accel;
                gravity_direction(&particle->f10, &spawn_position, 0);
                accel = ((f32 *)&data->v)[3];
                if (accel != 0.0f) {
                    vec_scale(&spawn_position, &spawn_position, -accel);
                    vec_add_ab(&data->v, &data->v, &spawn_position);
                } else {
                    vec_scale(&spawn_position, &spawn_position, 0.009072f);
                    vec_add_ab(&data->v, &data->v, &spawn_position);
                }
            } else {
                f32 accel = ((f32 *)&data->v)[3];
                if (accel != 0.0f) {
                    ((f32 *)&data->v)[2] += accel;
                } else {
                    ((f32 *)&data->v)[2] += -0.009072f;
                }
            }
        }
    }
    if (timer_tick_short(&particle->fA) || particle->fC < 0.0f || next_position.x < 0.01f || next_position.y < 0.01f || next_position.z < 0.01f) {
        particle_free(bytes);
    } else {
        particle->f8--;
    }
}
/* localdecomp:end func_L01_00473AC8 */

LINKER_REMNANT("asm/levels", func_L01_00474068);

/* localdecomp:start func_L01_00474070 */
/* Empty routine; particle_types_init installs the label at this address for type 0x73. */
void particle_update_empty_73(void) {
}
/* localdecomp:end func_L01_00474070 */

/* localdecomp:start func_L01_00474078 */
typedef int Q_00474078 __attribute__((mode(TI)));
extern u8 *moving_ray_textures[];
typedef struct { f32 x,y,z,w; } __attribute__((aligned(16))) V_00474078;
typedef struct { u8 f0,f1,f2,f3; s32 f4; u8 f8,f9; s16 fA; s32 fC; Q_00474078 f10; V_00474078 f20; f32 f30,f34,f38; s16 f3C; } MovingRayParticle;
/* Spawns a type 0x74 particle, a ray that moves along its velocity: it has a half width, a tail
   drawn `length` behind the head along the velocity, two colors and a fade time in frames.
   Returns it or 0. */
MovingRayParticle *particle_spawn_moving_ray(u8 *position, u8 *velocity, f32 width, s32 life, s32 rgba, s32 end_rgba, s32 fade_frames, s32 texture, f32 tail_width, f32 length, f32 start_width_factor)
{
    extern f32 vec_length(void *);
    extern void vec_set_length(void *, void *, f32);
    V_00474078 offset;
    MovingRayParticle *particle = (MovingRayParticle *)particle_alloc(116);
    f32 *data;
    if (particle != 0) {
        particle->f4=rgba;
        particle->fC=end_rgba;
        particle->f9=34;
        particle->f3=72;
        particle->f1=3;
        particle->f2=moving_ray_textures[0][texture];
        data=&particle->f30;
        particle->f30=vec_length(velocity);
        particle->f10=*(Q_00474078 *)position;
        vec_set_length(&offset,velocity,length);
        __asm__("lqc2 $vf1, %1\n\tlqc2 $vf2, %2\n\tvsub.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, %0"
            : "=m"(particle->f20) : "m"(*(V_00474078 *)position), "m"(offset) : "vf1", "vf2");
        particle->fA=life;
        particle->f20.w=tail_width;
        particle->f8=fade_frames;
        ((f32 *)&particle->f10)[3]=width;
        data[1]=width;
        data[2]=start_width_factor;
        *(s16 *)&data[3]=particle->fA;
    }
    return particle;
}
/* localdecomp:end func_L01_00474078 */

/* localdecomp:start func_L01_004741B8 */
#include "vu0.h"
typedef struct {
    u8 b0, b1, b2, b3;
    u32 w4;
    u8 b8, b9;
    s16 hA;
    u32 wC;
    vu0_v4 v10;
    vu0_v4 v20;
    f32 f30, f34, f38;
    s16 h3C;
} P_4741B8;
/* Update of particle type 0x74: moves both ends by its speed, scales the head width over its
   life from the start width factor towards the base width, and fades both colors in the last
   frames. Freed when the timer ends. */
void particle_update_moving_ray(P_4741B8 *particle) {
    extern s32 timer_tick_short(void *);
    extern void particle_free(u8 *);
    extern void vec_set_length(void *, void *, f32);
    extern void vec_copy_unless_flag(void *, void *);
    vu0_v4 step;
    f32 *data = &particle->f30;
    f32 frames_left;
    s32 alpha;
    if (timer_tick_short(&particle->hA)) {
        particle_free((u8 *)particle);
        return;
    }
    vec_sub_ba(&step, &particle->v10, &particle->v20);
    step.w = 0.0f;
    vec_set_length(&step, &step, data[0]);
    vec_add_ba(&particle->v10, &particle->v10, &step);
    vec_add_ba(&particle->v20, &particle->v20, &step);
    vec_copy_unless_flag(&particle->v10, &particle->v10);
    vec_copy_unless_flag(&particle->v20, &particle->v20);
    frames_left = (f32)particle->hA;
    particle->v10.w = data[1] * ((data[2] - 1.0f) * (frames_left / (f32)*(s16 *)&data[3]) + 1.0f);
    if (particle->hA < particle->b8) {
        alpha = (s32)(frames_left / (f32)particle->b8 * 127.0f);
        particle->w4 = (alpha << 24) | (particle->w4 & 0xFFFFFF);
        particle->wC = (alpha << 24) | (particle->wC & 0xFFFFFF);
    }
}
/* localdecomp:end func_L01_004741B8 */

LINKER_REMNANT("asm/levels", func_L01_00474320);

/* localdecomp:start func_L01_00474328 */
typedef struct CustomParticleHandler CustomParticleHandler;
typedef struct {
    s32 pad;
    CustomParticleHandler *ops;
} CustomParticleData;
struct CustomParticleHandler {
    s32 pad[5];
    void (*fn)(u8 *a0, CustomParticleData *s);
};

extern s32 timer_tick_short(void *p);
extern void particle_free(u8 *a0);

/* Update of particle types that carry their own routine at +0x20 (type 0x75): frees the particle
   when its timer ends, otherwise calls that routine with the particle and its data. */
void particle_update_custom(u8 *particle)
{
    CustomParticleData *data = (CustomParticleData *)(particle + 32);

    if (data != 0) {
        if (timer_tick_short(particle + 10)) {
            particle_free(particle);
        } else if (data->ops != 0) {
            data->ops->fn(particle, data);
        }
    }
}
/* localdecomp:end func_L01_00474328 */

/* localdecomp:start func_L01_00474390 */
typedef int Q_00474390 __attribute__((mode(TI)));
extern u8 *slowing_ray_textures[];
typedef struct { f32 x,y,z,w; } __attribute__((aligned(16))) V_00474390;
typedef struct { u8 f0,f1,f2,f3; s32 f4; u8 f8,f9; s16 fA; s32 fC; Q_00474390 f10; V_00474390 f20; f32 f30,f34,f38; s16 f3C; } SlowingRayParticle;
/* Spawns a type 0x76 particle, the same ray as particle_spawn_moving_ray with its own texture
   list and an update that slows it at the end. Returns it or 0. */
SlowingRayParticle *particle_spawn_slowing_ray(u8 *position, u8 *velocity, f32 width, s32 life, s32 rgba, s32 end_rgba, s32 fade_frames, s32 texture, f32 tail_width, f32 length, f32 start_width_factor)
{
    extern f32 vec_length(void *);
    extern void vec_set_length(void *, void *, f32);
    V_00474390 offset;
    SlowingRayParticle *particle = (SlowingRayParticle *)particle_alloc(118);
    f32 *data;
    if (particle != 0) {
        particle->f4=rgba;
        particle->fC=end_rgba;
        particle->f9=34;
        particle->f3=72;
        particle->f1=3;
        particle->f2=slowing_ray_textures[0][texture];
        data=&particle->f30;
        particle->f30=vec_length(velocity);
        particle->f10=*(Q_00474390 *)position;
        vec_set_length(&offset,velocity,length);
        __asm__("lqc2 $vf1, %1\n\tlqc2 $vf2, %2\n\tvsub.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, %0"
            : "=m"(particle->f20) : "m"(*(V_00474390 *)position), "m"(offset) : "vf1", "vf2");
        particle->fA=life;
        particle->f20.w=tail_width;
        particle->f8=fade_frames;
        ((f32 *)&particle->f10)[3]=width;
        data[1]=width;
        data[2]=start_width_factor;
        *(s16 *)&data[3]=particle->fA;
    }
    return particle;
}
/* localdecomp:end func_L01_00474390 */

/* localdecomp:start func_L01_004744D0 */
#include "vu0.h"
typedef struct { f32 x,y,z,w; } __attribute__((aligned(16))) V_004744D0;
/* Update of particle type 0x76: like the moving ray, but its speed drops by 0.1 a frame in the
   last 10 frames. */
void particle_update_slowing_ray(u8 *particle)
{
    extern s32 timer_tick_short(void *);
    extern void particle_free(u8 *);
    extern void vec_set_length(void *,void *,f32);
    extern void vec_copy_unless_flag(void *,void *);
    V_004744D0 step;
    u8 *data=particle+48;
    u8 *tail,*head;
    f32 life_fraction;
    s32 alpha;
    if (timer_tick_short(particle+10)) {particle_free(particle);return;}
    if (*(s16 *)(particle+10)<10) *(f32 *)(particle+48)-=0.1f;
    vec_sub_ba(&step, (V_004744D0 *)(particle+16), (V_004744D0 *)(particle+32));
    step.w=0;
    vec_set_length(&step,&step,*(f32 *)(particle+48));
    head=particle+16;
    vec_add_ba(head, head, &step);
    vec_set_length(&step,&step,*(f32 *)(particle+48));
    tail=particle+32;
    vec_add_ba(tail, tail, &step);
    vec_copy_unless_flag(head,head);
    vec_copy_unless_flag(tail,tail);
    life_fraction=(f32)*(s16 *)(particle+10)/(f32)*(s16 *)(data+12);
    *(f32 *)(particle+28)=*(f32 *)(data+4)*(1.0f+(*(f32 *)(data+8)-1.0f)*life_fraction);
    if (*(s16 *)(particle+10)<particle[8]) {
        alpha=(s32)(((f32)*(s16 *)(particle+10)/(f32)particle[8])*127.0f)<<24;
        *(s32 *)(particle+4)=alpha|(*(s32 *)(particle+4)&0xFFFFFF);
        *(s32 *)(particle+12)=alpha|(*(s32 *)(particle+12)&0xFFFFFF);
    }
}
/* localdecomp:end func_L01_004744D0 */

/* localdecomp:start func_L01_00474680 */
#include "vu0.h"
extern f32 vec_length(void *);
extern void vec_set_length(void *, void *, f32);
extern u8 *glow_particle_textures[];
typedef struct { f32 f0; f32 f4; f32 f8; s16 hC; } StreakData;
typedef struct {
    u8 b0, b1, b2, b3;
    s32 w4;
    u8 b8, b9;
    s16 hA;
    s32 wC;
    vu0_v4 v10;
    vu0_v4 v20;
    StreakData q;
} StreakParticle;
/* Spawns a type 0x77 streak particle with a head at position, a tail a length behind along the
   velocity, head and tail widths, two colors, a life and fade time in frames and a texture
   entry. Returns it or 0. */
StreakParticle *particle_spawn_streak(vu0_v4 *position, vu0_v4 *velocity, s32 life, s32 rgba, s32 end_rgba, s32 fade_frames, f32 width, f32 tail_width, f32 length, f32 end_width_factor, s32 texture) {
    vu0_v4 offset;
    StreakParticle *particle = (StreakParticle *)particle_alloc(0x77);
    StreakData *data;
    if (particle != 0) {
        particle->w4 = rgba;
        particle->wC = end_rgba;
        particle->b9 = 0x22;
        particle->b3 = 0x48;
        particle->b1 = 3;
        particle->b2 = glow_particle_textures[0][texture];
        data = &particle->q;
        particle->q.f0 = vec_length(velocity);
        *(vu0_q *)&particle->v10 = *(vu0_q *)position;
        vec_set_length(&offset, velocity, length);
        vec_sub_ab(&particle->v20, position, &offset);
        particle->v20.w = tail_width;
        particle->b8 = fade_frames;
        particle->v10.w = width;
        particle->hA = life;
        data->hC = life;
        data->f4 = width;
        data->f8 = end_width_factor;
    }
    return particle;
}
/* localdecomp:end func_L01_00474680 */

/* localdecomp:start func_L01_004747C0 */
#include "vu0.h"
extern f32 streak_tail_speed_scale;
__asm__(".extern D_L01_001D7F88, 4");
/* Update of particle type 0x77, the streak: blends its width towards the end width factor over
   its life, moves the head by the speed (which drops 0.014 a frame) and the tail by a scaled
   share of it, and fades in the last frames. */
void particle_update_streak(u8 *particle) {
    extern s32 timer_tick_short(void *);
    extern void particle_free(u8 *);
    extern void vec_set_length(void *, void *, f32);
    extern void vec_copy_unless_flag(void *, void *);
    vu0_v4 step;
    u8 *data = particle + 0x30;
    u8 *head;
    u8 *tail;
    f32 life_fraction, width_factor;
    s32 alpha;
    if (timer_tick_short(particle + 0xA)) { particle_free(particle); return; }
    life_fraction = (f32)*(s16 *)(particle + 0xA) / (f32)*(s16 *)(data + 0xC);
    width_factor = *(f32 *)(data + 8) + (1.0f - *(f32 *)(data + 8)) * life_fraction;
    head = particle + 0x10;
    *(f32 *)(particle + 0x1C) = *(f32 *)(data + 4) * width_factor;
    *(f32 *)data -= 0.014f;
    tail = particle + 0x20;
    vec_sub_ba(&step, head, tail);
    step.w = 0;
    vec_set_length(&step, &step, *(f32 *)data);
    vec_add_ba(head, head, &step);
    vec_set_length(&step, &step, *(f32 *)data * streak_tail_speed_scale);
    vec_add_ba(tail, tail, &step);
    vec_copy_unless_flag(head, head);
    vec_copy_unless_flag(tail, tail);
    if (*(s16 *)(particle + 0xA) < particle[8]) {
        alpha = (s32)((f32)*(s16 *)(particle + 0xA) / (f32)particle[8] * 127.0f);
        *(u32 *)(particle + 4) = (alpha << 24) | (*(u32 *)(particle + 4) & 0xFFFFFF);
        *(u32 *)(particle + 0xC) = (alpha << 24) | (*(u32 *)(particle + 0xC) & 0xFFFFFF);
    }
}
/* localdecomp:end func_L01_004747C0 */

/* localdecomp:start func_L01_00474968 */
extern s32 timer_tick_short(void *p);
extern void particle_free(u8 *a0);
/* Update of particle types that carry their own routine at +0x30 (type 0x78): frees the particle
   when its timer ends, otherwise calls that routine with the particle and its data. */
void particle_update_custom_extended(u8 *particle) {
    u8 *data = particle + 48;
    if (data != 0) {
        if (((s32 (*)(u8 *particle))timer_tick_short)(particle + 10) != 0) {
            particle_free(particle);
        } else {
            (*(void (**)(u8 *, u8 *))(*(u8 **)(data + 4) + 20))(particle, data);
        }
    }
}
/* localdecomp:end func_L01_00474968 */

/* localdecomp:start func_L01_004749C8 */
typedef int Q_004749C8 __attribute__((mode(TI)));
extern u8 *fluttering_scrap_textures[];
/* Spawns a type 0x79 particle, a small fluttering scrap at pos with velocity vel that lasts life
   frames (60 Hz), with random size, gravity and spin. Returns it or 0. */
u8 *particle_spawn_fluttering_scrap(Q_004749C8 *position, Q_004749C8 *velocity, s32 life)
{
    extern LandingSparkParticle *particle_alloc(s32);
    extern s32 rand_below(s32);
    extern f32 rand_range(f32, f32);
    extern u8 rand_int(s32, s32);
    extern f32 rand_angle(void);
    u8 *particle = (u8 *)particle_alloc(121);
    u8 *data;
    if (particle != 0) {
        particle[9] = 66;
        particle[3] = rand_below(4) ? 72 : 68;
        particle[1] = 0;
        data = particle + 32;
        particle[2] = *fluttering_scrap_textures[0];
        *(f32 *)(particle + 12) = rand_range(0.05f, 0.15f) * 210000.0f;
        particle[8] = rand_below(255);
        *(s16 *)(particle + 10) = (life * 5 + 2) / 6;
        *(Q_004749C8 *)(particle + 16) = *position;
        *(Q_004749C8 *)data = *velocity;
        *(f32 *)(data + 12) = rand_range(0.6f, 2.6f) * 0.00040000002f;
        *(f32 *)(data + 24) = *(f32 *)(particle + 12) * 2.0f;
        *(s16 *)(data + 22) = rand_int(0, 3);
        *(s16 *)(data + 20) = ((life / 2) * 5 + 2) / 6;
        *(f32 *)(data + 28) = rand_angle();
    }
    return particle;
}
/* localdecomp:end func_L01_004749C8 */

/* localdecomp:start func_L01_00474B48 */
#include "vu0.h"
typedef int Q_00474B48 __attribute__((mode(TI)));
extern u8 hero_position[];
extern s32 frame_counter;
extern f32 game_camera_00474B48[];

/* Update of particle type 0x79: drifts with drag and gravity, is pushed aside when the moving
   hero is within 1.05 units, and every tenth frame gets a small push along a wandering
   direction. Fades out in the second half of its life. */
void particle_update_fluttering_scrap(u8 *particle)
{
    extern void vec_copy_unless_flag(void *,void *);
    extern void vec_scale(void *,void *,f32);
    extern f32 vec_distance_00474B48(void *,void *);
    extern f32 rand_range(f32,f32);
    extern void vec_set_length(void *,void *,f32);
    extern f32 angle_add(f32,f32);
    extern f32 fast_sin(f32);
    extern s32 timer_tick_short(void *);
    extern void particle_free(u8 *);
    vu0_v4 push,hero_pos;
    u8 *data=particle+0x20;
    u8 *position=particle+0x10;
    u8 *hero_block;
    vec_copy_unless_flag(position,position);
    vec_scale(data,data,0.9f);
    *(f32 *)(data+8)-=*(f32 *)(data+12);
    vec_add_ba((vu0_v4 *)(position), (vu0_v4 *)(position), (vu0_v4 *)(data));
    vec_copy_unless_flag(position,position);
    if(vec_distance_00474B48(position,hero_position)<1.05f) {
        hero_block=hero_position-0x80;
        if(*(f32 *)(hero_block+0x170)!=0.0f) {
            *(Q_00474B48 *)&hero_pos=*(Q_00474B48 *)hero_position;
            vec_sub_ab((vu0_v4 *)(&push), (vu0_v4 *)(position), (vu0_v4 *)(&hero_pos));
            vec_set_length(&push,&push,*(f32 *)(hero_block+0x170)*0.2f+rand_range(0.1f,2.0f)*0.020000001f*0.15f);
            particle[8]+=(s32)((f32)*(s16 *)(data+0x16)**(f32 *)(hero_block+0x170)*0.5f);
            vec_add_ba((vu0_v4 *)(position), (vu0_v4 *)(position), (vu0_v4 *)(&push));
        }
    }
    /* Every tenth frame the wander angle advances by one radian. */
    if(frame_counter%10==0) {
        *(f32 *)(data+0x1c)=angle_add(*(f32 *)(data+0x1c),1.0f);
        { f32 strength=fast_sin(*(f32 *)(data+0x1c))*0.0075f;
        vec_set_length(&push,game_camera_00474B48,strength); }
        vec_add_ab((vu0_v4 *)(data), (vu0_v4 *)(data), (vu0_v4 *)(&push));
    }
    if(*(s16 *)(particle+0xa)<*(s16 *)(data+0x14))
        *(s32 *)(particle+4)=((s32)((f32)*(s16 *)(particle+0xa)/(f32)*(s16 *)(data+0x14)*128.0f)<<24)|0x204040;
    else *(s32 *)(particle+4)=0x4f204040;
    particle[8]+=data[0x16];
    if(timer_tick_short(particle+0xa)) particle_free(particle);
}
/* localdecomp:end func_L01_00474B48 */

LINKER_REMNANT("asm/levels", func_L01_00474DD8);

/* localdecomp:start func_L01_00474DE0 */
#include "vu0.h"
/* Update of particle type 0x7A, stuck to a moby: it follows a joint (offset along one of its
   axes) or one of the moby class's points, blends its size over its life and fades at the end.
   Freed with its timer or when the moby is gone. */
void particle_update_attached(u8 *particle) {
    extern s32 timer_tick_short(void *);
    extern void particle_free(u8 *);
    extern void moby_joint_matrix(void *,s32,void *);
    extern void moby_point_position(void *,s32,void *);
    extern void vec_set_length(void *,void *,f32);
    vu0_v4 matrix[4],offset;
    u8 *data=particle+0x20;
    u8 *moby;
    f32 life_fraction,end_size;
    s32 life,fade_frames;
    if(timer_tick_short(particle+0xA) || !(moby=*(u8 **)data) || moby[0x20]==254 || moby[0x20]==253) {
        particle_free(particle);
        return;
    }
    if(*(f32 *)(data+0x10)!=0.0f) {
        moby_joint_matrix(moby,data[0x14],matrix);
        vec_set_length(&offset,&matrix[data[0x17]],*(f32 *)(data+0x10));
        __asm__("lqc2 $vf1, %1\n\tlqc2 $vf2, %2\n\tvadd.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, %0"
            : "=m"(*(vu0_v4 *)(particle+0x10)) : "m"(matrix[3]), "m"(offset) : "vf1", "vf2");
    } else {
        moby_point_position(moby,data[0x14],particle+0x10);
    }
    life=*(s16 *)(particle+0xA);
    life_fraction=(f32)life/(f32)*(s16 *)(data+0xE);
    end_size=*(f32 *)(data+8);
    *(f32 *)(particle+0xC)=end_size+(*(f32 *)(data+4)-end_size)*life_fraction;
    fade_frames=*(s16 *)(data+0xC);
    if(life<fade_frames) {
        *(u32 *)(particle+4)=(*(u32 *)(particle+4)&0xFFFFFF)|((s32)((f32)data[0x16]*(f32)life/(f32)fade_frames)<<24);
    }
}
/* localdecomp:end func_L01_00474DE0 */

/* localdecomp:start func_L01_00474F38 */
#include "vu0.h"
typedef struct {
    vu0_v4 velocity;
    s16 timer, duration;
    u8 phase, first, second, third;
    f32 scale;
} PhasedSpinState;


__asm__(".extern D_L01_001D7FA0, 4");
extern s32 phased_spin_start_rate;
__asm__(".extern D_L01_001D7FA4, 4");
extern s32 phased_spin_mid_rate;
__asm__(".extern D_L01_001D7F94, 4");
extern s32 phased_spin_mid_color;
__asm__(".extern D_L01_001D7F90, 4");
extern s32 phased_spin_start_color;
__asm__(".extern D_L01_001D7F98, 4");
extern s32 phased_spin_end_color;
__asm__(".extern D_L01_001D7F9C, 4");
extern f32 phased_spin_start_size;
typedef struct {
    s32 type, color;
    u8 spin, pad9[3];
    f32 scale;
    vu0_v4 pos;
    PhasedSpinState state;
} PhasedSpinParticle;
/* Update of particle type 0x7B, a three-phase particle: it first moves and spins steadily, then
   slows while its size and color blend, then spins down and blends again, and is freed. Bit 8 of
   its address picks the spin direction. */
void particle_update_phased_spin(PhasedSpinParticle *particle) {
    extern s32 timer_tick_short(void *);
    extern void vec_scale(void *, void *, f32);
    extern s32 lerp_int(s32, s32, f32);
    extern f32 lerp(f32, f32, f32);
    extern s32 colour_lerp(s32, s32, f32);
    extern void particle_free(u8 *);
    PhasedSpinState *state = &particle->state;
    vu0_v4 step;
    f32 phase_left;

    if (timer_tick_short(&state->timer)) {
        s32 next_phase = (s32)++state->phase + 1;
        s32 duration;
        if (next_phase == 0) duration = state->first;
        else if (next_phase == 1) duration = state->second;
        else duration = state->third;
        state->timer = duration;
        state->duration = duration;
    }
    if (state->phase == 0) {
        s32 spin;
        s32 result;
        vec_add_ba(&particle->pos, &particle->pos, &state->velocity);
        spin = particle->spin;
        if (!(((s32)particle >> 8) & 1)) result = spin - phased_spin_start_rate;
        else result = spin + phased_spin_start_rate;
        particle->spin = result;
    } else if (state->phase == 1) {
        s32 n;
        s32 spin;
        phase_left = (f32)state->timer;
        phase_left /= (f32)state->duration;
        vec_scale(&step, state, phase_left);
        n = lerp_int(phased_spin_mid_rate, phased_spin_start_rate, phase_left);
        vec_add_ba(&particle->pos, &particle->pos, &step);
        spin = particle->spin + n;
        if (!(((s32)particle >> 8) & 1)) spin = particle->spin - n;
        particle->spin = spin;
        particle->scale = lerp(state->scale, phased_spin_start_size, phase_left);
        particle->color = colour_lerp(phased_spin_mid_color, phased_spin_start_color, phase_left);
    } else if (state->phase == 2) {
        s32 n;
        s32 spin;
        phase_left = (f32)state->timer;
        phase_left /= (f32)state->duration;
        n = lerp_int(0, phased_spin_mid_rate, phase_left);
        spin = particle->spin + n;
        if (!(((s32)particle >> 8) & 1)) spin = particle->spin - n;
        particle->spin = spin;
        particle->scale = lerp(state->scale * 0.5f, state->scale, phase_left);
        particle->color = colour_lerp(phased_spin_end_color, phased_spin_mid_color, phase_left);
    } else {
        particle_free((u8 *)particle);
    }
}
/* localdecomp:end func_L01_00474F38 */


/* localdecomp:start func_L01_00475128 */
typedef int Quad_00475128 __attribute__((mode(TI)));
typedef struct {
    Quad_00475128 v;
    s32 owner;
    f32 scale, speed;
    u8 alpha, mode, flag;
} DamagingFlameData;
typedef struct {
    u8 type, flags, texture, render;
    s32 rgba;
    u8 spin, render2;
    s16 life;
    f32 age;
    Quad_00475128 position;
    DamagingFlameData sub;
} DamagingFlameParticle;
extern u8 *D_L01_00221288_00475128[];
/* Spawns a type 0x7C flame-like particle owned by a moby, with velocity, color, life, a chance
   of dropping child particles, a damage amount, a floor height and start and end sizes. Returns
   it or 0. */
DamagingFlameParticle *particle_spawn_damaging_flame(s32 owner, Quad_00475128 *position, Quad_00475128 *velocity,
                                s32 rgba, s32 life, u8 child_chance, u8 damage, u8 texture,
                                f32 floor_z, f32 start_size, f32 end_size)
{
    extern LandingSparkParticle *particle_alloc(s32);
    extern s32 rand_below(s32);
    DamagingFlameParticle *particle;
    DamagingFlameData *data;
    particle = (DamagingFlameParticle *)particle_alloc(0x7C);
    if (particle) {
        particle->flags=0;
        particle->render2=0x44;
        particle->render=0x48;
        particle->spin=rand_below(0x100);
        particle->age=start_size;
        particle->texture=D_L01_00221288_00475128[0][texture];
        particle->rgba=rgba;
        particle->life=life;
        particle->position=*position;
        ((f32 *)&particle->position)[3]=1.0f/(f32)life;
        data=&particle->sub;
        data->owner=owner;
        data->v=*velocity;
        /* The store order is a scheduling lever: gcc issues the last store of the
         * run to one base first and the rest in source order, so writing these
         * backwards of retail is what reproduces retail's at 0x00475210. */
        ((f32 *)&data->v)[3]=floor_z;
        data->scale=start_size;
        data->speed=end_size;
        data->alpha=rgba>>24;
        data->flag=child_chance;
        data->mode=damage;
    }
    return particle;
}
/* localdecomp:end func_L01_00475128 */

/* localdecomp:start func_L01_00475278 */
typedef int Q_00475278 __attribute__((mode(TI)));
typedef struct { f32 x,y,z,w; } __attribute__((aligned(16))) V_00475278;
extern u8 D_L01_001D7FC0_00475278;
extern s32 D_L01_001D7FBC_00475278;
extern s32 D_L01_001D7FB4_00475278;
extern s32 D_L01_001D7FB8_00475278;
extern f32 D_L01_001D7FAC_00475278;
extern f32 D_L01_001D7FB0_00475278;
extern f32 D_L01_001D7FA8_00475278;
#include "structs/hero.h"
extern struct Hero hero;

extern u8 *ball_touched_mobys[];
extern u8 zero_vector[] __attribute__((section(".sdata")));
__asm__(".extern D_L01_001D7FB4_00475278, 4");
__asm__(".extern D_L01_001D7FB8_00475278, 4");
__asm__(".extern D_L01_001D7FAC_00475278, 4");
__asm__(".extern D_L01_001D7FB0_00475278, 4");
__asm__(".extern D_L01_001D7FA8_00475278, 4");
/* Update of particle type 0x7C: blends size and alpha over its life, moves (staying above its
   floor height while falling) and now and then drops a child particle. While still fairly opaque
   it damages the hero on contact and then sets the owner moby's triggered flag. */
void particle_update_damaging_flame(u8 *particle) {
    extern s32 timer_tick_short(void *);
    extern void particle_free(u8 *);
    extern s32 rand_below(s32);
    extern u8 rand_int(s32,s32);
    extern f32 rand_range(f32,f32);
    extern f32 fast_atan2(f32,f32);
    extern f32 angle_add(f32,f32);
    extern f32 vec_length_xy(void *);
    extern void vec_jitter(void *,f32);
    extern void dir_from_angles(void *,f32,f32,f32);
    extern u8 *particle_spawn_damaging_flame_00475278(s32,void *,void *,s32,f32,s32,s32,s32,s32,f32,f32);
    extern s32 ball_damage(void *,s32,s32,s32,f32);
    extern void damage_queue_add(void *,s32,s32,void *,void *,f32);
    extern void moby_set_triggered(s32,s32);
    u8 *data;
    f32 life_fraction, radius, inverse_life, min_z, speed, heading, yaw, pitch, range;
    u32 alpha;
    s32 hit_count;
    u8 **hit_list, *child;
    V_00475278 child_position, child_velocity;
    if (timer_tick_short(particle+10)) {particle_free(particle);return;}
    data=particle+32;
    particle[8]+=D_L01_001D7FC0_00475278;
    inverse_life=*(f32 *)(particle+28);
    life_fraction=(f32)*(s16 *)(particle+10)*inverse_life;
    alpha=(u8)(s32)((f32)data[28]*life_fraction);
    *(s32 *)(particle+4)=(*(s32 *)(particle+4)&0xFFFFFF)|(alpha<<24);
    *(f32 *)(particle+12)=*(f32 *)(data+24)+(*(f32 *)(data+20)-*(f32 *)(data+24))*life_fraction;
    radius=*(f32 *)(particle+12)/500000.0f;
    if (0.0f < *(f32 *)(data+12) && *(f32 *)(data+8)<0.0f) {
        f32 delta;
        min_z=*(f32 *)(data+12)+radius;
        delta=min_z-*(f32 *)(particle+24);
        if (*(f32 *)(data+8)*5.0f<delta)
            *(f32 *)(data+8)=delta/5.0f;
        __asm__("lqc2 $vf1, %0
	lqc2 $vf2, %1
	vadd.xyz $vf1, $vf1, $vf2
	sqc2 $vf1, %0"
           : "+m"(*(V_00475278 *)(particle+16)) : "m"(*(V_00475278 *)(particle+32)) : "vf1","vf2");
        if (*(f32 *)(particle+24)<min_z) *(f32 *)(particle+24)=min_z;
    } else {
        __asm__("lqc2 $vf1, %0
	lqc2 $vf2, %1
	vadd.xyz $vf1, $vf1, $vf2
	sqc2 $vf1, %0"
           : "+m"(*(V_00475278 *)(particle+16)) : "m"(*(V_00475278 *)data) : "vf1","vf2");
    }
    if (data[30] && !rand_below(data[30])) {
        if (!rand_below(D_L01_001D7FBC_00475278)) {
            *(Q_00475278 *)&child_position=0;
            child_position.z=radius*0.20000002f;
            child=particle_spawn_damaging_flame_00475278(*(s32 *)(data+16),particle+16,&child_position,((s32)(life_fraction*64.0f)<<24)|0x202020,0.0f,33,0,0,1,*(f32 *)(particle+12),*(f32 *)(particle+12)*0.8f);
            if(child) child[3]=68;
        } else {
            V_00475278 *child_velocity_ptr;
            *(Q_00475278 *)&child_position=*(Q_00475278 *)(particle+16);
            vec_jitter(&child_position,radius);
            child_velocity_ptr=&child_velocity;
            speed=D_L01_001D7FAC_00475278*1.2f*radius;
            heading=fast_atan2(*(f32 *)data,*(f32 *)(data+4));
            yaw=angle_add(heading,rand_range(-(D_L01_001D7FB0_00475278*0.017453292f),D_L01_001D7FB0_00475278*0.017453292f));
            pitch=angle_add(fast_atan2(vec_length_xy(data),*(f32 *)(data+8)),rand_range(0.0f,D_L01_001D7FB0_00475278*0.017453292f));
            dir_from_angles(child_velocity_ptr,speed,yaw,pitch);
            child=particle_spawn_damaging_flame_00475278(*(s32 *)(data+16),&child_position,child_velocity_ptr,*(s32 *)(particle+4),0.0f,rand_int((D_L01_001D7FB4_00475278*5+2)/6,(D_L01_001D7FB8_00475278*5+2)/6),0,0,0,*(f32 *)(particle+12),*(f32 *)(particle+12)*D_L01_001D7FA8_00475278);
            if(child) child[2]=particle[2];
        }
    }
    if(data[29] && alpha>=15) {
        hit_count=ball_damage(particle+16,1,*(s32 *)(data+16),0,radius);
        if(hit_count>0) {
            hit_list=ball_touched_mobys;
            { s32 count=hit_count;
            do {
                if(*hit_list==(u8 *)hero.body_moby) {
                    damage_queue_add(*hit_list,*(s32 *)(data+16),1,*hit_list+16,zero_vector,(f32)data[29]);
                    moby_set_triggered(*(s32 *)(data+16),1);
                }
                --count; ++hit_list;
            }while(count); }
        }
    }
    *(f32 *)(particle+28)=inverse_life;
}
/* localdecomp:end func_L01_00475278 */

/* localdecomp:start func_L01_004756D0 */
extern s32 timer_tick_short(void *p);
extern void particle_free(u8 *);
extern s32 colour_lerp(s32, s32, f32);
extern f32 fading_sprite_min_size;

/* Update of particle type 0x7D: blends its color over its life and changes size by a fixed step,
   and is freed when the timer ends or it gets too small. */
void particle_update_fading_sprite(u8 *particle) {
    if (((s32 (*)(u8 *))timer_tick_short)(particle + 10) != 0 || *(f32 *)(particle + 12) < fading_sprite_min_size * 210000.0f) {
        particle_free(particle);
    } else {
        u8 *data = particle + 32;
        *(s32 *)(particle + 4) = colour_lerp(*(s32 *)(data + 8), *(s32 *)(data + 4),
                                         (f32)*(s16 *)(particle + 10) * *(f32 *)(data + 12));
        *(f32 *)(particle + 12) = *(f32 *)(particle + 12) + *(f32 *)(particle + 32);
    }
}
/* localdecomp:end func_L01_004756D0 */

/* localdecomp:start func_L01_00475770 */
typedef int Q_00475770 __attribute__((mode(TI)));
extern u8 *D_L01_00221230[];
extern u8 *particle_smoke_textures[];
extern u8 *particle_sprite_textures[];
/* Spawns a type 0x7E particle, a piece of debris at pos with velocity vel, one of three
   textures, a size and a floor height; the flag says whether it makes a puff where it lands.
   Returns it or 0. */
u8 *particle_spawn_debris(Q_00475770 *position, Q_00475770 *velocity, s32 unused, u8 landing_puff, f32 size, f32 floor_z) {
    extern LandingSparkParticle *particle_alloc(s32);
    extern u8 rand_int(s32, s32);
    extern s32 rand_below(s32);
    extern f32 rand_range(f32, f32);
    u8 *particle = (u8 *)particle_alloc(126);
    u8 *data;
    s32 texture_pick;
    if (particle != 0) {
        particle[1] = 0;
        particle[9] = 0x42;
        particle[3] = 0x44;
        data = particle + 0x20;
        texture_pick = rand_int(0,2);
        if (texture_pick == 0) particle[2] = *D_L01_00221230[0];
        else if (texture_pick == 1) particle[2] = *particle_smoke_textures[0];
        else if (texture_pick == 2) particle[2] = particle_sprite_textures[0][10];
        *(f32 *)(particle + 0xC) = size * 210000.0f;
        particle[8] = rand_below(255);
        *(s16 *)(particle + 0xA) = (rand_int(100,120)*5+2)/6;
        data[0x1C] = 0;
        *(f32 *)(data + 0x10) = 1.0f / *(s16 *)(particle + 0xA);
        *(f32 *)(data + 0x14) = floor_z;
        data[0x1D] = landing_puff;
        *(Q_00475770 *)(particle + 0x10) = *position;
        *(Q_00475770 *)data = *velocity;
        *(f32 *)(data + 0xC) = rand_range(1.6f,6.0f) * 0.0004000000189989805f;
    }
    return particle;
}
/* localdecomp:end func_L01_00475770 */

/* localdecomp:start func_L01_00475910 */
#include "vu0.h"
#include "structs/hero.h"
extern struct Hero hero;
typedef struct { u8 pad[0x140]; f32 x, y; } DebrisCameraView;
extern u8 game_camera[];
extern u8 *particle_smoke_textures[];
/* Update of particle type 0x7E: it changes color for its first life, then falls until it reaches
   its floor height (making one sprite puff there if flagged) for 250 frames, then fades for 125
   and is freed. */
void particle_update_debris(u8 *particle) {
    extern void vec_copy_unless_flag(void *, void *);
    extern s32 colour_lerp(s32, s32, f32);
    extern f32 fast_atan2(f32, f32);
    extern f32 rand_range_signed(f32, f32);
    extern f32 angle_add(f32, f32);
    extern f32 fast_cos(f32);
    extern f32 fast_sin(f32);
    extern u8 rand_int(s32, s32);
    extern s32 rand_below(s32);
    extern u8 *particle_spawn_sprite(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
    extern s32 timer_tick_short(void *);
    extern void particle_free(u8 *);
    f32 puff_position[4], puff_velocity[4];
    f32 *puff_velocity_ptr;
    u8 *data = particle + 0x20;
    u8 *puff;
    f32 heading, drift_angle;
    s32 life, spin;
    vec_copy_unless_flag(particle + 0x10, particle + 0x10);
    if (data[0x1C] == 0) {
        *(s32 *)(particle + 4) = colour_lerp(0x7F232323, 0x7F373737, (f32)*(s16 *)(particle + 0xA) * *(f32 *)(data + 0x10));
    } else if (data[0x1C] == 1) {
        if (*(f32 *)(particle + 0x18) > *(f32 *)(data + 0x14)) {
            __asm__("lqc2 $vf1, %0\n\tlqc2 $vf2, %1\n\tvadd.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, %0"
                : "+m"(*(vu0_v4 *)(particle + 0x10)) : "m"(*(vu0_v4 *)(particle + 0x20)) : "vf1", "vf2");
            *(f32 *)(data + 8) -= *(f32 *)(data + 0xC);
        } else if (data[0x1D]) {
            heading = fast_atan2(hero.pos.x - ((DebrisCameraView *)game_camera)->x, hero.pos.y - ((DebrisCameraView *)game_camera)->y);
            rand_range_signed(1.0f, 2.0f);
            puff_position[0] = *(f32 *)(particle + 0x10) + rand_range_signed(0.0f, 0.15f);
            puff_position[1] = *(f32 *)(particle + 0x14) + rand_range_signed(0.0f, 0.15f);
            puff_position[2] = *(f32 *)(particle + 0x18) + 0.1f;
            drift_angle = angle_add(heading, rand_range_signed(0.0f, -6.2831855f));
            puff_velocity[0] = fast_cos(drift_angle) * 0.040000003f;
            puff_velocity[1] = fast_sin(drift_angle) * 0.040000003f;
            puff_velocity_ptr = puff_velocity;
            puff_velocity[2] = 0.0f;
            life = (rand_int(10, 30) * 5 + 2) / 6;
            spin = rand_int(-2, -4);
            puff = particle_spawn_sprite(puff_position, puff_velocity_ptr, life, 0x202020, spin, 127, 0, 189000.0f, 84000.0f, 0.0f, 0);
            if (puff) {
                puff[2] = particle_smoke_textures[0][0];
                puff[3] = rand_below(6) ? 72 : 68;
            }
            data[0x1D] = 0;
        }
    } else if (data[0x1C] == 2) {
        *(s32 *)(particle + 4) = colour_lerp(0x00232323, 0x7F232323, (f32)*(s16 *)(particle + 0xA) * *(f32 *)(data + 0x10));
    }
    if (timer_tick_short(particle + 0xA) && data[0x1C] == 0) {
        data[0x1C] = 1;
        *(s16 *)(particle + 0xA) = 250;
    } else if (timer_tick_short(particle + 0xA) && data[0x1C] == 1) {
        data[0x1C] = 2;
        *(s16 *)(particle + 0xA) = 125;
        *(f32 *)(data + 0x10) = 0.008f;
    } else if (timer_tick_short(particle + 0xA) && data[0x1C] == 2) {
        particle_free(particle);
    }
}
/* localdecomp:end func_L01_00475910 */

/* localdecomp:start func_L01_00475C60 */
typedef struct {
    s128_00470258 v;
    f32 delta;
    u8 mode;
    u8 pad15;
    s16 scale;
    s32 first;
    s32 second;
} SpinningSpriteData;
extern u8 *spinning_sprite_textures[];
/* Spawns a type 0x7F spinning sprite: position, velocity, life, spin step, start and end color,
   texture entry, start and end size and gravity. Returns it or 0. */
LandingSparkParticle *particle_spawn_spinning_sprite(s128_00470258 *position, s128_00470258 *velocity,
    s32 life, s32 spin, s32 start_color, s32 end_color, s32 texture,
    f32 start_size, f32 end_size, f32 gravity) {
    extern LandingSparkParticle *particle_alloc(s32);
    extern s32 fe_func_00443948(s32);
    LandingSparkParticle *particle = particle_alloc(127);
    SpinningSpriteData *data;
    if (particle != 0) {
        particle->f10 = *position;
        particle->f9 = 68;
        particle->f3 = 72;
        particle->f1 = 0;
        particle->fC = start_size;
        particle->f8 = fe_func_00443948(255);
        particle->f2 = spinning_sprite_textures[0][texture];
        particle->fA = life;
        data = (SpinningSpriteData *)&particle->sub;
        data->v = *velocity;
        ((f32 *)&data->v)[3] = 1.0f / (f32)(s16)life;
        data->delta = (end_size - start_size) / life;
        data->first = start_color;
        data->second = end_color;
        data->scale = gravity * 128.0f;
        data->mode = spin;
    }
    return particle;
}
/* localdecomp:end func_L01_00475C60 */

/* localdecomp:start func_L01_00475DC8 */
#include "vu0.h"
typedef struct { f32 x,y,z,w; } __attribute__((aligned(16))) V_00475DC8;
extern s32 level_custom_gravity;
/* Update of particle type 0x7F, the spinning sprite: blends its color, moves under gravity
   (straight down, or away from the level's up where it varies), spins and grows. Freed when the
   timer ends. */
void particle_update_spinning_sprite(u8 *particle)
{
    extern s32 timer_tick_short(void *);
    extern void particle_free(u8 *);
    extern s32 colour_lerp(s32,s32,f32);
    extern void vec_copy_unless_flag(void *,void *);
    extern void gravity_up(void *,void *);
    extern void vec_set_length(void *,void *,f32);
    u8 *data;
    u8 *position;
    V_00475DC8 up;
    if (timer_tick_short(particle+10)) {
        particle_free(particle);
        return;
    }
    data=particle+32;
    position=particle+16;
    *(s32 *)(particle+4)=colour_lerp(*(s32 *)(data+28),*(s32 *)(data+24),(f32)*(s16 *)(particle+10)**(f32 *)(data+12));
    vec_add_ab(particle+16, particle+16, data);
    vec_copy_unless_flag(position,position);
    if (!level_custom_gravity) {
        *(f32 *)(data+8)-=(f32)*(s16 *)(data+22)*0.0078125f*0.00040000002f;
    } else {
        gravity_up(position,&up);
        vec_set_length(&up,&up,-((f32)*(s16 *)(data+22)*0.0078125f*0.00040000002f));
        vec_add_ab(particle+16, particle+16, &up);
    }
    particle[8]+=data[20];
    *(f32 *)(particle+12)+=*(f32 *)(data+16);
}
/* localdecomp:end func_L01_00475DC8 */

/* localdecomp:start func_L01_00475F28 */
typedef int Q_00475F28 __attribute__((mode(TI)));
extern u8 *tinted_debris_textures[];
/* Spawns a type 0x80 particle, debris like type 0x7E with its own three textures: position,
   velocity, size, a floor height and whether it makes a puff where it lands. Returns it or 0. */
u8 *particle_spawn_tinted_debris(Q_00475F28 *position, Q_00475F28 *velocity, s32 unused, u8 landing_puff, f32 scale, f32 floor_z) {
    extern LandingSparkParticle *particle_alloc(s32);
    extern u8 rand_int(s32, s32);
    extern s32 rand_below(s32);
    extern f32 rand_range(f32, f32);
    u8 *particle = (u8 *)particle_alloc(128);
    u8 *data;
    s32 texture_pick;
    if (particle != 0) {
        particle[3]=72;
        particle[1]=0;
        particle[9]=66;
        data=particle+32;
        texture_pick=rand_int(0,3);
        if (texture_pick==0) particle[2]=tinted_debris_textures[0][0];
        else if (texture_pick==1) particle[2]=tinted_debris_textures[0][1];
        else if (texture_pick>=2) particle[2]=tinted_debris_textures[0][2];
        *(f32 *)(particle+12)=scale*210000.0f;
        particle[8]=rand_below(255);
        *(s16 *)(particle+10)=(rand_int(100,120)*5+2)/6;
        data[28]=0;
        *(f32 *)(data+16)=1.0f / *(s16 *)(particle+10);
        *(f32 *)(data+20)=floor_z;
        data[29]=landing_puff;
        *(Q_00475F28 *)(particle+16)=*position;
        *(Q_00475F28 *)data=*velocity;
        *(f32 *)(data+12)=rand_range(1.6f,6.0f)*0.0004000000189989805f;
    }
    return particle;
}
/* localdecomp:end func_L01_00475F28 */

/* localdecomp:start func_L01_004760C8 */
#include "vu0.h"
#include "structs/hero.h"
extern struct Hero hero;
typedef struct { u8 pad[0x140]; f32 x, y; } Target_004760C8;
extern u8 game_camera[];
extern u8 *particle_smoke_textures[];
/* Update of particle type 0x80: the same as type 0x7E's waiting, falling and fading debris, with
   a blue tint in the first phase and a slightly different puff. */
void particle_update_tinted_debris(u8 *particle)
{
    extern void vec_copy_unless_flag(void *, void *);
    extern s32 colour_lerp(s32, s32, f32);
    extern f32 fast_atan2(f32, f32);
    extern f32 rand_range_signed(f32, f32);
    extern f32 angle_add(f32, f32);
    extern f32 fast_cos(f32);
    extern f32 fast_sin(f32);
    extern u8 rand_int(s32, s32);
    extern u8 *particle_spawn_sprite(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
    extern s32 timer_tick_short(void *);
    extern void particle_free(u8 *);
    vu0_v4 puff_position, puff_velocity;
    vu0_v4 *velocity_ptr;
    u8 *data = particle + 0x20;
    f32 drift_angle, heading;
    s32 life, spin;
    u8 *puff;
    vec_copy_unless_flag(particle + 0x10, particle + 0x10);
    if (data[0x1C] == 0) {
        *(s32 *)(particle + 4) = colour_lerp(0x4FBF2323, 0x4F202020, (f32)*(s16 *)(particle + 10) * *(f32 *)(data + 0x10));
    } else if (data[0x1C] == 1) {
        if (*(f32 *)(particle + 0x18) > *(f32 *)(data + 0x14)) {
            __asm__("lqc2 $vf1, %0\n\tlqc2 $vf2, %1\n\tvadd.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, %0"
                : "+m"(*(vu0_v4 *)(particle + 0x10)) : "m"(*(vu0_v4 *)(particle + 0x20)) : "vf1", "vf2");
            *(f32 *)(data + 8) -= *(f32 *)(data + 12);
        } else if (data[0x1D]) {
            heading = fast_atan2(hero.pos.x - ((Target_004760C8 *)game_camera)->x, hero.pos.y - ((Target_004760C8 *)game_camera)->y);
            rand_range_signed(1.0f, 2.0f);
            puff_position.x = *(f32 *)(particle + 0x10) + rand_range_signed(0.0f, 0.15f);
            puff_position.y = *(f32 *)(particle + 0x14) + rand_range_signed(0.0f, 0.15f);
            puff_position.z = *(f32 *)(particle + 0x18) + 0.1f;
            drift_angle = angle_add(heading, rand_range_signed(0.0f, -6.2831855f));
            puff_velocity.x = fast_cos(drift_angle) * 0.040000003f;
            puff_velocity.y = fast_sin(drift_angle) * 0.040000003f;
            velocity_ptr = &puff_velocity;
            puff_velocity.z = 0.0f;
            life = (rand_int(10, 30) * 5 + 2) / 6;
            spin = rand_int(-2, -4);
            puff = particle_spawn_sprite(&puff_position, velocity_ptr, life, 0x303030, spin, 127, 0, 189000.0f, 84000.0f, 0.0f, 0);
            if (puff) {
                u8 texture = particle_smoke_textures[0][0];
                puff[3] = 0x48;
                puff[2] = texture;
            }
            data[0x1D] = 0;
        }
    } else if (data[0x1C] == 2) {
        *(s32 *)(particle + 4) = colour_lerp(0x232323, 0x7F232323, (f32)*(s16 *)(particle + 10) * *(f32 *)(data + 0x10));
    }
    if (timer_tick_short(particle + 10) && data[0x1C] == 0) {
        data[0x1C] = 1;
        *(s16 *)(particle + 10) = 250;
    } else if (timer_tick_short(particle + 10) && data[0x1C] == 1) {
        data[0x1C] = 2;
        *(s16 *)(particle + 10) = 125;
        *(f32 *)(data + 0x10) = 0.008f;
    } else if (timer_tick_short(particle + 10) && data[0x1C] == 2) {
        particle_free(particle);
    }
}
/* localdecomp:end func_L01_004760C8 */

LINKER_REMNANT("asm/levels", func_L01_00476408);

/* localdecomp:start func_L01_00476440 */
/* Steps an index by delta through a list of *count entries, wrapping around when wrap is set and
   otherwise clamping to the ends; returns the new index. */
s32 step_index(const s32 *count, s32 index, s32 delta, s32 wrap) {
    if (wrap != 0) {
        index = (index + delta + *count) % *count;
    } else {
        index += delta;
        if (delta < 0) {
            if (index < 0) index = 0;
        } else if (index > *count - 1) {
            index = *count - 1;
        }
    }
    return index;
}
/* localdecomp:end func_L01_00476440 */

/* localdecomp:start func_L01_00476498 */
#include "vu0.h"
typedef struct { s32 count; s32 pad[3]; V_004734A8 nodes[1]; } SplinePath;
/* Moves a point along a spline by a signed distance, updating the segment index and the offset
   within it and writing the point. Returns 1 when it stops at the end of a non-looping spline or
   crosses the start of a looping one. */
s32 spline_advance(u8 *spline, s128_00470258 *out, s32 *segment, f32 *offset, s32 wrap, f32 distance) {
    extern void vec_set_length(void *, void *, f32);
    s32 direction = 1;
    s32 passed_end = 0;
    s32 node;
    s32 count;
    f32 old_offset;
    s32 leaves_segment;
    s32 next_node;
    V_004734A8 delta;
    if (distance < 0.0f) {
        distance = -distance;
        direction = -1;
    }
    node = *segment;
    while (distance != 0.0f) {
        if (node == *(s32 *)spline - 1 && !wrap) break;
        leaves_segment = direction == 1 ? ((SplinePath *)spline)->nodes[node].w < *offset + distance : *offset < distance;
        old_offset = *offset;
        node += direction;
        if (leaves_segment) {
            if (node >= *(s32 *)spline || node < 0) node = (node + *(s32 *)spline) % *(s32 *)spline;
            if (direction == 1) {
                distance -= ((SplinePath *)spline)->nodes[*segment].w - old_offset;
                *offset = 0.0f;
                if (distance < *offset) distance = *offset;
            } else {
                distance -= old_offset;
                *offset = ((SplinePath *)spline)->nodes[node].w;
            }
            if ((direction == 1 && *segment == *(s32 *)spline - 1) || (direction == -1 && *segment == 0)) passed_end = 1;
            *segment = node;
        } else {
            *offset = direction == 1 ? old_offset + distance : old_offset - distance;
            distance = 0.0f;
        }
        node = *segment;
    }
    *out = *(s128_00470258 *)(spline + node * 16 + 0x10);
    if (*segment == *(s32 *)spline - 1 && !wrap) {
        if (direction == -1) {
            *segment = 0;
            *out = *(s128_00470258 *)(spline + 0x10);
            *offset = 0.0f;
        }
        return 1;
    }
    count = *(s32 *)spline;
    next_node = *segment + 1;
    if (next_node >= count) next_node %= count;
    vec_sub_ab(&delta, spline + next_node * 16 + 0x10, spline + *segment * 16 + 0x10);
    vec_set_length(&delta, &delta, *offset);
    vec_add_ab(out, out, &delta);
    return passed_end;
}
/* localdecomp:end func_L01_00476498 */

/* localdecomp:start func_L01_004766E0 */
typedef int u128_t __attribute__((mode(TI)));
typedef union {
    u128_t q;
    f32 f[4];
} Vec4;

extern void vec_distance_xy(Vec4 *a0, Vec4 *a1);
extern void vec_distance(Vec4 *a0, Vec4 *a1);

/* Returns the distance between two points: across x and y only when their heights differ by less
   than r (and r is positive), otherwise in 3D. */
void vec_distance_flat_within_height(Vec4 *first, Vec4 *second, f32 height) {
    Vec4 a;
    Vec4 b;
    Vec4 *pa = &a;
    Vec4 *pb = &b;
    a.q = first->q;
    b.q = second->q;
    if (0.0f < height && __builtin_fabsf(pa->f[2] - pb->f[2]) < height) {
        vec_distance_xy(pa, pb);
    } else {
        vec_distance(pa, pb);
    }
}
/* localdecomp:end func_L01_004766E0 */

/* localdecomp:start func_L01_00476750 */
#include "vu0.h"
/* Writes to out the point of the segment a-b closest to a point, seen from above (z is 0), and
   returns the distance from the point to it across x and y. */
f32 segment_l01_closest_point_xy(Vec4 *closest, Vec4 *point, Vec4 *end_a, Vec4 *end_b) {
    extern void set_vector_length_xy(Vec4 *, Vec4 *, f32);
    extern f32 vec3_dot(Vec4 *, Vec4 *);
    extern void vec_distance_xy(Vec4 *, Vec4 *);
    Vec4 delta, normal, origin;
    Vec4 *normal_ptr = &normal;
    f32 line_offset, side_distance;
    s32 i;
    vec_sub_ba(&delta, end_a, end_b);
    origin.q = end_a->q;
    normal.f[1] = delta.f[0];
    normal.f[2] = 0;
    normal.f[0] = -delta.f[1];
    origin.f[2] = 0;
    set_vector_length_xy(normal_ptr, normal_ptr, 1.0f);
    line_offset = -vec3_dot(normal_ptr, &origin);
    side_distance = line_offset + (normal.f[0] * point->f[0] + normal.f[1] * point->f[1]);
    closest->f[0] = point->f[0] - side_distance * normal.f[0];
    closest->f[1] = point->f[1] - side_distance * normal.f[1];
    closest->f[2] = 0;
    {
    f32 *ap, *op, *bp;
    i=0; bp=end_b->f; op=closest->f; ap=end_a->f;
    do {
        if (*ap+0.001f < *op && *bp+0.001f < *op) break;
        if (*op < *ap-0.001f && *op < *bp-0.001f) break;
        i++; bp++; op++; ap++;
    } while(i<2);
    }
    if(i<2) {
        f32 dist = ((f32 (*)(Vec4 *, Vec4 *))vec_distance_xy)(closest,end_a);
        if(dist < ((f32 (*)(Vec4 *, Vec4 *))vec_distance_xy)(closest,end_b)) closest->q=end_a->q;
        else closest->q=end_b->q;
        closest->f[2]=0;
    }
    return ((f32 (*)(Vec4 *, Vec4 *))vec_distance_xy)(point,closest);
}
/* localdecomp:end func_L01_00476750 */

/* localdecomp:start func_L01_00476920 */
#include "vu0.h"
/* Writes to out the point of the segment a-b closest to a point and returns the distance to it.
   When height is positive and both ends are within that height of the point, the closest point
   is found from above and its z interpolated. */
f32 segment_l01_closest_point(Vec4 *closest, Vec4 *point, Vec4 *end_a, Vec4 *end_b, f32 height) {
    extern void vec_distance_flat_within_height_00476920(Vec4 *, Vec4 *, f32);
    extern f32 segment_l01_closest_point_xy_00476920(Vec4 *, Vec4 *, Vec4 *, Vec4 *);
    extern void vec_set_length(void *, void *, f32);
    extern void vec_scale(void *, void *, f32);
    extern void math_lerp_vec4(Vec4 *, Vec4 *, Vec4 *, f32);
    extern f32 vec3_dot(Vec4 *, Vec4 *);
    extern void vec_distance_xy(Vec4 *, Vec4 *);
    extern f32 vec_distance_00476920(Vec4 *, Vec4 *);
    Vec4 direction, start, normal, first, second;
    f32 result, length, projection, distance;
    f32 *op, *ap, *bp;
    s32 i;
    if (height > 0.0f && fabs_asm(point->f[2] - end_a->f[2]) < height &&
        fabs_asm(point->f[2] - end_b->f[2]) < height) {
        f32 along;
        result = segment_l01_closest_point_xy_00476920(closest, point, end_a, end_b);
        along = ((f32 (*)(Vec4 *, Vec4 *))vec_distance_xy)(end_a, closest);
        length = ((f32 (*)(Vec4 *, Vec4 *))vec_distance_xy)(end_a, end_b);
        direction.q = end_a->q;
        start.q = end_b->q;
        math_lerp_vec4(closest, &direction, &start, along / length);
        return result;
    }
    vec_sub_ba(&direction, end_b, end_a);
    start.q = end_a->q;
    vec_set_length(&direction, &direction, 1.0f);
    normal.q = direction.q;
    projection = -vec3_dot(point, &direction);
    distance = vec3_dot(&start, &normal);
    vec_scale(closest, &direction, -(projection + distance) / vec3_dot(&direction, &normal));
    vec_add_ab(closest, closest, &start);
    i = 0; bp = end_b->f; ap = end_a->f; op = closest->f;
    do {
        if (*op > *ap && *op > *bp) break;
        if (*op < *ap && *op < *bp) break;
        i++; bp++; ap++; op++;
    } while (i < 3);
    if (i < 3) {
        f32 near = vec_distance_00476920(closest, end_a);
        if (near < vec_distance_00476920(closest, end_b)) closest->q = end_a->q;
        else closest->q = end_b->q;
    }
    first.q = point->q;
    second.q = closest->q;
    return ((f32 (*)(Vec4 *, Vec4 *, f32))vec_distance_flat_within_height_00476920)(&first, &second, 0.0f);
}
/* localdecomp:end func_L01_00476920 */

/* localdecomp:start func_L01_00476B98 */
#include "vu0.h"
typedef int Q_00476B98 __attribute__((mode(TI)));
typedef union { Q_00476B98 q; f32 f[4]; s32 count; } SplineVec;

extern s32 step_index(const s32 *count, s32 index, s32 delta, s32 wrap);
extern s32 spline_advance_00476B98(SplineVec *path, SplineVec *out, s32 *idx, f32 *t, f32 step, s32 wrap);
extern f32 vec_distance_flat_within_height_00476B98(SplineVec *a, SplineVec *b, f32 r);
extern f32 segment_l01_closest_point_00476B98(SplineVec *out, SplineVec *pos, SplineVec *a, SplineVec *b, f32 r);

/* Finds the nearest point on a spline to a position: samples it every step, then checks the
   neighboring segments. Writes the point, segment index and offset; returns 0 when nothing is
   within range plus step. */
s32 spline_nearest(SplineVec *spline, SplineVec *position, SplineVec *out, s32 *out_segment, f32 *out_offset, s32 wrap, f32 range, f32 step, f32 height) {
    SplineVec sample;
    SplineVec probe;
    SplineVec a;
    SplineVec b;
    s32 segment;
    f32 offset;
    s32 first_segment;
    s32 last_segment;
    s32 best_segment;
    f32 best_offset;
    f32 best_distance;
    f32 distance;
    s32 done;

    sample.q = spline[1].q;
    probe.q = position->q;
    segment = 0;
    offset = 0.0f;
    best_segment = 0;
    best_offset = 0.0f;
    best_distance = vec_distance_flat_within_height_00476B98(&sample, &probe, height);
    if (spline->count == 0) {
        qzero(out);
        return 0;
    }
    do {
        done = spline_advance_00476B98(spline, &sample, &segment, &offset, step, wrap);
        probe.q = position->q;
        distance = vec_distance_flat_within_height_00476B98(&sample, &probe, height);
        if (distance < best_distance) {
            best_segment = segment;
            best_distance = distance;
            best_offset = offset;
        }
    } while (!done);
    if (step + range < best_distance) {
        return 0;
    }
    first_segment = best_segment;
    offset = best_offset;
    spline_advance_00476B98(spline, &sample, &first_segment, &offset, -step, wrap);
    best_distance = 1e9f;
    offset = best_offset;
    last_segment = best_segment;
    spline_advance_00476B98(spline, &sample, &last_segment, &offset, step, wrap);
    last_segment = step_index(&spline->count, last_segment, 1, wrap);
    segment = first_segment;
    while (1) {
        probe.q = spline[segment + 1].q;
        a.q = position->q;
        distance = vec_distance_flat_within_height_00476B98(&probe, &a, height);
        if (distance < best_distance) {
            best_segment = segment;
            best_distance = distance;
        }
        if (segment == last_segment) break;
        segment = (segment + 1) % spline->count;
    }
    best_distance = 1e9f;
    if (best_segment > 0 || wrap) {
        s32 prev = (best_segment - 1 + spline->count) % spline->count;
        f32 e = segment_l01_closest_point_00476B98(out, position, &spline[prev + 1], &spline[best_segment + 1], height);
        *out_segment = prev;
        probe.q = spline[prev + 1].q;
        a.q = out->q;
        *out_offset = vec_distance_flat_within_height_00476B98(&probe, &a, 0.0f);
        best_distance = e;
    }
    if (best_segment < spline->count - 1 || wrap) {
        s32 next = (best_segment + 1) % spline->count;
        distance = segment_l01_closest_point_00476B98(&probe, position, &spline[best_segment + 1], &spline[next + 1], height);
        if (distance < best_distance) {
            out->q = probe.q;
            *out_segment = best_segment;
            a.q = spline[best_segment + 1].q;
            b.q = out->q;
            *out_offset = vec_distance_flat_within_height_00476B98(&a, &b, 0.0f);
        }
    }
    return 1;
}
/* localdecomp:end func_L01_00476B98 */

/* localdecomp:start func_L01_00476F10 */
#include "vu0.h"
extern int map_path_table[];
/* Keeps a point at least radius away from the walls made by a level spline, seen from above, and
   writes the pushed point to out. Segments with a zero length word are ignored. Returns 1 if it
   moved. */
s32 spline_wall_push_xy(s32 spline_index, vu0_v4 *position, vu0_v4 *out, f32 radius) {
    extern void vec_set_length(void *, void *, f32);
    extern void vec3_cross(void *, void *, void *);
    extern f32 vec_length(void *);
    extern f32 vec3_dot_00476F10(void *, void *);
    vu0_v4 from_start, temp, pos, segment_dir, unit_dir, cross, closest;
    s32 moved=0;
    s32 i;
    u8 *node;
    f32 segment_length, along;
    *(vu0_q *)&pos=*(vu0_q *)position;
    for(i=0;i<*(s32 *)map_path_table[spline_index]-1;i++) {
        node=(u8 *)map_path_table[spline_index]+(i<<4);
        if(*(f32 *)(node+0x1C)!=0.0f) {
            vec_sub_ab(&from_start,&pos,node+0x10);
            from_start.z=0.0f;
            vec_sub_ab(&segment_dir,node+0x20,node+0x10);
            segment_dir.z=0.0f;
            vec_set_length(&unit_dir,&segment_dir,1.0f);
            vec3_cross(&cross,&from_start,&unit_dir);
            if(!(radius<fabs_asm(cross.z))) {
                segment_length=vec_length(&segment_dir);
                along=vec3_dot_00476F10(&from_start,&unit_dir);
                if(along>segment_length || along<0.0f) {
                    if(vec_length(&from_start)<radius) {
                        vec_set_length(&temp,&from_start,radius);
                        moved=1;
                        vec_add_ab(&pos,&temp,(u8 *)map_path_table[spline_index]+((i<<4)+0x10));
                        pos.z=position->z;
                    }
                } else {
                    vec_set_length(&closest,&unit_dir,along);
                    moved=1;
                    vec_sub_ab(&temp,&from_start,&closest);
                    vec_set_length(&temp,&temp,radius);
                    vec_add_ba(&temp,&temp,&closest);
                    vec_add_ba(&pos,&temp,(u8 *)map_path_table[spline_index]+((i<<4)+0x10));
                    pos.z=position->z;
                }
            }
        }
    }
    if(moved) *(vu0_q *)out=*(vu0_q *)&pos;
    return moved;
}
/* localdecomp:end func_L01_00476F10 */

/* localdecomp:start func_L01_00477190 */
#include "vu0.h"
typedef int Q_00477190 __attribute__((mode(TI)));
typedef struct { f32 x,y,z,w; } __attribute__((aligned(16))) V_00477190;
extern int map_path_table[];
extern V_00477190 hero_gravity_down;
/* Like spline_wall_push_xy but measured in the plane at right angles to the hero's down vector,
   so it works on tilted ground; keeps the point's height. Returns 1 if it moved. */
s32 spline_wall_push(s32 spline_index, Q_00477190 *position, Q_00477190 *output, f32 radius) {
    extern f32 vec3_dot_00477190(void *,void *);
    extern void vec_set_length(void *,void *,f32);
    extern void vec3_cross(void *,void *,void *);
    extern f32 vec_length(void *);
    V_00477190 delta, correction, pushed, segment_dir, unit_dir, cross, temp;
    u8 *spline=(u8 *)map_path_table[spline_index];
    s32 moved=0, i, next;
    f32 height, length, along;
    *(Q_00477190 *)&pushed=*position;
    height=vec3_dot_00477190(&pushed,&hero_gravity_down);
    for(i=0;i<*(s32 *)spline-1;i=next) {
        u8 *p=spline+(i<<4);
        next=i+1;
        if (*(f32 *)(p+0x1c)==0.0f && *(f32 *)(spline+(next<<4)+0x1c)==0.0f) continue;
        vec_sub_ab(&delta, &pushed, (V_00477190 *)(p+16));
        vec_sub_ba(&segment_dir, (V_00477190 *)(p+32), (V_00477190 *)(p+16));
        length=vec3_dot_00477190(&delta,&hero_gravity_down);
        vec_set_length(&temp,&hero_gravity_down,length);
        vec_sub_ba(&delta, &delta, &temp);
        vec_set_length(&temp,&hero_gravity_down,vec3_dot_00477190(&segment_dir,&hero_gravity_down));
        vec_sub_ab(&segment_dir, &segment_dir, &temp);
        vec_set_length(&unit_dir,&segment_dir,1.0f);
        vec3_cross(&cross,&delta,&unit_dir);
        if(radius<__builtin_fabsf(vec3_dot_00477190(&cross,&hero_gravity_down))) continue;
        length=vec_length(&segment_dir);
        along=vec3_dot_00477190(&delta,&unit_dir);
        if(length<along || along<0.0f) {
            if(vec_length(&delta)<radius) {
                vec_set_length(&correction,&delta,radius);
                moved=1;
            } else continue;
        } else {
            moved=1;
            vec_set_length(&temp,&unit_dir,along);
            vec_sub_ab(&correction, &delta, &temp);
            vec_set_length(&correction,&correction,radius);
            vec_add_ba(&correction, &correction, &temp);
        }
        vec_add_ba(&pushed, &correction, (V_00477190 *)(p+16));
    }
    if(moved) {
        length=height-vec3_dot_00477190(&pushed,&hero_gravity_down);
        vec_set_length(&segment_dir,&hero_gravity_down,length);
        vec_add_ab((V_00477190 *)output, &pushed, &segment_dir);
    }
    return moved;
}
/* localdecomp:end func_L01_00477190 */

/* localdecomp:start func_L01_00477488 */
#include "vu0.h"
extern int map_path_table[];
/* Returns 1 if the line from start to end crosses any segment of a level spline, seen from
   above. Segments whose ends both have a zero length word are skipped. */
s32 spline_line_crosses_xy(s32 spline_index, Vec4 *start, Vec4 *end) {
    extern f32 vec_length(void *);
    extern void vec_set_length(void *, void *, f32);
    extern void vec_rotate_by_matrix(void *, void *, void *);
    Vec4 basis[3];
    Vec4 previous;
    Vec4 current;
    s32 i;
    f32 cross_at;
    f32 one = 1.0f;
    vec_sub_ab(&(basis[0]), end, start);
    basis[0].f[2] = 0;
    vec_set_length(&basis[0], &basis[0], one / vec_length(&basis[0]));
    qzero(&basis[1]);
    qzero(&basis[2]);
    basis[1].f[0] = basis[0].f[1];
    basis[1].f[1] = -basis[0].f[0];
    basis[2].f[2] = one;
    vec_sub_ba(&(previous), (Vec4 *)(map_path_table[spline_index] + 16), start);
    vec_rotate_by_matrix(&previous, &previous, basis);
    for (i = 1; i < *(s32 *)map_path_table[spline_index]; i++) {
        vec_sub_ba(&(current), (Vec4 *)(map_path_table[spline_index] + i * 16 + 16), start);
        vec_rotate_by_matrix(&current, &current, basis);
        if (previous.f[3] == 0.0f && current.f[3] == 0.0f) {
            previous.q = current.q;
            continue;
        }
        if (current.f[1] * previous.f[1] < 0.0f) {
            cross_at = ((previous.f[0] - current.f[0]) / (previous.f[1] - current.f[1])) * -current.f[1] + current.f[0];
            if (cross_at > 0.0f && cross_at < one) return 1;
        }
        previous.q = current.q;
    }
    return 0;
}
/* localdecomp:end func_L01_00477488 */

/* localdecomp:start func_L01_00477668 */
#include "vu0.h"
extern int map_path_table[];
/* Like spline_line_crosses_xy, but finds the crossing nearest to start and writes it to out (end
   when there is none). Returns 1 if there was one. */
s32 spline_line_first_hit_xy(s32 spline_index, Vec4 *start, Vec4 *end, Vec4 *out) {
    extern f32 vec_length(void *);
    extern void vec_set_length(void *, void *, f32);
    extern void vec_rotate_by_matrix(void *, void *, void *);
    extern void vec3_lerp(void *, void *, void *, f32);
    Vec4 basis[3];
    Vec4 previous;
    Vec4 current;
    s32 i;
    s32 hit = 0;
    f32 cross_at;
    f32 one = 1.0f;
    f32 nearest_at;
    vec_sub_ab(&(basis[0]), end, start);
    basis[0].f[2] = 0;
    vec_set_length(&basis[0], &basis[0], one / vec_length(&basis[0]));
    qzero(&basis[1]);
    qzero(&basis[2]);
    basis[1].f[0] = basis[0].f[1];
    basis[1].f[1] = -basis[0].f[0];
    basis[2].f[2] = one;
    vec_sub_ba(&(previous), (Vec4 *)(map_path_table[spline_index] + 16), start);
    vec_rotate_by_matrix(&previous, &previous, basis);
    nearest_at = one;
    for (i = 1; i < *(s32 *)map_path_table[spline_index]; i++) {
        vec_sub_ba(&(current), (Vec4 *)(map_path_table[spline_index] + i * 16 + 16), start);
        vec_rotate_by_matrix(&current, &current, basis);
        if (previous.f[3] == 0.0f && current.f[3] == 0.0f) {
            previous.q = current.q;
            continue;
        }
        if (current.f[1] * previous.f[1] < 0.0f) {
            cross_at = ((previous.f[0] - current.f[0]) / (previous.f[1] - current.f[1])) * -current.f[1] + current.f[0];
            if (cross_at > 0.0f && cross_at < nearest_at) {
                nearest_at = cross_at;
                hit = 1;
            }
        }
        previous.q = current.q;
    }
    vec3_lerp(out, start, end, nearest_at);
    return hit;
}
/* localdecomp:end func_L01_00477668 */

/* localdecomp:start func_L01_00477890 */
#include "vu0.h"
typedef struct { s32 n; s32 pad[3]; vu0_v4 p[1]; } P_477890;
extern void vec_set_length(void *dst, void *src, f32 s);
/* Finds the point a distance along a spline whose points are evenly spaced: writes the segment
   index, the offset within it and the point, clamped to the first and last points. */
void spline_point_evenly_spaced(P_477890 *spline, s32 *out_segment, f32 *out_offset, vu0_v4 *out_point, f32 distance, f32 spacing) {
    vu0_v4 r, s;
    s32 n;
    *out_segment = (s32)(distance / spacing);
    n = spline->n - 1;
    if (!(*out_segment < n)) {
        *out_segment = n;
    } else {
        if (*out_segment >= 0) goto body;
        *out_segment = 0;
    }
    *out_offset = 0.0f;
    *out_point = *(vu0_v4 *)((u8 *)spline->p + (*out_segment << 4));
    return;
body:
    *out_offset = distance - (f32)*out_segment * spacing;
    vec_sub_ba(&s, &spline->p[*out_segment + 1], &spline->p[*out_segment]);
    *out_point = r = s;
    vec_set_length(out_point, out_point, *out_offset);
    vec_add_ab(&s, out_point, &spline->p[*out_segment]);
    *out_point = r = s;
}
/* localdecomp:end func_L01_00477890 */

LINKER_REMNANT("asm/levels", func_L01_00477990);

/* localdecomp:start func_L01_00477998 */
#include "vu0.h"
/* Samples a spline at a fractional point index, writing the position and, unless flag 1 is set,
   the pitch and yaw of its direction and the interpolated fourth component. Flag 2 extrapolates
   the last segment at the wrap. */
void spline_sample(s32 *spline, s32 wrap, Vec4 *out, Vec4 *angles, s32 flags, f32 spline_position) {
    extern void vec3_lerp(void *, void *, void *, f32);
    extern f32 vec_length_xy(void *);
    extern f32 fast_atan2(f32, f32);
    Vec4 from, to, after, tangent, incoming, outgoing, extra, tmp;
    s32 at_end = 0;
    s32 index = (s32)spline_position;
    s32 i;
    s32 j, k;
    f32 t;
    if (!wrap && index >= spline[0] - 2) {
        index = spline[0] - 2;
        at_end = 1;
    }
    t = spline_position - (f32)index;
    if (at_end && t > 1.0f) t = 1.0f;
    i = index;
    j = i + 1;
    k = i + 2;
    if (k >= spline[0]) {
        i %= spline[0];
        j %= spline[0];
        k %= spline[0];
    }
    from.q = ((Vec4 *)(spline + 4))[i].q;
    to.q = ((Vec4 *)(spline + 4))[j].q;
    vec3_lerp(out, &from, &to, t);
    if (flags & 1) return;
    if (at_end) {
        vec_sub_ab(&tangent, &to, &from);
    } else {
        if ((flags & 2) && k < j) {
            vec_sub_ba(&tmp, &to, &from);
            after.q = tmp.q;
            extra.q = after.q;
            {
                vu0_q qa, qb, qr;
                __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(after));
                __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(to));
                __asm__("vadd.xyz %0, %1, %2" : "=j"(qr) : "j"(qa), "j"(qb));
                __asm__("sqc2 %1, %0" : "=m"(after) : "j"(qr));
                *(vu0_q *)&extra = qr;
            }
        } else after.q = ((Vec4 *)(spline + 4))[k].q;
        vec_sub_ba(&incoming, &to, &from);
        vec_sub_ab(&outgoing, &after, &to);
        vec3_lerp(&tangent, &incoming, &outgoing, t);
    }
    angles->f[1] = -fast_atan2(vec_length_xy(&tangent), tangent.f[2]);
    angles->f[2] = fast_atan2(tangent.f[0], tangent.f[1]);
    angles->f[3] = from.f[3] * (1.0f - t) + to.f[3] * t;
}
/* localdecomp:end func_L01_00477998 */

/* localdecomp:start func_L01_00477BC0 */
extern int map_path_table[];


/* Stores in each spline point's w the distance to the next point, once per spline unless forced.
   An index of -1 does nothing. */
void spline_measure_segments(s32 spline_index, s32 force) {
    SplineMeasureHeader *spline;
    s32 next;
    s32 node_offset;
    s32 i;

    if (spline_index != -1) {
        spline = (SplineMeasureHeader *)map_path_table[spline_index];
        if (spline->done == 0 || force != 0) {
            for (i = 0; i < spline->n - 1; i = next) {
                next = i + 1;
                node_offset = i * 16;
                *(f32 *)((u8 *)spline + node_offset + 0x1C) = ((f32 (*)(void *, void *))vec_distance)((u8 *)spline + (node_offset + 16), (u8 *)spline + ((next % spline->n) * 16 + 16));
            }
            spline->done = 1;
        }
    }
}
/* localdecomp:end func_L01_00477BC0 */

/* localdecomp:start func_L01_00477C80 */
extern int map_path_table[];

/* Searches two splines for a segment they share, in either direction (both ends within 0.5
   across x and y). Writes the two segment indices and returns 1 when found. */
int spline_find_shared_segment(int first_spline, int second_spline, int *first_segment, int *second_segment) {
    extern void vec_distance_xy(Vec4 *a0, Vec4 *a1);
    char *spline_a = (char *)map_path_table[first_spline];
    char *spline_b = (char *)map_path_table[second_spline];
    int j, i, previousA, previousB;
    char *nextA, *nextB, *priorA, *priorB;
    for (i = 0; i < *(int *)spline_a - 1; ++i) {
        for (j = 0; j < *(int *)spline_b - 1; ++j) {
            if (((f32 (*)(const void *, const void *))vec_distance_xy)(spline_a + ((i << 4) + 0x10), spline_b + ((j << 4) + 0x10)) < 0.5f) {
                if (i == 0) previousA = *(int *)spline_a - 2;
                else previousA = i - 1;
                if (j == 0) previousB = *(int *)spline_b - 2;
                else previousB = j - 1;
                nextA = spline_a + (((i + 1) << 4) + 0x10);
                nextB = spline_b + (((j + 1) << 4) + 0x10);
                if (((f32 (*)(const void *, const void *))vec_distance_xy)(nextA, nextB) < 0.5f) {
                    *first_segment = i; *second_segment = j; return 1;
                }
                priorA = spline_a + ((previousA << 4) + 0x10);
                if (((f32 (*)(const void *, const void *))vec_distance_xy)(priorA, nextB) < 0.5f) {
                    *first_segment = previousA; *second_segment = j; return 1;
                }
                priorB = spline_b + ((previousB << 4) + 0x10);
                if (((f32 (*)(const void *, const void *))vec_distance_xy)(nextA, priorB) < 0.5f) {
                    *first_segment = i; *second_segment = previousB; return 1;
                }
                if (((f32 (*)(const void *, const void *))vec_distance_xy)(priorA, priorB) < 0.5f) {
                    *first_segment = previousA; *second_segment = previousB; return 1;
                }
            }
        }
    }
    return 0;
}
/* localdecomp:end func_L01_00477C80 */

/* localdecomp:start func_L01_00477ED0 */
extern int map_path_table[];
extern float spline_length_from(f32 *s, s32 dir, f32 x, f32 pos, f32 limit);

/* Returns `spline_length_from`'s length for level spline a0, or -1 when there is no such spline. */
float func_L01_00477ED0(int spline_index, s32 dir, f32 lead_length, f32 spline_position, f32 limit)
{
    if (spline_index != -1) {
        int spline = map_path_table[spline_index];
        if (spline != 0) {
            return spline_length_from((f32 *)spline, dir, lead_length, spline_position, limit);
        }
    }
    return -1.0f;
}
/* localdecomp:end func_L01_00477ED0 */

/* localdecomp:start func_L01_00477F20 */
/* Returns the length of a spline from a fractional point position to its end (dir above 0) or
   back to its start, capped at limit. A negative position counts as part of a lead-in segment of
   length x before the first point. */
float spline_length_from(f32 *spline, s32 dir, f32 lead_length, f32 spline_position, f32 limit)
{
    f32 length = 0.0f;
    f32 fraction;
    s32 i;

    if (dir > 0) {
        if (spline_position < 0.0f) {
            if (0.0f < lead_length) {
                fraction = -spline_position;
                length += lead_length * fraction;
                if (limit <= length) {
                    return limit;
                }
            }
            i = (s32)spline_position;
        } else {
            i = (s32)spline_position;
            if (0.0f < *(f32 *)((u8 *)spline + (i << 4) + 0x1C)) {
                fraction = spline_position - (f32)i;
                if (1.0f <= fraction) {
                    fraction -= 1.0f;
                    i++;
                }
                fraction = 1.0f - fraction;
                length += *(f32 *)((u8 *)spline + (i << 4) + 0x1C) * fraction;
                if (limit <= length) {
                    return limit;
                }
            }
        }
        while (++i < *(s32 *)spline) {
            if (0.0f < spline[i * 4 + 7]) {
                length += spline[i * 4 + 7];
                if (limit <= length) {
                    return limit;
                }
            }
        }
    } else if (spline_position < 0.0f) {
        if (0.0f < lead_length) {
            fraction = -spline_position;
            length += lead_length * (1.0f - fraction);
            if (limit <= length) {
                return limit;
            }
        }
    } else {
        i = (s32)spline_position;
        if (0.0f < *(f32 *)((u8 *)spline + (i << 4) + 0x1C)) {
            fraction = spline_position - (f32)i;
            if (1.0f <= fraction) {
                fraction -= 1.0f;
                i++;
            }
            length += *(f32 *)((u8 *)spline + (i << 4) + 0x1C) * fraction;
            if (limit <= length) {
                return limit;
            }
        }
        while (--i >= 0) {
            if (0.0f < spline[i * 4 + 7]) {
                length += spline[i * 4 + 7];
                if (limit <= length) {
                    return limit;
                }
            }
        }
        if (0.0f < lead_length) {
            length += lead_length;
            if (limit <= length) {
                return limit;
            }
        }
    }
    return length;
}
/* localdecomp:end func_L01_00477F20 */

LINKER_REMNANT("asm/levels", func_L01_004781A0);

/* localdecomp:start func_L01_004781D0 */
extern u8 pause_menu_idle_timed_out;
__asm__(".extern D_L01_001D672E, 16");
extern s32 D_001D5528_sda;
__asm__(".extern D_001D5528_sda, 4");
extern s32 D_001D5528;
__asm__(".extern D_001D5528, 16");
extern s32 display_is_50hz[];

/* While `pause_menu_idle_timed_out` is 0, counts calls in D_001D5528 and every 50th one, if `display_is_50hz` is
   nonzero, adds 10 more to the count. */
void play_time_tick(void) {
    s32 previous;
    s32 count;

    if (pause_menu_idle_timed_out == 0) {
        previous = D_001D5528_sda;
        count = previous + 1;
        D_001D5528_sda = count;
        if (count % 50 == 0) {
            if (display_is_50hz[0] != 0) {
                D_001D5528 = previous + 11;
            }
        }
    }
}
/* localdecomp:end func_L01_004781D0 */
