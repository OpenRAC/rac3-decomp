#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/shared_camera_records.h"
#include "structs/shared_hero_records.h"
#include "vu0.h"
#include "structs/moby.h"
#include "structs/globals_movie.h"
#include "structs/hero_types.h"

/* NTSC-U version of `hero_init_mp`: 60 Hz timer range (180-300 frames against 150-250). */
/* localdecomp:start func_L39_00638040 */


extern vu0_q coll_hit_point_mp_us;

extern struct MpPlayerSettings mp_player_settings_us;
extern void hero_joint_springs_init_mp(void *);
extern void moby_set_guber(void *, void *);
extern void mat3_from_euler_vu0_us(void *, void *);
extern void vec_set_length_us(void *, void *, f32);
extern s32 coll_line_us(void *, void *, s32, void *, s32);
extern void hero_l39_ground_probe_mp(void *);
extern void hero_moby_sync_mp(struct HeroRecord *);
extern void hero_anim_snap_mp(void *, s32, s32);
extern s32 rand_int_mp_us(s32, s32);
extern void fps_cam_init_us(void *, void *, f32, f32, u8 *);
extern void mp_auto_aim_search();
extern void gadget_events_init(void *, void *);


/* Initializes a multiplayer hero for player id: binds his moby (obj, or the current one), puts it
   at the position and rotation snapped to the ground, sets up collision, camera, joint springs
   and sound handles, and fills in the default values. */
void hero_init_mp_us(struct HeroRecord *g, struct Moby *obj, void *pos, void *rot, s32 id) {
    s32 saved[6];
    vu0_v4 a;
    vu0_v4 b;
    vu0_q va, vb, vc;
    u8 *m;
    s32 i;
    vu0_v4 *pa = &a;
    vu0_v4 *pb = &b;
    struct FpsCamCamState2 *col;
    u8 *pos2;
    u8 *ctl;
    s16 *ids;
    s32 *handles;

    for (i = 0; i < 6; i++) {
        saved[i] = ((HeroInitMpUnk478Entry *)(&g->unk_428[80]))[i].unk_00;
    }
    if (obj == 0) {
        obj = g->body_moby;
    }
    ids = (s16 *)&g->unk_1A15[923];
    handles = (s32 *)&g->unk_1A15[2539];
    col = &g->unk_10AC[244];
    pos2 = &g->position;
    ctl = &g->unk_1A15[43];
    (*(MpHeroInitVTable **)&g->unk_00[20])->unk_20(g);
    g->player_index = id;
    hero_joint_springs_init_mp(g);
    for (i = 0; i < 6; i++) {
        saved[i] = ((HeroInitMpUnk478Entry *)(&g->unk_428[80]))[i].unk_00;
    }
    g->body_moby = obj;
    obj->mode_flags |= 8;
    moby_set_guber(g, obj);
    *(vu0_q *)&((struct Moby *)g->body_moby)->position = *(vu0_q *)pos;
    *(vu0_q *)&((struct Moby *)g->body_moby)->rotation = *(vu0_q *)rot;
    *(vu0_q *)&g->position = *(vu0_q *)pos;
    *(vu0_q *)&g->rotation = *(vu0_q *)rot;
    m = g->body_moby;
    mat3_from_euler_vu0_us(m + 0xC0, m + 0xF0);
    vec_set_length_us(pb, (u8 *)g->body_moby + 0xE0, -3.0f);
    vec_set_length_us(pa, (u8 *)g->body_moby + 0xE0, 1.0f);
    __asm__("lqc2 %0, %1" : "=j"(vc) : "m"(*(vu0_v4 *)&g->position));
    __asm__("lqc2 %0, %1" : "=j"(va) : "m"(a));
    __asm__("vadd.xyz %0, %1, %2" : "=j"(va) : "j"(va), "j"(vc));
    __asm__("sqc2 %1, %0" : "=m"(a) : "j"(va) : "memory");
    __asm__("lqc2 %0, %1" : "=j"(vb) : "m"(b));
    __asm__("vadd.xyz %0, %1, %2" : "=j"(vb) : "j"(vb), "j"(vc));
    __asm__("sqc2 %1, %0" : "=m"(b) : "j"(vb));
    if (coll_line_us(pa, pb, 2, g->body_moby, 0)) {
        *(vu0_q *)&g->position = coll_hit_point_mp_us;
    }
    ((struct Moby *)g->body_moby)->mode_flags |= 2;
    g->unk_424 = g->body_moby;
    hero_l39_ground_probe_mp(g);
    hero_moby_sync_mp(g);
    hero_anim_snap_mp(g, 0, 0);
    g->team = -1;
    for (i = 0; i < 2; i++) {
        ids[i] = -1;
    }
    if (g->unk_18D0 == 0) {
        g->unk_18D0 = 1;
    }
    for (i = 0; i < 9; i++) {
        handles[i] = -1;
    }
    g->unk_2478 = 2.125f;
    g->unk_247C = 1.25f;
    g->idle_look_timer = rand_int_mp_us(0xB4, 0x12C);
    g->unk_24AC = 0;
    g->idle_look_rate = 0.007f;
    g->idle_look_damping = 0.3f;
    g->unk_FA0 = 1.16f;
    g->jump_height_override = 37.0f;
    g->pull_length = 13.0f;
    g->unk_24B4 = 11;
    fps_cam_init_us(col, pos2, g->rotation.z, 0.0f, g->unk_424);
    g->look_eye_height = 1.15f;
    if (g->is_local != 0) {
        g->unk_1288 = &g->unk_10AC[84];
        g->unk_128C = &g->unk_10AC[132];
    } else {
        g->unk_1288 = &g->unk_00[32];
        g->unk_128C = &g->unk_00[96];
    }
    g->look_cam_flags |= 1;
    g->unk_1284 = mp_auto_aim_search;
    g->unk_12CC = g->local_player;
    g->unk_12D8 = g->player_index;
    g->unk_12D0 = g;
    if (mp_player_settings_us.time[g->player_index] == 1) {
        g->unk_1260 = -6.0f;
        g->look_cam_offset_len = 6.0f;
        g->unk_1268 = 0;
    }
    g->unk_24D8 = -1;
    gadget_events_init(ctl, g);
    g->unk_2480 = 1;
    g->unk_2510 = 4;
    g->unk_2512 = 15;
    g->unk_250B = 0xFF;
}
/* localdecomp:end func_L39_00638040 */
