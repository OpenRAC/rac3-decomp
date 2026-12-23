#include "common.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L01_00372430 (src/levels/shared/L01_0036B670.c): 1/60 s frame times instead
 * of 1/50, the particle lifetime passed unscaled (PAL's (life * 5 + 2) / 6 is gone), and the tail's
 * speed, offsets and random range at 60 Hz. func_0013D3E0 is declared s32 as in most of src/: its
 * u8 declaration keeps a zero-extension in the loop, 61 insns at the second loop pass instead of 60,
 * and loop.c then leaves the 0x40 compare constant in the loop (44 diffs). */
typedef struct {
    u8 pad0[104];
    u8 *inner;
} NitroMarkerMoby;
typedef struct {
    u8 b[8];
} LandingMarkerColours;
typedef struct {
    u8 pad0[16];
    f32 pos[4];
    u8 pad32[4];
    s32 i36;
    s32 i40;
    u8 pad44[4];
    f32 f48;
} HoloMarkerVars;
typedef struct {
    u8 pad_0[0x80];
    f32 x;                     /* 0x80: position */
    f32 y;                     /* 0x84 */
    u8 pad_88[0x1210 - 0x88];
    s32 fire_button;           /* 0x1210: the button the item fires on */
    u8 pad_1214[0x25C0 - 0x1214];
    u8 *camera;                /* 0x25C0 */
    s32 state;                 /* 0x25C4: the hero's state (0x1D aiming) */
    u8 pad_25C8[0x25ED - 0x25C8];
    u8 no_firing;              /* 0x25ED: guns refuse to fire while set */
    u8 pad_25EE[0x2874 - 0x25EE];
    s16 mode;                  /* 0x2874 */
    u8 pad_2876[0x28BC - 0x2876];
    s32 aiming_fire_wait;      /* 0x28BC: 40 outside state 29 */
} HoloGloveHero;

#include "vu0.h"
typedef struct { u8 pad[0x54]; s32 mode; } ShockRayVars;
typedef struct { u8 pad[0x18]; u8 *hit; u8 pad1C[4]; vu0_v4 pos; } CollisionResult;
typedef struct { u8 p0; u8 effect; u8 p2[0x6A]; f32 damage; u8 p70[0x80]; } ShockRayWeaponRow;
#include "vu0.h"
typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) V4_0036CB08;
extern void fe_func_0038CE20(void *, void *, f32);
extern f32 fe_func_003824E0(f32, f32);
extern f32 rand_range_signed(f32, f32);
extern u8 *particle_spawn_ember_us(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
extern s32 fe_func_00382498(s32, s32);
extern u8 *particle_spawn_fire_puff_us(void *, void *, s32, s32, s32, s32, s32, s32, s32, f32);
typedef struct { u8 p0[0x110]; u8 v110[0x250]; s32 f360; u8 p364[0x6C0 - 0x364]; u8 v6C0[0x10]; u8 v6D0[0x10]; } ShockMuzzleHero;
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) Vec_0036D018;
typedef struct { Vec_0036D018 p[4]; s32 c[4]; f32 uv[8]; long t70, t78, t80, t88; } SpriteQuad;
typedef struct {
    u8 pad0[8];
    s16 count;
    s16 s0A;
    f32 angle0C;
    Vec_0036D018 pos10;
    f32 f20;
    f32 f24;
    f32 f28;
    f32 f2C;
    Vec_0036D018 v30;
    s32 i40;
    f32 f44;
    u8 pad48[0x54 - 0x48];
    s32 i54;
} ShockShotDrawVars;
typedef struct { u8 pad[0x80]; f32 x; f32 y; } ShockShotHero;
typedef struct { u8 pad[0x5C]; u8 *p5C; } ShockShotTextures;
typedef struct { u8 pad_0[0x150]; s16 width; s16 height; } ShockFlashExtent;
#include "vu0.h"
typedef int Q_0036D8C8 __attribute__((mode(TI)));
typedef union { Q_0036D8C8 q; f32 f[4]; } ChargeRingVector;
typedef struct {
    u8 pad[0x25C0];
    u8 *camera;
    u8 pad25C4[0x2874-0x25C4];
    s16 mode;
} ChargeRingHero;
typedef struct {
    u8 pad_0[0x150];
    s16 width;                 
    s16 height;                
} ScreenWarpExtent;
#include "vu0.h"
extern void fe_func_0038CE20(void *, void *, f32);
#include "vu0.h"
extern f32 fe_func_003824E0(f32, f32);
extern f32 rand_range_signed(f32, f32);
extern void fe_func_0038CE20(void *, void *, f32);
typedef struct { u8 p0[0x110]; u8 v110[0x250]; s32 f360; u8 p364[0x6C0 - 0x364]; u8 v6C0[0x10]; u8 v6D0[0x10]; } AnnihilatorMuzzleHero;
extern u8 *particle_spawn_ember_us(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
#include "vu0.h"
typedef struct {
    u8 pad_0[0x80];
    vu0_v4 pos;                
    u8 pad_90[0x6F0 - 0x90];
    vu0_v4 aim;                
    u8 pad_700[0xBD8 - 0x700];
    u8 *last_lockon;           
    u8 pad_BDC[0x1210 - 0xBDC];
    s32 fire_button;           
    u8 pad_1214[0x1220 - 0x1214];
    s32 i1220;                 
    u8 pad_1224[0x1430 - 0x1224];
    u8 *lockon_target;         
    u8 pad_1434[0x16B0 - 0x1434];
    s32 i16B0;                 
    u8 pad_16B4[0x16D4 - 0x16B4];
    s32 i16D4;                 
    s32 i16D8;                 
    u8 pad_16DC[0x25C0 - 0x16DC];
    u8 *moby;                  
    s32 state;                 
    u8 pad_25C8[0x25E9 - 0x25C8];
    u8 b25E9;                  
    u8 pad_25EA[0x25ED - 0x25EA];
    u8 no_firing;              
    u8 pad_25EE[0x2874 - 0x25EE];
    s16 h2874;                 
    u8 pad_2876[0x28BC - 0x2876];
    s32 aiming_fire_wait;      
} AnnihilatorHero;
typedef struct {
    f32 timer;                 
    u8 pad_4[0xC - 4];
    f32 spin;                  
    u8 *target;                
    s32 lose_wait;             
    f32 radius;                
    s16 light;                 
    s16 flash;                 
    u8 *last;                  
    s32 lock_wait;             
    s32 aiming;                
    s32 rumble;                
} AnnihilatorVars;
typedef struct { u8 pad_0; u8 kind; u8 pad_2[0x50 - 2]; f32 rate; u8 pad_54[0xF0 - 0x54]; } AnnihilatorWeaponRow;
typedef struct { f32 r, g, b, pad; vu0_v4 pos; } LightSlot;
#include "vu0.h"
typedef struct { f32 x,y,z,w; } __attribute__((aligned(16))) Vec_0036F120;
typedef struct {
    u8 pad0[0x10]; void *target; u8 pad14[0x30-0x14];
    Vec_0036F120 direction, endpoint;
} AnnihilatorFireVars;
typedef struct {
    u8 pad0[0x1430]; s32 f1430; u8 pad1434[0x16B0-0x1434]; s32 f16B0;
    u8 pad16B4[0x16D4-0x16B4]; s32 f16D4,f16D8;
    u8 pad16DC[0x25C0-0x16DC]; u8 *f25C0; s32 f25C4;
    u8 pad25C8[0x2874-0x25C8]; s16 f2874;
} AnnihilatorFireHero;
#include "vu0.h"
typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) Vec_0036F330;
typedef struct { s32 w[6]; } Skip_0036F330;
typedef struct {
    u8 pad_0[0x1D8];
    s32 i1D8;                  
    u8 pad_1DC[0x6F0 - 0x1DC];
    Vec_0036F330 aim;          
    u8 pad_700[0x1210 - 0x700];
    s32 fire_button;           
    u8 pad_1214[0x1220 - 0x1214];
    s32 i1220;                 
    u8 pad_1224[0x1430 - 0x1224];
    u8 *lockon_target;         
    u8 pad_1434[0x25C0 - 0x1434];
    u8 *moby;                  
    s32 state;                 
    u8 pad_25C8[0x25E9 - 0x25C8];
    u8 b25E9;                  
    u8 pad_25EA[0x25ED - 0x25EA];
    u8 no_firing;              
    u8 pad_25EE[0x28BC - 0x25EE];
    s32 aiming_fire_wait;      
} NitroHero;
typedef struct {
    u8 pad_0[0x10];
    u8 landing[0x10];          
    f32 timer;                 
    s32 w24;                   
    s32 w28;                   
    s32 rumble;                
} NitroVars;
typedef struct {
    u8 pad_0[0x10];
    Vec_0036F330 pos;          
    u8 phase;                  
    u8 pad_21[0x42 - 0x21];
    u8 b42;                    
    u8 b43;                    
    u8 pad_44[0x60 - 0x44];
    u8 b60;                    
    u8 pad_61[0x68 - 0x61];
    NitroVars *vars;       
    u8 pad_6C[0x7C - 0x6C];
    s16 h7C;                   
} NitroMoby;
typedef struct { u8 pad_0; u8 kind; u8 pad_2[0x50 - 2]; f32 rate; u8 pad_54[0xF0 - 0x54]; } NitroWeaponRow;
#include "vu0.h"
typedef int u128_4C4A18 __attribute__((mode(TI)));
typedef struct {
    u128_4C4A18 pos;
    f32 x10;
    f32 x14;
    f32 x18;
    u8 *x1C;
} ProjectileCurve;
typedef struct {
    u8 pad0[872];
    s16 x368;
    u8 pad36A[8790];
    u8 *x25C0;
} NitroArcHero;
typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) Vec4_004C4AD8;
typedef struct {
    u8 p0[0x10];
    Vec4_004C4AD8 x10;
} O_004C4AD8;
typedef struct {
    u8 p0[0xE0];
    Vec4_004C4AD8 xE0;
} P_004C4AD8;
typedef struct {
    Vec4_004C4AD8 x0;
    f32 x10;
    f32 x14;
    f32 x18;
    O_004C4AD8 *x1C;
} T_004C4AD8;
typedef struct { u8 pad[0x368]; s16 state; u8 gap[0x25C0-0x36A]; u8 *camera; s32 mode; u8 gap2[0x25ED-0x25C8]; u8 disabled; } NitroAimHero;
#include "vu0.h"
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) Vec_0036FF90;
typedef struct {
    u8 pad0[0x20];
    u8 phase;
    u8 pad21[0x42 - 0x21];
    u8 b42;
    u8 b43;
    u8 pad44[0x60 - 0x44];
    u8 flags60;
    u8 pad61[0x68 - 0x61];
    void *vars;
    u8 pad6C[0x7C - 0x6C];
    s16 bangles;
} DiscGunMoby;
typedef struct { s32 timer; f32 angle; } DiscGunVars;
typedef struct {
    u8 pad0[0x1210];
    s32 fire_button;
    u8 pad1214[0x1220 - 0x1214];
    s32 f1220;
    u8 pad1224[0x15CC - 0x1224];
    u8 *f15CC;
    u8 pad15D0[0x15F0 - 0x15D0];
    f32 f15F0;
    u8 pad15F4[0x16B0 - 0x15F4];
    s32 f16B0;
    u8 pad16B4[0x16D4 - 0x16B4];
    s32 f16D4;
    s32 f16D8;
    u8 pad16DC[0x25C0 - 0x16DC];
    u8 *camera;
    s32 state;
    u8 pad25C8[0x25ED - 0x25C8];
    u8 no_firing;
    u8 pad25EE[0x2874 - 0x25EE];
    s16 f2874;
} DiscGunHero;
typedef struct { u8 pad0[0x1A0]; s32 w1A0; s32 w1A4; } DiscGunPad;
typedef struct { u8 p0; u8 kind; u8 p2[0x6A]; f32 damage; u8 p70[0xF0 - 0x70]; } DiscGunWeaponRow;
typedef int Q_003706F0 __attribute__((mode(TI)));
typedef struct { u8 bytes[0xF0]; } DiscSpawnWeaponRow;
typedef struct { Q_003706F0 rows[3]; } DiscBasis;
typedef struct { u8 pad0[0x368]; s16 h368; u8 pad36A[0x16B0-0x36A]; s32 i16B0; u8 pad16B4[0x25C0-0x16B4]; u8 *p25C0; s32 i25C4; } DiscSpawnHero;
#include "vu0.h"
typedef struct {
    u8 pad0[0x80];
    u8 x80[0x368 - 0x80];
    s16 h368;
    u8 pad36A[0x16B0 - 0x36A];
    s32 i16B0;
    u8 pad16B4[0x25C0 - 0x16B4];
    u8 *p25C0;
    s32 i25C4;
} DiscFlightHero;
typedef struct {
    u8 pad0[0x6C];
    f32 damage;
    u8 pad70[0xF0 - 0x70];
} DiscWeaponRow;
typedef struct {
    vu0_v4 v;
    u8 pad10[8];
    u8 b18;
    u8 b19;
    u16 h1A;
    u8 pad1C[0x14];
} DiscDamageRecord;
typedef int Q_00370A48 __attribute__((mode(TI)));
typedef struct {
    u8 pad0[0x18];
    u8 *hit;
    s32 w1C;
    Q_00370A48 pos;
    u8 pad30[0x10];
    vu0_v4 normal;
} DiscCollisionResult;
extern void fe_func_0038CE20(void *, void *, f32);
extern f32 fe_func_003824E0(f32, f32);
extern void fe_func_0038CF68(void *dst, void *src, f32 s);
extern f32 fe_func_0038CEA8(void *);
void disc_blade_smoke_trail_us(u8 *p, vu0_v4 *from_ptr, vu0_v4 *to_ptr);
typedef struct {
    vu0_v4 v0;
    vu0_v4 v10;
    u8 x20[0x170 - 0x20];
    s32 i170;
    s32 i174;
    f32 f178;
    s32 i17C;
    u8 pad180[4];
    u8 *p184;
    s16 h188;
    s16 h18A;
    u8 pad18C[0x2C0 - 0x18C];
    s32 i2C0;
    s32 i2C4;
    f32 f2C8;
    u8 pad2CC[4];
    s32 i2D0;
    s32 i2D4;
    s32 i2D8;
    u8 *p2DC;
} DiscFlightVars;
typedef struct {
    u8 pad0[0x10];
    vu0_v4 pos;
    u8 state;
    u8 pad21[0xB];
    f32 scale;
    u8 pad30[4];
    u16 h34;
    u8 pad36[0x68 - 0x36];
    DiscFlightVars *vars;
    u8 pad6C[0xAA - 0x6C];
    u16 hAA;
    u8 padAC[0xC0 - 0xAC];
    vu0_v4 vC0;
    vu0_v4 vD0;
    vu0_v4 vE0;
    vu0_v4 vF0;
} DiscMoby;
#include "vu0.h"
typedef int u128_372128 __attribute__((mode(TI)));
typedef struct {
    u8 pad_0[0x18C];
    s32 first_drawn;           
    u128_372128 places[8];     
    u128_372128 turns[8];      
    u128_372128 rotation;      
    u8 trail[0x2C0 - 0x2A0];   
    s32 count;                 
    s32 newest;                
    f32 share;                 
    u8 pad_2CC[0x2D4 - 0x2CC];
    s32 level;                 
} DiscRibbonVars;
typedef struct {
    u8 pad_0[0x10];
    u128_372128 position;
    u8 pad_20[0x68 - 0x20];
    DiscRibbonVars *vars;
    u8 pad_6C[0xF0 - 0x6C];
    u128_372128 rotation;
} DiscRibbonMoby;
typedef struct {
    u8 pad_0[0x180];
    f32 phase;                 
    u8 pad_184[0x2D4 - 0x184];
    s32 level;                 
} DiscSpritesVars;
typedef struct {
    u8 pad_0[0x10];
    u8 position[0x10];
    u8 pad_20[0x68 - 0x20];
    DiscSpritesVars *vars;
} DiscSpritesMoby;

