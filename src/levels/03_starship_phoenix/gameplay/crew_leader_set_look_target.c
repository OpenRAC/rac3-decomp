#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_03.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l03_001df99c.h"
#include "names/variants/levels/03_starship_phoenix/gameplay/crew_leader_set_look_target.h"
#include "pvars/starship_phoenix.h"
#include "structs/moby.h"
#include "structs/shared_gameplay_records.h"
#include "vu0.h"
#include "structs/gameplay_types.h"
#include "structs/stream.h"


/* localdecomp:start func_L03_003AFC08 */
void moby_change_state(s32, s32, s32);
/* Gesture command: if pvars+0x140 is set, changes straight to state 6; otherwise queues it at
   pvars+0x13C and goes to the transition state 3. */
void crew_leader_queue_state6(struct Moby *moby) {
    struct CrewLeaderQueueVars *pvars;

    pvars = moby->pvar;
    if ((pvars->unk_140) != 0) {
        moby_change_state((s32) moby, 6, -1);
        return;
    }
    pvars->queued_state = 6;
    moby_change_state((s32) moby, 3, -1);
}
/* localdecomp:end func_L03_003AFC08 */

/* localdecomp:start func_L03_003AFC50 */
void moby_change_state(s32, s32, s32);
/* Gesture command: if pvars+0x140 is set, changes straight to state 4; otherwise queues it at
   pvars+0x13C and goes to the transition state 3. */
void crew_leader_queue_state4(struct Moby *moby) {
    struct CrewLeaderQueueVars *pvars;

    pvars = moby->pvar;
    if ((pvars->unk_140) != 0) {
        moby_change_state((s32) moby, 4, -1);
        return;
    }
    pvars->queued_state = 4;
    moby_change_state((s32) moby, 3, -1);
}
/* localdecomp:end func_L03_003AFC50 */

/* localdecomp:start func_L03_003AFC98 */
void moby_change_state(s32, s32, s32);
/* Gesture command: changes the moby to state 8. */
void crew_leader_start_state8(s32 moby) {
    moby_change_state(moby, 8, -1);
}
/* localdecomp:end func_L03_003AFC98 */

/* localdecomp:start func_L03_003AFCB8 */
void moby_change_state(s32, s32, s32);
/* Gesture command: changes the moby to state 5. */
void crew_leader_start_state5(s32 moby) {
    moby_change_state(moby, 5, -1);
}
/* localdecomp:end func_L03_003AFCB8 */

/* localdecomp:start func_L03_003AFCD8 */
void moby_change_state(s32, s32, s32);
/* Gesture command: if pvars+0x140 is set, changes straight to state 7; otherwise queues it at
   pvars+0x13C and goes to the transition state 3. */
void crew_leader_queue_state7(struct Moby *moby) {
    struct CrewLeaderQueueVars *pvars;

    pvars = moby->pvar;
    if ((pvars->unk_140) != 0) {
        moby_change_state((s32) moby, 7, -1);
        return;
    }
    pvars->queued_state = 7;
    moby_change_state((s32) moby, 3, -1);
}
/* localdecomp:end func_L03_003AFCD8 */

/* localdecomp:start func_L03_003AFD20 */
typedef struct {
    /* 0x000 */ char pad100[0x100];
    /* 0x100 */ vu0_q unk_100;
    /* 0x110 */ char pad[0x34];
    /* 0x144 */ int unk_144;
} LookTargetPvars;
/* Sets the moby's forced look target to the position of 'b', or clears it when 'b' is 0. */
void crew_leader_set_look_target(struct Moby *moby, vu0_q *target) {
    LookTargetPvars *pvars = *(LookTargetPvars **)&moby->pvar;
    if (target == 0) { pvars->unk_144 = 0; return; }
    pvars->unk_144 = 1;
    pvars->unk_100 = target[1];
}
/* localdecomp:end func_L03_003AFD20 */

/* localdecomp:start func_L03_003AFD48 */
extern u8 story_flags[];
extern int crew_present_mask;
__asm__(".extern D_001DE858_sda, 4");
extern s32 D_00142C40[];
__asm__(".extern D_00142C40, 16");
extern u8 item_owned_22[];
extern char *moby_array;
__asm__(".extern D_L03_001DF99C, 16");
void crew_set_present(int, int);
/* On setup, uses progress flags to drop absent characters from the chatter mask and to hide
   their mobys. */
