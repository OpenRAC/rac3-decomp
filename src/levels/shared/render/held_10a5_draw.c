#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l39_00241128.h"
#include "names/variants/levels/shared/render/held_10a5_draw.h"

/* declared by functions of L39_00537998.c, which this file was cut from */
extern void spinning_decals_draw_mp(u8 *, u8 *, void *, s32, f32);
extern u8 *mp_moby_instances;
extern void vec_set_length(void *, void *, f32);

/* declared by functions of L39_0053C2A0.c, which this file was cut from */
extern void vec_set_length(void *, void *, f32);
extern f32 vec3_dot(void *, void *);

/* localdecomp:start func_L39_0053CEC0 */
typedef struct { u8 b[8]; } S8_0053CEC0;
extern S8_0053CEC0 held_10a5_marker_slope_color __attribute__((section(".data")));
extern void gravity_up_mp(u8 *, u8 *, f32 *);
extern f32 vec3_dot(void *, void *);
extern void spinning_decals_draw_mp(u8 *, u8 *, void *, s32, f32);
extern s32 hero_ammo_mp(u8 *, s32);
extern void moby_point_position(u8 *, s32, u8 *);
extern f32 angle_add(f32, f32);
extern void fx_billboard(u8 *, s32, s32, s32, f32, f32, f32);
extern f32 rand_angle_mp(void);

/* Draw callback of the held weapon of class 0x10A5: draws the landing marker (in another color
   when the surface does not face up) and, while the weapon is out, the layered glows at its tip. */
void held_10a5_draw(u8 *moby) {
    f32 up[4];
    S8_0053CEC0 colour;
    u8 tip[16];
    u8 *pvars;
    u8 *player;
    u8 *r;

    if (moby == 0) {
        return;
    }
    if (*(s16 *)(moby + 170) != 4261) {
        return;
    }
    if (moby[32] == 254) {
        return;
    }
    if (moby[32] == 253) {
        return;
    }
    pvars = *(u8 **)(moby + 104);
    if (pvars == 0) {
        return;
    }
    player = *(u8 **)(pvars + 80);
    gravity_up_mp(player, pvars, up);
    if (vec3_dot(pvars + 16, up) <= 0.9f) {
        *(s32 *)(pvars + 72) = 0;
    } else {
        *(s32 *)(pvars + 72) = 1;
    }
    colour = held_10a5_marker_slope_color;
    if (*(s32 *)(pvars + 68) != 0 && player[6676] != 0) {
        if (*(s32 *)(pvars + 72) != 0) {
            spinning_decals_draw_mp(pvars, pvars + 16, 0, 1, 1.0f);
        } else {
            spinning_decals_draw_mp(pvars, pvars + 16, &colour, 1, 1.0f);
        }
    }
    if (hero_ammo_mp(player, -1) == 0) {
        return;
    }
    r = *(u8 **)(player + 9508);
    if (r == 0) {
        return;
    }
    if (((r[52] ^ 1) & 1) == 0) {
        return;
    }
    if (*(s16 *)(player + 9352) != 0) {
        return;
    }
    moby_point_position(moby, 1, tip);
    *(f32 *)(pvars + 84) = angle_add(*(f32 *)(pvars + 84), 0.01745329238f);
    fx_billboard(tip, 57, 0x50505050, 1, 0.25f, 0.0f, angle_add(*(f32 *)(pvars + 84) * 2.5f, 0.0f));
    fx_billboard(tip, 42, 0x307F2040, 1, 0.25f, 0.0f, angle_add(-*(f32 *)(pvars + 84) * 1.5f, 0.0f));
    fx_billboard(tip, 44, 0x307F2040, 1, 0.25f, 0.0f, angle_add(*(f32 *)(pvars + 84), 0.0f));
    fx_billboard(tip, 49, 0x30FF7F00, 1, 0.18f, 0.0f, *(f32 *)(pvars + 84) * 0.5f);
    fx_billboard(tip, 49, 0x30FF7F, 1, 0.18f, 0.0f, *(f32 *)(pvars + 84) * -0.5f);
    fx_billboard(tip, 47, 0x607F7F7F, 1, 0.06f, 0.0f, rand_angle_mp());
}
/* localdecomp:end func_L39_0053CEC0 */

/* localdecomp:start func_L39_0053D1C0 */
extern f32 vec_length(void *);
extern void vec_set_length(void *, void *, f32);

/* Fills the fire message of the class 0x10A5 weapon moby: two sequence bytes from the local
   player, and when message[3] is 8 also the throw velocity, limited to length 0.4. */
