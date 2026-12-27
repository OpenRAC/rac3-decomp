#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_07.h"
#include "names/levels/shared.h"
#include "pvars/annihilation_nation.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/gameplay_types.h"

/* localdecomp:start func_L07_003A7AC0 */

extern void copy_memory_aligned(void *, void *, s32);
extern f32 lerp(f32, f32, f32);
extern s32 lerp_int(s32, s32, f32);

/* Blends two whip shape presets into dst by t, taking one outright at either end. */
void whip_shape_lerp(WhipShape *dst, WhipShape *from, WhipShape *to, f32 t)
{
    if (from == to || t <= 0.0f) {
        copy_memory_aligned(dst, from, 0x20);
    } else if (t >= 1.0f) {
        copy_memory_aligned(dst, to, 0x20);
    } else {
        dst->unk_00 = lerp(from->unk_00, to->unk_00, t);
        dst->unk_04 = lerp(from->unk_04, to->unk_04, t);
        dst->scale = lerp(from->scale, to->scale, t);
        dst->unk_0C = lerp(from->unk_0C, to->unk_0C, t);
        dst->unk_10 = lerp(from->unk_10, to->unk_10, t);
        dst->unk_14 = lerp_int(from->unk_14, to->unk_14, t);
        dst->unk_15 = lerp_int(from->unk_15, to->unk_15, t);
        dst->unk_16 = lerp_int(from->unk_16, to->unk_16, t);
        dst->unk_17 = lerp_int(from->unk_17, to->unk_17, t);
    }
}
/* localdecomp:end func_L07_003A7AC0 */

/* localdecomp:start func_L07_003A7C10 */
typedef struct {
    u8 pad0[0xE0];
    vu0_q position;
    u8 padF0[0x25C0 - 0xF0];
    void *moby;
} WhipHeroTarget;
extern u8 *attack_target_mobys[];
extern struct Hero hero;
/* Checks the whip against every moby except its owner, and against the hero. */
void whip_hit_check(struct Moby *moby)
{
    extern f32 vec_distance_squared(void *, void *);
    extern void whip_hit_moby(struct Moby *, void *, vu0_q *, f32);
    u8 *vars = moby->pvar;
    f32 reach_squared = vec_distance_squared(vars, vars + 0x130);
    s32 index;
    struct Moby *other;
    vu0_q position;
    for (index = 0; (other = attack_target_mobys[index]) != 0; index++) {
        if (other != moby->parent) {
            position = *(vu0_q *)&other->position;
            whip_hit_moby(moby, other, &position, reach_squared);
        }
    }
    position = (*(WhipHeroTarget *)&hero).position;
    whip_hit_moby(moby, hero.body_moby, &position, reach_squared);
}
/* localdecomp:end func_L07_003A7C10 */

/* localdecomp:start func_L07_003A7CB8 */
extern float D_001DE3E4_sda;
extern float D_001DE3D4_sda;
__asm__(".extern D_001DE3E4_sda, 4");
__asm__(".extern D_001DE3D4_sda, 4");
extern struct Moby *hero_moby __attribute__((section(".data")));
/* Damages one moby if it is close enough to the rope: finds the nearest rope segment and pushes
   the victim along that segment's motion. */
void whip_hit_moby(struct Moby *whip, void *victim, vu0_q *position, f32 reach_squared) {
    extern f32 dist2_xy(void *, void *);
    extern f32 vec_distance_squared(void *, void *);
    extern void segment_closest_point(void *, void *, void *, void *);
    extern void vec_scale(void *, void *, f32);
    extern void moby_set_triggered(void *, s32);
    extern void damage_queue_add(void *, void *, s32, void *, void *, f32);
    vu0_q direction, projected, point;
    struct WhipVars *vars=whip->pvar;
    s32 point_address=(s32)&point;
    s32 projected_address;
    s32 direction_address;
    s32 nearest=0;
    s32 i, neighbor, offset;
    u8 *cur;
    f32 closest, d, prev, scale;
    point=*position;
    closest=dist2_xy((void *)point_address,(u8 *)whip+0x10);
    if (reach_squared < closest) return;
    cur=vars->point;
    i=1;
    projected_address=(s32)&projected;
    for (;i<19;i++,cur+=16) {
        d=dist2_xy((void *)point_address,cur);
        if (d<closest) { closest=d; nearest=i; }
    }
    offset=nearest*16;
    prev=dist2_xy((void *)point_address,(u8 *)vars+(offset-16));
    neighbor=nearest+1;
    d=dist2_xy((void *)point_address,(u8 *)vars+(offset+16));
    if (prev<d) neighbor=nearest-1;
    segment_closest_point((void *)projected_address,(u8 *)vars+nearest*16,(u8 *)vars+neighbor*16,(void *)point_address);
    d=vec_distance_squared((void *)point_address,(void *)projected_address);
    if (D_001DE3E4_sda*D_001DE3E4_sda < d) return;
    __asm__ __volatile__("lqc2 $vf2, 0x140(%0)\n\tlqc2 $vf1, 0(%0)" : : "r"((u8 *)vars+nearest*16) : "vf1", "vf2");
    direction_address=(s32)&direction;
    __asm__ __volatile__("vsub.xyz $vf1, $vf1, $vf2" : : : "vf1", "vf2");
    scale=D_001DE3D4_sda;
    __asm__ __volatile__("sqc2 $vf1, %0" : "=m"(direction) : : "vf1");
    vec_scale((void *)direction_address,(void *)direction_address,scale);
    if (whip==hero_moby) moby_set_triggered(whip->parent,1);
    damage_queue_add(victim,whip,0x10001,(void *)projected_address,(void *)direction_address,(f32)vars->damage);
}
/* localdecomp:end func_L07_003A7CB8 */

/* localdecomp:start func_L07_003A7E88 */
__asm__(".extern D_001DE3E8, 4");
__asm__(".extern D_001DE3EC, 4");
extern s32 whip_ribbon_color;
extern s32 whip_ribbon_glow_color;
/* Draw callback: draws each rope segment of the whip and an effect along it, scrolling its
   texture; does nothing once the moby is dead. */
void whip_draw(struct Moby *moby) {
    extern void beam_segment_draw(void *,void *,void *);
    extern f32 rand_range(f32,f32);
    extern void ribbon_chain_draw(void *,s32,s32,s32,s32,s32,f32,f32);
    vu0_q from,to;
    vu0_q *p;
    struct BeamSegmentVars *vars;
    s32 i;
    f32 width,jitter;
    if (moby == 0 || moby->state == 0xFE || moby->state == 0xFD) return;
    vars = moby->pvar;
    vars->unk_2B0 += 0.1f;
    if (vars->unk_2B0 >= 4.0f) vars->unk_2B0 -= 4.0f;
    p = (vu0_q *)&vars->unk_10;
    for (i=0; i<19; i++) {
        from=p[-1];
        to=p[0];
        p++;
        beam_segment_draw(moby,&from,&to);
    }
    width=rand_range(0.03f,0.05f);
    jitter=rand_range(3.0f,5.0f);
    if (moby->behavior == 1) {
        width=rand_range(0.05f,0.07f);
        jitter=rand_range(3.0f,5.0f);
    }
    ribbon_chain_draw(vars,19,79,whip_ribbon_color,whip_ribbon_glow_color,0,width,jitter);
}
/* localdecomp:end func_L07_003A7E88 */
