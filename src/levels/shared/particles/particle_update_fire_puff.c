#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001d673c.h"
#include "names/levels/single/d_l01_001dfb40.h"
#include "names/levels/single/d_l01_001e29c0.h"
#include "names/levels/single/d_l01_001eaa00.h"
#include "names/variants/levels/shared/particles/particle_update_fire_puff.h"
#include "vu0.h"

/* localdecomp:start func_L01_00465878 */
extern s32 level_custom_gravity;
extern u32 frame_counter;
typedef struct {
    vu0_v4 velocity;
    s32 rgba_start, rgba_end;
    s16 life_start, sheds;
    f32 size_start;
} FirePuffVars;
/* Updates a type-0x0F fire or smoke puff: ages it, shrinks its size and lerps its color by the
   life left, then moves it under gravity. With shedding on it throws a child puff on odd frames,
   otherwise it keeps 0.96 of its velocity. */
void particle_update_fire_puff(u8 *particle) {
    extern s32 timer_tick_short(u8 *);
    extern void particle_free(u8 *);
    extern s32 func_L01_00447470_00465878(s32, s32, f32);
    extern void gravity_direction(void *, void *, s32);
    extern void vec_scale(void *, void *, f32);
    extern void vec_copy_unless_flag(void *, void *);
    extern f32 rand_range(f32, f32);
    extern f32 vec_length(void *);
    extern void vec_set_length(void *, void *, f32);
    extern s32 rand_int(s32,s32);
    extern void particle_spawn_fire_puff(void *,void *,s32,s32,s32,s32,s32,s32,s32,f32);
    FirePuffVars *vars = (FirePuffVars *)(particle+0x20);
    vu0_v4 *position;
    struct { vu0_v4 copy,gravity,jitter,random; } v;
    f32 length;
    if (timer_tick_short(particle+0xA)) {
        particle_free(particle);
        return;
    }
    position=(vu0_v4 *)(particle+0x10);
    *(f32 *)(particle+0xC)=(f32)*(s16 *)(particle+0xA)*vars->size_start/(f32)vars->life_start;
    *(s32 *)(particle+4)=func_L01_00447470_00465878(vars->rgba_end,vars->rgba_start,(f32)*(s16 *)(particle+0xA)/(f32)vars->life_start);
    vec_add_ab(position,position,&vars->velocity);
    if (level_custom_gravity) {
        gravity_direction(position,&v.gravity,0);
        vec_scale(&v.gravity,&v.gravity,vars->velocity.w);
        vec_add_ab(&vars->velocity,&vars->velocity,&v.gravity);
    } else {
        vars->velocity.z -= vars->velocity.w;
    }
    v.copy=*(vu0_v4 *)(particle+0x10);
    /* A nonzero position w makes the particle follow the moving platform, starting from its
       second frame. */
    if (*(f32 *)(particle+0x1C) != 0.0f) {
        if (*(f32 *)(particle+0x1C) == 2.0f) vec_copy_unless_flag(position,position);
        *(f32 *)(particle+0x1C)=2.0f;
    }
    if (vars->sheds && (frame_counter & 1)) {
        *(vu0_q *)&v.random=0;
        v.random.x=rand_range(-1.0f,1.0f);
        v.random.y=rand_range(-1.0f,1.0f);
        v.random.z=rand_range(-1.0f,1.0f);
        v.jitter=v.random;
        length=vec_length(vars);
        vec_set_length(&v.jitter,&v.jitter,length*rand_range(0.15f,0.25f));
        vec_add_ab(&v.jitter,&v.jitter,&vars->velocity);
        vec_scale(&v.jitter,&v.jitter,rand_range(0.75f,0.95f));
        particle_spawn_fire_puff(position,&v.jitter,*(s32 *)(particle+4),vars->rgba_end,(rand_int(15,30)*5+2)/6,0,particle[2],particle[3],(s32)*(f32 *)(particle+0x1C),*(f32 *)(particle+0xC));
    } else {
        vec_scale(vars,vars,0.96f);
    }
}
/* localdecomp:end func_L01_00465878 */

/* localdecomp:start func_L01_00465B30 */
typedef int s128 __attribute__((mode(TI)));

typedef struct {
    s128 velocity;
    s32 rgba_start;
    s32 rgba_end;
    s16 life_start;
    s16 kind;
    f32 size_start;
} FallingDropVars;

extern f32 frame_load_ratio_l01;
extern u8 *particle_falling_drop_textures[];
extern s32 rand_below(s32);
extern u8 *particle_alloc(s32);
extern u8 func_0013D3E0(void);

/* Spawns a type-0x10 falling drop at a position with a velocity, start and end colors, size and
   life; kind picks its gravity and texture. Returns it, or 0 if life is 0, the pool is full, or
   it is randomly skipped because the pool is nearly full (probably what `frame_load_ratio_l01`
   measures). */
u8 *particle_spawn_falling_drop(s128 *position, s128 *velocity, s32 rgba, s32 rgba_end, f32 size, s32 life, s32 kind) {
    u8 *particle;
    FallingDropVars *vars;
    u8 *texture_entry;

    if (life == 0) {
        return 0;
    }
    {
        if (0.9f < frame_load_ratio_l01) {
            if (rand_below(3) == 0) {
                return 0;
            }
        }
        if (0.95f < frame_load_ratio_l01) {
            if (rand_below(2) == 0) {
                return 0;
            }
        }
        if (1.0f < frame_load_ratio_l01) {
            if (rand_below(1) == 0) {
                return 0;
            }
        }
    }
    particle = particle_alloc(16);
    if (particle != 0) {
        *(s128 *)(particle + 16) = *position;
        *(s32 *)(particle + 4) = rgba;
        particle[1] = 0;
        *(f32 *)(particle + 12) = size;
        particle[9] = 68;
        particle[3] = 68;
        particle[8] = func_0013D3E0();
        texture_entry = particle_falling_drop_textures[0] + kind;
        if (kind == 3) {
            texture_entry = particle_falling_drop_textures[0];
        }
        vars = (FallingDropVars *)(particle + 32);
        particle[2] = *texture_entry;
        *(s16 *)(particle + 10) = life;
        vars->life_start = life;
        vars->size_start = size;
        vars->rgba_start = rgba;
        vars->rgba_end = rgba_end;
        vars->kind = kind;
        vars->velocity = *velocity;
        ((f32 *)vars)[3] = ((f32 *)position)[2] - 0.5f;
    }
    return particle;
}
/* localdecomp:end func_L01_00465B30 */

/* localdecomp:start func_L01_00465CD0 */
typedef struct { f32 f[4]; } DropGravityTable;
extern DropGravityTable particle_drop_gravity_table;
extern f32 frame_load_ratio_l01;
extern vu0_v4 camera_position;
__asm__(".extern D_L01_001DFB4C,4");
/* Updates a type-0x10 falling drop: lerps its color, fades it out near the camera and lets it
   fall. It is freed when its life ends or it drops below its floor height; a kind-1 drop then
   throws a kind-3 drop as a splash. */
void particle_update_falling_drop(u8 *particle)
{
    extern s32 timer_tick_short(u8 *);
    extern void particle_free(u8 *);
    extern s32 func_L01_00447470_00465CD0(s32,s32,f32);
    extern f32 vec_distance(void *,void *);
    extern f32 rand_range(f32,f32);
    extern s32 rand_int(s32,s32);
    extern u8 *particle_spawn_falling_drop(s128 *,s128 *,s32,s32,f32,s32,s32);
    struct { vu0_q pos; DropGravityTable gravity; } saved;
    u8 *vars=particle+0x20;
    s32 alpha,rgba,rgba_end;
    f32 distance,size;
    saved.gravity=particle_drop_gravity_table;
    if(*(s16 *)(vars+0x1a)==3 && frame_load_ratio_l01>0.95f) timer_tick_short(particle+0xa);
    if(timer_tick_short(particle+0xa)) goto destroy;
    *(s32 *)(particle+4)=func_L01_00447470_00465CD0(*(s32 *)(vars+0x14),*(s32 *)(vars+0x10),(f32)*(s16 *)(particle+0xa)/(f32)*(s16 *)(vars+0x18));
    alpha=*(s32 *)(particle+4)>>24;
    distance=vec_distance(particle+0x10,&camera_position);
    if(*(s16 *)(particle+0xa)<5) alpha=alpha**(s16 *)(particle+0xa)/5;
    if(distance<4.0f) goto destroy;
    if(distance<8.0f) alpha=(s32)((f32)alpha*(distance-4.0f)*0.25f);
    *(s32 *)(particle+4)=(alpha<<24)|(*(s32 *)(particle+4)&0xffffff);
    vec_add_ab(particle+0x10,particle+0x10,vars);
    *(f32 *)(vars+8)-=saved.gravity.f[*(s16 *)(vars+0x1a)];
    saved.pos=*(vu0_q *)(particle+0x10);
    if(*(f32 *)(particle+0x18)<*(f32 *)(vars+0xc)) {
        if(*(s16 *)(vars+0x1a)==1) {
            rgba=func_L01_00447470_00465CD0(0x7f000000,0x7f182030,rand_range(0.25f,1.0f));
            rgba_end=func_L01_00447470_00465CD0(0,0x5f5f5f,rand_range(0.5f,1.0f));
            *(f32 *)(vars+8)=0.0f;
            size=rand_range(200000.0f,300000.0f);
            { s32 life=rand_int(75,125);
            particle_spawn_falling_drop((s128 *)(particle+0x10),(s128 *)vars,rgba,rgba_end,size,life,3); }
        }
        goto destroy;
    }
    goto moved;
destroy:
    particle_free(particle);
    goto done;
moved:
    particle[8]++;
done:;
}
/* localdecomp:end func_L01_00465CD0 */

/* localdecomp:start func_L01_00465F88 */
/* Does nothing; probably the update of a particle type that needs none. */
void particle_update_noop(void) {

}
/* localdecomp:end func_L01_00465F88 */

/* localdecomp:start func_L01_00465F90 */
extern s32 timer_tick_short(u8 *);
extern void particle_free(u8 *);

/* Updates a flickering particle: its alpha swings up to 0.22 and back, it grows, sinks 0.02 a
   frame and cycles its spin byte. It is freed when the alpha reaches 0 or its life ends. */
void particle_update_sinking_flicker(u8 *particle)
{
    f32 *vars = (f32 *)(particle + 32);
    f32 value;
    f32 alpha_step;

    value = vars[1] + vars[3] * 0.0156000007f;
    vars[1] = value;
    if (value <= 0.0f || timer_tick_short(particle + 10) != 0) {
        particle_free(particle);
    } else {
        value = vars[1];
        if (0.22f <= value) {
            alpha_step = vars[3];
            alpha_step = -alpha_step;
            vars[3] = alpha_step;
            vars[1] = value + alpha_step * 0.0156000007f;
        }
        *(f32 *)(particle + 12) = *(f32 *)(particle + 12) + 9828.0f;
        *(u32 *)(particle + 4) = (*(u32 *)(particle + 4) & 0xFFFFFFu) | ((s32)(vars[1] * 255.0f) << 24);
        vars[2] = vars[2] + 0.0144000009f;
        if (vars[2] > 1.0f)
            vars[2] = vars[2] - 1.0f;
        *(u8 *)(particle + 8) = (u8)(vars[2] * 255.0f);
        *(f32 *)(particle + 24) = *(f32 *)(particle + 24) - 0.02f;
    }
}
/* localdecomp:end func_L01_00465F90 */

/* localdecomp:start func_L01_004660F8 */
#include "vu0.h"
extern u8 *particle_fire_streak_textures[];
/* Spawns a type-0x13 fire streak at a position moving at a velocity, with its tail two steps
   behind the head and a random brightness. Returns it, or 0 if the pool is full. */
u8 *func_L01_004660F8(vu0_q *position, vu0_q *velocity) {
    extern u8 *particle_alloc(s32);
    extern s32 rand_below(s32);
    u8 *particle = particle_alloc(19);
    if (particle != 0) {
        u32 rgba = ((rand_below(6) * 6) + 64) | 0x78404000;
        particle[9] = 0x22;
        particle[3] = 0x48;
        particle[1] = 3;
        *(u32 *)(particle + 4) = rgba;
        *(u32 *)(particle + 12) = rgba;
        particle[2] = *particle_fire_streak_textures[0];
        *(vu0_q *)(particle + 16) = *position;
        *(vu0_q *)(particle + 48) = *velocity;
        vec_sub_ba(particle + 32, position, particle + 48);
        vec_sub_ab(particle + 32, particle + 32, particle + 48);
        *(f32 *)(particle + 60) = 6.0f;
        *(f32 *)(particle + 28) = 0.09f;
        *(f32 *)(particle + 44) = 0.5f;
    }
    return particle;
}
/* localdecomp:end func_L01_004660F8 */

/* localdecomp:start func_L01_004661F0 */
extern void vec_copy_unless_flag(void *, void *);
extern void particle_free(u8 *);

