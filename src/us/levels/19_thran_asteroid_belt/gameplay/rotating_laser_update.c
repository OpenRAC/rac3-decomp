#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_19.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "common.h"
#include "vu0.h"
#include "structs/thran_asteroid_belt_records.h"
#include "structs/sound.h"
#include "structs/globals_gameplay.h"
#include "structs/gameplay_types.h"
#include "structs/cuboid.h"


extern u8 hero_position_us[];
extern void moby_set_state(struct Moby *, s32, s32);
extern s32 moby_play_sound_us(s32, s32, void *);
extern f32 rand_range_us(f32, f32);
extern f32 angle_add_us(f32, f32);


/* localdecomp:start func_L19_003CD2B8 */
__asm__(".extern D_L19_001DEB7C, 4");
extern f32 rotating_laser_detail_falloff_us;
extern struct PlayerBolts player_bolts_us;
extern struct CollResult coll_hit_result_thran_us;
extern u8 sound_slots_base_us[];
extern u8 zero_vector_thran_us[8];
extern s32 rand_below_us(s32);
extern void rotating_laser_init_curve(struct Moby *);
extern void rotating_laser_cast_beams(struct Moby *);
extern void fx_curve_wobble_init_us(void *, void *);
extern f32 vec_distance_us(void *, void *);
extern u8 *particle_spawn_sparkle(u8 *position, s32 life, f32 size, f32 start_size, s32 colour, s32 roll_kind,
                             s32 spin, void *velocity, f32 unk, s32 delay);
extern void curve_handles_wobble(void *, void *);
extern void draw_callback_add(void *, void *);
extern void rotating_laser_draw_us(u8 *obj);
extern s32 damage_scale_for_armor(s32 a);
extern s32 coll_line_damage(void *, void *, void *, s32, s32, s32, s32, f32, f32);
extern void mat3_from_euler_vu0_us(void *, void *);

/* Update of a rotating laser emitter with up to four beams (pvars+8). It spins at the speed in
   pvars+0, recomputes where each beam ends, damages what the beams cross and lowers their curve
   detail with distance from the hero. */
void rotating_laser_update_us(struct Moby *obj) {
    RotatingLaserUpdateRotatingLaserVars *v = obj->pvar;
    RotatingLaserBeam *e;
    u8 *rot;
    struct SoundSlot *s;
    s32 i;
    s32 k;
    s32 j;
    f32 f;
    f32 y;

    switch (obj->state) {
    case 0:
        obj->in_view = 0;
        obj->mode_flags |= 1;
        if (v->unk_08 > 4)
            v->unk_08 = 4;
        else if (v->unk_08 <= 0)
            v->unk_08 = 1;
        rotating_laser_init_curve(obj);
        v->spin = (v->unk_1C << 24) | (v->unk_18 << 16) | (v->unk_14 << 8) | v->unk_10;
        if (v->spin <= 0) {
            k = 0xFF;
            k = (k << (rand_below_us(3) * 8)) | 0xDD000000;
            v->spin = k;
        }
        rotating_laser_cast_beams(obj);
        for (i = 0; i < v->unk_08; i++) {
            e = &v->e[i];
            e->pos = *(vu0_v4 *)&obj->position;
            e->unk_20 = -1;
            e->unk_24 = -1;
            e->spin = v->spin;
            e->spin2 = v->spin;
            fx_curve_wobble_init_us(e, &v->unk_300);
        }
        moby_set_state(obj, 1, -1);
        break;
    case 1:
        if (v->sound == -1 || (s = sound_slots_base_us + (v->sound << 7), s->owner != obj) || s->state == 0)
            v->sound = moby_play_sound_us(0, 4, obj);
        k = 12;
        k -= (s32)(vec_distance_us(&obj->position, hero_position_us) * rotating_laser_detail_falloff_us);
        if (k > 12)
            k = 12;
        else if (k < 4)
            k = 4;
        v->unk_300 = k;
        rotating_laser_cast_beams(obj);
        f = rand_range_us(1.0f, 2.0f);
        particle_spawn_sparkle(&obj->position, 2, f, f, v->spin, 0, 0, zero_vector_thran_us, 0.0f, 0);
        for (j = 0; j < v->unk_08; j++) {
            curve_handles_wobble(&v->e[j], &v->unk_300);
            draw_callback_add(rotating_laser_draw_us, obj);
            if (coll_line_damage(obj, &obj->position, &v->e[j].unk_10, 0x410001, 0, 1, 0,
                                  (f32)damage_scale_for_armor(player_bolts_us.max_health / 5 + 1), 1.0f) != 0
                && coll_hit_result_thran_us.moby != 0 && v->unk_24 <= 0) {
                moby_play_sound_us(1, 0, obj);
                v->unk_24 = 0x14;
            }
        }
        rot = &obj->rotation;
        y = obj->rotation.y;
        obj->rotation.y = angle_add_us(y, v->unk_00 * 0.0166666675f);
        mat3_from_euler_vu0_us(obj->matrix, rot);
        break;
    }
}
/* localdecomp:end func_L19_003CD2B8 */
