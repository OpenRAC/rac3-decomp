#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_04.h"
#include "names/levels/shared.h"
#include "pvars/marcadia.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/gameplay_types.h"
#include "structs/stream.h"

/* localdecomp:start func_L04_003E36B8 */
extern struct Hero hero;
extern u8 mirror_mode_enabled;
extern s32 item_presentation_active;
extern StreamState sound_stream_state;
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern f32 angle_add(f32, f32);
extern f32 angle_sub(f32, f32);
extern void fade_to_black(s32);
extern void hero_restore_character(s32);
extern void hero_teleport(void *, void *, s32, s32);
extern void camera_scripted_set(s32, void *, void *, s32, s32, s32);
extern void camera_scripted_set_position(s32, void *);
extern void camera_scripted_set_angles(s32, void *);
extern void moby_anim_blend(void *, s32, s32, s32);
extern void hero_anim_set(s32, s32, f32);
extern void stream_voice_request(s32, s32);
extern void moby_set_state(void *, s32, s32);

/* Starts the item presentation: stands the hero 2.5 units from the pickup facing it, sets up the
   scripted camera to one side, puts the pickup at the hero in its presentation sequence, starts
   the hero's animation and a voice stream if none is playing, and switches to state 2. */
void item_presentation_start(struct Moby *moby) {
    struct ItemPresentationVars *pvars = moby->pvar;
    f32 stand_point[4];
    f32 stand_rotation[4];
    f32 camera_point[4];
    f32 camera_rotation[4];
    struct Hero *hero_data;

    moby->scale = moby->pclass->scale;
    stand_point[0] = fast_cos(pvars->angle) * 2.5f;
    stand_point[1] = fast_sin(pvars->angle) * 2.5f;
    stand_point[2] = 0.0f;
    vec_add_ab(stand_point, stand_point, pvars);
    qzero(stand_rotation);
    stand_rotation[2] = angle_add(pvars->angle, 3.1415927f);
    fade_to_black(8);
    hero_data = &hero;
    if (hero_data->body_kind == 3) {
        hero_restore_character(0);
    }
    hero_teleport(stand_point, stand_rotation, 0x74, 0);
    camera_point[0] = fast_cos(pvars->angle) * 1.25f;
    camera_point[1] = fast_sin(pvars->angle) * 1.25f;
    camera_point[2] = 0.0f;
    camera_point[0] = camera_point[0] + fast_cos(angle_add(pvars->angle, 1.5707964f)) * 4.0f;
    camera_point[1] = camera_point[1] + fast_sin(angle_add(pvars->angle, 1.5707964f)) * 4.0f;
    vec_add_ab(camera_point, camera_point, pvars);
    camera_point[2] = camera_point[2] + 1.0f;
    qzero(camera_rotation);
    camera_rotation[2] = angle_sub(pvars->angle, 1.5707964f);
    camera_scripted_set(0, camera_point, camera_rotation, 1, 0, 0);
    camera_scripted_set_position(0, camera_point);
    camera_scripted_set_angles(0, camera_rotation);
    moby->position = hero_data->pos;
    moby->rotation = hero_data->rot;
    if (moby->cur_seq != 1) {
        moby_anim_blend(moby, 1, 2, 0);
    }
    hero_anim_set(0x66, 0, 0.0f);
    if (mirror_mode_enabled != 0) {
        moby->mode_flags |= 0x8000;
    }
    hero_data->no_hold = 1;
    item_presentation_active = 1;
    pvars->timer = 0x32;
    if (sound_stream_state.channels[1].handle == 0) {
        if (sound_stream_state.voice_request == -1 && sound_stream_state.channels[2].handle == 0) {
            stream_voice_request(0xEB8, 0);
        }
    }
    moby_set_state(moby, 2, -1);
}
/* localdecomp:end func_L04_003E36B8 */
