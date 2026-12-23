#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_0063A888 */
typedef int Q_0063A888 __attribute__((mode(TI)));
typedef struct MpHeroInitVector {
    f32 x, y, z, w;
} __attribute__((aligned(16))) MpHeroInitVector;

typedef struct MpHeroInitVTable {
    u8 pad0[0x20];
    void (*f20)(void *);
} MpHeroInitVTable;

extern Q_0063A888 coll_hit_point_mp;
typedef struct Glob_0063A888 {
    u8 pad0[0xA4];
    u8 bA4[1];
} Glob_0063A888;

extern Glob_0063A888 mp_player_settings;
extern void hero_joint_springs_init_mp(void *);
extern void moby_set_guber(void *, void *);
extern void mat3_from_euler_vu0(void *, void *);
extern void vec_set_length(void *, void *, f32);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern void hero_l39_ground_probe_mp(void *);
extern void hero_moby_sync_mp(u8 *);
extern void hero_anim_snap_mp(void *, s32, s32);
extern s32 rand_int_mp(s32, s32);
extern void fps_cam_init(void *, void *, f32, f32, u8 *);
extern void mp_auto_aim_search();
extern void gadget_events_init(void *, void *);

/* Initializes a multiplayer hero for player id: binds his moby (obj, or the current one), puts
   it at the position and rotation snapped to the ground, sets up collision, camera, joint
   springs and sound handles, and fills in the default values. */
