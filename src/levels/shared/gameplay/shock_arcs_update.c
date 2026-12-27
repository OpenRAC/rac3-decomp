#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001d66b0.h"
#include "names/levels/single/d_l01_001d673c.h"
#include "names/levels/single/d_l01_001e29c0.h"
#include "names/variants/levels/shared/gameplay/shock_arcs_update.h"
#include "pvars/shared_animation.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "structs/shared_effects_records.h"
#include "structs/shared_gameplay_records.h"
#include "structs/aquatos_records.h"
#include "structs/sound.h"
#include "structs/globals_gameplay.h"
#include "structs/weapon.h"
#include "structs/effects_types.h"
#include "structs/gameplay_types.h"
#include "structs/particle.h"
#include "structs/enemy.h"


/* declared by earlier blocks of L01_00348620.c, which this file was cut from */
extern s32 timer_tick_short(void *);
extern void vec_scale(f32 *, f32 *, f32);

/* localdecomp:start func_L01_0034D2F0 */
#include "vu0.h"
extern struct ShockArcs shock_arcs[];


/* Per-frame update of the arcs that belong to owner: places each end on its moby, advances the
   wobble (100 times faster while the arc is still reaching), extends the tip toward the target
   and, on arrival, queues the damage hit and throws sparks. An arc is freed once its linger time
   ends. */
void shock_arcs_update(struct Moby *shock_moby) {
    extern struct DamageRecord *moby_damage_record(void *);
    extern void gravity_direction(void *, f32 *, s32);
    extern void vec_scale(f32 *, f32 *, f32);
    extern f32 angle_add(f32, f32);
    extern f32 fast_cos(f32);
    extern f32 fast_sin(f32);
    extern void vec3_lerp(void *, void *, void *, f32);
    extern s32 timer_tick(void *);
    extern void vec_set_length(void *, void *, f32);
    extern void damage_info_fill(void *, void *, s32, f32, void *);
    extern void damage_queue(void *, void *);
    extern void shock_arc_sparks(void *, s32, s32);
    vu0_v4 delta;
    vu0_q damage[3];
    vu0_v4 first, second, temporary;
    s32 i;
    for (i = 0; i < 48; i++) {
        struct ShockArcsArc *arc = (u8 *)&shock_arcs[i];
        struct DamageRecord *damage_record;
        if (arc->unk_AC != shock_moby) continue;
        *(vu0_q *)&arc->unk_20 = *(vu0_q *)&arc->unk_40;
        if (arc->moby2) {
            damage_record = moby_damage_record(arc->moby2);
            if (damage_record) {
                gravity_direction(&((struct Moby *) arc->moby2)->position, (f32 *)&delta, 1);
                vec_scale((f32 *)&delta, (f32 *)&delta, damage_record->aim_height);
                vec_copy(&temporary, &delta);
                __asm__(
                    "lqc2 $vf2, %3\n\t"
                    "lqc2 $vf1, %4\n\t"
                    "sqc2 $vf2, %1\n\t"
                    "lqc2 $vf2, %5\n\t"
                    "vadd.xyz $vf1, $vf2, $vf1\n\t"
                    "sqc2 $vf1, %0\n\t"
                    "lqc2 $vf1, %0\n\t"
                    "lqc2 $vf2, %1\n\t"
                    "vadd.xyz $vf1, $vf1, $vf2\n\t"
                    "sqc2 $vf1, %2"
                    : "=m"(delta), "=m"(first), "=m"(arc->unk_20)
                    : "m"(arc->unk_20), "m"(*(vu0_v4 *)&*(vu0_q *)&((struct Moby *)arc->moby2)->position), "m"(temporary)
                    : "vf1", "vf2");
            } else {
                *(vu0_q *)&arc->unk_20 = *(vu0_q *)&((struct Moby *)arc->moby2)->position;
            }
        }
        if (arc->timer) {
            arc->first_angle_x = angle_add(arc->first_angle_x, arc->first_rate_x * 100.0f);
            arc->first_angle_y = angle_add(arc->first_angle_y, arc->first_rate_y * 100.0f);
            arc->first_angle_z = angle_add(arc->first_angle_z, arc->first_rate_z * 100.0f);
            arc->second_angle_x = angle_add(arc->second_angle_x, arc->second_rate_x * 100.0f);
            arc->second_angle_y = angle_add(arc->second_angle_y, arc->second_rate_y * 100.0f);
            arc->second_angle_z = angle_add(arc->second_angle_z, arc->second_rate_z * 100.0f);
        } else {
            arc->first_angle_x = angle_add(arc->first_angle_x, arc->first_rate_x);
            arc->first_angle_y = angle_add(arc->first_angle_y, arc->first_rate_y);
            arc->first_angle_z = angle_add(arc->first_angle_z, arc->first_rate_z);
            arc->second_angle_x = angle_add(arc->second_angle_x, arc->second_rate_x);
            arc->second_angle_y = angle_add(arc->second_angle_y, arc->second_rate_y);
            arc->second_angle_z = angle_add(arc->second_angle_z, arc->second_rate_z);
        }
        arc->unk_00 = fast_cos(arc->first_angle_x) * arc->unk_78;
        arc->unk_04 = fast_sin(arc->first_angle_y) * arc->unk_7C;
        arc->unk_08 = -fast_sin(arc->first_angle_z) * arc->unk_80;
        arc->unk_10 = fast_cos(arc->second_angle_x) * arc->unk_9C;
        arc->unk_14 = fast_sin(arc->second_angle_y) * arc->unk_A0;
        arc->unk_18 = -fast_sin(arc->second_angle_z) * arc->unk_A4;
        *(vu0_q *)&arc->unk_30 = *(vu0_q *)&arc->unk_50;
        if (arc->moby) {
            damage_record = moby_damage_record(arc->moby);
            if (damage_record) {
                gravity_direction(&((struct Moby *) arc->moby)->position, (f32 *)&delta, 1);
                vec_scale((f32 *)&delta, (f32 *)&delta, damage_record->aim_height);
                vec_copy(&temporary, &delta);
                __asm__(
                    "lqc2 $vf2, %3\n\t"
                    "lqc2 $vf1, %4\n\t"
                    "sqc2 $vf2, %1\n\t"
                    "lqc2 $vf2, %5\n\t"
                    "vadd.xyz $vf1, $vf2, $vf1\n\t"
                    "sqc2 $vf1, %0\n\t"
                    "lqc2 $vf1, %0\n\t"
                    "lqc2 $vf2, %1\n\t"
                    "vadd.xyz $vf1, $vf1, $vf2\n\t"
                    "sqc2 $vf1, %2"
                    : "=m"(delta), "=m"(second), "=m"(arc->unk_30)
                    : "m"(arc->unk_30), "m"(((struct ShockArcsRecord *)arc->moby)->unk_10), "m"(temporary)
                    : "vf1", "vf2");
            } else {
                *(vu0_q *)&arc->unk_30 = *(vu0_q *)&((struct Moby *)arc->moby)->position;
            }
        }
        vec3_lerp(&arc->unk_30, &arc->unk_20, &arc->unk_30, 1.0f - (f32)arc->timer / (f32)arc->unk_BC);
        if (timer_tick(&arc->timer)) {
            if (((struct ShockArcsRecord *)arc->moby)->unk_98 && !arc->unk_C0 && arc->unk_C4) {
                vec_sub_ab(&delta, &arc->unk_30, &arc->unk_20);
                vec_set_length(&delta, &delta, 0.0400000028f);
                {
                    f32 arc_damage = arc->unk_C8;
                    shock_moby->parent = ((ShockArcsArcUnkCC *)arc->unk_CC)->unk_20;
                    damage_info_fill(damage, shock_moby, 0x410000, arc_damage, &delta);
                }
                ((struct FireballDamage *) damage)->unk_18[0] = 5;
                ((struct FireballDamage *) damage)->unk_18[1] = 3;
                ((struct FireballDamage *)damage)->oclass = (u16)shock_moby->oclass;
                damage_queue(arc->moby, damage);
                arc->unk_C0 = 1;
                shock_arc_sparks(&arc->unk_30, 10, 1);
            }
            if (timer_tick(&arc->unk_A8[0])) arc->unk_AC = 0;
        }
    }
}
/* localdecomp:end func_L01_0034D2F0 */

/* localdecomp:start func_L01_0034D700 */


extern void shock_arc_draw(s32, struct ShockArcs *);
extern s32 rand_int(s32, s32);
extern f32 rand_angle(void);
extern void fx_billboard(void *, s32, s32, s32, f32, f32, f32);

/* Draws every arc that belongs to the moby arg0, and adds two glows at the tip of those that
   have reached their target. */
