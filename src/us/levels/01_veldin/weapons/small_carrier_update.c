#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "structs/veldin_records.h"
#include "structs/sound.h"
#include "structs/weapons_types.h"
#include "structs/gameplay_types.h"


/* localdecomp:start func_L01_003BB5B0 */
#include "vu0.h"
extern Snd80 D_001A30B0_003BB5B0[];
extern u8 *D_L01_0021F740_003BB5B0[];
__asm__(".extern D_L01_001DEA60, 8");
extern s32 small_carrier_smoke_joints_us[2];
extern int small_carrier_pre_update(SmallCarrierUpdateView *);
extern void small_carrier_remove(SmallCarrierUpdateView *, int);
extern void small_carrier_break_apart();
extern void small_carrier_update_visuals_us();
extern void small_carrier_fire_shot_us();
extern void moby_points_smoke_and_explode(void *, s32, void *, f32);
extern s32 moby_state_entered(void *);
extern s32 moby_substate_entered(void *);
extern s32 enemy_knockback_update(void *, void *);
extern void moby_set_state(void *, s32, s32);
extern void moby_change_state(void *, s32, s32);
extern void walker_move_by(void *, void *);
extern void angle_approach(void *, f32, f32, f32, f32, void *, s32);
extern void func_L01_0032FE90_003BB5B0(u8 *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern s32 moby_play_sound_us(s32, s32, void *);
extern void sound_stop_us(s32);
extern void moby_point_position_us(void *, s32, void *);
extern void approach_eased_speed_us(void *, f32, f32, f32, f32);
extern f32 fast_atan2_us(f32, f32);
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);
extern f32 vec_length_us(void *);
extern f32 vec_distance_xy_us(void *, void *);
extern f32 angle_sub_us(f32, f32);
extern void vec_set_length_us(void *, void *, f32);
extern s32 timer_tick_short_us(void *);


/* Update for a smaller path-bound carrier (probably a Tyhrranoid vehicle): drives along its path,
   turns towards the target and fires bursts, and on death throws debris and releases its
   passengers. */
