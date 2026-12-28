#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_11.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/collision/cuboid_field_update.h"
#include "pvars/shared_collision.h"
#include "structs/shared_collision_records.h"
#include "structs/moby.h"
#include "structs/sound.h"
#include "structs/cuboid.h"


/* localdecomp:start func_L11_003B4870 */
#include "vu0.h"

typedef struct CuboidFieldVarsLocal {
    s32 cuboid_index;
    f32 alpha;
    s32 charge_frames;
    s32 triggered;
    f32 angle;
    s32 sound_slot;
    s32 charge_time;
    u8 rgb[4];
    s32 pad20;
    s32 off_group;
    s32 on_group;
} CuboidFieldVars;


extern u8 camera_state[];
extern u8 *cuboids;
__asm__(".extern D_L11_001DEF00, 16");
extern u8 hero_position[];
extern u8 sound_slots_base[];
extern void cuboid_field_init(void *);
extern f32 vec_distance_squared(void *, void *);
extern s32 moby_state_entered(void *);
extern void sound_stop(s32);
extern s32 moby_is_triggered(void *);
extern void moby_set_state(void *, s32, s32);
extern s32 point_in_shape_group(void *, s32);
extern s32 moby_play_sound(s32, s32, void *);
extern void cuboid_random_edge_point(vu0_v4 *, s32);
extern f32 rand_range(f32, f32);
extern void vec_scale(void *, void *, f32);
extern s32 rand_int(s32, s32);
extern u8 *particle_spawn_sparkle(void *, s32, f32, f32, s32, s32, s32, void *, f32, s32);
extern void draw_callback3_add(void *, void *);
extern void force_field_draw(void *);

/* Update of an effect volume tied to a cuboid that cycles between charging (state 3), active
   (state 2) and off (state 1), driven by its own timer, its trigger flag and two optional shape
   groups the hero can enter. It spawns sparkle particles that fade with the hero's distance and
   facing, and plays the matching sounds. */