void crew_hide_absent_members(struct Moby *moby) {
    struct Moby *self = moby;
    struct StoryFlag *flags = story_flags;
    struct CrewHideAbsentMembersVars *pvars = moby->pvar;
    struct Moby *member;
    unsigned long word;
    crew_present_mask = 0x3F;
    if (flags->unk_20 != 0) {
        crew_set_present(0, 0);
        self->in_view = 0;
        self->mode_flags |= 1;
        self->collision = 0;
    }
    if (flags->unk_3D != 0 && flags->unk_85 == 0) {
        crew_set_present(4, 0);
    }
    word = D_00142C40[0];
    if (((word >> 1) & 1) == 1) {
        member = (struct Moby *)(moby_array + pvars->unk_16C * 256);
        crew_set_present(3, 0);
        member->collision = 0;
        member->mode_flags |= 3;
        member->in_view = 0;
    }
    if (item_owned_22[0] != 0) {
        member = (struct Moby *)(moby_array + pvars->unk_168 * 256);
        crew_set_present(2, 0);
        member->in_view = 0;
        member->mode_flags |= 1;
        member->collision = 0;
    }
}
/* localdecomp:end func_L03_003AFD48 */

/* localdecomp:start func_L03_003AFE60 */
extern StreamState sound_stream_state_003AFE60;
extern int moby_array_003AFE60;
__asm__(".extern D_L03_001DF99C_003AFE60, 16");
int game_mode_in_cutscene(void *);
void stream_voice_request(int, int);
/* Plays speech line 'b' (+2000) if no cutscene or other speech is running, from the character
   moby listed at pvars+0x160+4*c (no source when c is -1). Returns 1 if it started. */
