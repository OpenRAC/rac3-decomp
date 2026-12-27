#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/enemy.h"
#include "structs/globals_gameplay.h"
#include "structs/shared_gameplay_records.h"
#include "structs/sound.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/particle.h"

typedef struct FlameEnemyVars {
    /* 0x000 */ u8  pad00[0x30];
    /* 0x030 */ struct DamageRecord damage;
    /* 0x070 */ u8 unk_70[0xF0];
    /* 0x160 */ struct HitReaction reaction;
    /* 0x220 */ struct TargetInfo target_info;
    /* 0x240 */ u8 unk_240[0x58];
    /* 0x298 */ s32  give_up_timer;
    /* 0x29C */ u8  pad29C[2];
    /* 0x29E */ s16  timer;
    /* 0x2A0 */ s32  alerted;
    /* 0x2A4 */ s32  unk_2A4;
    /* 0x2A8 */ u8  pad2A8[4];
    /* 0x2AC */ s32  path_index;
    /* 0x2B0 */ u8  pad2B0[0x3B4 - 0x2B0];
    /* 0x3B4 */ s32  unk_3B4;
    /* 0x3B8 */ u8  pad3B8[0x444 - 0x3B8];
    /* 0x444 */ s32  sound_slot;
    /* 0x448 */ u8  pad448[4];
    /* 0x44C */ s32  moby_group;
    /* 0x450 */ u8  pad450[4];
    /* 0x454 */ s32  shot_cooldown;
    /* 0x458 */ s32  unk_458;
} FlameEnemyVars;
typedef struct {
    u8 pad00[0x20];
    f32 unk_20;
    u8 pad24[4];
    s32 unk_28;
    s32 unk_2C;
    u8 pad30[0x10];
    f32 unk_40;
    u8 pad44[4];
    s32 unk_48;
} FlameEnemyCamera;
typedef struct {
    u8 pad00[0x5C];
    u8 *unk_5C;
} FlameEnemyTextureTable;

/* localdecomp:start func_L07_0034EFD8 */
/*
 * Case 3's 0x32 store goes through $a3 because sched1 issues the `moby_break_apart` argument moves
 * before it: D_L07_001D66B0_0034EFD8 is an 8-byte object, so its address is one `la` (adjacent
 * lui/addiu) instead of a split %hi that took an ALU slot.
 */
#include "vu0.h"


extern u8 sound_slots_base_us[];
extern s32 level_current_us;
extern struct MapPathTable *D_L07_0021D2C0_0034EFD8[];
extern FlameEnemyCamera D_L07_001E1EC0_0034EFD8;
extern u8 D_L07_001D66B0_0034EFD8[8];
extern FlameEnemyTextureTable D_L07_0021EC98_0034EFD8;