void shock_arcs_draw(s32 shock_moby) {
    s32 i;
    struct ShockArcs *arc;
    struct ShockArcsUnk30 *arc_tip;

    for (i = 47; i >= 0; i--) {
        arc = &shock_arcs[47 - i];
        arc_tip = &arc->arc_tip;
        if (arc_tip->owner == shock_moby) {
            shock_arc_draw(shock_moby, arc);
            if (arc_tip->reach_left == 0) {
                fx_billboard(arc_tip, 49, (rand_int(80, 96) << 24) | 0x103080, 1, 0.5f, 0.1f, rand_angle());
                fx_billboard(arc_tip, 49, (rand_int(80, 96) << 24) | 0xFFFFFF, 1, 0.5f, 0.1f, rand_angle());
            }
        }
    }
}
/* localdecomp:end func_L01_0034D700 */

/* localdecomp:start func_L01_0034D840 */
/* Fills an effect quad packet with defaults: a unit quad in the y-z plane, texture coordinates
   over the whole texture and the fixed GS words. */
void fx_quad_init_unit(struct FxQuadInitRecord3 *quad)
{
    quad->unk_80 = 0xFF9000000260;
    quad->unk_70 = 0;
    quad->unk_50 = 0.0f;
    quad->unk_54 = 0.0f;
    quad->unk_58 = 1.0f;
    quad->unk_5C = 0.0f;
    quad->unk_60 = 0.0f;
    quad->unk_64 = 1.0f;
    quad->unk_68 = 1.0f;
    quad->unk_6C = 1.0f;
    quad->unk_08 = -1.0f;
    quad->unk_18 = 1.0f;
    quad->unk_28 = -1.0f;
    quad->unk_38 = 1.0f;
    quad->unk_04 = -1.0f;
    quad->unk_24 = 1.0f;
    quad->unk_34 = 1.0f;
    quad->unk_00 = 0.0f;
    quad->unk_10 = 0.0f;
    quad->unk_20 = 0.0f;
    quad->unk_30 = 0.0f;
    quad->unk_0C = 1.0f;
    quad->unk_1C = 1.0f;
    quad->unk_14 = -1.0f;
    quad->unk_2C = 1.0f;
    quad->unk_3C = 1.0f;
}
/* localdecomp:end func_L01_0034D840 */

/* localdecomp:start func_L01_0034D8C8 */
/* Cubic interpolation from start (t = 0) to end (t = 1), shaped by the neighboring points before
   and after; writes x, y, z to dst and clears w. */
void vec_cubic_interp(f32 *dst, f32 *start, f32 *end, f32 *before, f32 *after, f32 t)
{
    f32 t2, t3, p, q, r, s;
    if (t == 0.0f) {
        *(vu0_q *)dst = *(vu0_q *)start;
        return;
    }
    if (t == 1.0f) {
        *(vu0_q *)dst = *(vu0_q *)end;
        return;
    }
    t2 = t * t;
    t3 = t2 * t;
    p = (after[0] - end[0]) - (before[0] - start[0]);
    q = (before[0] - start[0]) - p;
    r = end[0] - before[0];
    s = start[0];
    dst[0] = p * t3 + q * t2 + r * t + s;
    p = (after[1] - end[1]) - (before[1] - start[1]);
    q = (before[1] - start[1]) - p;
    r = end[1] - before[1];
    s = start[1];
    dst[1] = p * t3 + q * t2 + r * t + s;
    p = (after[2] - end[2]) - (before[2] - start[2]);
    q = (before[2] - start[2]) - p;
    r = end[2] - before[2];
    s = start[2];
    dst[2] = p * t3 + q * t2 + r * t + s;
    dst[3] = 0.0f;
}
/* localdecomp:end func_L01_0034D8C8 */

/* localdecomp:start func_L01_0034D9E0 */
typedef struct {
    f32 start_bend[4], end_bend[4], start[4], tip[4];
    f32 angle[3], velocity[3], scale[3];
    f32 angle2[3], velocity2[3], scale2[3];
    s32 timer, linger_frames;
    u8 *owner;
    s32 remaining, duration, finished;
} ShockArc;
#include "vu0.h"

typedef struct {
    /* 0x00 */ u8 pad_00[0xA8];
    /* 0xA8 */ s32 unk_A8;
} ShockArcsUpdateArc;

/* Builds 25 points along an arc, a cubic from its start to its tip bent by its two wobble
   offsets with a little random jitter, and draws them as a ribbon at a random strength, weaker
   once fewer than 8 linger frames remain. */
void shock_arc_draw(s32 owner_, struct ShockArcs *in_) {
    u8 *owner = (u8 *)owner_;
    void *in = in_;
    extern void vec_cubic_interp_0034D9E0(void *, void *, void *, void *, void *, f32);
    extern f32 rand_range(f32, f32);
    extern void vec_set_length(void *, void *, f32);
    extern s32 rand_int(s32, s32);
    extern void shock_ribbon_draw_0034D9E0(void *, s32, void *, s32);
    ShockArc *arc = (ShockArc *)in;
    vu0_q points[25];
    vu0_v4 a, b, random;
    vu0_q *out = points;
    s32 i;
    for (i = 0; i < 24; i++, out++) {
        /* both ends go into VU0 registers first; the "j" class has only vf1 and vf2, so the second
           is spilled to the stack around the first sum (retail's sqc2/lqc2 at sp+0x1C0) */
        vu0_q qo, qe, qa, qb;
        __asm__("lqc2 %0, %1" : "=j"(qo) : "m"(*(vu0_v4 *)arc->start));
        __asm__("lqc2 %0, %1" : "=j"(qe) : "m"(*(vu0_v4 *)arc->tip));
        *(vu0_q *)&a = *(vu0_q *)arc->start_bend;
        *(vu0_q *)&b = *(vu0_q *)arc->end_bend;
        __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(*(vu0_v4 *)&a));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(qa) : "j"(qa), "j"(qo));
        __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)&a) : "j"(qa));
        __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(*(vu0_v4 *)&b));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(qb) : "j"(qb), "j"(qe));
        __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)&b) : "j"(qb));
        vec_cubic_interp_0034D9E0(out, arc->start, arc->tip, &a, &b, (f32)i / 23.0f);
        random.w = 0.0f;
        random.x = rand_range(-1.0f, 1.0f);
        random.y = rand_range(-1.0f, 1.0f);
        random.z = rand_range(-1.0f, 1.0f);
        vec_set_length(&random, &random, 0.075f);
        vec_add_ab(out, out, &random);
    }
    if (((ShockArcsUpdateArc *)arc)->unk_A8 >= 8) shock_ribbon_draw_0034D9E0(owner, rand_int(64, 128), points, 25);
    else shock_ribbon_draw_0034D9E0(owner, rand_int(0, 64), points, 25);
}
/* localdecomp:end func_L01_0034D9E0 */

/* localdecomp:start func_L01_0034DBA8 */
#include "vu0.h"
/* Sets the last of n points by continuing the step between the two before it. */
void extrapolate_last_point(SpawnExplosionEffectsView *points, s32 count)
{
    SpawnExplosionEffectsView delta;
    vec_sub_ab(&delta, &points[count - 2], &points[count - 3]);
    vec_add_ab(&points[count - 1], &points[count - 2], &delta);
}
/* localdecomp:end func_L01_0034DBA8 */

/* localdecomp:start func_L01_0034DBE8 */
extern u8 camera_position[];
extern struct Hero hero;
#include "vu0.h"

typedef struct {
    /* 0x0000 */ u8 pad_00[0x1228];
    /* 0x1228 */ s32 unk_1228;
} ShockArcsUpdateHero;

/* Draws a line of points as a camera-facing ribbon in two layers, a thin core and a wider glow
   with a scrolling texture. The glow is blue, or red while held item 47 is out; color sets the
   blend strength, a third of it for the glow. */
