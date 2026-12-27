#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001dfb40.h"
#include "names/levels/single/d_l01_00221098.h"
#include "names/variants/levels/shared/effects/ground_dust_palette_get.h"
#include "pvars/shared_camera.h"
#include "pvars/shared_effects.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/vector.h"
#include "structs/aquatos_records.h"
#include "structs/sound.h"
#include "structs/weapon.h"
#include "structs/effects_types.h"

typedef struct {
    /* 0x00 */ struct Moby *mobys[15];
    /* 0x3C */ s16 count;
    /* 0x3E */ u8 unk_3E[2];
    /* 0x40 */ f32 radius;
    /* 0x44 */ f32 floor_z;
    /* 0x48 */ u8 unk_48;
    /* 0x49 */ u8 unk_49;
    /* 0x4A */ u8 unk_4A;
    /* 0x4B */ u8 unk_4B;
} BurningMobysVars;

extern u8 *moby_spawn(s32,s32);

/* localdecomp:start func_L01_003D7168 */
extern s32 level_current_veldin;
/* Returns the start and end colors for a fire or smoke kind (0 to 4; kinds 3 and 4 differ on
   levels 41, 48 and 51) and, for kinds 1 to 4, sets a flag. */
void explosion_smoke_colors_get(s32 *kind, u32 *start_colour, u32 *end_colour, s32 *flag) {
    switch (*kind) {
    case 0:
        *start_colour = 0x325C66;
        *end_colour = 0x4C6C74;
        break;
    case 1:
        *start_colour = 0x325C66;
        *end_colour = 0x4C6C74;
        *flag = 0;
        break;
    case 2:
        *start_colour = 0x325C66;
        *end_colour = 0x4C6C74;
        *flag = 1;
        break;
    case 3:
        if (level_current_veldin == 41 || level_current_veldin == 51 || level_current_veldin == 48) {
            *start_colour = 0xF0EBEE;
            *end_colour = 0xF0EBEE;
        } else {
            *start_colour = 0x5786AE;
            *end_colour = 0x2E475C;
        }
        *flag = 0;
        break;
    case 4:
        if (level_current_veldin == 41 || level_current_veldin == 51 || level_current_veldin == 48) {
            *start_colour = 0x312B2A;
            *end_colour = 0x312B2A;
        } else {
            *start_colour = 0x15212B;
            *end_colour = 0x192834;
        }
        *flag = 0;
        break;
    }
}
/* localdecomp:end func_L01_003D7168 */

/* localdecomp:start func_L01_003D7288 */
#include "vu0.h"
extern u8 *particle_type_textures_003D7288[];
/* Spawns `count` spinning sprites of color kind `mode` at a position, moving along a direction
   with random extra speed. About one in three is a smaller, faint dark one (kind 4). */
void explosion_smoke_sprites_spawn(struct Moby *moby,void *position,s32 life,s32 count,s32 mode,vu0_v4 *direction,f32 speed,f32 start_size,f32 end_size,f32 gravity,f32 spread) {
    extern s32 rand_below(s32);
    extern s32 rand_int(s32,s32);
    extern f32 rand_range(f32,f32);
    extern void vec_set_length(vu0_v4 *,vu0_v4 *,f32);
    extern void vec_scale(void *,void *,f32);
    extern void explosion_smoke_colors_get(s32 *,u32 *,u32 *,s32 *);
    extern u8 *particle_spawn_spinning_sprite(void *,void *,s32,s32,s32,s32,f32,f32,f32,s32);
    vu0_v4 velocity,axis,temp;
    s32 color1,color2,flag;
    s32 alpha=127;
    s32 smoky;
    s32 color;
    struct ExplosionVars *vars=moby->pvar;
    s32 mask=vars->mask;
    smoky=rand_below(3)==0;
    if(smoky) {mode=4;start_size*=0.7f;end_size*=0.7f;alpha=48;}
    explosion_smoke_colors_get(&mode,&color1,&color2,&flag);
    if(vars->own_gravity==0) vec_set_length(&velocity,direction,speed*0.020000001f);
    else {gravity=0.0f;qzero(&velocity);}
    *(vu0_q *)&axis=0;
    axis.x=1.0f;
    if(count>0) do {
        u8 *particle;
        if(vars->own_gravity==0) {
            vec_scale(&temp,&axis,rand_range(0.2f,spread)*0.020000001f);
            vec_add_ab(&velocity,&temp,&velocity);
        }
        color=rand_below(2)?color2:color1;
        if(smoky) color|=alpha<<24;
        else color|=vars->unk_BC<<24;
        if(moby->state==2) mask=0;
        particle=particle_spawn_spinning_sprite(position,&velocity,life,rand_int(-2,2),color,color&((mask<<24)|0xFFFFFF),start_size*vars->unk_B8*210000.0f,end_size*vars->unk_B8*210000.0f,gravity,0);
        if(particle) {
            particle[2]=smoky?particle_type_textures_003D7288[0x61][4]:particle_type_textures_003D7288[4][0];
            particle[3]=68;
        }
        --count;
    } while(count);
}
/* localdecomp:end func_L01_003D7288 */