/* Updates a type-0x13 fire streak: moves both ends by the velocity and takes the velocity's w
   off the alpha, freeing it once the alpha wraps below zero. */
void particle_update_fire_streak(u8 *particle) {
    u8 *head = particle + 0x10;
    u8 *tail = particle + 0x20;
    u8 *velocity = particle + 0x30;
    s32 rgba;

    vec_add_ba(head, head, velocity);
    vec_add_ba(tail, tail, velocity);
    vec_copy_unless_flag(head, head);
    vec_copy_unless_flag(tail, tail);
    rgba = *(s32 *)(particle + 4) - ((s32)*(f32 *)(velocity + 0xC) << 24);
    *(s32 *)(particle + 4) = rgba;
    *(s32 *)(particle + 0xC) = rgba;
    if (rgba < 0) {
        particle_free(particle);
    }
}
/* localdecomp:end func_L01_004661F0 */

/* localdecomp:start func_L01_00466290 */
#include "vu0.h"
/* Updates a flickering particle that can home in on a joint of a moby while circling its path on
   a shrinking radius; it is freed once it passes the joint. Otherwise it flickers like its
   neighbors, shrinking until its alpha or life runs out. */
void particle_update_homing_flicker(u8 *particle)
{
    extern f32 fast_sin(f32);
    extern f32 fast_cos(f32);
    extern void vec4_transform(void *, void *, void *);
    extern void moby_point_position(void *, s32, void *);
    extern void vec_set_length(void *, void *, f32);
    extern f32 angle_add(f32, f32);
    extern f32 vec_local_axis_offset(void *, void *, void *, s32);
    extern s32 timer_tick_short(u8 *);
    extern void particle_free(u8 *);
    vu0_v4 joint_pos, offset, orbit;
    vu0_q matrix[4];
    u8 *vars = particle + 0x20;
    f32 alpha;
    if (*(f32 *)(vars + 0x10) != 0.0f) {
        u8 *basis = *(u8 **)vars;
        u8 *position = particle + 0x10;
        matrix[0] = *(vu0_q *)basis;
        matrix[1] = *(vu0_q *)(basis + 0x10);
        matrix[2] = *(vu0_q *)(basis + 0x20);
        offset.y = fast_sin(*(f32 *)(vars + 0x14)) * *(f32 *)(vars + 0x10);
        offset.z = fast_cos(*(f32 *)(vars + 0x14)) * *(f32 *)(vars + 0x10);
        offset.x = 0.0f;
        offset.w = 0.0f;
        vec4_transform(&orbit, &offset, matrix);
        vec_sub_ba(position, position, &orbit);
        *(f32 *)(vars + 0x1C) += 0.07201200723648071f;
        moby_point_position(*(void **)(vars + 0x18), 0, &joint_pos);
        vec_sub_ab(&offset, &joint_pos, position);
        vec_set_length(&offset, &offset, *(f32 *)(vars + 0x1C));
        vec_add_ba(position, position, &offset);
        *(f32 *)(vars + 0x14) = angle_add(*(f32 *)(vars + 0x14), 0.6283185482025146f);
        *(f32 *)(vars + 0x10) *= 0.88f;
        offset.y = fast_sin(*(f32 *)(vars + 0x14)) * *(f32 *)(vars + 0x10);
        offset.z = fast_cos(*(f32 *)(vars + 0x14)) * *(f32 *)(vars + 0x10);
        offset.x = 0.0f;
        offset.w = 0.0f;
        vec4_transform(&orbit, &offset, matrix);
        vec_add_ab(position, position, &orbit);
        if (vec_local_axis_offset(&joint_pos, *(u8 **)(vars + 0x18) + 0xC0, position, 1) > 0.0f) {
            particle_free(particle);
            return;
        }
    }
    *(f32 *)(vars + 4) += *(f32 *)(vars + 0xC) * 0.013200000859797f;
    if (*(f32 *)(vars + 4) <= 0.0f || timer_tick_short(particle + 0xA)) {
        particle_free(particle);
    } else {
        alpha = *(f32 *)(vars + 4);
        if (alpha >= 1.0f) {
            f32 alpha_step = -*(f32 *)(vars + 0xC);
            *(f32 *)(vars + 0xC) = alpha_step;
            *(f32 *)(vars + 4) = alpha + alpha_step * 0.013200000859797f;
        }
        *(f32 *)(particle + 0xC) += -3528.000244140625f;
        *(u32 *)(particle + 4) = (*(u32 *)(particle + 4) & 0xFFFFFF) | ((s32)(*(f32 *)(vars + 4) * 255.0f) << 24);
        *(f32 *)(vars + 8) += 0.007200000341981649f;
        if (*(f32 *)(vars + 8) > 1.0f) *(f32 *)(vars + 8) -= 1.0f;
        particle[8] = (s32)(*(f32 *)(vars + 8) * 255.0f);
    }
}
/* localdecomp:end func_L01_00466290 */

/* localdecomp:start func_L01_00466588 */
extern u8 *particle_alloc(s32);
typedef int s128_00462FD0 __attribute__((mode(TI)));
typedef struct {
    s128_00462FD0 velocity;
    s32 rgba_start;
    s32 rgba_end;
    s16 life_start;
    s16 sheds;
    f32 size_start;
} TrailingSparkVars;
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
    s128_00462FD0 f10;
    TrailingSparkVars sub;
} TrailingSparkParticle;
extern u8 *particle_trailing_spark_textures[];
extern u8 func_0013D3E0(void);
/* Spawns a type-0x15 trailing spark at a position with a velocity, start and end colors, life
   and size; a nonzero sheds flag makes it drop smaller sparks. Returns it, or 0 if life is 0 or
   the pool is full. */
TrailingSparkParticle *particle_spawn_trailing_spark(s128_00462FD0 *position, s128_00462FD0 *velocity, s32 rgba, s32 rgba_end, s32 life, s32 sheds, f32 size) {
    TrailingSparkParticle *particle;
    TrailingSparkVars *vars;
    if (life == 0) {
        return 0;
    }
    particle = ((TrailingSparkParticle * (*)(s32))particle_alloc)(21);
    if (particle != 0) {
        particle->f10 = *position;
        particle->f4 = rgba;
        particle->f1 = 0;
        particle->fC = size;
        particle->f9 = 164;
        particle->f3 = 72;
        particle->f8 = func_0013D3E0();
        particle->f2 = *particle_trailing_spark_textures[0];
        vars = &particle->sub;
        particle->fA = life;
        vars->life_start = life;
        vars->size_start = size;
        vars->rgba_start = rgba;
        vars->rgba_end = rgba_end;
        vars->sheds = sheds;
        vars->velocity = *velocity;
    }
    return particle;
}
/* localdecomp:end func_L01_00466588 */

/* localdecomp:start func_L01_00466678 */
#include "vu0.h"
extern u32 frame_counter;
/* Updates a type-0x15 trailing spark: shrinks it and lerps its color by the life left, then
   moves it under gravity. With shedding on it throws a smaller spark on odd frames, otherwise it
   keeps 0.96 of its velocity. */
void particle_update_trailing_spark(u8 *particle) {
    extern s32 timer_tick_short(u8 *);
    extern void particle_free(u8 *);
    extern s32 func_L01_00447470_00466678(s32, s32, f32);
    extern f32 rand_range(f32 low, f32 high);
    extern f32 vec_length(void *);
    extern void vec_set_length(void *, void *, f32);
    extern void vec_scale(void *, void *, f32);
    extern s32 rand_int(s32, s32);
    extern TrailingSparkParticle *particle_spawn_trailing_spark(s128_00462FD0 *, s128_00462FD0 *, s32, s32, s32, s32, f32);
    vu0_v4 position_copy;
    vu0_v4 velocity;
    vu0_v4 random;
    u8 *vars = particle + 0x20;
    f32 inverse_life;
    if (timer_tick_short(particle + 0xA)) {
        particle_free(particle);
        return;
    }
    inverse_life = 1.0f / *(s16 *)(vars + 0x18);
    *(f32 *)(particle + 0xC) = *(s16 *)(particle + 0xA) * *(f32 *)(vars + 0x1C) * inverse_life;
    *(s32 *)(particle + 4) = func_L01_00447470_00466678(*(s32 *)(vars + 0x14), *(s32 *)(vars + 0x10), *(s16 *)(particle + 0xA) * inverse_life);
    vec_add_ab(particle + 0x10, particle + 0x10, vars);
    *(f32 *)(vars + 8) -= 0.001440000138245523f;
    position_copy = *(vu0_v4 *)(particle + 0x10);
    if (*(s16 *)(vars + 0x1A) && (frame_counter & 1)) {
        f32 speed;
        *(vu0_q *)&random = 0;
        random.x = rand_range(-1.0f, 1.0f);
        random.y = rand_range(-1.0f, 1.0f);
        random.z = rand_range(-1.0f, 1.0f);
        velocity = random;
        speed = vec_length(vars);
        vec_set_length(&velocity, &velocity, speed * rand_range(0.21f, 0.25f));
        vec_add_ab(&velocity, &velocity, vars);
        vec_scale(&velocity, &velocity, rand_range(0.75f, 0.95f));
        particle_spawn_trailing_spark((s128_00462FD0 *)(particle + 0x10), (s128_00462FD0 *)&velocity, *(s32 *)(particle + 4), *(s32 *)(vars + 0x14), (rand_int(15,20) * 5 + 2) / 6, 0, *(f32 *)(particle + 0xC));
    } else {
        vec_scale(vars, vars, 0.96f);
    }
}
/* localdecomp:end func_L01_00466678 */

/* localdecomp:start func_L01_004668A0 */
typedef int Q_004668A0 __attribute__((mode(TI)));
typedef struct { Q_004668A0 velocity; s32 rgba_start, rgba_end; s16 life, pad; f32 size_step; } GrowingPuffVars;
extern u8 *particle_growing_puff_textures[];
/* Spawns a type-0x16 puff at a position with a velocity, start and end colors and a life; it
   starts at a fifth of the given size and grows to it over its life. */
void particle_spawn_growing_puff(Q_004668A0 *position, Q_004668A0 *velocity, s32 rgba, s32 rgba_end, s32 life, f32 size) {
    extern u8 *particle_alloc(s32);
    extern u8 func_0013D3E0(void);
    u8 *particle = particle_alloc(0x16);
    GrowingPuffVars *vars;
    if (particle != 0) {
        *(s32 *)(particle + 4) = rgba;
        particle[1] = 0;
        particle[9] = 0x74;
        particle[3] = 0x44;
        *(f32 *)(particle + 0xC) = size * 0.2f;
        particle[8] = func_0013D3E0();
        particle[2] = *particle_growing_puff_textures[0];
        vars = (GrowingPuffVars *)(particle + 0x20);
        *(s16 *)(particle + 0xA) = life;
        vars->life = life;
        vars->size_step = (size - *(f32 *)(particle + 0xC)) / life;
        vars->rgba_start = rgba;
        vars->rgba_end = rgba_end;
        *(Q_004668A0 *)(particle + 0x20) = *velocity;
        *(Q_004668A0 *)(particle + 0x10) = *position;
        ((f32 *)&vars->velocity)[3] = 0.0004960000514984131f;
    }
}
/* localdecomp:end func_L01_004668A0 */

/* localdecomp:start func_L01_004669B0 */
typedef int Quad_4669B0 __attribute__((mode(TI)));
typedef struct {
    u32 rgba;                      /* 0x20: the colour it fades from */
    s32 pad_24;                    /* 0x24 */
    s16 spin_rate;                 /* 0x28: turn a frame, random sign */
    u8 pad_2A[2];
    f32 grow;                      /* 0x2C: size factor a frame */
    Quad_4669B0 drift;             /* 0x30: w is 25.0 */
} SmokeVars;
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
    f32 x;                         /* 0x10: the position */
    f32 y;                         /* 0x14 */
    f32 z;                         /* 0x18 */
    f32 fade_start;                /* 0x1C */
    SmokeVars cloud;            /* 0x20 */
} SmokeParticle;

extern u8 *particle_smoke_textures[];
extern u8 *particle_alloc(s32);
extern s32 rand_below(s32);
extern f32 rand_range(f32, f32);
extern f32 rand_range_signed(f32, f32);

/* particle_spawn_smoke: a type 0x17 particle, the dark smoke: it appears at position jittered by up
 * to jitter, grows by a factor from grow_min to grow_max a frame and fades in before it fades out. */
