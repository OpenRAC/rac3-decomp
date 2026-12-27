#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/hero/hero_remote_force_state_mp.h"
#include "structs/mp_hero.h"
#include "structs/shared_hero_records.h"
#include "structs/shared_audio_records.h"
#include "structs/hero_types.h"

typedef void (*Fn_6600D8)(void *, void *);

typedef struct {
    /* 0x000 */ u8 pad_00[0x460];
    /* 0x460 */ u32 unk_460;
} HeroRemoteForceStateMpSlotOffset;


/* localdecomp:start func_L39_00665C18 */
/* Sets the held flag of hand slot a1 according to whether the pad is holding that slot's button. */
void hero_hand_slot_update_held_mp(struct MpHero *ratchet, s32 slot) {
    s32 slot_offset = slot * 0x50;
    if ((u32)((struct MenuReadButtonsRepeatRecord *)ratchet->pad)->unk_1A0 & ((HeroRemoteForceStateMpSlotOffset *)((u8 *)ratchet + slot_offset))->unk_460) {
        ((u8 *)ratchet)[slot_offset + 0x458] = 1;
    } else {
        ((u8 *)ratchet)[slot_offset + 0x458] = 0;
    }
}
/* localdecomp:end func_L39_00665C18 */

/* localdecomp:start func_L39_00665C50 */
#include "vu0.h"
#include "structs/guber.h"

extern void hero_stop_motion_mp(void *);

/* Runs a reset method on a remote hero, then drops any position correction still in progress. */
void hero_remote_stop_motion_mp(struct MpHero *ratchet)
{
    hero_stop_motion_mp(ratchet);
    ratchet->unk_4D21 = 0;
    qzero(&ratchet->unk_4D50);
    ratchet->unk_4D23 = 0;
}
/* localdecomp:end func_L39_00665C50 */

/* localdecomp:start func_L39_00665C80 */
/* Returns 1 if a remote hero has state 23 queued, or the last state received for him is 23, 24
   or 25. */
s32 hero_remote_in_state_23_to_25_mp(struct MpHero *ratchet) {
    if ((ratchet->unk_255F != 255 && ratchet->unk_255D == 23) || (u32)(ratchet->unk_4D8C - 23) < 3) return 1;
    return 0;
}
/* localdecomp:end func_L39_00665C80 */