/* localdecomp:start func_L01_003D7510 */
#include "vu0.h"
/* Jitters a start position around a point (upward, or along the direction in the other gravity
   mode) and spawns explosion sprites there. */
void explosion_smoke_sprites_scatter(struct Moby *moby,vu0_v4 *centre,s32 life,s32 count,s32 colour_kind,vu0_v4 *direction,
                       f32 speed,f32 start_size,f32 end_size,f32 jitter,f32 height,f32 gravity,f32 speed_spread) {
    extern f32 rand_range(f32,f32);
    extern void rand_direction(void *,f32,f32);
    extern void vec_scale(void *,void *,f32);
    extern void explosion_smoke_sprites_spawn(struct Moby *,void *,s32,s32,s32,vu0_v4 *,f32,f32,f32,f32,f32);
    vu0_v4 position,tmp;
    struct ExplosionVars *vars=moby->pvar;
    qzero(&position);
    if(vars->own_gravity==0) {
        position.x=rand_range(-jitter,jitter);
        position.y=rand_range(-jitter,jitter);
        position.z=rand_range(0.0f,height);
        if(vars->unk_B4&0x80)position.y*=0.26249998807907104f;
    } else {
        rand_direction(&position,-jitter,jitter);
        vec_scale(&tmp,direction,rand_range(0.0f,height));
        vec_add_ab(&position,&tmp,&position);
    }
    vec_add_ba(&position,&position,centre);
    explosion_smoke_sprites_spawn(moby,&position,life,count,colour_kind,direction,speed,start_size,end_size,gravity,speed_spread);
}
/* localdecomp:end func_L01_003D7510 */

/* localdecomp:start func_L01_003D76C0 */
#include "vu0.h"
extern f32 explosion_debris_speed_scale, explosion_debris_scale_min, explosion_debris_scale_max, frame_load;
extern s32 D_L01_001DF444, D_L01_001DF448, D_L01_001DF44C, D_L01_001DF450;
__asm__(".extern D_L01_001DF438,4");
__asm__(".extern D_L01_001DF43C,4");
__asm__(".extern D_L01_001DF440,4");

__asm__(".extern D_L01_001DF444,4");
__asm__(".extern D_L01_001DF448,4");
__asm__(".extern D_L01_001DF44C,4");
__asm__(".extern D_L01_001DF450,4");
/* Throws one debris chunk from a point with a random upward velocity, tinted per level and given
   a random scale. */
void explosion_debris_chunk_throw(struct Moby *moby, vu0_q *origin) {
    extern f32 rand_range(f32, f32);
    extern f32 rand_angle(void);
    extern void dir_from_angles(void *, f32, f32, f32);
    extern void vec_scale(void *, void *, f32);
    extern s32 rand_below(s32);
    extern s32 rand_int(s32, s32);
    extern u8 *debris_spawn(void *,void *,s32,s32,s32,u32,void *,s32,s32,s32,f32,f32);
    vu0_v4 velocity;
    vu0_v4 position;
    union {vu0_v4 temp; DebrisSpawnParams params;} work;
    struct ExplosionVars *vars = moby->pvar;
    struct Moby *particle;
    f32 speed, yaw, tilt, scale;
    u32 color;
    s32 low, cheap;
    *(vu0_q *)&position = *origin;
    speed = rand_range(3.0f, 5.0f) * 0.020000001415610313f * explosion_debris_speed_scale;
    yaw = rand_angle();
    tilt = rand_range(0.4363323152065277f, 0.7853981852531433f);
    dir_from_angles(&velocity, speed, yaw, tilt);
    if (vars->own_gravity == 0) {
        velocity.z = fabs_asm(velocity.z) + rand_range(vars->height * 2.75f, vars->height * 3.75f) * 0.020000001415610313f;
    } else {
        vec_scale(&work.temp, vars, rand_range(vars->height * 2.75f, vars->height * 3.75f) * 0.020000001415610313f);
        vec_add_ab(&velocity, &work.temp, &velocity);
    }
    if (vars->unk_B4 & 0x40) velocity.y *= 0.35f;
    scale = 14.600000381469727f;
    color = 0;
    switch (level_current_veldin) {
    case 32:
        color = rand_below(3) ? 0x96B3B4 : 0x699A9C;
        scale = vars->unk_A8;
        break;
    case 41: color = rand_below(3) ? 0x605129 : 0x5A523E; break;
    case 42: color = rand_below(3) ? 0x263438 : 0x273538; break;
    }
    low = 0;
    work.params = (DebrisSpawnParams){D_L01_001DF444,D_L01_001DF448,D_L01_001DF44C,D_L01_001DF450};
    cheap = 0;
    if (frame_load < 0.8f) {
        low = 1;
        if (!(vars->unk_B4 & 4) && rand_below(3)) cheap = 1;
    }
    particle = debris_spawn(&position, &velocity, rand_int(100,125), cheap, low, color, &work.params, 0, 40, 60, 1.0f, scale);
    if (particle) {
        f32 r = rand_range(explosion_debris_scale_min, explosion_debris_scale_max);
        particle->scale = particle->pclass->scale * r;
    }
}
/* localdecomp:end func_L01_003D76C0 */

