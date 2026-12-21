#include "common.h"

typedef struct S_0067EF00 {
    s32 f0;
    s32 f4;
    s32 f8;
} S_0067EF00;

/* localdecomp:start func_L39_0067EF00 */
/*
 * mp_widget_state_set: Moves the widget into state v (stored at +4) and records in +8 which way
 * it moved: from state 2 to 3 gives 1, 3 to 4 gives 2, 3 to 2 gives 6, 4 to 3 gives 5, 4 to 5
 * gives 3 and 5 to 4 gives 4. Returns the previous state.
 */
s32 func_L39_0067EF00(S_0067EF00 *widget, s32 state) {
    s32 old_state = widget->f4;

    if (old_state == 2) {
        if (state == 3) {
            widget->f8 = 1;
        }
    } else if (old_state == 3) {
        if (state == 4) {
            widget->f8 = 2;
        } else if (state == 2) {
            widget->f8 = 6;
        }
    } else if (old_state == 4) {
        if (state == 3) {
            widget->f8 = 5;
        } else if (state == 5) {
            widget->f8 = 3;
        }
    } else if (old_state == 5) {
        if (state == 4) {
            widget->f8 = state;
        }
    }
    widget->f4 = state;
    return old_state;
}
/* localdecomp:end func_L39_0067EF00 */

/* localdecomp:start func_L39_0067EFA0 */
/*
 * mp_widget_state_notify: Calls the widget class's state-change method (vtable +0x1C) with the
 * state v when the widget crosses between the states below 3 and 3 and above, when v is 0, or
 * when the old state is outside 1 to 5. Returns the old state (+4). It does not store v.
 */
typedef struct V_0067EFA0 {
    u8 pad0[0x1c];
    void (*f1c)(void *, s32);
} V_0067EFA0;

typedef struct S_0067EFA0 {
    s32 f0;
    s32 f4;
    u8 pad8[0x58];
    V_0067EFA0 *f60;
} S_0067EFA0;

s32 func_L39_0067EFA0(S_0067EFA0 *widget, s32 state) {
    s32 old_state = widget->f4;

    if ((old_state >= 3 && state < 3) || (old_state < 3 && state >= 3) || state == 0 || old_state <= 0 || old_state >= 6) {
        widget->f60->f1c(widget, state);
    }
    return old_state;
}
/* localdecomp:end func_L39_0067EFA0 */

/* localdecomp:start func_L39_0067F010 */
/*
 * mp_widget_set_position: Stores a1 and a2 at +0x50 and +0x54 of the widget a0: its position
 * (func_L39_0067F8E8 adds it to the parent's).
 */
/* from rac2-decomp's func_00343028, renamed, constants adapted */
void func_L39_0067F010(u8 *widget, f32 x, f32 y) { *(f32 *)(widget + 0x50) = x; *(f32 *)(widget + 0x54) = y; }
/* localdecomp:end func_L39_0067F010 */

/* localdecomp:start func_L39_0067F020 */
/*
 * mp_widget_set_scale: Stores a1 and a2 at +0x58 and +0x5C of the widget a0: its scale (1.0
 * from the constructors; func_L39_0067F968 reads it).
 */
/* from rac2-decomp's func_00343028, renamed, constants adapted */
void func_L39_0067F020(u8 *widget, f32 scale_x, f32 scale_y) { *(f32 *)(widget + 0x58) = scale_x; *(f32 *)(widget + 0x5c) = scale_y; }
/* localdecomp:end func_L39_0067F020 */

/* localdecomp:start func_L39_0067F030 */
/*
 * Remembers object as the current menu object (D_001DBC4C) and passes it to func_003E82F8.
 */
extern void *D_001DBC4C_sda;
void func_003E82F8(void *);

/* from rac4-decomp's func_L01_00446AC0 */
void func_L39_0067F030(void *object) {
    D_001DBC4C_sda = object;
    func_003E82F8(object);
}
/* localdecomp:end func_L39_0067F030 */

/* localdecomp:start func_L39_0067F050 */
/*
 * Sets the first GUI slot number (D_001DBC50) to arg0 and marks no slot as taken yet
 * (D_001DBC58 = -1). func_L39_0067F100 takes the next slot from it.
 */
extern s32 D_001DBC50_sda;
extern s32 D_001DBC58_sda;

void func_L39_0067F050(s32 first_slot) {
    D_001DBC50_sda = first_slot;
    D_001DBC58_sda = -1;
}
/* localdecomp:end func_L39_0067F050 */

