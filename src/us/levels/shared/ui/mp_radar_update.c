#include "common.h"
#include "version.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/mp_hero.h"
#include "structs/shared_camera_records.h"
#include "structs/shared_hero_records.h"
#include "structs/ui_types.h"
#include "structs/moby.h"
#include "structs/gameplay_types.h"

/* localdecomp:start func_L39_005DF130 */
#include "vu0.h"

__asm__(".extern D_L39_002412A0, 16");
extern s32 *mp_local_player_count_us;
__asm__(".extern D_L39_002412B0, 16");
extern f32 mp_radar_aspect_by_player_count_us[4] __attribute__((section(".sdata")));
extern f32 mp_radar_y_scale_by_player_count_us[];
extern u8 hero_value_decode_table_us[];
__asm__(".extern D_L39_0024CF20, 32");
extern u8 *mp_player_objects_us[1];
__asm__(".extern D_L39_00246428, 16");
__asm__(".extern D_L39_00246429, 16");
__asm__(".extern D_L39_0024642A, 16");
extern TeamColourByte team_colour_table_mp_us;
extern TeamColourByte team_colour_table_green_mp_us;
extern TeamColourByte team_colour_table_blue_mp_us;
__asm__(".extern D_001D81F8_sda, 4");
__asm__(".extern D_001D81FC_sda, 4");
__asm__(".extern D_L39_0024C5F8, 4");
__asm__(".extern D_001D8200_sda_005DF130, 4");
__asm__(".extern D_001D8210_sda, 4");
extern f32 D_001D81F8_sda;
extern f32 D_001D81FC_sda;
extern s32 D_001D8200_sda_005DF130[4] __attribute__((section(".sdata")));
extern u8 D_001D8210_sda[4] __attribute__((section(".sdata")));
extern f32 mp_radar_center_x_us;

extern s32 gui_context_index(void);
extern void mp_l39_match_hud_update_us(void);
extern s32 gui_element_set_position(s32, f32, f32);
extern s32 gui_element_set_size(s32, f32, f32);
extern s32 gui_model_set_frame(s32, f32);
extern s32 gui_element_set_flags(s32, s32, s32);
extern s32 gui_screen_get_state_mp(s32);
extern s32 mp_radar_screen_get(s32);
extern struct MpHero *hero_local_get_us(s32);
extern f32 angle_add_us(f32, f32);
extern void mat3_from_euler_vu0_us(void *, void *);
extern void vec3_cross_us(void *, void *, void *);
extern void vec_set_length_us(void *, void *, f32);
extern void matrix_multiply_us(void *, void *, void *);
extern void matrix_invert_rotation(void *, void *);
extern f32 lensq_cc2e8(void *);
extern f32 vec3_dot_us(void *, void *);
extern void vec_scale_us(void *, void *, f32);
extern f32 vec_length_us(void *);
extern void vec_rotate_by_matrix_us(void *, void *, void *);
extern s32 gui_element_set_colour(s32, s32);
extern f32 mp_radar_blip_heading(void *);
extern f32 angle_sub_us(f32, f32);
extern s32 gui_element_set_rotation(s32, f32);


/* Update callback of the multiplayer radar: runs its visibility timer and places a blip for each
   nearby hero (within 35 units), colored by team, faded with distance and turned to the hero's
   heading. */
