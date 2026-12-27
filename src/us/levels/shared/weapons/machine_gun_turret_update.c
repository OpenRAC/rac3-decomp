#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_12.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "structs/sound.h"
#include "structs/weapons_types.h"


/* localdecomp:start func_L12_003D5E08 */
#include "vu0.h"


extern u8 sound_slots_base_us[];
extern u8 D_L12_001D6700_003D5E08[] __attribute__((section(".sdata")));
extern f32 machine_gun_turret_max_spin_us;
extern f32 machine_gun_turret_spin_up_step_us;
extern f32 machine_gun_turret_spin_down_step_us;
extern s32 D_L12_001DF0D4_003D5E08;
extern s32 D_L12_001DF0D8_003D5E08;
extern s32 D_L12_001DF0DC_003D5E08;
extern s32 D_L12_001DF0E0_003D5E08;
extern s32 D_L12_001DF0E4_003D5E08;
extern s32 machine_gun_turret_smoke_size_us;
extern s32 machine_gun_turret_smoke_growth_us;
extern f32 machine_gun_turret_smoke_speed_us;
extern s32 machine_gun_turret_smoke_count_us;
extern s32 machine_gun_turret_smoke_additive_us;
extern f32 machine_gun_turret_smoke_spread_min_us;
extern f32 machine_gun_turret_smoke_spread_max_us;
extern f32 machine_gun_turret_smoke_rise_min_us;
extern f32 machine_gun_turret_smoke_rise_max_us;
extern f32 machine_gun_turret_bolt_speed_us;
extern f32 machine_gun_turret_bolt_max_step_us;
extern f32 machine_gun_turret_flash_scale_us;
extern f32 machine_gun_turret_muzzle_damage_radius_us;
extern s32 level_frame_counter_rilgar_us;
__asm__(".extern D_L12_001DF058, 4");
__asm__(".extern D_L12_001DF05C, 4");
__asm__(".extern D_L12_001DF060, 4");
__asm__(".extern D_L12_001DF0D4_003D5E08, 4");
__asm__(".extern D_L12_001DF0D8_003D5E08, 4");
__asm__(".extern D_L12_001DF0DC_003D5E08, 4");
__asm__(".extern D_L12_001DF0E0_003D5E08, 4");
__asm__(".extern D_L12_001DF0E4_003D5E08, 4");
__asm__(".extern D_L12_001DF0E8, 4");
__asm__(".extern D_L12_001DF0EC, 4");
__asm__(".extern D_L12_001DF0F0, 4");
__asm__(".extern D_L12_001DF0F4, 4");
__asm__(".extern D_L12_001DF0F8, 4");
__asm__(".extern D_L12_001DF0FC, 4");
__asm__(".extern D_L12_001DF100, 4");
__asm__(".extern D_L12_001DF104, 4");
__asm__(".extern D_L12_001DF108, 4");
__asm__(".extern D_L12_001DF10C, 4");
__asm__(".extern D_L12_001DF110, 4");
__asm__(".extern D_L12_001DF114, 4");
__asm__(".extern D_L12_001DF118, 4");

extern s32 turret_l12_init(void *, void *);
extern void turret_remove(void *, s32);
extern void turret_find_target(void *, void *, s32);
extern void machine_gun_turret_aim(void *);
extern void turret_muzzle_flash_draw(void *);
extern s32 moby_state_entered(void *);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern void sound_stop_us(s32);
extern s32 moby_play_sound_us(s32, s32, void *);
extern void moby_set_state(void *, s32, s32);
extern f32 angle_add_us(f32, f32);
extern void joint_layer_drive(void *, void *, s32, f32, f32);
extern void draw_callback_add(void *, void *);
extern void moby_point_position_us(void *, s32, void *);
extern f32 rand_range_us(f32, f32);
extern void vec_set_length_us(void *, void *, f32);
extern u8 *particle_spawn_smoke_puff(void *, void *, s32, s32, s32, s32, s32, s32);
extern void moby_joint_matrix_us(void *, s32, void *);
extern void laser_bolt_spawn_us(void *, void *, void *, s32, void *, s32, u32, f32, f32);
extern void particle_spawn_sparkle(void *, f32, s32, f32, s32, s32, s32, void *, f32, s32);
extern void particle_spawn_burst(void *, s32, f32, f32, s32, s32, s32, void *, s32, s32, s32, s32);
extern f32 vec_distance_squared(void *, void *);
extern void ball_damage_pushed(u8 *, u8 *, s32, s32, s32, s32, f32, f32, f32);
extern void moby_set_triggered(void *, s32);

