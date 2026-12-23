#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_19.h"
#include "names/levels/shared.h"
#include "vu0.h"

/* localdecomp:start func_L19_003D98E0 */
typedef int u128_t_3D98E0 __attribute__((mode(TI)));
typedef struct GadgetPickupVarsUs {
    u8 pad0[0x10];
    f32 f10;
    s16 f14;
} GadgetPickupVarsUs;
typedef struct GadgetPickupMobyUs {
    u8 pad0[0x20];
    u8 f20;
    u8 pad1[0x3];
    u8 *f24;
    u8 pad2[0x4];
    f32 f2C;
    u8 pad3[0x1];
    u8 f31;
    u8 pad4[0x2];
    u16 f34;
    u8 pad5[0xC];
    u8 f42;
    u8 f43;
    u8 pad6[0x1C];
    u8 f60;
    u8 pad7[0x7];
    GadgetPickupVarsUs *f68;
    u8 pad8[0x8C];
    f32 fF8;
} GadgetPickupMobyUs;
extern u8 hero[];
typedef struct { u8 pad[0x24]; s32 i24; u8 pad28[0x6C - 0x28]; s32 i6C; u8 pad70[6]; s16 h76; u8 pad78[0x94 - 0x78]; s32 i94; s16 h98; u8 pad9A[4]; s16 h9E; } GadgetPickupStreamStateUs;
extern GadgetPickupStreamStateUs sound_stream_state;
extern u8 item_owned_23[];
extern u8 item_new_23[];
typedef struct T_3D98E0 { s16 f0; s16 f2; s32 f4; } T_3D98E0;
extern T_3D98E0 D_L19_001DF434;
__asm__(".extern D_L19_001DF434, 16");
extern s32 gadget_pickup_sequence_active_thran;

extern void moby_remove(void *);
extern void moby_set_state(void *, s32, s32);
extern s32 moby_is_triggered(void *);
extern void gadget_pickup_start(u8 *);
extern s32 moby_state_entered(void *);
extern s32 stream_voice_play_preloaded(void);
extern void hero_orbit_camera_update(void *);
extern void hero_anim_set(s32, s32, f32);
extern void moby_anim_blend(void *, s32, s32, s32);
extern void message_show(s32, s32, s32);
extern s32 timer_tick_short(void *);
extern void objectives_refresh_all(void);
extern void quick_select_add(s32);
extern void hero_teleport(void *, void *, s32, s32);
extern void camera_end_current(s32, s32);
extern s32 autosave_request(s32, s32);

/* Update of the pickup for item 0x23. When triggered it starts the pickup sequence, keeps itself
   on the hero while his animation plays, then gives the item, adds it to quick select, moves the
   hero back and shows a message. It removes itself if the item is already owned. */
