#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/network/mp_profile_flag_test.h"
#include "structs/moby.h"
#include "structs/mp_hero.h"
#include "structs/shared_hero_records.h"
#include "structs/globals_ui.h"
#include "structs/globals_movie.h"
#include "structs/stream.h"


/* localdecomp:start func_L39_006487E8 */
typedef struct Obj00645F88 Obj00645F88;
typedef struct {
    u8 pad[28];
    s32 (*fn)(Obj00645F88 *, s32);
} VT00645F88;
struct Obj00645F88 {
    u8 pad[20];
    VT00645F88 *vt;
};

extern s32 moby_is_class_type_9_mp(struct Moby *);

/* Returns 1 if moby o is a squad bot (class 0x109D) whose pair b accepts it through the virtual
   call, or if `moby_is_class_type_9_mp` holds (a live moby of class type 9); else 0. */
s32 mp_auto_aim_moby_excluded(struct Moby *moby, Obj00645F88 *b) {
    if (moby->oclass == 4253) {
        if (b->vt->fn(b, -1)) {
            return 1;
        }
    }
    return moby_is_class_type_9_mp(moby) != 0;
}
/* localdecomp:end func_L39_006487E8 */

/* localdecomp:start func_L39_00648840 */
extern u8 mp_help_messages_enabled __attribute__((section(".data")));
extern s32 net_session_dropped_mp;
extern s32 *mp_local_player_count;
extern s32 mp_local_profile_indices[] __attribute__((section(".sdata")));
extern struct MpPlayerProfiles mp_player_profiles[];

/* Tests bit flag of the local player's profile flags. Returns 1 for a remote player, with more
   than one local player and in the other cases where the flag does not apply. */
s32 mp_profile_flag_test(struct MpHero *ratchet, s32 flag) {
    if (ratchet->is_local == 0 || mp_help_messages_enabled == 0) {
        return 1;
    }
    if (net_session_dropped_mp != 0) {
        return 1;
    }
    if (*mp_local_player_count >= 2) {
        return 1;
    }
    return mp_player_profiles[mp_local_profile_indices[ratchet->local_player]].bits[flag / 32] & (1 << (flag % 32));
}
/* localdecomp:end func_L39_00648840 */

/* localdecomp:start func_L39_006488E8 */
extern s32 mp_local_player_profile_slot[] __attribute__((section(".sdata")));
/* Sets bit flag_arg of the local player's profile flags; does nothing for a remote player. */
void mp_profile_flag_set(struct MpHero *ratchet, u8 *flag_arg) {
    s32 flag = (s32)flag_arg;
    if (ratchet->is_local != 0) {
        mp_player_profiles[mp_local_player_profile_slot[ratchet->local_player]].bits[flag / 32] |= 1 << (flag % 32);
    }
}
/* localdecomp:end func_L39_006488E8 */

/* localdecomp:start func_L39_00648960 */


extern s32 D_001D5A1C_sda;
__asm__(".extern D_001D5A1C_sda, 4");
extern s32 D_001DA9C0_sda;
__asm__(".extern D_001DA9C0_sda, 4");
extern struct HelpBoxMp help_box_mp;
extern StreamState mp_stream_state_l39;
extern const s32 mp_help_message_pairs[];
extern void mp_profile_flag_set_00648960(struct MpHero *, s32);

/* Multiplayer help_show: for a local player, when no help message is up and nothing else blocks
   it, queues message idx and marks it seen in the profile. */
void help_show_mp(struct MpHero *ratchet, s32 message) {
    if (mp_help_messages_enabled != 0 && ratchet->is_local != 0 && D_001D5A1C_sda >= 10 && help_box_mp.state == 0 &&
        help_box_mp.pending_id == -1 && mp_stream_state_l39.channels[1].handle == 0 && mp_stream_state_l39.voice_request == help_box_mp.pending_id &&
        mp_stream_state_l39.channels[2].handle == 0) {
        help_box_mp.pending_id = mp_help_message_pairs[message * 2];
        help_box_mp.unk_28 = mp_help_message_pairs[message * 2 + 1];
        help_box_mp.unk_40 = D_001DA9C0_sda;
        help_box_mp.yoff_timer = 0;
        mp_profile_flag_set_00648960(ratchet, message);
    }
}
/* localdecomp:end func_L39_00648960 */

