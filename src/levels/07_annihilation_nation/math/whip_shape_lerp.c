#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_07.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L07_003A7AC0 */
typedef struct {
    f32 f0;
    f32 f4;
    f32 f8;
    f32 fC;
    f32 f10;
    u8 b14;
    u8 b15;
    u8 b16;
    u8 b17;
} WhipShape;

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
        dst->f0 = lerp(from->f0, to->f0, t);
        dst->f4 = lerp(from->f4, to->f4, t);
        dst->f8 = lerp(from->f8, to->f8, t);
        dst->fC = lerp(from->fC, to->fC, t);
        dst->f10 = lerp(from->f10, to->f10, t);
        dst->b14 = lerp_int(from->b14, to->b14, t);
        dst->b15 = lerp_int(from->b15, to->b15, t);
        dst->b16 = lerp_int(from->b16, to->b16, t);
        dst->b17 = lerp_int(from->b17, to->b17, t);
    }
}
/* localdecomp:end func_L07_003A7AC0 */

/* localdecomp:start func_L07_003A7C10 */
typedef int Q_003A7C10 __attribute__((mode(TI)));
typedef struct {
    u8 pad0[0xE0];
    Q_003A7C10 position;
    u8 padF0[0x25C0 - 0xF0];
    void *moby;
} WhipHeroTarget;
typedef struct { u8 pad0[0x68]; u8 *vars; u8 pad6C[0xB8 - 0x6C]; u8 *owner; } WhipMoby;
extern u8 *attack_target_mobys[];
extern WhipHeroTarget hero;
/* Checks the whip against every moby except its owner, and against the hero. */
void whip_hit_check(WhipMoby *moby)
{
    extern f32 vec_distance_squared(void *, void *);
    extern void whip_hit_moby(WhipMoby *, void *, Q_003A7C10 *, f32);
    u8 *vars = moby->vars;
    f32 reach_squared = vec_distance_squared(vars, vars + 0x130);
    s32 index;
    u8 *other;
    Q_003A7C10 position;
    for (index = 0; (other = attack_target_mobys[index]) != 0; index++) {
        if (other != moby->owner) {
            position = *(Q_003A7C10 *)(other + 0x10);
            whip_hit_moby(moby, other, &position, reach_squared);
        }
    }
    position = hero.position;
    whip_hit_moby(moby, hero.moby, &position, reach_squared);
}
/* localdecomp:end func_L07_003A7C10 */

/* localdecomp:start func_L07_003A7CB8 */
extern float D_001DE3E4_sda;
extern float D_001DE3D4_sda;
__asm__(".extern D_001DE3E4_sda, 4");
__asm__(".extern D_001DE3D4_sda, 4");
extern WhipMoby *hero_moby __attribute__((section(".data")));
/* Damages one moby if it is close enough to the rope: finds the nearest rope segment and pushes
   the victim along that segment's motion. */
void whip_hit_moby(WhipMoby *whip, void *victim, Q_003A7C10 *position, f32 reach_squared) {
    extern f32 dist2_xy(void *, void *);
    extern f32 vec_distance_squared(void *, void *);
    extern void segment_closest_point(void *, void *, void *, void *);
    extern void vec_scale(void *, void *, f32);
    extern void moby_set_triggered(void *, s32);
    extern void damage_queue_add(void *, void *, s32, void *, void *, f32);
    Q_003A7C10 direction, projected, point;
    u8 *vars=whip->vars;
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
    cur=vars+16;
    i=1;
    projected_address=(s32)&projected;
    for (;i<19;i++,cur+=16) {
        d=dist2_xy((void *)point_address,cur);
        if (d<closest) { closest=d; nearest=i; }
    }
    offset=nearest*16;
    prev=dist2_xy((void *)point_address,vars+(offset-16));
    neighbor=nearest+1;
    d=dist2_xy((void *)point_address,vars+(offset+16));
    if (prev<d) neighbor=nearest-1;
    segment_closest_point((void *)projected_address,vars+nearest*16,vars+neighbor*16,(void *)point_address);
    d=vec_distance_squared((void *)point_address,(void *)projected_address);
    if (D_001DE3E4_sda*D_001DE3E4_sda < d) return;
    __asm__ __volatile__("lqc2 $vf2, 0x140(%0)\n\tlqc2 $vf1, 0(%0)" : : "r"(vars+nearest*16) : "vf1", "vf2");
    direction_address=(s32)&direction;
    __asm__ __volatile__("vsub.xyz $vf1, $vf1, $vf2" : : : "vf1", "vf2");
    scale=D_001DE3D4_sda;
    __asm__ __volatile__("sqc2 $vf1, %0" : "=m"(direction) : : "vf1");
    vec_scale((void *)direction_address,(void *)direction_address,scale);
    if (whip==hero_moby) moby_set_triggered(whip->owner,1);
    damage_queue_add(victim,whip,0x10001,(void *)projected_address,(void *)direction_address,(f32)vars[0x2BB]);
}
/* localdecomp:end func_L07_003A7CB8 */

/* localdecomp:start func_L07_003A7E88 */
typedef int Q_003A7E88 __attribute__((mode(TI)));
__asm__(".extern D_001DE3E8, 4");
__asm__(".extern D_001DE3EC, 4");
extern s32 whip_ribbon_color;
extern s32 whip_ribbon_glow_color;
/* Draw callback: draws each rope segment of the whip and an effect along it, scrolling its
   texture; does nothing once the moby is dead. */
void whip_draw(u8 *moby) {
    extern void beam_segment_draw(void *,void *,void *);
    extern f32 rand_range(f32,f32);
    extern void ribbon_chain_draw(void *,s32,s32,s32,s32,s32,f32,f32);
    Q_003A7E88 from,to;
    Q_003A7E88 *p;
    u8 *vars;
    s32 i;
    f32 width,jitter;
    if (moby == 0 || moby[0x20] == 0xFE || moby[0x20] == 0xFD) return;
    vars = *(u8 **)(moby+0x68);
    *(f32 *)(vars+0x2B0) += 0.1f;
    if (*(f32 *)(vars+0x2B0) >= 4.0f) *(f32 *)(vars+0x2B0) -= 4.0f;
    p = (Q_003A7E88 *)(vars+0x10);
    for (i=0; i<19; i++) {
        from=p[-1];
        to=p[0];
        p++;
        beam_segment_draw(moby,&from,&to);
    }
    width=rand_range(0.03f,0.05f);
    jitter=rand_range(3.0f,5.0f);
    if (moby[0x95] == 1) {
        width=rand_range(0.05f,0.07f);
        jitter=rand_range(3.0f,5.0f);
    }
    ribbon_chain_draw(vars,19,79,whip_ribbon_color,whip_ribbon_glow_color,0,width,jitter);
}
/* localdecomp:end func_L07_003A7E88 */
