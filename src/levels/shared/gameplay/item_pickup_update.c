#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_04.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/item_pickup_update.h"
#include "vu0.h"

/* localdecomp:start func_L04_003F56F8 */
typedef struct {
    u8 pad0[0x10];
    vu0_q pos;
    u8 state;
    u8 pad21[0x24 - 0x21];
    u8 *pclass;
    u8 pad28[0x2C - 0x28];
    f32 scale;
    u8 pad30;
    u8 f31;
    u8 pad32[0x34 - 0x32];
    u16 flags;
    u8 pad36[0x42 - 0x36];
    u8 f42;
    u8 f43;
    u8 pad44[0x48 - 0x44];
    f32 f48;
    u8 pad4C[0x60 - 0x4C];
    u8 f60;
    u8 pad61[0x68 - 0x61];
    void *vars;
    u8 pad6C[0xAA - 0x6C];
    s16 oClass;
    u8 padAC[0xB0 - 0xAC];
    u8 fB0;
    u8 padB1[0xF0 - 0xB1];
    vu0_q rot;
} ItemPickupMoby;

typedef struct {
    vu0_q pos;
    f32 f10;
    u8 pad14[0x1C - 0x14];
    s16 timer;
    u8 item;
    u8 f1F;
} ItemPickupVars;

typedef struct {
    u8 pad0[0x76];
    s16 f76;
    u8 pad78[0x98 - 0x78];
    s16 f98;
    u8 pad9A[0x9E - 0x9A];
    s16 f9E;
} ItemPickupStreamStatus;

