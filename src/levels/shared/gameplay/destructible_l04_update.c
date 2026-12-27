#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "structs/enemy.h"
#include "structs/moby.h"

/* localdecomp:start func_L04_003E6038 */
#include "vu0.h"

typedef struct {
    void (*unk_00)(void *);
} DestructibleHandlers;

typedef struct {
    /* 0x000 */ u8  pad0[0x30];
    /* 0x030 */ struct DamageRecord damage;
    /* 0x070 */ u8  pulse;
    /* 0x071 */ u8  pad71[0x10];
    /* 0x081 */ u8  light_hit_sequence;
    /* 0x082 */ u8  heavy_hit_sequence;
    /* 0x083 */ u8  pad83[0x45];
    /* 0x0C8 */ f32  light_hit_share;
    /* 0x0CC */ u8  padCC[0x4C];
    /* 0x118 */ f32  same_class_scale;
    /* 0x11C */ u8  pad11C[0x14];
    /* 0x130 */ u8  state;
    /* 0x131 */ u8  pad131[0xF];
    /* 0x140 */ s32  unk_140;
    /* 0x144 */ u8  pad144[0xC];
    /* 0x150 */ s32  unk_150;
    /* 0x154 */ u8  pad154[0xA];
    /* 0x15E */ u8  unk_15E;
} DestructibleVars;



extern void moby_class_list_add(void *);
extern DestructibleHandlers *class_vtable_get_kind0(s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void moby_colour_pulse_update(void *, void *);
extern struct MobyHit *damage_queue_get(void *, s32, s32);
extern s32 timer_tick_short(void *);
extern f32 moby_hit_damage(void *, void *);
extern s32 moby_bangles_break_by_health(void *, void *, void *);
extern s32 moby_play_sound(s32, s32, void *);
extern void vec_set_length(void *, void *, f32);
extern s32 explosion_l04_spawn(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, s32, s32, s32, s32);
extern void destructible_l04_remove(u8 *, s32);

/* Update for a destructible object: sets its health up on the first frame, then applies hits,
   scaling those from mobys of its own class. With no health left it explodes and is removed. */
void destructible_l04_update(struct Moby *moby) {
    DestructibleVars *pvars = moby->pvar;
    struct MobyHit *hit;
    f32 damage;
    vu0_v4 pos;
    vu0_v4 offset_forward;
    vu0_v4 offset_back;

    switch (moby->state) {
    case 0:
        moby_class_list_add(moby);
        if (pvars->unk_150 > 0) {
            DestructibleHandlers *handlers = class_vtable_get_kind0(0x19E1, 0x6C);
            pvars->unk_150 = -1;
            pvars->unk_15E = 2;
            handlers->unk_00(moby);
            return;
        }
        moby_set_state(moby, 1, -1);
        pvars->light_hit_share = 0.01f;
        pvars->unk_140 = 0;
        pvars->damage.health = pvars->damage.max_health;
        pvars->light_hit_sequence = 0xFF;
        pvars->heavy_hit_sequence = 0xFF;
    case 1:
        break;
    default:
        return;
    }
    moby_colour_pulse_update(moby, &pvars->pulse);
    hit = damage_queue_get(moby, 1, 1);
    if (timer_tick_short(&pvars->damage.hit_delay) == 0) {
        hit = 0;
    }
    if (hit != 0) {
        damage = hit->damage;
        if (pvars->same_class_scale != 0.0f && hit->attacker != 0 && moby->oclass == hit->attacker->oclass) {
            hit->damage = damage * pvars->same_class_scale;
        }
    } else {
        hit = damage_queue_get(moby, -1, 0);
        if (hit != 0) {
            damage = hit->damage;
            hit->damage = damage * 0.5f;
            if (pvars->same_class_scale != 0.0f && hit->attacker != 0 && moby->oclass == hit->attacker->oclass) {
                hit->damage *= pvars->same_class_scale;
            }
        }
    }
    moby->hit = 0xFF;
    damage = moby_hit_damage(moby, hit);
    moby->hit = 0xFF;
    pvars->damage.health -= damage;
    if (moby_bangles_break_by_health(moby, &pvars->state, &pvars->damage.health) != 0) {
        moby_play_sound(0, 0, moby);
    }
    if (pvars->damage.health <= 0.0f) {
        vu0_v4 *blast_pos = &pos;
        pos = moby->position;
        vec_set_length(&offset_back, &moby->matrix[1], -2.0f);
        vec_add_ba(blast_pos, &offset_back, blast_pos);
        vec_set_length(&offset_forward, &moby->matrix[0], 1.5f);
        vec_add_ab(blast_pos, &offset_forward, blast_pos);
        explosion_l04_spawn(blast_pos, 0, 0x19, 0x14, 0x14, 0x14, 0x2D, 1, 0.75f, 20.0f, 1, 0, 0, 0);
        moby_play_sound(0, 0, moby);
        destructible_l04_remove((u8 *)moby, 1);
    }
}
/* localdecomp:end func_L04_003E6038 */