extern void flame_enemy_upkeep_us(void *);
extern s32 moby_substate_entered(void *);
extern s32 rand_below_us(s32);
extern s32 moby_group_count(s32, s32, s32);
extern s32 timer_tick_short_us(void *);
extern s32 timer_tick_us(void *);
extern void walker_set_path(void *, void *, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern s32 rand_int_us(s32, s32);
extern s32 enemy_knockback_update(void *, void *);
extern s32 moby_play_sound_us(s32, s32, void *);
extern void explosion_mini_spawn_us(f32, void *, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void moby_break_apart(void *m, s32 a, void *b, s32 c, s32 d, f32 x0, f32 x1, f32 x2,
                              f32 x3, f32 x4, u8 e, f32 x5, f32 x6, s32 f, s32 g);
extern void moby_killed_us(void *, s32, s32);
extern void moby_remove_us(void *);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern s32 moby_state_entered(void *);
extern s32 walker_follow_path_by_index(void *, s32);
extern void sound_stop_us(s32);
extern f32 vec_distance_xy_us(void *, void *);
extern void moby_joint_matrix_us(void *, s32, void *);
extern void moby_point_position_us(void *, s32, void *);
extern void vec_set_length_us(void *, void *, f32);
extern f32 rand_range_us(f32, f32);
extern s32 ball_damage_pushed(void *, void *, f32, f32, s32, f32, s32, s32, s32);
extern void vec_jitter_us(void *, f32);
extern f32 rand_range_signed_us(f32, f32);
extern struct Particle *particle_spawn_flame(void *, void *, s32, s32, s32, s32, s32, s32, f32, f32, f32);
extern s32 anim_frame_reached_us(void *, f32);
extern s32 glow_shot_spawn(void *, void *, void *, s32, s32, s32, f32, f32, f32);
extern void flame_enemy_aim_update(void *);
extern void func_L01_0034F5E8_0034EFD8(void *);

/* Update of the class 0x161E enemy (probably): patrols and chases along its path, sprays a
   damaging stream of particles when its target is close, otherwise lobs shots, and reacts to hits
   and death. */
void flame_enemy_update_us(struct Moby *self) {
    FlameEnemyVars *d;
    vu0_v4 buf[4];
    vu0_v4 v50;
    vu0_v4 v60;
    vu0_v4 v70;
    vu0_v4 v80;
    vu0_v4 v90;
    vu0_v4 vA0;
    vu0_v4 vB0;
    s32 flag;
    s32 id;
    s32 r;
    s32 cnt0;
    s32 cnt1;
    s32 k;
    s32 k4;
    struct MapPathTable *p;
    struct SoundSlot *e;
    struct Particle *q;

    d = self->pvar;
    flame_enemy_upkeep_us(self);
    switch (self->behavior) {
    case 0:
        if (moby_substate_entered(self)) {
            d->timer = rand_below_us(30);
        }
        if (d->moby_group == -1) {
            flag = 1;
        } else {
            r = moby_group_count(d->moby_group, -1, 1);
            flag = 1;
            if (r) flag = 0;
        }
        if (d->alerted == 1 && timer_tick_short_us(&d->timer) && flag) {
            if (d->path_index != -1) {
                p = D_L07_0021D2C0_0034EFD8[d->path_index];
                walker_set_path(self, p, p->count - 1, 0);
            }
            if (self->cur_seq != 2) {
                moby_anim_blend_us(self, 2, 0, 10);
            }
            moby_set_state(self, 3, 2);
        } else if (d->unk_2A4 != 0) {
            moby_set_state(self, 2, 1);
            d->unk_2A4 = 0;
            if (d->give_up_timer < 300) {
                d->give_up_timer = rand_int_us(0x1E0, 0x258);
            }
        }
        break;
    case 1:
        if (d->unk_3B4 == 1 || d->alerted == 1) {
            if (d->path_index != -1) {
                p = D_L07_0021D2C0_0034EFD8[d->path_index];
                walker_set_path(self, p, p->count - 1, 0);
            }
            moby_set_state(self, 3, 2);
        }
        break;
    case 2:
        if (d->alerted != 1 && d->unk_3B4 != 1) {
            moby_set_state(self, 2, 1);
            d->give_up_timer = rand_int_us(0x244, 0x258);
        }
        break;
    case 3:
        r = enemy_knockback_update(self, &d->reaction.pulse.timer);
        if (r & 1) {
            moby_play_sound_us(4, 0, self);
            explosion_mini_spawn_us(1.0f, (u8 *)&self->position, 0, 0x2D, 0x28, 0x28, 0x28, 0x2D, 1, 1, 1);
            D_L07_001E1EC0_0034EFD8.unk_40 = 0.1f;
            D_L07_001E1EC0_0034EFD8.unk_48 = 0x5A;
            D_L07_001E1EC0_0034EFD8.unk_20 = 0.2f;
            D_L07_001E1EC0_0034EFD8.unk_28 = 0x3C;
            D_L07_001E1EC0_0034EFD8.unk_2C = 0;
            moby_break_apart(self, 0x3FF, D_L07_001D66B0_0034EFD8, 3, 0x28, 1.5f, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0);
            moby_killed_us(self, 0, 3);
            moby_remove_us(self);
            return;
        }
        if (r & 2) {
            if (d->alerted == 1 || d->unk_3B4 == 1) {
                if (self->cur_seq != 2) {
                    moby_anim_blend_us(self, 2, 0, 10);
                }
                moby_set_state(self, 3, 2);
            } else {
                moby_set_state(self, 2, 1);
                d->give_up_timer = rand_int_us(0x244, 0x258);
            }
        } else {
            if (moby_state_entered(self)) {
                moby_play_sound_us(3, 0, self);
            }
        }
        break;
    }

    switch (self->state) {
    case 1:
    case 2:
        break;
    case 3:
        if (moby_state_entered(self)) {
            if (d->sound_slot == -1 || (e = (struct SoundSlot *)(sound_slots_base_us + (d->sound_slot << 7)))->owner != self || e->state == 0) {
                d->sound_slot = moby_play_sound_us(2, 4, self);
            }
        }
        id = d->path_index;
        if (id != -1 && walker_follow_path_by_index(self, id)) {
            if (d->sound_slot != -1) {
                e = (struct SoundSlot *)(sound_slots_base_us + (d->sound_slot << 7));
                if (e->owner == self && e->state != 0) {
                    sound_stop_us(d->sound_slot);
                }
            }
            d->sound_slot = -1;
            moby_set_state(self, 4, -1);
            p = D_L07_0021D2C0_0034EFD8[d->path_index];
            walker_set_path(self, p, 0, p->count - 1);
        }
        if (vec_distance_xy_us((u8 *)&self->position, &d->target_info.position.x) < 12.0f) {
            d->unk_458 = 0;
            if (self->cur_seq != 2) {
                moby_anim_blend_us(self, 2, 0, 10);
            }
            moby_joint_matrix_us(self, 3, buf);
            v50 = buf[1];
            v60 = buf[3];
            vec_set_length_us(&v70, &v50, -0.85f);
            vec_set_length_us(&v80, &v50, -2.6f);
            vec_set_length_us(&v90, &v50, -5.0f);
            vec_set_length_us(&vA0, &v50, -7.5f);
            vec_add_ba(&v70, &v70, &v60);
            vec_add_ba(&v80, &v80, &v60);
            vec_add_ba(&v90, &v90, &v60);
            vec_add_ab(&vA0, &vA0, &v60);
            v70.z -= 0.1f;
            v80.z -= 0.1f;
            vec_set_length_us(&vB0, &buf[1], -(rand_range_us(15.0f, 25.0f) * 0.016666668f));
            ball_damage_pushed(self, &v70, 0.5f, (f32)d->damage.damage, 1, 1.0f, 0, 1, 0);
            ball_damage_pushed(self, &v80, 0.75f, (f32)d->damage.damage, 1, 1.0f, 0, 1, 0);
            ball_damage_pushed(self, &v90, 1.25f, (f32)d->damage.damage, 1, 1.0f, 0, 1, 0);
            ball_damage_pushed(self, &vA0, 1.25f, (f32)d->damage.damage, 1, 1.0f, 0, 1, 0);
            for (cnt0 = 0; cnt0 < 3; cnt0++) {
                vec_jitter_us(&v60, 0.1f);
                vec_jitter_us(&vB0, 0.02f);
                particle_spawn_flame(&v60, &vB0, 0x19, 0x808080, 0x1E, 0x7F, 0x20, 0,
                                  rand_range_us(0.4f, 0.6f) * 210000.0f,
                                  rand_range_us(1.0f, 1.5f) * 210000.0f,
                                  rand_range_signed_us(0.0f, 0.002f));
            }
            for (k = 0; k < 3; k++) {
                vec_jitter_us(&v60, 0.1f);
                vec_jitter_us(&vB0, 0.02f);
                q = particle_spawn_flame(&v60, &vB0, 0x19, 0x800000, 0x1E, 0x7F, 0x60, 0,
                                      rand_range_us(0.4f, 0.6f) * 210000.0f,
                                      rand_range_us(1.0f, 1.5f) * 210000.0f,
                                      rand_range_signed_us(0.0f, 0.002f));
                if (q != 0) {
                    q->texture = *D_L07_0021EC98_0034EFD8.unk_5C;
                }
            }
        } else {
            if (d->sound_slot != -1) {
                e = (struct SoundSlot *)(sound_slots_base_us + (d->sound_slot << 7));
                if (e->owner == self && e->state != 0) {
                    sound_stop_us(d->sound_slot);
                }
            }
            d->sound_slot = -1;
            if (timer_tick_us(&d->shot_cooldown)) {
                if (self->cur_seq != 1) {
                    moby_anim_blend_us(self, 1, 0, 10);
                }
            } else {
                if (self->cur_seq != 0) {
                    moby_anim_blend_us(self, 0, 0, 10);
                }
            }
            if (anim_frame_reached_us(self, 0.5f) && self->prev_seq == 1) {
                moby_point_position_us(self, 4, buf);
                vec_sub_ba(&buf[1], &d->target_info.position.x, &buf[0]);
                vec_set_length_us(&buf[1], &buf[1], 0.7500000596f);
                moby_play_sound_us(5, 0, self);
                glow_shot_spawn(self, &buf[0], &buf[1], 1, 0xB4, 0, (f32)d->damage.damage2, 2.0f, 0.0f);
                d->shot_cooldown = 0x2D;
                if (level_current_us == 7) {
                    d->unk_458++;
                    if (d->unk_458 >= 10) {
                        d->unk_458 = 0x5A;
                    } else {
                        d->unk_458 = 0x2D;
                    }
                }
            }
        }
        break;
    case 4:
        if (moby_state_entered(self)) {
            if (d->sound_slot == -1 || (e = (struct SoundSlot *)(sound_slots_base_us + (d->sound_slot << 7)))->owner != self || e->state == 0) {
                d->sound_slot = moby_play_sound_us(2, 4, self);
            }
        }
        id = d->path_index;
        if (id != -1 && walker_follow_path_by_index(self, id)) {
            p = D_L07_0021D2C0_0034EFD8[d->path_index];
            walker_set_path(self, p, p->count - 1, 0);
            if (d->sound_slot != -1) {
                e = (struct SoundSlot *)(sound_slots_base_us + (d->sound_slot << 7));
                if (e->owner == self && e->state != 0) {
                    sound_stop_us(d->sound_slot);
                }
            }
            d->sound_slot = -1;
            moby_set_state(self, 3, -1);
        }
        if (vec_distance_xy_us((u8 *)&self->position, &d->target_info.position.x) < 7.0f) {
            if (self->cur_seq != 2) {
                moby_anim_blend_us(self, 2, 0, 10);
            }
            moby_joint_matrix_us(self, 3, buf);
            v50 = buf[1];
            v60 = buf[3];
            vec_set_length_us(&v70, &v50, -0.85f);
            vec_set_length_us(&v80, &v50, -2.6f);
            vec_set_length_us(&v90, &v50, -5.0f);
            vec_set_length_us(&vA0, &v50, -7.5f);
            vec_add_ba(&v70, &v70, &v60);
            vec_add_ba(&v80, &v80, &v60);
            vec_add_ba(&v90, &v90, &v60);
            vec_add_ab(&vA0, &vA0, &v60);
            v70.z -= 0.1f;
            v80.z -= 0.1f;
            vec_set_length_us(&vB0, &buf[1], -(rand_range_us(15.0f, 25.0f) * 0.016666668f));
            ball_damage_pushed(self, &v70, 0.5f, (f32)d->damage.damage, 1, 1.0f, 0, 1, 0);
            ball_damage_pushed(self, &v80, 0.75f, (f32)d->damage.damage, 1, 1.0f, 0, 1, 0);
            ball_damage_pushed(self, &v90, 1.25f, (f32)d->damage.damage, 1, 1.0f, 0, 1, 0);
            ball_damage_pushed(self, &vA0, 1.25f, (f32)d->damage.damage, 1, 1.0f, 0, 1, 0);
            for (cnt1 = 0; cnt1 < 3; cnt1++) {
                vec_jitter_us(&v60, 0.1f);
                vec_jitter_us(&vB0, 0.02f);
                particle_spawn_flame(&v60, &vB0, 0x19, 0x808080, 0x1E, 0x7F, 0x20, 0,
                                  rand_range_us(0.4f, 0.6f) * 210000.0f,
                                  rand_range_us(1.0f, 1.5f) * 210000.0f,
                                  rand_range_signed_us(0.0f, 0.002f));
            }
            for (k4 = 0; k4 < 3; k4++) {
                vec_jitter_us(&v60, 0.1f);
                vec_jitter_us(&vB0, 0.02f);
                q = particle_spawn_flame(&v60, &vB0, 0x19, 0x800000, 0x1E, 0x7F, 0x60, 0,
                                      rand_range_us(0.4f, 0.6f) * 210000.0f,
                                      rand_range_us(1.0f, 1.5f) * 210000.0f,
                                      rand_range_signed_us(0.0f, 0.002f));
                if (q != 0) {
                    q->texture = *D_L07_0021EC98_0034EFD8.unk_5C;
                }
            }
        } else {
            if (d->sound_slot != -1) {
                e = (struct SoundSlot *)(sound_slots_base_us + (d->sound_slot << 7));
                if (e->owner == self && e->state != 0) {
                    sound_stop_us(d->sound_slot);
                }
            }
            d->sound_slot = -1;
            if (timer_tick_us(&d->shot_cooldown)) {
                if (self->cur_seq != 1) {
                    moby_anim_blend_us(self, 1, 0, 10);
                }
            } else {
                if (self->cur_seq != 0) {
                    moby_anim_blend_us(self, 0, 0, 10);
                }
            }
            if (anim_frame_reached_us(self, 0.5f) && self->prev_seq == 1) {
                moby_point_position_us(self, 4, buf);
                vec_sub_ba(&buf[1], &d->target_info.position.x, &buf[0]);
                vec_set_length_us(&buf[1], &buf[1], 0.7500000596f);
                moby_play_sound_us(5, 0, self);
                glow_shot_spawn(self, &buf[0], &buf[1], 1, 0xB4, 0, (f32)d->damage.damage2, 2.0f, 0.0f);
                d->shot_cooldown = 0x2D;
            }
        }
        break;
    case 5:
        id = d->path_index;
        if (id != -1) {
            walker_follow_path_by_index(self, id);
        }
        if (self->state_time > 0xB4) {
            if (self->cur_seq != 2) {
                moby_anim_blend_us(self, 2, 0, 10);
            }
            moby_set_state(self, 3, -1);
        }
        break;
    }
    flame_enemy_aim_update(self);
    func_L01_0034F5E8_0034EFD8(self);
}
/* localdecomp:end func_L07_0034EFD8 */
