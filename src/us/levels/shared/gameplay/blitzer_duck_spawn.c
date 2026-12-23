#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_003DA3F0 (src/levels/shared/L01_003D9510.c). */
#include "common.h"
#include "vu0.h"
extern s32 D_L01_001D6740_003D8840;
extern u8 D_L01_001E24B0_003D8840[] __attribute__((section(".sdata")));

/* localdecomp:start func_L01_003D8840 */
#include "vu0.h"
typedef int Q_003DA3F0 __attribute__((mode(TI)));
typedef vu0_v4 V_003DA3F0;
extern s32 D_L01_001D6740_003D8840;
extern s32 D_L01_001D673C_003D8840;
extern s32 D_L01_001D67B0_003D8840;
extern s32 level_current_us;
__asm__(".extern D_001D545C, 16");
extern s32 D_L01_001DDBF0_003D8840;
extern vu0_v4 D_L01_001E2A40_003D8840;
__asm__(".extern D_L01_001DDBF0_003D8840, 4");
u8 *blitzer_duck_spawn_us(u8 *old) {
    extern u8 *func_003BCFB0(s32,s32);
    extern f32 func_0037E250(f32,f32);
    extern void duck_v5_clear(void);
    extern void duck_v5_spawn_us(void *);
    extern void skill_point_award(s32);
    extern void gravity_up(void *,void *);
    extern void func_00388830(void *,void *,f32);
    extern void func_00388758(void *,void *,void *);
    extern void func_00388E38(void *,void *);
    extern void func_003BF360(void *,void *);
    extern void moby_killed_us(void *,s32,s32);
    extern u8 *func_0037E0B8(u8 *);
    extern void func_003BD360(u8 *);
    extern void moby_set_state(u8 *,s32,s32);
    extern void func_003C26C8(void *);
    V_003DA3F0 a,b,c;
    f32 matrix[16] __attribute__((aligned(16)));
    u8 *obj=func_003BCFB0(0x1D3E,0x100);
    u8 *v,*h,*rotation;
    s32 i;
    if (obj) {
        obj[0x30]=127; *(u16 *)(obj+0x32)=127; obj[0x31]=1;
        *(Q_003DA3F0 *)(obj+0x10)=*(Q_003DA3F0 *)(old+0x10);
        v=*(u8 **)(obj+0x68);
        *(f32 *)(v+0)=func_0037E250(4.0f,5.5f);
        *(f32 *)(v+4)=func_0037E250(5.5f,6.5f);
        *(u32 *)(obj+0x78)=0x80808080;
        *(f32 *)(obj+0x2C)=*(f32 *)(*(u8 **)(obj+0x24)+0x24)*0.7f;
        *(f32 *)(v+8)=func_0037E250(0.0218166169f,0.0581776462f);
        *(s32 *)(v+0x24)=-1;
        *(s32 *)(v+0x30)=-1;
        *(s32 *)(v+0x3C)=0;
        *(s32 *)D_L01_001E24B0_003D8840=60;
        D_L01_001DDBF0_003D8840=0;
        duck_v5_clear();
        for(i=63;i>=0;i--) duck_v5_spawn_us(&a);
        if(level_current_us==5 && *(s16 *)(old+0xAA)==0x19DB) {
            if(++D_L01_001D67B0_003D8840>=15) skill_point_award(7);
        }
        if(D_L01_001D6740_003D8840 || D_L01_001D673C_003D8840) {
            gravity_up(obj+0x10,&a);
            rotation=obj+0xF0;
            func_00388830(&a,&a,-1.0f);
            vec_sub_ba(&b,&D_L01_001E2A40_003D8840,obj+0x10);
            func_00388830(&b,&b,1.0f);
            func_00388758(&b,&b,&a);
            func_00388758(&c,&b,&a);
            *(Q_003DA3F0 *)(obj+0xC0)=*(Q_003DA3F0 *)&c;
            *(Q_003DA3F0 *)(obj+0xD0)=*(Q_003DA3F0 *)&b;
            *(Q_003DA3F0 *)(obj+0xE0)=*(Q_003DA3F0 *)&a;
            *(Q_003DA3F0 *)(obj+0xF0)=*(Q_003DA3F0 *)(obj+0x10);
            func_00388E38(matrix,obj+0xC0);
            func_003BF360(matrix,rotation);
        }
        *(s32 *)(v+0x48)=0;
        *(s32 *)(v+0x4C)=10;
        if(*(u16 *)(obj+0x34)&0x1000) moby_killed_us(old,0,3);
        h=func_0037E0B8(old);
        if(h && h[0xE]==1) h[0xE]=2;
        else func_003BD360(old);
        *(s32 *)(v+0x28)=0;
        *(s32 *)(v+0x20)=3000;
        *(s32 *)(obj+0x98)=*(s32 *)(*(u8 **)(obj+0x24)+0x10);
        moby_set_state(obj,0,-1);
        if(obj[0x43]!=1) func_003BE4F0(obj,1,0,0);
        func_003C26C8(obj);
    }
    return obj;
}
/* localdecomp:end func_L01_003D8840 */
