#include "names/us/levels/data_01.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_004C7A18 (src/levels/shared/L01_004C6618.c). */
#include "common.h"
typedef int u128_4C4A18 __attribute__((mode(TI)));
typedef struct {
    u8 pad0[872];
    s16 x368;
    u8 pad36A[8790];
    u8 *x25C0;
} NitroArcHero;
typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) Vec4_004C4AD8;
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
extern NitroArcHero hero_us;

/* localdecomp:start func_L01_004C3E68 */
#include "vu0.h"
typedef struct {
    u8 pad0[0x18];
    s32 hit;
    s32 count;
    Vec4_004C4AD8 position;
    u8 pad30[0x10];
    Vec4_004C4AD8 normal;
} Hit_004C7A18;
extern NitroArcHero hero_us;
extern s32 game_mode_current_us;
__asm__(".extern D_L01_001D6694,16");
extern s32 level_custom_gravity_us,gravity_cylinder_mode;
__asm__(".extern D_L01_001D673C,4\n.extern D_L01_001D6740,4");
extern s32 landing_normal_index_us;
__asm__(".extern D_L01_001DB040,4");
extern Hit_004C7A18 coll_result_us;
extern Vec4_004C4AD8 D_L01_001E2A40_004C3E68;
extern Vec4_004C4AD8 landing_normal_sum_us __attribute__((section(".sdata")));
extern Vec4_004C4AD8 landing_normal_history_us[];
s32 throw_landing_find_us(Vec4_004C4AD8 *start,Vec4_004C4AD8 *initialVelocity,
                      Vec4_004C4AD8 *outPosition,Vec4_004C4AD8 *outDirection,
                      void *skip,s32 *outHit,s32 *outIndex,f32 step) {
    extern s32 projectile_curve_acquire(u8 *,u128_4C4A18 *,f32,f32,f32);
    extern void projectile_curve_update(s32,Vec4_004C4AD8 *,Vec4_004C4AD8 *);
    extern void projectile_gravity(void *,void *,f32);
    extern s32 func_003CE740(void *,void *,s32,void *,s32);
    extern s32 func_003D00C0(void);
    extern s32 func_00388398(void *);
    extern void func_003886E8(Vec4_004C4AD8 *,Vec4_004C4AD8 *,f32);
    extern void func_00388830(Vec4_004C4AD8 *,Vec4_004C4AD8 *,f32);
    extern void projectile_curve_release(int);
    Vec4_004C4AD8 position,velocity,previous;
    u8 context[0x100] __attribute__((aligned(16)));
    s32 remaining;
    s32 result=0;
    s32 index,i;
    u8 *gbase=(u8 *)&hero_us;
    if (*(s32 *)(gbase+0x25C4)==0x74 || game_mode_current_us) return 0;
    *(u128_4C4A18 *)(context+0x10)=*(u128_4C4A18 *)start;
    index=projectile_curve_acquire(context,0,1.0f,1.0f,1.0f);
    velocity=*initialVelocity;
    previous=*start;
    position=*start;
    remaining=300;
    while(!func_00388398(&remaining)) {
        previous=position;
        for(i=0;i<10;i++) {
            projectile_curve_update(index,&velocity,0);
            vec_add_ab(&position, &position, &velocity);
            *(u128_4C4A18 *)(context+0x10)=*(u128_4C4A18 *)&position;
            projectile_gravity(&position,&velocity,step);
        }
        if (func_003CE740(&previous,&position,0x12,skip,0)) {
            s32 hitIndex=func_003D00C0();
            if (coll_result_us.count>0 || hitIndex!=-1) {
                if (outIndex) *outIndex=hitIndex;
                *(u128_4C4A18 *)outPosition=*(u128_4C4A18 *)&coll_result_us.position;
                break;
            }
        }
        if (!level_custom_gravity_us && !gravity_cylinder_mode && !hero_us.x368) {
            if (20.0f < fabs_asm(start->z-position.z)) {
                remaining=0;
                break;
            }
        }
    }
    if (remaining) {
        func_003886E8(outDirection,&coll_result_us.normal,0.0009765625f);
        func_00388830(outDirection,outDirection,1.0f);
        if (outHit) *outHit=coll_result_us.hit;
        vec_sub_ab(&previous, outPosition, &D_L01_001E2A40_004C3E68);
        result=1;
        func_003886E8(&previous,&previous,0.94f);
        vec_add_ba(outPosition, &previous, &D_L01_001E2A40_004C3E68);
    }
    landing_normal_index_us++;
    *(u128_4C4A18 *)&landing_normal_history_us[landing_normal_index_us%15]=*(u128_4C4A18 *)outDirection;
    qzero(&landing_normal_sum_us);
    {
    s32 j;
    for(j=0;j<15;j++) {
        vec_add_ab(&landing_normal_sum_us, &landing_normal_sum_us, &landing_normal_history_us[j]);
    }
    }
    func_00388830(outDirection,&landing_normal_sum_us,1.0f);
    projectile_curve_release(index);
    return result;
}
/* localdecomp:end func_L01_004C3E68 */