/* localdecomp:start func_L39_0067F060 */
/*
 * mp_menu_row_ids_begin: Starts a run of element ids: arg0 is the container and arg1 the first
 * id. It stores them (D_001DBC64, D_001DBC68, D_001DBC70, D_001DBC6C), makes the element arg1
 * (func_L01_00484A80) and attaches it to the container (func_003E8348). mp_menu_row_id_next
 * (func_L39_0067F0A0) hands out the following ids.
 */
/* from rac2-decomp style; NOTE: callee func_003E8348 declared s32 return (needed for $v1 choice) */
extern s32 D_001DBC64_sda;
extern s32 D_001DBC68_sda;
extern s32 D_001DBC6C_sda;
extern s32 D_001DBC70_sda;

void func_L01_00484A80_0067EF00(s32);
s32 func_003E8348(s32, s32);

void func_L39_0067F060(s32 container, s32 first_id) {
    D_001DBC64_sda = container;
    D_001DBC68_sda = first_id;
    D_001DBC70_sda = first_id;
    func_L01_00484A80_0067EF00(first_id);
    func_003E8348(D_001DBC64_sda, D_001DBC70_sda);
    D_001DBC6C_sda = D_001DBC70_sda;
}
/* localdecomp:end func_L39_0067F060 */

/* localdecomp:start func_L39_0067F0A0 */
/*
 * mp_menu_row_id_next: Returns the next element id of the run begun by mp_menu_row_ids_begin.
 * After every 17 ids it first makes a new element with the new id and attaches it to the first
 * container (func_003E8630), so ids come in groups of 17 chained into one another.
 */
extern s32 D_001DBC68_sda;
extern s32 D_001DBC6C_sda;
extern s32 D_001DBC70_sda;

void func_L01_00484A80_0067EF00(s32);
void func_003E8630(s32, s32);

s32 func_L39_0067F0A0(void) {
    if ((D_001DBC70_sda - D_001DBC68_sda) % 17 == 0) {
        D_001DBC70_sda = D_001DBC70_sda + 1;
        D_001DBC6C_sda = D_001DBC70_sda;
        func_L01_00484A80_0067EF00(D_001DBC70_sda);
        func_003E8630(D_001DBC68_sda, D_001DBC6C_sda);
    }
    D_001DBC70_sda = D_001DBC70_sda + 1;
    return D_001DBC70_sda;
}
/* localdecomp:end func_L39_0067F0A0 */

/* localdecomp:start func_L39_0067F100 */
/*
 * mp_menu_slot_push: Takes the next GUI slot: the first call takes the base slot D_001DBC50,
 * then slot numbers go up by one (4 goes to 13). Saves arg0 as the slot's root element
 * (D_001DBC54, D_001DBC60), makes it (func_L01_00484A80), attaches it (func_003E8348) and
 * returns the slot.
 */
extern s32 D_001DBC50_sda;
extern s32 D_001DBC54_sda;
extern s32 D_001DBC58_sda;
extern s32 D_001DBC5C_sda;
extern s32 D_001DBC60_sda;

void func_L01_00484A80_0067EF00(s32);
s32 func_003E8348(s32, s32);

s32 func_L39_0067F100(s32 root_id) {
    if (D_001DBC58_sda == -1) {
        D_001DBC58_sda = D_001DBC50_sda;
    } else if (D_001DBC58_sda == 4) {
        D_001DBC58_sda = 13;
    } else {
        D_001DBC58_sda++;
    }
    D_001DBC54_sda = root_id;
    D_001DBC60_sda = root_id;
    func_L01_00484A80_0067EF00(root_id);
    func_003E8348(D_001DBC58_sda, D_001DBC60_sda);
    D_001DBC5C_sda = D_001DBC60_sda;
    return D_001DBC58_sda;
}
/* localdecomp:end func_L39_0067F100 */

/* localdecomp:start func_L39_0067F168 */
/*
 * mp_menu_slot_pop: Releases the current GUI slot (func_L39_006121B0) and steps back to the one
 * before it (13 goes back to 4). Returns the slot that was released.
 */
extern s32 D_001DBC58_sda;

void func_L39_006121B0(s32);

s32 func_L39_0067F168(void) {
    s32 slot;

    slot = D_001DBC58_sda;
    func_L39_006121B0(slot);
    if (D_001DBC58_sda == 13) {
        D_001DBC58_sda = 4;
    } else {
        D_001DBC58_sda = D_001DBC58_sda - 1;
    }
    return slot;
}
/* localdecomp:end func_L39_0067F168 */

/* localdecomp:start func_L39_0067F1B0 */
/*
 * mp_menu_slot_next_id: Returns the next element id of the current slot, as mp_menu_row_id_next
 * does for the other run: every 17th id first makes a group element and chains it to the slot's
 * root.
 */
extern s32 D_001DBC54_sda;
extern s32 D_001DBC5C_sda;
extern s32 D_001DBC60_sda;