void shock_ribbon_draw(s32 unused, s32 strength, f32 (*points)[4], s32 point_count) {
    extern long fx_tex0(s32);
    extern void extrapolate_last_point(SpawnExplosionEffectsView *, s32);
    extern void fx_quad_init_unit(struct FxQuadInitRecord3 *);
    extern void fx_quad_draw(void *, s32, s32);
    extern void vec_scale(f32 *, f32 *, f32);
    extern void vec_set_length(void *, void *, f32);
    extern void vec3_cross(void *, void *, void *);
    extern void vec4_transform(void *, void *, void *);
    f32 core[36] __attribute__((aligned(16)));
    f32 glow[36] __attribute__((aligned(16)));
    f32 along[4] __attribute__((aligned(16)));
    f32 to_camera[4] __attribute__((aligned(16)));
    f32 side[4] __attribute__((aligned(16)));
    f32 pos[4] __attribute__((aligned(16)));
    f32 inner[4] __attribute__((aligned(16)));
    f32 outer[4] __attribute__((aligned(16)));
    s32 glow_color = 0x80FF0000;
    s32 i;
    unsigned long texture;
    f32 u, v;
    f32 k;
    if (((ShockArcsUpdateHero *)&hero)->unk_1228 == 47) glow_color = 0x800000FF; /* hero.held_item */
    texture = fx_tex0(43);
    *(unsigned long *)&core[32] = 0x0000FF9000000260UL;
    *(unsigned long *)&core[34] = ((unsigned long)(u32)strength << 32) | 104;
    *(s32 *)&core[17] = 0x7FFFFFFF;
    *(s32 *)&core[16] = 0x7FFFFFFF;
    *(unsigned long *)&core[30] = texture;
    *(unsigned long *)&core[28] = 0;
    texture = fx_tex0(43);
    *(unsigned long *)&glow[28] = 0;
    *(unsigned long *)&glow[32] = 0x0000FF9000000260UL;
    *(unsigned long *)&glow[34] = ((unsigned long)(u32)(strength / 3) << 32) | 104;
    *(unsigned long *)&glow[30] = texture;
    *(vu0_q *)inner = 0;
    *(vu0_q *)outer = 0;
    inner[2] = 0.05f;
    outer[2] = 0.2f;
    *(s32 *)&core[17] = glow_color;
    *(s32 *)&glow[16] = glow_color;
    inner[3] = 1.0f; outer[3] = 1.0f;
    extrapolate_last_point((SpawnExplosionEffectsView *)points, point_count);
    fx_quad_init_unit((u8 *)core);
    fx_quad_init_unit((u8 *)glow);
    core[20]=0.0f; core[21]=0.0f; core[22]=0.0f; core[23]=1.0f;
    core[24]=1.0f; core[25]=0.0f; core[26]=1.0f; core[27]=1.0f;
    glow[20]=0.0f; glow[21]=0.0f; glow[22]=0.0f; glow[23]=1.0f;
    glow[24]=0.33f; glow[25]=0.0f; glow[26]=0.33f; glow[27]=1.0f;
    vec_sub_ba(along, points[1], points[0]);
    vec_set_length(along, along, 1.0f);
    vec_sub_ab(to_camera, (f32 *)camera_position, points[0]);
    vec3_cross(side, to_camera, along);
    vec_set_length(side, side, 1.0f);
    vec3_cross(to_camera, along, side);
    *(vu0_q *)pos = *(vu0_q *)points[0];
    *(vu0_q *)core = *(vu0_q *)inner;
    vec_scale(core + 4, core, -1.0f);
    vec4_transform(core, core, along);
    vec4_transform(core + 4, core + 4, along);
    *(vu0_q *)glow = *(vu0_q *)outer;
    vec_scale(glow + 4, glow, -1.0f);
    vec4_transform(glow, glow, along);
    vec4_transform(glow + 4, glow + 4, along);
    for (i = 1; i < point_count - 1; i++) {
        *(vu0_q *)&core[8] = *(vu0_q *)inner;
        vec_scale(core + 12, core + 8, -1.0f);
        *(vu0_q *)&glow[8] = *(vu0_q *)outer;
        vec_scale(glow + 12, glow + 8, -1.0f);
        vec_sub_ab(along, points[i + 1], points[i]);
        vec_set_length(along, along, 1.0f);
        vec_sub_ab(to_camera, (f32 *)camera_position, points[i]);
        vec3_cross(side, to_camera, along);
        vec_set_length(side, side, 1.0f);
        vec3_cross(to_camera, along, side);
        *(vu0_q *)pos = *(vu0_q *)points[i];
        vec4_transform(core + 8, core + 8, along);
        vec4_transform(core + 12, core + 12, along);
        vec4_transform(glow + 8, glow + 8, along);
        k = 0.33f;
        vec4_transform(glow + 12, glow + 12, along);
        *(s32 *)&core[19] = 0x7F7F7F7F;
        *(s32 *)&core[18] = 0x7F7F7F7F;
        *(s32 *)&glow[19] = glow_color;
        *(s32 *)&glow[18] = glow_color;
        fx_quad_draw(core, 0, 0);
        fx_quad_draw(glow, 0, 0);
        u = i * k;
        v = u + k;
        if (u >= 1.0f) { u -= 1.0f; v -= 1.0f; }
        glow[20] = u; glow[24] = v; glow[22] = u; glow[26] = v;
        *(vu0_q *)core = *(vu0_q *)&core[8];
        *(vu0_q *)&core[4] = *(vu0_q *)&core[12];
        *(vu0_q *)glow = *(vu0_q *)&glow[8];
        *(vu0_q *)&glow[4] = *(vu0_q *)&glow[12];
    }
}
/* localdecomp:end func_L01_0034DBE8 */

/* localdecomp:start func_L01_0034E080 */
extern vu0_v4 hero_gravity_center;
extern s32 level_custom_gravity;
extern f32 lightning_spark_size_min;
__asm__(".extern D_L01_001DD3F0, 4");
extern f32 lightning_spark_size_max;
__asm__(".extern D_L01_001DD3F4, 4");
extern f32 lightning_spark_speed_min;
__asm__(".extern D_L01_001DD3DC, 4");
extern f32 lightning_spark_speed_max;
__asm__(".extern D_L01_001DD3E0, 4");
extern f32 lightning_spark_rise_speed_min;
__asm__(".extern D_L01_001DD3E4, 4");
extern f32 lightning_spark_rise_speed_max;
__asm__(".extern D_L01_001DD3E8, 4");
extern f32 D_L01_001DD3EC;
__asm__(".extern D_L01_001DD3EC, 4");

/* Throws count sparks from pos, fanned around the direction to the camera in the ground plane
   (the hero's plane when gravity is custom), each a colored sparkle with a smaller white one.
   Blue, or red while held item 47 is out; kind 0 makes them larger than other values. */
void shock_arc_sparks(vu0_v4 *center, s32 spark_count, s32 style) {
    extern f32 rand_range(f32, f32);
    extern f32 rand_range_signed(f32, f32);
    extern s32 rand_below(s32);
    extern u32 random_next(void);
    extern void vec_set_length(void *, void *, f32);
    extern f32 vec3_dot(void *, void *);
    extern void vec_scale(f32 *, f32 *, f32);
    extern void vec_rotate_axis(void *, void *, void *, f32);
    extern struct Particle *particle_spawn_sparkle(void *, s32, u32, f32, f32, f32, s32, s32, void *, s32);
    vu0_v4 velocity;
    vu0_v4 position;
    vu0_v4 to_camera;
    vu0_v4 up;
    vu0_v4 toward;
    s32 i;
    s32 spin;
    u32 color;
    f32 size;
    f32 speed;
    f32 angle;
    struct Particle *p;

    vec_sub_ab(&to_camera, camera_position, center);
    if (level_custom_gravity == 0) {
        to_camera.z = 0.0f;
        up.x = 0.0f;
        up.y = 0.0f;
        up.z = 1.0f;
        up.w = 1.0f;
    } else {
        vec_sub_ab(&toward, center, &hero_gravity_center);
        vec_set_length(&up, &toward, 1.0f);
        vec_scale((f32 *)&toward, (f32 *)&up, vec3_dot(&up, &to_camera));
        vec_sub_ab(&to_camera, &to_camera, &toward);
    }
    for (i = 0; i < spark_count; i++) {
        color = 0x7F800000;
        size = rand_range(lightning_spark_size_min, lightning_spark_size_max);
        spin = rand_below(2);
        if (spin == 0) {
            spin--;
        }
        angle = rand_range(-1.0471976f, 1.0471976f);
        vec_rotate_axis(&velocity, &to_camera, &up, angle);
        speed = rand_range(lightning_spark_speed_min, lightning_spark_speed_max) * 0.020000001f;
        vec_set_length(&velocity, &velocity, speed);
        velocity.z = rand_range(lightning_spark_rise_speed_min, lightning_spark_rise_speed_max) * 0.020000001f;
        *(vu0_q *)&position = *(vu0_q *)center;
        position.x += rand_range_signed(0.0f, 0.15f);
        position.y += rand_range_signed(0.0f, 0.15f);
        position.z += rand_range_signed(0.0f, 0.15f);
        if (((ShockArcsUpdateHero *)&hero)->unk_1228 == 47) {
            color = 0x7F000080;
        }
        if (style == 0) {
            if ((random_next() & 1) == 0) {
                f32 scale = 3.5f;

                vec_scale((f32 *)&velocity, (f32 *)&velocity, 1.5f);
                p = particle_spawn_sparkle(&position, 50, color, size * 0.1f * scale, size, D_L01_001DD3EC * 1.44f, 0, spin, &velocity, 0);
                if (p != 0) {
                    p->draw_range = 0x74;
                }
                p = particle_spawn_sparkle(&position, 50, 0x7F7F7F7F, size * 0.07f * scale, size * 0.7f, D_L01_001DD3EC * 1.44f, 1, -spin, &velocity, 0);
                if (p != 0) {
                    p->draw_range = 0x74;
                }
            } else {
                f32 scale;

                vec_sub_ba(&toward, camera_position, &position);
                scale = 20.5f;
                vec_set_length(&toward, &toward, speed);
                vec_add_ab(&velocity, &velocity, &toward);
                p = particle_spawn_sparkle(&position, 33, color, size * 0.1f * scale, size, D_L01_001DD3EC * 1.44f, 0, spin, &velocity, 0);
                if (p != 0) {
                    p->draw_range = 0x74;
                }
                p = particle_spawn_sparkle(&position, 33, 0x7F7F7F7F, size * 0.07f * scale, size * 0.7f, D_L01_001DD3EC * 1.44f, 1, -spin, &velocity, 0);
                if (p != 0) {
                    p->draw_range = 0x74;
                }
            }
        } else {
            if ((random_next() & 1) == 0) {
                f32 scale = 3.0f;

                vec_scale((f32 *)&velocity, (f32 *)&velocity, 1.5f);
                p = particle_spawn_sparkle(&position, 50, color, size * 0.1f * scale, size, D_L01_001DD3EC * 1.44f, 0, spin, &velocity, 0);
                if (p != 0) {
                    p->draw_range = 0x74;
                }
                p = particle_spawn_sparkle(&position, 50, 0x7F7F7F7F, size * 0.07f * scale, size * 0.7f, D_L01_001DD3EC * 1.44f, 1, -spin, &velocity, 0);
                if (p != 0) {
                    p->draw_range = 0x74;
                }
            } else {
                f32 scale;

                vec_sub_ba(&toward, camera_position, &position);
                scale = 2.5f;
                vec_set_length(&toward, &toward, speed);
                vec_add_ab(&velocity, &velocity, &toward);
                p = particle_spawn_sparkle(&position, 33, color, size * 0.1f * scale, size, D_L01_001DD3EC * 1.44f, 0, spin, &velocity, 0);
                if (p != 0) {
                    p->draw_range = 0x74;
                }
                p = particle_spawn_sparkle(&position, 33, 0x7F7F7F7F, size * 0.07f * scale, size * 0.7f, D_L01_001DD3EC * 1.44f, 1, -spin, &velocity, 0);
                if (p != 0) {
                    p->draw_range = 0x74;
                }
            }
        }
    }
}
/* localdecomp:end func_L01_0034E080 */