SmokeParticle *particle_spawn_smoke(Quad_4669B0 *position, s32 spin_rate, Quad_4669B0 *drift, u32 rgba, s32 fade_start,
                                f32 jitter, f32 grow_min, f32 grow_max, f32 size) {
    SmokeParticle *particle = (SmokeParticle *)particle_alloc(0x17);
    SmokeVars *cloud;

    if (particle != 0) {
        *(Quad_4669B0 *)&particle->x = *position;
        particle->flags = 0;
        particle->render2 = 0x74;
        particle->render = 0x48;
        particle->rgba = rgba | 0x20000000;
        cloud = &particle->cloud;
        particle->size = size;
        particle->spin = 0;
        particle->texture = *particle_smoke_textures[0];
        particle->x += rand_range_signed(0.0f, jitter);
        particle->y += rand_range_signed(0.0f, jitter);
        particle->z += rand_range_signed(0.0f, jitter);
        particle->fade_start = fade_start;
        particle->life = 8;
        cloud->pad_24 = 0;
        cloud->rgba = rgba;
        if (rand_below(2) != 0) cloud->spin_rate = spin_rate * 1.2f;
        else cloud->spin_rate = -spin_rate * 1.2f;
        cloud->grow = rand_range(grow_min, grow_max);
        cloud->drift = *drift;
        ((f32 *)&cloud->drift)[3] = 25.0f;
    }
    return particle;
}
/* localdecomp:end func_L01_004669B0 */

/* localdecomp:start func_L01_00466B78 */
#include "vu0.h"
/* Updates a type-0x17 smoke particle: moves, spins and grows it and runs its alpha through
   fade-in, fade-out and hold states, freeing it when the last one ends. */
void particle_update_smoke(u8 *particle) {
 extern void vec_copy_unless_flag(void *,void *);
 extern s32 timer_tick_short(u8 *);
 extern void particle_free(u8 *);
 u8 *vars=particle+0x20;
 f32 fade;
 s32 elapsed;
 particle[8]+=vars[8];
 vec_add_ab(particle+0x10,particle+0x10,particle+0x30);
 if(*(f32 *)(particle+0x1c)!=0.0f) {
  if(*(f32 *)(particle+0x1c)==2.0f) vec_copy_unless_flag(particle+0x10,particle+0x10);
  *(f32 *)(particle+0x1c)=2.0f;
 }
 *(f32 *)(particle+0xc)*=(*(f32 *)(vars+0xc)-1.0f)*1.2f+1.0f;
 if(*(s32 *)(vars+4)==0) {
  if(timer_tick_short(particle+0xa)) {
   *(s32 *)(vars+4)=1;
   *(s16 *)(particle+0xa)=17;
   *(s32 *)(particle+4)=*(s32 *)vars|0x7f000000;
  } else {
   *(s32 *)(particle+4)=(((s32)((8-*(s16 *)(particle+0xa))*12.0f)+32)<<24)|*(s32 *)vars;
  }
 } else if(*(s32 *)(vars+4)==2) {
  if(timer_tick_short(particle+0xa)) {
   particle_free(particle);
  } else {
   *(s32 *)(particle+4)=((s32)(vars[10]*((f32)*(s16 *)(particle+0xa)/vars[11])+0.0f)<<24)|(*(s32 *)vars&0xffffff);
  }
 } else if(*(s32 *)(vars+4)==3) {
  timer_tick_short(particle+0xa);
  elapsed=vars[11]-*(s16 *)(particle+0xa);
  fade=(f32)elapsed / *(f32 *)(vars+0x1c);
  if(fade>1.0f) fade=1.0f;
  *(s32 *)(particle+4)=((s32)(vars[10]*fade+0.0f)<<24)|(*(s32 *)vars&0xffffff);
  if(vars[11]-*(s16 *)(particle+0xa)>=(s32)*(f32 *)(vars+0x1c)) {
   vars[11]-=(s32)*(f32 *)(vars+0x1c);
   *(s32 *)(vars+4)=2;
  }
 } else {
  if(timer_tick_short(particle+0xa)) {
   particle_free(particle);
  } else {
   *(s32 *)(particle+4)=((s32)(*(s16 *)(particle+0xa)*7.470588207244873f)<<24)|*(s32 *)vars;
  }
 }
}
/* localdecomp:end func_L01_00466B78 */

LINKER_REMNANT("asm/levels", func_L01_00466E38);

/* localdecomp:start func_L01_00466E40 */
typedef int Q_00466E40 __attribute__((mode(TI)));
/* Updates a particle that follows another: copies the parent's position and spin, derives its
   size from the parent's and its alpha from the parent's alpha plus a ramping bias. It is freed
   when the parent is gone. */
void particle_update_follow_parent(u8 *particle) {
    extern void particle_free(u8 *);
    u8 *parent;
    f32 *vars;
    if (particle != 0) {
        parent = *(u8 **)(particle + 0x20);
        vars = (f32 *)(particle + 0x20);
        if (parent == 0 || (parent[1] & 0x80)) {
            particle_free(particle);
        } else {
            *(Q_00466E40 *)(particle + 0x10) = *(Q_00466E40 *)(parent + 0x10);
            particle[8] = parent[8];
            *(f32 *)(particle + 0xC) = *(f32 *)(parent + 0xC) * vars[1] + vars[2];
            vars[3] += vars[5];
            if (vars[3] < 0.0f) {
                vars[3] = 0.0f;
            } else {
                if (vars[3] > 1.0f) vars[3] = 1.0f;
                *(u32 *)(particle + 4) = (*(u32 *)(particle + 4) & 0xFFFFFF) |
                    ((s32)(((*(u8 **)(particle + 0x20))[7] * (vars[4] * 0.00390625f) + vars[3]) * 256.0f) << 24);
            }
        }
    }
}
/* localdecomp:end func_L01_00466E40 */

/* localdecomp:start func_L01_00466F50 */
typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) Vec_466F50;
typedef struct {
    Vec_466F50 velocity;           /* 0x20: w is the gravity (0: 22.7 u/s^2) */
    f32 red_fade;                  /* 0x30: 1 white to yellow to red, -1 to green */
    f32 green_fade;                /* 0x34 */
    f32 blue_fade;                 /* 0x38 */
    f32 alpha;                     /* 0x3C */
} SparkVars;
typedef struct {
    u8 type;                       /* 0x00 */
    s8 flags;                      /* 0x01 */
    u8 texture;                    /* 0x02 */
    u8 render;                     /* 0x03 */
    u32 rgba;                      /* 0x04 */
    u8 spin;                       /* 0x08 */
    u8 render2;                    /* 0x09 */
    s16 life;                      /* 0x0A */
    f32 size;                      /* 0x0C: world units x 210000 */
    Vec_466F50 position;           /* 0x10 */
    SparkVars spark;            /* 0x20 */
} SparkParticle;

extern u8 *particle_spark_textures[];
extern u8 *particle_alloc(s32);
extern u32 colour_from_floats(f32 r, f32 g, f32 b, f32 a);
extern f32 rand_range(f32 low, f32 high);

/* particle_spawn_spark: a type 0x19 particle, a drop or spark at position moving at velocity
 * that falls by gravity, shrinks and stops where it meets the world: white at alpha 0.6 going
 * to red, or to green if green is set; a negative size is a random 5000-30000. */
void particle_spawn_spark(Vec_466F50 *position, Vec_466F50 *velocity, s32 green, f32 size, f32 gravity) {
    SparkParticle *particle = (SparkParticle *)particle_alloc(0x19);

    if (particle != 0) {
        SparkVars *spark;

        particle->position = *position;
        spark = &particle->spark;
        if (!green) {
            particle->rgba = colour_from_floats(1.0f, 1.0f, 1.0f, 0.6f);
            spark->red_fade = 1.0f;
            spark->green_fade = 1.0f;
            spark->blue_fade = 1.0f;
        } else {
            particle->rgba = colour_from_floats(1.0f, 1.0f, 1.0f, 0.6f);
            spark->red_fade = -1.0f;
            spark->green_fade = -1.0f;
            spark->blue_fade = -1.0f;
        }
        particle->render2 = 0x44;
        particle->render = 0x48;
        particle->flags = 0;
        if (size < 0.0f) particle->size = rand_range(5000.0f, 30000.0f);
        else particle->size = size;
        particle->spin = 0;
        particle->texture = *particle_spark_textures[0];
        spark->alpha = 0.6f;
        particle->life = 0x43;
        spark->velocity = *velocity;
        spark->velocity.w = gravity;
    }
}
/* localdecomp:end func_L01_00466F50 */

/* localdecomp:start func_L01_004670C8 */
#include "vu0.h"
extern u8 *hero_moby[];
extern u8 coll_hit_point_l01[];
extern s32 level_custom_gravity;
__asm__(".extern D_L01_001D673C, 16");
/* Updates a type-0x19 drop or spark: moves it under gravity, shrinks it and fades its color
   toward red, or toward green when the color rates are negative. Where it meets the world it
   stops and doubles in size. */
void particle_update_drop(u8 *particle) {
    extern void vec_copy_unless_flag(void *, void *);
    extern s32 coll_line(void *, void *, s32, void *, s32);
    extern void gravity_direction(void *, void *, s32);
    extern void vec_scale(void *, void *, f32);
    extern s32 timer_tick_short(u8 *);
    extern void particle_free(u8 *);
    extern u32 colour_from_floats(f32, f32, f32, f32);
    vu0_v4 next_position, normal;
    SparkVars *spark;
    f32 r, g, b;
    s32 to_green;
    if (particle == 0) return;
    spark = (SparkVars *)(particle + 0x20);
    r = spark->red_fade; g = spark->green_fade; b = spark->blue_fade;
    to_green = 0;
    if (r < 0.0f || g < 0.0f || b < 0.0f) {
        r = -r; to_green = 1; g = -g; b = -b;
    }
    vec_copy_unless_flag(particle + 0x10, particle + 0x10);
    *(f32 *)(particle + 0x18) -= spark->velocity.w;
    spark->alpha += 0.0f;
    *(f32 *)(particle + 0xC) += -120.00000762939453f;
    vec_add_ab(&next_position, particle + 0x10, &spark->velocity);
    if (spark->velocity.x != 0.0f || spark->velocity.y != 0.0f || spark->velocity.z != 0.0f) {
        if (coll_line(particle + 0x10, &next_position, 6, hero_moby[0], 0)) {
            *(vu0_q *)(particle + 0x10) = *(vu0_q *)coll_hit_point_l01;
            qzero(&spark->velocity);
            *(f32 *)(particle + 0xC) = *(f32 *)(particle + 0xC) + *(f32 *)(particle + 0xC);
        } else {
            *(Vec_466F50 *)(particle + 0x10) = *(Vec_466F50 *)&next_position;
            if (level_custom_gravity) {
                gravity_direction(particle + 0x10, &normal, 0);
                if (spark->velocity.w != 0.0f) {
                    vec_scale(&normal, &normal, -spark->velocity.w);
                    vec_add_ab(&spark->velocity, &spark->velocity, &normal);
                } else {
                    vec_scale(&normal, &normal, 0.00907200016f);
                    vec_add_ab(&spark->velocity, &spark->velocity, &normal);
                }
            } else {
                if (spark->velocity.w != 0.0f) spark->velocity.z = spark->velocity.z + spark->velocity.w;
                else spark->velocity.z = spark->velocity.z + -0.00907200016f;
            }
        }
    }
    if (spark->alpha <= 0.0f || timer_tick_short(particle + 0xA) || *(f32 *)(particle + 0xC) < 0.0f || next_position.x < 0.01f || next_position.y < 0.01f || next_position.z < 0.01f) {
        particle_free(particle);
        return;
    }
    if (!to_green) {
        r += -0.012f;
        if (r < 0.0f) r = 0.0f;
        g += -0.0360120013f;
        if (g < 0.0f) g = 0.0f;
    } else {
        g += -0.012f;
        if (g < 0.0f) g = 0.0f;
        r += -0.0360120013f;
        if (r < 0.0f) r = 0.0f;
    }
    b += -0.0600000024f;
    if (b < 0.0f) b = 0.0f;
    spark->alpha += 0.0f;
    if (spark->alpha < 0.0f) spark->alpha = 0.0f;
    *(u32 *)(particle + 4) = colour_from_floats(r, g, b, spark->alpha);
    if (to_green > 0) {
        spark->red_fade = -r; spark->green_fade = -g; spark->blue_fade = -b;
    } else {
        spark->red_fade = r; spark->green_fade = g; spark->blue_fade = b;
    }
    particle[8]--;
}
/* localdecomp:end func_L01_004670C8 */

LINKER_REMNANT("asm/levels", func_L01_004674D0);

/* localdecomp:start func_L01_004674D8 */
#include "vu0.h"
extern vu0_v4 camera_position;
/* Updates a particle held on a moby, at its position or just camera-side of one of its joints,
   with a random spin each frame and a fade over the last fifth of its life. It is freed when its
   time runs out or the moby is gone. */
