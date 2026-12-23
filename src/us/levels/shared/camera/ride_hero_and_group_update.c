#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_003D1210 (src/levels/shared/L01_003D0D48.c). */
#include "common.h"
#include "structs/hero.h"

typedef int u128_t __attribute__((mode(TI)));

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
    u8 pad0[8];
    void (*set)(u8 *, void *);
    void (*get)(u8 *, void *);
} GroupMemberMoveMethods;
typedef struct { u8 pad0[8]; s32 (*test)(u8 *); } GroupMemberFilterMethods;
typedef struct { u8 pad0[0x2C]; s32 group; f32 blend; u8 pad34[12]; s32 filter; u8 pad44[16]; f32 radius; u8 pad58[0x64]; s32 timers[30]; f32 old_radius; u8 pad138[8]; vu0_v4 position, previous; } RideGroupVars;
void ride_hero_and_group_update(u8 *object, RideGroupVars *state) {
    extern f32 func_00388770(void *);
    extern void func_00388830(vu0_v4 *, vu0_v4 *, f32);
    extern void func_003886E8(f32 *, f32 *, f32);
    extern void func_003886C0(void *, void *, void *, f32);
    extern void *class_vtable_get(s32, s32, s32);
    extern s32 func_0037E208(s32, s32);
    extern f32 func_0037E250(f32, f32);
    extern f32 func_0037E2A8(void);
    extern f32 func_00388960(f32);
    extern f32 func_00388978(f32);
    extern f32 dist2_xy(void *, void *);
    vu0_v4 delta, correction, forward, base, current, output, jitter;
    f32 strength;
    f32 angle;
    GroupMemberMoveMethods *table;
    GroupMemberFilterMethods *filter;
    u16 *p;
    u8 *m;
    s32 index;
    s32 group;
    vec_sub_ab(&delta, hero_position_us, &state->position);
    delta.z = 0;
    {
        f32 dist = func_00388770(&delta);
        f32 radius = state->radius;
        if (dist > radius) {
            dist -= radius;
            func_00388830(&correction, &delta, dist);
            vec_sub_ab(hero_position_us + 0x80, hero_position_us + 0x80, &correction);
        } else if (dist > radius * ride_soft_radius_fraction_us) {
            f32 falloff;
            dist -= radius * ride_soft_radius_fraction_us;
            falloff = dist / (radius * (1.0f - ride_soft_radius_fraction_us));
            dist = dist * falloff * falloff;
            func_00388830(&correction, &delta, dist);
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
        *(u128_t *)&state->previous = *(u128_t *)&state->position;
        vec_sub_ba(&delta, &state->position, hero_position_us);
        func_003886E8((f32 *)&delta, (f32 *)&delta, 1.0f - ratio);
    }
    vec_sub_ab(hero_position_us + 0x80, hero_position_us + 0x80, &delta);
    if (state->group == -1) return;
    table = class_vtable_get(0x1B78, 0, 16);
    func_003886E8((f32 *)&forward, (f32 *)(object + 0xC0), 4.0f);
    vec_add_ba(&forward, &forward, hero_position_us);
    {
        f32 blend = state->blend;
        if (blend < 0.45f) {
            *(u128_t *)&base = *(u128_t *)&forward;
        } else if (blend < 0.95f) {
            func_003886C0(&base, &forward, &state->position, (blend - 0.45f) * 2.0f);
        } else {
            *(u128_t *)&base = *(u128_t *)&state->position;
        }
    }
    p = moby_groups_us[state->group];
    index = 0;
    while ((u8)(group = state->group) != 0xFF && group <= moby_group_total_us && p != 0 && ((s16)p[-1] >= 0 || p == moby_groups_us[group])) {
    m = moby_array_base_veldin_us + ((*p & 0x7FFF) << 8);
    if (m == 0) return;
    if (m[0x20] == 0xFE) {
        index++;
        goto next;
    }
    if (m[0x20] == 0xFD) {
        index++;
        goto next;
    }
    if (state->filter != -1) {
        filter = class_vtable_get(*(s16 *)(m + 0xAA), 1, 0x1C);
        if (filter == 0 || filter->test(m) != 0) goto next;
    }
    if (state->timers[index] == 0) {
        *(u128_t *)&output = *(u128_t *)&base;
        state->timers[index] = D_L01_001DFBC0_003CF8C0 + func_0037E208(15, 30);
    } else if (state->blend > 0.99f) {
        *(u128_t *)&output = *(u128_t *)&base;
    } else if (state->timers[index] < D_L01_001DFBC0_003CF8C0) {
        table->get(m, &current);
        if (state->blend > 0.95f)
            strength = 1.0f - (state->blend - 0.95f) / 0.05f;
        else
            strength = 1.0f;
        vec_sub_ab(&jitter, &base, &current);
        func_003886E8((f32 *)&jitter, (f32 *)&jitter, 1.0f + func_0037E250(-0.2f, 0.3f) * strength);
        vec_add_ab(&output, &current, &jitter);
        strength *= func_0037E250(0.25f, 2.0f);
        angle = func_0037E2A8();
        jitter.x = func_00388960(angle) * strength;
        jitter.y = func_00388978(angle) * strength;
        jitter.z = 0.0f;
        vec_add_ab(&output, &output, &jitter);
        output.z = base.z;
        state->timers[index] = D_L01_001DFBC0_003CF8C0 + func_0037E208(45, 120);
    } else if (state->timers[index] - 80 < D_L01_001DFBC0_003CF8C0 && dist2_xy(&current, &base) > 64.0f) {
        table->get(m, &current);
        if (state->blend > 0.95f)
            strength = 1.0f - (state->blend - 0.95f) / 0.05f;
        else
            strength = 1.0f;
        vec_sub_ab(&jitter, &base, &current);
        func_003886E8((f32 *)&jitter, (f32 *)&jitter, 1.0f + func_0037E250(0.1f, 0.4f) * strength);
        vec_add_ab(&output, &current, &jitter);
        strength *= func_0037E250(0.5f, 2.5f);
        angle = func_0037E2A8();
        jitter.x = func_00388960(angle) * strength;
        jitter.y = func_00388978(angle) * strength;
        jitter.z = 0.0f;
        vec_add_ab(&output, &output, &jitter);
        output.z = base.z;
        state->timers[index] = D_L01_001DFBC0_003CF8C0 + func_0037E208(80, 160);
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
