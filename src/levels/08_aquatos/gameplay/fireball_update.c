#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_08.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_08.h"
#include "names/levels/shared.h"
#include "pvars/aquatos.h"
#include "structs/moby.h"
#include "structs/aquatos_records.h"
#include "structs/sound.h"


/* localdecomp:start func_L08_00310D78 */
#include "vu0.h"

extern f32 angle_add(f32, f32);
extern void mat3_from_euler_vu0(void *, void *);
extern void damage_info_fill(void *, void *, s32, f32, void *);
extern void moby_list_coll_on(void);
extern void moby_list_coll_off(void);
extern s32 coll_line(void *, void *, s32, void *, void *);
extern s32 coll_sphere_push(void *, s32, struct Moby *, f32);
extern void ball_damage_pushed(u8 *, u8 *, s32, s32, s32, s32, f32, f32, f32);
extern void moby_set_state(void *, s32, s32);
extern void vec_scale(void *, void *, f32);
extern void moby_carry_delta(struct Moby *, s32, u8 *, void *);
extern f32 rand_range(f32, f32);
extern u8 *particle_spawn_flame(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
extern f32 rand_range_signed(f32, f32);
extern s32 moby_carry_pose(struct Moby *, s32, u8 *, u8 *, u8 *, u8 *);
extern s32 moby_carry_vector(struct Moby *, s32, struct FireballVars *, struct FireballVars *);
extern void sound_stop(s32);
extern s32 moby_play_sound(s32, s32, void *);
extern void blast_pieces_spawn(void *, void *, void *, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, f32);
extern void explosion_spawn(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void moby_remove(void *);
extern void draw_callback_add(void *, void *);
extern void fireball_draw_glow(u8 *);
extern u8 *coll_hit_moby[];
extern s32 D_001DC570_sda;
__asm__(".extern D_001DC570_sda, 4");
extern u8 spark_zero_velocity[8];
extern u8 sound_slots_base[];

/* Update for a flying projectile, probably a fireball. It moves and leaves particles until it
   hits something, damages what it hit, then in state 1 explodes and is removed. */
void fireball_update(struct Moby *moby) {
    struct FireballVars *pvars = moby->pvar;
    u8 *position;
    s32 hit;
    struct Moby *other;
    u8 *hit_moby;
    s32 sound_slot;
    struct SoundSlot *sound;
    vu0_v4 angles;
    vu0_v4 next_position;
    u8 damage[0x30] __attribute__((aligned(16)));
    vu0_q trail_velocity[2] __attribute__((aligned(16)));
    vu0_v4 trail_position;

    switch (moby->state) {
    case 0:
        pvars->angle = angle_add(pvars->angle, pvars->angle2);
        qzero(&angles);
        angles.y = pvars->angle * 0.25f;
        angles.x = pvars->angle * 0.5f;
        angles.z = pvars->angle;
        mat3_from_euler_vu0(moby->matrix, &angles);
        vec_add_ba(&next_position, &moby->position, pvars);
        damage_info_fill(damage, pvars->attacker, 1, pvars->second, pvars);
        ((struct FireballDamage *)damage)->oclass = moby->oclass;
        moby_list_coll_on();
        hit = coll_line(&moby->position, &next_position, 0, moby, damage);
        if (hit != 0) {
            other = coll_hit_moby[0];
            if (other != 0 && other->oclass == 0x186D && other->state != 2 && other->state != 5) {
                other->state = 4;
            }
        }
        moby_list_coll_off();
        position = &moby->position;
        if (hit != 0 || coll_sphere_push(position, 0, moby, 0.3f) != 0) {
            hit_moby = coll_hit_moby[0];
            if (hit_moby != 0) {
                if (hit_moby != pvars->attacker) {
                    ball_damage_pushed(pvars->attacker, position, 0x10001, 0, 1, 0, 0.3f, pvars->second, 0.0f);
                    moby_set_state(moby, 1, -1);
                    return;
                }
            } else {
                ball_damage_pushed(pvars->attacker, position, 0x10001, 0, 1, 0, 0.3f, pvars->second, 0.0f);
                moby_set_state(moby, 1, -1);
                return;
            }
        }
        moby->position = next_position;
        vec_scale(trail_velocity, pvars, -0.5f);
        qzero(&trail_velocity[1]);
        if (pvars->platform != 0) {
            moby_carry_delta(moby, pvars->platform, position, &trail_position);
            vec_add_ab(trail_velocity, trail_velocity, &trail_position);
        }
        particle_spawn_flame(position, trail_velocity, 5, D_001DC570_sda, 3, 0x4F, 0,
                          rand_range(1.0f, 1.5f) * 210000.0f * pvars->unk_20,
                          rand_range(0.2f, 0.4f) * 210000.0f * pvars->unk_20, 0.0f, 0);
        trail_position = moby->position;
        trail_position.x += rand_range_signed(0.0f, 0.15f);
        trail_position.y += rand_range_signed(0.0f, 0.15f);
        trail_position.z += rand_range_signed(0.0f, 0.15f);
        particle_spawn_flame(&trail_position, trail_velocity, 5, D_001DC570_sda, 7, 0x5F, 0,
                          rand_range(1.0f, 1.5f) * 210000.0f * pvars->unk_20,
                          rand_range(0.1f, 0.3f) * 210000.0f * pvars->unk_20, 0.0f, 0);
        trail_position.x += rand_range_signed(0.0f, 0.15f);
        trail_position.y += rand_range_signed(0.0f, 0.15f);
        trail_position.z += rand_range_signed(0.0f, 0.15f);
        particle_spawn_flame(&trail_position, trail_velocity, 5, D_001DC570_sda, 0xC, 0x7F, 0,
                          rand_range(1.0f, 1.5f) * 210000.0f * pvars->unk_20,
                          rand_range(0.2f, 0.4f) * 210000.0f * pvars->unk_20, 0.0f, 0);
        if (pvars->platform != 0) {
            moby_carry_pose(moby, pvars->platform, position, &moby->rotation, position, &moby->rotation);
            moby_carry_vector(moby, pvars->platform, pvars, pvars);
        }
        break;
    case 1:
        sound_slot = pvars->sound_slot;
        if (sound_slot != -1) {
            sound = sound_slots_base + (sound_slot << 7);
            if (sound->owner == moby && sound->state != 0) {
                sound_stop(sound_slot);
            }
        }
        pvars->sound_slot = -1;
        moby_play_sound(1, 0, moby);
        blast_pieces_spawn(moby, spark_zero_velocity, &moby->position, 0.0f, 0.0f, 0, 0, 6, -1, 0, 1, -1, 0, 0x1010001, 0.0f, 0.0f, 9.0f, 1.0f, 0.0f);
        explosion_spawn(&moby->position, 0, 2, 2, 2, 2, 2, 0, 0.75f, 0.0f, 0.0f, 2.0f,
                          0, 1, 0, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF,
                          0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
        moby_remove(moby);
        return;
    }
    if (pvars->unk_20 < 1.0f) {
        pvars->unk_20 += 0.025f;
    }
    moby->scale = rand_range(0.01f, 0.0125f) * pvars->unk_20;
    draw_callback_add(fireball_draw_glow, moby);
}
/* localdecomp:end func_L08_00310D78 */