void particle_update_joint_glow(u8 *particle) {
    extern s32 timer_tick_short(u8 *);
    extern void particle_free(u8 *);
    extern s32 rand_int(s32, s32);
    extern void moby_point_position(void *, s32, void *);
    extern void vec_set_length(void *, void *, f32);
    u8 *vars;
    vu0_v4 joint_pos, toward_camera;
    if (particle) {
        vars = particle+0x20;
        if (timer_tick_short(particle+0x24) || !*(u8 **)(particle+0x20) || *(s8 *)(*(u8 **)(particle+0x20)+0x20)<0) {
            particle_free(particle);
            return;
        }
        if (*(s16 *)(vars+4) < *(s32 *)(vars+8)/5) {
            *(u32 *)(particle+4) = (*(u32 *)(particle+4)&0xFFFFFF) + ((*(s32 *)(vars+12) * *(s16 *)(vars+4) / (*(s32 *)(vars+8)/3)) << 24);
        }
        particle[8] = rand_int(0,255);
        if (*(s16 *)(vars+6) == -1) {
            *(vu0_q *)(particle+0x10) = *(vu0_q *)(*(u8 **)(particle+0x20)+0x10);
        } else {
            moby_point_position(*(u8 **)(particle+0x20),*(s16 *)(vars+6),&joint_pos);
            vec_sub_ba(&toward_camera,&camera_position,&joint_pos);
            vec_set_length(&toward_camera,&toward_camera,0.4f);
            vec_add_ab(particle+0x10,&joint_pos,&toward_camera);
        }
    }
}
/* localdecomp:end func_L01_004674D8 */

/* localdecomp:start func_L01_00467608 */
extern s32 timer_tick(void *);
extern void particle_free(u8 *);

/* Moves a particle by its velocity and sets its alpha in proportion to the frames left, freeing
   it when the frame timer runs out. */
void particle_update_linear_fade(u8 *particle) {
    u8 *vars = particle + 0x20;
    s32 alpha;
    vec_add_ab(particle + 0x10, particle + 0x10, vars);
    alpha = *(s32 *)(vars + 0x18) * *(s32 *)(vars + 0x10) / *(s32 *)(vars + 0x14);
    *(u32 *)(particle + 4) = (*(u32 *)(particle + 4) & 0xFFFFFF) + (alpha << 24);
    if (timer_tick(particle + 0x30) != 0) {
        particle_free(particle);
    }
}
/* localdecomp:end func_L01_00467608 */

/* localdecomp:start func_L01_00467688 */
#include "vu0.h"
extern u8 *particle_warm_spark_textures[];
/* Spawns a type-0x1C particle near a position with a small random offset and a random warm tint.
   With an orientation it is thrown along that frame's x axis at speed spread, otherwise in a
   random horizontal direction. */
void particle_spawn_warm_spark(void *position, void *orientation, f32 spread) {
    extern u8 *particle_alloc(s32);
    extern f32 rand_range(f32, f32);
    extern u8 func_0013D3E0(void);
    extern void mat4_from_mat3(void *, void *);
    extern void vec4_transform(void *, void *, void *);
    extern void vec_rotate_by_matrix(void *, void *, void *);
    vu0_v4 rotated, offset, velocity;
    vu0_v4 matrix[4];
    u8 *particle = particle_alloc(0x1C);
    u8 *vars;
    s32 r, g, b;
    if (particle) {
        f32 min_jitter = -0.03f;
        vars = particle + 0x20;
        offset.x = rand_range(min_jitter, 0.03f);
        offset.y = rand_range(min_jitter, 0.03f);
        offset.z = 0;
        if (orientation) {
            mat4_from_mat3(matrix, orientation);
            vec4_transform(&rotated, &offset, matrix);
            vec_add_ba(particle + 0x10, &rotated, position);
        } else {
            vec_add_ba(particle + 0x10, &offset, position);
        }
        *(f32 *)(particle + 0x18) -= 0.05f;
        /* The divisor sign does not change the remainder. */
        r = (s32)func_0013D3E0() % -96;
        if (!r) r = 1;
        g = ((s32)func_0013D3E0() % r) % 64;
        if (!g) g = 1;
        b = ((s32)func_0013D3E0() % g) % 48;
        *(s32 *)(particle + 4) = (r + 143) | ((g + 143) << 8) | ((b + 111) << 16);
        particle[9] = 0x44;
        particle[3] = 0x48;
        particle[1] = 0;
        particle[8] = 0;
        particle[2] = *particle_warm_spark_textures[0];
        *(f32 *)(vars + 4) = rand_range(0.0f, 0.0223456006f) + 0.00001f;
        *(f32 *)(particle + 0xC) = rand_range(10080.0f, 19950.0f);
        *(f32 *)(vars + 8) = 0;
        *(s16 *)(particle + 0xA) = 210;
        *(f32 *)(vars + 0xC) = 1.0f;
        qzero(&velocity);
        if (orientation) {
            velocity.x = spread;
            velocity.z = -0.0025f;
            vec_rotate_by_matrix(vars + 0x10, &velocity, orientation);
        } else {
            *(f32 *)(vars + 0x10) = rand_range(-spread, spread);
            *(f32 *)(vars + 0x14) = rand_range(-spread, spread);
            *(f32 *)(vars + 0x18) = -0.0025f;
        }
    }
}
/* localdecomp:end func_L01_00467688 */

/* localdecomp:start func_L01_00467910 */
#include "vu0.h"
/* Updates a type-0x1C particle: moves it and swings its alpha up to 0.12 and back, growing it
   and cycling its spin byte. It is freed when the alpha drops to 0.0244 or its life ends. */
void particle_update_warm_spark(u8 *particle) {
    extern s32 timer_tick_short(u8 *);
    extern void particle_free(u8 *);
    f32 *vars = (f32 *)(particle + 0x20);
    if (vars[3] > 0.0f) {
        vars[1] += vars[3] * 0.008400000631809235f;
    } else if (vars[1] > 0.03f) {
        vars[1] += vars[3] * 0.008400000631809235f;
    } else {
        vars[1] += vars[3] * 0.008400000631809235f * 0.2f;
        *(f32 *)(particle + 0xC) += 6552.00048828125f;
    }
    if (vars[1] <= 0.024399999529123306f || timer_tick_short(particle + 0xA)) {
        particle_free(particle);
    } else {
        if (vars[1] >= 0.12f) {
            vars[3] = -vars[3];
            vars[1] += vars[3] * 0.008400000631809235f;
        }
        *(f32 *)(particle + 0xC) += 6552.00048828125f;
        *(u32 *)(particle + 4) = (*(u32 *)(particle + 4) & 0xFFFFFFu) | ((s32)(vars[1] * 255.0f) << 24);
        vars[2] += 0.002400000113993883f;
        if (vars[2] > 1.0f) vars[2] -= 1.0f;
        particle[8] = (s32)(vars[2] * 255.0f);
        vec_add_ba(particle + 0x10, particle + 0x10, vars + 4);
    }
}
/* localdecomp:end func_L01_00467910 */

/* localdecomp:start func_L01_00467B20 */
typedef struct {
    u8 *moby;
    f32 alpha;
    f32 spin_phase;
    s16 frame;
    s16 joint;
    f32 alpha_step;
    f32 camera_pull;
} JointGlowVars;
typedef struct {
    u8 pad0[2];
    u8 texture;
    u8 pad3;
    s32 rgba;
    u8 spin;
    u8 pad9;
    s16 life;
    f32 size;
    vu0_v4 pos;
    JointGlowVars sub;
} JointGlowParticle;

extern u8 *particle_joint_glow_textures[];
extern vu0_v4 camera_position;
extern s32 timer_tick_short(u8 *);
extern void particle_free(u8 *);
extern void moby_point_position(void *, s32, void *);

/* Updates a glow attached to a moby's joint: eases its size to 159600, animates a 16-frame
   texture, swings its alpha and pulls it from the joint toward the camera. It is freed when the
   moby is gone, its timer ends or the alpha runs out. */
void particle_update_joint_anim_glow(JointGlowParticle *particle) {
    extern void vec_set_length(void *, void *, f32);
    JointGlowVars *vars;
    vu0_v4 joint_pos;
    vu0_v4 toward_camera;

    if (particle == 0) {
        return;
    }
    vars = &particle->sub;
    if (timer_tick_short((u8 *)&particle->life) != 0 || particle->sub.moby == 0 || (s8)particle->sub.moby[0x20] < 0) {
        particle_free((u8 *)particle);
        return;
    }
    vars->frame = (vars->frame + 1) & 0xF;
    if (particle->size < 159600.0f) {
        particle->size += 4788.0f;
        if (159600.0f < particle->size) {
            particle->size = 159600.0f;
        }
    } else if (159600.0f < particle->size) {
        particle->size -= 19152.0f;
        if (particle->size < 159600.0f) {
            particle->size = 159600.0f;
        }
    }
    vars->spin_phase += 0.0012f;
    particle->spin = (s32)(vars->spin_phase * 255.0f);
    particle->texture = particle_joint_glow_textures[0][vars->frame];
    if (particle->size <= 159600.0f || vars->alpha_step > 0.0f) {
        vars->alpha += vars->alpha_step;
    }
    if (particle->size <= 159600.0f) {
        if (0.3f < vars->alpha) {
            vars->alpha_step = -vars->alpha_step;
            vars->alpha += vars->alpha_step;
        } else if (vars->alpha < 0.0f) {
            particle_free((u8 *)particle);
            return;
        }
    } else {
        if (0.15f < vars->alpha) {
            vars->alpha_step = -vars->alpha_step;
            vars->alpha += vars->alpha_step;
        } else if (vars->alpha < 0.0f) {
            particle_free((u8 *)particle);
            return;
        }
    }
    particle->rgba = (particle->rgba & 0xFFFFFF) + ((s32)(vars->alpha * 256.0f) << 24);
    vars->camera_pull += (1.0f - vars->camera_pull) * 0.21000001f;
    if (vars->joint == -1) {
        return;
    }
    moby_point_position(vars->moby, vars->joint, &joint_pos);
    vec_sub_ba(&toward_camera, &camera_position, &joint_pos);
    vec_set_length(&toward_camera, &toward_camera, vars->camera_pull);
    vec_add_ab(&particle->pos, &joint_pos, &toward_camera);
}
/* localdecomp:end func_L01_00467B20 */

LINKER_REMNANT("asm/levels", func_L01_00467DC0);

/* localdecomp:start func_L01_00467DC8 */
#include "vu0.h"
typedef struct {
    vu0_v4 velocity;
    u8 *anchor, *next;
    s16 a18, a1A, collision, flags;
} ChainLinkVars;
extern vu0_v4 camera_position;
extern vu0_v4 coll_resolved_position, coll_hit_normal;
/* Updates one link of a particle chain: applies the pull of the links behind it, gravity and
   world collision, holds it within reach of the link it hangs from and turns its sprite to face
   that link on screen. A flagged link fades out and is freed once nothing follows it. */
void particle_update_chain_link(u8 *particle) {
    extern void vec_set_length(void *,void *,f32);
    extern void vec_scale(void *,void *,f32);
    extern f32 vec_length(void *);
    extern s32 coll_sphere_push(void *,s32,s32,f32);
    extern void vec_reflect(void *,void *,void *);
    extern void particle_free(u8 *);
    extern void vec4_transform(void *,void *,void *);
    extern f32 fast_atan2(f32,f32);
    vu0_v4 position, delta, pull;
    ChainLinkVars *vars = (ChainLinkVars *)(particle + 0x20);
    ChainLinkVars *link_vars;
    u8 *link;
    f32 distance, damping, gain, angle;
    s32 alpha;
    if (vars->flags != 255) {
        if (((*(u8 *)&vars->flags ^ 1) & 1)) {
            link_vars = 0;
            link = vars->next;
            qzero(&pull);
            distance = 2.0f;
            damping = 0.15f;
            if (link) link_vars = (ChainLinkVars *)(link + 0x20);
            if (!vars->collision) {
                while (link && !(*(unsigned long *)((u8 *)link_vars + 0x18) & 0x1FFFF00000000UL)) {
                    vec_sub_ab(&position,link + 0x10,particle + 0x10);
                    vec_set_length(&position,&position,0.2f / (distance * distance));
                    distance += 1.0f;
                    damping *= 0.9990000128746033f;
                    vec_add_ab(&pull,&pull,&position);
                    link = link_vars->next;
                    if (link) link_vars = (ChainLinkVars *)(link + 0x20);
                }
            }
            damping = (0.15f - damping) + 1.0700000524520874f;
            if (!link_vars || !link_vars->collision) vec_add_ab(vars,vars,&pull);
            else vec_scale(vars,vars,0.5f);
            if (vars->next) vec_scale(vars,vars,damping);
            else vec_scale(vars,vars,0.9700000286102295f);
            vars->velocity.z -= 0.028800001367926598f;
            vec_add_ab(&position,particle + 0x10,vars);
        } else {
            *(vu0_q *)&position = *(vu0_q *)(particle + 0x10);
        }
        if (vars->anchor) {
            vec_sub_ba(&pull,&position,vars->anchor + 0x10);
            if (fabs_asm(vec_length(&pull) - 0.15f) > 0.1f) {
                vec_set_length(&pull,&pull,0.15f);
                vec_add_ab(&position,&pull,vars->anchor + 0x10);
            }
            if (coll_sphere_push(&position,0,0,0.15f)) {
                if (!vars->collision) *(vu0_q *)&position = *(vu0_q *)&coll_resolved_position;
                else *(vu0_q *)&position = *(vu0_q *)(particle + 0x10);
                vars->collision = 1;
            } else vars->collision = 0;
            if (vars->collision) {
                vec_reflect(vars,vars,&coll_hit_normal);
                vec_scale(vars,vars,0.95f);
            } else {
                vec_sub_ba(&delta,&position,particle + 0x10);
                vec_add_ab(vars,vars,&delta);
                vec_scale(vars,vars,0.5f);
            }
            vec_sub_ba(&delta,&position,particle + 0x10);
            vec_add_ab(vars,vars,&delta);
            vec_scale(vars,vars,0.5f);
        }
        *(vu0_q *)(particle + 0x10) = *(vu0_q *)&position;
        if (vars->flags & 2) {
            alpha = (*(u32 *)(particle + 4) >> 24) - 2;
            if (alpha > 0) *(u32 *)(particle + 4) = (*(u32 *)(particle + 4) & 0xFFFFFF) | (alpha << 24);
            else if (!vars->next) {
                if (vars->anchor) *(s32 *)(vars->anchor + 0x34) = 0;
                particle_free(particle);
                return;
            }
        }
    }
    if (vars->anchor) {
        vec_sub_ab(&position,vars->anchor + 0x10,&camera_position);
        vec4_transform(&position,&position,(u8 *)&camera_position - 0x80);
        vec_scale(&position,&position,1.0f / position.w);
        vec_sub_ba(&delta,particle + 0x10,&camera_position);
        vec4_transform(&delta,&delta,(u8 *)&camera_position - 0x80);
        vec_scale(&delta,&delta,1.0f / delta.w);
        vec_sub_ab(&position,&position,&delta);
        angle = fast_atan2(position.x,position.y);
        particle[8] = (s32)(angle * 128.0f / 3.1415927410125732f) - 32;
    }
}
/* localdecomp:end func_L01_00467DC8 */

