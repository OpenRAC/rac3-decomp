#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_19.h"
#include "names/us/levels/shared.h"
#include "pvars/thran_asteroid_belt.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/particle.h"

#include "vu0.h"
#include "structs/thran_asteroid_belt_records.h"
#include "structs/sound.h"
#include "structs/globals_ui.h"
#include "structs/pad.h"
#include "structs/system_types.h"

/* localdecomp:start func_L19_003D4E40 */

extern struct Hero hero_us;
extern TeleportHelpSlots help_slots_us;
extern struct ItemOwned item_owned_us;
extern s32 play_time_ticks_us;
extern struct Pad *hero_pad_us;
extern u16 D_001A8CC4[];
typedef struct {
    /* 0x00 */ u8 pad0[0x18];
    /* 0x18 */ u8 *moby;
} TeleportCollHit;
extern TeleportCollHit D_L19_001E8E40_003D4E40;
extern u8 *D_L19_001DD91C_003D4E40;
extern s32 teleport_phase_us;
extern s32 teleport_phase_timer_us;
extern s32 D_L19_001E1B08_003D4E40;
extern s32 D_L19_001E1250_003D4E40;
extern s32 teleport_dissolve_colors_us;
extern u8 D_L19_0021EED8_003D4E40[];
extern u8 sound_slots_base_us[];
extern u8 hero_position_us[];

extern s32 timer_tick_us(void *);
extern s32 coll_sphere_push(void *, s32, void *, f32);
extern void help_show(s32, s32);
extern void message_slot_show(s32, s32, s32, s32, s32, s32, s32);
extern s32 moby_play_sound_us(s32, s32, void *);
extern void game_mode_cooldown_start_us(s32);
extern void teleport_hero_fade_add(s32);
extern void teleport_dissolve_update_us(void *, void *);
extern void hero_teleport(void *, void *, s32, s32);
extern void teleport_camera_request_exit(s32);
extern void hero_item_request(s32);
extern s32 point_in_cuboid_us(void *, s32, s32);
extern f32 angle_add_us(f32, f32);
extern f32 fast_sin_us(f32);
extern s32 colour_lerp_us(s32, s32, f32);
extern s32 sphere_frustum_classify_us(void *, f32);
extern f32 rand_range_signed_us(f32, f32);
extern f32 rand_range_us(f32, f32);
extern void vec_set_length_us(void *, void *, f32);
extern s32 rand_int_us(s32, s32);
extern struct Particle *particle_spawn_sprite_us(void *, void *, s32, u32, s32, s32, s32, f32, f32, f32, s32);
extern void draw_callback_add(void (*)(void *), void *);
extern void teleport_pad_draw_beams(void *);
extern void message_screen_moby_queue_draw(void *);
extern s32 sound_slot_active_for_moby(void *, s32);
extern void sound_stop_us(s32);


/* Update of what is probably a teleport pad. It settles on the ground and follows a moving floor;
   with item 0x1F owned the hero can activate it. When a teleport is requested, it hides the hero
   and what he carries, moves him to the active pad and shows him again. It also pulses its color,
   throws sparkles and loops a sound while active. */
