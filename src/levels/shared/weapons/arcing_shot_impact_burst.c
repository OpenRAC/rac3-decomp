#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad[104];
    s32 f68;
} Moby_0031BEF0;
typedef struct {
    u8 pad0[0x24];
    u8 *x24;
    u8 pad28[0xC];
    u16 h34;
} T_31DB28;
typedef struct {
    u8 pad0[0x18];
    u8 b18;
    u8 b19;
    s16 h1A;
    u8 pad1C[0x14];
} H_31DB28;
typedef struct {
    u8 pad0[0x6C];
    f32 f6C;
    u8 pad70[0x80];
} G_31DB28;
typedef struct {
    u8 pad0[0x18];
    T_31DB28 *x18;
} D_31DB28;
typedef struct { u8 b[320]; } E320_321CB8;
typedef struct { u8 b[160]; } E160_321CB8;
typedef struct { u8 x0; u8 x1; u8 pad[238]; } E240_321CB8;
typedef struct { u8 pad[80]; s32 idx; } Sub_00322E00;
typedef struct { u8 pad[104]; Sub_00322E00 *sub; } Moby_00322E00;

extern vu0_v4 D_L01_001E29C0;
extern G_31DB28 D_L01_002C5600[];

/* localdecomp:start func_L01_0031E3B8 */
typedef int Q_0031E3B8 __attribute__((mode(TI)));
typedef union { Q_0031E3B8 q; f32 f[4]; } Vec_0031E3B8;
typedef struct { u8 pad[0x16C]; u8 *colors; } Config_0031E3B8;
extern Config_0031E3B8 D_L01_00221098_0031E3B8[];
extern Vec_0031E3B8 D_001A4EC0[];
extern u8 D_001425C0[];
/* Impact burst: five smoke puffs and two glows near position. It first moves the caller's
   position 0.3 toward the camera. flag picks the particle settings for a hit on a moby rather
   than on the world, and the glow color depends on the weapon's level. */
void func_L01_0031E3B8(u8 *position, s32 unused, s32 flag, u8 *source) {
    extern f32 func_003824E0(f32,f32);
    extern f32 func_L01_00443A18(f32,f32);
    extern void func_0038CE20(f32 *,void *,f32);
    extern u8 *func_L01_004669B0_0031E3B8(void *, f32, f32, f32, f32, s32, void *, u32, s32);
    extern f32 func_00382538(void);
    extern void func_00382760(f32 *,f32,f32,f32);
    extern void func_0038CF68(void *, void *, f32);
    extern s32 func_00382498(s32,s32);
    extern u8 *func_L01_004708C8(void *,void *,s32,s32,f32,f32,s32,s32,s32,s32,s32);
    f32 velocity[4], at[4], smoke[4];
    s32 i;
    s32 j;
    s32 life;
    s32 color_index;
    f32 size, heading, angle;
    u8 *particle;
    u8 *glow;
    for(i=0;i<5;i++) {
        func_0038CE20(velocity,D_001A4EC0,-(func_003824E0(0.1f,1.5f)*0.020000001f));
        life=func_L01_00443A18(1.0f,2.0f);
        size=func_003824E0(0.15f,0.35f)*210000.0f;
        at[0]=*(f32 *)(position+0)+func_L01_00443A18(0.0f,0.1f);
        at[1]=*(f32 *)(position+4)+func_L01_00443A18(0.0f,0.1f);
        at[2]=*(f32 *)(position+8)+func_L01_00443A18(0.0f,0.1f);
        particle=func_L01_004669B0_0031E3B8(&at,0.0f,1.0f,1.01f,size,life,velocity,0x7F101010,0);
        if(particle) {
            u8 *v=particle+0x20;
            *(s16 *)(particle+0xA)=75;
            particle[3]=0x44;
            particle[9]=0x44;
            *(f32 *)(v+0x1C)=4.0f;
            *(s32 *)(v+4)=3;
            v[0xA]=0x30;
            v[0xB]=particle[0xA];
        }
    }
    color_index=1;
    if(((E240_321CB8 *)D_L01_002C5600)[D_001425C0[0x7F]].x1>=4) color_index=3;
    for(j=0;j<2;j++) {
        angle=func_003824E0(-0.9599310755729675f,-1.3962634f);
        heading=func_00382538();
        func_00382760(velocity,func_003824E0(0.0f,0.5f)*0.020000001f,heading,angle);
        vec_sub_ab(at, &D_L01_001E29C0, position);
        func_0038CF68(at,at,0.3f);
        vec_add_ba(position, position, at);
        size=func_003824E0(50000.0f,75000.0f);
        smoke[0]=*(f32 *)(position+0)+func_L01_00443A18(0.0f,0.02f);
        smoke[1]=*(f32 *)(position+4)+func_L01_00443A18(0.0f,0.02f);
        smoke[2]=*(f32 *)(position+8)+func_L01_00443A18(0.0f,0.02f);
        if(flag) {
            glow=func_L01_004708C8(smoke,velocity,0x78FFFFFF,0x101E1E1E,size,0.1f,func_00382498(8,17),1,1,-1,1);
            if(glow) glow[2]=D_L01_00221098_0031E3B8[0].colors[color_index];
        } else {
            glow=func_L01_004708C8(smoke,velocity,0x78FFFFFF,0x101E1E1E,size,0.1f,func_00382498(21,50),1,1,-1,1);
            if(glow) glow[2]=D_L01_00221098_0031E3B8[0].colors[color_index];
        }
    }
}
/* localdecomp:end func_L01_0031E3B8 */