LINKER_REMNANT("asm/levels", func_L01_004682B0);

/* localdecomp:start func_L01_004682B8 */
#include "vu0.h"
__asm__(".extern D_L01_001D7F14, 4");
__asm__(".extern D_L01_001D7F18, 4");
extern f32 particle_absorb_head_factor __attribute__((section(".sdata")));
extern f32 particle_absorb_tail_factor __attribute__((section(".sdata")));
/* Updates a streak being drawn into a moby: pulls both of its ends toward the moby's position
   and frees it when the ends meet, the head arrives, its life ends or the moby is gone. */
void particle_update_absorbed_streak(u8 *particle) {
    extern s32 timer_tick_short(u8 *);
    extern void particle_free(u8 *);
    extern void vec_scale(void *, void *, f32);
    extern f32 vec_distance(void *, void *);
    vu0_v4 scaled[2], offset;
    u8 *head, *tail;
    if (!*(u8 **)(particle+0x30) || (*(u8 **)(particle+0x30))[0x20] == 254 || (*(u8 **)(particle+0x30))[0x20] == 253 || timer_tick_short(particle+0xA)) {
        particle_free(particle);
        return;
    }
    vec_sub_ba(&offset, *(u8 **)(particle+0x30)+0x10, particle+0x10);
    head=particle+0x10;
    tail=particle+0x20;
    scaled[0]=scaled[1]=offset;
    vec_scale(scaled,scaled,(particle_absorb_head_factor-1.0f)*1.2f+1.0f);
    vec_add_ab(&offset,scaled,*(u8 **)(particle+0x30)+0x10);
    *(vu0_v4 *)(particle+0x10)=scaled[1]=offset;
    vec_sub_ba(&offset,*(u8 **)(particle+0x30)+0x10,particle+0x20);
    scaled[0]=scaled[1]=offset;
    vec_scale(scaled,scaled,(particle_absorb_tail_factor-1.0f)*1.2f+1.0f);
    vec_add_ab(&offset,scaled,*(u8 **)(particle+0x30)+0x10);
    *(vu0_v4 *)(particle+0x20)=scaled[1]=offset;
    if (vec_distance(head,tail)<0.1f || vec_distance(head,*(u8 **)(particle+0x30)+0x10)<1.0f) particle_free(particle);
}
/* localdecomp:end func_L01_004682B8 */

LINKER_REMNANT("asm/levels", func_L01_00468460);

/* localdecomp:start func_L01_00468468 */
typedef int Q_00468468 __attribute__((mode(TI)));

/* Updates a particle that stays on a moby: swings its alpha, fades its color channels, cycles
   its spin byte and sizes it from the moby's scale. It is freed when the moby is gone or the
   alpha runs out. */
void particle_update_moby_fading_glow(void *particle) {
    extern void particle_free(u8 *);
    extern u32 colour_from_floats(f32 r, f32 g, f32 b, f32 a);
    f32 flipped_step;
    f32 red;
    f32 green;
    f32 blue;
    f32 spin_phase;
    f32 alpha;
    f32 alpha_step;
    void *vars;
    void *moby;

    if (particle != 0) {
        moby = (*(void **)((u8 *)(particle) + (0x20)));
        vars = particle + 0x20;
        if ((moby == 0) || (((*(u8 *)((u8 *)(moby) + (0x20))) & 0xF0) == 0xF0) || ((*(Q_00468468 *)((u8 *)(particle) + (0x10))) = (Q_00468468) (*(Q_00468468 *)((u8 *)(moby) + (0x10))), alpha_step = (*(f32 *)((u8 *)(vars) + (8))), alpha = (*(f32 *)((u8 *)(vars) + (4))) + alpha_step, (*(f32 *)((u8 *)(vars) + (4))) = alpha, (alpha < 0.0f))) {
            particle_free(particle);
            return;
        }
        if (alpha > 0.6f) {
            flipped_step = -alpha_step;
            (*(f32 *)((u8 *)(vars) + (8))) = flipped_step;
            (*(f32 *)((u8 *)(vars) + (4))) = (f32) (alpha + flipped_step);
        }
        red = (*(f32 *)((u8 *)(vars) + (0x10))) + -0.02088f;
        (*(f32 *)((u8 *)(vars) + (0x10))) = red;
        if (red < 0.0f) {
            (*(f32 *)((u8 *)(vars) + (0x10))) = 0.0f;
        }
        green = (*(f32 *)((u8 *)(vars) + (0x14))) + -0.017352002f;
        (*(f32 *)((u8 *)(vars) + (0x14))) = green;
        if (green < 0.0f) {
            (*(f32 *)((u8 *)(vars) + (0x14))) = 0.0f;
        }
        blue = (*(f32 *)((u8 *)(vars) + (0x18))) + -0.0018000001f;
        (*(f32 *)((u8 *)(vars) + (0x18))) = blue;
        if (blue < 0.0f) {
            (*(f32 *)((u8 *)(vars) + (0x18))) = 0.0f;
        }
        (*(s32 *)((u8 *)(particle) + (4))) = colour_from_floats((*(f32 *)((u8 *)(vars) + (0x10))), (*(f32 *)((u8 *)(vars) + (0x14))), (*(f32 *)((u8 *)(vars) + (0x18))), (*(f32 *)((u8 *)(vars) + (4))));
        spin_phase = (*(f32 *)((u8 *)(vars) + (0xC))) + 0.00132f;
        (*(f32 *)((u8 *)(vars) + (0xC))) = spin_phase;
        if (spin_phase > 1.0f) {
            (*(f32 *)((u8 *)(vars) + (0xC))) = (f32) (spin_phase - 1.0f);
        }
        (*(s8 *)((u8 *)(particle) + (8))) = (s8) (s32) ((*(f32 *)((u8 *)(vars) + (0xC))) * 255.0f);
        (*(f32 *)((u8 *)(particle) + (0xC))) = (f32) (((*(f32 *)((u8 *)((*(void **)((u8 *)(particle) + (0x20)))) + (0x2C))) * 100000.0f * 30.0f) + 50000.0f);
    }
}
/* localdecomp:end func_L01_00468468 */

/* localdecomp:start func_L01_00468640 */
extern s32 timer_tick_short(u8 *);
extern void particle_free(u8 *);
/* Frees the particle when its frame timer runs out. */
void particle_update_expire(u8 *particle) {
    if (timer_tick_short(particle + 10)) {
        particle_free(particle);
    }
}
/* localdecomp:end func_L01_00468640 */

/* localdecomp:start func_L01_00468678 */
#include "structs/hero.h"
typedef int Quad_468678 __attribute__((mode(TI)));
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
    Quad_468678 position;          /* 0x10 */
} BubbleParticle;
typedef struct {
    f32 velocity[3];               /* 0x20 */
    f32 wobble_size;               /* 0x2C */
    f32 surface_z;                 /* 0x30: the water height it pops at */
    f32 wobble_phase;              /* 0x34 */
    f32 wobble_speed;              /* 0x38 */
    f32 wobble_amp;                /* 0x3C */
    f32 rise;                      /* 0x40 */
} BubbleVars;

extern u8 *particle_bubble_textures[];
extern struct Hero hero;
extern u8 *particle_alloc(s32);
extern s32 rand_int(s32, s32);
extern f32 rand_range(f32, f32);
extern f32 rand_angle(void);

/* particle_spawn_bubble: a type 0x22 particle, a bubble rising from position at velocity; surface_z
 * is where it pops (-1 for the hero's water height, or his z + 0.4 in state 0x30). */
BubbleParticle *particle_spawn_bubble(Quad_468678 *position, f32 *velocity, u32 rgba, f32 scale, f32 surface_z) {
    BubbleParticle *particle = (BubbleParticle *)particle_alloc(0x22);
    BubbleVars *rise;

    if (particle != 0) {
        particle->rgba = rgba;
        particle->flags = 0;
        rise = (BubbleVars *)((u8 *)particle + 0x20);
        particle->render2 = 0x44;
        particle->render = 0x44;
        rise->wobble_size = rand_range(0.75f, 1.25f) * scale;
        particle->size = 5250.0f;
        particle->spin = rand_int(-10, 10) - 0x80;
        particle->texture = *particle_bubble_textures[0];
        particle->life = rand_int(0x3A, 0x75);
        if (surface_z == -1.0f) {
            if (hero.state == 0x30) rise->surface_z = hero.pos.z + 0.4f;
            else rise->surface_z = hero.water_height;
        } else {
            rise->surface_z = surface_z;
        }
        rise->wobble_phase = rand_angle();
        rise->wobble_speed = rand_range(0.03490659f /* 2 degrees */, 0.13962636f /* 8 degrees */);
        rise->wobble_amp = rand_range(0.010000001f, 0.028f);
        rise->velocity[0] = velocity[0];
        rise->velocity[1] = velocity[1];
        rise->velocity[2] = velocity[2];
        particle->position = *position;
    }
    return particle;
}
/* localdecomp:end func_L01_00468678 */

/* localdecomp:start func_L01_00468828 */
#include "vu0.h"
extern f32 camera_position_yaw[];
/* Updates a type-0x22 bubble: grows it, damps its sideways speed, raises it and wobbles it
   across the camera's view. Above the water height, or at random just below it, its life is cut
   to 10 frames, and it fades over its last 12. */
void particle_update_bubble(u8 *particle) {
    extern s32 timer_tick_short(u8 *);
    extern void particle_free(u8 *);
    extern s32 rand_below(s32);
    extern f32 vec_length_xy(void *);
    extern void set_vector_length_xy(void *, void *, f32);
    extern void approach_float(f32 *, f32, f32);
    extern f32 angle_add(f32, f32);
    extern f32 fast_sin(f32);
    extern f32 fast_cos(f32);
    u8 *vars = particle + 0x20;
    f32 velocity[4] __attribute__((aligned(16)));
    f32 wobble_bearing, wobble_offset;
    s32 alpha;
    if (timer_tick_short(particle + 0xA)) { particle_free(particle); return; }
    if (*(f32 *)(particle + 0x18) > *(f32 *)(vars + 0x10)) {
        *(s32 *)(vars + 8) = 0;
        if (*(s16 *)(particle + 0xA) > 10) *(s16 *)(particle + 0xA) = 10;
    }
    if (*(f32 *)(particle + 0x18) + 1.0399999618530273f > *(f32 *)(vars + 0x10)) {
        if (rand_below(20) == 0 && *(s16 *)(particle + 0xA) > 10) *(s16 *)(particle + 0xA) = 10;
    }
    if (*(s16 *)(particle + 0xA) < 12) {
        alpha = *(u32 *)(particle + 4) >> 24;
        *(u32 *)(particle + 4) = ((alpha * *(s16 *)(particle + 0xA) / 12) << 24) | (*(u32 *)(particle + 4) & 0xFFFFFF);
    }
    *(f32 *)(particle + 0xC) += 1008.0001220703125f;
    if (*(f32 *)(particle + 0xC) > *(f32 *)(vars + 0xC)) *(f32 *)(particle + 0xC) = *(f32 *)(vars + 0xC);
    velocity[0] = *(f32 *)(vars + 0);
    velocity[1] = *(f32 *)(vars + 4);
    velocity[2] = *(f32 *)(vars + 8);
    set_vector_length_xy(velocity, velocity, vec_length_xy(velocity) * 0.9640000462532043f);
    vec_add_ba(particle + 0x10, particle + 0x10, velocity);
    approach_float(&velocity[2], 0.026000000536441803f, 0.0020000000949949026f);
    *(f32 *)(vars + 4) = velocity[1];
    *(f32 *)(vars + 0) = velocity[0];
    *(f32 *)(vars + 8) = velocity[2];
    *(f32 *)(vars + 0x14) = angle_add(*(f32 *)(vars + 0x14), *(f32 *)(vars + 0x18));
    wobble_bearing = angle_add(camera_position_yaw[0], 1.5707963705062866f);
    wobble_offset = fast_sin(*(f32 *)(vars + 0x14)) * *(f32 *)(vars + 0x1C);
    velocity[0] = fast_cos(wobble_bearing) * wobble_offset;
    velocity[1] = fast_sin(wobble_bearing) * wobble_offset;
    velocity[2] = 0.0f;
    vec_add_ab(particle + 0x10, particle + 0x10, velocity);
}
/* localdecomp:end func_L01_00468828 */

