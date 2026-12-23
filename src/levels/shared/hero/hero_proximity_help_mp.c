#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"

typedef struct {
    f32 f0;
    f32 f4;
    f32 f8;
    u8 b0C;
    u8 b0D;
    u8 b0E;
} HeroPositionMessageMp;
typedef struct {
    u8 pad0[4];
    s32 w4;
    u8 pad8[0x128 - 8];
    s32 w128;
    u8 pad12C[0x170 - 0x12C];
    s32 w170;
    u8 pad174[0x7D4 - 0x174];
    u8 b7D4;
} HeroNetStateView;

/* localdecomp:start func_L39_006617C8 */
extern s32 mp_profile_flag_test(void *, s32);
extern void mp_help_show_by_camera(void *, s32, s32);
extern f32 dist2_xy(void *, void *);
extern s32 frame_count_mp;
typedef struct { u8 pad0[0x18]; f32 f18; u8 pad1C[0x15]; u8 b31; u8 pad32[2]; u16 h34; } HeroHelpTargetMoby;
extern HeroHelpTargetMoby *mp_hero_target_mobys[];

/* Every 64 frames, until profile flag 8 is set, looks through a list of up to 32 mobys for a
   visible one close to the hero (within 17 units across and no more than 3 below) and shows a
   help message for it. */
void hero_proximity_help_mp(u8 *ratchet) {
    s32 i;
    HeroHelpTargetMoby *moby;
    if (frame_count_mp & 0x3F) return;
    if (frame_count_mp == 0) return;
    if (mp_profile_flag_test(ratchet, 8) != 0) return;
    for (i = 0; i < 32; i++) {
        moby = mp_hero_target_mobys[i];
        if (moby == 0) break;
        if (moby->b31 == 0) continue;
        if (moby->h34 & 1) continue;
        if (3.0f < *(f32 *)(ratchet + 0xA8) - moby->f18) continue;
        if (dist2_xy(ratchet + 0xA0, (u8 *)moby + 0x10) < 289.0f) {
            mp_help_show_by_camera(ratchet, 8, 9);
        }
    }
}
/* localdecomp:end func_L39_006617C8 */

/* localdecomp:start func_L39_006618D8 */
extern void dme_send_app(s32, s32, s32, s32, s32, void *);


extern HeroNetStateView mp_network_state;

/* Broadcasts a 16-byte message holding a position, the player index, a kind value, two of the
   hero's packet bytes and two flag bits. Does nothing when the network state word at +0x170 is
   set. */
void hero_position_message_send_mp(u8 *ratchet, f32 *position, s32 flag_40, s8 kind, s32 flag_20) {
    HeroPositionMessageMp message;
    u8 b;

    message.b0D = ratchet[0x2544];
    message.b0C = ratchet[0x44ED];
    b = ratchet[0x44EE];
    message.b0E = b;
    if (flag_40 != 0) {
        message.b0E = b | 0x40;
    }
    if (flag_20 != 0) {
        message.b0E |= 0x20;
    }
    message.b0D |= (kind + 1) << 4;
    message.f0 = position[0];
    message.f4 = position[1];
    message.f8 = position[2];
    if (mp_network_state.w170 == 0) {
        dme_send_app(mp_network_state.b7D4 | 0x80, mp_network_state.w4, -1,
                    *(s32 *)0x2405E4, 0x10, &message);
    }
}
/* localdecomp:end func_L39_006618D8 */

/* localdecomp:start func_L39_00661988 */
extern s32 net_camera_invert_y[];
extern s32 net_camera_invert_x[];
extern s32 net_camera_speeds[];
extern HeroNetStateView mp_network_state;

/* Copies the local player's three pairs of camera settings (invert y, invert x and speed) into
   his shared player data, and refreshes the timestamp there when it is more than 1200 ticks old. */
void hero_store_camera_settings_mp(u8 *ratchet) {
    s32 player = *(s32 *)(ratchet + 0x2544);
    s32 *invert_y = &net_camera_invert_y[player];
    s32 *invert_x = &net_camera_invert_x[player];
    s32 *speeds = &net_camera_speeds[player];
    u8 *info = *(u8 **)(*(u8 **)(ratchet + 0x2558) + 4);
    u8 *dest = info + 0x70;
    s32 i;
    s32 now;

    for (i = 0; i < 3; i++) {
        *(s32 *)(dest - 0x18) = invert_y[0];
        *(s32 *)(dest - 0xC) = invert_x[0];
        *(s32 *)(dest) = speeds[0];
        invert_y += 8;
        invert_x += 8;
        speeds += 8;
        dest += 4;
    }
    now = mp_network_state.w128;
    if (*(s32 *)(info + 0x4C) < now - 0x4B0) {
        *(s32 *)(info + 0x4C) = now;
    }
}
/* localdecomp:end func_L39_00661988 */
