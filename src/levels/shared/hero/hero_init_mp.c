#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "structs/levels_records.h"
#include "structs/moby.h"
#include "structs/mp_hero.h"
#include "structs/shared_camera_records.h"
#include "vu0.h"
#include "structs/globals_movie.h"
#include "structs/hero_types.h"

/* localdecomp:start func_L39_0063A888 */


extern vu0_q coll_hit_point_mp;

extern struct MpPlayerSettings mp_player_settings;
extern void hero_joint_springs_init_mp(void *);
extern void moby_set_guber(void *, void *);
extern void mat3_from_euler_vu0(void *, void *);
extern void vec_set_length(void *, void *, f32);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern void hero_l39_ground_probe_mp(void *);
extern void hero_moby_sync_mp(struct MpHero *);
extern void hero_anim_snap_mp(void *, s32, s32);
extern s32 rand_int_mp(s32, s32);
extern void fps_cam_init(void *, void *, f32, f32, u8 *);
extern void mp_auto_aim_search();
extern void gadget_events_init(void *, void *);


/* Initializes a multiplayer hero for player id: binds his moby (obj, or the current one), puts
   it at the position and rotation snapped to the ground, sets up collision, camera, joint
   springs and sound handles, and fills in the default values. */
void hero_init_mp(struct MpHero *ratchet, struct Moby *moby, void *position, void *rotation, s32 player_index) {
    s32 item_ids[6];
    vu0_v4 top;
    vu0_v4 bottom;
    vu0_q va, vb, vc;
    struct CameraVehicleRecord *m;
    s32 i;
    vu0_v4 *top_ptr = &top;
    vu0_v4 *bottom_ptr = &bottom;
    struct FpsCamCamState2 *cam_state;
    u8 *eye;
    u8 *ctl;
    s16 *ids;
    s32 *sound_handles;

    for (i = 0; i < 6; i++) {
        item_ids[i] = ((HeroInitMpUnk478Entry *)(&ratchet->item_in_hand))[i].unk_00;
    }
    if (moby == 0) {
        moby = ratchet->body_moby;
    }
    ids = &ratchet->unk_1DAE[2];
    sound_handles = (s32 *)&ratchet->unk_23D0[48];
    cam_state = &ratchet->look_cam_matrix;
    eye = &ratchet->position;
    ctl = ratchet->owned_items;
    ((MpHeroInitVTable *)ratchet->vtable)->unk_20(ratchet);
    ratchet->player_index = player_index;
    hero_joint_springs_init_mp(ratchet);
    for (i = 0; i < 6; i++) {
        item_ids[i] = ((HeroInitMpUnk478Entry *)(&ratchet->item_in_hand))[i].unk_00;
    }
    ratchet->body_moby = moby;
    moby->mode_flags |= 8;
    moby_set_guber(ratchet, moby);
    *(vu0_q *)&ratchet->body_moby->position = *(vu0_q *)position;
    *(vu0_q *)&ratchet->body_moby->rotation = *(vu0_q *)rotation;
    *(vu0_q *)&ratchet->position = *(vu0_q *)position;
    *(vu0_q *)&ratchet->rotation = *(vu0_q *)rotation;
    m = (struct CameraVehicleRecord *)ratchet->body_moby;
    mat3_from_euler_vu0(&m->unk_C0, (u8 *)m + 0xF0);
    vec_set_length(bottom_ptr, &ratchet->body_moby->matrix[2], -3.0f);
    vec_set_length(top_ptr, &ratchet->body_moby->matrix[2], 1.0f);
    __asm__("lqc2 %0, %1" : "=j"(vc) : "m"(*(vu0_v4 *)&ratchet->position));
    __asm__("lqc2 %0, %1" : "=j"(va) : "m"(top));
    __asm__("vadd.xyz %0, %1, %2" : "=j"(va) : "j"(va), "j"(vc));
    __asm__("sqc2 %1, %0" : "=m"(top) : "j"(va) : "memory");
    __asm__("lqc2 %0, %1" : "=j"(vb) : "m"(bottom));
    __asm__("vadd.xyz %0, %1, %2" : "=j"(vb) : "j"(vb), "j"(vc));
    __asm__("sqc2 %1, %0" : "=m"(bottom) : "j"(vb));
    if (coll_line(top_ptr, bottom_ptr, 2, ratchet->body_moby, 0)) {
        *(vu0_q *)&ratchet->position = coll_hit_point_mp;
    }
    ratchet->body_moby->mode_flags |= 2;
    ratchet->unk_424 = ratchet->body_moby;
    hero_l39_ground_probe_mp(ratchet);
    hero_moby_sync_mp(ratchet);
    hero_anim_snap_mp(ratchet, 0, 0);
    ratchet->team_2502 = -1;
    for (i = 0; i < 2; i++) {
        ids[i] = -1;
    }
    if (ratchet->unk_18D0 == 0) {
        ratchet->unk_18D0 = 1;
    }
    for (i = 0; i < 9; i++) {
        sound_handles[i] = -1;
    }
    ratchet->unk_2478 = 2.125f;
    ratchet->unk_247C = 1.25f;
    ratchet->idle_look_timer = rand_int_mp(0x96, 0xFA);
    ratchet->unk_24AC = 0;
    ratchet->idle_look_rate = 0.007f;
    ratchet->idle_look_damping = 0.3f;
    ratchet->unk_FA0 = 1.16f;
    ratchet->jump_height_override = 37.0f;
    ratchet->pull_length = 13.0f;
    ratchet->unk_24B4 = 11;
    fps_cam_init(cam_state, eye, ratchet->rotation.z, 0.0f, ratchet->unk_424);
    ratchet->look_eye_height = 1.15f;
    if (ratchet->is_local != 0) {
        ratchet->unk_1288 = &ratchet->aim_matrix_x;
        ratchet->unk_128C = ratchet->unk_1130;
    } else {
        ratchet->unk_1288 = &ratchet->matrix_x;
        ratchet->unk_128C = &ratchet->inverse_matrix;
    }
    ratchet->look_cam_flags |= 1;
    ratchet->unk_1284 = mp_auto_aim_search;
    ratchet->unk_12CC = ratchet->local_player;
    ratchet->unk_12D8 = ratchet->player_index;
    ratchet->unk_12D0 = ratchet;
    if (mp_player_settings.time[ratchet->player_index] == 1) {
        ratchet->look_cam_offset.x = -6.0f;
        ratchet->look_cam_offset_len = 6.0f;
        *(s32 *)&ratchet->look_cam_offset.z = 0;
    }
    ratchet->unk_24D8 = -1;
    gadget_events_init(ctl, ratchet);
    ratchet->unk_2480 = 1;
    ratchet->unk_2510 = 4;
    ratchet->unk_2512 = 15;
    ratchet->unk_250B = 0xFF;
}
/* localdecomp:end func_L39_0063A888 */