/* localdecomp:start func_L01_00468A68 */
typedef int Q_00468A68 __attribute__((mode(TI)));
extern u8 *particle_falling_textures[];

/* Spawns a type-0x23 falling particle at a position with a velocity; mode picks what ends it and
   life is its frame count before it fades. Returns it, or 0 if the pool is full. */
u8 *particle_spawn_falling(Q_00468A68 *position, Q_00468A68 *velocity, s32 mode, s32 life) {
    extern u8 *particle_alloc(s32);
    extern f32 rand_range(f32 low, f32 high);
    u8 *particle = particle_alloc(0x23);
    u8 *vars;

    if (particle != 0) {
        vars = particle + 0x20;
        *(Q_00468A68 *)(particle + 0x10) = *position;
        particle[1] = 0;
        *(u32 *)(particle + 4) = 0x80808080;
        particle[9] = 0x12;
        particle[3] = 0x44;
        *(f32 *)(particle + 0xC) = rand_range(10500.0f, 16800.0f);
        particle[2] = *particle_falling_textures[0];
        *(Q_00468A68 *)(particle + 0x20) = *velocity;
        *(s32 *)(vars + 0x14) = life;
        *(s32 *)(vars + 0x10) = mode;
        *(f32 *)(vars + 0x18) = *(f32 *)(particle + 0x18);
        if (mode == 2) {
            *(s32 *)(vars + 0x18) = 0;
        }
        *(f32 *)(vars + 0x1C) = rand_range(0.0042000003f, 0.0072000003f);
    }
    return particle;
}
/* localdecomp:end func_L01_00468A68 */

/* localdecomp:start func_L01_00468B70 */
extern f32 hero_water_height[];
extern s32 D_L01_001D7BE4;
extern u8 coll_hit_point_l01[];
typedef struct { u8 pad[0x20]; vu0_v4 pos; } Hit_00468B70;
extern Hit_00468B70 coll_result[];
/* Updates a type-0x23 falling particle: moves it under gravity and, by mode, ends it on the
   world or at the water height with a ripple or splash. When its life runs out or it sinks below
   its floor it fades out. */
void particle_update_falling(u8 *particle) {
    extern s32 coll_line(void *, void *, s32, s32, s32);
    extern s32 collision_hit_material(void);
    extern void particle_spawn_ripple(void *, f32, s32, f32, s32);
    extern void particle_spawn_drifting_puff(void *, s32, f32, f32);
    vu0_q next_position;
    u8 *vars=particle+0x20;
    s32 mode=*(s32 *)(vars+0x10);
    if (mode==0) {
        vec_add_ab(particle+0x10,particle+0x10,particle+0x20);
        goto update;
    } else if (mode==1) {
        vec_add_ab(&next_position,particle+0x10,particle+0x20);
        if (coll_line(particle+0x10,&next_position,2,0,0)) {
            if (!collision_hit_material()) particle_spawn_ripple(coll_hit_point_l01,0.2f,D_L01_001D7BE4,5250.0f,-1);
            goto destroy;
        }
        goto moved;
    } else if (mode==3) {
        vec_add_ab(particle+0x10,particle+0x10,particle+0x20);
        if (*(f32 *)(particle+0x18)<hero_water_height[0]) {
            s32 texture=D_L01_001D7BE4;
            *(f32 *)(particle+0x18)=hero_water_height[0];
            particle_spawn_ripple(particle+0x10,0.2f,texture,5250.0f,-1);
            goto destroy;
        }
        goto update;
    } else {
        vec_add_ab(&next_position,particle+0x10,particle+0x20);
        if (coll_line(particle+0x10,&next_position,2,0,0)) {
            if (collision_hit_material()) {
                Hit_00468B70 *hit=coll_result;
                hit->pos.z+=0.05f;
                particle_spawn_drifting_puff(&hit->pos,-1,0.25f,3150.0f);
            }
            goto destroy;
        }
        goto moved;
    }
    goto update;
destroy:
    particle_free(particle);
    return;
moved:
    *(vu0_q *)(particle+0x10)=next_position;
update:
    *(f32 *)(vars+8)-=*(f32 *)(vars+0x1C);
    particle[8]+=2;
    if (--*(s32 *)(vars+0x14)<=0 || *(f32 *)(particle+0x18)<*(f32 *)(vars+0x18)) {
        s32 rgba=*(s32 *)(particle+4)+0xF0000000;
        *(s32 *)(particle+4)=rgba;
        if (rgba<0) {
            particle_free(particle);
        }
    }
}
/* localdecomp:end func_L01_00468B70 */

/* localdecomp:start func_L01_00468D98 */
extern vu0_v4 camera_position;
/* Updates a pulsing glow placed just camera-side of its anchor: its color follows the sine of a
   phase above a threshold. It is freed when its owner's flag clears, or after its time ends once
   the pulse is low. */
void particle_update_pulsing_glow(u8 *particle) {
    extern f32 vec_length(f32 *);
    extern void vec_set_length(void *, void *, f32);
    extern void vec_scale(f32 *, f32 *, f32);
    extern f32 angle_add(f32, f32);
    extern f32 fast_sin(f32);
    extern s32 timer_tick_short(u8 *);
    extern void particle_free(u8 *);
    extern s32 func_L01_00447470_00468D98(s32, s32, f32);
    vu0_v4 toward_camera;
    u8 *vars = particle + 0x20;
    f32 pulse;
    vec_sub_ab(&toward_camera, &camera_position, particle + 0x30);
    if (vec_length(&toward_camera.x) > 1.0f) {
        vec_set_length(&toward_camera.x, &toward_camera.x, 0.25f);
    } else {
        vec_scale(&toward_camera.x, &toward_camera.x, 0.25f);
    }
    vec_add_ab(particle + 0x10, vars + 0x10, &toward_camera);
    *(f32 *)(vars + 4) = angle_add(*(f32 *)(vars + 4), *(f32 *)(vars + 0x1C));
    pulse = fast_sin(*(f32 *)(vars + 4));
    if (timer_tick_short(particle + 0xA)) {
        if (pulse < *(f32 *)(vars + 8) || pulse < -0.9f) goto kill;
    }
    if (**(s32 **)vars == 0) {
kill:
        **(s32 **)vars = 0;
        particle_free(particle);
        return;
    }
    if (*(f32 *)(vars + 8) < pulse) {
        *(s32 *)(particle + 4) = func_L01_00447470_00468D98(0, *(s32 *)(vars + 0xC),
            (pulse - *(f32 *)(vars + 8)) / (1.0f - *(f32 *)(vars + 8)));
    } else {
        *(s32 *)(particle + 4) = 0;
    }
}
/* localdecomp:end func_L01_00468D98 */

LINKER_REMNANT("asm/levels", func_L01_00468F00);

/* localdecomp:start func_L01_00468F08 */
#include "vu0.h"
extern vu0_v4 camera_position;
/* Updates a glow placed just camera-side of its anchor, fading its color up and then back down
   around the middle of its life, and frees it when the timer ends. */
void particle_update_fade_in_out_glow(u8 *particle) {
    extern s32 timer_tick_short(u8 *);
    extern void particle_free(u8 *);
    extern f32 vec_length(void *);
    extern void vec_set_length(void *, void *, f32);
    extern void vec_scale(void *, void *, f32);
    extern s32 func_L01_00447470_00468F08(s32, s32, f32);
    extern s32 abs(s32);
    vu0_v4 toward_camera;
    u8 *vars = particle + 0x20;
    s32 half_life;
    if (timer_tick_short(particle + 0xA)) {
        particle_free(particle);
        return;
    }
    vec_sub_ba(&toward_camera, &camera_position, vars);
    if (vec_length(&toward_camera) > 5.0f) {
        vec_set_length(&toward_camera, &toward_camera, 1.25f);
    } else {
        vec_scale(&toward_camera, &toward_camera, 0.25f);
    }
    vec_add_ab(particle + 0x10, vars, &toward_camera);
    half_life = *(s32 *)(vars + 0x14);
    *(s32 *)(particle + 4) = func_L01_00447470_00468F08(0, *(s32 *)(vars + 0x10), (f32)(half_life - abs(*(s16 *)(particle + 0xA) - half_life)) / (f32)half_life);
}
/* localdecomp:end func_L01_00468F08 */

LINKER_REMNANT("asm/levels", func_L01_00469010);

/* localdecomp:start func_L01_00469018 */
#include "vu0.h"
/* Updates a fading puff: grows and spins it, takes 0.012 off its alpha each frame and moves it
   with velocity damped to 0.976. It is freed when its life or alpha runs out. */
void particle_update_fading_puff(u8 *particle) {
    extern s32 timer_tick_short(u8 *);
    extern void particle_free(u8 *);
    extern void vec_scale(void *, void *, f32);
    u8 *vars = particle + 0x20;
    if (timer_tick_short(particle + 0xA)) goto destroy;
    *(f32 *)(particle + 0xC) += *(f32 *)(vars + 0x10);
    particle[8]++;
    *(f32 *)(vars + 0x14) -= 0.012f;
    *(f32 *)(vars + 0x14) = *(f32 *)(vars + 0x14) < 0.0f ? 0.0f : *(f32 *)(vars + 0x14);
    *(u32 *)(particle + 4) &= 0xFFFFFF;
    *(u32 *)(particle + 4) |= (s32)(*(f32 *)(vars + 0x14) * 255.0f) << 24;
    if (*(f32 *)(vars + 0x14) <= 0.0f) {
destroy:
        particle_free(particle);
    } else {
        vec_add_ab(particle + 0x10, particle + 0x10, particle + 0x20);
        vec_scale(vars, vars, 0.976f);
    }
}
/* localdecomp:end func_L01_00469018 */

LINKER_REMNANT("asm/levels", func_L01_00469128);

/* localdecomp:start func_L01_00469130 */
#include "vu0.h"
__asm__(".extern D_L01_001D7F24, 4");
__asm__(".extern D_L01_001D7F20, 4");
__asm__(".extern D_L01_001D7F2C, 1");
__asm__(".extern D_L01_001D7F28, 4");
extern s32 particle_moby_glow_rgba __attribute__((section(".sdata")));
extern f32 particle_moby_glow_size __attribute__((section(".sdata")));
extern u8 particle_moby_glow_spin_step __attribute__((section(".sdata")));
extern f32 particle_moby_glow_camera_pull __attribute__((section(".sdata")));
extern vu0_v4 camera_position;
extern u8 *particle_moby_glow_textures[];
typedef struct {
    u8 type, flags, texture, render;
    s32 rgba;
    u8 spin, render2;
    s16 life;
    f32 size;
    vu0_v4 position;
} MobyAnimGlowParticle;
/* Updates a glow held on a moby, just camera-side of it, with color and size from tuning globals
   and a looping animated texture. It is freed when its life is 0. */
void particle_update_moby_anim_glow(u8 *particle) {
    extern void vec_set_length(void *, void *, f32);
    vu0_v4 toward_camera;
    MobyAnimGlowParticle *sprite = (MobyAnimGlowParticle *)particle;
    u8 *vars = particle + 0x20;
    sprite->rgba = particle_moby_glow_rgba;
    sprite->size = particle_moby_glow_size;
    sprite->spin += particle_moby_glow_spin_step;
    vec_sub_ba(&toward_camera, *(u8 **)(vars + 4) + 0x10, &camera_position);
    vec_set_length(&toward_camera, &toward_camera, particle_moby_glow_camera_pull);
    vec_add_ba(particle + 0x10, *(u8 **)(vars + 4) + 0x10, &toward_camera);
    sprite->texture = particle_moby_glow_textures[0][*(s32 *)(vars + 8) / 2];
    if (++*(s32 *)(vars + 8) >= 31) *(s32 *)(vars + 8) = 0;
    if (sprite->life == 0) particle_free(particle);
}
/* localdecomp:end func_L01_00469130 */