/* localdecomp:start func_L01_003D79D0 */
#include "vu0.h"
extern s32 explosion_spark_color_alt;
extern s32 explosion_spark_color;
extern s32 level_current_veldin_003D79D0;
extern u8 *particle_type_textures_003D79D0[];
__asm__(".extern D_L01_001DF454, 4");
__asm__(".extern D_L01_001DF458, 4");
__asm__(".extern D_L01_001D545C_003D79D0, 16");
/* Spawns two sprites flying upward from a point, colored per level. */
void explosion_spark_sprites_spawn(struct Moby *moby, void *position) {
    extern void vec_random_direction_length(void *,f32,f32);
    extern f32 rand_range(f32,f32);
    extern void vec_scale(void *,void *,f32);
    extern s32 rand_below(s32);
    extern s32 rand_int(s32,s32);
    extern u8 *particle_spawn_sprite(void *,void *,s32,s32,s32,s32,s32,f32,f32,f32,s32);
    vu0_v4 velocity, kick;
    s32 i;
    s32 color;
    f32 size, rotation;
    u8 *particle;
    struct ExplosionVars *vars=moby->pvar;
    for(i=1;i>=0;i--) {
        vec_random_direction_length(&velocity,0.020000001f,0.050000004f);
        if(vars->own_gravity==0) {
            velocity.z=fabs_asm(velocity.z)+rand_range(vars->height*3.5f,vars->height*5.25f)*0.020000001f;
        } else {
            vec_scale(&kick,vars,rand_range(vars->height*3.5f,vars->height*5.25f)*0.020000001f);
            vec_add_ab(&velocity,&kick,&velocity);
        }
        rotation=15.6f;
        size=rand_range(0.06f,0.22f);
        color=rand_below(3)?explosion_spark_color:explosion_spark_color_alt;
        switch(level_current_veldin_003D79D0) {
        case 32:
            color=rand_below(3)?0x364E4E:0x688383;
            rotation=vars->unk_A8;
            break;
        case 41: color=rand_below(3)?0x605129:0x5A523E;break;
        case 42: color=rand_below(3)?0x263438:0x273538;break;
        }
        particle=particle_spawn_sprite(position,&velocity,(rand_int(90,150)*5+2)/6,color,-2,127,127,size*210000.0f,size*210000.0f,rotation*0.00040000002f,0);
        if(particle) {
            particle[2]=particle_type_textures_003D79D0[0x61][rand_below(3)+10];
            particle[3]=68;
        }
    }
}
/* localdecomp:end func_L01_003D79D0 */

