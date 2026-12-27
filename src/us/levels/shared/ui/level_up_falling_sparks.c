#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "common.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "structs/moby.h"
#include "structs/shared_ui_records.h"
extern struct Hero hero_us;
extern void level_up_falling_sparks_us(struct Moby *);
extern vu0_v4 level_up_falling_points_us[];

/* localdecomp:start func_L01_00318258 */
extern f32 level_up_spark_core_size_us, level_up_spark_glow_size_us;
__asm__(".extern D_L01_001DC820, 4");
__asm__(".extern D_L01_001DC824, 4");
/* Spawns a two-layer sparkle of random alpha at each of the 25 scattered points and lets the
   point sink against the level's up; blue for a milestone increase, orange for a minor one. */
void level_up_falling_sparks_us(struct Moby *object) {
    extern s32 rand_int_us(s32, s32);
    extern u8 *particle_spawn_sparkle(void *, s32, u32, s32, s32, void *, s32, f32, f32, f32);
    extern void gravity_up(s32, void *);
    extern void vec_set_length_us(f32 *, f32 *, f32);
    vu0_v4 zero;
    vu0_v4 delta;
    s32 color1 = 0x7F2020;
    s32 color2 = 0xFF4040;
    vu0_v4 *p;
    s32 i;
    s32 next;
    s32 alpha;
    u8 *particle;
    qzero(&zero);
    if (((struct AcidModRestoreColorVars *)object->pvar)->unk_18) {
        color1=0x204060;
        color2=0x4080FF;
    }
    for (i = 0; i < 25; i++) {
        p=&level_up_falling_points_us[i];
        alpha=rand_int_us(0,111)<<24;

        particle=particle_spawn_sparkle(p,12,color1|alpha,0,1,&zero,0,level_up_spark_core_size_us*0.5f,level_up_spark_core_size_us,0.0f);
        if(particle) particle[9]=116;
        particle=particle_spawn_sparkle(p,12,color2|alpha,1,1,&zero,0,level_up_spark_glow_size_us*0.5f,level_up_spark_glow_size_us,0.0f);
        if(particle) particle[9]=116;
        gravity_up((s32)hero_us.body_moby+16,&delta);
        vec_set_length_us((f32 *)&delta,(f32 *)&delta,-0.00277777785f);
        vec_add_ba(p,p,&delta);
    }
}
/* localdecomp:end func_L01_00318258 */