void held_10a5_fire_message_fill(u8 *moby, u8 *message) {
    u8 *pvars = *(u8 **)(moby + 104);
    u8 *player = *(u8 **)(pvars + 80);
    s32 d;
    s32 e;
    f32 *velocity;
    f32 *out_velocity;

    if (player != 0 && player[0x1A14] != 0) {
        e = player[0x44EE];
        d = player[0x44ED];
        if (e == 3) {
            d += 2;
        } else {
            d += 1;
        }
        d = d % 256;
        e = (e + 1) % 4;
        *(s32 *)(message + 8) = (d << 8) | e;
        if (message[3] == 8) {
            velocity = (f32 *)(pvars + 32);
            if (0.40000004f < vec_length(velocity)) {
                vec_set_length(velocity, velocity, 0.40000004f);
            }
            out_velocity = (f32 *)(message + 24);
            out_velocity[0] = *(f32 *)(pvars + 32);
            out_velocity[1] = velocity[1];
            out_velocity[2] = velocity[2];
        }
    }
}
/* localdecomp:end func_L39_0053D1C0 */

/* localdecomp:start func_L39_0053D2C0 */
typedef int U128_0053D2C0 __attribute__((mode(TI)));
typedef union { U128_0053D2C0 q; f32 f[4]; } Vec4_0053D2C0;

extern s32 mp_current_mode;
__asm__(".extern D_L39_00241128, 16");
extern u8 *mp_moby_instances;
extern s32 non_flat_gravity_mp;

extern void moby_set_colour(u8 *, s32, s32, s32);
extern void camera_look_up_reset(s32);
extern void moby_gravity_up(void *, void *, s32);
extern void matrix_align_to_down(void *, void *, s32);
extern f32 angle_add(f32, f32);
extern s32 class_9bb_call_first_handler(void *, void *, void *, s32, s32);
extern s32 sphere_in_view_mp(void *, s32, f32);
extern void draw_callback_add(void (*)(void *), void *);
extern void linked_hidden_object_axis_rings_draw(void *);
extern void linked_hidden_object_ring_draw(void *);

/* Update of a placed object that may be tied to another moby (index at pvars +0x3C): while that
   moby is alive it is hidden with collision off, and it comes back once that moby is gone.
   Classes 0x323, 0x19C4 and 0x2F6 turn slowly; when in view it queues its draw callback. */
void linked_hidden_object_update_mp(u8 *moby) {
    u8 *pvars;
    u8 *linked;
    s32 i;
    s32 linked_index;
    u16 flags;
    Vec4_0053D2C0 v;
    s32 link_index;
    u8 *link;
    pvars = *(u8 **)(moby + 0x68);
    if (mp_current_mode == 2) {
        return;
    }
    switch (moby[0x20]) {
    case 0:
        flags = *(u16 *)(moby + 0x34) | 0x1000;
        *(u16 *)(moby + 0x34) = flags;
        if (*(s32 *)(pvars + 0x30) != -1 ||
            !((linked_index = *(s32 *)(pvars + 0x3C)) == -1 || (linked = mp_moby_instances + linked_index * 256) == 0 || linked[0x20] == 0xFE || linked[0x20] == 0xFD)) {
            moby[0x30] = 0xFF;
            *(u16 *)(moby + 0x34) = flags | 0x41;
            moby[0x20] = 2;
        } else {
            moby_set_colour(moby, 0xC0, 0xC0, 0xC0);
            for (i = 0; i < 4; i++) {
                camera_look_up_reset(i);
            }
            if (non_flat_gravity_mp != 0) {
                *(u16 *)(moby + 0x34) |= 0x100;
                moby_gravity_up(moby, &v, 1);
                matrix_align_to_down(moby + 0xC0, &v, 0);
            }
            moby[0x20] = 1;
        }
        break;
    case 1:
        if (*(s16 *)(moby + 0xAA) == 0x323 || *(s16 *)(moby + 0xAA) == 0x19C4 || *(s16 *)(moby + 0xAA) == 0x2F6) {
            *(f32 *)(moby + 0xF8) = angle_add(*(f32 *)(moby + 0xF8), 0.062831856f);
        }
        break;
    case 2:
        link_index = *(s32 *)(pvars + 0x3C);
        if (link_index != -1) {
            link = mp_moby_instances + link_index * 256;
            if (link == 0 || link[0x20] == 0xFE || link[0x20] == 0xFD) {
                *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x1000) & 0xFFBE;
                class_9bb_call_first_handler(moby, moby + 0x10, moby + 0xF0, 0, 0);
                *(s32 *)(pvars + 0x30) = -1;
                moby[0x20] = 0;
            }
        }
        break;
    }
    v.q = *(U128_0053D2C0 *)(moby + 0x10);
    v.f[3] = 2.0f;
    if (sphere_in_view_mp(&v, 0, 64.0f) > 0) {
        if (*(s16 *)(moby + 0xAA) != 0x2F6) {
            draw_callback_add(linked_hidden_object_axis_rings_draw, moby);
        } else {
            draw_callback_add(linked_hidden_object_ring_draw, moby);
        }
    }
}
/* localdecomp:end func_L39_0053D2C0 */