/* localdecomp:start func_L01_0034E558 */
#include "vu0.h"
#include "structs/hero.h"
extern f32 hero_rotation[];
extern s32 lightning_bolt_life_ticks;
extern s32 lightning_bolt_next_slot;
extern s32 lightning_bolt_colour;
extern u8 lightning_bolt_short_lines[][160];
extern u8 lightning_bolt_long_lines[][320];
extern vu0_v4 coll_hit_point_l01;

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ vu0_q unk_10;
} LightningBolt2VarsTarget;

__asm__(".extern D_L01_001DD44C, 4");
__asm__(".extern D_L01_001DD3F8, 4");
__asm__(".extern D_L01_001DD3FC, 4");
/* Spawns a lightning bolt moby that strikes target, ending at end_point (the target's position
   if that is zero) and starting at a point on parent or just above the hero; the end is pulled
   in to the first surface in the way. Returns the moby, or 0 if none is free. */
struct Moby *lightning_bolt_spawn(struct Moby *target,s32 unused,vu0_q *end_point,struct Moby *parent,s32 joint)
{
    extern struct Moby *moby_spawn(s32,s32);
    extern void mat3_from_euler_vu0(void *,void *);
    extern void moby_point_position(void *,s32,void *);
    extern void vec_scale(f32 *,f32 *,f32);
    extern s32 coll_line(void *,void *,s32,void *,s32);
    extern void vec_set_length(void *,void *,f32);
    extern void lightning_bolt_init(struct Moby *);
    vu0_v4 saved;
    vu0_v4 *savedp=&saved;
    s32 slot;
    vu0_v4 v;
    struct Moby *moby;
    struct LightningBolt2Vars *pvars;
    *(vu0_q *)savedp=*end_point;
    moby=moby_spawn(4501,128);
    if(moby) {
        moby->state=1;
        moby->update_dist=255;
        pvars=(struct LightningBolt2Vars *)(ShockArcsUpdateVars *)moby->pvar;
        pvars->unk_1E=(lightning_bolt_life_ticks*5+2)/6;
        pvars->unk_18=-1;
        mat3_from_euler_vu0(moby->matrix,hero_rotation);
        slot=lightning_bolt_next_slot;
        { u8 *a=lightning_bolt_short_lines[slot];
          u8 *b=lightning_bolt_long_lines[slot];
          pvars->unk_00=a;
          pvars->unk_04=b; }
        if((u32)slot>=4)lightning_bolt_next_slot=0;
        lightning_bolt_next_slot=(lightning_bolt_next_slot+1)%4;
        pvars->target=target;
        if(parent) {
            if(parent->oclass==6251) pvars->unk_24=0x800530;
            else pvars->unk_24=lightning_bolt_colour;
        } else pvars->unk_24=lightning_bolt_colour;
        *(vu0_q *)&pvars->unk_30=*(vu0_q *)savedp;
        if(parent && (parent->oclass==6222 || parent->oclass==6253)) {
            pvars->parent=parent;
            pvars->joint=joint;
            moby_point_position(parent,joint,&moby->position);
        } else if(parent && parent->oclass==6251) {
            pvars->parent=parent;
            *(vu0_q *)&moby->position=*(vu0_q *)&parent->position;
        } else {
            vec_scale((f32 *)&v,(f32 *)((u8 *)hero.body_moby+0xE0),0.75f);
            vec_add_ab(&moby->position, &(hero.pos), &v);
        }
        if(pvars->unk_30.x==0 && pvars->unk_30.y==0 && pvars->unk_30.z==0)
            *(vu0_q *)&pvars->unk_30=((LightningBolt2VarsTarget *)pvars->target)->unk_10;
        if(coll_line(&moby->position,&pvars->unk_30,16,hero.body_moby,0)) {
            vec_sub_ab(&v, &moby->position, &coll_hit_point_l01);
            vec_set_length(&v,&v,0.2f);
            vec_add_ab(&pvars->unk_30, &coll_hit_point_l01, &v);
        }
        lightning_bolt_init((char *)moby);
    }
    return moby;
}
/* localdecomp:end func_L01_0034E558 */

/* localdecomp:start func_L01_0034E808 */
#include "vu0.h"
static __inline__ s32 cls_0034E808(struct Moby *t) { s32 value=t->oclass; return value; }
extern struct Hero hero_0034E808;
extern u8 sound_slots_base[];

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ f32 scale;
} ShockArcsUpdateInfo;

typedef struct {
    /* 0x00 */ int unk_00;
    /* 0x04 */ int unk_04;
    /* 0x08 */ int unk_08;
    /* 0x0C */ float unk_0C;
} ShockArcsUpdatePvars;


/* Update of the lightning bolt: removes it when its life ends, keeps its start on the source
   moby (or above the hero) and its end on the target while that is alive, then advances and lays
   out its lines, or stops its sound when the bolt is no longer in state 1. */
void lightning_bolt_update(struct Moby *moby) {
    extern void moby_remove(struct Moby *);
    extern void moby_point_position(struct Moby *,s32,vu0_q *);
    extern struct DamageRecord *moby_damage_record(struct Moby *);
    extern void moby_empty_update_7_0034E808(struct Moby *);
    extern void lightning_bolt_step(struct Moby *);
    extern void sound_stop(s32);
    vu0_v4 offset;
    struct LightningBoltStepVars *bolt=moby->pvar;
    struct Moby *source;
    if(timer_tick_short(bolt->unk_1E)) {
        moby_remove(moby);
        return;
    }
    source=bolt->source;
    if(!source) goto fallback;
    { s32 cls=source->oclass; s32 state;
    if(cls==0xDC1) goto fallback;
    state=source->state;
    if(state==0xFE) goto joint;
    if(state==0xFD) goto joint;
    if(cls==0x186B) {
        *(vu0_q *)&moby->position=*(vu0_q *)&source->position;
        goto positioned;
    }
    }
joint:
    source=bolt->source;
    if(!source) goto fallback;
    if(source->state==0xFE) goto fallback;
    if(source->state==0xFD) goto fallback;
    if(cls_0034E808(source)==0x184E || cls_0034E808(source)==0x186D) {
        moby_point_position(source,bolt->joint,&moby->position);
        goto positioned;
    }
fallback:
    vec_scale((f32 *)&offset,&hero_0034E808.body_moby->matrix[2].x,0.75f);
    __asm__("lqc2 $vf1,%1\n\tlqc2 $vf2,%2\n\tvadd.xyz $vf1,$vf1,$vf2\n\tsqc2 $vf1,%0" : "=m"(*(vu0_q *)&moby->position) : "m"(*(vu0_q *)&hero_0034E808.pos),"m"(offset) : "vf1","vf2");
positioned:
    if((struct Moby *)&bolt->struck_moby->bsphere) {
        if(bolt->struck_moby->state==0xFE) goto clear_owner;
        if(bolt->struck_moby->state==0xFD) {
clear_owner:
            bolt->struck_moby=0;
        }
        if((struct Moby *)&bolt->struck_moby->bsphere) {
            ShockArcsUpdateInfo *info;
            *(vu0_q *)&bolt->end_point=*(vu0_q *)&bolt->struck_moby->position;
            info=moby_damage_record(&bolt->struck_moby->bsphere);
            if(info) {
                vec_scale((f32 *)&offset,&bolt->struck_moby->matrix[2].x,info->scale);
                __asm__("lqc2 $vf1,%1\n\tlqc2 $vf2,%2\n\tvadd.xyz $vf1,$vf1,$vf2\n\tsqc2 $vf1,%0" : "=m"(*(vu0_q *)&bolt->end_point) : "m"(*(vu0_q *)&bolt->end_point),"m"(offset) : "vf1","vf2");
            }
        }
    }
    if((u8)(s8)moby->state==1) {
        moby_empty_update_7_0034E808(moby);
        lightning_bolt_step(moby);
    } else if(bolt->sound_slot>=0) {
        if(bolt->sound_slot!=-1) {
            struct SoundSlot *row=(struct SoundSlot *)(sound_slots_base+(bolt->sound_slot<<7));
            if(row->owner==moby && row->state) sound_stop(bolt->sound_slot);
        }
        bolt->sound_slot=-1;
    }
}
/* localdecomp:end func_L01_0034E808 */