void gadget_pickup_update(void *moby) {
    GadgetPickupMobyUs *self = moby;
    GadgetPickupVarsUs *pvars;
    u8 *voice;
    u8 *ratchet;

    pvars = self->f68;
    if (self->f20 == 0) {
        if (item_owned_23[0] != 0) {
            moby_remove(self);
            return;
        }
        *(u128_t_3D98E0 *)pvars = *(u128_t_3D98E0 *)((u8 *)self + 0x10);
        pvars->f10 = self->fF8;
        self->f31 = 0;
        self->f34 = self->f34 | 1;
        moby_set_state(self, 1, -1);
    }

    switch (self->f20) {
    case 1:
        if (moby_is_triggered(self)) {
            gadget_pickup_start((u8 *)self);
        }
        break;
    case 2:
        voice = (u8 *)&sound_stream_state;
        if (*(s16 *)(voice + 0x76) == 0) {
            if (*(s16 *)(voice + 0x9E) == 3 && *(s16 *)(voice + 0x98) < 0x1B58) {
                if (moby_state_entered(self)) {
                    stream_voice_play_preloaded();
                }
            }
        }
        ratchet = hero;
        *(s16 *)(ratchet + 0x1DC) = 3;
        D_L19_001DF434.f4 = 1;
        hero_orbit_camera_update(self);
        *(u128_t_3D98E0 *)((u8 *)self + 0x10) = *(u128_t_3D98E0 *)(ratchet + 0x80);
        *(u128_t_3D98E0 *)((u8 *)self + 0xF0) = *(u128_t_3D98E0 *)(ratchet + 0x90);
        if (*(u32 *)(ratchet + 0xC08) & 2) {
            hero_anim_set(0, 0, 25.0f);
        }
        if (self->f42 == 1 && (self->f60 & 2)) {
            if (self->f43 != 0) {
                moby_anim_blend(self, 0, 0, 0);
            }
            self->f31 = 0;
            self->f34 = self->f34 | 1;
            moby_set_state(self, 3, -1);
        }
        break;
    case 4:
        if (moby_state_entered(self)) {
            message_show(0xAF5, 0x64, 0);
        }
        moby_remove(self);
        break;
    case 3:
        if (timer_tick_short((u8 *)pvars + 0x14) != 0) {
            u8 *hero_data;
            item_owned_23[0] = 1;
            item_new_23[0] = 1;
            objectives_refresh_all();
            quick_select_add(0x23);
            hero_data = hero;
            *(s32 *)(hero_data + 0x25F8) = 0x23;
            gadget_pickup_sequence_active_thran = 0;
            hero_teleport(hero_data + 0x80, hero_data + 0x90, 0, 0);
            camera_end_current(0, 0);
            autosave_request(0, -1);
            moby_set_state(self, 4, -1);
        }
        break;
    }
}
/* localdecomp:end func_L19_003D98E0 */

/* localdecomp:start func_L19_003D9B70 */
typedef int u128_t_3D9B70 __attribute__((mode(TI)));
extern u8 hero[];
extern u8 mirror_mode_enabled;
extern s32 gadget_pickup_sequence_active_thran;
extern GadgetPickupStreamStateUs sound_stream_state;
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

/* Begins the pickup sequence: places the hero 2.5 units in front of the saved point facing back
   at it, sets up the scripted camera to one side, moves the moby onto the hero and switches to
   state 2. */
void gadget_pickup_start(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 hero_goal[4];
    f32 hero_angles[4];
    f32 camera_pos[4];
    f32 camera_angles[4];
    u8 *ratchet;

    moby[0x31] = 1;
    *(u16 *)(moby + 0x34) &= 0xFFFE;
    *(f32 *)(moby + 0x2C) = *(f32 *)(*(u8 **)(moby + 0x24) + 0x24);
    hero_goal[0] = fast_cos(*(f32 *)(pvars + 0x10)) * 2.5f;
    hero_goal[1] = fast_sin(*(f32 *)(pvars + 0x10)) * 2.5f;
    hero_goal[2] = 0.0f;
    vec_add_ab(hero_goal, hero_goal, pvars);
    qzero(hero_angles);
    hero_angles[2] = angle_add(*(f32 *)(pvars + 0x10), 3.1415927f);
    fade_to_black(8);
    ratchet = hero;
    if (ratchet[0x25E4] == 3) {
        hero_restore_character(0);
    }
    hero_teleport(hero_goal, hero_angles, 0x74, 0);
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
    camera_scripted_set_position(0, camera_pos);
    camera_scripted_set_angles(0, camera_angles);
    *(u128_t_3D9B70 *)(moby + 0x10) = *(u128_t_3D9B70 *)(ratchet + 0x80);
    *(u128_t_3D9B70 *)(moby + 0xF0) = *(u128_t_3D9B70 *)(ratchet + 0x90);
    if (moby[0x43] != 1) {
        moby_anim_blend(moby, 1, 2, 0);
    }
    hero_anim_set(0x66, 0, 0.0f);
    if (mirror_mode_enabled != 0) {
        *(u16 *)(moby + 0x34) |= 0x8000;
    }
    ratchet[0x25F0] = 1;
    gadget_pickup_sequence_active_thran = 1;
    *(s16 *)(pvars + 0x14) = 0x32;
    if (sound_stream_state.i6C == 0) {
        if (sound_stream_state.i24 == -1 && sound_stream_state.i94 == 0) {
            stream_voice_request(0xEB8, 0);
        }
    }
    moby_set_state(moby, 2, -1);
}
/* localdecomp:end func_L19_003D9B70 */
