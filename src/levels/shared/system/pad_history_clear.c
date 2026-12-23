#include "common.h"

LINKER_REMNANT("asm/levels", func_L01_00460270);

/* localdecomp:start func_L01_004602C0 */
typedef struct {
    s32 text;
    u16 action;
    s16 next;
    s16 kind;
    s16 test;
    s16 yes;
    s16 no;
    u16 flags;
    u8 pad12[10];
} Node_004602C0;
typedef struct {
    u8 pad0[4];
    u16 previous;
    u8 pad6[2];
    u8 flag;
    u8 pad9[0x36 - 9];
    s16 current;
    s32 time;
    Node_004602C0 *nodes;
} State_004602C0;
typedef struct { char *v[6]; } Words_004602C0;
typedef struct {
    u8 pad0[0x7C];
    s32 value;
    u8 pad80[0x10];
    u16 cost;
    u8 pad92[0xF0 - 0x92];
} Row_004602C0;

extern s32 D_L01_001DFB40;
typedef struct {
    void *obj;
    State_004602C0 *state;
} ActionContext_004602C0;
extern ActionContext_004602C0 D_L01_001DFC18;
__asm__(".extern D_L01_001DFC18, 16");
extern s32 D_L01_001DFB40_004602C0;
__asm__(".extern D_L01_001DFB40_004602C0, 16");
extern s32 D_L01_001DFC24;
typedef struct { s32 f0; s32 f4; } Pair_004602C0;
extern Pair_004602C0 D_L01_001DFC20_004602C0;
__asm__(".extern D_L01_001DFC20_004602C0, 16");
__asm__(".extern D_L01_001DFC24, 16");
extern Words_004602C0 D_L01_001D7E38;
extern char D_L01_001D7E60[];
extern char D_L01_001D7E70[];
extern u8 D_001425C0[];
extern u8 D_00142CA0[];
extern u8 D_00142D40[];
extern s32 D_00142660[];
extern s16 D_001426A2[];
extern u8 D_00143A07[];
extern Row_004602C0 D_L01_002C5600[];
extern s32 func_L01_004526F8(void);

static __inline__ s32 condition_004602C0(Node_004602C0 *node) {
    extern s32 func_L01_004526F8(void);
    s32 result;
    switch ((s16)(node->kind - 1)) {
        case 0: { s16 t=node->test; Row_004602C0 *r=&D_L01_002C5600[D_001425C0[t]]; s32 have=D_00142660[0]; return r->value<=have; }
        case 1: return D_00142CA0[node->test]!=0;
        case 2: { s32 ready=0; if (D_00142CA0[node->test]) ready=!D_00142D40[node->test]; return ready; }
        case 4: return func_L01_004526F8()>=node->test;
        case 5:
            result=0;
            { s16 t=node->test; if (D_00142660[0]>=D_L01_002C5600[D_001425C0[t]].cost) result=func_L01_004526F8()>=4; }
            return result;
        case 6: return D_001426A2[0]>=node->test;
        default: return 0;
    }
}
/* Runs one step of a scripted message tree: on advance it moves to the next node and may request
   a game mode, then shows the node's text (filling in a price for kind 6) and branches on the
   node's condition about bolts, items or progress. */
