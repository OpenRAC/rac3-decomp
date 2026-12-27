#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/shared_ui_records.h"
#include "structs/ui_types.h"

/*
 * NTSC-U version of `freeze_puffs_spawn` in src/levels/shared/ui/death_list_update.c: the effect
 * call passes 150 in place of 125 (60 Hz).
 */
/* localdecomp:start func_L01_00315180 */
#include "vu0.h"
extern u8 D_L01_001D66B0_00315180[] __attribute__((section(".sdata")));
extern f32 raycast_down_height_us(void *, s32, s32, f32);
extern s32 moby_shadow_shapes_build_to_us(void *, s32);
extern void rand_direction_us(void *, f32, f32);
extern f32 rand_range_us(f32, f32);
extern s32 rand_below_us(s32);
extern void vec3_lerp_us(void *, void *, void *, f32);
extern void particle_spawn_tinted_debris_us(void *, void *, s32, u8, f32, f32);
/* Spawns cold puffs on a frozen moby: five times over, one puff at a random point of each of its
   collision spheres and capsules. */
void freeze_puffs_spawn_us(struct DeathListRecord *m) {
    vu0_v4 a,b,c;
    f32 f=raycast_down_height_us(&m->bounds,0,0,0.5f);
    s32 count=moby_shadow_shapes_build_to_us(m,0);
    s32 i,n;
    Scratch *p;
    for(i=0;i<5;i++) {
        if(count) {
            p=(Scratch *)0x70000000; /* EE scratchpad results. */
            for(n=0;n<count;n++,p++) {
                f32 size;
                if(p->b.w==0.0f) {
                    a=p->a;
                    a.w=1.0f;
                    rand_direction_us(&b,0.0f,p->a.w);
                    vec_add_ab(&a,&a,&b);
                    size=rand_range_us(0.7f,1.0f)*p->a.w;
                    particle_spawn_tinted_debris_us(&a,D_L01_001D66B0_00315180,150,rand_below_us(2),size,f);
                } else {
                    a=p->a;
                    b=p->b;
                    a.w=1.0f;
                    b.w=1.0f;
                    vec3_lerp_us(&c,&a,&b,rand_range_us(0.0f,1.0f));
                    c.x+=rand_range_us(-p->a.w*0.4f,p->a.w*0.4f);
                    c.y+=rand_range_us(-p->a.w*0.4f,p->a.w*0.4f);
                    c.z+=rand_range_us(-p->a.w*0.4f,p->a.w*0.4f);
                    size=rand_range_us(0.7f,1.0f)*p->a.w;
                    particle_spawn_tinted_debris_us(&c,D_L01_001D66B0_00315180,150,rand_below_us(2),size,f);
                }
            }
        }
    }
}
/* localdecomp:end func_L01_00315180 */
