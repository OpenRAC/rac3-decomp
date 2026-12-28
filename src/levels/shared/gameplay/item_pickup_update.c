#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_04.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/item_pickup_update.h"
#include "pvars/shared_gameplay.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/gameplay_types.h"
#include "structs/stream.h"

/* localdecomp:start func_L04_003F56F8 */


extern struct Hero hero;
extern u8 hero_position[];
extern u8 item_owned_flags[];
extern u8 progress_flags[][16];
extern s32 level_current;
extern StreamState sound_stream_state_003F56F8;
__asm__(".extern D_L04_001DFB34, 16");
extern ItemPickupSceneFlags D_L04_001DFB34;
extern s32 item_presentation_active;
extern void moby_set_class(void *, s32);
extern s32 moby_class_change(void *, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern s32 moby_is_triggered(void *);
extern void progress_flag_set(s32);
extern void moby_remove(void *);
extern f32 angle_add(f32, f32);
extern u8 item_pickup_hero_in_range(struct Moby *);
extern void item_pickup_start(struct Moby *);
extern void stream_voice_play_preloaded(void);
extern void item_pickup_camera_update(struct Moby *);
extern void hero_anim_set(s32, s32, f32);
extern void moby_anim_blend(void *, s32, s32, s32);
extern s32 timer_tick_short(void *);
extern void hero_item_grant(s32);
extern void objectives_refresh_all(void);
extern void message_show_from_table(s32, s32);
extern void hero_teleport(void *, void *, s32, s32);
extern void camera_end_current(s32, s32);
extern void autosave_request(s32, s32);

/* Update for a collectible that gives an item, chosen by class (0x1F4B to 0x1F4F). It hovers
   until the hero reaches it, plays a short pickup scene, then grants the item and shows its
   message. Removes itself if the item is already owned. */
void item_pickup_update(struct Moby *moby) {
    ItemPickupUpdateItemPickupVars *pvars = moby->pvar;
    s32 class_id;
    struct Hero *hero_data;

    if (moby->state == 0) {
        switch (moby->oclass) {
        case 0x1F4B:
            pvars->item = 0x21;
            break;
        case 0x1F4C:
            pvars->item = 0x1F;
            break;
        case 0x1F4D:
            pvars->item = 0x22;
            break;
        case 0x1F4E:
            pvars->item = 0x20;
            break;
        case 0x1F4F:
            pvars->item = 0x23;
            break;
        default:
            pvars->item = 0xFF;
            break;
        }
        if (pvars->item == 0xFF || *(item_owned_flags + pvars->item) != 0) {
            moby_remove(moby);
            return;
        }
        class_id = moby->oclass;
        if (class_id != 0x1F4B) {
            moby_set_class(moby, 0x1F4B);
            moby_class_change(moby, class_id, 0x1F4B);
            moby->mode_flags &= ~0x40;
            moby->anim_speed = 1.0f;
        }
        pvars->pos = *(vu0_q *)&moby->position;
        pvars->unk_10 = ((f32 *)&*(vu0_q *)&moby->rotation)[2];
        ((f32 *)&*(vu0_q *)&moby->rotation)[1] = -1.5707964f;
        ((f32 *)&*(vu0_q *)&moby->position)[2] += 1.0f;
        moby->scale = ((struct MobyClass *)*(u8 **)&moby->pclass)->scale * 3.0f;
        if (pvars->unk_1F != 0) {
            moby->in_view = 0;
            moby->mode_flags |= 1;
            moby_set_state(moby, 1, -1);
        } else {
            moby_set_state(moby, 2, -1);
        }
    }
    switch (moby->state) {
    case 1:
        if (moby_is_triggered(moby) == 0) {
            if (moby->mission == 0xFF) {
                return;
            }
            if (!(progress_flags[level_current][moby->mission] & 0x80)) {
                return;
            }
        }
        if (moby->mission != 0xFF) {
            progress_flag_set(moby->mission);
        }
        moby->in_view = 1;
        moby->mode_flags &= ~1;
        moby_set_state(moby, 2, -1);
        break;
    case 2:
        if (item_owned_flags[pvars->item] != 0) {
            moby_remove(moby);
            return;
        }
        ((f32 *)&*(vu0_q *)&moby->rotation)[0] = angle_add(((f32 *)&*(vu0_q *)&moby->rotation)[0], 0.0837758109f);
        if (item_pickup_hero_in_range(moby)) {
            item_pickup_start(moby);
        }
        break;
    case 3:
        if (sound_stream_state_003F56F8.channels[1].state == 0 && sound_stream_state_003F56F8.channels[2].state == 3 && sound_stream_state_003F56F8.channels[2].track < 7000) {
            stream_voice_play_preloaded();
        }
        hero_data = &hero;
        hero_data->invulnerable_frames = 3;
        D_L04_001DFB34.unk_04 = 1;
        item_pickup_camera_update(moby);
        *(vu0_q *)&moby->position = *(vu0_q *)&hero_data->pos;
        *(vu0_q *)&moby->rotation = *(vu0_q *)&hero_data->rot;
        if (hero_data->anim_flags & 2) {
            hero_anim_set(0, 0, 25.0f);
        }
        if (moby->prev_seq != 1) {
            return;
        }
        if (!(moby->anim_flags & 2)) {
            return;
        }
        if (moby->cur_seq != 0) {
            moby_anim_blend(moby, 0, 0, 0);
        }
        moby->in_view = 0;
        moby->mode_flags |= 1;
        moby_set_state(moby, 4, -1);
        break;
    case 4:
        if (timer_tick_short(&pvars->timer) == 0) {
            return;
        }
        if (pvars->item != 0xFF) {
            hero_item_grant(pvars->item);
            objectives_refresh_all();
            message_show_from_table(pvars->item, 0);
        }
        item_presentation_active = 0;
        hero_teleport(hero_position, hero_position + 0x10, 0, 0);
        camera_end_current(0, 0);
        autosave_request(0, -1);
        moby_remove(moby);
        break;
    }
}
/* localdecomp:end func_L04_003F56F8 */

/* localdecomp:start func_L04_003F5AF8 */
extern s32 point_in_cuboid(void *, s32, s32);
extern f32 vec_distance_squared(void *, void *);

/*
 * Tests whether the grounded hero has reached the pickup: inside the cuboid at pvar +0x14, or else
 * within the radius.
 */
u8 item_pickup_hero_in_range(struct Moby *moby) {
    struct Hero *hero_data = &hero;
    struct ItemPickupHeroInRangeVars *pvars = moby->pvar;
    s32 cuboid;

    if (hero_data->ground_frames == 0) {
        return 0;
    }
    cuboid = pvars->cuboid;
    if (cuboid != -1) {
        return point_in_cuboid(&hero_data->pos, cuboid, 0);
    }
    return vec_distance_squared(&moby->position, &hero_data->pos) < pvars->unk_18 * pvars->unk_18;
}
/* localdecomp:end func_L04_003F5AF8 */

/* localdecomp:start func_L04_003F5B78 */
extern u8 mirror_mode_enabled;
extern s32 item_presentation_active_003F5B78;
extern StreamState sound_stream_state;
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern f32 angle_sub(f32, f32);
extern void fade_to_black(s32);
extern void hero_restore_character(s32);
extern void hero_teleport_003F5B78(void *, void *, s32, s32);
extern void camera_scripted_set(s32, void *, void *, s32, s32, s32);
extern void camera_scripted_set_position_003F5B78(s32, void *);
extern void camera_scripted_set_angles_003F5B78(s32, void *);
extern void hero_anim_set_003F5B78(s32, s32, f32);
extern void stream_voice_request(s32, s32);
extern void moby_set_state_003F5B78(void *, s32, s32);

/* Starts the pickup scene: fades, moves the hero and camera to spots beside the pickup, moves
   the pickup to the hero, and requests a voice line. */
void item_pickup_start(struct Moby *moby) {
    struct ItemPickupVars *pvars = moby->pvar;
    f32 hero_pos[4];
    f32 hero_angles[4];
    f32 camera_pos[4];
    f32 camera_angles[4];
    struct Hero *hero_data;
    moby->scale = moby->pclass->scale;
    hero_pos[0] = fast_cos(pvars->angle) * 2.5f;
    hero_pos[1] = fast_sin(pvars->angle) * 2.5f;
    hero_pos[2] = 0.0f;
    vec_add_ab(hero_pos, hero_pos, pvars);
    qzero(hero_angles);
    hero_angles[2] = angle_add(pvars->angle, 3.1415927f);
    fade_to_black(8);
    hero_data = &hero;
    if (hero_data->body_kind == 3) {
        hero_restore_character(0);
    }
    hero_teleport_003F5B78(hero_pos, hero_angles, 0x74, 0);
    camera_pos[0] = fast_cos(pvars->angle) * 1.25f;
    camera_pos[1] = fast_sin(pvars->angle) * 1.25f;
    camera_pos[2] = 0.0f;
    camera_pos[0] = camera_pos[0] + fast_cos(angle_add(pvars->angle, 1.5707964f)) * 4.0f;
    camera_pos[1] = camera_pos[1] + fast_sin(angle_add(pvars->angle, 1.5707964f)) * 4.0f;
    vec_add_ab(camera_pos, camera_pos, pvars);
    camera_pos[2] = camera_pos[2] + 1.0f;
    qzero(camera_angles);
    camera_angles[2] = angle_sub(pvars->angle, 1.5707964f);
    camera_scripted_set(0, camera_pos, camera_angles, 1, 0, 0);
    camera_scripted_set_position_003F5B78(0, camera_pos);
    camera_scripted_set_angles_003F5B78(0, camera_angles);
    moby->position = hero_data->pos;
    moby->rotation = hero_data->rot;
    if (moby->cur_seq != 1) {
        moby_anim_blend(moby, 1, 0, 0);
    }
    hero_anim_set_003F5B78(0x66, 0, 0.0f);
    if (mirror_mode_enabled != 0) {
        moby->mode_flags |= 0x8000;
    }
    hero_data->no_hold = 1;
    item_presentation_active_003F5B78 = 1;
    pvars->unk_1C = 0x32;
    if (sound_stream_state.channels[1].handle == 0) {
        if (sound_stream_state.voice_request == -1 && sound_stream_state.channels[2].handle == 0) {
            stream_voice_request(0xEB8, 0);
        }
    }
    moby_set_state_003F5B78(moby, 3, -1);
}
/* localdecomp:end func_L04_003F5B78 */

/* localdecomp:start func_L04_003F5E38 */
extern f32 moby_anim_frame_number(void *);
extern void camera_scripted_set_position(s32, void *);
extern void camera_scripted_set_angles(s32, void *);

/* Places the scripted camera 5 units from the hero and 1 up, facing back at him, sweeping around
   him as the moby's animation runs from frame 0 to 170. */
void item_pickup_camera_update(struct Moby *moby) {
    vu0_v4 camera_pos;
    vu0_v4 camera_angles;
    f32 progress;
    f32 frame;
    f32 yaw;
    struct Hero *hero_data;

    if (moby->prev_seq == 1) {
        frame = moby_anim_frame_number(moby);
    } else {
        frame = 170.0f;
    }
    progress = frame / 170.0f;
    hero_data = &hero;
    yaw = angle_add(progress * DEG_TO_RAD(40.0f) - DEG_TO_RAD(20.0f), hero_data->rot.z);
    camera_pos.x = fast_cos(yaw) * 5.0f;
    camera_pos.y = fast_sin(yaw) * 5.0f;
    camera_pos.z = 0.0f;
    vec_add_ba(&camera_pos, &camera_pos, &hero_data->pos);
    camera_pos.z += 1.0f;
    qzero(&camera_angles);
    camera_angles.z = angle_add(yaw, 3.14159012f);
    camera_angles.y = progress * -0.17f;
    camera_scripted_set_position(0, &camera_pos);
    camera_scripted_set_angles(0, &camera_angles);
}
/* localdecomp:end func_L04_003F5E38 */