void mp_radar_update_us(void) {
    vu0_v4 pos0;
    vu0_v4 ang;
    vu0_v4 m[3];
    vu0_v4 fwd;
    vu0_v4 cam;
    vu0_v4 pos;
    s32 me;
    s32 i;
    s32 label;
    struct MpHero *p;
    struct MpHero *e;
    f32 yaw;
    f32 dist;
    f32 len;
    f32 dot;
    f32 rot;
    f32 sc;
    s32 alpha;

    me = gui_context_index();
    mp_l39_match_hud_update_us();
    D_001D81F8_sda = mp_radar_aspect_by_player_count_us[*mp_local_player_count_us - 1];
    D_001D81FC_sda = mp_radar_y_scale_by_player_count_us[*mp_local_player_count_us - 1];
    gui_element_set_position(0x3000F, 0.925f, 0.095f);
    gui_element_set_position(0x3000D, 0.5f, 0.5f);
    gui_element_set_position(0x3000E, 0.5f, 0.5f);
    gui_element_set_position(0x30011, 0.875f, 0.095f);
    gui_element_set_position(0x30010, 0.875f, 0.06999999f);
    gui_element_set_size(0x3000D, 1.0f, 1.0f);
    gui_element_set_size(0x3000E, 1.0f, 1.0f);
    gui_element_set_size(0x3000F, 0.06f, 0.06f);
    gui_model_set_frame(0x3000D, 1.0f);
    gui_model_set_frame(0x3000E, 1.0f);
    if (D_001D8200_sda_005DF130[me] != 0) {
        D_001D8200_sda_005DF130[me]--;
    } else {
        gui_element_set_flags(0x30000, 1, 0);
        D_001D8210_sda[me] = 1;
    }
    if (D_001D8210_sda[me] != 0) {
        return;
    }
    if (gui_screen_get_state_mp(mp_radar_screen_get(0)) != 1) {
        return;
    }
#ifdef VERSION_ASIA
    mp_radar_center_x_us = 0.865f;
#else
    if (*mp_local_player_count_us >= 3 && (me == 0 || me == 2)) {
        mp_radar_center_x_us = 0.135f;
    } else {
        mp_radar_center_x_us = 0.865f;
    }
#endif
    sc = 0.83f;
    if (*mp_local_player_count_us >= 3) {
        sc = 0.93f;
    }
    gui_element_set_position(0x30001, mp_radar_center_x_us, sc * D_001D81FC_sda);
    gui_element_set_position(0x30002, mp_radar_center_x_us, sc * D_001D81FC_sda);
    gui_element_set_position(0x30003, mp_radar_center_x_us, sc * D_001D81FC_sda);
    gui_element_set_size(0x30001, 1.75f, 1.75f);
    gui_element_set_size(0x30002, 1.75f, 1.75f);
    gui_element_set_size(0x30003, 1.75f, 1.75f);
    for (i = 0x30004; i <= 0x3000B; i++) {
        gui_element_set_size(i, 0.03f, D_001D81F8_sda * 0.03f);
        gui_element_set_flags(i, 1, 0);
    }
    p = hero_local_get_us(me);
    yaw = angle_add_us(((struct HeroCameraRecord *)p->own_camera)->unk_10.z, -DEG_TO_RAD(90.0f));
    qzero(&ang);
    ang.z = -DEG_TO_RAD(90.0f);
    mat3_from_euler_vu0_us(m, &ang);
    pos0 = p->body_moby->matrix[2];
    pos = pos0;
    cam = ((struct HeroCameraRecord *)p->own_camera)->cam;
    vec3_cross_us(&fwd, &cam, &pos);
    vec_set_length_us(&fwd, &fwd, 1.0f);
    matrix_multiply_us(&fwd, &fwd, m);
    matrix_invert_rotation(&fwd, &fwd);
    label = 0x30004;
    for (i = 0; i < 8; i++) {
        e = mp_player_objects_us[i];
        if (e == 0) {
            continue;
        }
        if (e->team != p->team) {
            MpRadarDecodeBuffer buf;
            u32 r;
            u8 *q = e->state_type;
            if (*q == 0) {
                r = 0;
            } else {
                s32 n = *q;
                s32 k = ((u32)q - n) & 7;
                s32 mm = n + 1;
                s32 j;
                u8 *dd = buf.b;
                u32 a;
                for (j = 0; j < 40; j += 5) {
                    *dd++ = hero_value_decode_table_us[mm + ((k + j) & 7) * 255];
                }
                a = buf.w[0] ^ (u32)q;
                buf.w[0] = a;
                buf.w[1] ^= a;
                r = buf.w[1];
            }
            if ((r ^ 3) == 0) {
                continue;
            }
        }
        {
        vu0_v4 dir;
        vu0_v4 proj;
        vu0_v4 ofs;
        vec_sub_ab(&dir, &e->position, &p->position);
        len = lensq_cc2e8(&dir);
        if (1225.0f < len) {
            continue;
        }
        len = sqrt_asm(len);
        dist = len * 0.028571429f;
        alpha = (u8)((s32)((1.0f - dist) * 96.0f) + 32);
        dot = vec3_dot_us(&dir, &pos0);
        vec_scale_us(&proj, &pos0, dot);
        vec_sub_ab(&dir, &dir, &proj);
        len = vec_length_us(&dir);
        if (35.0f < len) {
            len = 35.0f;
        } else if (len < 4.5f) {
            len = 4.5f;
        }
        dist = len * 0.028571429f;
        vec_rotate_by_matrix_us(&dir, &dir, &fwd);
        vec_set_length_us(&ofs, &dir, dist * 0.085f);
        ofs.y *= D_001D81F8_sda;
        {
            u8 *q = e->state_type;
            s32 t;
            s32 s;
            MpRadarDecodeBuffer buf2;
            u32 r;
            if (*q == 0) {
                r = 0;
            } else {
                s32 n = *q;
                s32 k = ((u32)q - n) & 7;
                s32 mm = n + 1;
                s32 j;
                u8 *dd = buf2.b;
                u32 a;
                for (j = 0; j < 40; j += 5) {
                    *dd++ = hero_value_decode_table_us[mm + ((k + j) & 7) * 255];
                }
                a = buf2.w[0] ^ (u32)q;
                buf2.w[0] = a;
                buf2.w[1] ^= a;
                r = buf2.w[1];
            }
            s = (r == 0x14);
            t = e->team * 3;
            gui_element_set_colour(label, (alpha << 24) | ((team_colour_table_blue_mp_us.v[t] >> s) << 16) |
                                         ((team_colour_table_green_mp_us.v[t] >> s) << 8) | (team_colour_table_mp_us.v[t] >> s));
        }
        if (e->vehicle == 0) {
            rot = mp_radar_blip_heading(e->body_moby);
        } else {
            rot = mp_radar_blip_heading(((struct CameraVehicle *)e->vehicle)->moby);
        }
        rot = angle_sub_us(rot, yaw);
        sc = 0.83f;
        if (*mp_local_player_count_us >= 3) {
            sc = 0.93f;
        }
        gui_element_set_flags(label, 1, 1);
        gui_element_set_position(label, mp_radar_center_x_us + ofs.x, sc * D_001D81FC_sda + ofs.y);
        gui_element_set_rotation(label, rot);
        label++;
        }
    }
}
/* localdecomp:end func_L39_005DF130 */
