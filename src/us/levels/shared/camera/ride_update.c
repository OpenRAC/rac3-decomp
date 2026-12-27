#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "structs/sound.h"
#include "structs/globals_gameplay.h"
#include "structs/camera_types.h"
#include "structs/cuboid.h"
/* localdecomp:start func_L01_003CE1F8 */
#include "vu0.h"


typedef struct {
    s32 level_cuboids_index;                  /* 0x00 */
    u8 pad4[0x24 - 0x4];
    s32 flag;                 /* 0x24 */
    s32 origin_moby;                 /* 0x28 */
    s32 unk_2C;                 /* 0x2C */
    u8 pad30[0x38 - 0x30];
    s32 unk_38;                 /* 0x38 */
    u8 pad3C[0x40 - 0x3C];
    s32 linked_moby;                 /* 0x40 */
    s32 unk_44;                 /* 0x44 */
    u8 pad48[0x4C - 0x48];
    s32 sound;               /* 0x4C */
    u8 pad50[0x54 - 0x50];
    f32 unk_54;                 /* 0x54 */
    u8 pad58[0x60 - 0x58];
    s32 unk_60;                 /* 0x60 */
    s32 unk_64;                 /* 0x64 */
    s32 level_cuboids_index2;                 /* 0x68 */
    s32 cuboid_index;                 /* 0x6C */
    u8 pad70[0xB0 - 0x70];
    u8 unk_B0;                  /* 0xB0 */
    u8 camera_was_reset;                  /* 0xB1 */
    u8 padB2[0xB4 - 0xB2];
    s32 timer;                 /* 0xB4 */
    s32 timer_reload;                 /* 0xB8 */
    u8 padBC[0x130 - 0xBC];
    f32 axis_origin;                /* 0x130 */
    f32 unk_134;                /* 0x134 */
    u8 pad138[0x140 - 0x138];
    vu0_v4 unk_140;             /* 0x140 */
    vu0_v4 unk_150;             /* 0x150 */
} RideVars;


extern RideHeroView hero_us;
extern u8 sound_slots_base_us[];
extern Cuboid *level_cuboids_l01_us;
extern struct Moby *moby_array_base_veldin_us;
extern s32 D_L01_001DFBC0_003CE1F8;
extern f32 ride_camera_slow_speed_us, ride_start_distance_us, ride_exit_distance_us, ride_exit_distance_alt_us;
__asm__(".extern D_L01_001DF2E8, 4");
__asm__(".extern D_L01_001DF2FC, 4");
__asm__(".extern D_L01_001DF300, 4");
__asm__(".extern D_L01_001DF304, 4");

#define HERO D_001A4BE0
#define CHAN(h) ((struct SoundSlot *)(sound_slots_base_us + (h) * 0x80))

/* Update of a Veldin-style interactive object: a 12-state machine (0 init, 1 wait for its trigger,
 * 2 arm and check the hero's zone, 3-9 activation and cool-down phases, 10 a looping sound while the
 * hero rides it, 11 wait for the linked spot, 12 shut down). Each state ends by setting the next one
 * (`moby_set_state`). */