void cuboid_field_update(struct Moby *moby) {
    struct CuboidFieldVars *pvars = moby->pvar;
    s32 charge_colour;
    s32 active_colour;
    f32 intensity;
    s32 particle_count;
    vu0_v4 pos;
    vu0_v4 tgt;
    vu0_v4 vel;
    vu0_v4 r;

    active_colour = 0x80000000 | (pvars->rgb_1E << 16) | (pvars->rgb_1D << 8) | pvars->rgb_1C;
    charge_colour = 0x60000000 | ((pvars->rgb_1E + 32) << 16) | ((pvars->rgb_1D + 32) << 8) | (pvars->rgb_1C + 32);
    if (moby->state == 0) {
        cuboid_field_init(moby);
    }
    if (moby->behavior == 0) {
        return;
    }
    intensity = 0.0f;
    if (moby->state != 1) {
        f32 dist;
        vec_sub_ab(&pos, &moby->position, camera_state + 0x140);
        dist = vec_distance_squared(&moby->position, hero_position);
        if (dist < 2304.0f) {
            struct CameraStateRecord *ratchet = camera_state;
            if (ratchet->unk_160 * pos.x + ratchet->unk_164 * pos.y > 0.0f) {
                intensity = 1.0f - (dist - 576.0f) / 1728.0f;
                /* MAX(MIN(fade, 1), 0), expanded */
                intensity = ((intensity > 1.0f ? 1.0f : intensity) < 0.0f) ? 0.0f : (intensity > 1.0f ? 1.0f : intensity);
            }
        }
    }
    switch (moby->state) {
    case 1:
        if (moby_state_entered(moby) != 0) {
            s32 h = pvars->sound_slot;
            if (h >= 0 && ((struct SoundSlot *)(sound_slots_base + h * 128))->owner == moby) {
                sound_stop(h);
            }
            pvars->sound_slot = -1;
        }
        if (pvars->charge_time == -1) {
            return;
        }
        pvars->alpha = (pvars->alpha - 0.1f < 0.0f) ? 0.0f : pvars->alpha - 0.1f; /* MAX(alpha - 0.1, 0) */
        pvars->charge_frames = 0;
        if (pvars->triggered == 0 || moby_is_triggered(moby) == 0) {
            moby_set_state(moby, 3, -1);
        }
        if (pvars->off_group != -1 && point_in_shape_group(hero_position, pvars->off_group) != 0) {
            pvars->triggered = 0;
            moby_set_state(moby, 3, -1);
        }
        break;
    case 2:
        moby_state_entered(moby);
        {
            s32 h = pvars->sound_slot;
            if (h == -1 || ((struct SoundSlot *)(sound_slots_base + h * 128))->owner != moby) {
                pvars->sound_slot = moby_play_sound(1, 4, moby);
            }
        }
        pvars->alpha = (pvars->alpha + 0.05f > 1.0f) ? 1.0f : pvars->alpha + 0.05f; /* MIN(alpha + 0.05, 1) */
        pvars->charge_frames = pvars->charge_time;
        if (pvars->triggered > 0 || moby_is_triggered(moby) > 0) {
            moby_set_state(moby, 1, -1);
        }
        if (pvars->on_group != -1 && point_in_shape_group(hero_position, pvars->on_group) != 0) {
            pvars->triggered = 1;
            moby_set_state(moby, 1, -1);
        }
        particle_count = (s32)(intensity * 10.0f);
        {
            s32 i;
            for (i = 0; i < particle_count; i++) {
                f32 s;
                cuboid_random_edge_point(&pos, pvars->cuboid_index);
                *(vu0_q *)&tgt = *(vu0_q *)&((Cuboid *)cuboids)[pvars->cuboid_index].position;
                vec_sub_ab(&r, &tgt, &pos);
                vel = r;
                s = rand_range(0.0f, 0.2f);
                vec_scale(&vel, &vel, s * rand_range(0.0f, 0.1f));
                s = rand_range(0.5f, 1.0f);
                particle_spawn_sparkle(&pos, 0x28, 0.1f, s, active_colour, 0, rand_int(-10, 10), &vel, 0.0f, 0);
            }
        }
        break;
    case 3:
        if (moby_state_entered(moby) != 0) {
            s32 h = pvars->sound_slot;
            if (h >= 0) {
                if (h != -1) {
                    struct SoundSlot *e = (struct SoundSlot *)(sound_slots_base + h * 128);
                    if (e->owner == moby && e->state != 0) {
                        sound_stop(h);
                    }
                }
                pvars->sound_slot = -1;
            }
            pvars->sound_slot = moby_play_sound(0, 0, moby);
        }
        pvars->alpha = 0.0f;
        pvars->charge_frames++;
        if (pvars->charge_frames >= pvars->charge_time) {
            pvars->sound_slot = -1;
            moby_set_state(moby, 2, -1);
        }
        if (pvars->triggered > 0 || moby_is_triggered(moby) > 0) {
            s32 h = pvars->sound_slot;
            if (h >= 0) {
                if (h != -1) {
                    struct SoundSlot *e = (struct SoundSlot *)(sound_slots_base + h * 128);
                    if (e->owner == moby && e->state != 0) {
                        sound_stop(h);
                    }
                }
                pvars->sound_slot = -1;
            }
            moby_set_state(moby, 1, -1);
        }
        particle_count = (s32)(intensity * ((f32)(pvars->charge_frames * 10) * 0.5f / (pvars->charge_time != 0 ? (f32)pvars->charge_time : 3.0f)));
        {
            s32 i;
            for (i = 0; i < particle_count; i++) {
                s32 life;
                f32 s;
                cuboid_random_edge_point(&pos, pvars->cuboid_index);
                qzero(&tgt);
                life = rand_int(20, 30);
                s = rand_range(0.3f, 0.8f);
                particle_spawn_sparkle(&pos, life, 0.08f, s, charge_colour, 0, rand_int(-6, 6), &tgt, 0.0f, 0);
            }
        }
        break;
    }
    pvars->angle += DEG_TO_RAD(3.0f);
    if (pvars->angle >= DEG_TO_RAD(180.0f)) {
        pvars->angle -= DEG_TO_RAD(360.0f);
    }
    if (pvars->alpha > 0.0f) {
        draw_callback3_add(force_field_draw, moby);
        moby->collision = moby->pclass->collision;
    } else {
        moby->collision = 0;
    }
}
/* localdecomp:end func_L11_003B4870 */
