#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l39_00241128.h"
#include "names/variants/levels/shared/render/held_10a5_draw.h"
#include "pvars/shared_render.h"
#include "structs/levels_records.h"
#include "structs/moby.h"
#include "structs/mp_hero.h"
#include "structs/shared_render_records.h"
#include "vu0.h"
#include "structs/hero_types.h"

/* declared by functions of L39_00537998.c, which this file was cut from */
extern void spinning_decals_draw_mp(struct Held10a5Vars *, u8 *, void *, s32, f32);
extern u8 *mp_moby_instances;
extern void vec_set_length(void *, void *, f32);

/* declared by functions of L39_0053C2A0.c, which this file was cut from */
extern f32 vec3_dot(void *, void *);

/* localdecomp:start func_L39_0053CEC0 */
typedef struct {
    /* 0x00 */ u8 b[8];
} S8_0053CEC0;
extern S8_0053CEC0 held_10a5_marker_slope_color __attribute__((section(".data")));
extern void gravity_up_mp(struct MpHero *, struct Held10a5Vars *, f32 *);
extern s32 hero_ammo_mp(struct MpHero *, s32);
extern void moby_point_position(struct Moby *, s32, u8 *);
extern f32 angle_add(f32, f32);
extern void fx_billboard(u8 *, s32, s32, s32, f32, f32, f32);
extern f32 rand_angle_mp(void);

/* Draw callback of the held weapon of class 0x10A5: draws the landing marker (in another color
   when the surface does not face up) and, while the weapon is out, the layered glows at its tip. */
void held_10a5_draw(struct Moby *moby) {
    f32 up[4];
    S8_0053CEC0 colour;
    u8 tip[16];
    struct Held10a5Vars *pvars;
    struct MpHero *player;
    struct CameraVehicleRecord *r;

    if (moby == 0) {
        return;
    }
    if (moby->oclass != 4261) {
        return;
    }
    if (moby->state == 254) {
        return;
    }
    if (moby->state == 253) {
        return;
    }
    pvars = moby->pvar;
    if (pvars == 0) {
        return;
    }
    player = pvars->player;
    gravity_up_mp(player, pvars, up);
    if (vec3_dot(pvars->normal, up) <= 0.9f) {
        pvars->unk_48 = 0;
    } else {
        pvars->unk_48 = 1;
    }
    colour = held_10a5_marker_slope_color;
    if (pvars->unk_44 != 0 && player->is_local != 0) {
        if (pvars->unk_48 != 0) {
            spinning_decals_draw_mp(pvars, pvars->normal, 0, 1, 1.0f);
        } else {
            spinning_decals_draw_mp(pvars, pvars->normal, &colour, 1, 1.0f);
        }
    }
    if (hero_ammo_mp(player, -1) == 0) {
        return;
    }
    r = (struct CameraVehicleRecord *)player->body_moby;
    if (r == 0) {
        return;
    }
    if (((r->unk_34 ^ 1) & 1) == 0) {
        return;
    }
    if (player->unk_2488 != 0) {
        return;
    }
    moby_point_position(moby, 1, tip);
    pvars->angle = angle_add(pvars->angle, DEG_TO_RAD(1.0f));
    fx_billboard(tip, 57, 0x50505050, 1, 0.25f, 0.0f, angle_add(pvars->angle * 2.5f, 0.0f));
    fx_billboard(tip, 42, 0x307F2040, 1, 0.25f, 0.0f, angle_add(-pvars->angle * 1.5f, 0.0f));
    fx_billboard(tip, 44, 0x307F2040, 1, 0.25f, 0.0f, angle_add(pvars->angle, 0.0f));
    fx_billboard(tip, 49, 0x30FF7F00, 1, 0.18f, 0.0f, pvars->angle * 0.5f);
    fx_billboard(tip, 49, 0x30FF7F, 1, 0.18f, 0.0f, pvars->angle * -0.5f);
    fx_billboard(tip, 47, 0x607F7F7F, 1, 0.06f, 0.0f, rand_angle_mp());
}
/* localdecomp:end func_L39_0053CEC0 */

/* localdecomp:start func_L39_0053D1C0 */
extern f32 vec_length(void *);

/* Fills the fire message of the class 0x10A5 weapon moby: two sequence bytes from the local
   player, and when message[3] is 8 also the throw velocity, limited to length 0.4. */
