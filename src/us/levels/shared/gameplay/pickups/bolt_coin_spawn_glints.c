#include "common.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L01_002F9310 (src/levels/shared/L01_002F7800.c): the drift rate at 60 Hz
 * (0.02 -> 1/60) and the life count used as drawn, where PAL scales it by (n * 5 + 2) / 6. */
#include "vu0.h"

typedef struct {
    float a[4];
    float b[4];
} BoltCoinSpinPair;
typedef struct {
    float scale;
    float f4;
    float f8;
    float pitch;
    float f;
    float speed;
    s32 bolts;
} BoltCoinKind;
typedef struct {
    vu0_v4 home;                
    vu0_v4 rot;                 
    vu0_v4 spin;                
    vu0_v4 vel;                 
    vu0_v4 up;                  
    vu0_v4 tilt;                
    f32 radius;                 
    u8 *hit;                    
    u8 *target;                 
    u8 landed;                  
    u8 flags;                   
    u8 hop_len;                 
    u8 hop;                     
    f32 f70;                    
    f32 f74;                    
    f32 floor;                  
} BoltCoinVars;
typedef struct {
    u8 pad0[0x10];
    vu0_v4 pos;                 
    u8 state;                   
    u8 pad21[3];
    u8 *cls;                    
    u8 pad28[4];
    f32 scale;                  
    u8 f30;                     
    u8 f31;                     
    u16 f32;                    
    u16 flags;                  
    u8 pad36[0x63 - 0x36];
    u8 f63;                     
    u8 pad64[4];
    BoltCoinVars *vars;            
    u8 pad6C[0xB0 - 0x6C];
    u8 fB0;                     
    u8 padB1;
    s16 fB2;                    
    u8 padB4[0xC0 - 0xB4];
    vu0_v4 m0;                  
    vu0_v4 m1;                  
    vu0_v4 m2;                  
} BoltCoinMoby;
typedef struct {
    u8 pad0[0x18];
    u8 *obj;                    
    u8 pad1C[4];
    vu0_v4 pos;                 
    u8 pad30[0x10];
    vu0_v4 normal;              
} BoltCoinCollResult;
typedef struct {
    u8 pad0[0x20];
    vu0_v4 v20;                 
    vu0_v4 v30;
    vu0_v4 v40;                 
    u8 pad50[0x30];
    vu0_v4 pos;                 
    u8 pad90[0x50];
    vu0_v4 vE0;                 
    u8 padF0[0x60];
    vu0_v4 v150;                
    u8 pad160[0x2F0 - 0x160];
    vu0_v4 v2F0;                
    u8 pad300[0x25C0 - 0x300];
    u8 *hero;                   
    u8 pad25C4[0x2824 - 0x25C4];
    f32 near_r;                 
    f32 near_h;                 
    u8 pad282C[0x2850 - 0x282C];
    s32 f2850;                  
} BoltCoinHeroView;
typedef struct { f32 scale; u8 pad4[8]; f32 pitch; f32 f10; f32 speed; s32 bolts; } Kind_2F78B0;
typedef struct { u8 pad0[0x3C]; s32 bolts; } P_2F78B0;
typedef struct { u8 pad[0x464]; u8 arr[1]; } Drop_2F78B0;
typedef struct { u8 b[0x50]; } __attribute__((aligned(16))) P_002FAAA0;
typedef struct { u8 pad[24]; s32 val; } Row_88E0;
typedef struct { Row_88E0 arr[10]; } Tbl_88E0;
typedef struct {
    u8 pad[0xAA];
    u16 f_AA;
} BoltCoinClassView;
#include "vu0.h"
typedef struct {
    u8 pad[0xAA];
    u16 f_AA;
} S_002F94F8_8AA8;
#include "vu0.h"
#include "vu0.h"
typedef struct {
    u8 pad[0x3C];
    s32 bolts;              
} PlayerBoltStats;

