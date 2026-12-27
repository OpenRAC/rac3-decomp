#include "names/us/levels/data_01.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "common.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "structs/globals_gameplay.h"
extern struct Hero hero_us;

/* localdecomp:start func_L01_004C3E68 */
#include "vu0.h"
extern s32 game_mode_current_us;
__asm__(".extern D_L01_001D6694,16");
extern s32 level_custom_gravity_us,gravity_cylinder_mode;
__asm__(".extern D_L01_001D673C,4\n.extern D_L01_001D6740,4");
extern s32 landing_normal_index_us;
__asm__(".extern D_L01_001DB040,4");
extern struct CollResult coll_result_us;
extern vu0_v4 D_L01_001E2A40_004C3E68;
extern vu0_v4 landing_normal_sum_us __attribute__((section(".sdata")));
extern vu0_v4 landing_normal_history_us[];

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ vu0_q unk_10;
} ThrowLandingFindContext;

/* Simulates a thrown object from start under gravity until it hits the world, giving the landing
   point, the surface normal (averaged over the last 15 results), the moby hit and the hit
   material. Returns 1 on a hit; 0 when it falls 20 units without one, times out, or the game is
   not in normal play. */
s32 throw_landing_find_us(vu0_v4 *start,vu0_v4 *initialVelocity,
                      vu0_v4 *outPosition,vu0_v4 *outDirection,
                      void *skip,s32 *outHit,s32 *outIndex,f32 step) {
    extern s32 projectile_curve_acquire(u8 *,vu0_q *,f32,f32,f32);
    extern void projectile_curve_update(s32,vu0_v4 *,vu0_v4 *);
    extern void projectile_gravity(void *,void *,f32);
    extern s32 coll_line_us(void *,void *,s32,void *,s32);
    extern s32 collision_hit_material_us(void);
    extern s32 timer_tick_us(void *);
    extern void vec_scale_us(vu0_v4 *,vu0_v4 *,f32);
    extern void vec_set_length_us(vu0_v4 *,vu0_v4 *,f32);
    extern void projectile_curve_release(int);
    vu0_v4 position,velocity,previous;
    u8 context[0x100] __attribute__((aligned(16)));
    s32 remaining;
    s32 result=0;
    s32 index,i;
    struct Hero *gbase=&hero_us;
    if (gbase->state==0x74 || game_mode_current_us) return 0;
    ((ThrowLandingFindContext *)context)->unk_10=*(vu0_q *)start;
    index=projectile_curve_acquire(context,0,1.0f,1.0f,1.0f);
    velocity=*initialVelocity;
    previous=*start;
    position=*start;
    remaining=300;
    while(!timer_tick_us(&remaining)) {
        previous=position;
        for(i=0;i<10;i++) {
            projectile_curve_update(index,&velocity,0);
            vec_add_ab(&position, &position, &velocity);
            ((ThrowLandingFindContext *)context)->unk_10=*(vu0_q *)&position;
            projectile_gravity(&position,&velocity,step);
        }
        if (coll_line_us(&previous,&position,0x12,skip,0)) {
            s32 hitIndex=collision_hit_material_us();
            if (coll_result_us.surface>0 || hitIndex!=-1) {
                if (outIndex) *outIndex=hitIndex;
                *(vu0_q *)outPosition=*(vu0_q *)&coll_result_us.pos;
                break;
            }
        }
        if (!level_custom_gravity_us && !gravity_cylinder_mode && !hero_us.gravity_boots_on) {
            if (20.0f < fabs_asm(start->z-position.z)) {
                remaining=0;
                break;
            }
        }
    }
    if (remaining) {
        vec_scale_us(outDirection,&coll_result_us.normal,0.0009765625f);
        vec_set_length_us(outDirection,outDirection,1.0f);
        if (outHit) *outHit=coll_result_us.moby;
        vec_sub_ab(&previous, outPosition, &D_L01_001E2A40_004C3E68);
        result=1;
        vec_scale_us(&previous,&previous,0.94f);
        vec_add_ba(outPosition, &previous, &D_L01_001E2A40_004C3E68);
    }
    landing_normal_index_us++;
    *(vu0_q *)&landing_normal_history_us[landing_normal_index_us%15]=*(vu0_q *)outDirection;
    qzero(&landing_normal_sum_us);
    {
    s32 j;
    for(j=0;j<15;j++) {
        vec_add_ab(&landing_normal_sum_us, &landing_normal_sum_us, &landing_normal_history_us[j]);
    }
    }
    vec_set_length_us(outDirection,&landing_normal_sum_us,1.0f);
    projectile_curve_release(index);
    return result;
}
/* localdecomp:end func_L01_004C3E68 */
