#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of `level_up_spark_spawn` (src/levels/shared/L01_00314158.c). */
#include "common.h"
typedef struct { u8 pad0[0x25C0]; s32 x25C0; u8 pad25C4[0x2850 - 0x25C4]; s32 x2850; } DeathEntry;
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
extern DeathEntry hero_us;
extern void level_up_falling_sparks(u8 *);
extern DeathEntry hero_us;
extern vu0_v4 level_up_falling_points_us[];

/* localdecomp:start func_L01_00318258 */
extern f32 level_up_spark_core_size_us, level_up_spark_glow_size_us;
__asm__(".extern D_L01_001DC820, 4");
__asm__(".extern D_L01_001DC824, 4");
void level_up_falling_sparks(u8 *object) {
    extern s32 func_0037E208(s32, s32);
    extern u8 *particle_spawn_sparkle(void *, s32, u32, s32, s32, void *, s32, f32, f32, f32);
    extern void gravity_up(s32, void *);
    extern void func_00388830(f32 *, f32 *, f32);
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
    if (*(s32 *)(*(u8 **)(object+0x68)+0x18)) {
        color1=0x204060;
        color2=0x4080FF;
    }
    for (i = 0; i < 25; i++) {
        p=&level_up_falling_points_us[i];
        alpha=func_0037E208(0,111)<<24;

        particle=particle_spawn_sparkle(p,12,color1|alpha,0,1,&zero,0,level_up_spark_core_size_us*0.5f,level_up_spark_core_size_us,0.0f);
        if(particle) particle[9]=116;
        particle=particle_spawn_sparkle(p,12,color2|alpha,1,1,&zero,0,level_up_spark_glow_size_us*0.5f,level_up_spark_glow_size_us,0.0f);
        if(particle) particle[9]=116;
        gravity_up(hero_us.x25C0+16,&delta);
        func_00388830((f32 *)&delta,(f32 *)&delta,-0.00277777785f);
        vec_add_ba(p,p,&delta);
    }
}
/* localdecomp:end func_L01_00318258 */