/* localdecomp:start func_L01_0034E9E0 */
/* Clears the bolt's two lines of 10 and 20 points and resets its scroll and wobble phases, with
   a 5-frame reach timer. */
void lightning_bolt_init(struct Moby *moby)
{
    struct LightningBolt2Vars *pvars = moby->pvar;
    int i;

    for (i = 0; i < 10; i++) {
        ((ShockArcsUpdatePvars *)((s8 *)(void *)pvars->unk_00 + i * 16))->unk_00 = 0;
        ((ShockArcsUpdatePvars *)((s8 *)(void *)pvars->unk_00 + i * 16))->unk_04 = 0;
        ((ShockArcsUpdatePvars *)((s8 *)(void *)pvars->unk_00 + i * 16))->unk_08 = 0;
        ((ShockArcsUpdatePvars *)((s8 *)(void *)pvars->unk_00 + i * 16))->unk_0C = 1.0f;
    }

    for (i = 0; i < 20; i++) {
        ((ShockArcsUpdatePvars *)((s8 *)(void *)pvars->unk_04 + i * 16))->unk_00 = 0;
        ((ShockArcsUpdatePvars *)((s8 *)(void *)pvars->unk_04 + i * 16))->unk_04 = 0;
        ((ShockArcsUpdatePvars *)((s8 *)(void *)pvars->unk_04 + i * 16))->unk_08 = 0;
        ((ShockArcsUpdatePvars *)((s8 *)(void *)pvars->unk_04 + i * 16))->unk_0C = 1.0f;
    }

    pvars->unk_0C = 0;
    pvars->unk_1C = 5;
    pvars->unk_10 = 0;
    pvars->unk_14 = 0;
    pvars->unk_08 = 0;
}
/* localdecomp:end func_L01_0034E9E0 */

/* localdecomp:start func_L01_0034EAA0 */
extern struct WeaponRow weapon_table_l01[];
static __inline__ struct WeaponRow *row_0034EAA0(u32 base, s32 index) {
    return (struct WeaponRow *)(base + index * sizeof(struct WeaponRow));
}
extern u8 item_weapon_rows[];
extern u8 zero_vector[8];
extern f32 lightning_bolt_jitter_min;
__asm__(".extern D_L01_001DD410, 4");
extern f32 lightning_bolt_jitter_max;
__asm__(".extern D_L01_001DD414, 4");
extern f32 lightning_bolt_short_wave_amplitude;
__asm__(".extern D_L01_001DD418, 4");
extern f32 lightning_bolt_short_wave_speed_degrees;
__asm__(".extern D_L01_001DD41C, 4");
extern f32 lightning_bolt_long_wave_speed;
__asm__(".extern D_L01_001DD420, 4");
extern f32 lightning_bolt_long_wave_point_step;
__asm__(".extern D_L01_001DD424, 4");
extern f32 lightning_bolt_long_swell_speed;
__asm__(".extern D_L01_001DD428, 4");
extern f32 lightning_bolt_long_swell_point_step;
__asm__(".extern D_L01_001DD42C, 4");
extern f32 lightning_bolt_long_height_amplitude;
__asm__(".extern D_L01_001DD430, 4");
extern f32 lightning_bolt_long_side_amplitude;

typedef struct {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ int unk_04;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ f32 unk_0C;
} ShockArcsUpdateUnk00Entry;

typedef struct {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ f32 unk_0C;
} ShockArcsUpdateUnk04Entry;


__asm__(".extern D_L01_001DD434, 4");
/* When the bolt's reach timer expires, hits the target, with damage that depends on the source
   moby's class. Each frame it lays the two jagged lines out as far as the bolt has reached and
   queues their draw; once fully reached it also throws sparkles at the end point. */
void lightning_bolt_step(struct Moby *moby) {
    extern f32 vec_distance(void *, void *);
    extern s32 timer_tick_short(void *);
    extern void vec_set_length(void *, void *, f32);
    extern void damage_queue(void *, void *);
    extern f32 angle_add(f32, f32);
    extern f32 angle_sub(f32, f32);
    extern f32 angle_wrap(f32);
    extern f32 fast_sin(f32);
    extern f32 fast_cos(f32);
    extern f32 rand_range_signed(f32, f32);
    extern void draw_callback_add(void (*)(u8 *), struct Moby *);
    extern void lightning_bolt_draw(u8 *);
    extern f32 rand_range(f32, f32);
    extern f32 rand_angle(void);
    extern s32 rand_int(s32, s32);
    extern s32 rand_below(s32);
    extern void dir_from_angles(void *, f32, f32, f32);
    extern struct Particle *particle_spawn_sparkle(void *, s32, f32, f32, u32, s32, s32, void *, f32, s32);
    LightningBoltHit hit;
    struct LightningBoltStepVars *pvars = moby->pvar;
    f32 length = vec_distance(&moby->position, &pvars->end_point);
    f32 segment_length, z, phase, phase2, height, wave, noise;
    f32 speed, yaw, pitch, size;
    s32 i, spin;
    if (pvars->timer && timer_tick_short(&pvars->timer)) {
        if ((void *)&pvars->struck_moby->bsphere) {
            hit.flags = 0x01010000;
            hit.enabled = 1;
            hit.source = moby;
            vec_sub_ba(&hit.direction, &pvars->end_point, &moby->position);
            vec_set_length(&hit.direction, &hit.direction, 1.0f);
            hit.direction.w = 5627.9248046875f;
            hit.kind = 3;
            hit.subtype = 2;
            hit.class_id = (u16)moby->oclass;
            hit.damage = row_0034EAA0((u32)weapon_table_l01, item_weapon_rows[0x16])->damage;
            if ((u8 *)(void *)pvars->source) {
                s32 kind = ((struct Moby *)pvars->source)->oclass;
                if (kind == 0x184E) {
                    hit.damage = row_0034EAA0((u32)weapon_table_l01, item_weapon_rows[0x47])->damage * 0.5f;
                    hit.class_id = *(u16 *)&((struct Moby *)pvars->source)->oclass;
                    hit.source = pvars->source;
                    hit.flags = 0x00410000;
                    vec_set_length(&hit.direction, &hit.direction, 0.5f);
                } else if (kind == 0x186D) {
                    hit.damage = row_0034EAA0((u32)weapon_table_l01, item_weapon_rows[0x67])->damage;
                    hit.class_id = *(u16 *)&((struct Moby *)pvars->source)->oclass;
                    hit.source = pvars->source;
                    hit.flags = 0x00410000;
                    vec_set_length(&hit.direction, &hit.direction, 0.5f);
                } else if (kind == 0x186B) {
                    hit.damage = row_0034EAA0((u32)weapon_table_l01, item_weapon_rows[0x5F])->damage * 0.1f;
                    hit.class_id = *(u16 *)&((struct Moby *)pvars->source)->oclass;
                    hit.source = pvars->source;
                    hit.flags = 0x00410000;
                    vec_set_length(&hit.direction, &hit.direction, 0.5f);
                }
            }
            damage_queue(&pvars->struck_moby->bsphere, &hit);
        }
    }
    segment_length = (length + (0.01f - length) * ((f32)pvars->timer / 5.0f)) / 10.0f;
    {
    f32 r;
    f32 d;
    r = angle_add(pvars->angle, lightning_bolt_short_wave_speed_degrees * 0.01745329238474369f);
    d = lightning_bolt_long_wave_speed;
    pvars->angle = r;
    r = angle_sub(pvars->angle2, d);
    d = lightning_bolt_long_swell_speed;
    pvars->angle2 = r;
    pvars->angle3 = angle_add(pvars->angle3, d);
    }
    {
    s32 j;
    for (j = 0; j < 10; j++) {
        f32 index = (f32)j;
        z = lightning_bolt_short_wave_amplitude;
        if (j == 0 || j == 9) z = 0.0f;
        else {
            z *= fast_sin(angle_wrap(pvars->angle + index * 0.6283185482025146f));
            z += rand_range_signed(0.0f, lightning_bolt_jitter_max);
        }
        ((ShockArcsUpdateUnk00Entry *)pvars->unk_00)[j].unk_08 = z;
        ((ShockArcsUpdateUnk00Entry *)pvars->unk_00)[j].unk_04 = 0;
        ((ShockArcsUpdateUnk00Entry *)pvars->unk_00)[j].unk_00 = segment_length * index;
        ((ShockArcsUpdateUnk00Entry *)pvars->unk_00)[j].unk_0C = 1.0f;
    }
    }
    for (i = 0; i < 19; i++) {
        f32 index = (f32)i;
        {
            f32 offset = index * lightning_bolt_long_wave_point_step;
            *(s32 *)&((ShockArcsUpdateUnk04Entry *)pvars->unk_04)[i].unk_08 = 0;
            phase = angle_wrap(pvars->angle2 + offset);
        }
        phase2 = angle_wrap(pvars->angle3 + index * lightning_bolt_long_swell_point_step);
        height = lightning_bolt_long_height_amplitude * fast_sin(phase2);
        wave = fast_sin(phase);
        noise = rand_range_signed(lightning_bolt_jitter_min, lightning_bolt_jitter_max);
        z = height * wave + noise;
        ((ShockArcsUpdateUnk04Entry *)pvars->unk_04)[i].unk_08 += z;
        ((ShockArcsUpdateUnk04Entry *)pvars->unk_04)[i].unk_04 = lightning_bolt_long_side_amplitude * fast_cos(phase);
        ((ShockArcsUpdateUnk04Entry *)pvars->unk_04)[i].unk_00 = segment_length * index;
        ((ShockArcsUpdateUnk04Entry *)pvars->unk_04)[i].unk_0C = 1.0f;
    }
    draw_callback_add(lightning_bolt_draw, moby);
    if (pvars->timer <= 0) {
        f32 speed_scale = 0.020000001415610313f;
        {
        s32 j;
        for (j = 4; j >= 0; j--) {
            speed = rand_range(1.0f, 6.0f) * 0.020000001415610313f;
            yaw = rand_angle();
            pitch = rand_angle();
            dir_from_angles(&hit.direction, speed, yaw, pitch);
            spin = rand_int(1, 4);
            if (rand_below(2)) spin = -spin;
            size = rand_range(0.4f, 0.8f);
            {
            particle_spawn_sparkle(&pvars->end_point, 12, size * 0.3f, size, pvars->unk_24 | 0x7F000000, 0, spin, &hit.direction, 0.0f, 0);
            }
            particle_spawn_sparkle(&pvars->end_point, 12, size * 0.15f, size * 0.5f, 0x307F7F7F, 0, -spin, &hit.direction, 0.0f, 0);
        }
        }
        spin = rand_int(1, 8);
        if (rand_below(2)) spin = -spin;
        {
        f32 final_size = rand_range(0.15f, 3.0f);
        particle_spawn_sparkle(&pvars->end_point, 10, final_size * 0.1f, final_size, pvars->unk_24 | 0x7F000000, 0, spin, zero_vector, 0.0f, 0);
        }
    }
}
/* localdecomp:end func_L01_0034EAA0 */

