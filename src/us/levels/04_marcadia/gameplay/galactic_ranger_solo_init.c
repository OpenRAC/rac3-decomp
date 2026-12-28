#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_04.h"
#include "names/us/levels/shared.h"
#include "pvars/marcadia.h"
#include "vu0.h"
#include "structs/moby.h"

/*
 * NTSC-U version of `galactic_ranger_solo_init` in
 * src/levels/04_marcadia/gameplay/galactic_ranger_solo_update.c. Constants changed from PAL to
 * NTSC-U: 0.00392 -> 0.00272222.
 */
extern void galactic_ranger_solo_set_sequence(u8 *, s32, s32, s32);
extern void moby_set_state(u8 *, s32, s32);
extern s32 galactic_ranger_solo_init_us(struct Moby *a0);

/* localdecomp:start func_L04_003CC4D8 */

typedef struct GalacticRangerSoloVarsLocal {
    u8 pad0[0x30];
    f32 health;
    s16 max_health;
    u8 pad36[0x2];
    u8 team;
    u8 unk_39;
    u8 pad3A[0x6];
    f32 aim_height;
    u8 damage;
    u8 pad45[0x13];
    u8 look_distance;
    u8 pad59[0x1];
    u8 look_height;
    u8 pad5B[0x15];
    f32 walker_radius;
    f32 clearance;
    f32 step_up;
    f32 step_down;
    f32 max_slope;
    u8 pad84[0x18];
    f32 gravity;
    f32 turn_limit;
    u8 padA4[0xCC];
    u8 state;
    u8 light_hit_sequence;
    u8 heavy_hit_sequence;
    u8 pad173[0x3];
    u8 death_sequence;
    u8 pad177[0x19];
    f32 probe_range;
    f32 probe_offset;
    s16 flags;
    u8 pad19A[0x2];
    f32 repel;
    u8 pad1A0[0x8];
    u8 behavior;
    u8 pad1A9[0x2E];
    u8 no_flinch;
    u8 light_hit_key;
    u8 heavy_hit_key;
    u8 death_key;
    u8 finish_frame;
    u8 pad1DC[0x64];
    s32 unk_240;
    u8 pad244[0xA];
    u8 unk_24E;
    u8 unk_24F;
    u8 pad250[0x80];
    vu0_q unk_2D0;
    u8 pad2E0[0x10];
    s32 unk_2F0;
    s32 unk_2F4;
    s32 unk_2F8;
    u8 pad2FC[0x4];
    void * unk_300;
    s32 unk_304;
    s32 unk_308;
    s16 unk_30C;
    s16 unk_30E;
} GalacticRangerSoloVars;

extern struct Moby *moby_spawn_us(s32 a0, s32 a1);
extern s32 moby_follow_parent(void *a0, u8 *a1);
extern void (**class_vtable_get_kind0(s32 a0, s32 a1))(u8 *);
extern void moby_remove_us(u8 *a0);
extern void galactic_ranger_solo_set_sequence(u8 *a0, s32 a1, s32 a2, s32 a3);
extern void moby_set_state(u8 *a0, s32 a1, s32 a2);

/* Initialises a moby's variable block: copies its position, sets many color, size and angle
 * defaults, allocates a class 0x19C1 child tied to it with moby_follow_parent, then sets state 3
 * (or runs a class 0x19E1 callback when f240 is positive). */
s32 galactic_ranger_solo_init_us(struct Moby *a0) {
    struct GalacticRangerSoloVars *s1 = a0->pvar;
    s16 h34;
    vu0_q position;
    struct Moby *p;
    void (**t)(u8 *);

    position = *(vu0_q *)&a0->position;
    s1->reaction.flags = 0;
    *(vu0_q *)&s1->position = position;
    a0->collision = a0->pclass->collision;
    h34 = s1->damage.max_health;
    s1->reaction.behavior = 255;
    s1->reaction.probe_range = 0.5f;
    s1->reaction.light_hit_key = 2;
    s1->reaction.death_key = 0;
    s1->reaction.finish_frame = 255;
    s1->reaction.death_sequence = 255;
    s1->reaction.light_hit_sequence = 255;
    s1->reaction.state = 12;
    s1->reaction.probe_offset = 0.5f;
    s1->reaction.repel = 0.15f;
    s1->reaction.no_flinch = 1;
    s1->reaction.heavy_hit_key = 2;
    s1->reaction.heavy_hit_sequence = 255;
    s1->walker.radius = 0.75f;
    s1->walker.clearance = 0.2f;
    s1->walker.step_up = 1.0f;
    s1->walker.step_down = 1.75f;
    s1->walker.max_slope = DEG_TO_RAD(75.0f);
    s1->walker.turn_limit = DEG_TO_RAD(20.0f);
    s1->walker.gravity = 0.00272222236f;
    s1->damage.look_distance = 20;
    s1->damage.look_height = 14;

    if (h34 == 0 || s1->damage.health <= 0.0f) {
        s1->damage.max_health = 10;
        s1->damage.health = 10.0f;
    }
    if (s1->damage.damage == 0) {
        s1->damage.damage = 1;
    }
    s1->damage.aim_height = 2.0f;
    s1->damage.team = 1;
    s1->damage.hit_sound = 1;
    if (s1->torso == 0) {
        p = moby_spawn_us(0x19C1, 0x80);
        s1->torso = p;
        moby_follow_parent(p, a0);
    }

    s1->unk_30C = (s1->cuboid_index == -1);
    s1->unk_30E = (s1->cuboid_index2 == -1);
    s1->timer_2F0 = 0;
    s1->timer_2F4 = 0;
    s1->unk_2F8 = 0;
    if (s1->unk_240 > 0) {
        t = class_vtable_get_kind0(0x19E1, 0x6C);
        s1->unk_240 = -1;
        galactic_ranger_solo_set_sequence(a0, 0, 0, 1);
        s1->unk_24E = 11;
        s1->unk_24F = 4;
        (*t)(a0);
        if (s1->torso != 0) {
            moby_remove_us(s1->torso);
            s1->torso = 0;
        }
    } else {
        moby_set_state(a0, 3, 0);
        galactic_ranger_solo_set_sequence(a0, 0, 0, 1);
    }
    return 0;
}
/* localdecomp:end func_L04_003CC4D8 */