/* localdecomp:start func_L01_002F9350 */
#include "vu0.h"
extern s32 bolt_coin_sparkle_odds_us, bolt_coin_glint_tuning_us, D_L01_001DC348_002F9350, bolt_coin_sparkle_life_us;
extern f32 D_L01_001DC310_002F9350, D_L01_001DC308_002F9350;
extern f32 bolt_coin_sparkle_sizes_us[] __attribute__((section(".sdata")));
extern f32 D_L01_001DC340_002F9350[] __attribute__((section(".sdata")));
extern f32 D_L01_001DC30C_002F9350;
extern f32 D_L01_001DC318_002F9350;
extern s32 D_L01_001DC320_002F9350[] __attribute__((section(".sdata")));
extern f32 zero_vector_us_l01;
extern u8 *follow_sparkle_textures_us __attribute__((section(".data")));
extern s32 D_L01_001DFBC0_002F9350;
__asm__(".extern D_L01_001DC350, 4");
__asm__(".extern D_L01_001DC320, 4");
__asm__(".extern D_L01_001DC348_002F9350, 4");
__asm__(".extern D_L01_001DC34C, 4");
__asm__(".extern D_L01_001DC340, 4");
__asm__(".extern D_L01_001DC310_002F9350, 4");
__asm__(".extern D_L01_001DC308_002F9350, 4");
void bolt_coin_spawn_glints_us(u8 *m, s32 disabled) {
    extern s32 fe_func_00382468(s32);
    extern f32 fe_func_003824E0(f32,f32);
    extern s32 fe_func_00382498(s32,s32);
    extern u32 fe_func_0038DBD8(u32,u32,f32);
    extern void particle_spawn_sparkle(void *,f32,f32,s32,s32,s32,s32,void *,f32,s32);
    extern u8 *particle_spawn_still(void *,s32,s32,s32,s32,s32,s32,s32,f32);
    extern void vec_random_direction_length(void *,f32,f32);
    extern void particle_spawn_drift(void *,void *,u32,s32,s32,s32,s32,s32,f32);
    vu0_v4 velocity, position;
    s32 life;
    u32 color;
    u8 *effect;
    qzero(&velocity);
    if (!fe_func_00382468(bolt_coin_sparkle_odds_us)) {
        /* The direction test sits in the argument list and the two sizes and the colour are block
         * elements, as in rac2's part_spawn_trail_puff: their addresses are taken before the test's call. */
        particle_spawn_sparkle(m+0x10,bolt_coin_sparkle_sizes_us[0],D_L01_001DC340_002F9350[1],bolt_coin_sparkle_life_us,D_L01_001DC320_002F9350[1],2,fe_func_00382468(1) ? -D_L01_001DC348_002F9350 : D_L01_001DC348_002F9350,&zero_vector_us_l01,0.0f,0);
    }
    effect=particle_spawn_still(m+0x10,bolt_coin_glint_tuning_us,0,0,0,2,0,0,D_L01_001DC310_002F9350);
    if(effect) effect[2]=*follow_sparkle_textures_us;
    if(!disabled && (D_L01_001DFBC0_002F9350 & 1)) {
        vec_random_direction_length(&position,0.0f,0.05f);
        vec_add_ba(&position,&position,m+0x10);
        velocity.z=-(fe_func_003824E0(D_L01_001DC308_002F9350,D_L01_001DC30C_002F9350)*0.016666668f);
        life=fe_func_00382498(D_L01_001DC320_002F9350[5],D_L01_001DC320_002F9350[6]);
        { f32 blend=fe_func_003824E0(0.0f,1.0f); color=fe_func_0038DBD8(D_L01_001DC320_002F9350[2],D_L01_001DC320_002F9350[3],blend); }
        particle_spawn_drift(&position,&velocity,color,life,fe_func_00382468(255)&255,0,64,0,D_L01_001DC318_002F9350);
    }
}
/* localdecomp:end func_L01_002F9350 */