void held_10a5_fire_message_fill(struct Moby *moby, struct Held10a5FireMessageFillMessage *message) {
    struct Held10a5Vars *pvars = moby->pvar;
    struct Held10a5FirePlayer *player = pvars->player;
    s32 d;
    s32 e;
    struct Held10a5FireVelocity *velocity;
    f32 *out_velocity;

    if (player != 0 && player->unk_1A14 != 0) {
        e = player->unk_44EE;
        d = player->unk_44ED;
        if (e == 3) {
            d += 2;
        } else {
            d += 1;
        }
        d = d % 256;
        e = (e + 1) % 4;
        message->unk_08 = (d << 8) | e;
        if (message->unk_03 == 8) {
            velocity = &pvars->velocity_x;
            if (0.40000004f < vec_length(velocity)) {
                vec_set_length(velocity, velocity, 0.40000004f);
            }
            out_velocity = (f32 *)(message->unk_18);
            out_velocity[0] = pvars->velocity_x;
            out_velocity[1] = velocity->unk_00.y;
            out_velocity[2] = velocity->unk_00.z;
        }
    }
}
/* localdecomp:end func_L39_0053D1C0 */

/* localdecomp:start func_L39_0053D2C0 */

extern s32 mp_current_mode;
__asm__(".extern D_L39_00241128, 16");
extern s32 non_flat_gravity_mp;

extern void moby_set_colour(struct Moby *, s32, s32, s32);
extern void camera_look_up_reset(s32);
extern void moby_gravity_up(void *, void *, s32);
extern void matrix_align_to_down(void *, void *, s32);
extern s32 class_9bb_call_first_handler(void *, void *, void *, s32, s32);
extern s32 sphere_in_view_mp(void *, s32, f32);
extern void draw_callback_add(void (*)(void *), void *);
extern void linked_hidden_object_axis_rings_draw(void *);
extern void linked_hidden_object_ring_draw(void *);

/* Update of a placed object that may be tied to another moby (index at pvars +0x3C): while that
   moby is alive it is hidden with collision off, and it comes back once that moby is gone.
   Classes 0x323, 0x19C4 and 0x2F6 turn slowly; when in view it queues its draw callback. */
void linked_hidden_object_update_mp(struct Moby *moby) {
    struct LinkedHiddenObject3Vars *pvars;
    u8 *linked;
    s32 i;
    s32 linked_index;
    u16 flags;
    GatlingVec4 v;
    s32 link_index;
    u8 *link;
    pvars = moby->pvar;
    if (mp_current_mode == 2) {
        return;
    }
    switch (moby->state) {
    case 0:
        flags = moby->mode_flags | 0x1000;
        moby->mode_flags = flags;
        if (pvars->flag_index != -1 ||
            !((linked_index = pvars->linked_index) == -1 || (linked = mp_moby_instances + linked_index * 256) == 0 || linked[0x20] == 0xFE || linked[0x20] == 0xFD)) {
            moby->update_dist = 0xFF;
            moby->mode_flags = flags | 0x41;
            moby->state = 2;
        } else {
            moby_set_colour(moby, 0xC0, 0xC0, 0xC0);
            for (i = 0; i < 4; i++) {
                camera_look_up_reset(i);
            }
            if (non_flat_gravity_mp != 0) {
                moby->mode_flags |= 0x100;
                moby_gravity_up(moby, &v, 1);
                matrix_align_to_down(moby->matrix, &v, 0);
            }
            moby->state = 1;
        }
        break;
    case 1:
        if (moby->oclass == 0x323 || moby->oclass == 0x19C4 || moby->oclass == 0x2F6) {
            moby->rotation.z = angle_add(moby->rotation.z, 0.062831856f);
        }
        break;
    case 2:
        link_index = pvars->linked_index;
        if (link_index != -1) {
            link = mp_moby_instances + link_index * 256;
            if (link == 0 || link[0x20] == 0xFE || link[0x20] == 0xFD) {
                moby->mode_flags = (moby->mode_flags | 0x1000) & 0xFFBE;
                class_9bb_call_first_handler(moby, &moby->position, &moby->rotation, 0, 0);
                pvars->flag_index = -1;
                moby->state = 0;
            }
        }
        break;
    }
    v.q = *(vu0_q *)&moby->position;
    v.f[3] = 2.0f;
    if (sphere_in_view_mp(&v, 0, 64.0f) > 0) {
        if (moby->oclass != 0x2F6) {
            draw_callback_add(linked_hidden_object_axis_rings_draw, moby);
        } else {
            draw_callback_add(linked_hidden_object_ring_draw, moby);
        }
    }
}
/* localdecomp:end func_L39_0053D2C0 */