int crew_say_line(struct Moby *moby, int line, int speaker) {
    struct { char pad[0x160]; int arr[1]; } *pvars = moby->pvar;
    StreamState *speech;
    if (game_mode_in_cutscene(moby) == 0) {
        speech = &sound_stream_state_003AFE60;
        if (speech->channels[1].handle == 0 && speech->voice_request == -1 && speech->channels[2].handle == 0) {
            if (speaker == -1) {
                stream_voice_request((line & 0x3FFF) + 0x7D0, 0);
            } else {
                stream_voice_request(line + 0x7D0, moby_array_003AFE60 + (pvars->arr[speaker] << 8));
            }
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_L03_003AFE60 */

/* localdecomp:start func_L03_003AFF18 */
extern StreamState sound_stream_state;
void stream_voice_play_preloaded(void);

/*
 * Calls `stream_voice_play_preloaded` when the speech record is in status 3 with less than 7000
 * left and nothing.
 */
void crew_speech_play_preloaded(void) {
    if (sound_stream_state.channels[1].state == 0 && sound_stream_state.channels[2].state == 3 && sound_stream_state.channels[2].track < 0x1B58) {
        stream_voice_play_preloaded();
    }
}
/* localdecomp:end func_L03_003AFF18 */

/* localdecomp:start func_L03_003AFF68 */
typedef struct {
    /* 0x00 */ char pad[4];
    /* 0x04 */ int unk_04;
} S_003AFF68_b;
typedef struct {
    /* 0x00 */ char pad[0x68];
    /* 0x68 */ S_003AFF68_b *unk_68;
} S_003AFF68_c;
typedef struct {
    /* 0x000 */ char pad[0x15C];
    /* 0x15C */ int unk_15C;
} S_003AFF68_d;
typedef struct {
    /* 0x00 */ char pad[0x20];
    /* 0x20 */ unsigned char unk_20;
    /* 0x21 */ char pad2[0x47];
    /* 0x68 */ S_003AFF68_d *pvars;
} S_003AFF68_a;
__asm__(".extern D_L03_001DF99C, 16");

/* Returns whether character 'x' is ready to speak. Always 1 except for character 0, which needs
   the word at +4 of the moby at pvars+0x15C set and this moby in states 4 to 7. */
int crew_member_ready_to_speak(S_003AFF68_a *moby, int speaker) {
    S_003AFF68_a *self = moby;
    S_003AFF68_c *seat;
    S_003AFF68_d *pvars = self->pvars;
    if (speaker != 0) return 1;
    seat = (S_003AFF68_c *)(moby_array + pvars->unk_15C * 256);
    if (seat->unk_68->unk_04 == 0) return 0;
    return (unsigned)(self->unk_20 - 4) < 4;
}
/* localdecomp:end func_L03_003AFF68 */

/* localdecomp:start func_L03_003AFFB8 */
typedef struct {
    /* 0x000 */ char pad[0x160];
    /* 0x160 */ int unk_160[8];
} CrewGesturePvars;
__asm__(".extern D_001DE858_sda, 4");
__asm__(".extern D_L03_001DF99C, 16");
extern void (*crew_gesture_handlers[])(char *, int);
void crew_leader_start_state5_003AFFB8();
void crew_leader_queue_state6_003AFFB8();
/* Runs gesture command 'j' for character 'i', if that character is present, through a table of
   five entries per character; for character 0, commands 4 and 5 call its own two gestures. */
void crew_gesture(struct Moby *moby, unsigned int character, unsigned int command) {
    CrewGesturePvars *pvars = *(CrewGesturePvars **)&moby->pvar;
    int k;
    void (*handler)(char *, int);
    if (character >= 7) return;

    if (((crew_present_mask >> character) ^ 1) & 1) return;
    if (command >= 6) return;
    if ((int)command >= 4) {
        if (character == 0) {
            if (command == 4) { crew_leader_start_state5_003AFFB8(moby, 0); return; }
            if (command == 5) { crew_leader_queue_state6_003AFFB8(moby, 0); return; }
            return;
        }
        command -= 2;
    }
    k = 20;
    handler = *(void (**)(char *, int))((char *)crew_gesture_handlers + command * 4 + character * k);
    if (handler) handler(moby_array + (pvars->unk_160[character] << 8), 0);
}
/* localdecomp:end func_L03_003AFFB8 */

/* localdecomp:start func_L03_003B0088 */
__asm__(".extern D_001DE858_sda, 4");
__asm__(".extern D_L03_001DF99C, 16");

/* Tells character 'i' to look at character 'j' (at nobody when j is negative or absent) through
   entry 4 of its command table. */
void crew_look_at_member(struct Moby *moby, unsigned int character, int other) {
    CrewGesturePvars *pvars = *(CrewGesturePvars **)&moby->pvar;
    int k, c;
    char *tbl;
    char *member;
    void (*handler)(char *, int);
    if (character >= 7) return;
    if (((crew_present_mask >> character) ^ 1) & 1) return;
    if (other >= 6) return;
    k = 20;
    c = 4;
    member = moby_array + (pvars->unk_160[character] << 8);
    tbl = (char *)crew_gesture_handlers;
    handler = *(void (**)(char *, int))(tbl + c * 4 + character * k);
    if (other < 0 || (((crew_present_mask >> other) ^ 1) & 1)) {
        handler(member, 0);
    } else {
        handler(member, (int)(moby_array + (pvars->unk_160[other] << 8)));
    }
}
/* localdecomp:end func_L03_003B0088 */

/* localdecomp:start func_L03_003B0140 */
typedef struct {
    /* 0x000 */ char pad[0x160];
    /* 0x160 */ int unk_160[6];
    /* 0x178 */ int unk_178[7];
} CrewCompanionPvars;
__asm__(".extern D_L03_001DF99C, 16");
__asm__(".extern D_001DE858_sda, 4");
void moby_reset_heading(void *a);
void moby_set_heading_target(void *a, void *b);
void moby_set_facing_target(void *a);
void moby_store_facing_point(void *a, void *b);

/* Points the companion object of character 'i' (listed at pvars+0x178) at character 'j', or
   clears its target when j is negative or absent. */
void crew_companion_look_at(struct Moby *moby, int character, int other) {
    CrewCompanionPvars *pvars = moby->pvar;
    char *mobys = moby_array;
    char *companion = mobys + (pvars->unk_178[character] << 8);
    char *other_moby;
    if ((unsigned)character < 7) {
        int present_mask = crew_present_mask;
        if (((present_mask >> character) ^ 1) & 1) return;
        if (other >= 6) return;
        if (character == 0) {
            if (other < 0 || ((present_mask >> other) ^ 1) & 1) {
                moby_reset_heading(companion);
            } else {
                other_moby = mobys + (pvars->unk_160[other] << 8);
                moby_set_heading_target(companion, other_moby + 0x10);
            }
        } else {
            if (other < 0 || ((present_mask >> other) ^ 1) & 1) {
                moby_set_facing_target(companion);
            } else {
                other_moby = mobys + (pvars->unk_160[other] << 8);
                moby_store_facing_point(companion, other_moby + 0x10);
            }
        }
    }
}
/* localdecomp:end func_L03_003B0140 */

/* localdecomp:start func_L03_003B0238 */
__asm__(".extern D_001DE858_sda, 4");

/* Returns whether chatter is possible: character 0 or 1 is present along with at least two of
   characters 2 to 5. */
int crew_chatter_possible(void) {
    int i;
    int total;
    int a, b, main_count;
    total = 0;
    for (i = 0; i < 6; i++) {
        total += (crew_present_mask >> i) & 1;
    }
    b = crew_present_mask & 2;
    a = crew_present_mask & 1;
    main_count = a + (b != 0);
    a = total - main_count;
    if (main_count == 0) {
        return 0;
    }
    return a >= 2;
}
/* localdecomp:end func_L03_003B0238 */

/* localdecomp:start func_L03_003B0290 */
typedef struct {
    /* 0x000 */ u8 pad0[0x128];
    /* 0x128 */ int speaker;
    /* 0x12C */ int listener;
    /* 0x130 */ int step;
    /* 0x134 */ int wait_frames;
    /* 0x138 */ int cuboid;
    /* 0x13C */ u8 pad13C[0x190-0x13C];
    /* 0x190 */ int line0;
    /* 0x194 */ int line1;
    /* 0x198 */ int line2;
    /* 0x19C */ int line3;
} CrewChatterPvars;
extern char hero_position[];
extern StreamState sound_stream_state_003B0290;
int point_in_cuboid();
int rand_int();
void timer_tick();
int crew_chatter_possible_003B0290();
void crew_chatter_shuffle_003B0290();
int crew_chatter_pick();
void crew_companion_look_at_003B0290();
void crew_gesture_003B0290();
void crew_look_at_member_003B0290();
int crew_member_ready_to_speak_003B0290();
int crew_say_line_003B0290();
void crew_speech_play_preloaded_003B0290();

/* Runs the idle chatter while the hero is in the trigger cuboid: picks a four-line exchange
   between a speaker and a listener, plays the lines in turn with gestures and glances, then
   waits 300-700 ticks before the next. */
void crew_chatter_update(struct Moby *moby) {
    CrewChatterPvars *pvars = *(CrewChatterPvars **)&moby->pvar;
    if (point_in_cuboid(hero_position, pvars->cuboid, 0) == 0) {
        if (pvars->step != 0) {
            pvars->step = 7;
        }
        return;
    }
    if (pvars->step != 0) {
        if (crew_chatter_possible_003B0290() == 0) {
            return;
        }
    }
    switch (pvars->step) {
    case 0:
        pvars->wait_frames = 0xFA;
        crew_chatter_shuffle_003B0290(moby);
        pvars->step = 1;
    case 1:
        if (crew_chatter_pick(moby) != 0) {
            pvars->step = 2;
        }
        break;
    case 2:
        if (pvars->wait_frames == 0) {
            crew_companion_look_at_003B0290(moby, pvars->speaker, pvars->listener);
            crew_gesture_003B0290(moby, pvars->speaker, 0);
            crew_look_at_member_003B0290(moby, pvars->speaker, pvars->listener);
            if (pvars->listener == 0) {
                crew_companion_look_at_003B0290(moby, 0, pvars->speaker);
            }
            pvars->step = 3;
        }
        break;
    case 3:
        if (crew_member_ready_to_speak_003B0290(moby, pvars->speaker) != 0) {
            if (crew_say_line_003B0290(moby, pvars->line0, pvars->speaker) != 0) {
                pvars->step = 4;
            }
        }
        break;
    case 4:
        if (pvars->wait_frames == 0) {
            if (crew_say_line_003B0290(moby, pvars->line1, pvars->listener) != 0) {
                crew_companion_look_at_003B0290(moby, pvars->listener, pvars->speaker);
                crew_gesture_003B0290(moby, pvars->speaker, 5);
                crew_gesture_003B0290(moby, pvars->listener, 0);
                crew_look_at_member_003B0290(moby, pvars->listener, pvars->speaker);
                pvars->step = 5;
            }
        }
        break;
    case 5:
        if (pvars->wait_frames == 0) {
            if (crew_say_line_003B0290(moby, pvars->line2, pvars->speaker) != 0) {
                crew_gesture_003B0290(moby, pvars->speaker, 4);
                crew_gesture_003B0290(moby, pvars->listener, 1);
                pvars->step = 6;
            }
        }
        break;
    case 6:
        if (pvars->wait_frames == 0) {
            if (crew_say_line_003B0290(moby, pvars->line3, pvars->listener) != 0) {
                crew_gesture_003B0290(moby, pvars->speaker, 1);
                crew_gesture_003B0290(moby, pvars->listener, 2);
                pvars->step = 7;
            }
        }
        break;
    case 7:
        if (pvars->wait_frames == 0) {
            if (sound_stream_state_003B0290.channels[1].handle == 0 && sound_stream_state_003B0290.voice_request == -1 && sound_stream_state_003B0290.channels[2].handle == 0) {
                int pause = rand_int(300, 700);
                pvars->step = 1;
                pvars->wait_frames = (pause * 5 + 2) / 6;
                crew_gesture_003B0290(moby, pvars->speaker, 3);
                crew_gesture_003B0290(moby, pvars->listener, 3);
                crew_look_at_member_003B0290(moby, pvars->speaker, -1);
                crew_look_at_member_003B0290(moby, pvars->listener, -1);
                crew_companion_look_at_003B0290(moby, pvars->speaker, -1);
                crew_companion_look_at_003B0290(moby, pvars->listener, -1);
            }
        }
        break;
    }
    timer_tick(&pvars->wait_frames);
    crew_speech_play_preloaded_003B0290();
}
/* localdecomp:end func_L03_003B0290 */

/* localdecomp:start func_L03_003B05B0 */
/* Moves element 'n' of the array to the front, shifting the ones before it up, and returns it. */
s32 move_to_front(s32 *items, s32 index) {
    s32 value = items[index];
    s32 i;
    for (i = index; i > 0; i--) {
        items[i] = items[i - 1];
    }
    items[0] = value;
    return value;
}
/* localdecomp:end func_L03_003B05B0 */

/* localdecomp:start func_L03_003B05F0 */
s32 rand_below(s32);

/* Shuffles an array of 'arg1' words by making that many random swaps. */
void shuffle_words(s32 items, s32 count) {
    s32 *first_ptr;
    s32 *second_ptr;
    s32 value;
    s32 first;
    s32 swaps_left;

    if (count > 0) {
        swaps_left = count;
        do {
            swaps_left -= 1;
            first = rand_below(count);
            second_ptr = (rand_below(count) * 4) + items;
            first_ptr = (first * 4) + items;
            value = *first_ptr;
            *first_ptr = *second_ptr;
            *second_ptr = value;
        } while (swaps_left != 0);
    }
}
/* localdecomp:end func_L03_003B05F0 */

/* localdecomp:start func_L03_003B0670 */
s32 move_to_front(s32 *a, s32 n);
/* Searches 'a' from the back for a value that is also in 'b', skipping the first 'k' matches;
   moves it to the front and returns it, or -1. */
s32 pick_least_recent_in_set(s32 *queue, s32 count, s32 *allowed, s32 allowed_count, s32 skip) {
    s32 i, j, value;
    for (i = count - 1; i >= 0; i--) {
        value = queue[i];
        for (j = 0; j < allowed_count; j++) {
            if (value == allowed[j]) {
                if (skip-- <= 0) {
                    return move_to_front(queue, i);
                }
            }
        }
    }
    return -1;
}
/* localdecomp:end func_L03_003B0670 */

/* localdecomp:start func_L03_003B06F0 */
s32 move_to_front(s32 *a, s32 n);
/* Searches 'a' from the back for a value between 'lo' and 'hi', skipping the first 'skip'
   matches; moves it to the front and returns it, or -1. */
s32 pick_least_recent_in_range(s32 *queue, s32 count, s32 lo, s32 hi, s32 skip) {
    s32 i;
    for (i = count - 1; i >= 0; i--) {
        if (queue[i] >= lo && queue[i] <= hi) {
            if (skip-- <= 0) {
                return move_to_front(queue, i);
            }
        }
    }
    return -1;
}
/* localdecomp:end func_L03_003B06F0 */

/* localdecomp:start func_L03_003B0760 */
extern s32 crew_line_queues[];
extern s32 crew_speaker_queue;
extern s32 crew_listener_queue;
void shuffle_words(s32, s32);

/* Fills six queues of 30 entries with 0-29 and shuffles them, then shuffles the speaker and
   listener queues. */
void crew_chatter_shuffle(void) {
    s32 i;
    s32 j;
    s32 k;
    s32 offset;
    s32 *slot;
    s32 *queues;
    s32 stride_bytes = 0x78;
    s32 stride = 0x78;

    queues = crew_line_queues;
    i = 0;
    do {
        offset = i * stride;
        j = i + 1;
        slot = (s32 *)(offset + (s32)queues);
        slot += 29;
        for (k = 0x1d; k >= 0; k--) {
            *slot = k;
            slot--;
        }
        shuffle_words((s32)((u8 *)queues + i * stride_bytes), 30);
        i = j;
    } while (i < 6);
    shuffle_words((s32)&crew_speaker_queue, 4);
    shuffle_words((s32)&crew_listener_queue, 6);
}
/* localdecomp:end func_L03_003B0760 */
