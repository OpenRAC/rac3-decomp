#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/mp_radar_update.h"
#include "structs/mp_hero.h"
#include "structs/shared_camera_records.h"
#include "structs/shared_hero_records.h"
#include "structs/ui_types.h"
#include "structs/moby.h"
#include "structs/gameplay_types.h"

/* localdecomp:start func_L39_005E16D8 */
#include "vu0.h"

__asm__(".extern D_L39_00241120, 16");
extern s32 *mp_local_player_count;
__asm__(".extern D_L39_00241130, 16");
extern f32 mp_radar_aspect_by_player_count[4] __attribute__((section(".sdata")));
extern f32 mp_radar_y_scale_by_player_count[];
extern u8 hero_value_decode_table[];
__asm__(".extern D_L39_0024CE20, 32");
extern u8 *mp_player_objects[1];
__asm__(".extern D_L39_002462A8, 16");
__asm__(".extern D_L39_002462A9, 16");
__asm__(".extern D_L39_002462AA, 16");
extern TeamColourByte team_colour_table_mp;
extern TeamColourByte team_colour_table_green_mp;
extern TeamColourByte team_colour_table_blue_mp;
__asm__(".extern D_001D8240_sda, 4");
__asm__(".extern D_001D8244_sda, 4");
__asm__(".extern D_L39_0024C4F8, 4");
__asm__(".extern D_001D8248_sda, 4");
__asm__(".extern D_001D8258_sda, 4");
extern f32 mp_radar_blip_height_scale;
extern f32 D_001D8244_sda;
extern s32 mp_radar_timer[4] __attribute__((section(".sdata")));
extern u8 mp_radar_expired[4] __attribute__((section(".sdata")));
extern f32 mp_radar_center_x;

extern s32 gui_context_index(void);
extern void mp_l39_match_hud_update(void);
extern s32 gui_element_set_position(s32, f32, f32);
extern s32 gui_element_set_size(s32, f32, f32);
extern s32 gui_model_set_frame(s32, f32);
extern s32 gui_element_set_flags(s32, s32, s32);
extern s32 gui_screen_get_state_mp(s32);
extern s32 mp_radar_screen_get(s32);
extern struct MpHero *hero_local_get(s32);
extern f32 angle_add(f32, f32);
extern void mat3_from_euler_vu0(void *, void *);
extern void vec3_cross(void *, void *, void *);
extern void vec_set_length(void *, void *, f32);
extern void matrix_multiply(void *, void *, void *);
extern void matrix_invert_rotation(void *, void *);
extern f32 lensq_cc2e8(void *);
extern f32 vec3_dot(void *, void *);
extern void vec_scale(void *, void *, f32);
extern f32 vec_length(void *);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern s32 gui_element_set_colour(s32, s32);
extern f32 mp_radar_blip_heading(void *);
extern f32 angle_sub(f32, f32);
extern s32 gui_element_set_rotation(s32, f32);


/* Update callback of the multiplayer radar: runs its visibility timer and places a blip for each
   nearby hero (within 35 units), colored by team, faded with distance and turned to the hero's
   heading. */