extern u8 hero[];
extern u8 hero_position[];
extern u8 item_owned_flags[];
extern u8 progress_flags[][16];
extern s32 level_current;
extern ItemPickupStreamStatus sound_stream_state_003F56F8;
typedef struct {
    s32 f0;
    s32 f4;
} ItemPickupSceneFlags;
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
extern u8 item_pickup_hero_in_range(u8 *);
extern void item_pickup_start(u8 *);
extern void stream_voice_play_preloaded(void);
extern void item_pickup_camera_update(u8 *);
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
void item_pickup_update(ItemPickupMoby *moby) {
    ItemPickupVars *pvars = moby->vars;
    s32 class_id;
    u8 *hero_data;

    if (moby->state == 0) {
        switch (moby->oClass) {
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
        class_id = moby->oClass;
        if (class_id != 0x1F4B) {
            moby_set_class(moby, 0x1F4B);
            moby_class_change(moby, class_id, 0x1F4B);
            moby->flags &= ~0x40;
            moby->f48 = 1.0f;
        }
        pvars->pos = moby->pos;
        pvars->f10 = ((f32 *)&moby->rot)[2];
        ((f32 *)&moby->rot)[1] = -1.5707964f;
        ((f32 *)&moby->pos)[2] += 1.0f;
        moby->scale = *(f32 *)(moby->pclass + 0x24) * 3.0f;
        if (pvars->f1F != 0) {
            moby->f31 = 0;
            moby->flags |= 1;
            moby_set_state(moby, 1, -1);
        } else {
            moby_set_state(moby, 2, -1);
        }
    }
    switch (moby->state) {
    case 1:
        if (moby_is_triggered(moby) == 0) {
            if (moby->fB0 == 0xFF) {
                return;
            }
            if (!(progress_flags[level_current][moby->fB0] & 0x80)) {
                return;
            }
        }
        if (moby->fB0 != 0xFF) {
            progress_flag_set(moby->fB0);
        }
        moby->f31 = 1;
        moby->flags &= ~1;
        moby_set_state(moby, 2, -1);
        break;
    case 2:
        if (item_owned_flags[pvars->item] != 0) {
            moby_remove(moby);
            return;
        }
        ((f32 *)&moby->rot)[0] = angle_add(((f32 *)&moby->rot)[0], 0.0837758109f);
        if (item_pickup_hero_in_range((u8 *)moby)) {
            item_pickup_start((u8 *)moby);
        }
        break;
    case 3:
        if (sound_stream_state_003F56F8.f76 == 0 && sound_stream_state_003F56F8.f9E == 3 && sound_stream_state_003F56F8.f98 < 7000) {
            stream_voice_play_preloaded();
        }
        hero_data = hero;
        *(s16 *)(hero_data + 0x1DC) = 3;
        D_L04_001DFB34.f4 = 1;
        item_pickup_camera_update((u8 *)moby);
        moby->pos = *(vu0_q *)(hero_data + 0x80);
        moby->rot = *(vu0_q *)(hero_data + 0x90);
        if (*(s32 *)(hero_data + 0xC08) & 2) {
            hero_anim_set(0, 0, 25.0f);
        }
        if (moby->f42 != 1) {
            return;
        }
        if (!(moby->f60 & 2)) {
            return;
        }
        if (moby->f43 != 0) {
            moby_anim_blend(moby, 0, 0, 0);
        }
        moby->f31 = 0;
        moby->flags |= 1;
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
extern u8 hero[];
extern s32 point_in_cuboid(void *, s32, s32);
extern f32 vec_distance_squared(void *, void *);

/* Tests whether the grounded hero has reached the pickup: inside the cuboid at pvar +0x14, or
   else within the radius at +0x18. */
u8 item_pickup_hero_in_range(u8 *moby) {
    u8 *hero_data = hero;
    u8 *pvars = *(u8 **)(moby + 0x68);
    s32 cuboid;

    if (*(s32 *)(hero_data + 0x360) == 0) {
        return 0;
    }
    cuboid = *(s32 *)(pvars + 0x14);
    if (cuboid != -1) {
        return point_in_cuboid(hero_data + 0x80, cuboid, 0);
    }
    return vec_distance_squared(moby + 0x10, hero_data + 0x80) < *(f32 *)(pvars + 0x18) * *(f32 *)(pvars + 0x18);
}
/* localdecomp:end func_L04_003F5AF8 */

/* localdecomp:start func_L04_003F5B78 */
typedef int u128_003F5B78 __attribute__((mode(TI)));
typedef struct { u8 pad[0x24]; s32 i24; u8 pad28[0x6C - 0x28]; s32 i6C; u8 pad70[0x94 - 0x70]; s32 i94; } ItemPickupVoiceStatus;
extern u8 mirror_mode_enabled;
extern s32 item_presentation_active_003F5B78;
extern ItemPickupVoiceStatus sound_stream_state;
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern f32 angle_add(f32, f32);
extern f32 angle_sub(f32, f32);
extern void fade_to_black(s32);
extern void hero_restore_character(s32);
extern void hero_teleport_003F5B78(void *, void *, s32, s32);
extern void camera_scripted_set(s32, void *, void *, s32, s32, s32);
extern void camera_scripted_set_position_003F5B78(s32, void *);
extern void camera_scripted_set_angles_003F5B78(s32, void *);
extern void moby_anim_blend(void *, s32, s32, s32);
extern void hero_anim_set_003F5B78(s32, s32, f32);
extern void stream_voice_request(s32, s32);
extern void moby_set_state_003F5B78(void *, s32, s32);

/* Starts the pickup scene: fades, moves the hero and camera to spots beside the pickup, moves
   the pickup to the hero, and requests a voice line. */
void item_pickup_start(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 hero_pos[4];
    f32 hero_angles[4];
    f32 camera_pos[4];
    f32 camera_angles[4];
    u8 *hero_data;
    *(f32 *)(moby + 0x2C) = (*(f32 **)(moby + 0x24))[0x24/4];
    hero_pos[0] = fast_cos(*(f32 *)(pvars + 0x10)) * 2.5f;
    hero_pos[1] = fast_sin(*(f32 *)(pvars + 0x10)) * 2.5f;
    hero_pos[2] = 0.0f;
    vec_add_ab(hero_pos, hero_pos, pvars);
    qzero(hero_angles);
    hero_angles[2] = angle_add(*(f32 *)(pvars + 0x10), 3.1415927f);
    fade_to_black(8);
    hero_data = hero;
    if (hero_data[0x25E4] == 3) {
        hero_restore_character(0);
    }
    hero_teleport_003F5B78(hero_pos, hero_angles, 0x74, 0);
    camera_pos[0] = fast_cos(*(f32 *)(pvars + 0x10)) * 1.25f;
    camera_pos[1] = fast_sin(*(f32 *)(pvars + 0x10)) * 1.25f;
    camera_pos[2] = 0.0f;
    camera_pos[0] = camera_pos[0] + fast_cos(angle_add(*(f32 *)(pvars + 0x10), 1.5707964f)) * 4.0f;
    camera_pos[1] = camera_pos[1] + fast_sin(angle_add(*(f32 *)(pvars + 0x10), 1.5707964f)) * 4.0f;
    vec_add_ab(camera_pos, camera_pos, pvars);
    camera_pos[2] = camera_pos[2] + 1.0f;
    qzero(camera_angles);
    camera_angles[2] = angle_sub(*(f32 *)(pvars + 0x10), 1.5707964f);
    camera_scripted_set(0, camera_pos, camera_angles, 1, 0, 0);
    camera_scripted_set_position_003F5B78(0, camera_pos);
    camera_scripted_set_angles_003F5B78(0, camera_angles);
    *(u128_003F5B78 *)(moby + 0x10) = *(u128_003F5B78 *)(hero_data + 0x80);
    *(u128_003F5B78 *)(moby + 0xF0) = *(u128_003F5B78 *)(hero_data + 0x90);
    if (moby[0x43] != 1) {
        moby_anim_blend(moby, 1, 0, 0);
    }
    hero_anim_set_003F5B78(0x66, 0, 0.0f);
    if (mirror_mode_enabled != 0) {
        *(u16 *)(moby + 0x34) |= 0x8000;
    }
    hero_data[0x25F0] = 1;
    item_presentation_active_003F5B78 = 1;
    *(s16 *)(pvars + 0x1C) = 0x32;
    if (sound_stream_state.i6C == 0) {
        if (sound_stream_state.i24 == -1 && sound_stream_state.i94 == 0) {
            stream_voice_request(0xEB8, 0);
        }
    }
    moby_set_state_003F5B78(moby, 3, -1);
}
/* localdecomp:end func_L04_003F5B78 */

/* localdecomp:start func_L04_003F5E38 */
extern f32 moby_anim_frame_number(void *);
extern f32 angle_add(f32, f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern void camera_scripted_set_position(s32, void *);
extern void camera_scripted_set_angles(s32, void *);
extern u8 hero[];

/* Places the scripted camera 5 units from the hero and 1 up, facing back at him, sweeping around
   him as the moby's animation runs from frame 0 to 170. */
void item_pickup_camera_update(u8 *moby) {
    vu0_v4 camera_pos;
    vu0_v4 camera_angles;
    f32 progress;
    f32 frame;
    f32 yaw;
    u8 *hero_data;

    if (moby[0x42] == 1) {
        frame = moby_anim_frame_number(moby);
    } else {
        frame = 170.0f;
    }
    progress = frame / 170.0f;
    hero_data = hero;
    yaw = angle_add(progress * 0.69813168f - 0.34906584f, *(f32 *)(hero_data + 0x98));
    camera_pos.x = fast_cos(yaw) * 5.0f;
    camera_pos.y = fast_sin(yaw) * 5.0f;
    camera_pos.z = 0.0f;
    vec_add_ba(&camera_pos, &camera_pos, hero_data + 0x80);
    camera_pos.z += 1.0f;
    qzero(&camera_angles);
    camera_angles.z = angle_add(yaw, 3.14159012f);
    camera_angles.y = progress * -0.17f;
    camera_scripted_set_position(0, &camera_pos);
    camera_scripted_set_angles(0, &camera_angles);
}
/* localdecomp:end func_L04_003F5E38 */
