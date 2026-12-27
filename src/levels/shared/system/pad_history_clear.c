#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001dfb40.h"
#include "names/variants/levels/shared/system/pad_history_clear.h"
#include "structs/moby.h"
#include "structs/shared_system_records.h"

LINKER_REMNANT("asm/levels", func_L01_00460270);

/* localdecomp:start func_L01_004602C0 */
typedef struct {
    s32 text;
    u16 action;
    s16 next;
    s16 kind;
    s16 test;
    s16 yes;
    s16 next2;
    u16 flags;
    u8 pad12[10];
} TalkNode;
typedef struct {
    u8 pad0[4];
    u16 previous;
    u8 pad6[2];
    u8 flag;
    u8 pad9[0x36 - 9];
    s16 current;
    s32 time;
    TalkNode *nodes;
} TalkTree;
typedef struct {
    /* 0x00 */ char *v[6];
} TalkPriceSeparators;
typedef struct {
    u8 pad0[0x7C];
    s32 value;
    u8 pad80[0x10];
    u16 cost;
    u8 pad92[0xF0 - 0x92];
} TalkWeaponRow;

extern s32 frame_counter;
typedef struct {
    void *obj;
    TalkTree *state;
} TalkContext;
extern TalkContext scene_talker_moby;
__asm__(".extern D_L01_001DFC18, 16");
extern s32 frame_counter_004602C0;
__asm__(".extern D_L01_001DFB40_004602C0, 16");
extern s32 talk_text_id;
typedef struct {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
} Pair;
extern Pair D_L01_001DFC20_004602C0;
__asm__(".extern D_L01_001DFC20_004602C0, 16");
__asm__(".extern D_L01_001DFC24, 16");
extern TalkPriceSeparators talk_price_separators;
extern char talk_price_format[];
extern char talk_price_placeholder[];
extern u8 item_weapon_rows[];
extern u8 item_owned[];
extern u8 item_new[];
extern s32 player_bolts[];
extern s16 sewer_crystals_carried[];
extern u8 movie_language[];
extern TalkWeaponRow weapon_table_l01[];
extern s32 titanium_bolts_left(void);

static __inline__ s32 condition_004602C0(TalkNode *node) {
    extern s32 titanium_bolts_left(void);
    s32 result;
    switch ((s16)(node->kind - 1)) {
        case 0: { s16 t=node->test; TalkWeaponRow *r=&weapon_table_l01[item_weapon_rows[t]]; s32 have=player_bolts[0]; return r->value<=have; }
        case 1: return item_owned[node->test]!=0;
        case 2: { s32 ready=0; if (item_owned[node->test]) ready=!item_new[node->test]; return ready; }
        case 4: return titanium_bolts_left()>=node->test;
        case 5:
            result=0;
            { s16 t=node->test; if (player_bolts[0]>=weapon_table_l01[item_weapon_rows[t]].cost) result=titanium_bolts_left()>=4; }
            return result;
        case 6: return sewer_crystals_carried[0]>=node->test;
        default: return 0;
    }
}
/* Runs one step of a scripted message tree: on advance it moves to the next node and may request
   a game mode, then shows the node's text (filling in a price for kind 6) and branches on the
   node's condition about bolts, items or progress. */
void talk_tree_step(struct Moby *moby, TalkTree *dialog, s32 advance) {
    extern void game_mode_push(s32, s32, s32, s32, s32);
    extern char *text_get(s32);
    extern void libc_strcpy(char *, char *);
    extern char *func_0011BD18(char *, char *);
    extern s32 libc_sprintf(char *, char *, ...);
    extern void hud_message_show_holding_slot(char *);
    char text[256];
    TalkPriceSeparators words;
    char number[32];
    TalkNode *node = &dialog->nodes[dialog->current];
    TalkNode *next_node;
    s32 result;
    s16 next;
    u16 flags;

    if (dialog->nodes == 0) return;
    if (advance) {
        dialog->previous = dialog->current;
        dialog->time = frame_counter;
        if (dialog->current != node->next) {
            next_node = &dialog->nodes[node->next];
            flags = node->flags;
            dialog->current = node->next;
            node = next_node;
            dialog->flag = node->flags & 1;
            if (flags & 4) {
                scene_talker_moby.obj = moby;
                scene_talker_moby.state = dialog;
                if (node->action & 0x4000)
                    game_mode_push(1, 1, 0, (s16)(node->action ^ 0x4000), 0);
                else
                    game_mode_push(2, 1, (s16)node->action, 0, 0);
            }
        }
    }
    if (dialog->current == -1) return;
    *(u32 *)&talk_text_id = node->text;
    if (node->kind == 6) {
        char *insert;
        s32 price;

        words = talk_price_separators;
        libc_strcpy((char *)0x70000000, text_get(node->text));
        insert = func_0011BD18((char *)0x70000000, talk_price_placeholder);
        if (insert) insert[1] = 's';
        price = weapon_table_l01[item_weapon_rows[node->test]].cost;
        libc_sprintf(number, talk_price_format, price / 1000, words.v[movie_language[0] % 6], price % 1000);
        libc_sprintf(text, (char *)0x70000000, number);
    } else {
        libc_sprintf(text, text_get(node->text));
    }
    if (D_L01_001DFC20_004602C0.unk_04) hud_message_show_holding_slot(text);
    if (node->kind == 0) return;
    result = condition_004602C0(node);
    if (result) next = node->yes;
    else next = node->next2;
    if (next != dialog->current) {
        dialog->current = next;
        dialog->time = frame_counter_004602C0;
        node = &dialog->nodes[next];
        dialog->flag = node->flags & 1;
        talk_tree_step(moby, dialog, 0);
    }
}
/* localdecomp:end func_L01_004602C0 */