/* localdecomp:start func_L01_00469210 */
#include "vu0.h"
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
    vu0_q position;                /* 0x10 */
} ScaledSmokeParticle;
typedef struct {
    vu0_q velocity;                /* 0x20 */
    f32 spin_phase;                /* 0x30 */
    s16 age;                       /* 0x34 */
    s16 settled_frames;            /* 0x36 */
    u8 flags;                      /* 0x38 */
    u8 scale;                      /* 0x39 */
    u8 pad3A[2];
    s32 skip_moby;                     /* 0x3C */
} ScaledSmokeVars;
extern u8 *particle_split_smoke_textures[];
extern u8 *particle_alloc(s32);
extern u32 colour_from_floats(f32, f32, f32, f32);
extern f32 rand_angle(void);
extern u8 func_0013D3E0(void);
extern f32 rand_range(f32, f32);

/* Spawns a type-0x28 puff of grey translucent smoke at a position with a velocity, sized by
   scale; flags steer how its update moves and collides it, and skip_moby is left out of its
   collision tests. Returns it, or 0 if the pool is full. */
u8 *particle_spawn_scaled_smoke(vu0_q *position, vu0_q *velocity, u8 flags, s32 skip_moby, u8 scale, s32 render) {
    ScaledSmokeParticle *particle = (ScaledSmokeParticle *)particle_alloc(0x28);
    ScaledSmokeVars *vars;
    if (particle) {
        particle->position = *position;
        vars = (ScaledSmokeVars *)((u8 *)particle + 0x20);
        vars->velocity = *velocity;
        particle->rgba = colour_from_floats(0.7f, 0.7f, 0.7f, 0.08f);
        particle->flags = 0;
        particle->render2 = ((render >> 5) << 4) + 4;
        particle->render = 0x44;
        vars->spin_phase = rand_angle();
        particle->spin = (s32)(vars->spin_phase * 256.0f);
        particle->texture = particle_split_smoke_textures[0][func_0013D3E0() & 7];
        vars->scale = scale;
        vars->flags = flags;
        vars->age = 0;
        vars->settled_frames = 0;
        if (flags < 5) {
            particle->size = rand_range((vars->scale * 0.03125f) * 21000.0f, (vars->scale * 0.03125f) * 30000.0f);
            particle->life = 15 - ((s32 (*)(void))func_0013D3E0)() % 12;
        } else {
            particle->size = (vars->scale * 0.03125f) * 30000.0f;
            particle->life = 15;
        }
        vars->skip_moby = skip_moby;
    }
    return (u8 *)particle;
}
/* localdecomp:end func_L01_00469210 */

/* localdecomp:start func_L01_004693D8 */
#include "vu0.h"
typedef struct { vu0_v4 velocity; f32 spin_phase; s16 age; s16 settled_frames; u8 flags; u8 scale; u8 pad1A[2]; s32 skip_moby; } Motion_004693D8;
typedef struct { u8 pad0[2]; u8 texture; u8 pad3; u32 rgba; u8 spin; u8 pad9; s16 life; f32 size; vu0_v4 pos; Motion_004693D8 motion; } SplittingSmokeParticle;
typedef struct { vu0_v4 v; s32 x10; s32 x14; s32 x18; f32 x1C; s32 x20; } SmokeCollQuery;

extern u8 *particle_split_smoke_textures[];
extern vu0_v4 coll_hit_point_l01_004693D8[];
extern s32 timer_tick_short(u8 *);
extern void particle_free(u8 *);
extern f32 rand_range(f32, f32);
extern void vec_scale(void *, void *, f32);
extern void vec_set_length(void *, void *, f32);
extern void vec_reflect(void *, void *, void *);
extern u8 *particle_spawn_scaled_smoke(vu0_q *, vu0_q *, u8, s32, u8, s32);
extern s32 coll_line(void *, void *, s32, s32, void *);

/* Updates a type-0x28 smoke puff: when its timer ends it breaks into two, and on hitting the
   world it settles on the surface. A settled puff shrinks until it is freed; until then it
   grows. */
void particle_update_splitting_smoke(SplittingSmokeParticle *particle)
{
    Motion_004693D8 *vars = &particle->motion;
    vu0_v4 next_position, prev_position;
    SmokeCollQuery collision;
    vu0_v4 normal_step;
    SplittingSmokeParticle *child;
    f32 spread, neg_spread, alpha, s, lo, hi, spin_direction;
    s32 hit;
    u8 flags;
    u8 *textures;

    if (particle->life != 0 && timer_tick_short((u8 *)&particle->life)) {
        vars->flags |= 0x88;
        spread = particle->size / ((f32)vars->scale * 0.03125f * 900000.0f);
        particle->size *= 0.8f;
        vec_scale(&next_position, vars, rand_range(0.5f, 0.7f));
        neg_spread = -spread;
        prev_position.x = particle->pos.x + rand_range(neg_spread, spread);
        prev_position.y = particle->pos.y + rand_range(neg_spread, spread);
        prev_position.z = particle->pos.z + rand_range(neg_spread, spread);
        next_position.x += rand_range(-vars->velocity.x * 0.2f, vars->velocity.x * 0.2f);
        next_position.y += rand_range(-vars->velocity.y * 0.2f, vars->velocity.y * 0.2f);
        next_position.z += rand_range(-vars->velocity.z * 0.2f, 0.0f);
        child = (SplittingSmokeParticle *)particle_spawn_scaled_smoke((vu0_q *)&prev_position, (vu0_q *)&next_position, (vars->flags & 0x10) | 0x88, vars->skip_moby, vars->scale, 0x80);
        if (child) {
            child->life = 2;
            child->size = particle->size;
        }
        vec_scale(vars, vars, rand_range(0.5f, 0.7f));
        vars->velocity.x += rand_range(-vars->velocity.x * 0.2f, vars->velocity.x * 0.2f);
        vars->velocity.y += rand_range(-vars->velocity.y * 0.2f, vars->velocity.y * 0.2f);
        vars->velocity.z += rand_range(-vars->velocity.z * 0.2f, 0.0f);
        particle->pos.x += rand_range(neg_spread, spread);
        particle->pos.y += rand_range(neg_spread, spread);
        particle->pos.z += rand_range(neg_spread, spread);
    }
    hit = 0;
    textures = particle_split_smoke_textures[0];
    { s32 frame = particle->texture - textures[0];
    particle->texture = textures[(particle->life + vars->settled_frames + frame) & 7]; }
    vec_add_ab(&next_position, &particle->pos, vars);
    if (vars->age > 2) {
        vec_sub_ab(&prev_position, &particle->pos, vars);
    } else {
        prev_position = particle->pos;
    }
    vec_scale(&collision, &collision, 0.01f);
    flags = vars->flags;
    if (flags & 8) {
        if (!(particle->rgba & 0xFF000000)) goto kill;
        vars->flags = flags | 8;
        if (!(vars->flags & 0x10)) hit = coll_line(&prev_position, &next_position, 4, vars->skip_moby, 0) != 0;
    } else {
        collision.x10 = vars->skip_moby;
        collision.x14 = 0x10001;
        collision.x1C = 1.0f;
        collision.v = vars->velocity;
        if (flags & 0x40) qzero(&collision.v);
        collision.x20 = 1;
        if (!(flags & 0x10)) hit = coll_line(&prev_position, &next_position, 0, vars->skip_moby, &collision) != 0;
    }
    if (hit) {
        vec_set_length(&normal_step, &coll_hit_point_l01_004693D8[2], 1.0f);
        vec_reflect(vars, vars, &coll_hit_point_l01_004693D8[2]);
        vec_scale(vars, vars, 0.02f);
        vec_set_length(&normal_step, &coll_hit_point_l01_004693D8[2], 0.055f);
        vec_add_ab(&particle->pos, &coll_hit_point_l01_004693D8[0], &normal_step);
        if (particle->size < 200000.0f && !(vars->flags & 8)) particle->size += particle->size;
        vars->flags |= 8;
    } else {
        particle->pos = next_position;
    }
    if (vars->flags & 8) {
        vars->settled_frames++;
        particle->size -= ((f32)vars->scale * 0.03125f * 270000.0f - (f32)vars->scale * 0.03125f * 30000.0f) / 15.0f * 1.2f * 1.25f;
        if (particle->size <= 0.0f) {
        kill:
            particle_free((u8 *)particle);
            return;
        }
    } else {
        particle->size += ((f32)vars->scale * 0.03125f * 270000.0f - (f32)vars->scale * 0.03125f * 30000.0f) / 15.0f * 1.2f;
    }
    alpha = (f32)vars->age / 15.0f * 0.0064000003f + 0.08f;
    if (alpha < 0.0f) alpha = 0.0f;
    if (0.08f < alpha) alpha = 0.08f;
    if (vars->flags & 8) alpha /= (f32)vars->settled_frames / 7.0f + 1.0f;
    particle->rgba = (particle->rgba & 0xFFFFFF) | ((s32)(alpha * 256.0f) << 24);
    vars->velocity.z += 0.011520001f;
    if (vars->age > 21 || (vars->flags & 8)) {
        vars->velocity.x *= 0.95f;
        vars->velocity.y *= 0.95f;
    }
    { u8 flags_now = vars->flags;
    spin_direction = -1.0f;
    if (flags_now & 1) spin_direction = 1.0f;
    if (flags_now & 8) {
        vars->velocity.z += 0.011520001f;
        vars->spin_phase += spin_direction * -0.012f / (f32)vars->settled_frames;
    } else {
        vars->spin_phase += spin_direction * -0.012f;
    } }
    if (1.0f < vars->spin_phase) vars->spin_phase -= 1.0f;
    if (vars->spin_phase < 0.0f) vars->spin_phase += 1.0f;
    particle->spin = (s32)(vars->spin_phase * 256.0f);
}
/* localdecomp:end func_L01_004693D8 */

/* localdecomp:start func_L01_00469BD0 */
extern void particle_free(u8 *);
extern s32 timer_tick_short(u8 *);
typedef struct { u8 pad[0xA]; s16 h; } S_466558;

/* Frees the particle when its frame timer runs out; a timer of -1 never does. */
void particle_update_expire_unless_permanent(S_466558 *particle) {
    if (particle->h != -1 && ((s32 (*)(s16 *))timer_tick_short)(&particle->h) != 0) {
        ((void (*)(S_466558 *))particle_free)(particle);
    }
}
/* localdecomp:end func_L01_00469BD0 */

/* localdecomp:start func_L01_00469C18 */
typedef int Q_00469C18 __attribute__((mode(TI)));
typedef struct {
    Q_00469C18 velocity;
    f32 spin_phase;
    s16 age, settled_frames;
    u8 flags;
    u8 pad[3];
    s32 skip_moby;
} FadingSmokeVars;
extern u8 *particle_split_smoke_textures[];

static __inline__ s32 remainder_00469C18(s32 value, s32 divisor) {
    return value % divisor;
}
/* Spawns a type-0x2A puff of grey translucent smoke at a position with a velocity; flags steer
   how its update treats it, and skip_moby is left out of its collision tests. Returns it, or 0
   if the pool is full. */
u8 *particle_spawn_fading_split_smoke(Q_00469C18 *position, Q_00469C18 *velocity, u8 flags, s32 skip_moby) {
    extern u8 *particle_alloc(s32);
    extern u32 colour_from_floats(f32, f32, f32, f32);
    extern f32 rand_range(f32, f32);
    extern u8 func_0013D3E0(void);
    u8 *particle = particle_alloc(42);
    FadingSmokeVars *vars;
    if (particle != 0) {
        *(Q_00469C18 *)(particle + 0x10) = *position;
        vars = (FadingSmokeVars *)(particle + 0x20);
        *(Q_00469C18 *)(particle + 0x20) = *velocity;
        *(u32 *)(particle + 4) = colour_from_floats(0.7f, 0.7f, 0.7f, 0.08f);
        particle[1] = 0;
        particle[9] = 0x44;
        particle[3] = 0x44;
        vars->spin_phase = rand_range(0.0f, 1.0f);
        particle[8] = (s32)(vars->spin_phase * 256.0f);
        particle[2] = particle_split_smoke_textures[0][func_0013D3E0() & 7];
        vars->flags = flags;
        vars->age = 0;
        vars->settled_frames = 0;
        if (flags < 5) {
            *(f32 *)(particle + 0xC) = rand_range(7000.0f, 10000.0f);
            *(s16 *)(particle + 0xA) = 15 - remainder_00469C18(func_0013D3E0(), 12);
        } else {
            *(s16 *)(particle + 0xA) = 15;
            *(f32 *)(particle + 0xC) = 10000.0f;
        }
        vars->skip_moby = skip_moby;
    }
    return particle;
}
/* localdecomp:end func_L01_00469C18 */

/* localdecomp:start func_L01_00469D88 */
#include "vu0.h"
typedef struct { vu0_v4 velocity; f32 spin_phase; s16 age; s16 settled_frames; u8 flags; u8 scale; u8 pad1A[2]; s32 skip_moby; } Motion_00469D88;
typedef struct { u8 pad0[2]; u8 texture; u8 pad3; u32 rgba; u8 spin; u8 pad9; s16 life; f32 size; vu0_v4 pos; Motion_00469D88 motion; } FadingSmokeParticle;
typedef struct { vu0_v4 v; s32 x10; s32 x14; s32 x18; f32 x1C; s32 x20; } Coll_00469D88;