void func_L01_004602C0(void *moby, State_004602C0 *dialog, s32 advance) {
    extern void func_003A0EC0(s32, s32, s32, s32, s32);
    extern char *func_00381FF0(s32);
    extern void func_0011B754(char *, char *);
    extern char *func_0011BD18(char *, char *);
    extern s32 func_0011B2E8(char *, char *, ...);
    extern void func_L01_0041D0F8(char *);
    char text[256];
    Words_004602C0 words;
    char number[32];
    Node_004602C0 *node = &dialog->nodes[dialog->current];
    Node_004602C0 *next_node;
    s32 result;
    s16 next;
    u16 flags;

    if (dialog->nodes == 0) return;
    if (advance) {
        dialog->previous = dialog->current;
        dialog->time = D_L01_001DFB40;
        if (dialog->current != node->next) {
            next_node = &dialog->nodes[node->next];
            flags = node->flags;
            dialog->current = node->next;
            node = next_node;
            dialog->flag = node->flags & 1;
            if (flags & 4) {
                D_L01_001DFC18.obj = moby;
                D_L01_001DFC18.state = dialog;
                if (node->action & 0x4000)
                    func_003A0EC0(1, 1, 0, (s16)(node->action ^ 0x4000), 0);
                else
                    func_003A0EC0(2, 1, (s16)node->action, 0, 0);
            }
        }
    }
    if (dialog->current == -1) return;
    *(u32 *)&D_L01_001DFC24 = node->text;
    if (node->kind == 6) {
        char *insert;
        s32 price;

        words = D_L01_001D7E38;
        func_0011B754((char *)0x70000000, func_00381FF0(node->text));
        insert = func_0011BD18((char *)0x70000000, D_L01_001D7E70);
        if (insert) insert[1] = 's';
        price = D_L01_002C5600[D_001425C0[node->test]].cost;
        func_0011B2E8(number, D_L01_001D7E60, price / 1000, words.v[D_00143A07[0] % 6], price % 1000);
        func_0011B2E8(text, (char *)0x70000000, number);
    } else {
        func_0011B2E8(text, func_00381FF0(node->text));
    }
    if (D_L01_001DFC20_004602C0.f4) func_L01_0041D0F8(text);
    if (node->kind == 0) return;
    result = condition_004602C0(node);
    if (result) next = node->yes;
    else next = node->no;
    if (next != dialog->current) {
        dialog->current = next;
        dialog->time = D_L01_001DFB40_004602C0;
        node = &dialog->nodes[next];
        dialog->flag = node->flags & 1;
        func_L01_004602C0(moby, dialog, 0);
    }
}
/* localdecomp:end func_L01_004602C0 */

/* localdecomp:start func_L01_004606A8 */
extern u8 D_L01_001CD0C0[];
/* Empties a pad's frame history (pad 0 when none is given). */
void func_L01_004606A8(u8 *pad) {
    u8 *history = pad;
    if (history == 0) {
        history = (u8 *)D_L01_001CD0C0;
    }
    *(s16 *)(history + 0x18E) = 0;
    *(s32 *)(history + 0x190) = 0;
}
/* localdecomp:end func_L01_004606A8 */

LINKER_REMNANT("asm/levels", func_L01_004606C8);

/* localdecomp:start func_L01_004606E8 */
/* A pad's 30-frame histories (the per-frame pad update fills them). */
typedef struct {
    u8 pad_0[0x18E];
    s16 ring_pos;                  /* 0x18E: this frame's slot in the rings */
    s32 ring_filled;               /* 0x190: frames recorded so far */
    u8 pad_194[0x1E0 - 0x194];
    u32 press_ring[30];            /* 0x1E0: button presses per frame */
} Pad_4606E8;

extern u8 D_L01_001CD0C0[];

/* pad_pressed_within: whether any button of mask was pressed in the last frames frames (pad 0
 * is the first pad); frames_ago, when given, gets how many frames ago (0 is this frame). */
u32 func_L01_004606E8(u32 mask, s32 frames, s32 *frames_ago, Pad_4606E8 *pad) {
    s32 back;

    if (pad == 0) pad = (Pad_4606E8 *)D_L01_001CD0C0;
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

s32 func_L01_00460778(u32 mask_a, u32 mask_b, s32 frames, s32 limit, Pad_4606E8 *pad) {
    s32 together = 0;
    s32 frames_ago[2];

    if (func_L01_004606E8(mask_a, frames, &frames_ago[0], pad) && func_L01_004606E8(mask_b, frames, &frames_ago[1], pad)) {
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
} Pad_460818;

extern u8 D_L01_001CD0C0[];

/* pad_stick_angle_back: the left stick's angle frames back in the pad's ring (1 is this
 * frame; pad 0 is the first pad). */
f32 func_L01_00460818(s32 back, Pad_460818 *pad) {
    Pad_460818 *p;

    if (pad != 0) p = pad;
    else p = (Pad_460818 *)D_L01_001CD0C0;
    if (p->ring_filled < back) back = p->ring_filled;
    return p->angle_ring[(p->ring_pos - back + 30) % 30];
}
/* localdecomp:end func_L01_00460818 */