/* Update of what is probably a gun turret. It tracks a target, spins up, then fires from joint 3
   every ninth frame with a muzzle flash and particles, and spins down once the target is lost. */
void machine_gun_turret_update_us(struct Moby *o) {
    MachineGunTurretUpdateVars *v = o->pvar;
    struct SoundSlot *e;
    s32 h;
    f32 f;
    s32 i;
    vu0_v4 pos;
    vu0_v4 dir;
    vu0_v4 rnd;
    TurretJointMatrix m;
    vu0_v4 end;
    vu0_v4 start;
    vu0_v4 at;

    if (o->state == 0 && turret_l12_init(o, v) == 0) {
        return;
    }
    if (turret_take_hits(o, v) == 0) {
        turret_remove(o, 1);
        return;
    }
    switch (o->state) {
    case 1:
        if (moby_state_entered(o)) {
            moby_anim_blend_us(o, 1, 0, 15);
        }
        h = v->unk_17C;
        if (h != -1) {
            e = (struct SoundSlot *)(sound_slots_base_us + h * 0x80);
            if (e->owner == o && e->state != 0) {
                sound_stop_us(h);
            }
        }
        v->unk_17C = -1;
        turret_find_target(o, v, 0);
        machine_gun_turret_aim(o);
        if (v->target_info.kind != 0) {
            moby_set_state(o, 2, -1);
        }
        break;
    case 2:
        if (moby_state_entered(o)) {
            moby_anim_blend_us(o, 2, 0, 5);
        }
        turret_find_target(o, v, 1);
        if (o->anim_flags & 2) {
            moby_anim_blend_us(o, 3, 0, 5);
            moby_set_state(o, 3, -1);
        }
        break;
    case 3:
        if (moby_state_entered(o)) {
            if (v->unk_17C == -1 || ((struct SoundSlot *)(sound_slots_base_us + v->unk_17C * 0x80))->owner != o
                || ((struct SoundSlot *)(sound_slots_base_us + v->unk_17C * 0x80))->state == 0) {
                v->unk_17C = moby_play_sound_us(0, 4, o);
            }
        }
        if (o->cur_seq != 3) {
            moby_anim_blend_us(o, 3, 0, 10);
        }
        turret_find_target(o, v, 1);
        machine_gun_turret_aim(o);
        v->angle += machine_gun_turret_spin_up_step_us;
        if (machine_gun_turret_max_spin_us <= v->angle) {
            v->angle = machine_gun_turret_max_spin_us;
            moby_set_state(o, 5, -1);
        }
        v->unk_284 = v->angle2 = angle_add_us(v->angle2, v->angle);
        joint_layer_drive(o, v->layer, 2, 0.0299999993f, 0.300000012f);
        if (v->target_info.kind == 0) {
            moby_set_state(o, 4, -1);
        }
        break;
    case 4:
        if (moby_state_entered(o)) {
            moby_anim_blend_us(o, 1, 0, 15);
        }
        turret_find_target(o, v, 1);
        machine_gun_turret_aim(o);
        v->angle -= machine_gun_turret_spin_down_step_us;
        if (v->angle <= 0.0f) {
            v->angle = 0.0f;
            moby_set_state(o, 1, -1);
        }
        v->unk_284 = v->angle2 = angle_add_us(v->angle2, v->angle);
        joint_layer_drive(o, v->layer, 2, 0.0299999993f, 0.300000012f);
        h = v->unk_17C;
        if (h != -1) {
            e = (struct SoundSlot *)(sound_slots_base_us + h * 0x80);
            if (e->owner == o && e->state != 0) {
                sound_stop_us(h);
            }
        }
        v->unk_17C = -1;
        if (v->target_info.kind != 0) {
            moby_set_state(o, 3, -1);
        }
        break;
    case 5:
        o->state_time++;
        if (o->cur_seq != 3) {
            moby_anim_blend_us(o, 3, 0, 10);
        }
        turret_find_target(o, v, 1);
        machine_gun_turret_aim(o);
        v->unk_284 = v->angle2 = angle_add_us(v->angle2, v->angle);
        joint_layer_drive(o, v->layer, 2, 0.0299999993f, 0.300000012f);
        if (v->unk_198 != 0) {
            draw_callback_add(turret_muzzle_flash_draw, o);
        }
        if (v->target_info.kind == 0) {
            moby_set_state(o, 4, -1);
        } else {
            moby_point_position_us(o, 3, &pos);
            for (i = 0; i < machine_gun_turret_smoke_count_us; i++) {
                *(vu0_q *)&rnd = 0;
                rnd.x = rand_range_us(machine_gun_turret_smoke_spread_min_us, machine_gun_turret_smoke_spread_max_us);
                rnd.y = rand_range_us(machine_gun_turret_smoke_spread_min_us, machine_gun_turret_smoke_spread_max_us);
                rnd.z = rand_range_us(machine_gun_turret_smoke_rise_min_us, machine_gun_turret_smoke_rise_max_us);
                dir = rnd;
                vec_set_length_us(&dir, &dir, machine_gun_turret_smoke_speed_us * 0.0166666675f);
                particle_spawn_smoke_puff(&pos, &dir,
                                  (D_L12_001DF0E0_003D5E08 << 24) | (D_L12_001DF0DC_003D5E08 << 16) | (D_L12_001DF0D8_003D5E08 << 8) | D_L12_001DF0D4_003D5E08,
                                  (D_L12_001DF0DC_003D5E08 << 16) | (D_L12_001DF0D8_003D5E08 << 8) | D_L12_001DF0D4_003D5E08,
                                  D_L12_001DF0E4_003D5E08, machine_gun_turret_smoke_size_us, machine_gun_turret_smoke_growth_us, machine_gun_turret_smoke_additive_us);
            }
            if (o->state_time >= 11) {
                v->unk_198 = 5;
                o->state_time = 0;
                moby_joint_matrix_us(o, 3, &m);
                dir = m.r[1];
                rnd = m.r[3];
                vec_set_length_us(&dir, &dir, machine_gun_turret_bolt_speed_us * 0.0166666675f);
                start = m.r[3];
                at = m.r[3];
                vec_add_ab(&end, &start, &dir);
                laser_bolt_spawn_us(&start, &dir, o, 0, 0, -1, 0xFFFFFFFF, machine_gun_turret_bolt_max_step_us, v->damage);
                particle_spawn_sparkle(&at, machine_gun_turret_flash_scale_us * 7.0f, 9, 0.1f, 0xBF204080, 2, 1, D_L12_001D6700_003D5E08, 0.0f, 1);
                particle_spawn_sparkle(&at, machine_gun_turret_flash_scale_us * 5.0f, 9, 0.1f, 0xBF2040A0, 2, -1, D_L12_001D6700_003D5E08, 0.0f, 1);
                particle_spawn_sparkle(&at, machine_gun_turret_flash_scale_us * 3.5f, 9, 0.1f, 0xC0FFFFFF, 2, 1, D_L12_001D6700_003D5E08, 0.0f, 1);
                particle_spawn_sparkle(&at, machine_gun_turret_flash_scale_us * 2.5f, 9, 0.1f, 0xB0FFFFFF, 2, -1, D_L12_001D6700_003D5E08, 0.0f, 1);
                particle_spawn_burst(&at, 7, 1.08f, 0.84000003f, 0x46787878, 2, 2, D_L12_001D6700_003D5E08, 0, 2, 6, 1);
                particle_spawn_burst(&at, 10, 2.0400002f, 0.84000003f, 0x46787878, 2, -1, D_L12_001D6700_003D5E08, 1, 2, 6, 1);
                particle_spawn_burst(&at, 10, 2.4f, 1.8000001f, 0x2D787878, 2, 1, D_L12_001D6700_003D5E08, 1, 2, 6, 1);
            }
            if ((level_frame_counter_rilgar_us & 0xF) == (((s32)o >> 8) & 0xF)) {
                f = machine_gun_turret_muzzle_damage_radius_us * machine_gun_turret_muzzle_damage_radius_us;
                if (vec_distance_squared(&pos, &v->target_info.position) < f) {
                    ball_damage_pushed((u8 *)o, (u8 *)&v->target_info.position, 0x10001, 1, 1, 0, 0.5f, v->damage * 3.0f, 1.0f);
                }
            }
        }
        break;
    }
    if (v->target_info.kind == 0 || v->unk_174 != 0) {
        moby_set_triggered(o, 1);
    } else {
        moby_set_triggered(o, 0);
    }
}
/* localdecomp:end func_L12_003D5E08 */