/* localdecomp:start func_L01_003D7C60 */
__asm__(".extern D_L01_001DF4A4, 4");
extern s32 explosion_first_phase_frames_60hz;
extern s32 explosion_second_phase_frames_60hz;
extern s32 explosion_debris_chance;
extern s32 explosion_center_smoke_chance;
extern s32 explosion_ring_tint_red;
extern s32 explosion_ring_tint_green;
extern s32 explosion_ring_tint_blue;
extern f32 explosion_point_smoke_speed;
extern f32 explosion_point_smoke_start_size;
extern f32 explosion_point_smoke_end_size;
extern f32 explosion_point_smoke_speed_spread;
extern f32 explosion_point_smoke_gravity_scale;
extern f32 explosion_center_smoke_speed;
extern f32 explosion_center_smoke_start_size;
extern f32 explosion_center_smoke_end_size;
extern f32 explosion_center_smoke_speed_spread;
extern f32 explosion_ring_scale_min;
extern f32 explosion_ring_scale_max;
extern f32 explosion_ring_grow;
extern u8 explosion_ring_fade;
__asm__(".extern D_L01_001DF45C, 4");
__asm__(".extern D_L01_001DF460, 4");
__asm__(".extern D_L01_001DF464, 4");
__asm__(".extern D_L01_001DF468, 4");
__asm__(".extern D_L01_001DF46C, 4");
__asm__(".extern D_L01_001DF470, 4");
__asm__(".extern D_L01_001DF474, 4");
__asm__(".extern D_L01_001DF478, 4");
__asm__(".extern D_L01_001DF47C, 4");
__asm__(".extern D_L01_001DF480, 4");
__asm__(".extern D_L01_001DF484, 4");
__asm__(".extern D_L01_001DF488, 4");
__asm__(".extern D_L01_001DF48C, 4");
__asm__(".extern D_L01_001DF490, 4");
__asm__(".extern D_L01_001DF494, 4");
__asm__(".extern D_L01_001DF498, 4");
__asm__(".extern D_L01_001DF49C, 1");
/* Updates the explosion: places its points and the flash, then for a while throws sparks, debris
   and fire from the points, then bursts fire from the center (with a ring at the start), and
   finally removes itself. */
void debris_explosion_update(struct Moby *moby) {
    extern void explosion_place_points(struct Moby *);
    extern void explosion_spawn(void *,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,f32,f32,f32,f32);
    extern void moby_set_state(struct Moby *,int,int);
    extern s32 rand_below(s32);
    extern void explosion_spark_sprites_spawn(struct Moby *,void *);
    extern void explosion_smoke_sprites_scatter(struct Moby *,vu0_v4 *,s32,s32,s32,vu0_v4 *,f32,f32,f32,f32,f32,f32,f32);
    extern s32 timer_tick(void *);
    extern void vec3_cross(void *,void *,void *);
    extern void matrix_to_angles(void *,void *);
    extern f32 rand_range(f32,f32);
    extern u8 *fx_ring_spawn(void *,void *,f32,f32,s32);
    extern void moby_set_colour(void *,s32,s32,s32);
    extern void moby_remove(struct Moby *);
    struct ExplosionVars *vars = moby->pvar;

    vu0_q a[4],e;
    u8 *timer;

    u8 *ring;
    switch (moby->state) {
    case 0:
        explosion_place_points(moby);
        if (!(vars->unk_B4&0x40))
            explosion_spawn(&moby->position,0,2,0,5,0,0,2,0,1,0,0,0,0,0x1010000,0,0x388EF7,0x63F7,0x407FFF,0x20FF,0x8FFF,0x3064FF,0x7F60A0FF,0x280000FF,0x3064FF,0,0.45f,0.0f,0.0f,2.0f);
        moby_set_state(moby,1,-1);
        vars->timer=(explosion_first_phase_frames_60hz*5+2)/6;
        break;
    case 1: {
        s32 j;
        u8 *point;
        f32 rate,scale;
        j=0;
        timer=&vars->timer;
        point=vars->point;
        for(;j<8;j++,point+=0x10) {
            if(j<3 && !rand_below(explosion_debris_chance)) {
                if(!(vars->unk_B4&0x40) || !rand_below(2)) {
                    explosion_spark_sprites_spawn(moby,point);
                    explosion_debris_chunk_throw(moby,point);
                }
            }
            rate=explosion_point_smoke_end_size;
            scale=2.0f;
            if(vars->own_gravity) { rate*=0.7f;scale=0.5f; }
            if(!(vars->unk_B4&8) && !rand_below(2)) {
                explosion_smoke_sprites_scatter(moby,(vu0_v4 *)point,vars->life_AC,2,3,(vu0_v4 *)vars,explosion_point_smoke_speed,explosion_point_smoke_start_size,rate,scale,0.8f,vars->unk_A8*explosion_point_smoke_gravity_scale,explosion_point_smoke_speed_spread);
            }
        }
        if(timer_tick(timer)) {
            moby_set_state(moby,2,-1);
            vars->timer=(explosion_second_phase_frames_60hz*5+2)/6;
        }
        break;
    }
    case 2: {
        s32 i;
        u8 *point;
        u8 *other;
        f32 rate;
        u8 *pos;
        if(vars->timer>(explosion_second_phase_frames_60hz*5+2)/6-4) {
            point=(u8 *)&a[0];
            pos=&moby->position;

            a[2]=*(vu0_q *)&vars->direction;
            a[0]=*(vu0_q *)&vars->unk_10;
            vec3_cross(&a[1],point,&a[2]);
            other=(u8 *)&e;
            qzero(&a[3]);
            matrix_to_angles(point,other);
            rate=rand_range(explosion_ring_scale_min,explosion_ring_scale_max);
            ring=fx_ring_spawn(pos,other,rate*vars->unk_B8,explosion_ring_grow,explosion_ring_fade);
            if(ring)moby_set_colour(ring,explosion_ring_tint_red,explosion_ring_tint_green,explosion_ring_tint_blue);
        }
        rate=explosion_center_smoke_end_size;
        if(vars->own_gravity)rate*=1.35f;
        timer=&vars->timer;
        for(i=7;i>=0;i--) {
            if(!rand_below(explosion_center_smoke_chance)) {
                if(rand_below(2))
                    explosion_smoke_sprites_scatter(moby,&moby->position,vars->life_AE,2,3,(vu0_v4 *)vars,explosion_center_smoke_speed,explosion_center_smoke_start_size,rate,0.25f,vars->height,vars->unk_A8,explosion_center_smoke_speed_spread);
                else
                    explosion_smoke_sprites_scatter(moby,&moby->position,vars->life_AE,2,3,(vu0_v4 *)vars,explosion_center_smoke_speed,explosion_center_smoke_start_size,rate,0.5f,vars->height*0.75f,vars->unk_A8,explosion_center_smoke_speed_spread);
            }
        }
        if(timer_tick(timer))moby_set_state(moby,4,-1);
        break;
    }
    /* State 3 does nothing. */
    case 3: break;
    case 4: moby_remove(moby);break;
    }
}
/* localdecomp:end func_L01_003D7C60 */