/* localdecomp:start func_L01_004606A8 */
extern u8 pad_states[];
/* Empties a pad's frame history (pad 0 when none is given). */
void pad_history_clear(u8 *pad) {
    struct PadHistoryClearHistory *history = pad;
    if (history == 0) {
        history = pad_states;
    }
    history->unk_18E = 0;
    history->unk_190 = 0;
}
/* localdecomp:end func_L01_004606A8 */

LINKER_REMNANT("asm/levels", func_L01_004606C8);

/* localdecomp:start func_L01_004606E8 */
typedef struct {
    u8 pad_0[0x18E];
    s16 ring_pos;                  /* 0x18E: this frame's slot in the rings */
    s32 ring_filled;               /* 0x190: frames recorded so far */
    u8 pad_194[0x1E0 - 0x194];
    u32 press_ring[30];            /* 0x1E0: button presses per frame */
} PadPressHistory;


/*
 * Whether any button of mask was pressed in the last frames frames (pad 0 is the first pad);
 * frames_ago, when given, gets how many frames ago (0 is this frame). A pad's 30-frame histories
 * (the per-frame pad update fills them).
 */
u32 pad_pressed_within(u32 mask, s32 frames, s32 *frames_ago, PadPressHistory *pad) {
    s32 back;

    if (pad == 0) pad = (PadPressHistory *)pad_states;
    if (pad->ring_filled < frames) frames = pad->ring_filled;
    frames++;
    for (back = 1; back < frames; back++) {
        s32 slot = (pad->ring_pos - back + 30) % 30;
        if (pad->press_ring[slot] & mask) {
            if (frames_ago != 0) *frames_ago = back - 1;
            return pad->press_ring[slot] & mask;
        }
    }
    return 0;
}
/* localdecomp:end func_L01_004606E8 */

/* localdecomp:start func_L01_00460778 */
/* pad_pressed_close: 1 when both masks were pressed in the last frames frames and their
 * presses were less than limit frames apart (the game's integer abs, abs_asm from
 * include/vu0.h). */
#include "vu0.h"

/* Returns whether both buttons were pressed in the last `frames` frames, less than `limit` frames
   apart. */
s32 pad_pressed_together(u32 mask_a, u32 mask_b, s32 frames, s32 limit, PadPressHistory *pad) {
    s32 together = 0;
    s32 frames_ago[2];

    if (pad_pressed_within(mask_a, frames, &frames_ago[0], pad) && pad_pressed_within(mask_b, frames, &frames_ago[1], pad)) {
        together = abs_asm(frames_ago[0] - frames_ago[1]) < limit;
    }
    return together;
}
/* localdecomp:end func_L01_00460778 */

LINKER_REMNANT("asm/levels", func_L01_00460810);

/* localdecomp:start func_L01_00460818 */
typedef struct {
    u8 pad_0[0x18E];
    s16 ring_pos;                  /* 0x18E: this frame's slot in the rings */
    s32 ring_filled;               /* 0x190: frames recorded so far */
    u8 pad_194[0x258 - 0x194];
    f32 angle_ring[30];            /* 0x258: left stick angle per frame */
} PadStickHistory;


/*
 * The left stick's angle frames back in the pad's ring (1 is this frame; pad 0 is the first pad).
 */
f32 pad_stick_angle_back(s32 back, PadStickHistory *pad) {
    PadStickHistory *p;

    if (pad != 0) p = pad;
    else p = (PadStickHistory *)pad_states;
    if (p->ring_filled < back) back = p->ring_filled;
    return p->angle_ring[(p->ring_pos - back + 30) % 30];
}
/* localdecomp:end func_L01_00460818 */