/* localdecomp:start func_L01_0034F0B0 */
__asm__(".extern D_L01_001DD438, 4");
__asm__(".extern D_L01_001DD43C, 4");
__asm__(".extern D_L01_001DD440, 4");
__asm__(".extern D_L01_001DD444, 4");
__asm__(".extern D_L01_001DD448, 4");
extern s32 lightning_bolt_short_core_alpha;
extern s32 lightning_bolt_long_core_alpha;
extern s32 lightning_bolt_short_glow_alpha;
extern s32 lightning_bolt_long_glow_alpha;
extern f32 lightning_bolt_scroll_speed;
extern void packet_set_gs_register(s32, unsigned long);
extern void lightning_bolt_ribbon_draw(struct Moby *bolt, s32 line, s32 core_alpha, s32 glow_alpha, s32 points);

/*
 * Scrolls the ribbons' u, then draws each of the bolt's two lines as two added ribbons, a core and
 * a glow in the bolt's colour.
 */
void lightning_bolt_draw(struct Moby *bolt)
{
    struct LightningBoltRecord2 *vars = bolt->pvar;
    f32 u;

    /* u scrolls 0.2 a frame (`lightning_bolt_scroll_speed`), x 1.2 for PAL's 50 Hz, wrapping by 8 */
    u = vars->unk_14 - lightning_bolt_scroll_speed * 1.2f;
    vars->unk_14 = u;
    if (u <= -8.0f) {
        vars->unk_14 = u + 8.0f;
    }
    packet_set_gs_register(0x47, 0x51001);
    /* the core at alpha 0x80, the glow at 0x40; the first line of 10 points, the second of 20 */
    lightning_bolt_ribbon_draw(bolt, vars->line_0, lightning_bolt_short_core_alpha, lightning_bolt_short_glow_alpha, 10);
    lightning_bolt_ribbon_draw(bolt, vars->line_4, lightning_bolt_long_core_alpha, lightning_bolt_long_glow_alpha, 20);
}
/* localdecomp:end func_L01_0034F0B0 */

/* localdecomp:start func_L01_0034F168 */
#include "vu0.h"
typedef struct {
    vu0_v4 v[4];
    u32 rgba[4];
    f32 st[4][2];
    unsigned long tag[4];
} LightningBoltQuad;
extern s32 lightning_bolt_core_colour;
__asm__(".extern D_L01_001DD400, 4");
extern f32 lightning_bolt_end_half_width;
__asm__(".extern D_L01_001DD404, 4");
extern f32 lightning_bolt_start_half_width;
__asm__(".extern D_L01_001DD408, 4");
extern f32 lightning_bolt_glow_width_scale;
__asm__(".extern D_L01_001DD40C, 4");
__asm__(".extern D_L01_001DD444, 4");
extern long fx_tex0(s32);
extern void vec_set_length(void *, void *, f32);
extern void vec3_cross(void *, void *, void *);
extern void vec4_transform(void *, void *, void *);
extern void fx_quad_draw(void *, s32, s32);
extern f32 scalar_cubic(f32, f32, f32, f32, f32);

/*
 * Draws a lightning bolt along its points, as a bright core in a wider glow.
 * lightning_ribbon_draw: draws one of the bolt's lines (`points` points at `line`) as two strips
 * of GS quads, the core and the glow, each segment turned to face the camera (`camera_position`);
 * the core's half width eases from `lightning_bolt_start_half_width` to
 * `lightning_bolt_end_half_width` along the line, the glow's is that x
 * `lightning_bolt_glow_width_scale`. The second line's glow fades its first and last segments'
 * outer edge.
 */