void hero_init_mp(u8 *ratchet, u8 *moby, void *position, void *rotation, s32 player_index) {
    s32 item_ids[6];
    MpHeroInitVector top;
    MpHeroInitVector bottom;
    Q_0063A888 va, vb, vc;
    u8 *m;
    s32 i;
    MpHeroInitVector *top_ptr = &top;
    MpHeroInitVector *bottom_ptr = &bottom;
    u8 *cam_state;
    u8 *eye;
    u8 *ctl;
    s16 *ids;
    s32 *sound_handles;

    for (i = 0; i < 6; i++) {
        item_ids[i] = *(s32 *)(ratchet + 0x478 + i * 0x50);
    }
    if (moby == 0) {
        moby = *(u8 **)(ratchet + 0x2524);
    }
    ids = (s16 *)(ratchet + 0x1DB0);
    sound_handles = (s32 *)(ratchet + 0x2400);
    cam_state = ratchet + 0x11A0;
    eye = ratchet + 0xA0;
    ctl = ratchet + 0x1A40;
    (*(MpHeroInitVTable **)(ratchet + 0x14))->f20(ratchet);
    *(s32 *)(ratchet + 0x2544) = player_index;
    hero_joint_springs_init_mp(ratchet);
    for (i = 0; i < 6; i++) {
        item_ids[i] = *(s32 *)(ratchet + 0x478 + i * 0x50);
    }
    *(u8 **)(ratchet + 0x2524) = moby;
    *(u16 *)(moby + 0x34) |= 8;
    moby_set_guber(ratchet, moby);
    *(Q_0063A888 *)(*(u8 **)(ratchet + 0x2524) + 0x10) = *(Q_0063A888 *)position;
    *(Q_0063A888 *)(*(u8 **)(ratchet + 0x2524) + 0xF0) = *(Q_0063A888 *)rotation;
    *(Q_0063A888 *)(ratchet + 0xA0) = *(Q_0063A888 *)position;
    *(Q_0063A888 *)(ratchet + 0xB0) = *(Q_0063A888 *)rotation;
    m = *(u8 **)(ratchet + 0x2524);
    mat3_from_euler_vu0(m + 0xC0, m + 0xF0);
    vec_set_length(bottom_ptr, *(u8 **)(ratchet + 0x2524) + 0xE0, -3.0f);
    vec_set_length(top_ptr, *(u8 **)(ratchet + 0x2524) + 0xE0, 1.0f);
    __asm__("lqc2 %0, %1" : "=j"(vc) : "m"(*(MpHeroInitVector *)(ratchet + 0xA0)));
    __asm__("lqc2 %0, %1" : "=j"(va) : "m"(top));
    __asm__("vadd.xyz %0, %1, %2" : "=j"(va) : "j"(va), "j"(vc));
    __asm__("sqc2 %1, %0" : "=m"(top) : "j"(va) : "memory");
    __asm__("lqc2 %0, %1" : "=j"(vb) : "m"(bottom));
    __asm__("vadd.xyz %0, %1, %2" : "=j"(vb) : "j"(vb), "j"(vc));
    __asm__("sqc2 %1, %0" : "=m"(bottom) : "j"(vb));
    if (coll_line(top_ptr, bottom_ptr, 2, *(u8 **)(ratchet + 0x2524), 0)) {
        *(Q_0063A888 *)(ratchet + 0xA0) = coll_hit_point_mp;
    }
    *(u16 *)(*(u8 **)(ratchet + 0x2524) + 0x34) |= 2;
    *(u8 **)(ratchet + 0x424) = *(u8 **)(ratchet + 0x2524);
    hero_l39_ground_probe_mp(ratchet);
    hero_moby_sync_mp(ratchet);
    hero_anim_snap_mp(ratchet, 0, 0);
    *(s8 *)(ratchet + 0x2502) = -1;
    for (i = 0; i < 2; i++) {
        ids[i] = -1;
    }
    if (*(s32 *)(ratchet + 0x18D0) == 0) {
        *(s32 *)(ratchet + 0x18D0) = 1;
    }
    for (i = 0; i < 9; i++) {
        sound_handles[i] = -1;
    }
    *(f32 *)(ratchet + 0x2478) = 2.125f;
    *(f32 *)(ratchet + 0x247C) = 1.25f;
    *(s32 *)(ratchet + 0x10A0) = rand_int_mp(0x96, 0xFA);
    *(s32 *)(ratchet + 0x24AC) = 0;
    *(f32 *)(ratchet + 0x10A4) = 0.007f;
    *(f32 *)(ratchet + 0x10A8) = 0.3f;
    *(f32 *)(ratchet + 0xFA0) = 1.16f;
    *(f32 *)(ratchet + 0x2498) = 37.0f;
    *(f32 *)(ratchet + 0x249C) = 13.0f;
    *(s32 *)(ratchet + 0x24B4) = 11;
    fps_cam_init(cam_state, eye, *(f32 *)(ratchet + 0xB8), 0.0f, *(u8 **)(ratchet + 0x424));
    *(f32 *)(ratchet + 0x132C) = 1.15f;
    if (ratchet[0x1A14] != 0) {
        *(u8 **)(ratchet + 0x1288) = ratchet + 0x1100;
        *(u8 **)(ratchet + 0x128C) = ratchet + 0x1130;
    } else {
        *(u8 **)(ratchet + 0x1288) = ratchet + 0x20;
        *(u8 **)(ratchet + 0x128C) = ratchet + 0x60;
    }
    *(u16 *)(ratchet + 0x1280) |= 1;
    *(void **)(ratchet + 0x1284) = mp_auto_aim_search;
    *(s32 *)(ratchet + 0x12CC) = ratchet[0x24C9];
    *(s32 *)(ratchet + 0x12D8) = *(s32 *)(ratchet + 0x2544);
    *(u8 **)(ratchet + 0x12D0) = ratchet;
    if (mp_player_settings.bA4[*(s32 *)(ratchet + 0x2544)] == 1) {
        *(f32 *)(ratchet + 0x1260) = -6.0f;
        *(f32 *)(ratchet + 0x12C4) = 6.0f;
        *(s32 *)(ratchet + 0x1268) = 0;
    }
    *(s8 *)(ratchet + 0x24D8) = -1;
    gadget_events_init(ctl, ratchet);
    *(s16 *)(ratchet + 0x2480) = 1;
    *(s16 *)(ratchet + 0x2510) = 4;
    *(s16 *)(ratchet + 0x2512) = 15;
    ratchet[0x250B] = 0xFF;
}
/* localdecomp:end func_L39_0063A888 */