/* localdecomp:start func_L39_00665CC0 */
/* Returns 1 if a remote hero has state 57 queued, or the last state received for him is k. */
s32 hero_remote_state_incoming_mp(struct MpHero *ratchet, s32 state) {
    if ((ratchet->unk_255F != 255 && ratchet->unk_255D == 57) || state == ratchet->unk_4D8C) {
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L39_00665CC0 */

/* localdecomp:start func_L39_00665CF8 */
extern u8 hero_value_decode_table[];
extern void hero_reset_collision_mp(struct MpHero *);
extern void hero_find_aim_target_mp(struct MpHero *, s32);
extern void hero_place_mp(void *, void *, void *, s32, s32, s32, s32);

/* Forces a remote hero into the received state cmd. It only does so while he is still in the
   state recorded with the packet and that state may be interrupted (0x90, 0x7E, 0x7A or 0x76,
   the first three only after a set time). */
void hero_remote_force_state_mp(struct MpHero *ratchet, s32 new_state) {
    u32 buf[2];
    s32 x1, x2, x3, x4, x5, x6, x7;
    u8 recorded_state = ratchet->recorded_state;

    {
        u8 *p = &ratchet->state;
        u8 *b;
        s32 m;
        s32 k;
        s32 n;
        s32 i;

        if (*p == 0) {
            x1 = 0;
        } else {
            n = *p;
            m = n + 1;
            k = ((s32)p - n) & 7;
            b = (u8 *)buf;
            for (i = 0; i < 40; i += 5) {
                *b++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
            }
            buf[0] ^= (u32)p;
            buf[1] ^= buf[0];
            x1 = buf[1];
        }
    }
    if (recorded_state != x1) {
        return;
    }
    {
        u8 *p = ratchet->state_type;
        u8 *b;
        s32 m;
        s32 k;
        s32 n;
        s32 i;

        if (*p == 0) {
            x2 = 0;
        } else {
            n = *p;
            m = n + 1;
            k = ((s32)p - n) & 7;
            b = (u8 *)buf;
            for (i = 0; i < 40; i += 5) {
                *b++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
            }
            buf[0] ^= (u32)p;
            buf[1] ^= buf[0];
            x2 = buf[1];
        }
    }
    if ((x2 ^ 0x14) == 0 && new_state == 0x76) {
        return;
    }
    {
        u8 *p = &ratchet->state;
        u8 *b;
        s32 m;
        s32 k;
        s32 n;
        s32 i;

        if (*p == 0) {
            x3 = 0;
        } else {
            n = *p;
            m = n + 1;
            k = ((s32)p - n) & 7;
            b = (u8 *)buf;
            for (i = 0; i < 40; i += 5) {
                *b++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
            }
            buf[0] ^= (u32)p;
            buf[1] ^= buf[0];
            x3 = buf[1];
        }
    }
    if ((x3 ^ 0x90) == 0 && ratchet->state_timer >= 0x7E) {
        goto act;
    }
    {
        u8 *p = &ratchet->state;
        u8 *b;
        s32 m;
        s32 k;
        s32 n;
        s32 i;

        if (*p == 0) {
            x4 = 0;
        } else {
            n = *p;
            m = n + 1;
            k = ((s32)p - n) & 7;
            b = (u8 *)buf;
            for (i = 0; i < 40; i += 5) {
                *b++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
            }
            buf[0] ^= (u32)p;
            buf[1] ^= buf[0];
            x4 = buf[1];
        }
    }
    if ((x4 ^ 0x7E) == 0 && ratchet->state_timer >= 0xB) {
        goto act;
    }
    {
        u8 *p = &ratchet->state;
        u8 *b;
        s32 m;
        s32 k;
        s32 n;
        s32 i;

        if (*p == 0) {
            x5 = 0;
        } else {
            n = *p;
            m = n + 1;
            k = ((s32)p - n) & 7;
            b = (u8 *)buf;
            for (i = 0; i < 40; i += 5) {
                *b++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
            }
            buf[0] ^= (u32)p;
            buf[1] ^= buf[0];
            x5 = buf[1];
        }
    }
    if ((x5 ^ 0x7A) == 0 && ratchet->state_timer >= 0xB) {
        goto act;
    }
    {
        u8 *p = &ratchet->state;
        u8 *b;
        s32 m;
        s32 k;
        s32 n;
        s32 i;

        if (*p == 0) {
            x6 = 0;
        } else {
            n = *p;
            m = n + 1;
            k = ((s32)p - n) & 7;
            b = (u8 *)buf;
            for (i = 0; i < 40; i += 5) {
                *b++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
            }
            buf[0] ^= (u32)p;
            buf[1] ^= buf[0];
            x6 = buf[1];
        }
    }
    if ((x6 ^ 0x76) != 0) {
        return;
    }
act:
    {
        u8 *p = &ratchet->state;
        u8 *b;
        s32 m;
        s32 k;
        s32 n;
        s32 i;

        if (*p == 0) {
            x7 = 0;
        } else {
            n = *p;
            m = n + 1;
            k = ((s32)p - n) & 7;
            b = (u8 *)buf;
            for (i = 0; i < 40; i += 5) {
                *b++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
            }
            buf[0] ^= (u32)p;
            buf[1] ^= buf[0];
            x7 = buf[1];
        }
    }
    if ((x7 ^ 0x7E) == 0) {
        hero_reset_collision_mp(ratchet);
    }
    if (new_state == 0x2B) {
        hero_find_aim_target_mp(ratchet, 1);
    }
    hero_place_mp(ratchet, &ratchet->received_position, &ratchet->received_rotation, new_state, 0, 0, 0);
}
/* localdecomp:end func_L39_00665CF8 */


/* localdecomp:start func_L39_00666160 */
extern s32 net_camera_invert_y[][8];
extern s32 net_camera_invert_x[][8];
extern s32 net_camera_speeds[][8];
extern s32 net_time_l39[];
extern s32 mp_score_table[];
extern void hero_respawn_mp(struct MpHero *);
extern void vehicle_remove_driver(void *, struct MpHero *, s32);
extern void vehicle_remove_gunner(void *, struct MpHero *, s32);
extern void hero_play_sound_mp(struct MpHero *, s32, s32);


typedef struct {
    /* 0x00 */ u8 pad_00[0x4C];
    /* 0x4C */ s32 unk_4C;
} HeroRemoteApplyEventsNetData2Unk04;


/* Decodes the scrambled 32-bit value kept at scrambled: the byte there and its address select
   eight table bytes, gathered into work and unmasked with XOR. Returns 0 when the byte is 0. */
static inline s32 dec_666160(u8 *scrambled) {
    u32 work[2];
    s32 i;
    u8 *out_byte;
    s32 m, k, index;
    if (*scrambled == 0) {
        return 0;
    }
    index = *scrambled;
    m = index + 1;
    k = ((s32)scrambled - index) & 7;
    out_byte = (u8 *)work;
    for (i = 0; i < 40; i += 5) {
        *out_byte++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
    }
    work[0] ^= (u32)scrambled;
    work[1] ^= work[0];
    return work[1];
}

/* Returns 1 when the hero has a camera whose byte is set and his state is st. */
static inline s32 chk_666160(struct MpHero *ratchet, u32 state) {
    u8 matches;

    if ((u8 *)ratchet->own_camera != 0) {
        matches = 0;
        if (((u8 *)ratchet->own_camera)[0x27B] != 0 && (dec_666160(&ratchet->state) ^ state) == 0) {
            matches |= 1;
        }
    } else {
        matches = 0;
    }
    return matches;
}

/* Applies the event and settings data received for a remote player: his camera settings, then a
   queued placement (probably a respawn) with its position, rotation, state and vehicle exit,
   then a due history entry. Holds him flagged and does nothing else when his data is long out of
   date late in a match. */
void hero_remote_apply_events_mp(struct MpHero *ratchet) {
    s32 event_frame;
    u8 *info = ((struct HeroRemoteApplyEventsNetData2 *)ratchet->net_data)->unk_04;
    struct HeroRemoteApplyEventsNetData *net_data;
    struct HeroRemoteApplyEvent *event;
    f32 placement[8];
    s32 i;
    s32 vehicle_mode;
    s32 packet_frame;
    s32 *invert_y, *invert_x, *speeds;
    f32 *pa, *pb;

    if (info == 0) {
        return;
    }
    i = 0;
    speeds = (s32 *)(info + 0x70);
    invert_x = (s32 *)(info + 0x64);
    invert_y = (s32 *)(info + 0x58);
    do {
        net_camera_invert_y[i][ratchet->player_index] = *invert_y++;
        net_camera_invert_x[i][ratchet->player_index] = *invert_x++;
        net_camera_speeds[i][ratchet->player_index] = *speeds++;
        i++;
    } while (i < 3);
    if (mp_score_table[1] > 0 && mp_score_table[1] + 30000 < net_time_l39[0]
        && ((HeroRemoteApplyEventsNetData2Unk04 *)((struct HeroRemoteApplyEventsNetData2 *)ratchet->net_data)->unk_04)->unk_4C < net_time_l39[0] - 7200) {
        if (!(ratchet->unk_4D84 & 1)) {
            ratchet->unk_4D84 |= 1;
        }
        return;
    }
    ratchet->unk_4D84 &= ~1;
    net_data = (struct HeroRemoteApplyEventsNetData *)ratchet->net_data;
    event = net_data->unk_1D0;
    if (net_data->unk_1AC & 2) {
        packet_frame = net_data->unk_C34;
        event_frame = event->event_frame;
        if (packet_frame >= event_frame || packet_frame + 100 < event_frame) {
        *(u32 *)&net_data->unk_1AC &= ~2;
        ratchet->unk_1A15 = event->unk_01;
        pa = (f32 *)&net_data->unk_1B0[36];
        pb = (f32 *)&net_data->unk_1B0[48];
        placement[0] = pa[0];
        placement[1] = pa[1];
        placement[2] = pa[2];
        placement[3] = 1.0f;
        placement[4] = pb[0];
        placement[5] = pb[1];
        placement[6] = pb[2];
        *(s32 *)&placement[7] = 0;
        if (event->unk_1E) {
            hero_respawn_mp(ratchet);
        }
        vehicle_mode = ratchet->vehicle_mode;
        if (vehicle_mode == 5 || vehicle_mode == 3) {
            vehicle_remove_driver(ratchet->vehicle, ratchet, 1);
        } else if (vehicle_mode == 6 || vehicle_mode == 4) {
            vehicle_remove_gunner(ratchet->vehicle, ratchet, 1);
        }
        if (event->new_state == 0x31 && (u8)chk_666160(ratchet, 0x31)) {
            hero_place_mp(ratchet, placement, placement + 4, event->new_state, 0, event->clear_pad, 0);
            ratchet->can_look = 1;
        } else {
            hero_place_mp(ratchet, placement, placement + 4, event->new_state, 0, event->clear_pad, 0);
        }
        if (event->unk_1E) {
            hero_play_sound_mp(ratchet, 0x1A, 0);
        }
        }
    }
    if (((struct HeroRemoteApplyEventsNetData2 *)ratchet->net_data)->unk_16C >= 0
        && ((struct HeroRemoteApplyEventsNetData2 *)ratchet->net_data)->unk_16C <= net_time_l39[0]) {
        ((MpHeroNetData *)ratchet->net_data)->unk_190 = ((MpHeroNetData *)ratchet->net_data)->unk_180;
        ((struct HeroRemoteApplyEventsNetData2 *)ratchet->net_data)->unk_160 = ((struct HeroRemoteApplyEventsNetData2 *)ratchet->net_data)->unk_164;
        ((MpHeroNetData *)ratchet->net_data)->unk_190 = ((MpHeroNetData *)ratchet->net_data)->unk_180;
        ((MpHeroNetData *)ratchet->net_data)->unk_180 = ((MpHeroNetData *)ratchet->net_data)->unk_170;
        ((struct HeroRemoteApplyEventsNetData2 *)ratchet->net_data)->unk_164 = ((struct HeroRemoteApplyEventsNetData2 *)ratchet->net_data)->unk_16C - 0xF5;
        ((struct HeroRemoteApplyEventsNetData2 *)ratchet->net_data)->unk_16C = -1;
    }
    ((void (*)(u8 *)) ((struct GuberVtable *) ratchet->vtable)->fn_C)(ratchet);
}
/* localdecomp:end func_L39_00666160 */