void func_L01_00484A80_0067EF00(s32);
void func_003E8630(s32, s32);

s32 func_L39_0067F1B0(void) {
    if ((D_001DBC60_sda - D_001DBC54_sda) % 17 == 0) {
        D_001DBC60_sda = D_001DBC60_sda + 1;
        D_001DBC5C_sda = D_001DBC60_sda;
        func_L01_00484A80_0067EF00(D_001DBC60_sda);
        func_003E8630(D_001DBC54_sda, D_001DBC5C_sda);
    }
    D_001DBC60_sda = D_001DBC60_sda + 1;
    return D_001DBC60_sda;
}
/* localdecomp:end func_L39_0067F1B0 */

/* localdecomp:start func_L39_0067F210 */
/*
 * mp_chat_message_handle: Handles one received text message (this, a message object with the
 * sender name at +0x1C, the owner at +0x18, the kind at +0x3C and the UTF-8 text at +0x40). The
 * text is converted to the game code page (text_from_utf8_n). Kind 0 (when D_L39_0024D764
 * allows it) is formatted with the sender name and added to the chat log with mp_chat_text_add.
 * Kind 1 (when D_L39_0024D765 allows it) depends on the first letter of the text: 'V' and 'C'
 * go on as they are, 'N' reads two numbers into the player record at +0x478 and +0x480, 'R'
 * reads one into +0x470 and sets +0x490, anything else is formatted with an 'M' and the sender
 * name. These (but not 'N' and 'R') go to the notice queue (mp_notice_queue_add).
 */
typedef struct {
    u8 pad0[0x470];
    s32 f470;
    s32 f474;
    s32 f478;
    s32 f47C;
    s32 f480;
    u8 pad484[0x490 - 0x484];
    u8 f490;
} P_0067F210;
typedef struct {
    u8 pad0[0xAC];
    P_0067F210 *fAC;
} G_0067F210;
typedef struct {
    u8 pad0[0x18];
    s32 f18;
    char f1C[0x20];
    s32 f3C;
    char f40[1];
} S_0067F210;

__asm__(".extern D_L39_00247914, 16");
extern G_0067F210 *D_L39_00247914;
extern u8 D_L39_003729C0[];
extern char D_L39_00247308[];
extern char D_L39_00247390[];
extern char D_L39_00247398[];
__asm__(".extern D_L39_0024D764, 16");
extern u8 D_L39_0024D764;
__asm__(".extern D_L39_0024D765, 16");
extern u8 D_L39_0024D765;
extern s32 func_00120884(char *);
extern void func_L39_005958F8(u8 *, char *, s32);
extern void func_0011D534(void *, s32, s32);
extern s32 func_00120048(void *, char *, ...);
extern s32 func_001200E0(void *, char *, ...);
extern char *func_001206F4(void *, void *);
extern void func_L39_0067F3B8(s32, char *);
extern void func_L39_0067F648(s32, char *);

void func_L39_0067F210(S_0067F210 *msg) {
    char line[0x70];
    s32 num_a;
    s32 num_b;
    s32 num_c;

    func_L39_005958F8(D_L39_003729C0, msg->f40, func_00120884(msg->f40));
    if (msg->f3C == 0 && D_L39_0024D764 != 0) {
        func_0011D534(line, 0, 0x70);
        func_00120048(line, D_L39_00247390, msg->f1C, D_L39_003729C0);
        func_L39_0067F3B8(msg->f18, line);
    } else if (msg->f3C == 1 && D_L39_0024D765 != 0) {
        if (D_L39_003729C0[0] == 'V' || D_L39_003729C0[0] == 'C') {
            func_001206F4(line, D_L39_003729C0);
        } else if (D_L39_003729C0[0] == 'N') {
            P_0067F210 *player;
            s32 x;
            s32 y;
            func_001200E0(D_L39_003729C0 + 1, D_L39_00247308, &num_a);
            func_001200E0(D_L39_003729C0 + 9, D_L39_00247308, &num_b);
            x = num_a;
            y = num_b;
            player = D_L39_00247914->fAC;
            player->f478 = x;
            player->f480 = y;
            return;
        } else if (D_L39_003729C0[0] == 'R') {
            P_0067F210 *player = D_L39_00247914->fAC;
            func_001200E0(D_L39_003729C0 + 1, D_L39_00247308, &num_c);
            player->f470 = num_c;
            player->f490 = 1;
            return;
        } else {
            func_00120048(line, D_L39_00247398, 'M', msg->f1C, D_L39_003729C0 + 1);
        }
        func_L39_0067F648(msg->f18, line);
    }
}
/* localdecomp:end func_L39_0067F210 */
