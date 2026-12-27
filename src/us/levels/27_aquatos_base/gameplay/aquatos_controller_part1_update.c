#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_27.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"

#include "vu0.h"
#include "structs/moby.h"
#include "structs/sound.h"
#include "structs/gameplay_types.h"
extern u8 sound_slots_base_us[];
extern void sound_stop_us(s32);
extern s32 point_in_cuboid_us(void *, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void aquatos_controller_part1_update_us(struct Moby *);
extern void vec_scale_us(void *, void *, f32);
extern s32 hero_change_state_aquatos_base_us(s32, s32);
extern u8 progress_flags_us[];
extern s32 level_current_us;
extern void refresh_moby_spatial_bounds_from_basis_us(void *);

/* localdecomp:start func_L27_003A02B8 */

typedef struct {
    /* 0x00 */ u8 bsphere[0xAA];
    /* 0xAA */ s16 oclass;
} AquatosHeroBodyClass;
typedef struct {
    u8 unk_00[0x10];
    vu0_v4 pos;
    u8 state;
    u8 unk_21[0x47];
    AquatosLinkedVars *pvar;
    u8 unk_6C[0x84];
    vu0_v4 rotation;
} AquatosMoby;

extern struct Hero hero_us;
extern u8 *D_001DED1C_sda_003A02B8;
__asm__(".extern D_001DED1C_sda_003A02B8, 4");
extern AquatosMoby *D_L27_001DED1C_003A02B8;
__asm__(".extern D_L27_001DED1C_003A02B8, 16");
extern AquatosControllerPart1UpdateView *D_L27_001DEE00_003A02B8;
__asm__(".extern D_L27_001DEE00_003A02B8, 16");
extern s32 D_001A818C[4];
extern u8 D_L27_001E1600_003A02B8[];
extern s32 moby_substate_entered(void *);
extern void aquatos_controller_part1_enter();
extern s32 point_in_shape_group(void *, s32);
extern void help_show(s32, s32);
extern f32 fast_atan2_us(f32, f32);
extern void guise_talker_walk_to(void *, f32, void *, s32);

extern void enter_state_32_if_flagged(void *);
extern void camera_scripted_set(s32, void *, void *, s32, s32, s32);
extern void camera_scripted_set_position(s32, void *);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);
extern s32 moby_is_triggered(void *);

extern s32 moby_play_sound_us(s32, s32, void *);
extern f32 vec_distance_xy_us(void *, void *);
extern void camera_scripted_set_angles(s32, void *);
extern void progress_flag_set(s32);


/* First part of the controller's work (sub-state 1): raises the alert once any watched moby is
   missing or destroyed, sends living creatures to probable door buttons while those are unused,
   copies each button's output to what it operates, raises moby f90 from the floor under a
   scripted camera, and moves to the next state when the hero reaches a cuboid. */
