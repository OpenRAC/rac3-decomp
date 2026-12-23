#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001dfb40.h"
#include "names/levels/single/d_l01_00221098.h"
#include "names/variants/levels/shared/effects/ground_dust_palette_get.h"
#include "vu0.h"

typedef int u128_t __attribute__((mode(TI)));
typedef int s128_3D41E8 __attribute__((mode(TI)));
typedef struct {
    u8 p0[0x3C4];
    s16 x3C4;
    s16 x3C6;
    u8 p3C8[8];
    u8 x3D0;
    u8 x3D1;
    u8 x3D2;
    u8 p3D3;
    f32 x3D4;
    f32 x3D8;
    f32 x3DC;
    u8 p3E0[0xC];
    s32 x3EC;
} FlutterPiecesVarsFields;
typedef struct {
    u8 p0[0x10];
    s128_3D41E8 x10;
    u8 p20[3];
    u8 x23;
    u8 p24[0xC];
    u8 x30;
    u8 x31;
    u16 x32;
    u16 x34;
    u8 p36[0x32];
    FlutterPiecesVarsFields *x68;
    u8 p6C[0x10];
    u16 x7C;
    u8 p7E[0x42];
    u8 xC0[1];
} FlutterPiecesMoby;
typedef struct {
    u8 pad0[0x40];
    u8 mtx[0x15];
    u8 alpha;
    u8 pad56[0x60 - 0x56];
} FlutterPiece;
typedef struct {
    FlutterPiece elem[10];
    u8 pad[0x3C4 - 0x3C0];
    s16 h3C4;
    s16 h3C6;
    u8 pad3C8[0x3D0 - 0x3C8];
    u8 mode;
    u8 pad3D1;
    u8 count;
    u8 pad3D3[0x3D8 - 0x3D3];
    f32 w;
    f32 h;
    u8 pad3E0[0x3EC - 0x3E0];
    u32 color;
} FlutterPiecesVars;
typedef struct {
    f32 v[4][4];
    u32 color[4];
    f32 uv[8];
    u8 pad[0x20];
} FlutterPieceQuad;
typedef struct {
    u8 pad[0x68];
    FlutterPiecesVars *data;
} FlutterPiecesOwnerMoby;
typedef int u128_3D6FB0 __attribute__((mode(TI)));
struct BurningMobysController;
typedef struct { struct BurningMobysController *mobys[15]; s16 count; u8 p3E[2]; f32 radius; f32 floor_z; u8 b48; u8 b49; u8 b4A; u8 b4B; } BurningMobysVars;
typedef struct BurningMobysController {
    u8 p0[0x10]; u128_3D6FB0 pos; u8 p20[0x10];
    u8 b30; u8 b31; s16 h32; u8 p34[0x34]; BurningMobysVars *w68;
} BurningMobysController;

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
void explosion_smoke_sprites_spawn(u8 *moby,void *position,s32 life,s32 count,s32 mode,vu0_v4 *direction,f32 speed,f32 start_size,f32 end_size,f32 gravity,f32 spread) {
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
    u8 *vars=*(u8 **)(moby+0x68);
    s32 mask=vars[0xBD];
    smoky=rand_below(3)==0;
    if(smoky) {mode=4;start_size*=0.7f;end_size*=0.7f;alpha=48;}
    explosion_smoke_colors_get(&mode,(u32 *)&color1,(u32 *)&color2,&flag);
    if(vars[0xBE]==0) vec_set_length(&velocity,direction,speed*0.020000001f);
    else {gravity=0.0f;qzero(&velocity);}
    *(vu0_q *)&axis=0;
    axis.x=1.0f;
    if(count>0) do {
        u8 *particle;
        if(vars[0xBE]==0) {
            vec_scale(&temp,&axis,rand_range(0.2f,spread)*0.020000001f);
            vec_add_ab(&velocity,&temp,&velocity);
        }
        color=rand_below(2)?color2:color1;
        if(smoky) color|=alpha<<24;
        else color|=vars[0xBC]<<24;
        if(moby[0x20]==2) mask=0;
        particle=particle_spawn_spinning_sprite(position,&velocity,life,rand_int(-2,2),color,color&((mask<<24)|0xFFFFFF),start_size**(f32 *)(vars+0xB8)*210000.0f,end_size**(f32 *)(vars+0xB8)*210000.0f,gravity,0);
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
void explosion_smoke_sprites_scatter(u8 *moby,vu0_v4 *centre,s32 life,s32 count,s32 colour_kind,vu0_v4 *direction,
                       f32 speed,f32 start_size,f32 end_size,f32 jitter,f32 height,f32 gravity,f32 speed_spread) {
    extern f32 rand_range(f32,f32);
    extern void rand_direction(void *,f32,f32);
    extern void vec_scale(void *,void *,f32);
    extern void explosion_smoke_sprites_spawn(u8 *,void *,s32,s32,s32,vu0_v4 *,f32,f32,f32,f32,f32);
    vu0_v4 position,tmp;
    u8 *vars=*(u8 **)(moby+0x68);
    qzero(&position);
    if(vars[0xBE]==0) {
        position.x=rand_range(-jitter,jitter);
        position.y=rand_range(-jitter,jitter);
        position.z=rand_range(0.0f,height);
        if(*(u32 *)(vars+0xB4)&0x80)position.y*=0.26249998807907104f;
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
typedef struct { s32 a, b, c, d; } DebrisSpawnParams;
extern f32 explosion_debris_speed_scale, explosion_debris_scale_min, explosion_debris_scale_max, frame_load;
extern s32 D_L01_001DF444, D_L01_001DF448, D_L01_001DF44C, D_L01_001DF450;
extern s32 level_current_veldin;
__asm__(".extern D_L01_001DF438,4");
__asm__(".extern D_L01_001DF43C,4");
__asm__(".extern D_L01_001DF440,4");

__asm__(".extern D_L01_001DF444,4");
__asm__(".extern D_L01_001DF448,4");
__asm__(".extern D_L01_001DF44C,4");
__asm__(".extern D_L01_001DF450,4");
/* Throws one debris chunk from a point with a random upward velocity, tinted per level and given
   a random scale. */
void explosion_debris_chunk_throw(u8 *moby, vu0_q *origin) {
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
    u8 *vars = *(u8 **)(moby + 0x68);
    u8 *particle;
    f32 speed, yaw, tilt, scale;
    u32 color;
    s32 low, cheap;
    *(vu0_q *)&position = *origin;
    speed = rand_range(3.0f, 5.0f) * 0.020000001415610313f * explosion_debris_speed_scale;
    yaw = rand_angle();
    tilt = rand_range(0.4363323152065277f, 0.7853981852531433f);
    dir_from_angles(&velocity, speed, yaw, tilt);
    if (vars[0xBE] == 0) {
        velocity.z = fabs_asm(velocity.z) + rand_range(*(f32 *)(vars + 0xA4) * 2.75f, *(f32 *)(vars + 0xA4) * 3.75f) * 0.020000001415610313f;
    } else {
        vec_scale(&work.temp, vars, rand_range(*(f32 *)(vars + 0xA4) * 2.75f, *(f32 *)(vars + 0xA4) * 3.75f) * 0.020000001415610313f);
        vec_add_ab(&velocity, &work.temp, &velocity);
    }
    if (*(u32 *)(vars + 0xB4) & 0x40) velocity.y *= 0.35f;
    scale = 14.600000381469727f;
    color = 0;
    switch (level_current_veldin) {
    case 32:
        color = rand_below(3) ? 0x96B3B4 : 0x699A9C;
        scale = *(f32 *)(vars + 0xA8);
        break;
    case 41: color = rand_below(3) ? 0x605129 : 0x5A523E; break;
    case 42: color = rand_below(3) ? 0x263438 : 0x273538; break;
    }
    low = 0;
    work.params = (DebrisSpawnParams){D_L01_001DF444,D_L01_001DF448,D_L01_001DF44C,D_L01_001DF450};
    cheap = 0;
    if (frame_load < 0.8f) {
        low = 1;
        if (!(*(u32 *)(vars + 0xB4) & 4) && rand_below(3)) cheap = 1;
    }
    particle = debris_spawn(&position, &velocity, rand_int(100,125), cheap, low, color, &work.params, 0, 40, 60, 1.0f, scale);
    if (particle) {
        f32 r = rand_range(explosion_debris_scale_min, explosion_debris_scale_max);
        *(f32 *)(particle + 0x2C) = *(f32 *)(*(u8 **)(particle + 0x24) + 0x24) * r;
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
void explosion_spark_sprites_spawn(u8 *moby, void *position) {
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
    u8 *vars=*(u8 **)(moby+0x68);
    for(i=1;i>=0;i--) {
        vec_random_direction_length(&velocity,0.020000001f,0.050000004f);
        if(vars[0xBE]==0) {
            velocity.z=fabs_asm(velocity.z)+rand_range(*(f32 *)(vars+0xA4)*3.5f,*(f32 *)(vars+0xA4)*5.25f)*0.020000001f;
        } else {
            vec_scale(&kick,vars,rand_range(*(f32 *)(vars+0xA4)*3.5f,*(f32 *)(vars+0xA4)*5.25f)*0.020000001f);
            vec_add_ab(&velocity,&kick,&velocity);
        }
        rotation=15.6f;
        size=rand_range(0.06f,0.22f);
        color=rand_below(3)?explosion_spark_color:explosion_spark_color_alt;
        switch(level_current_veldin_003D79D0) {
        case 32:
            color=rand_below(3)?0x364E4E:0x688383;
            rotation=*(f32 *)(vars+0xA8);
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
void debris_explosion_update(u8 *moby) {
    extern void explosion_place_points(u8 *);
    extern void explosion_spawn(void *,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,f32,f32,f32,f32);
    extern void moby_set_state(u8 *,int,int);
    extern s32 rand_below(s32);
    extern void explosion_spark_sprites_spawn(u8 *,void *);
    extern void explosion_smoke_sprites_scatter(u8 *,vu0_v4 *,s32,s32,s32,vu0_v4 *,f32,f32,f32,f32,f32,f32,f32);
    extern s32 timer_tick(void *);
    extern void vec3_cross(void *,void *,void *);
    extern void matrix_to_angles(void *,void *);
    extern f32 rand_range(f32,f32);
    extern u8 *fx_ring_spawn(void *,void *,f32,f32,s32);
    extern void moby_set_colour(void *,s32,s32,s32);
    extern void moby_remove(u8 *);
    u8 *vars = *(u8 **)(moby+0x68);

    u128_t a[4],e;
    u8 *timer;

    u8 *ring;
    switch (moby[0x20]) {
    case 0:
        explosion_place_points(moby);
        if (!(*(s32 *)(vars+0xB4)&0x40))
            explosion_spawn(moby+0x10,0,2,0,5,0,0,2,0,1,0,0,0,0,0x1010000,0,0x388EF7,0x63F7,0x407FFF,0x20FF,0x8FFF,0x3064FF,0x7F60A0FF,0x280000FF,0x3064FF,0,0.45f,0.0f,0.0f,2.0f);
        moby_set_state(moby,1,-1);
        *(s32 *)(vars+0xB0)=(explosion_first_phase_frames_60hz*5+2)/6;
        break;
    case 1: {
        s32 j;
        u8 *point;
        f32 rate,scale;
        j=0;
        timer=vars+0xB0;
        point=vars+0x20;
        for(;j<8;j++,point+=0x10) {
            if(j<3 && !rand_below(explosion_debris_chance)) {
                if(!(*(s32 *)(vars+0xB4)&0x40) || !rand_below(2)) {
                    explosion_spark_sprites_spawn(moby,point);
                    explosion_debris_chunk_throw(moby,point);
                }
            }
            rate=explosion_point_smoke_end_size;
            scale=2.0f;
            if(vars[0xBE]) { rate*=0.7f;scale=0.5f; }
            if(!(*(s32 *)(vars+0xB4)&8) && !rand_below(2)) {
                explosion_smoke_sprites_scatter(moby,(vu0_v4 *)point,*(s16 *)(vars+0xAC),2,3,(vu0_v4 *)vars,explosion_point_smoke_speed,explosion_point_smoke_start_size,rate,scale,0.8f,*(f32 *)(vars+0xA8)*explosion_point_smoke_gravity_scale,explosion_point_smoke_speed_spread);
            }
        }
        if(timer_tick(timer)) {
            moby_set_state(moby,2,-1);
            *(s32 *)(vars+0xB0)=(explosion_second_phase_frames_60hz*5+2)/6;
        }
        break;
    }
    case 2: {
        s32 i;
        u8 *point;
        u8 *other;
        f32 rate;
        u8 *pos;
        if(*(s32 *)(vars+0xB0)>(explosion_second_phase_frames_60hz*5+2)/6-4) {
            point=(u8 *)&a[0];
            pos=moby+0x10;

            a[2]=*(u128_t *)vars;
            a[0]=*(u128_t *)(vars+0x10);
            vec3_cross(&a[1],point,&a[2]);
            other=(u8 *)&e;
            qzero(&a[3]);
            matrix_to_angles(point,other);
            rate=rand_range(explosion_ring_scale_min,explosion_ring_scale_max);
            ring=fx_ring_spawn(pos,other,rate**(f32 *)(vars+0xB8),explosion_ring_grow,explosion_ring_fade);
            if(ring)moby_set_colour(ring,explosion_ring_tint_red,explosion_ring_tint_green,explosion_ring_tint_blue);
        }
        rate=explosion_center_smoke_end_size;
        if(vars[0xBE])rate*=1.35f;
        timer=vars+0xB0;
        for(i=7;i>=0;i--) {
            if(!rand_below(explosion_center_smoke_chance)) {
                if(rand_below(2))
                    explosion_smoke_sprites_scatter(moby,(vu0_v4 *)(moby+0x10),*(s16 *)(vars+0xAE),2,3,(vu0_v4 *)vars,explosion_center_smoke_speed,explosion_center_smoke_start_size,rate,0.25f,*(f32 *)(vars+0xA4),*(f32 *)(vars+0xA8),explosion_center_smoke_speed_spread);
                else
                    explosion_smoke_sprites_scatter(moby,(vu0_v4 *)(moby+0x10),*(s16 *)(vars+0xAE),2,3,(vu0_v4 *)vars,explosion_center_smoke_speed,explosion_center_smoke_start_size,rate,0.5f,*(f32 *)(vars+0xA4)*0.75f,*(f32 *)(vars+0xA8),explosion_center_smoke_speed_spread);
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
typedef int s128_3D80D0 __attribute__((mode(TI)));
typedef struct {
    s128_3D80D0 dir;
    s32 x10;
    s32 x14;
    s32 x18;
    s32 x1C;
    u8 p20[4];
    s32 x24;
    u8 p28[4];
    s32 x2C;
    u8 p30[0x110];
    f32 x140;
    f32 x144;
    f32 x148;
    f32 x14C;
    f32 x150;
    f32 x154;
    f32 x158;
    f32 x15C;
} QuantumWaveVars;
typedef struct {
    u8 p0[0x10];
    s128_3D80D0 pos;
    u8 p20;
    u8 pad21[2];
    u8 x23;
    u8 p24[8];
    f32 x2C;
    u8 x30;
    u8 x31;
    u16 x32;
    u16 x34;
    u8 p36[0x32];
    QuantumWaveVars *x68;
    u8 p6C[0x54];
    u8 xC0[0x10];
    u8 xD0[0x20];
    f32 xF0;
    f32 xF4;
    f32 xF8;
} QuantumWaveMoby;
extern void gravity_direction(void *, void *, s32);
extern f32 fast_atan2(f32 a, f32 b);
extern f32 angle_add(f32 a, f32 b);
extern void mat3_from_euler_vu0(void *a, void *b);
extern void moby_set_colour(void *, s32, s32, s32);

/* quantum_whip_wave_spawn: spawns the Quantum Whip cutting wave (class 0x1CB8, 0.5 u/frame, 40 frames) at pos, flying along dir. */
QuantumWaveMoby *quantum_whip_wave_spawn(void *unused, s128_3D80D0 *pos, f32 *dir) {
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
        m->x30 = 0xFF;
        m->x32 = 0xFF;
        m->x31 = 1;
        m->p20 = 0;
        vars = m->x68;
        m->pos = *pos;
        *(s128_3D80D0 *)vars = *(s128_3D80D0 *)dir;
        m->x2C = 0.1f;
        vars->x10 = 0;
        vars->x14 = 0x21;
        vec_set_length(unit_dir, dir, 1.0f);
        vars->x150 = -2.25f;
        vars->x2C = -1;
        vars->x140 = 2.25f;
        vars->x144 = 0;
        vars->x148 = 0;
        vars->x14C = 1.0f;
        vars->x154 = 0;
        vars->x158 = 0;
        vars->x15C = 1.0f;
        vars->x24 = 0;
        heading = fast_atan2(dir[0], dir[1]);
        m->xF8 = angle_add(heading, 1.5707964f);
        m->xF0 = -fast_atan2(vec_length_xy(dir), dir[2]);
        mat3_from_euler_vu0(m->xC0, &m->xF0);
        vec_set_length(vars, vars, 0.5f);
        vec_set_length(m->xD0, m->xD0, 3.0f);
        m->x34 = (m->x34 | 0x100) & 0xFDFF;
        m->x23 = 0x40;
        moby_set_colour(m, 0, 0, 0);
        vars->x1C = projectile_curve_acquire(m, 1.0f, 1.0f, 1.0f, 0);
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

typedef struct {
    u8 pad0[0x6C];
    f32 damage;
    u8 pad70[0x80];
} WaveWeaponRowView;
extern WaveWeaponRowView weapon_table_l01[];

typedef struct {
    u8 pad0[0xD0];
    u8 active;
    u8 padD1[11];
    u8 *owner;
} WaveSoundSlotView;

typedef struct {
    vu0_v4 velocity;
    s32 pad10;
    s32 time;
    s32 pad18;
    s32 attachment;
    u8 pad20[12];
    s32 sound;
} QuantumWaveUpdateVars;

/* Moves the cutting wave along its curved velocity, sheds particles at its joints in its last 25
   frames, damages what its front crosses, keeps its looping sound alive and removes it when its
   time runs out. */
void quantum_whip_wave_update(u8 *moby) {
    extern void projectile_curve_update(s32, void *, void *);
    extern s32 hero_ground_carry_check(void);
    extern void vec_copy_unless_flag(void *, void *);
    extern void moby_point_position(u8 *, s32, f32 *);
    extern f32 rand_range(f32, f32);
    extern s32 rand_int(s32, s32);
    extern f32 rand_range_signed(f32, f32);
    extern void vec3_lerp(void *, void *, void *, f32);
    extern void vec_scale(void *, void *, f32);
    extern void vec_jitter(void *, f32);
    extern u8 *particle_spawn_sprite(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
    extern void damage_info_fill(void *, u8 *, s32, f32, void *);
    extern s32 coll_line(void *, void *, s32, u8 *, void *);
    extern s32 moby_play_sound(s32, s32, u8 *);
    extern void sound_stop(s32);
    extern s32 timer_tick(void *);
    extern void projectile_curve_release(s32);
    extern void moby_remove(u8 *);
    extern void draw_callback_add(void *, s32);
    extern void cutting_wave_draw();
    f32 previous[4] __attribute__((aligned(16)));
    f32 start[4] __attribute__((aligned(16)));
    f32 end[4] __attribute__((aligned(16)));
    f32 point[4] __attribute__((aligned(16)));
    f32 velocity[4] __attribute__((aligned(16)));
    u8 hit[0x30];
    QuantumWaveUpdateVars *vars = *(QuantumWaveUpdateVars **)(moby + 0x68);
    u8 *particle;
    s32 joint, count, next;
    WaveSoundSlotView *sound;

    *(u128_t *)previous = *(u128_t *)(moby + 0x10);
    projectile_curve_update(vars->attachment, vars, 0);
    vec_add_ab(moby + 0x10, vars, moby + 0x10);
    if (hero_ground_carry_check()) {
        vec_copy_unless_flag(moby + 0x10, moby + 0x10);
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

    *(u128_t *)start = *(u128_t *)vars;
    vec_scale(start, start, 1.75f);
    start[3] = 5627.9248046875f;
    damage_info_fill(hit, moby, 0x210000, (item_weapon_rows[0x7F] + weapon_table_l01)->damage, start);
    hit[0x19] = 1;
    *(u16 *)(hit + 0x1A) = *(u16 *)(moby + 0xAA);
    hit[0x18] = 0;
    moby_point_position(moby, 0, end);
    moby_point_position(moby, 6, point);
    coll_line(end, point, 0, moby, hit);

    if (vars->sound == -1 ||
        (sound = (WaveSoundSlotView *)(sound_slots_base + (vars->sound << 7)),
         sound->owner != moby || !sound->active)) {
        vars->sound = moby_play_sound(0, 4, moby);
    }
    if (timer_tick(&vars->time)) {
        if (vars->sound != -1) {
            sound = (WaveSoundSlotView *)(sound_slots_base + (vars->sound << 7));
            if (sound->owner == moby && sound->active) {
                sound_stop(vars->sound);
            }
        }
        vars->sound = -1;
        projectile_curve_release(vars->attachment);
        moby_remove(moby);
    } else if (moby && moby[0x20] != 254 && moby[0x20] != 253) {
        if (!(*(u16 *)(moby + 0x34) & 2)) {
            draw_callback_add(cutting_wave_draw, (s32)moby);
        }
    }
}
/* localdecomp:end func_L01_003D8298 */

/* localdecomp:start func_L01_003D8780 */
typedef int s128_3D8780 __attribute__((mode(TI)));
typedef struct {
    u8 p0[0x20];
    f32 x20;
    s32 x24;
    s32 x28;
    u8 p2C[4];
    s128_3D8780 x30[8];
    s128_3D8780 xB0[9];
    u8 x140[0x10];
} CuttingWaveTrailVars;
typedef struct {
    u8 p0[0x10];
    s128_3D8780 pos;
    u8 p20[0x48];
    CuttingWaveTrailVars *x68;
    u8 p6C[0x84];
    u8 xF0[0x10];
} CuttingWaveDrawMoby;
typedef struct { f32 x, y, z, w; } CuttingWaveStrandPoint;
extern s32 frame_counter;
extern CuttingWaveStrandPoint cutting_wave_strand_points_tip6[4] __attribute__((section(".sdata")));
extern CuttingWaveStrandPoint cutting_wave_strand_points_tip0[4] __attribute__((section(".sdata")));
extern s32 D_L01_001DF4B4;
extern s32 D_L01_001DF4B8;
extern s32 D_L01_001DF4BC;
__asm__(".extern D_L01_001DF4B4, 4");
__asm__(".extern D_L01_001DF4B8, 4");
__asm__(".extern D_L01_001DF4BC, 4");
extern void func_L01_00447110(void *, void *);
extern void fx_trail(void *, s32, void *, void *, s32, s32, s32, s32, s32, f32);
extern f32 func_L01_004439C0(f32, f32);
extern void func_L01_0043A778(void *, s32, void *);
extern void func_L01_0040E398(void *, void *, void *, f32);
extern void whip_strand_draw(void *, s32, s32, s32, s32, f32, f32, s32);

/* Draw callback for the cutting wave: records the moby's place every eighth frame for a ribbon
   trail, then draws two jittered strands from its middle joint to each tip. */
void cutting_wave_draw(CuttingWaveDrawMoby *moby) {
    CuttingWaveTrailVars *vars = moby->x68;
    CuttingWaveStrandPoint tip_a;
    CuttingWaveStrandPoint middle;
    CuttingWaveStrandPoint tip_c;
    f32 core_width;
    f32 glow_width;
    s32 i;
    s32 j;
    f32 jitter;
    CuttingWaveStrandPoint *p;
    CuttingWaveStrandPoint *q;

    vars->x20 = (frame_counter % 8) * 0.125f;
    if (vars->x20 == 0.0f) {
        vars->x24 = (vars->x24 + 1) % 8;
        if (vars->x28 < 8) {
            vars->x28++;
        }
    }
    jitter = 0.175f;
    func_L01_00447110(&((s128_3D8780 *)vars)[vars->x24 + 11], moby->xF0);
    ((s128_3D8780 *)vars)[vars->x24 + 3] = moby->pos;
    fx_trail(vars->x140, 2, vars->x30, vars->xB0, vars->x24, vars->x28, D_L01_001DF4B4, D_L01_001DF4B8, D_L01_001DF4BC, vars->x20);
    core_width = func_L01_004439C0(0.03f, 0.05f);
    glow_width = func_L01_004439C0(3.0f, 5.0f);
    func_L01_0043A778(moby, 0, &tip_a);
    func_L01_0043A778(moby, 3, &middle);
    func_L01_0043A778(moby, 6, &tip_c);
    for (i = 0, p = cutting_wave_strand_points_tip6; i < 4; i++, p++) {
        func_L01_0040E398(p, &middle, &tip_c, i * 0.25f);
        p->x += func_L01_004439C0(-jitter, jitter);
        p->y += func_L01_004439C0(-jitter, jitter);
        p->z += func_L01_004439C0(-jitter, jitter);
    }
    whip_strand_draw(cutting_wave_strand_points_tip6, 4, 0x4F, 0x7F7F7F, 0xFF8040, core_width, glow_width, 0);
    for (j = 0; j < 4; j++) {
        q = &cutting_wave_strand_points_tip0[j];
        func_L01_0040E398(q, &middle, &tip_a, j * 0.25f);
        q->x += func_L01_004439C0(-jitter, jitter);
        q->y += func_L01_004439C0(-jitter, jitter);
        q->z += func_L01_004439C0(-jitter, jitter);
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
extern void moby_set_state(u8 *, int, int);
extern u8 *moby_spawn(s32, s32);
extern s32 rand_below(s32);

/* Spawns a controller moby (class 0x1CD7) that sets mobys on fire, picking each of the listed
   mobys with a `chance` percent probability. Returns it, or 0. */
BurningMobysController *burning_mobys_spawn(s32 count, BurningMobysController **mobys, s32 chance, s32 a, s32 b, f32 radius, f32 floor_z) {
    BurningMobysController *moby;
    BurningMobysVars *vars;
    s32 i;
    moby = ((BurningMobysController * (*)(s32, s32))moby_spawn)(7383, 80);
    if (moby == 0) return 0;
    if (count == 0 || mobys == 0) return 0;
    if (mobys[0] == 0) return 0;
    vars = moby->w68;
    moby->h32 = 0xFF;
    moby->b30 = 0xFF;
    moby->pos = mobys[0]->pos;
    vars->radius = radius;
    vars->b48 = a;
    vars->b49 = b;
    vars->floor_z = floor_z;
    vars->b4A = 0;
    vars->b4B = 0;
    for (i = 0; i < count; i++) {
        if (mobys[i] != 0 && rand_below(100) < chance) {
            vars->mobys[vars->count] = mobys[i];
            vars->count++;
        }
    }
    ((void (*)(BurningMobysController *, s32, s32))moby_set_state)(moby, 0, -1);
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