void mp_radar_update(void) {
    vu0_v4 up;
    vu0_v4 ang;
    vu0_v4 rotation[3];
    vu0_v4 fwd;
    vu0_v4 cam;
    vu0_v4 pos;
    s32 context;
    s32 i;
    s32 blip_id;
    struct MpHero *ratchet;
    struct MpHero *other;
    f32 camera_yaw;
    f32 range_fraction;
    f32 distance;
    f32 dot;
    f32 heading;
    f32 screen_y;
    s32 alpha;

    context = gui_context_index();
    mp_l39_match_hud_update();
    mp_radar_blip_height_scale = mp_radar_aspect_by_player_count[*mp_local_player_count - 1];
    D_001D8244_sda = mp_radar_y_scale_by_player_count[*mp_local_player_count - 1];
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
    if (mp_radar_timer[context] != 0) {
        mp_radar_timer[context]--;
    } else {
        gui_element_set_flags(0x30000, 1, 0);
        mp_radar_expired[context] = 1;
    }
    if (mp_radar_expired[context] != 0) {
        return;
    }
    if (gui_screen_get_state_mp(mp_radar_screen_get(0)) != 1) {
        return;
    }
    mp_radar_center_x = 0.865f;
    screen_y = 0.83f;
    if (*mp_local_player_count >= 3) {
        screen_y = 0.93f;
    }
    gui_element_set_position(0x30001, mp_radar_center_x, screen_y * D_001D8244_sda);
    gui_element_set_position(0x30002, mp_radar_center_x, screen_y * D_001D8244_sda);
    gui_element_set_position(0x30003, mp_radar_center_x, screen_y * D_001D8244_sda);
    gui_element_set_size(0x30001, 1.75f, 1.75f);
    gui_element_set_size(0x30002, 1.75f, 1.75f);
    gui_element_set_size(0x30003, 1.75f, 1.75f);
    for (i = 0x30004; i <= 0x3000B; i++) {
        gui_element_set_size(i, 0.03f, mp_radar_blip_height_scale * 0.03f);
        gui_element_set_flags(i, 1, 0);
    }
    ratchet = hero_local_get(context);
    camera_yaw = angle_add(((struct HeroCameraRecord *)ratchet->own_camera)->unk_10.z, -1.5707964f);
    qzero(&ang);
    ang.z = -1.5707964f;
    mat3_from_euler_vu0(rotation, &ang);
    up = ratchet->body_moby->matrix[2];
    pos = up;
    cam = ((struct HeroCameraRecord *)ratchet->own_camera)->cam;
    vec3_cross(&fwd, &cam, &pos);
    vec_set_length(&fwd, &fwd, 1.0f);
    matrix_multiply(&fwd, &fwd, rotation);
    matrix_invert_rotation(&fwd, &fwd);
    blip_id = 0x30004;
    for (i = 0; i < 8; i++) {
        other = mp_player_objects[i];
        if (other == 0) {
            continue;
        }
        if (other->team != ratchet->team) {
            MpRadarDecodeBuffer buf;
            u32 r;
            u8 *q = other->state_type;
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
                    *dd++ = hero_value_decode_table[mm + ((k + j) & 7) * 255];
                }
                a = buf.w[0] ^ (u32)q;
                buf.w[0] = a;
                buf.w[1] ^= a;
                r = buf.w[1];
            }
            /* Heroes of other teams whose encoded value is 3 get no blip. */
            if ((r ^ 3) == 0) {
                continue;
            }
        }
        {
        vu0_v4 dir;
        vu0_v4 proj;
        vu0_v4 blip_offset;
        vec_sub_ab(&dir, &other->position, &ratchet->position);
        distance = lensq_cc2e8(&dir);
        if (1225.0f < distance) {
            continue;
        }
        distance = sqrt_asm(distance);
        range_fraction = distance * 0.028571429f;
        alpha = (u8)((s32)((1.0f - range_fraction) * 96.0f) + 32);
        dot = vec3_dot(&dir, &up);
        vec_scale(&proj, &up, dot);
        vec_sub_ab(&dir, &dir, &proj);
        distance = vec_length(&dir);
        if (35.0f < distance) {
            distance = 35.0f;
        } else if (distance < 4.5f) {
            distance = 4.5f;
        }
        range_fraction = distance * 0.028571429f;
        vec_rotate_by_matrix(&dir, &dir, &fwd);
        vec_set_length(&blip_offset, &dir, range_fraction * 0.085f);
        blip_offset.y *= mp_radar_blip_height_scale;
        {
            u8 *q = other->state_type;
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
                    *dd++ = hero_value_decode_table[mm + ((k + j) & 7) * 255];
                }
                a = buf2.w[0] ^ (u32)q;
                buf2.w[0] = a;
                buf2.w[1] ^= a;
                r = buf2.w[1];
            }
            s = (r == 0x14);
            t = other->team * 3;
            gui_element_set_colour(blip_id, (alpha << 24) | ((team_colour_table_blue_mp.v[t] >> s) << 16) |
                                         ((team_colour_table_green_mp.v[t] >> s) << 8) | (team_colour_table_mp.v[t] >> s));
        }
        if (other->vehicle == 0) {
            heading = mp_radar_blip_heading(other->body_moby);
        } else {
            heading = mp_radar_blip_heading(((struct CameraVehicle *)other->vehicle)->moby);
        }
        heading = angle_sub(heading, camera_yaw);
        screen_y = 0.83f;
        if (*mp_local_player_count >= 3) {
            screen_y = 0.93f;
        }
        gui_element_set_flags(blip_id, 1, 1);
        gui_element_set_position(blip_id, mp_radar_center_x + blip_offset.x, screen_y * D_001D8244_sda + blip_offset.y);
        gui_element_set_rotation(blip_id, heading);
        blip_id++;
        }
    }
}
/* localdecomp:end func_L39_005E16D8 */
