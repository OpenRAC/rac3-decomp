#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/vehicles_types.h"
#include "structs/moby.h"

/*
 * NTSC-U version of `vehicle_update_damage`. Constants changed from PAL to NTSC-U: 0.1 ->
 * 0.0833333.
 */
/* localdecomp:start func_L39_00666488 */
typedef struct MpVehicleDamageView {
    u8 pad0[0x270];
    u8 pos270[0x60];
    VehicleDamageMoby *o2D0;
    u8 pad2D4[4];
    VehicleDamageHero *ratchet;
    VehicleDamageHero *ratchet2;
    u8 pad2E0[8];
    s32 destroy_time;
    u8 pad2EC[0x2F8 - 0x2EC];
    s32 flags;
    u8 pad2FC[0x308 - 0x2FC];
    f32 health;
    u8 pad30C[0x328 - 0x30C];
    s32 unk_328;
} MpVehicleDamageView;

extern struct MobyHit *damage_queue_get(void *, s32, s32);
extern f32 moby_hit_damage_us(void *, void *);
extern s32 hero_record_attacker_mp(void *, void *, s32);
extern s32 func_00132100(f32);
extern void vehicle_guber_event_new(void *, u32, s32, s32);
extern s32 hero_local_index(void *);
extern void rumble_start_id(s32, s32);
extern s32 class_sound_play_mp(s32, s32, void *, s32);
extern void vec_set_length_us(void *, void *, f32);
extern void explosion_spawn_us(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                              s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void moby_break_apart(void *, s32, void *, s32, s32, f32, f32, f32, f32, f32, s32, f32, f32, s32, s32);
extern void crate_debris_spawn_us(void *, s32, void *, s32, f32, f32, f32, f32, f32, s32, s32, s32, s32, f32, f32, f32, s32, s32);
extern u8 net_is_host_us[];
extern s32 net_host_client_index_us[];
extern s32 net_time_us[];
extern f32 D_001DAAEC_sda_00666488;
extern f32 D_001DAAF0_sda_00666488;
__asm__(".extern D_001DAAEC_sda_00666488, 4");
__asm__(".extern D_001DAAF0_sda_00666488, 4");

/* Applies damage to an actor: finds the target and the damage amount, subtracts it from the actor's
 * health at 0x308, calls `vehicle_guber_event_new` with a state (6 when health reaches 0), and ends an
 * animation phase when its timer expires. */
void vehicle_update_damage_us(MpVehicleDamageView *s) {
    struct MobyHit *t;
    f32 f;
    f32 g;
    f32 vec[4];
    VehicleDamageHero *x;
    s32 r;

    t = damage_queue_get(s->o2D0, -1, 0);
    if (t != 0 && t->attacker != 0) {
        if ((s->ratchet != 0 && hero_record_attacker_mp(s->ratchet, t->attacker, 0) == 0) ||
            (s->ratchet2 != 0 && hero_record_attacker_mp(s->ratchet2, t->attacker, 0) == 0)) {
            s->o2D0->hit = 0xFF;
            return;
        }
    }
    f = moby_hit_damage_us(s->o2D0, t);
    if (f != 0.0f) {
        if ((s->ratchet == 0 && s->ratchet2 == 0 && net_is_host_us[0] != 0) || (s->ratchet != 0 && s->ratchet->unk_1A14 != 0) ||
            (s->ratchet2 != 0 && s->ratchet2->unk_1A14 != 0)) {
            if (t->unk_29[0] >= 3 && (t->attacker == 0 || ((VehicleDamageMoby *)t->attacker)->oclass != 0x15A5)) {
                f *= 2.2f;
            }
            g = s->health - f;
            if (s->ratchet != 0) {
                hero_record_attacker_mp(s->ratchet, t->attacker, 0);
            }
            if (s->ratchet2 != 0) {
                hero_record_attacker_mp(s->ratchet2, t->attacker, 0);
            }
            vehicle_guber_event_new(s, func_00132100(g), 0xF, -1);
        }
    }
    if (s->health < 0.0f) {
        s->health = 0.0f;
    }
    if (s->health <= 0.0f) {
        vehicle_guber_event_new(s, 0xFFFFFFFF, 6, net_host_client_index_us[0]);
    }
    s->o2D0->hit = 0xFF;
    if ((s->o2D0->class_byte == 9 && net_time_us[0] >= s->destroy_time) || (s->o2D0->class_byte == 0xB && s->destroy_time <= 0)) {
        s->o2D0->collision = 0;
        s->o2D0->mode_flags |= 0x41;
        if (s->ratchet != 0) {
            r = hero_local_index(s->ratchet);
            if (r >= 0) {
                s->unk_328 = r + 1;
            }
            if (s->flags & 0x4000000) {
                s->ratchet->vt->unk_34(s->ratchet, 0x39, 1, 0, 1);
            } else {
                s->ratchet->unk_2524->unk_98 = 0;
                s->ratchet->unk_1A0A = 1;
            }
            if (s->ratchet->unk_1A14 != 0) {
                rumble_start_id(0x1C, s->ratchet->unk_2534);
            }
        }
        if (s->ratchet2 != 0) {
            r = hero_local_index(s->ratchet2);
            if (r >= 0) {
                s->unk_328 = r + 1;
            }
            if (s->flags & 0x4000000) {
                s->ratchet2->vt->unk_34(s->ratchet2, 0x39, 1, 0, 1);
            } else {
                s->ratchet2->unk_2524->unk_98 = 0;
                s->ratchet2->unk_1A0A = 1;
            }
            if (s->ratchet2->unk_1A14 != 0) {
                rumble_start_id(0x1C, s->ratchet2->unk_2534);
            }
        }
        if (s->o2D0->oclass == 0x10C2) {
            class_sound_play_mp(0, 0, s->o2D0, 0x10C2);
        }
        vec_set_length_us(vec, s->pos270, 0.0833333358f);
        if (s->o2D0->class_byte != 0xB) {
            explosion_spawn_us(s->o2D0->pos10, 1, 25, 20, 20, 20, 45, 2, 1.5f, 10.0f, D_001DAAEC_sda_00666488, D_001DAAF0_sda_00666488,
                              0, 0, 0, 0, 1, 0, 0x1010001, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            moby_break_apart(s->o2D0, 0x3FF, vec, 1, 35, -1.0f, 3.0f, 6.0f, 5.0f, 15.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0);
        } else {
            crate_debris_spawn_us(s->o2D0, 0x3FF, vec, 0xFF, 1.0f, 1.5f, 0.5f, 0.75f, 1.0f, 0xB4, 0, 0, 0x23, -1.0f, 1.0f, 1.0f, 0, 3);
        }
        s->o2D0->class_byte = 0xA;
        s->o2D0->state_time = 0;
    }
}
/* localdecomp:end func_L39_00666488 */