void lightning_bolt_ribbon_draw(struct Moby *bolt, s32 line, s32 core_alpha, s32 glow_alpha, s32 points) {
    vu0_v4 *line_points = (vu0_v4 *)line;
    LightningBoltQuad core_quad;
    LightningBoltQuad glow_quad;
    vu0_v4 core;
    vu0_v4 glow;
    vu0_v4 dir0;
    vu0_v4 dir;
    vu0_v4 side;
    vu0_v4 up;
    vu0_v4 pos;
    vu0_v4 p0;
    vu0_v4 p1;
    vu0_v4 fwd;
    vu0_v4 eye;
    vu0_v4 nrm;
    vu0_v4 last;
    struct LightningBoltRecord2 *vars = bolt->pvar;
    s32 i = 1;
    u32 core_rgba;
    u32 glow_rgba;
    f32 width_ease;
    f32 base_v;

    core_quad.tag[1] = fx_tex0(0x17);
    core_quad.tag[3] = 0x8000000048UL;
    core_quad.tag[2] = 0xFF9000000260UL;
    core_rgba = (lightning_bolt_core_colour & 0xFFFFFF) | (core_alpha << 24);
    core_quad.rgba[0] = core_quad.rgba[1] = core_quad.rgba[2] = core_quad.rgba[3] = core_rgba;
    core_quad.tag[0] = 0;
    glow_quad.tag[1] = fx_tex0(0xE);
    glow_rgba = (vars->unk_24 & 0xFFFFFF) | (glow_alpha << 24);
    glow_quad.st[0][1] = 0.0f;
    glow_quad.rgba[0] = glow_quad.rgba[1] = glow_quad.rgba[2] = glow_quad.rgba[3] = glow_rgba;
    glow_quad.tag[3] = core_quad.tag[3];
    glow_quad.tag[2] = core_quad.tag[2];
    glow_quad.tag[0] = core_quad.tag[0];
    glow_quad.st[0][0] = 1.0f;
    glow_quad.st[1][0] = 1.0f;
    glow_quad.st[1][1] = 1.0f;
    glow_quad.st[2][0] = 0.0f;
    glow_quad.st[2][1] = 0.0f;
    glow_quad.st[3][0] = 0.0f;
    glow_quad.st[3][1] = 1.0f;
    base_v = glow_quad.st[0][1];
    core_quad.st[0][0] = vars->unk_14 + base_v;
    core_quad.st[0][1] = base_v;
    core_quad.st[1][0] = vars->unk_14 + base_v;
    core_quad.st[1][1] = 1.0f;
    core_quad.st[2][0] = vars->unk_14 + 1.0f;
    core_quad.st[2][1] = base_v;
    core_quad.st[3][0] = vars->unk_14 + 1.0f;
    core_quad.st[3][1] = 1.0f;
    *(vu0_q *)&core = 0;
    *(vu0_q *)&glow = 0;
    core.w = 1.0f;
    core.z = lightning_bolt_start_half_width;
    glow.w = 1.0f;
    glow.z = lightning_bolt_start_half_width * lightning_bolt_glow_width_scale;
    vec_sub_ba(&dir0, &vars->unk_30, &bolt->position);
    vec_set_length(&dir0, &dir0, 1.0f);
    dir = dir0;
    vec3_cross(&side, &dir, &bolt->matrix[2]);
    vec_set_length(&side, &side, 1.0f);
    vec3_cross(&up, &side, &dir);
    core_quad.v[0] = core;
    pos = bolt->position;
    vec_scale((f32 *)&core_quad.v[1], (f32 *)&core_quad.v[0], -1.0f);
    glow_quad.v[0] = glow;
    vec_scale((f32 *)&glow_quad.v[1], (f32 *)&glow_quad.v[0], -1.0f);
    vec4_transform(&p0, &line_points[0], &dir);
    vec4_transform(&p1, &line_points[1], &dir);
    vec_sub_ba(&fwd, &p1, &p0);
    vec_set_length(&fwd, &fwd, 1.0f);
    vec_sub_ba(&eye, camera_position, &p0);
    vec3_cross(&nrm, &eye, &fwd);
    vec_set_length(&nrm, &nrm, 1.0f);
    vec3_cross(&eye, &fwd, &nrm);
    last = p0;
    vec4_transform(&core_quad.v[0], &core_quad.v[0], &fwd);
    vec4_transform(&core_quad.v[1], &core_quad.v[1], &fwd);
    vec4_transform(&glow_quad.v[0], &glow_quad.v[0], &fwd);
    vec4_transform(&glow_quad.v[1], &glow_quad.v[1], &fwd);
    for (; i < points; i++) {
        core_quad.v[2] = core;
        vec_scale((f32 *)&core_quad.v[3], (f32 *)&core_quad.v[2], -1.0f);
        glow_quad.v[2] = glow;
        vec_scale((f32 *)&glow_quad.v[3], (f32 *)&glow_quad.v[2], -1.0f);
        if (i == points - 1) {
            vec4_transform(&last, &line_points[i], &dir);
        } else {
            vec4_transform(&p0, &line_points[i], &dir);
            vec4_transform(&p1, &line_points[i + 1], &dir);
            vec_sub_ab(&fwd, &p1, &p0);
            vec_set_length(&fwd, &fwd, 1.0f);
            vec_sub_ba(&eye, camera_position, &p0);
            vec3_cross(&nrm, &eye, &fwd);
            vec_set_length(&nrm, &nrm, 1.0f);
            vec3_cross(&eye, &fwd, &nrm);
            last = p0;
        }
        vec4_transform(&core_quad.v[2], &core_quad.v[2], &fwd);
        vec4_transform(&core_quad.v[3], &core_quad.v[3], &fwd);
        vec4_transform(&glow_quad.v[2], &glow_quad.v[2], &fwd);
        vec4_transform(&glow_quad.v[3], &glow_quad.v[3], &fwd);
        if (i == 1 && lightning_bolt_long_glow_alpha == glow_alpha) {
            u32 core_rgba = core_quad.rgba[0];
            u32 glow_rgba;
            core_quad.rgba[1] = 0xFFFFFF;
            core_quad.rgba[0] = 0xFFFFFF;
            glow_rgba = glow_quad.rgba[0];
            glow_quad.rgba[0] = glow_quad.rgba[1] = vars->unk_24 & 0xFFFFFF;
            fx_quad_draw(&core_quad, 0, 0);
            fx_quad_draw(&glow_quad, 0, 0);
            core_quad.rgba[0] = core_quad.rgba[1] = core_quad.rgba[2] = core_quad.rgba[3] = core_rgba;
            glow_quad.rgba[0] = glow_quad.rgba[1] = glow_quad.rgba[2] = glow_quad.rgba[3] = glow_rgba;
        } else if (i == points - 2 && lightning_bolt_long_glow_alpha == glow_alpha) {
            u32 core_rgba = core_quad.rgba[2];
            u32 glow_rgba;
            core_quad.rgba[3] = 0xFFFFFF;
            core_quad.rgba[2] = 0xFFFFFF;
            glow_rgba = glow_quad.rgba[2];
            glow_quad.rgba[2] = glow_quad.rgba[3] = vars->unk_24 & 0xFFFFFF;
            fx_quad_draw(&core_quad, 0, 0);
            fx_quad_draw(&glow_quad, 0, 0);
            core_quad.rgba[0] = core_quad.rgba[1] = core_quad.rgba[2] = core_quad.rgba[3] = core_rgba;
            glow_quad.rgba[0] = glow_quad.rgba[1] = glow_quad.rgba[2] = glow_quad.rgba[3] = glow_rgba;
        } else {
            fx_quad_draw(&core_quad, 0, 0);
            fx_quad_draw(&glow_quad, 0, 0);
        }
        core_quad.v[0] = core_quad.v[2];
        core_quad.v[1] = core_quad.v[3];
        glow_quad.v[0] = glow_quad.v[2];
        glow_quad.v[1] = glow_quad.v[3];
        width_ease = scalar_cubic(-1.0f, base_v, 1.0f, base_v, (f32)i / (f32)points);
        core.z = lightning_bolt_start_half_width + (lightning_bolt_end_half_width - lightning_bolt_start_half_width) * width_ease;
        glow.z = core.z * lightning_bolt_glow_width_scale;
        core_quad.st[0][0] = vars->unk_14 + base_v;
        core_quad.st[0][1] = base_v;
        core_quad.st[1][0] = vars->unk_14 + base_v;
        core_quad.st[1][1] = 1.0f;
        core_quad.st[2][0] = vars->unk_14 + 1.0f;
        core_quad.st[2][1] = base_v;
        core_quad.st[3][0] = vars->unk_14 + 1.0f;
        core_quad.st[3][1] = 1.0f;
    }
}
/* localdecomp:end func_L01_0034F168 */

/* localdecomp:start func_L01_0034F7E8 */
/* Does nothing. */
void moby_empty_update_7(void) {

}
/* localdecomp:end func_L01_0034F7E8 */

/* localdecomp:start func_L01_0034F7F0 */
extern s32 lens_flare_initialized[];
extern f32 lens_flare_brightness[];
extern s32 lens_flare_texture_base;
extern s32 level_current;
extern vu0_q lens_flare_source_positions[];
extern void lens_flare_init(struct Moby *);
extern f32 lens_flare_visibility(struct Moby *);
extern void lens_l01_flare_draw();
extern void draw_callback2_add(void (*)(void), struct Moby *);
/* Update of the lens flare moby: on its first frame picks the flare's texture set and source
   position for the current level and sets up its elements; afterwards measures how visible the
   source is and queues the flare's draw. */
void lens_flare_update(struct Moby *moby) {
    struct LensFlareVars *pvars = moby->pvar;
    s32 level;
    s32 i;
    switch (moby->state) {
    case 0:
        moby->update_dist = 255;
        moby->state = 1;
        lens_flare_initialized[0] = 0;
        level = level_current;
        i = 0;
        if (level == 1) {
            lens_flare_texture_base = 100;
        } else if (level == 2) {
            lens_flare_texture_base = 101;
            i = 1;
        } else if (level == 5) {
            lens_flare_texture_base = 105;
            i = 2;
        } else if (level == 16) {
            lens_flare_texture_base = 100;
            i = 3;
        } else if (level == 26) {
            lens_flare_texture_base = 100;
            i = 5;
        }
        *(vu0_q *)&pvars->unk_00 = lens_flare_source_positions[i];
        lens_flare_init(moby);
        break;
    case 1:
        lens_flare_brightness[0] = lens_flare_visibility(moby);
        draw_callback2_add(lens_l01_flare_draw, moby);
        break;
    }
}
/* localdecomp:end func_L01_0034F7F0 */

