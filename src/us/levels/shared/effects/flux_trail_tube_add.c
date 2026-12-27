#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_effects.h"
#include "structs/moby.h"
#include "common.h"
#include "structs/effects_types.h"


/* localdecomp:start func_L01_00348120 */
#include "vu0.h"
typedef struct {
    /* 0x00 */ vu0_q a, b;
    /* 0x20 */ vu0_v4 c;
    /* 0x30 */ vu0_q d, e;
    /* 0x50 */ s16 active;
    /* 0x52 */ s16 timer;
    /* 0x54 */ f32 u;
    /* 0x58 */ f32 v;
    /* 0x5C */ f32 inv;
} Row;
extern s32 hero_state_us[];
extern s32 level_custom_gravity_us;
extern s32 flux_sprite_start_size_max;
__asm__(".extern D_L01_001DD3AC, 4");
static __inline__ void qcopy_00348A98(void *dst, void *src) {
    *(vu0_q *)dst = *(vu0_q *)src;
}

/*
 * Starts the trail tube at index pvars +0x18: three points from the moby's position and the step
 * vector at the start of the pvars, the axes its rings are built on, and a life of
 * `flux_tube_life` frames. Does nothing in hero state 29.
 */
void flux_trail_tube_add_us(struct Moby *m) {
    extern char *entity_slot_data(s32, s32);
    extern Info *entity_slot_header(s32, s32);
    extern void vec_set_length_us(void *, void *, f32);
    extern void gravity_direction_us(void *, f32 *, s32);
    extern void vec3_cross_us(void *, void *, void *);
    vu0_v4 a, b, c;
    struct FluxShotVars *p = m->pvar;
    Row *rows;
    if (hero_state_us[0] == 29) return;
    rows = (Row *)(entity_slot_data(0xC04, p->slot) + entity_slot_header(0xC04, p->slot)->unk_00);
    vec_set_length_us(&a, p, 1.0f);
    *(vu0_q *)&b = 0;
    b.z = 1.0f; b.w = 1.0f;
    if (level_custom_gravity_us) gravity_direction_us(&m->position, &b.x, 1);
    vec3_cross_us(&c, &a, &b);
    vec_set_length_us(&c, &c, 1.0f);
    vec3_cross_us(&rows[p->unk_18].e, &c, &a);
    rows[p->unk_18].d = *(vu0_q *)&a;
    rows[p->unk_18].a = *(vu0_q *)&m->position;
    vec_add_ab(&rows[p->unk_18].b, &m->position, p);
    qcopy_00348A98(&rows[p->unk_18].c, &rows[p->unk_18].b);
    rows[p->unk_18].timer = (flux_sprite_start_size_max);
    rows[p->unk_18].inv = 1.0f / rows[p->unk_18].timer;
    rows[p->unk_18].u = 0;
    rows[p->unk_18].v = 0;
    rows[p->unk_18].active = 1;
}
/* localdecomp:end func_L01_00348120 */