void small_carrier_update_us(struct Moby *self) {
    SmallCarrierVars *p = self->pvar;
    s32 st;
    s32 r;
    s32 i1, i2, i3, i4, i5;
    f32 f20, f21, f12;
    u8 *e;
    u8 *t;
    struct SoundSlot *ent;
    vu0_v4 sp90, spA0, spB0, spC0;

    if (small_carrier_pre_update((SmallCarrierUpdateView *)self)) {
        small_carrier_remove((SmallCarrierUpdateView *)self, 1);
        return;
    }
    i1 = p->h33C;
    if (i1 == -1 || (ent = (struct SoundSlot *)&D_001A30B0_003BB5B0[i1])->owner != self || ent->state == 0) {
        p->h33C = moby_play_sound_us(1, 4, self);
    }
    st = self->behavior;
    switch (st) {
    case 0:
        if (self->state != 8) {
            if (moby_substate_entered(self) != 0 || self->state == 3) {
                moby_set_state(self, 2, -1);
            }
            if (p->target_info.valid == 1) {
                moby_set_state(self, 1, 1);
            }
        }
        break;
    case 1:
        if (self->state != 8) {
            moby_substate_entered(self);
            if (p->target_info.valid == st) {
                moby_change_state(self, 4, -1);
            } else {
                i2 = p->unk_33E;
                if (i2 != -1) {
                    ent = (struct SoundSlot *)&D_001A30B0_003BB5B0[i2];
                    if (ent->owner == self && ent->state != 0) {
                        sound_stop_us(i2);
                    }
                    p->unk_33E = -1;
                }
                moby_set_state(self, 1, 0);
            }
        }
        break;
    default:
        break;
    }
    switch (self->state) {
    case 2:
        if (self->cur_seq != 1) {
            moby_anim_blend_us(self, 1, 0, 10);
        }
        if (p->path_index != -1) {
            sp90.x = fast_cos_us(fast_atan2_us(p->target_info.position.x - self->position.x, p->target_info.position.y - self->position.y));
            sp90.y = fast_sin_us(fast_atan2_us(p->target_info.position.x - self->position.x, p->target_info.position.y - self->position.y));
            sp90.z = 0;
            *(vu0_q *)&spA0 = ((MapPathTableData *)D_L01_0021F740_003BB5B0[p->path_index])->unk_10;
            vec_sub_ab(&spA0, &spA0, &self->position);
            f12 = vec_length_us(&spA0);
            approach_eased_speed_us(&p->vel_x, f12, p->unk_338 * 0.00027777778f, p->unk_338 * 0.00027777778f, p->unk_334 * 0.016666668f);
            vec_set_length_us(&spA0, &spA0, p->vel_x);
            walker_move_by(self, &spA0);
        }
        if (self->anim_flags & 2) {
            moby_set_state(self, 3, -1);
        }
        break;
    case 4:
        if (moby_state_entered(self)) {
            if (self->cur_seq != 0) {
                moby_anim_blend_us(self, 0, 0, 10);
            }
            p->timer = 5;
            i3 = p->unk_33E;
            if (i3 == -1 || (ent = (struct SoundSlot *)&D_001A30B0_003BB5B0[i3])->owner != self || ent->state == 0) {
                p->unk_33E = moby_play_sound_us(0, 4, self);
            }
        }
        if (p->path_index != -1) {
            sp90.x = fast_cos_us(fast_atan2_us(p->target_info.position.x - self->position.x, p->target_info.position.y - self->position.y));
            sp90.y = fast_sin_us(fast_atan2_us(p->target_info.position.x - self->position.x, p->target_info.position.y - self->position.y));
            sp90.z = 0;
            f20 = self->matrix[1].x * sp90.x + self->matrix[1].y * sp90.y;
            f21 = sp90.z;
            e = D_L01_0021F740_003BB5B0[p->path_index];
            t = e + 0x10;
            if (!(f21 < f20)) {
                t = t + (*(s32 *)e - 1) * 16;
            }
            *(vu0_q *)&spA0 = *(vu0_q *)t;
            vec_sub_ab(&spA0, &spA0, &self->position);
            {
                f32 q = f20 / vec_length_us(&sp90);
                if (!(f21 < f20)) q = -q;
                approach_eased_speed_us(&p->vel_x, q, p->unk_338 * 0.00027777778f, p->unk_338 * 0.00027777778f, p->unk_334 * 0.016666668f);
            }
            vec_set_length_us(&spA0, &spA0, p->vel_x);
            walker_move_by(self, &spA0);
        }
        angle_approach(&self->rotation.z, p->rate, 0.027777778f, 0.027777778f, 1.6666667f, &p->walker.turn_speed, 0);
        moby_point_position_us(self, 0, &sp90);
        f12 = angle_sub_us(fast_atan2_us(vec_distance_xy_us(&p->target_info.position.x, &sp90), sp90.z - p->target_info.position.z), self->rotation.y);
        if (1.5707964f < f12) {
            f12 = 1.5707964f;
        } else if (f12 < 0.0f) {
            f12 = 0.0f;
        }
        p->unk_2D4 = f12;
        if (timer_tick_short_us(&p->timer)) {
            moby_point_position_us(self, 0xC, &spA0);
            moby_point_position_us(self, 0xB, &spB0);
            vec_sub_ab(&spC0, &spB0, &spA0);
            vec_set_length_us(&spC0, &spC0, 0.58333337f);
            small_carrier_fire_shot_us(self, 0);
            p->timer = 5;
        }
        break;
    case 8:
        if (moby_state_entered(self)) {
            if (p->point_count < 3) {
                p->point_count++;
            }
        }
        r = enemy_knockback_update(self, &p->reaction.pulse.timer);
        i4 = p->unk_33E;
        if (i4 != -1) {
            ent = (struct SoundSlot *)&D_001A30B0_003BB5B0[i4];
            if (ent->owner == self && ent->state != 0) {
                sound_stop_us(i4);
            }
            p->unk_33E = -1;
        }
        if ((r & 1) || p->health <= 0.0f) {
            i5 = p->h33C;
            if (i5 != -1) {
                ent = (struct SoundSlot *)&D_001A30B0_003BB5B0[i5];
                if (ent->owner == self && ent->state != 0) {
                    sound_stop_us(i5);
                }
            }
            p->h33C = -1;
            moby_play_sound_us(2, 0, self);
            self->collision = 0;
            small_carrier_break_apart(self);
            func_L01_0032FE90_003BB5B0((u8 *)&self->position, 0, 0x19, 0x14, 0x14, 0x14, 0x14, 0, 1.25f, 0.0f, 0.0f, 2.0f, 0, 1, 0, 0, 0, 1, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            small_carrier_remove((SmallCarrierUpdateView *)self, 1);
            return;
        }
        if (r & 2) {
            moby_set_state(self, 1, 0);
        }
        break;
    default:
        break;
    }
    if (self->behavior != 0) {
        moby_points_smoke_and_explode(self, p->point_count, small_carrier_smoke_joints_us, 1.0f);
    }
    small_carrier_update_visuals_us(self);
}
/* localdecomp:end func_L01_003BB5B0 */