void aquatos_controller_part1_update_us(struct Moby *pself) {
    struct Moby *self = pself;
    AquatosPart1Vars *d = self->pvar;
    AquatosMoby *m, *o0, *o4;
    struct SoundSlot *g;
    vu0_v4 a, b, c;
    f32 x, t, u;

    if (moby_substate_entered(self) != 0) {
        aquatos_controller_part1_enter(self);
        d->unk_DC = 0;
    }
    if (d->unk_6C == 0) {
        if ((d->unk_C4 == -1 || ((AquatosMoby *)((d->unk_C4 << 8) + (s32)D_001DED1C_sda_003A02B8))->state == 0xFE || ((AquatosMoby *)((d->unk_C4 << 8) + D_001DED1C_sda_003A02B8))->state == 0xFD) ||
            (d->unk_C8 == -1 || ((AquatosMoby *)((d->unk_C8 << 8) + (s32)D_001DED1C_sda_003A02B8))->state == 0xFE || ((AquatosMoby *)((d->unk_C8 << 8) + D_001DED1C_sda_003A02B8))->state == 0xFD) ||
            (d->unk_CC == -1 || ((AquatosMoby *)((d->unk_CC << 8) + (s32)D_001DED1C_sda_003A02B8))->state == 0xFE || ((AquatosMoby *)((d->unk_CC << 8) + (s32)D_001DED1C_sda_003A02B8))->state == 0xFD) ||
            (d->unk_D0 == -1 || ((AquatosMoby *)((d->unk_D0 << 8) + (s32)D_001DED1C_sda_003A02B8))->state == 0xFE || ((AquatosMoby *)((d->unk_D0 << 8) + (s32)D_001DED1C_sda_003A02B8))->state == 0xFD) ||
            (d->moby_index3 == -1 || ((AquatosMoby *)((d->moby_index3 << 8) + (s32)D_001DED1C_sda_003A02B8))->state == 0xFE || ((AquatosMoby *)((d->moby_index3 << 8) + (s32)D_001DED1C_sda_003A02B8))->state == 0xFD) ||
            (d->unk_D4 == -1 || ((AquatosMoby *)((d->unk_D4 << 8) + (s32)D_001DED1C_sda_003A02B8))->state == 0xFE || ((AquatosMoby *)((d->unk_D4 << 8) + (s32)D_001DED1C_sda_003A02B8))->state == 0xFD) ||
            (d->moby_index5 == -1 || ((AquatosMoby *)((d->moby_index5 << 8) + (s32)D_001DED1C_sda_003A02B8))->state == 0xFE || ((AquatosMoby *)((d->moby_index5 << 8) + (s32)D_001DED1C_sda_003A02B8))->state == 0xFD) ||
            (d->unk_9C == -1 || ((AquatosMoby *)((d->unk_9C << 8) + (s32)D_001DED1C_sda_003A02B8))->state == 0xFE || ((AquatosMoby *)((d->unk_9C << 8) + (s32)D_001DED1C_sda_003A02B8))->state == 0xFD))
            d->unk_6C = 1;
    }
    if (point_in_shape_group(&hero_us.pos, d->zone) == 0) {
        if ((progress_flags_us[d->flag + (level_current_us << 4)] & 0x80) == 0) {
            if (((AquatosHeroBodyClass *)hero_us.body_moby)->oclass != 0x1A4E &&
                hero_us.state_type != 0x14 && hero_us.state_type != 0x19 && D_001A818C[0] >= 0) {
                help_show(0xBA6, 0x49);
            }
        }
    }
    if (D_L27_001DED1C_003A02B8[d->unk_E0].pvar->unk_0C == 0) {
        s32 i = d->unk_C4;
        if (i != -1 && D_L27_001DED1C_003A02B8[i].state != 0xFE && D_L27_001DED1C_003A02B8[i].state != 0xFD &&
            D_L27_001DED1C_003A02B8[i].pvar->unk_4A0 > 0) {
            a = D_L27_001DED1C_003A02B8[d->unk_118].pos;
            guise_talker_walk_to(&D_L27_001DED1C_003A02B8[i],
                fast_atan2_us(((AquatosMoby *)hero_us.body_moby)->pos.x - D_L27_001DED1C_003A02B8[d->unk_118].pos.x,
                              ((AquatosMoby *)hero_us.body_moby)->pos.y - D_L27_001DED1C_003A02B8[d->unk_118].pos.y), &a, 0);
        }
    }
    D_L27_001DED1C_003A02B8[d->unk_E0].pvar->unk_0C = D_L27_001DED1C_003A02B8[d->unk_118].pvar->unk_00;

    if (D_L27_001DED1C_003A02B8[d->unk_E4].pvar->unk_0C == 0) {
        s32 i = d->unk_CC;
        if (i != -1 && D_L27_001DED1C_003A02B8[i].state != 0xFE && D_L27_001DED1C_003A02B8[i].state != 0xFD &&
            D_L27_001DED1C_003A02B8[i].pvar->unk_4A0 > 0) {
            a = D_L27_001DED1C_003A02B8[d->unk_11C].pos;
            guise_talker_walk_to(&D_L27_001DED1C_003A02B8[i],
                fast_atan2_us(((AquatosMoby *)hero_us.body_moby)->pos.x - D_L27_001DED1C_003A02B8[d->unk_11C].pos.x,
                              ((AquatosMoby *)hero_us.body_moby)->pos.y - D_L27_001DED1C_003A02B8[d->unk_11C].pos.y), &a, 0);
        }
    }
    D_L27_001DED1C_003A02B8[d->unk_E4].pvar->unk_0C = D_L27_001DED1C_003A02B8[d->unk_11C].pvar->unk_00;

    if (D_L27_001DED1C_003A02B8[d->unk_E8].pvar->unk_0C == 0) {
        s32 i = d->unk_D4;
        if (i != -1 && D_L27_001DED1C_003A02B8[i].state != 0xFE && D_L27_001DED1C_003A02B8[i].state != 0xFD &&
            D_L27_001DED1C_003A02B8[i].pvar->unk_4A0 > 0) {
            a = D_L27_001DED1C_003A02B8[d->unk_120].pos;
            guise_talker_walk_to(&D_L27_001DED1C_003A02B8[i],
                fast_atan2_us(((AquatosMoby *)hero_us.body_moby)->pos.x - D_L27_001DED1C_003A02B8[d->unk_120].pos.x,
                              ((AquatosMoby *)hero_us.body_moby)->pos.y - D_L27_001DED1C_003A02B8[d->unk_120].pos.y), &a, 0);
        }
    }
    D_L27_001DED1C_003A02B8[d->unk_E8].pvar->unk_0C = D_L27_001DED1C_003A02B8[d->unk_120].pvar->unk_00;
    D_L27_001DED1C_003A02B8[d->unk_F4].pvar->unk_0C = D_L27_001DED1C_003A02B8[d->unk_124].pvar->unk_00;
    D_L27_001DED1C_003A02B8[d->unk_F8].pvar->unk_0C = 1;
    D_L27_001DED1C_003A02B8[d->unk_FC].pvar->unk_0C = D_L27_001DED1C_003A02B8[d->unk_128].pvar->unk_00;

    if (d->unk_74 == 0) {
        if (d->moby_index3 != -1 && D_L27_001DED1C_003A02B8[d->moby_index3].state != 0xFE &&
            D_L27_001DED1C_003A02B8[d->moby_index3].state != 0xFD && D_L27_001DED1C_003A02B8[d->moby_index3].pvar->unk_4A0 > 0) {
            m = &D_L27_001DED1C_003A02B8[d->moby_index4];
            if (hero_us.state != 0x74 && hero_us.state != 0x58) {
                if (((AquatosHeroBodyClass *)hero_us.body_moby)->oclass == 0x1A4E) {
                    hero_change_state_aquatos_base_us(0x58, 0);
                } else {
                    hero_change_state_aquatos_base_us(0x74, 0);
                }
                enter_state_32_if_flagged(&D_L27_001DED1C_003A02B8[d->moby_index3]);
                camera_scripted_set(0, D_L27_001E1600_003A02B8, D_L27_001E1600_003A02B8 + 0x10, 0, 0, 0);
                camera_scripted_set_position(0, &D_L27_001DEE00_003A02B8[d->cuboid_index3].position);
                d->frames = 0;
                o0 = &D_L27_001DED1C_003A02B8[d->moby_index];
                o4 = &D_L27_001DED1C_003A02B8[d->moby_index2];
                *(vu0_q *)&o0->pos = *(vu0_q *)&D_L27_001DEE00_003A02B8[d->cuboid_index2].position;
                o0->rotation = D_L27_001DEE00_003A02B8[d->cuboid_index2].rotation;
                moby_anim_blend_us(o0, 0x14, 0, 5);
                a.x = -fast_cos_us(o0->rotation.z);
                a.y = -fast_sin_us(o0->rotation.z);
                a.z = 0;
                a.w = 1.0f;
                vec_add_ab(&o4->pos, &o0->pos, &a);
                o4->rotation = o0->rotation;
            }
            if (moby_is_triggered(&D_L27_001DED1C_003A02B8[d->moby_index3]) != 0) {
                x = d->frames + 1.0f;
                d->frames = x;
                t = x / 300.0f;
                u = t > 1.0f ? 1.0f : t;
                a = d->unk_80;
                a.z = a.z + -15.0f;
                b = d->unk_80;
                vec_sub_ba(&c, &b, &a);
                vec_scale_us(&c, &c, u);
                vec_add_ab(&m->pos, &c, &a);
                refresh_moby_spatial_bounds_from_basis_us(m);
                {
                s32 i = d->sound;
                if (i == -1 || ((struct SoundSlot *)(sound_slots_base_us + (i << 7)))->owner != m ||
                    ((struct SoundSlot *)(sound_slots_base_us + (i << 7)))->state == 0) {
                    d->sound = moby_play_sound_us(0, 4, m);
                }
                }
                if (u >= 1.0f) {
                    s32 i;
                    d->unk_74 = 1;
                    i = d->sound;
                    if (i != -1) {
                        g = (struct SoundSlot *)(sound_slots_base_us + (i << 7));
                        if (g->owner == m && g->state != 0) sound_stop_us(i);
                    }
                    d->sound = -1;
                }
            }
            a.x = 0;
            a.y = -fast_atan2_us(vec_distance_xy_us(&D_L27_001DEE00_003A02B8[d->cuboid_index3].position, &m->pos),
                                 m->pos.z - D_L27_001DEE00_003A02B8[d->cuboid_index3].position.z);
            a.z = fast_atan2_us(m->pos.x - D_L27_001DEE00_003A02B8[d->cuboid_index3].position.x,
                                m->pos.y - D_L27_001DEE00_003A02B8[d->cuboid_index3].position.y);
            camera_scripted_set_angles(0, &a);
        }
    }
    if (D_L27_001DED1C_003A02B8[d->unk_A0].pvar->unk_00 == 0) {
        if (d->moby_index5 != -1 && D_L27_001DED1C_003A02B8[d->moby_index5].state != 0xFE &&
            D_L27_001DED1C_003A02B8[d->moby_index5].state != 0xFD && D_L27_001DED1C_003A02B8[d->moby_index5].pvar->unk_4A0 > 0) {
            if (moby_is_triggered(&D_L27_001DED1C_003A02B8[d->moby_index5]) == 0) {
                enter_state_32_if_flagged(&D_L27_001DED1C_003A02B8[d->moby_index5]);
            } else {
                D_L27_001DED1C_003A02B8[d->unk_A0].pvar->unk_00 = 1;
            }
        }
    }
    if (d->unk_74 != 0) {
        if (self->state == 5) {
            progress_flag_set(d->flag);
            D_L27_001DED1C_003A02B8[d->moby_index4].pos = d->unk_80;
            moby_set_state(self, 6, 2);
        }
    }
    if (point_in_cuboid_us(&hero_us.pos, d->cuboid_index, 0) != 0) {
        progress_flag_set(d->flag2);
        moby_set_state(self, 3, 0);
    }
}
/* localdecomp:end func_L27_003A02B8 */