/* localdecomp:start func_L39_00648A20 */
extern struct MpPlayerSettings mp_player_settings;
extern void help_show_mp_00648A20(struct MpHero *, u8 *);
extern void mp_profile_flag_set(struct MpHero *, u8 *);

/* Shows help message message_alt if the player's camera setting is not 0, else message, and
   marks message as seen. */
void mp_help_show_by_camera(struct MpHero *ratchet, u8 *message, u8 *message_alt) {
    if (mp_player_settings.time[ratchet->player_index]) {
        help_show_mp_00648A20(ratchet, message_alt);
    } else {
        help_show_mp_00648A20(ratchet, message);
    }
    mp_profile_flag_set(ratchet, message);
}
/* localdecomp:end func_L39_00648A20 */

/* localdecomp:start func_L39_00648A90 */
extern s32 guber_find(s32);

typedef struct {
    /* 0x00 */ u8 pad_00[0x90];
    /* 0x90 */ s32 uid;
} MpProfileFlagTestObject;


/* Returns the guber whose UID is at object+0x90, or 0 when object is null. */
s32 moby_guber_find_mp(MpProfileFlagTestObject *object) {
    s32 guber;
    if (object == 0) {
        guber = 0;
    } else {
        guber = guber_find(object->uid);
    }
    return guber;
}
/* localdecomp:end func_L39_00648A90 */

/* localdecomp:start func_L39_00648AB8 */
/* Returns whether the hero's value, probably the team, equals team. */
s32 hero_is_team_mp(struct MpHero *ratchet, s32 team) {
    return ratchet->team == team;
}
/* localdecomp:end func_L39_00648AB8 */

LINKER_REMNANT("asm/levels", func_L39_00648AC8);

/* localdecomp:start func_L39_00648AE0 */
extern u8 hero_weapon_bits_decode_table[];

/* Returns whether weapon sh is upgraded: bit weapon_id of the hero's scrambled 16-bit mask. */
s32 hero_weapon_upgraded_mp(struct MpHero *ratchet, s32 weapon_id) {
    u32 buf[2];
    u8 *p;
    u8 *dst;
    u32 n, m, base, t, a, b, q;
    s32 i;
    u16 x;

    p = &ratchet->unk_1A41;
    if (ratchet->unk_1A41 == 0) {
        x = 0;
    } else {
        n = ratchet->unk_1A41;
        m = n + 1;
        base = ((u32)p - n) & 7;
        dst = (u8 *)buf;
        i = 0;
        do {
            t = (base + i) & 7;
            i += 3;
            *dst++ = hero_weapon_bits_decode_table[t * 209 + m];
        } while (i < 24);
        a = buf[0] ^ (u32)p;
        b = buf[1] ^ a;
        buf[0] = a;
        q = (b >> 16) / (((b ^ (b >> 16)) << 16) + 1);
        buf[1] = q;
        x = *(u16 *)&buf[1];
    }
    return ((s16)x >> weapon_id) & 1;
}
/* localdecomp:end func_L39_00648AE0 */

LINKER_REMNANT("asm/levels", func_L39_00648B98);

/* localdecomp:start func_L39_00648BA8 */
/* Always returns 0. */
s32 func_L39_00648BA8(void) {
    return 0;
}
/* localdecomp:end func_L39_00648BA8 */

/* localdecomp:start func_L39_00648BB0 */
extern s32 camera_look_blocked(s32);

/* Returns whether camera_look_blocked is true for the value of the record of the hero's camera. */
s32 hero_camera_look_blocked_mp(struct MpHero *ratchet) {
    return camera_look_blocked(((struct HeroFaceCameraRecord *)((struct HeroCameraRecord *)ratchet->own_camera)->cam_target)->player) != 0;
}
/* localdecomp:end func_L39_00648BB0 */

LINKER_REMNANT("asm/levels", func_L39_00648BD8);

/* localdecomp:start func_L39_00648BF8 */
/* BLOCKED: retail bytes are 4 linker-remnant pairs (sltu/addiu sp + nop) followed by the real 8-byte `jr; li $v0,1` */
s32 func_L39_00648BF8(void) {
    return 1;
}
/* localdecomp:end func_L39_00648BF8 */

/* localdecomp:start func_L39_00648C00 */
/* Always returns 1. */
s32 func_L39_00648C00(void) {
    return 1;
}
/* localdecomp:end func_L39_00648C00 */