extern u8 *particle_split_smoke_textures[];
extern s32 timer_tick_short(u8 *);
extern void particle_free(u8 *);
extern f32 rand_range(f32, f32);
extern void vec_scale(void *, void *, f32);
extern u8 *particle_spawn_fading_split_smoke(vu0_q *, vu0_q *, u8, s32);
extern s32 rand_below(s32);
extern s32 coll_line(void *, void *, s32, s32, void *);

/* Updates a type-0x2A smoke puff: when its timer ends it throws off a child puff, and it may
   stop where it meets the world. A stopped puff shrinks until it is freed; until then it grows. */
/* The scratch c is read by `vec_scale` before any field is set (retail's own uninitialised
 * read): the same as rac2 src/pal/game/002C19C0-flags.c part_update_fading_split_spark_pal,
 * whose FastVecScale(&c, &c, 0.01f) is the precedent. */
void particle_update_fading_split_smoke(FadingSmokeParticle *particle)
{
    Motion_00469D88 *vars = &particle->motion;
    vu0_v4 next_position, prev_position;
    Coll_00469D88 c;
    FadingSmokeParticle *child;
    f32 spread, neg_spread, alpha, s, lo, hi, spin_direction;
    s32 hit;
    u8 flags;
    u8 *textures;

    if (particle->life != 0 && timer_tick_short((u8 *)&particle->life)) {
        vars->flags |= 0x88;
        spread = particle->size / 900000.0f;
        particle->size *= 0.8f;
        vec_scale(&next_position, vars, rand_range(0.5f, 0.7f));
        neg_spread = -spread;
        prev_position.x = particle->pos.x + rand_range(neg_spread, spread);
        prev_position.y = particle->pos.y + rand_range(neg_spread, spread);
        prev_position.z = particle->pos.z + rand_range(neg_spread, spread);
        next_position.x += rand_range(-vars->velocity.x * 0.2f, vars->velocity.x * 0.2f);
        next_position.y += rand_range(-vars->velocity.y * 0.2f, vars->velocity.y * 0.2f);
        next_position.z += rand_range(-vars->velocity.z * 0.2f, 0.0f);
        child = (FadingSmokeParticle *)particle_spawn_fading_split_smoke((vu0_q *)&prev_position, (vu0_q *)&next_position, (vars->flags & 0x10) | 0x88, vars->skip_moby);
        if (child) {
            child->life = 2;
            child->size = particle->size;
        }
        vec_scale(vars, vars, rand_range(0.5f, 0.7f));
        vars->velocity.x += rand_range(-vars->velocity.x * 0.2f, vars->velocity.x * 0.2f);
        vars->velocity.y += rand_range(-vars->velocity.y * 0.2f, vars->velocity.y * 0.2f);
        vars->velocity.z += rand_range(-vars->velocity.z * 0.2f, 0.0f);
        particle->pos.x += rand_range(neg_spread, spread);
        particle->pos.y += rand_range(neg_spread, spread);
        particle->pos.z += rand_range(neg_spread, spread);
    }
    hit = 0;
    textures = particle_split_smoke_textures[0];
    { s32 frame = particle->texture - textures[0];
    particle->texture = textures[(particle->life + vars->settled_frames + frame) & 7]; }
    vec_add_ab(&next_position, &particle->pos, vars);
    if (vars->age > 2) {
        vec_sub_ab(&prev_position, &particle->pos, vars);
    } else {
        prev_position = particle->pos;
    }
    vec_scale(&c, &c, 0.01f);
    flags = vars->flags;
    if (flags & 8) {
        if (!(particle->rgba & 0xFF000000)) goto kill;
        vars->flags = flags | 8;
        if (!rand_below(3) && !(vars->flags & 0x10)) hit = coll_line(&prev_position, &next_position, 0, vars->skip_moby, 0) != 0;
    } else {
        c.x10 = vars->skip_moby;
        c.x1C = 1.0f;
        c.v = vars->velocity;
        c.x14 = 1;
        c.x20 = 1;
        if (!rand_below(3) && !(vars->flags & 0x10)) hit = coll_line(&prev_position, &next_position, 0, vars->skip_moby, &c) != 0;
    }
    if (hit) vars->flags |= 8;
    else particle->pos = next_position;
    if (vars->flags & 8) {
        vars->settled_frames++;
        particle->size -= 26000.002f;
        if (particle->size <= 0.0f) {
        kill:
            particle_free((u8 *)particle);
            return;
        }
    } else {
        particle->size += 20800.002f;
    }
    alpha = (f32)vars->age / 15.0f * 0.0064000003f + 0.08f;
    if (alpha < 0.0f) alpha = 0.0f;
    if (0.08f < alpha) alpha = 0.08f;
    if (vars->flags & 8) alpha /= (f32)vars->settled_frames / 7.0f + 1.0f;
    particle->rgba = (particle->rgba & 0xFFFFFF) | ((s32)(alpha * 256.0f) << 24);
    vars->velocity.z += 0.011520001f;
    if (vars->age > 21 || (vars->flags & 8)) {
        vars->velocity.x *= 0.95f;
        vars->velocity.y *= 0.95f;
    }
    { u8 flags_now = vars->flags;
    spin_direction = -1.0f;
    if (flags_now & 1) spin_direction = 1.0f;
    if (flags_now & 8) {
        vars->velocity.z += 0.011520001f;
        vars->spin_phase += spin_direction * -0.012f / (f32)vars->settled_frames;
    } else {
        vars->spin_phase += spin_direction * -0.012f;
    } }
    if (1.0f < vars->spin_phase) vars->spin_phase -= 1.0f;
    if (vars->spin_phase < 0.0f) vars->spin_phase += 1.0f;
    particle->spin = (s32)(vars->spin_phase * 256.0f);
}
/* localdecomp:end func_L01_00469D88 */

LINKER_REMNANT("asm/levels", func_L01_0046A428);

/* localdecomp:start func_L01_0046A430 */
#include "vu0.h"
/* Updates a particle that drifts upward: spins it, rebuilds its color from the stored channels,
   fades its alpha in over 25 frames and out over the rest of its life, then frees it. */
void particle_update_rising_fade(u8 *particle)
{
    extern void particle_free(u8 *);
    u8 *vars = particle + 0x20;
    s32 age, life;
    f32 ratio, blue_value, red_value, green_value, total;
    u8 green_byte, red_byte, blue_byte, alpha;
    ++*(s16 *)(particle + 0xA);
    age = *(s16 *)(particle + 0xA);
    life = *(s16 *)(vars + 0x18);
    if (age > life) {
        particle_free(particle);
        return;
    }
    total = life;
    ratio = (f32)age / total;
    ratio = 1.0f - ratio;
    red_value = vars[0x14] + -0.001f * ratio;
    green_value = vars[0x15] + -0.0011f * ratio;
    blue_value = vars[0x16] + -0.00111f * ratio;
    blue_byte = blue_value;
    red_byte = red_value;
    green_byte = green_value;
    if (age < 25) {
        ratio = (f32)age / 25.0f;
        alpha = vars[0x17] * ratio;
    } else {
        ratio = (f32)(age - 25) / (f32)(life - 25);
        ratio = 1.0f - ratio;
        alpha = vars[0x17] * ratio;
    }
    *(u32 *)(particle + 4) = (alpha << 24) | (blue_byte << 16) | (green_byte << 8) | red_byte;
    particle[8]++;
    vec_add_ab(particle + 0x10, particle + 0x10, vars);
    *(f32 *)(vars + 8) += 0.0007200000691227615f;
}
/* localdecomp:end func_L01_0046A430 */

/* localdecomp:start func_L01_0046A610 */
typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) Vec_46A610;
typedef struct {
    f32 velocity[3];               /* 0x20 */
    f32 gravity;                   /* 0x2C */
    u8 spin_step;                  /* 0x30: a frame, x 1.2 for 50 Hz */
    u8 rgb[3];                     /* 0x31: the colour it starts from */
    f32 size_step;                 /* 0x34: a frame, x 1.2 */
    f32 drag;                      /* 0x38: velocity kept a frame, 1.0 for none */
    s16 life_start;                /* 0x3C */
    s16 alpha_start;               /* 0x3E */
} EmberVars;
typedef struct {
    u8 type;                       /* 0x00 */
    s8 flags;                      /* 0x01 */
    u8 texture;                    /* 0x02 */
    u8 render;                     /* 0x03 */
    u32 rgba;                      /* 0x04 */
    u8 spin;                       /* 0x08 */
    u8 render2;                    /* 0x09 */
    s16 life;                      /* 0x0A */
    f32 size;                      /* 0x0C: world units x 210000 */
    Vec_46A610 position;           /* 0x10 */
    EmberVars ember;            /* 0x20 */
} EmberParticle;

extern u8 *particle_ember_textures[];
extern u8 *particle_alloc(s32);
extern s32 rand_below(s32);

/* particle_spawn_ember: a type 0x2C particle, an ember or spark that fades to nothing over its
 * life, grows a set step a frame, keeps drag of its velocity and falls by gravity; the per-frame
 * rates are scaled by 1.2 for PAL's 50 Hz. */
EmberParticle *particle_spawn_ember(Vec_46A610 *position, f32 *velocity, s32 life, s32 alpha, s32 rgb, s32 spin_step,
                                   f32 size, f32 size_step, f32 drag, f32 gravity, f32 w) {
    EmberParticle *particle = (EmberParticle *)particle_alloc(0x2C);

    if (particle != 0) {
        EmberVars *ember;

        particle->position = *position;
        particle->size = size;
        particle->position.w = w;
        particle->flags = 0;
        particle->rgba = (alpha << 24) | rgb;
        particle->render2 = 0x44;
        particle->render = 0x48;
        particle->spin = rand_below(0xFF);
        particle->texture = *particle_ember_textures[0];
        particle->life = life;
        ember = &particle->ember;
        ember->velocity[0] = velocity[0];
        ember->velocity[1] = velocity[1];
        ember->velocity[2] = velocity[2];
        ember->spin_step = spin_step * 1.2f;
        ember->size_step = size_step * 1.2f;
        ember->drag = (drag - 1.0f) * 1.2f + 1.0f;
        ember->rgb[0] = rgb;
        ember->rgb[1] = rgb >> 8;
        ember->rgb[2] = rgb >> 16;
        ember->life_start = life;
        ember->alpha_start = alpha;
        ember->gravity = gravity;
    }
    return particle;
}
/* localdecomp:end func_L01_0046A610 */

/* localdecomp:start func_L01_0046A798 */
#include "vu0.h"
extern f32 hero_gravity_down[];
/* Updates a type-0x2C ember: fades it over its life, moves it with drag and gravity along the
   hero's down direction, and spins and resizes it by its per-frame steps. */
void particle_update_ember(u8 *particle) {
    extern s32 timer_tick_short(u8 *);
    extern void particle_free(u8 *);
    extern void vec_copy_unless_flag(void *, void *);
    extern void vec_scale(void *, void *, f32);
    u8 *vars;
    f32 life_left;
    f32 velocity[4] __attribute__((aligned(16)));
    f32 fall[4] __attribute__((aligned(16)));
    if (timer_tick_short(particle + 10)) {
        particle_free(particle);
        return;
    }
    vars = particle + 0x20;
    life_left = (f32)*(s16 *)(particle + 10) / (f32)*(s16 *)(vars + 0x1C);
    *(u32 *)(particle + 4) = ((s32)((f32)*(s16 *)(vars + 0x1E) * life_left) << 24) | (vars[0x13] << 16) | (vars[0x12] << 8) | vars[0x11];
    velocity[0] = *(f32 *)(particle + 0x20);
    velocity[3] = 0.0f;
    velocity[1] = *(f32 *)(vars + 4);
    velocity[2] = *(f32 *)(vars + 8);
    vec_add_ab(particle + 0x10, particle + 0x10, velocity);
    if (*(f32 *)(particle + 0x1C) != 0.0f) {
        if (*(f32 *)(particle + 0x1C) == 2.0f) vec_copy_unless_flag(particle + 0x10, particle + 0x10);
        *(f32 *)(particle + 0x1C) = 2.0f;
    }
    vec_scale(fall, hero_gravity_down, *(f32 *)(vars + 0xC));
    vec_add_ab(velocity, velocity, fall);
    vec_scale(velocity, velocity, *(f32 *)(vars + 0x18));
    *(f32 *)(vars + 0) = velocity[0];
    *(f32 *)(vars + 4) = velocity[1];
    *(f32 *)(vars + 8) = velocity[2];
    particle[8] += vars[0x10];
    *(f32 *)(particle + 0xC) += *(f32 *)(vars + 0x14);
}
/* localdecomp:end func_L01_0046A798 */