/* localdecomp:start func_L01_00371430 */
#include "vu0.h"
typedef struct { u8 pad0[0x2D4]; s32 level; } DiscSmokeVars;
extern u8 *particle_type_textures_us[];
extern u8 *sparkle_textures_us[];
extern f32 hero_gravity_down_us[];
void disc_blade_smoke_trail_us(u8 *p, vu0_v4 *from_ptr, vu0_v4 *to_ptr) {
    extern f32 fe_func_0038CEA8(void *);
    extern void fe_func_0038CF68(void *, void *, f32);
    extern f32 rand_range_signed(f32, f32);
    extern f32 fe_func_003824E0(f32, f32);
    extern void fe_func_0038CE20(void *, void *, f32);
    extern s32 fe_func_00382498(s32, s32);
    extern s32 func_0013D3E0(void);
    extern u8 *particle_spawn_ember_us(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
    extern s32 fe_func_00382468(s32);
    extern void fe_func_003C4C18(void *, f32);
    extern u8 *particle_spawn_fire_puff_us(void *, void *, s32, s32, s32, s32, s32, s32, s32, f32);
    s32 spin;
    s32 colour1=0x407FFF, colour2=0x4040FF;
    vu0_v4 from=*from_ptr;
    vu0_v4 to=*to_ptr;
    vu0_v4 velocity, position, step, tail;
    DiscSmokeVars *v=*(DiscSmokeVars **)(p+0x68);
    f32 length=fe_func_0038CEA8(v);
    s32 count=length/0.1f;
    s32 i;
    position=to;
    vec_sub_ab(&step,&from,&to);
    fe_func_0038CF68(&step,&step,length/count);
    if ((u32)(v->level-2)<2) {colour1=0xFF7F40;colour2=0xFF4040;}
    if (v->level<4) {
        for(i=0;i<count;++i) {
            s32 life, alpha, colour;
            u8 *particle;
            spin=rand_range_signed(1.0f,3.0f);
            {f32 sp_=fe_func_003824E0(0.1f,0.2f); fe_func_0038CE20(&velocity,hero_gravity_down_us,-(sp_*0.01666666753590107f));}
            life=fe_func_00382498(3,6);
            if (func_0013D3E0()&2) {alpha=64;colour=colour1;}
            else {alpha=96;colour=colour2;}
            particle=particle_spawn_ember_us(&position,&velocity,life,alpha,colour,spin,63000.00390625f,10000.0f,1.0f,0.0f,0.0f);
            vec_add_ab(&position,&position,&step);
            if (particle) {
                particle[2]=*particle_type_textures_us[23];
                particle[3]=alpha==64?0x48:0x44;
            }
        }
    }
    {
        s32 colour1=0x7F407FFF,colour2=0x7F80DFFF,alpha=255;
        if ((u32)(v->level-2)<2) {colour1=0x7FFF7F40;colour2=0x7FFFDF80;alpha=0xFF0000;}
        if (v->level<4 && fe_func_00382468(2)) {
            s32 colour;
            u8 *particle;
            fe_func_0038CE20(&tail,v,-0.03333333507180214f);
            fe_func_003C4C18(&tail,0.10000000894069672f);
            tail.z+=0.05000000447034836f;
            colour=fe_func_00382468(2)?colour1:colour2;
            particle=particle_spawn_fire_puff_us(p+0x10,&tail,colour,alpha,fe_func_00382498(10,20),0,-1,-1,0,94500.0f);
            if (particle) {
                *(f32 *)(particle+0x2C)=0.0016666667070239782f;
                particle[2]=*sparkle_textures_us[0];
            }
        }
    }
}
/* localdecomp:end func_L01_00371430 */