/* localdecomp:start func_L01_003D80D0 */
extern void gravity_direction(void *, void *, s32);
extern f32 fast_atan2(f32 a, f32 b);
extern f32 angle_add(f32 a, f32 b);
extern void mat3_from_euler_vu0(void *a, void *b);
extern void moby_set_colour(void *, s32, s32, s32);

/*
 * Spawns the Quantum Whip cutting wave (class 0x1CB8, 0.5 u/frame, 40 frames) at pos, flying along
 * dir.
 */
QuantumWaveMoby *quantum_whip_wave_spawn(void *unused, vu0_q *pos, f32 *dir) {
    extern void vec_set_length(void *dst, void *src, f32 s);
    extern f32 vec_length_xy(void *);
    extern s32 projectile_curve_acquire(void *, f32, f32, f32, s32);
    f32 up[4];
    f32 unit_dir[4];
    f32 heading;
    QuantumWaveMoby *m;
    QuantumWaveVars *vars;
    gravity_direction(pos, up, 1);
    m = (QuantumWaveMoby *)moby_spawn(0x1CB8, 0x200);
    if (m) {
        m->unk_30 = 0xFF;
        m->unk_32 = 0xFF;
        m->unk_31 = 1;
        m->unk_20 = 0;
        vars = m->unk_68;
        m->pos = *pos;
        *(vu0_q *)vars = *(vu0_q *)dir;
        m->unk_2C = 0.1f;
        vars->unk_10 = 0;
        vars->unk_14 = 0x21;
        vec_set_length(unit_dir, dir, 1.0f);
        vars->unk_150 = -2.25f;
        vars->unk_2C = -1;
        vars->unk_140 = 2.25f;
        vars->unk_144 = 0;
        vars->unk_148 = 0;
        vars->unk_14C = 1.0f;
        vars->unk_154 = 0;
        vars->unk_158 = 0;
        vars->unk_15C = 1.0f;
        vars->unk_24 = 0;
        heading = fast_atan2(dir[0], dir[1]);
        m->angle = angle_add(heading, 1.5707964f);
        m->unk_F0 = -fast_atan2(vec_length_xy(dir), dir[2]);
        mat3_from_euler_vu0(m->unk_C0, &m->unk_F0);
        vec_set_length(vars, vars, 0.5f);
        vec_set_length(m->unk_D0, m->unk_D0, 3.0f);
        m->unk_34 = (m->unk_34 | 0x100) & 0xFDFF;
        m->unk_23 = 0x40;
        moby_set_colour(m, 0, 0, 0);
        vars->curve = projectile_curve_acquire(m, 1.0f, 1.0f, 1.0f, 0);
    }
    return m;
}
/* localdecomp:end func_L01_003D80D0 */

