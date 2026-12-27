#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "common.h"
#include "structs/hero.h"
#include "structs/camera_types.h"


/* localdecomp:start func_L01_003CF8C0 */
#include "vu0.h"
extern u8 hero_position_us[];
__asm__(".extern D_L01_001E00D8, 4");
extern f32 ride_soft_radius_fraction_us;
__asm__(".extern D_L01_001DF2A8, 4");
extern s32 moby_group_total_us;
extern u16 *moby_groups_us[];
extern u8 *moby_array_base_veldin_us;
extern s32 D_L01_001DFBC0_003CF8C0;
typedef struct {
    /* 0x000 */ u8 pad0[0x2C];
    /* 0x02C */ s32 group;
    /* 0x030 */ f32 blend;
    /* 0x034 */ u8 pad34[12];
    /* 0x040 */ s32 filter;
    /* 0x044 */ u8 pad44[16];
    /* 0x054 */ f32 radius;
    /* 0x058 */ u8 pad58[0x64];
    /* 0x0BC */ s32 timers[30];
    /* 0x134 */ f32 old_radius;
    /* 0x138 */ u8 pad138[8];
    /* 0x140 */ vu0_v4 position;
    /* 0x150 */ vu0_v4 previous;
} RideGroupVars;
/* Keeps the hero within the path's radius of the current path point, horizontally, and carries
   him along as that point moves. Then, if the ride has a moby group, steers each member toward a
   spot ahead of the hero (closer to the path point as progress rises), each on its own random
   retarget timer. */
void ride_hero_and_group_update_us(u8 *object, RideGroupVars *state) {
    extern f32 vec_length_us(void *);
    extern void vec_set_length_us(vu0_v4 *, vu0_v4 *, f32);
    extern void vec_scale_us(f32 *, f32 *, f32);
    extern void vec3_lerp_us(void *, void *, void *, f32);
    extern void *class_vtable_get(s32, s32, s32);
    extern s32 rand_int_us(s32, s32);
    extern f32 rand_range_us(f32, f32);
    extern f32 rand_angle_us(void);
    extern f32 fast_cos_us(f32);
    extern f32 fast_sin_us(f32);
    extern f32 dist2_xy(void *, void *);
    vu0_v4 delta, correction, forward, base, current, output, jitter;
    f32 strength;
    f32 angle;
    GroupMemberMoveMethods *table;
    GroupMemberFilterMethods *filter;
    u16 *p;
    struct Moby *m;
    s32 index;
    s32 group;
    vec_sub_ab(&delta, hero_position_us, &state->position);
    delta.z = 0;
    {
        f32 dist = vec_length_us(&delta);
        f32 radius = state->radius;
        if (dist > radius) {
            dist -= radius;
            vec_set_length_us(&correction, &delta, dist);
            vec_sub_ab(hero_position_us + 0x80, hero_position_us + 0x80, &correction);
        } else if (dist > radius * ride_soft_radius_fraction_us) {
            f32 falloff;
            dist -= radius * ride_soft_radius_fraction_us;
            falloff = dist / (radius * (1.0f - ride_soft_radius_fraction_us));
            dist = dist * falloff * falloff;
            vec_set_length_us(&correction, &delta, dist);
            vec_sub_ab(hero_position_us + 0x80, hero_position_us + 0x80, &correction);
        }
    }
    vec_sub_ba(&delta, &state->position, &state->previous);
    delta.z = 0;
    vec_add_ab(hero_position_us + 0x80, hero_position_us + 0x80, &delta);
    {
        f32 radius = state->radius;
        f32 ratio = radius / radius;
        state->old_radius = radius;
        state->previous = state->position;
        vec_sub_ba(&delta, &state->position, hero_position_us);
        vec_scale_us((f32 *)&delta, (f32 *)&delta, 1.0f - ratio);
    }
    vec_sub_ab(hero_position_us + 0x80, hero_position_us + 0x80, &delta);
    if (state->group == -1) return;
    table = class_vtable_get(0x1B78, 0, 16);
    vec_scale_us((f32 *)&forward, (f32 *)(object + 0xC0), 4.0f);
    vec_add_ba(&forward, &forward, hero_position_us);
    {
        f32 blend = state->blend;
        if (blend < 0.45f) {
            base = forward;
        } else if (blend < 0.95f) {
            vec3_lerp_us(&base, &forward, &state->position, (blend - 0.45f) * 2.0f);
        } else {
            base = state->position;
        }
    }
    p = moby_groups_us[state->group];
    index = 0;
    while ((u8)(group = state->group) != 0xFF && group <= moby_group_total_us && p != 0 && ((s16)p[-1] >= 0 || p == moby_groups_us[group])) {
    m = moby_array_base_veldin_us + ((*p & 0x7FFF) << 8);
    if (m == 0) return;
    if (m->state == 0xFE) {
        index++;
        goto next;
    }
    if (m->state == 0xFD) {
        index++;
        goto next;
    }
    if (state->filter != -1) {
        filter = class_vtable_get(m->oclass, 1, 0x1C);
        if (filter == 0 || filter->test(m) != 0) goto next;
    }
    if (state->timers[index] == 0) {
        output = base;
        state->timers[index] = D_L01_001DFBC0_003CF8C0 + rand_int_us(15, 30);
    } else if (state->blend > 0.99f) {
        output = base;
    } else if (state->timers[index] < D_L01_001DFBC0_003CF8C0) {
        table->get(m, &current);
        if (state->blend > 0.95f)
            strength = 1.0f - (state->blend - 0.95f) / 0.05f;
        else
            strength = 1.0f;
        vec_sub_ab(&jitter, &base, &current);
        vec_scale_us((f32 *)&jitter, (f32 *)&jitter, 1.0f + rand_range_us(-0.2f, 0.3f) * strength);
        vec_add_ab(&output, &current, &jitter);
        strength *= rand_range_us(0.25f, 2.0f);
        angle = rand_angle_us();
        jitter.x = fast_cos_us(angle) * strength;
        jitter.y = fast_sin_us(angle) * strength;
        jitter.z = 0.0f;
        vec_add_ab(&output, &output, &jitter);
        output.z = base.z;
        state->timers[index] = D_L01_001DFBC0_003CF8C0 + rand_int_us(45, 120);
    } else if (state->timers[index] - 80 < D_L01_001DFBC0_003CF8C0 && dist2_xy(&current, &base) > 64.0f) {
        table->get(m, &current);
        if (state->blend > 0.95f)
            strength = 1.0f - (state->blend - 0.95f) / 0.05f;
        else
            strength = 1.0f;
        vec_sub_ab(&jitter, &base, &current);
        vec_scale_us((f32 *)&jitter, (f32 *)&jitter, 1.0f + rand_range_us(0.1f, 0.4f) * strength);
        vec_add_ab(&output, &current, &jitter);
        strength *= rand_range_us(0.5f, 2.5f);
        angle = rand_angle_us();
        jitter.x = fast_cos_us(angle) * strength;
        jitter.y = fast_sin_us(angle) * strength;
        jitter.z = 0.0f;
        vec_add_ab(&output, &output, &jitter);
        output.z = base.z;
        state->timers[index] = D_L01_001DFBC0_003CF8C0 + rand_int_us(80, 160);
    } else {
    skip:
        index++;
        goto next;
    }
    table->set(m, &output);
    index++;
next:
    p++;
    }
}
/* localdecomp:end func_L01_003CF8C0 */