void ride_update_us(struct Moby *self) {
    extern s32 ride_init();
    extern s32 ride_group_activate();
    extern void ride_group_launch();
    extern void ride_group_place_on_slots();
    extern void ride_camera_reset();
    extern void ride_camera_steer();
    extern void ride_camera_update_us();
    extern void ride_hero_and_group_update_us();
    extern void ride_update_progress();
    extern void ride_particles_tick();
    extern void ride_particles_emit_us();
    extern void ride_particles_prefill_us();
    extern void ride_held_moby_place();
    extern void ride_held_moby_layer_remove();
    extern void ride_block_look_us();
    extern void ride_attacks_update();
    extern s32 timer_tick_us(void *);
    extern void vec_scale_us(void *, void *, f32);
    extern f32 vec3_dot_us(void *, void *);
    extern void moby_remove_us(void *);
    extern s32 point_in_cuboid_us(void *, s32, s32);
    extern void sound_stop_us(s32);
    extern void progress_flag_set(s32);
    extern void moby_set_state(void *, s32, s32);
    extern void message_slot_show(s32, s32, s32, s32, s32, s32, s32);
    extern s32 moby_state_entered(void *);
    extern s32 class_sound_play(s32, s32, void *, s32);
    extern void hero_teleport(void *, void *, s32, s32);
    extern s32 func_L01_004FC518_003CE1F8(s32, s32);
    extern void hero_move_to(void *, s32, f32);
    RideVars *obj = self->pvar;
    vu0_v4 v;
    vu0_v4 *m;
    Cuboid *ent;
    s32 t;
    s32 state;
    s32 h1, h2, h3;
    s32 idx;
    f32 d;

    if (self->state == 0) {
        ride_init(self, obj);
        return;
    }
    switch (self->state) {
    case 1:
        if ((obj->unk_2C == -1 && obj->linked_moby == -1) || ride_group_activate(self, obj)) {
            moby_set_state(self, 2, -1);
        }
        break;
    case 2:
        t = HERO.state;
        if (t == 0x74 || t == 0x31 || t == 0x65) {
            break;
        }
        if (obj->timer == D_L01_001DFBC0_003CE1F8 - 1) {
        if (obj->cuboid_index != -1 && point_in_cuboid_us(&HERO.pos, obj->cuboid_index, 0)) {
            ent = &level_cuboids_l01_us[obj->level_cuboids_index2];
            if (obj->unk_60) {
                ride_held_moby_place(self, obj);
                hero_teleport(&ent->position, &ent->angles, 0x74, 1);
                ride_update_progress(self, obj);
                ride_group_place_on_slots(self, obj);
                ride_particles_prefill_us(self, obj);
                ride_camera_reset(self, obj);
                ride_camera_steer(self, obj);
                moby_set_state(self, 6, -1);
                break;
            }
            if (obj->unk_64 != -1) {
                ride_held_moby_place(self, obj);
            }
            hero_teleport(&ent->position, &ent->angles, 0xB0, 1);
            ride_update_progress(self, obj);
            ride_group_place_on_slots(self, obj);
            ride_camera_reset(self, obj);
            self->update_dist = 0xFF;
            obj->unk_38 = 0;
            obj->unk_150 = obj->unk_140;
            obj->unk_134 = obj->unk_54;
            obj->unk_44 = 0;
            moby_set_state(self, 9, -1);
            break;
        }
        if (point_in_cuboid_us(&HERO.pos, obj->level_cuboids_index, 0)) {
            ride_update_progress(self, obj);
            ride_group_place_on_slots(self, obj);
            ride_particles_emit_us(self, obj);
            ride_camera_reset(self, obj);
            moby_set_state(self, 3, -1);
        }
        } else {
            if ((obj->cuboid_index != -1 && point_in_cuboid_us(&HERO.pos, obj->cuboid_index, 0)) || point_in_cuboid_us(&HERO.pos, obj->level_cuboids_index, 0)) {
                ride_block_look_us(self);
            }
            obj->timer = D_L01_001DFBC0_003CE1F8;
            obj->camera_was_reset = 0;
        }
        break;
    case 3:
        t = moby_state_entered(self);
        m = self->matrix;
        if (t) {
            if (obj->origin_moby != -1) {
                obj->axis_origin = vec3_dot_us(&moby_array_base_veldin_us[obj->origin_moby].position, m);
            } else {
                obj->axis_origin = vec3_dot_us(&self->position, m);
            }
        }
        ride_update_progress(self, obj);
        ride_camera_steer(self, obj);
        ride_group_place_on_slots(self, obj);
        ride_particles_tick(self, obj);
        d = vec3_dot_us(&HERO.pos, m) - obj->axis_origin;
        if (ride_start_distance_us < d) {
            vec_scale_us(&v, m, 20.0f);
            vec_add_ab(&v, &v, &level_cuboids_l01_us[obj->level_cuboids_index].position);
            hero_move_to(&v, 0, self->rotation.z);
            ride_group_launch(self, obj);
            moby_set_state(self, 4, -1);
        }
        break;
    case 4:
        ride_update_progress(self, obj);
        ride_camera_steer(self, obj);
        ride_particles_tick(self, obj);
        d = vec3_dot_us(&HERO.pos, self->matrix) - obj->axis_origin;
        if (ride_exit_distance_us < d || (obj->unk_60 && ride_exit_distance_alt_us < d)) {
            func_L01_004FC518_003CE1F8(0x69, 1);
            moby_set_state(self, 5, -1);
        }
        break;
    case 5:
        ride_update_progress(self, obj);
        ride_camera_steer(self, obj);
        ride_particles_tick(self, obj);
        if (HERO.pos.z < level_cuboids_l01_us[obj->level_cuboids_index].position.z && 3.0f < HERO.ground_clearance) {
            func_L01_004FC518_003CE1F8(0xB0, 1);
            self->update_dist = 0xFF;
            moby_set_state(self, 10, -1);
            obj->unk_150 = obj->unk_140;
            obj->unk_134 = obj->unk_54;
            obj->unk_38 = 0;
            obj->unk_44 = 0;
        }
        break;
    case 6:
        if (moby_state_entered(self)) {
            if (obj->origin_moby != -1) {
                obj->axis_origin = vec3_dot_us(&moby_array_base_veldin_us[obj->origin_moby].position, self->matrix);
            } else {
                obj->axis_origin = vec3_dot_us(&self->position, self->matrix);
            }
            obj->timer = 0x50;
        }
        ride_update_progress(self, obj);
        ride_camera_steer(self, obj);
        ride_group_place_on_slots(self, obj);
        ride_particles_tick(self, obj);
        if (timer_tick_us(&obj->timer)) {
            vec_scale_us(&v, self->matrix, 20.0f);
            vec_add_ab(&v, &v, &level_cuboids_l01_us[obj->level_cuboids_index].position);
            hero_move_to(&v, 0, self->rotation.z);
            moby_set_state(self, 7, -1);
        }
        break;
    case 7:
        ride_update_progress(self, obj);
        ride_camera_steer(self, obj);
        ride_group_place_on_slots(self, obj);
        ride_particles_tick(self, obj);
        d = vec3_dot_us(&HERO.pos, self->matrix) - obj->axis_origin;
        if (ride_exit_distance_us < d || (obj->unk_60 && ride_exit_distance_alt_us < d)) {
            func_L01_004FC518_003CE1F8(0x69, 1);
            moby_set_state(self, 8, -1);
        }
        break;
    case 8:
        ride_update_progress(self, obj);
        ride_camera_steer(self, obj);
        ride_group_place_on_slots(self, obj);
        ride_particles_tick(self, obj);
        if (HERO.pos.z < level_cuboids_l01_us[obj->level_cuboids_index].position.z && 3.0f < HERO.ground_clearance) {
            ride_held_moby_layer_remove(self, obj);
            func_L01_004FC518_003CE1F8(0xB0, 1);
            self->update_dist = 0xFF;
            moby_set_state(self, 9, -1);
            obj->unk_150 = obj->unk_140;
            obj->unk_134 = obj->unk_54;
            obj->unk_38 = 0;
            obj->unk_44 = 0;
        }
        break;
    case 9:
        ride_update_progress(self, obj);
        if (moby_state_entered(self)) {
            obj->timer = obj->timer_reload;
            ride_particles_emit_us(self, obj);
        }
        ride_group_place_on_slots(self, obj);
        ride_particles_tick(self, obj);
        ride_hero_and_group_update_us(self, obj);
        ride_camera_update_us(self, obj, 1);
        if (timer_tick_us(&obj->timer)) {
            ride_group_launch(self, obj);
            moby_set_state(self, 10, -1);
        }
        break;
    case 10:
        message_slot_show(0, 5, 0, 1, 0, 0, 0);
        ride_update_progress(self, obj);
        state = HERO.state;
        if (state != 0xB0 && state != 0x16 && state != 0x39) {
            if (obj->flag != -1 && HERO.health > 0) {
                progress_flag_set(obj->flag);
            }
            ride_camera_update_us(self, obj, 0);
            h1 = obj->sound;
            if (h1 != -1 && CHAN(h1)->owner == self && CHAN(h1)->state) {
                sound_stop_us(h1);
            }
            obj->sound = -1;
            moby_set_state(self, 12, -1);
            break;
        }
        ride_hero_and_group_update_us(self, obj);
        if (ride_camera_slow_speed_us < HERO.ground_clearance ||
            (HERO.ground_moby != 0 && (u32)(HERO.ground_moby->oClass - 0x191F) < 2)) {
            ride_camera_update_us(self, obj, 1);
            h2 = obj->sound;
            if (h2 == -1 || CHAN(h2)->owner != self || !CHAN(h2)->state) {
                obj->sound = class_sound_play(2, 4, self, 0x1D84);
            }
        } else {
            ride_camera_update_us(self, obj, 0);
            h3 = obj->sound;
            if (h3 != -1 && CHAN(h3)->owner == self && CHAN(h3)->state) {
                sound_stop_us(h3);
            }
            obj->sound = -1;
        }
        ride_attacks_update(self, obj);
        ride_particles_tick(self, obj);
        break;
    case 11:
        idx = obj->linked_moby;
        if (idx != -1) {
            if (((struct Moby *)((u8 *)moby_array_base_veldin_us + (idx << 8)))->mode_flags & 2) {
                moby_set_state(self, 1, -1);
            }
        } else {
            moby_set_state(self, 1, -1);
        }
        break;
    case 12:
        if (HERO.ground_frames != 0 && HERO.air_frames == 0) {
            if (obj->unk_B0 != 0 || obj->linked_moby != -1) {
                moby_set_state(self, 11, -1);
            } else {
                moby_remove_us(self);
            }
        } else {
            message_slot_show(0, 5, 0, 1, 0, 0, 0);
        }
        break;
    }
}
/* localdecomp:end func_L01_003CE1F8 */