/* localdecomp:start func_L01_003D8298 */
extern f32 quantum_wave_particle_rise_speed, quantum_wave_particle_jitter;
__asm__(".extern D_L01_001DF4AC, 4");
__asm__(".extern D_L01_001DF4B0, 4");
extern u8 *particle_type_textures[];
extern u8 item_weapon_rows[];
extern u8 sound_slots_base[];

extern struct WeaponRow weapon_table_l01[];


/* Moves the cutting wave along its curved velocity, sheds particles at its joints in its last 25
   frames, damages what its front crosses, keeps its looping sound alive and removes it when its
   time runs out. */
void quantum_whip_wave_update(struct Moby *moby) {
    extern void projectile_curve_update(s32, void *, void *);
    extern s32 hero_ground_carry_check(void);
    extern void vec_copy_unless_flag(void *, void *);
    extern void moby_point_position(struct Moby *, s32, f32 *);
    extern f32 rand_range(f32, f32);
    extern s32 rand_int(s32, s32);
    extern f32 rand_range_signed(f32, f32);
    extern void vec3_lerp(void *, void *, void *, f32);
    extern void vec_scale(void *, void *, f32);
    extern void vec_jitter(void *, f32);
    extern u8 *particle_spawn_sprite(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
    extern void damage_info_fill(void *, struct Moby *, s32, f32, void *);
    extern s32 coll_line(void *, void *, s32, struct Moby *, void *);
    extern s32 moby_play_sound(s32, s32, struct Moby *);
    extern void sound_stop(s32);
    extern s32 timer_tick(void *);
    extern void projectile_curve_release(s32);
    extern void moby_remove(struct Moby *);
    extern void draw_callback_add(void *, s32);
    extern void cutting_wave_draw();
    f32 previous[4] __attribute__((aligned(16)));
    f32 start[4] __attribute__((aligned(16)));
    f32 end[4] __attribute__((aligned(16)));
    f32 point[4] __attribute__((aligned(16)));
    f32 velocity[4] __attribute__((aligned(16)));
    u8 hit[0x30];
    struct QuantumWhipWaveVars *vars = moby->pvar;
    u8 *particle;
    s32 joint, count, next;
    struct SoundSlot *sound;

    *(vu0_q *)previous = *(vu0_q *)&moby->position;
    projectile_curve_update(vars->attachment, vars, 0);
    vec_add_ab(&moby->position, vars, &moby->position);
    if (hero_ground_carry_check()) {
        vec_copy_unless_flag(&moby->position, &moby->position);
    }

    if (vars->time < 25) {
        for (joint = 0; joint < 6; joint++) {
            moby_point_position(moby, joint, start);
            next = joint + 1;
            moby_point_position(moby, next, end);
            count = 0;
            do {
                vec3_lerp(point, start, end, rand_range(0.0f, 1.0f));
                vec_scale(velocity, vars, -0.0400000028f);
                vec_jitter(velocity, quantum_wave_particle_jitter * 0.0200000014f);
                velocity[2] += quantum_wave_particle_rise_speed * 0.0200000014f;

                particle = particle_spawn_sprite(point, velocity, (rand_int(3, 6) * 5 + 2) / 6, 0,
                                            (s32)rand_range_signed(2.0f, 3.0f), 127, 127,
                                            rand_range(0.8f, 0.4f) * 210000.0f, 21000.0f, 0.0f, 6);
                if (particle) {
                    particle[3] = 0x44;
                    particle[2] = particle_type_textures[0x35][0];
                }
                particle = particle_spawn_sprite(point, velocity, (rand_int(3, 6) * 5 + 2) / 6, 0x7C0030,
                                            (s32)rand_range_signed(2.0f, 3.0f), 48, 48,
                                            rand_range(0.8f, 0.4f) * 210000.0f * 1.35f, 21000.0f, 0.0f, 0);
                if (particle) {
                    particle[3] = 0x44;
                    particle[2] = particle_type_textures[0x35][0];
                }
                count--;
            } while (count >= 0);
        }
    }

    *(vu0_q *)start = *(vu0_q *)&vars->velocity;
    vec_scale(start, start, 1.75f);
    start[3] = 5627.9248046875f;
    damage_info_fill(hit, moby, 0x210000, (item_weapon_rows[0x7F] + weapon_table_l01)->damage, start);
    hit[0x19] = 1;
    ((struct FireballDamage *)hit)->oclass = moby->oclass;
    hit[0x18] = 0;
    moby_point_position(moby, 0, end);
    moby_point_position(moby, 6, point);
    coll_line(end, point, 0, moby, hit);

    if (vars->sound == -1 ||
        (sound = (struct SoundSlot *)(sound_slots_base + (vars->sound << 7)),
         sound->owner != moby || !sound->state)) {
        vars->sound = moby_play_sound(0, 4, moby);
    }
    if (timer_tick(&vars->time)) {
        if (vars->sound != -1) {
            sound = (struct SoundSlot *)(sound_slots_base + (vars->sound << 7));
            if (sound->owner == moby && sound->state) {
                sound_stop(vars->sound);
            }
        }
        vars->sound = -1;
        projectile_curve_release(vars->attachment);
        moby_remove(moby);
    } else if (moby && moby->state != 254 && moby->state != 253) {
        if (!(moby->mode_flags & 2)) {
            draw_callback_add(cutting_wave_draw, (s32)moby);
        }
    }
}
/* localdecomp:end func_L01_003D8298 */

/* localdecomp:start func_L01_003D8780 */
typedef struct {
    u8 unk_00[0x20];
    f32 unk_20;
    s32 unk_24;
    s32 steps;
    u8 unk_2C[4];
    vu0_q positions[8];
    vu0_q rotations[9];
    u8 vertices[0x10];
} CuttingWaveTrailVars;
typedef struct {
    u8 unk_00[0x10];
    vu0_q pos;
    u8 unk_20[0x48];
    CuttingWaveTrailVars *unk_68;
    u8 unk_6C[0x84];
    u8 angles[0x10];
} CuttingWaveDrawMoby;
extern s32 frame_counter;
extern Vec4f cutting_wave_strand_points_tip6[4] __attribute__((section(".sdata")));
extern Vec4f cutting_wave_strand_points_tip0[4] __attribute__((section(".sdata")));
extern s32 D_L01_001DF4B4;
extern s32 D_L01_001DF4B8;
extern s32 D_L01_001DF4BC;
__asm__(".extern D_L01_001DF4B4, 4");
__asm__(".extern D_L01_001DF4B8, 4");
__asm__(".extern D_L01_001DF4BC, 4");
extern void matrix_from_angles_xyz(void *, void *);
extern void fx_trail(void *, s32, void *, void *, s32, s32, s32, s32, s32, f32);
extern f32 rand_range_l01(f32, f32);
extern void moby_point_position_l01(void *, s32, void *);
extern void vec3_lerp_l01(void *, void *, void *, f32);
extern void whip_strand_draw(void *, s32, s32, s32, s32, f32, f32, s32);

/* Draw callback for the cutting wave: records the moby's place every eighth frame for a ribbon
   trail, then draws two jittered strands from its middle joint to each tip. */
void cutting_wave_draw(CuttingWaveDrawMoby *moby) {
    CuttingWaveTrailVars *vars = moby->unk_68;
    Vec4f tip_a;
    Vec4f middle;
    Vec4f tip_c;
    f32 core_width;
    f32 glow_width;
    s32 i;
    s32 j;
    f32 jitter;
    Vec4f *p;
    Vec4f *q;

    vars->unk_20 = (frame_counter % 8) * 0.125f;
    if (vars->unk_20 == 0.0f) {
        vars->unk_24 = (vars->unk_24 + 1) % 8;
        if (vars->steps < 8) {
            vars->steps++;
        }
    }
    jitter = 0.175f;
    matrix_from_angles_xyz(&((vu0_q *)vars)[vars->unk_24 + 11], moby->angles);
    ((vu0_q *)vars)[vars->unk_24 + 3] = moby->pos;
    fx_trail(vars->vertices, 2, vars->positions, vars->rotations, vars->unk_24, vars->steps, D_L01_001DF4B4, D_L01_001DF4B8, D_L01_001DF4BC, vars->unk_20);
    core_width = rand_range_l01(0.03f, 0.05f);
    glow_width = rand_range_l01(3.0f, 5.0f);
    moby_point_position_l01(moby, 0, &tip_a);
    moby_point_position_l01(moby, 3, &middle);
    moby_point_position_l01(moby, 6, &tip_c);
    for (i = 0, p = cutting_wave_strand_points_tip6; i < 4; i++, p++) {
        vec3_lerp_l01(p, &middle, &tip_c, i * 0.25f);
        p->x += rand_range_l01(-jitter, jitter);
        p->y += rand_range_l01(-jitter, jitter);
        p->z += rand_range_l01(-jitter, jitter);
    }
    whip_strand_draw(cutting_wave_strand_points_tip6, 4, 0x4F, 0x7F7F7F, 0xFF8040, core_width, glow_width, 0);
    for (j = 0; j < 4; j++) {
        q = &cutting_wave_strand_points_tip0[j];
        vec3_lerp_l01(q, &middle, &tip_a, j * 0.25f);
        q->x += rand_range_l01(-jitter, jitter);
        q->y += rand_range_l01(-jitter, jitter);
        q->z += rand_range_l01(-jitter, jitter);
    }
    whip_strand_draw(cutting_wave_strand_points_tip0, 4, 0x4F, 0x7F7F7F, 0xFF8040, core_width, glow_width, 0);
}
/* localdecomp:end func_L01_003D8780 */

/* localdecomp:start func_L01_003D8B10 */
extern s32 D_L01_001DF4C0;
__asm__(".extern D_L01_001DF4C0, 4");

/* For entry 0, stores the count 4 and returns the table at D_L01_001DF4C0; returns 0 for any
   other entry. */
s32 *func_L01_003D8B10(void *self, s32 entry, s32 *count) {
    if (entry == 0) {
        *count = 4;
        return &D_L01_001DF4C0;
    }
    return 0;
}
/* localdecomp:end func_L01_003D8B10 */

/* localdecomp:start func_L01_003D8B30 */
extern void moby_set_state(struct Moby *, int, int);
extern u8 *moby_spawn(s32, s32);
extern s32 rand_below(s32);

/* Spawns a controller moby (class 0x1CD7) that sets mobys on fire, picking each of the listed
   mobys with a `chance` percent probability. Returns it, or 0. */
struct Moby *burning_mobys_spawn(s32 count, struct Moby **mobys, s32 chance, s32 a, s32 b, f32 radius, f32 floor_z) {
    struct Moby *moby;
    BurningMobysVars *vars;
    s32 i;
    moby = ((struct Moby * (*)(s32, s32))moby_spawn)(7383, 80);
    if (moby == 0) return 0;
    if (count == 0 || mobys == 0) return 0;
    if (mobys[0] == 0) return 0;
    vars = moby->pvar;
    moby->draw_dist = 0xFF;
    moby->update_dist = 0xFF;
    moby->position = mobys[0]->position;
    vars->radius = radius;
    vars->unk_48 = a;
    vars->unk_49 = b;
    vars->floor_z = floor_z;
    vars->unk_4A = 0;
    vars->unk_4B = 0;
    for (i = 0; i < count; i++) {
        if (mobys[i] != 0 && rand_below(100) < chance) {
            vars->mobys[vars->count] = mobys[i];
            vars->count++;
        }
    }
    ((void (*)(struct Moby *, s32, s32))moby_set_state)(moby, 0, -1);
    return moby;
}
/* localdecomp:end func_L01_003D8B30 */

LINKER_REMNANT("asm/levels", func_L01_003D8C78);

/* localdecomp:start func_L01_003D8C80 */
#include "vu0.h"
extern f32 fire_smoke_puff_size_scale;
__asm__(".extern D_L01_001DF4C8, 4");
/* Spawns one fire-and-smoke puff at a point, drifting outward in a random direction. */
void fire_smoke_puff_spawn(vu0_v4 *origin) {
    extern void rand_direction(void *, f32, f32);
    extern f32 rand_range(f32, f32);
    extern void vec_scale(void *, void *, f32);
    extern s32 colour_swap_channels(s32, s32);
    extern s32 rand_int(s32, s32);
    extern void particle_spawn_fire_puff(void *, void *, s32, s32, s32, s32, s32, s32, s32, f32);
    vu0_v4 position, velocity;
    f32 scale;
    s32 first, second, life;
    rand_direction(&position, 0.25f, 0.75f);
    vec_add_ab(&position, &position, origin);
    vec_sub_ba(&velocity, &position, origin);
    vec_scale(&velocity, &velocity, rand_range(1.0f, 3.0f) * 0.020000001f);
    scale = fire_smoke_puff_size_scale;
    first = colour_swap_channels(0x4F007FFF, 0);
    second = colour_swap_channels(0x1F00007F, 0);
    life = rand_int(17, 29);
    particle_spawn_fire_puff(origin, &velocity, first, second, life, 1, -1, -1, 0, scale * 40000.0f);
}
/* localdecomp:end func_L01_003D8C80 */
