#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "structs/mp_hero.h"
#include "structs/moby.h"
#include "structs/mp_core_records.h"
#include "structs/globals_network.h"

typedef struct {
    f32 unk_00;
    f32 unk_04;
    f32 unk_08;
    u8 unk_0C;
    u8 player_index;
    u8 unk_0E;
} HeroPositionMessageMp;

/* localdecomp:start func_L39_006617C8 */
extern s32 mp_profile_flag_test(void *, s32);
extern void mp_help_show_by_camera(void *, s32, s32);
extern f32 dist2_xy(void *, void *);
extern s32 frame_count_mp;
extern struct Moby *mp_hero_target_mobys[];

/* Every 64 frames, until profile flag 8 is set, looks through a list of up to 32 mobys for a
   visible one close to the hero (within 17 units across and no more than 3 below) and shows a
   help message for it. */
void hero_proximity_help_mp(struct MpHero *ratchet) {
    s32 i;
    struct Moby *moby;
    if (frame_count_mp & 0x3F) return;
    if (frame_count_mp == 0) return;
    if (mp_profile_flag_test(ratchet, 8) != 0) return;
    for (i = 0; i < 32; i++) {
        moby = mp_hero_target_mobys[i];
        if (moby == 0) break;
        if (moby->in_view == 0) continue;
        if (moby->mode_flags & 1) continue;
        if (3.0f < ratchet->position.z - moby->position.z) continue;
        if (dist2_xy(&ratchet->position, &moby->position) < 289.0f) {
            mp_help_show_by_camera(ratchet, 8, 9);
        }
    }
}
/* localdecomp:end func_L39_006617C8 */

/* localdecomp:start func_L39_006618D8 */
extern void dme_send_app(s32, s32, s32, s32, s32, void *);


extern struct MpNetworkState mp_network_state;

/*
 * Broadcasts a 16-byte message holding a position, the player index, a kind value, two of the
 * hero's packet bytes and two flag bits. Does nothing when the network state word is set.
 */
void hero_position_message_send_mp(struct MpHero *ratchet, f32 *position, s32 flag_40, s8 kind, s32 flag_20) {
    HeroPositionMessageMp message;
    u8 b;

    message.player_index = ratchet->player_index;
    message.unk_0C = ratchet->unk_44ED;
    b = ratchet->base_flag;
    message.unk_0E = b;
    if (flag_40 != 0) {
        message.unk_0E = b | 0x40;
    }
    if (flag_20 != 0) {
        message.unk_0E |= 0x20;
    }
    message.player_index |= (kind + 1) << 4;
    message.unk_00 = position[0];
    message.unk_04 = position[1];
    message.unk_08 = position[2];
    if (mp_network_state.offline == 0) {
        dme_send_app(mp_network_state.reliable | 0x80, mp_network_state.connection, -1,
                    *(s32 *)0x2405E4, 0x10, &message);
    }
}
/* localdecomp:end func_L39_006618D8 */

/* localdecomp:start func_L39_00661988 */
extern s32 net_camera_invert_y[];
extern s32 net_camera_invert_x[];
extern s32 net_camera_speeds[];

typedef struct {
    /* 0x00 */ u8 pad_00[0x4C];
    /* 0x4C */ s32 unk_4C;
} HeroProximityHelpMpInfo;


/* Copies the local player's three pairs of camera settings (invert y, invert x and speed) into
   his shared player data, and refreshes the timestamp there when it is more than 1200 ticks old. */
void hero_store_camera_settings_mp(struct MpHero *ratchet) {
    s32 player = ratchet->player_index;
    s32 *invert_y = &net_camera_invert_y[player];
    s32 *invert_x = &net_camera_invert_x[player];
    s32 *speeds = &net_camera_speeds[player];
    u8 *info = (u8 *)((struct NetRecord *)ratchet->net_data)->unk_04;
    u8 *dest = info + 0x70;
    s32 i;
    s32 now;

    for (i = 0; i < 3; i++) {
        *(s32 *)(dest - 0x18) = invert_y[0];
        ((s32 *)dest)[-3] = invert_x[0];
        *(s32 *)(dest) = speeds[0];
        invert_y += 8;
        invert_x += 8;
        speeds += 8;
        dest += 4;
    }
    now = mp_network_state.time;
    if (((HeroProximityHelpMpInfo *)info)->unk_4C < now - 0x4B0) {
        ((HeroProximityHelpMpInfo *)info)->unk_4C = now;
    }
}
/* localdecomp:end func_L39_00661988 */
