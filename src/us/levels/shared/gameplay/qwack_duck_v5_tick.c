#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/shared_gameplay_records.h"
#include "common.h"
#include "vu0.h"
#include "structs/globals_gameplay.h"


typedef struct {
    u8 pad0[0x6C];
    f32 damage;
    u8 pad70[0xF0 - 0x70];
} Row;
extern vu0_v4 cutting_wave_strand_points_tip6 __attribute__((section(".sdata")));
extern u8 D_L01_001E2430[] __attribute__((section(".sdata")));
extern s32 qwack_duck_v5_tick_us(void *);
extern s32 timer_tick_us(void *);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern void vec_scale_us(void *, void *, f32);
extern struct Moby *target_search_level(void *, f32, f32, f32, f32, s32);
extern s32 coll_line_us(void *, void *, s32, void *, s32);
extern f32 rand_range_us(f32, f32);


/* localdecomp:start func_L01_003D8420 */
extern struct LightSlots light_slots_us[];

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ f32 unk_10;
} QwackDuckV5TickData;

/* Per-frame upkeep of the Blitzer duck: moves and pulses its blue light, looks for a target when
   it is not already attacking or hovering at rest (switching to state 2 if the line to it is
   clear, else state 3), bobs it, emits its particles and explodes it after 11 pecks. Returns 1 if
   the duck has no pvars, else 0. */
s32 qwack_duck_v5_tick_us(void *self) {
    struct Moby *obj = self;
    extern void blob_shadow_add(void *, f32);
    extern s32 light_add(void *, f32, f32, u32);
    extern f32 angle_add_us(f32, f32);
    extern f32 fast_sin_us(f32);
    extern s32 colour_lerp_us(s32, s32, f32);
    extern u8 *moby_damage_record_us(void *);
    extern void moby_set_state(void *, s32, s32);
    extern void blitzer_duck_particles_us(void *);
    extern void qwack_duck_v5_explode_us(void *);
    vu0_v4 pos;
    vu0_v4 targetpos;
    struct ClassL01_003d8420Record *state = obj->pvar;
    u8 *objpos;
    f32 phase, bob;
    s32 color;
    if (!state) return 1;
    objpos = &obj->position;
    blob_shadow_add(obj, 0.6f);
    timer_tick_us((u8 *)state + 0x4C);
    if (state->light == -1)
        state->light = light_add(objpos, 5.5f, 0.0f, 0x4080FF);
    pos = obj->position;
    if (state->light >= 0) {
        ((struct LightSlots *)((state->light<<5)+(s32)light_slots_us))->pos = pos.x;
        ((struct LightSlots *)((state->light<<5)+(s32)light_slots_us))->y = pos.y;
        ((struct LightSlots *)((state->light<<5)+(s32)light_slots_us))->z = pos.z;
        phase = rand_range_us(800.0f,160.0f) * 0.01745329238474369f;
        phase = angle_add_us(state->phase, phase * 0.0166666675f);
        state->phase = phase;
        ((struct LightSlots *)((state->light<<5)+(s32)light_slots_us))->w = (fast_sin_us(phase * 0.1f) * 0.5f + 0.5f) + 3.5f;
        color = colour_lerp_us(0x3065FF,0x5585FF,fast_sin_us(state->phase)*0.5f+0.5f);
        ((struct LightSlots *)((state->light<<5)+(s32)light_slots_us))->red = (color & 255) * 0.0078125f;
        ((struct LightSlots *)((state->light<<5)+(s32)light_slots_us))->green = ((color >> 8) & 255) * 0.0078125f;
        ((struct LightSlots *)((state->light<<5)+(s32)light_slots_us))->blue = ((color >> 16) & 255) * 0.0078125f;
    }
    if (obj->state != 2 && obj->state != 3 && obj->state != 0) {
        struct Moby *target;
        targetpos = obj->position;
        target = (struct Moby *)target_search_level(&targetpos,1.0471975803375244f,30.0f,-1.0f,-1.0f,0);
        state->target = target;
        if (!target || (target->mode_flags&2) || target->state == 0xFE || target->state == 0xFD ||
            !(u8 *)target->pclass || target->pclass->kind != 5) goto clear_target;
        {
            QwackDuckV5TickData *data;
            targetpos = target->position;
            data = moby_damage_record_us(state->target);
            if (data) {
                vec_scale_us(&targetpos, (u8 *)state->target+0xE0, data->unk_10);
                vec_add_ab(&targetpos,&targetpos,(u8 *)state->target+0x10);
            }
            if (coll_line_us(objpos,&targetpos,2,obj,0)) {
                state->target = 0;
                moby_set_state(obj,3,-1);
                if (obj->cur_seq != 3) moby_anim_blend_us(obj,3,0,0);
            } else {
                moby_set_state(obj,2,-1);
                moby_anim_blend_us(obj,5,0,10);
            }
        }
        goto search_done;
clear_target:
        state->target = 0;
    }
search_done:
    if (obj->state == 2) {
        state->angle2 = angle_add_us(state->angle2,state->angle);
        bob = fast_sin_us(state->angle2);
        bob *= rand_range_us(0.01f,0.03f);
        obj->position.z += bob;
    } else {
        state->angle2 = angle_add_us(state->angle2,state->angle);
        bob = fast_sin_us(state->angle2);
        bob *= rand_range_us(0.0025f,0.0075f);
        obj->position.z += bob;
    }
    blitzer_duck_particles_us(obj);
    if (state->unk_3C >= 11) qwack_duck_v5_explode_us(obj);
    return 0;
}
/* localdecomp:end func_L01_003D8420 */