void teleport_pad_update_us(struct Moby *self) {
    struct TeleportDissolveVars *p;
    struct Particle *q;
    struct Moby *obj;
    s32 i;
    s32 n;
    s32 m;
    s32 rnd;
    s32 last;
    s32 t;
    s32 now;
    struct Hero *hp;
    TeleportPadUpdateTextures *eed;
    struct Moby *old;
    s32 hi;
    s32 he;
    TeleportVec4 tmp;
    TeleportVec4 v;
    TeleportVec4 pos;
    TeleportVec4 dir;
    TeleportVec4 pos2;

    p = self->pvar;
    if (self->state == 0) {
        p->unk_1C = 0;
        p->timer = 0x1E;
        self->state = 1;
        D_L19_001E1B08_003D4E40 = 0;
    }
    if (self->state == 1) {
        if (timer_tick_us(&p->timer)) {
            self->state = 2;
        }
        hero_us.body_moby->collision = 0;
        if (coll_sphere_push(&self->position, 0, self, 0.5f)) {
            obj = hero_us.body_moby;
            obj->collision = obj->pclass->collision;
            if (D_L19_001E8E40_003D4E40.moby != 0) {
                self->state = 2;
                p->moby = D_L19_001E8E40_003D4E40.moby;
                *(vu0_q *)&p->unk_00 = ((TeleportDissolveVarsMoby *)p->moby)->unk_10;
            }
        }
        obj = hero_us.body_moby;
        obj->collision = obj->pclass->collision;
    }
    if (self->state == 2) {
        if (p->moby != 0) {
            vec_sub_ab(&tmp, (u8 *)p->moby + 0x10, p);
            *(vu0_q *)&p->unk_00 = ((TeleportDissolveVarsMoby *)p->moby)->unk_10;
            vec_add_ab(&self->position, &self->position, &tmp);
        }
        if (hero_us.ground_moby != 0 && hero_us.ground_moby == self) {
            p->unk_38 = p->unk_38 + 1;
        } else {
            p->unk_38 = 0;
        }
        if (p->unk_38 != 0) {
            if (item_owned_us.unk_1F == 0) {
                s32 cur = play_time_ticks_us;
                if ((u32)(cur - help_slots_us.unk_5A4) >= 0x439 || help_slots_us.unk_5A4 == 0) {
                    help_show(0xCCE, 0x78);
                } else if (help_slots_us.unk_5A4 < cur) {
                    help_slots_us.unk_5A4 = cur;
                }
            }
            if (item_owned_us.unk_1F != 0 && p->unk_1C == 0) {
                if (D_001A8CC4[0] == 0) {
                    help_show(0x162C, 0x139);
                }
                message_slot_show(0, 0xD, 0x15F4, 1, 0, 0, 0);
                if (hero_pad_us->pressed & 0x10) {
                    moby_play_sound_us(2, 0, self);
                    old = D_L19_001DD91C_003D4E40;
                    p->unk_1C = 1;
                    D_L19_001E1B08_003D4E40 = 0;
                    if (old != 0) {
                        ((TeleportPadUpdateVars *)old->pvar)->unk_1C = 0;
                    }
                    D_L19_001DD91C_003D4E40 = self;
                    *(vu0_q *)&D_L19_001E1250_003D4E40 = *(vu0_q *)&self->rotation;
                }
            }
        }
        if (timer_tick_us(&teleport_phase_timer_us) == 0) {
            if (teleport_phase_us == 1) {
                message_slot_show(0, 5, 0, 1, 0, 0, 0);
                game_mode_cooldown_start_us(0xA);
                teleport_hero_fade_add(-3);
                teleport_dissolve_update_us(self, &teleport_dissolve_colors_us);
                goto after;
            }
        } else {
            if (teleport_phase_us == 1) {
                message_slot_show(0, 5, 0, 1, 0, 0, 0);
                game_mode_cooldown_start_us(0xA);
                hero_us.body_moby->opacity = 0;
                hi = (s32)&(*(struct Hero *)&hero_us);
                he = hi + 0x230;
                do {
                    if (((TeleportPadUpdateSlotAddr *)hi)->unk_1200) (((TeleportPadUpdateSlotAddr *)hi)->unk_1200)[0x23] = 0;
                    if (((TeleportPadUpdateSlotAddr *)hi)->unk_1204) (((TeleportPadUpdateSlotAddr *)hi)->unk_1204)[0x23] = 0;
                    if (((TeleportPadUpdateSlotAddr *)hi)->unk_1208) (((TeleportPadUpdateSlotAddr *)hi)->unk_1208)[0x23] = 0;
                    hi += 0x50;
                } while (hi < he);
                if (D_L19_001DD91C_003D4E40) {
                    hero_teleport(D_L19_001DD91C_003D4E40 + 0x10, &D_L19_001E1250_003D4E40, 0, 1);
                }
                teleport_camera_request_exit(0);
                teleport_phase_us = 2;
                teleport_phase_timer_us = 0x2D;
                moby_play_sound_us(2, 0, self);
                goto after;
            }
        }
        if (timer_tick_us(&teleport_phase_timer_us) == 0) {
            if (teleport_phase_us == 2) {
                message_slot_show(0, 5, 0, 1, 0, 0, 0);
                game_mode_cooldown_start_us(0xA);
                teleport_hero_fade_add(2);
                teleport_dissolve_update_us(self, &teleport_dissolve_colors_us);
                goto after;
            }
        } else {
            if (teleport_phase_us == 2) {
                message_slot_show(0, 5, 0, 1, 0, 0, 0);
                game_mode_cooldown_start_us(0xA);
                hero_us.body_moby->opacity = 0x80;
                hp = &hero_us;
                do {
                    if (hp->item_slots[0].moby) (((u8 *)hp->item_slots[0].moby))[0x23] = 0x80;
                    if (hp->item_slots[0].moby2) (((u8 *)hp->item_slots[0].moby2))[0x23] = 0x80;
                    if (hp->item_slots[0].moby3) (((u8 *)hp->item_slots[0].moby3))[0x23] = 0x80;
                    hp = (struct Hero *)(hp->unk_50);
                } while ((s32)hp < (s32)&hero_us.bolt_mult_timer);
                teleport_phase_us = 0;
            }
        }
after:
        m = p->unk_38;
        if (m != 0 && m < 5) {
            if (item_owned_us.unk_1F != 0) {
                hero_item_request(0x1F);
            }
        }
        {
            s32 a1 = p->unk_30;
            if (a1 >= 0) {
                if (D_L19_001DD91C_003D4E40 == self) {
                    if (point_in_cuboid_us(hero_position_us, a1, 0) == 0) {
                        p->unk_1C = 0;
                        D_L19_001DD91C_003D4E40 = 0;
                    }
                }
            }
        }
        t = p->unk_1C ? 0xA0 : 0x64;
        p->angle = angle_add_us(p->angle, (f32)t * DEG_TO_RAD(1.0f) * NTSC_FRAME_TIME);
        self->glow_color = colour_lerp_us(0x5F4F4F4F, -1, fast_sin_us(p->angle) * 0.5f + 0.5f);
        v.q = *(vu0_q *)&self->position;
        v.f[3] = 1.0f;
        if (sphere_frustum_classify_us(&v, 96.0f) > 0) {
            eed = D_L19_0021EED8_003D4E40;
            for (n = 0; n < 2; n++) {
                pos.q = *(vu0_q *)&self->position;
                rnd = (s32)rand_range_signed_us(2.0f, 5.0f);
                pos.f[0] += rand_range_us(-0.6f, 0.6f);
                pos.f[1] += rand_range_us(-0.6f, 0.6f);
                pos2.q = pos.q;
                pos2.f[2] += 1.0f;
                vec_sub_ab(&dir, &pos2, &pos);
                vec_set_length_us(&dir, &dir, rand_range_us(2.0f, 3.0f) * NTSC_FRAME_TIME);
                particle_spawn_sprite_us(&pos, &dir, rand_int_us(10, 20), 0x204060, rnd, 0x7F, 0x7F, 54599.996f, 6300.0f, -0.0008333333535119891f, 1);
                rnd = -(rnd << 1);
                q = particle_spawn_sprite_us(&pos, &dir, rand_int_us(10, 20), 0x505070, rnd, 0x30, 0x30, 218399.984375f, 6300.0f, -0.0008333333535119891f, 0);
                if (q) {
                    q->texture = *eed->unk_D4;
                }
            }
            draw_callback_add(teleport_pad_draw_beams, self);
            if (p->unk_1C) {
                D_L19_001E1B08_003D4E40 = D_L19_001E1B08_003D4E40 + 1;
                if (D_L19_001E1B08_003D4E40 >= 0x15) D_L19_001E1B08_003D4E40 = 0x14;
                message_screen_moby_queue_draw(self);
            }
        }
        if (p->unk_1C) {
            if (sound_slot_active_for_moby(self, p->sound_slot) == 0) {
                p->sound_slot = moby_play_sound_us(3, 4, self);
            }
            return;
        }
    }
    now = p->sound_slot;
    if (now != -1) {
        struct SoundSlot *rec = sound_slots_base_us + (now << 7);
        if (rec->owner == self && rec->state != 0) {
            sound_stop_us(now);
        }
    }
    p->sound_slot = -1;
}
/* localdecomp:end func_L19_003D4E40 */