/* localdecomp:start func_L01_0034F908 */
#include "vu0.h"
/* VU0 j-form: needs -mvu0-use-vf0-vf2 on this file (config/levels/text_parts.txt). */
extern s32 screen_width;
extern s32 screen_width_0034F908[] __attribute__((section(".sdata")));
__asm__(".extern D_L01_001E1A08, 4");
extern f32 lens_flare_source_visibility;
/* Returns how visible the flare's source is, for the flare's brightness: -1 when it is behind
   the camera or off screen, otherwise probably the unoccluded share of a 16 by 8 box around its
   screen position. */
f32 lens_flare_visibility(struct Moby *moby)
{
    extern f32 vec3_dot(void *, void *);
    extern void world_to_screen_pixels(void *, s32 *, s32 *);
    extern s32 pixel_query_add(s32, u16, u16, s32, s32, s32, f32 *);
    vu0_v4 v;
    s32 x, y;
    s32 t;
    struct LensFlareVars *pvars = moby->pvar;
    f32 facing;
    {
        vu0_q a, b, r;
        __asm__("lqc2 %0, %1" : "=j"(b) : "m"(*(vu0_v4 *)camera_position));
        __asm__("lqc2 %0, %1" : "=j"(a) : "m"(*(vu0_v4 *)&pvars->unk_00));
        __asm__("vsub.xyz %0, %1, %2" : "=j"(r) : "j"(a), "j"(b));
        __asm__("sqc2 %1, %0" : "=m"(v) : "j"(r));
    }

    facing = vec3_dot(&v, camera_position + 0x20);
    world_to_screen_pixels(pvars, &x, &y);
    t = x;
    if (t < 0 || t >= screen_width - 16) goto invalid;
    t = y;
    if (t < 0 || t >= screen_width_0034F908[1] - 8 || !(facing > 0.0f)) goto invalid;
    if (pixel_query_add(-1, x, y, 16, 8, 0, &lens_flare_source_visibility) == -1) {
invalid:
        lens_flare_source_visibility = -1.0f;
    }
    return lens_flare_source_visibility;
}
/* localdecomp:end func_L01_0034F908 */

/* localdecomp:start func_L01_0034FA00 */
#include "vu0.h"
typedef struct {
    u8 *owner;          /* 0x00: the moby that set the flare up */
    s32 initialized;    /* 0x04 */
    f32 brightness;     /* 0x08: overall brightness */
    s32 valueC;
    s16 alpha[16];          /* 0x10 */
    s16 texture_offset[16]; /* 0x30: texture index offset */
    s32 color[16];          /* 0x50 */
    f32 line_position[16];  /* 0x90: place along the line through the screen centre */
    f32 size[16];           /* 0xD0 */
} LensFlare;
extern LensFlare lens_flare_state;
extern s32 rand_below(s32);
extern f32 rand_range(f32, f32);
extern f32 angle_wrap_front(f32);
extern f32 fast_cos(f32);

/* Sets up the lens flare's 14 sprites once: a large main glow at the source, and 13 others with
   random reddish tints, textures and places along the line through the screen center. */
void lens_flare_init(struct Moby *moby) {
    s32 i;
    s32 tint;
    s32 r, g;
    f32 t;
    if (lens_flare_state.initialized == 1) return;
    lens_flare_state.owner = moby;
    lens_flare_state.initialized = 1;
    for (i = 1; i < 14; i++) {
        tint = rand_below(63) + 1;
        switch (rand_below(6)) {
        case 0: lens_flare_state.color[i] = 0x202080 - (tint << 16) + tint; break;
        case 1: lens_flare_state.color[i] = 0x202080 + (tint << 8) + tint; break;
        case 2: lens_flare_state.color[i] = 0x202080 + (rand_below(tint) << 8) + tint; break;
        case 3:
            r = rand_below(tint);
            g = rand_below(tint);
            lens_flare_state.color[i] = 0x202080 + (r << 16) + (g << 8) + tint;
            break;
        default: lens_flare_state.color[i] = 0x202080; break;
        }
        lens_flare_state.texture_offset[i] = rand_below(30) / 10 + 1;
        lens_flare_state.line_position[i] = rand_range(-0.95f, 2.4f);
        t = fabs_asm(fast_cos(angle_wrap_front(lens_flare_state.line_position[i] + 1.0f)));
        lens_flare_state.size[i] = t * t * t * 1.4f;
        lens_flare_state.alpha[i] = 32;
    }
    lens_flare_state.line_position[0] = -1.0f;
    lens_flare_state.size[0] = 2.0f;
    lens_flare_state.color[0] = 0x808080;
    lens_flare_state.texture_offset[0] = 0;
    lens_flare_state.alpha[0] = 127;
}
/* localdecomp:end func_L01_0034FA00 */

/* localdecomp:start func_L01_0034FC28 */
#include "vu0.h"
/* the same object as `lens_flare_init`'s `lens_flare_state` */
extern LensFlare lens_flare_state_0034FC28;
extern s32 screen_center_x;
extern s32 screen_center_y;
extern s32 screen_offset_x;
extern s32 screen_offset_y;
__asm__(".extern D_001D4BC8, 16");
__asm__(".extern D_001D4BCC, 16");
__asm__(".extern D_001D4BD0, 16");
__asm__(".extern D_001D4BD4, 16");
extern f32 vec_distance(void *, void *);
extern void world_to_screen(f32 *, void *);
extern void fx_screen_rect_textured(s32, s32, s32, s32, s32, s32, s32, s32, long, long);

/* Draw callback of the lens flare: places each sprite on the line from the source through the
   screen center and draws it, fading near the screen edges and when the camera is within 6 units
   of the source. Drops the flare if its owner moby is gone. */
void lens_l01_flare_draw(struct Moby *moby) {
    struct LensFlare2Vars *pvars = moby->pvar;
    f32 source_screen[4];
    f32 screen_center[4];
    f32 to_center[4];
    f32 o[4];
    f32 q[4];
    f32 camera_distance;
    f32 a, b, e;
    s32 base_size;
    s32 i;
    s32 sz;
    s32 rgba;
    long tex;

    if (lens_flare_state_0034FC28.initialized != 1) {
        lens_flare_state_0034FC28.initialized = 0;
        return;
    }
    if (lens_flare_state_0034FC28.owner[0x20] & 0x80) {
        lens_flare_state_0034FC28.initialized = 0;
        return;
    }
    if (lens_flare_state_0034FC28.brightness <= 0.0f) return;
    camera_distance = vec_distance(camera_position, pvars);
    screen_center[0] = screen_center_x;
    screen_center[1] = screen_center_y;
    i = 0;
    base_size = 64;
    world_to_screen(source_screen, pvars);
    source_screen[0] = (source_screen[0] - screen_offset_x) * 0.0625f;
    source_screen[1] = (source_screen[1] - screen_offset_y) * 0.0625f;
    to_center[0] = screen_center[0] - source_screen[0];
    to_center[1] = screen_center[1] - source_screen[1];
    for (; i < 14; i++) {
        tex = fx_tex0(lens_flare_texture_base + lens_flare_state_0034FC28.texture_offset[i]);
        o[0] = to_center[0] * lens_flare_state_0034FC28.line_position[i];
        o[1] = to_center[1] * lens_flare_state_0034FC28.line_position[i];
        q[0] = screen_center[0] + o[0];
        q[1] = screen_center[1] + o[1];
        a = camera_distance - 5.0f;
        if (a > 1.0f) a = 1.0f;
        else if (a < 0.0f) a = 0.0f;
        b = fabs_asm(to_center[0]) / screen_center[0] * -5.0f + 5.5f;
        if (b > 1.0f) b = 1.0f;
        else if (b < 0.0f) b = 0.0f;
        e = fabs_asm(to_center[1]) / screen_center[1] * -5.0f + 5.5f;
        if (e > 1.0f) e = 1.0f;
        else if (e < 0.0f) e = 0.0f;
        a = a * (b * e * lens_flare_state_0034FC28.brightness);
        rgba = ((s32)(a * lens_flare_state_0034FC28.alpha[i]) << 24)
             | (lens_flare_state_0034FC28.color[i] & 0xFFFFFF);
        sz = (f32)base_size * lens_flare_state_0034FC28.size[i];
        packet_set_gs_register(0x42, 0x8000000048);
        fx_screen_rect_textured(q[0] - (sz >> 1), q[1] - (sz >> 1), sz, sz, 0, 0, 64, 64, rgba, tex);
    }
    lens_flare_state_0034FC28.brightness = 0.0f;
}
/* localdecomp:end func_L01_0034FC28 */

/* localdecomp:start func_L01_0034FFE8 */
extern void moby_remove(struct Moby *object);

/* from rac2-decomp's func_L00_0040DF00, renamed */
void moby_expire_timer_update(struct Moby *moby)
{
    struct VarsRecord *timers = moby->pvar;
    /* The first timer in the pvars decides when the moby is removed; the second (+4) only counts
       down while the first is running. */
    if (timer_tick_short(timers) == 0)
        timer_tick_short(timers->unk_04);
    else
        moby_remove(moby);
}
/* localdecomp:end func_L01_0034FFE8 */
