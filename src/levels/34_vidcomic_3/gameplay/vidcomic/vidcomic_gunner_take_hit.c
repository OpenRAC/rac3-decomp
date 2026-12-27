#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_34.h"
#include "names/levels/shared.h"
#include "pvars/vidcomic_3.h"
#include "structs/moby.h"
#include "structs/vidcomic_3_records.h"

/* declared by functions of L34_0034F718.c, which this file was cut from */
extern s32 timer_tick(void *);

/* localdecomp:start func_L34_00350360 */
#include "vu0.h"

extern f32 vidcomic_gunner_target_range;
extern f32 vidcomic_gunner_target_height;
__asm__(".extern D_001DD718, 4");
__asm__(".extern D_001DD71C, 4");
extern u8 *hero_moby[];
extern f32 hero_position[];
extern void enemy_select_aim_target(struct Moby *, s32, s32, s32, f32, f32);
extern s32 damage_queue_get(void *, s32, s32);
extern void moby_colour_pulse_update(void *, void *);
extern void class_sounds_stop(s32, void *);
extern s32 moby_play_sound(s32, s32, void *);
extern void vec_set_length(void *, void *, f32);
extern void explosion_spawn(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 moby_debris_throw(s32, s32, u8 *, s32, s32, f32, f32, f32, f32, s32, f32, f32, s32, s32, f32);
extern void moby_hit_flash_start_front(void *, void *);
extern void moby_start_hit_reaction(void *, void *, void *, s32, s32);
extern void set_vector_length_xy(void *, void *, f32);
extern void moby_set_state(struct Moby *, s32, s32);

/* Hit handling of the armed enemy: picks its aim target, then applies any damage taken. When
   health (pvars+0x50) runs out it explodes and throws debris (state 0x42), otherwise it flashes
   and is knocked back (state 8). */
void vidcomic_gunner_take_hit(struct Moby *moby) {
    struct VidcomicGunnerVars *pvars;
    struct VidcomicGunnerTakeRecord *hit;
    struct Moby *attacker;
    f32 health;
    vu0_v4 tmp_vec;
    vu0_v4 offset;
    vu0_v4 debris_vec;
    vu0_v4 *position;
    vu0_v4 *debris_velocity;
    vu0_v4 *push;
    u8 *flash;

    enemy_select_aim_target(moby, -1, 0, 0, vidcomic_gunner_target_range, vidcomic_gunner_target_height);
    pvars = moby->pvar;
    hit = (struct VidcomicGunnerTakeRecord *)damage_queue_get(moby, 0x10000, 0);
    timer_tick(&pvars->timer);
    flash = &pvars->unk_C4[188];
    moby_colour_pulse_update(moby, flash);
    if (hit == 0) {
        return;
    }
    if (0.0f < hit->unk_2C) {
        attacker = hit->attacker;
        if (pvars->timer != 0) {
            if (attacker == 0 || (u8 *)attacker == hero_moby[0]) {
                goto end;
            }
        }
        if (attacker != 0) {
            if (attacker->oclass == 0x15AD || attacker->oclass == 0x13A1) {
                goto end;
            }
        }
        if (moby->state == 0x42) {
            goto end;
        }
        pvars->timer = 12;
        class_sounds_stop(0, moby);
        class_sounds_stop(4, moby);
        class_sounds_stop(5, moby);
        health = pvars->health - hit->unk_2C;
        pvars->health = health;
        if (health <= 0.0f) {
            moby_play_sound(3, 0, moby);
            position = &tmp_vec;
            *position = moby->position;
            tmp_vec.z += 1.0f;
            vec_set_length(&offset, moby->matrix, -0.75f);
            vec_add_ab(position, position, &offset);
            explosion_spawn(position, 1, 25, 20, 20, 20, 45, 2, 0.57f, 0.0f, 0.0f, 2.0f,
                1, 1, 1, 0, 1, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            debris_velocity = &debris_vec;
            vec_set_length(debris_velocity, &hit->unk_10, 0.0800000057f);
            moby_debris_throw((s32)moby, 0xFF, (u8 *)debris_velocity, 3, 3, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 1.0f);
            moby_play_sound(1, 0, moby);
            moby_set_state(moby, 0x42, -1);
        } else {
            moby_play_sound(2, 0, moby);
            pvars->unk_187 = 0xFF;
            moby_hit_flash_start_front(moby, flash);
            moby_set_state(moby, 8, -1);
            push = &tmp_vec;
            qzero(push);
            push->x = moby->position.x - hero_position[0];
            vec_set_length(push, push, 0.140000015f);
            moby_start_hit_reaction(moby, &pvars->reaction, push, 2, -1);
            tmp_vec.y = 0.0f;
            set_vector_length_xy(push, push, 0.380000025f);
            pvars->reaction.velocity.x = push->x;
            pvars->reaction.velocity.y = 0.0f;
            pvars->reaction.velocity.z = 0.0400000028f;
        }
    }
end:
    moby->hit = 0xFF;
}
/* localdecomp:end func_L34_00350360 */
