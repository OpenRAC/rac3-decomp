#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/save/save_card_state_saving.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
/* --- end of declarations from other files --- */

/* declarations of 39A9A8.c's earlier functions (tools/port_from_us.py) */
extern void fill_words(void *, s32, s32);
extern u8 gadget_buffer_area[];
extern s32 gadget_next_slot;
typedef struct { u8 pad[0x34]; s32 arr[8]; } GadgetResidentSlots;
extern GadgetResidentSlots gadget_buffer_area_0039AB28;
typedef struct { s32 f0; s32 f4; } S_00395958;
typedef struct { s32 f0; s32 f4; s32 f8; s32 fC; s32 f10; } GadgetTocEntry;
typedef struct { u8 pad[0x458C]; s32 g458C; GadgetTocEntry el[0x30]; } GadgetTocView;
typedef struct { s32 w0; s32 w4; s32 w8; s32 wC; } GadgetSoundDma;
typedef struct { s32 f0; s32 f4; u8 *f8; } GadgetReadRequest;
extern GadgetTocView disc_toc_0039AB78;
extern void gadget_read_done();
extern void flush_cache_syscall();
extern s32 sif_set_dma_syscall();
extern s32 sif_dma_status_syscall();
extern s32 disc_read_start_callback();
typedef struct { s32 f0; s32 f4; s32 f8; s32 fC; s32 f10; } E_00395AC8;
typedef struct { u8 pad[0x458C]; s32 g458C; E_00395AC8 el[0x30]; } S_00395AC8;
extern S_00395AC8 disc_toc_0039AC98;
typedef struct { u8 pad[0x34]; s32 f34[3]; } T_00395AC8;
extern T_00395AC8 gadget_buffer_area_0039AC98;
extern s32 D_001D6000_0039AC98;
extern u8 D_001D6004_0039AC98;
extern u8 D_001D6008_0039AC98;
extern s32 disc_read_start_callback();
extern void gadget_read_done();
extern void gadget_sounds_read();
typedef struct { s32 k; u8 pad[0x10]; } E_395BC0;
typedef struct { u8 pad[0x4590]; E_395BC0 e[0x30]; } S_395BC0;
typedef struct { u8 d[0xC800]; } GadgetSlotBuffer;
typedef struct { u8 pad[0x34]; s32 f34[3]; GadgetSlotBuffer blk[1]; } GadgetSlotArea;
extern S_395BC0 disc_toc_0039AD90;
extern GadgetSlotArea gadget_buffer_area_0039AD90;
typedef struct { u8 pad[0x10]; s32 f10; u8 pad2[0xDC]; } WeaponGadgetEntry;
typedef struct { s32 id; s32 pad[4]; } F_395C48;
typedef struct { u8 pad[0x4590]; F_395C48 e[0x30]; } S_395C48;
typedef struct { u8 pad[0x34]; s32 v[3]; } T_395C48;
typedef struct { u8 pad[0x25F8]; s32 f25F8; u8 pad2[0x18]; s32 f2614; } HeroGadgetView;
extern HeroGadgetView hero;
extern u8 item_weapon_rows[];
extern s32 recent_gun_second[];
extern s16 disc_read_state[];
extern WeaponGadgetEntry weapon_table[];
extern S_395C48 disc_toc_0039AE18;
extern T_395C48 gadget_buffer_area_0039AE18;
extern s32 gadget_is_ready(s32);
typedef struct { s32 id; s32 pad[4]; } E_395E18;
typedef struct { u8 pad[0x4590]; E_395E18 e[0x30]; } S_395E18;
typedef struct { u8 pad[0x34]; s32 v[3]; } T_395E18;
extern S_395E18 disc_toc[];
extern T_395E18 gadget_buffer_area_short[];
typedef struct { u8 *data; u8 *clut; u8 pad8[0xC]; s32 f14; u8 pad18[0x34]; s32 tw; s32 th; u8 pad54[4]; } T_395EB8;
typedef struct { u8 *data; s16 f4; s16 f6; u8 *clut; u8 tw; u8 th; s16 fE; } E_395EB8;
extern s32 vram_alloc_ptr;
extern s32 texture_upload_count;
extern E_395EB8 texture_upload_queue[];
typedef struct { u8 p0[8]; s32 f8; u8 pC[4]; s32 f10; u8 p14[0x10]; s32 f24; u8 p28[0x144]; s32 f16C; } S_395FF0;
extern S_395FF0 memory_card_state_0039B1C0[];
extern u8 save_card_trouble_0039B1C0;
extern s32 save_card_step_g_00395FF0;
extern s32 save_card_step_0039B1C0;
extern volatile s32 save_screen_flags_0039B1C0;
extern s32 save_screen_state_frames_g_00395FF0;
extern s32 save_screen_state_frames;
extern void (*save_card_state_handlers[])(void);
typedef struct {
    u8 pad0[0x10];
    s32 f10;
    u8 pad1[0x150];
    s32 f164;
    s32 f168;
    u8 pad2[0x10];
    s32 f17c;
} SaveCardJobView;
extern SaveCardJobView memory_card_state;
extern s32 save_card_step[];
typedef struct { 
    u8 pad[0x10]; 
    s32 f10; 
    u8 pad2[0x150]; 
    s32 f164; 
    s32 f168; 
    u8 pad3[0x10]; 
    s32 f17C; 
} S_142430x;
extern S_142430x memory_card_state_short;
extern s32 save_card_step_g;
typedef struct { u8 p0[8]; s32 f8; u8 pC[4]; s32 f10; u8 p14[0x168]; s32 f17C; } S_142430_00396120;
extern S_142430_00396120 memory_card_state_0039B2F0;
extern s32 save_card_step_00396122;
extern s32 save_screen_flags_00396122;
extern s32 save_card_step_0039B2F0;
extern s32 save_screen_flags_0039B2F0;
extern s32 save_card_step_0039B418;
extern s32 (*save_card_load_done_callback_0039B418)();
typedef struct { u8 pad0[0x16C]; s32 f16C; u8 pad170[0xC]; s32 f17C; } S_00142430_00396248_00396248;
extern S_00142430_00396248_00396248 memory_card_state_0039B418[];
extern u8 save_screen_flags_0039B468;
extern s32 save_card_step_0039B468;
extern S_142430x memory_card_state_short;
extern s32 save_card_step_g;
extern S_142430x memory_card_state_short;
extern s32 save_card_step_g;
extern s32 memory_card_state_0039B4E0[];
extern s32 save_card_step_0039B4E0;
extern s32 save_screen_flags_0039B4E0;
typedef struct { u32 b0:1, b1:1, b2:1, b3:1, b4:1, b5:1, b6:1, b7:1, b8:1, b9:1, b10:1, b11:1, b12:1, b13:1, b14:1, rest:17; } SaveCardFlagBits;
extern SaveCardFlagBits save_screen_flags_f;
extern s32 memory_card_type[];
extern u8 D_001D5BDD;
extern s32 save_card_step_g;
extern s32 memory_card_state_0039B598[];
extern s32 save_card_step_0039B598;
extern s32 save_screen_flags_0039B598;
extern u8 front_end_active;
extern void save_card_clear_answers(void);
extern S_142430x memory_card_state_short;
extern s32 save_card_step_g;
typedef struct { u8 pad[0x15C]; s32 x15C; s32 x160; s32 x164; s32 x168; s32 x16C; } S_396488;
extern S_396488 memory_card_state_0039B658[];
extern s32 save_screen_flags_0039B658;
extern s32 save_card_step_0039B658;
extern s32 memory_card_type[];
extern s32 save_screen_flags_0039B6B8;
extern s32 save_card_step_0039B6B8;
typedef struct { u32 b0:11; u32 f11:1; u32 rest:20; } S_396538;
extern s32 memory_card_state_0039B708[];
extern s32 save_card_step_0039B708;
extern union { s32 i; S_396538 b; } D_001D4CEC_0039B708;
typedef struct { u8 p0[8]; s32 f8; s32 fC; u8 p10[8]; s16 h18; u8 p1A[6]; s32 f20; u8 p24[0x15C - 0x24]; s32 f15C; u8 p160[4]; s32 f164; u8 p168[4]; s32 f16C; } S_396590;
extern S_396590 memory_card_state_0039B760[];
extern s32 save_card_step_0039B760;
typedef struct { u8 pad0[0x10]; s32 x10; u8 pad[0x15C-0x14]; s32 x15C; s32 x160; s32 x164; s32 x168; s32 x16C; } S_396628;
extern S_396628 memory_card_state_0039B7F8[];
extern s32 save_screen_flags_0039B7F8;
extern s32 save_card_step_0039B7F8;
typedef struct { u8 p0[8]; s32 f8; s32 fC; u8 p10[8]; s16 f18; u8 p1A[2]; s32 f1C; s32 f20; u8 p24[0x138]; s32 f15C; u8 p160[4]; s32 f164; u8 p168[4]; s32 f16C; } S_142430_00396680;
extern S_142430_00396680 memory_card_state_0039B850;
extern s32 save_screen_flags_00396682;
extern s32 save_screen_flags_0039B850;
extern s32 save_card_step_0039B850;
extern void (*save_card_create_done_callback_0039B850)(void);
extern s32 save_card_chosen_slot_0039B850;
extern s32 memory_card_type[];
extern s32 save_card_step_g;
extern s32 save_screen_flags_g;
extern s32 memory_card_type[];
extern s32 save_screen_flags_0039B990;
extern s32 save_card_step_0039B990;
extern u8 front_end_active;
typedef struct { u8 pad[0x15C]; s32 x15C; s32 x160; s32 x164; s32 x168; s32 x16C; } S_396830;
extern S_396830 memory_card_state_0039BA00[];
extern s32 save_screen_flags_0039BA00;
extern s32 save_card_step_0039BA00;
typedef struct { u8 pad[0x18]; s16 f18; u8 padA[0x12E]; s32 f148; u8 padB[0x10]; s32 f15C; u8 pad2[4]; s32 f164; u8 pad3[4]; s32 f16C; } S_396890;
extern S_396890 memory_card_state_0039BA60;
extern s32 save_screen_flags_0039BA60;
extern s32 save_card_step_0039BA60;
typedef struct { u8 pad[0x18]; u16 h18; u8 pad2[0x15C - 0x1A]; s32 x15C; s32 pad4; s32 x164; } S_3968F8;
extern S_3968F8 memory_card_state_0039BAC8[];
extern void (*save_card_save_start_callback_0039BAC8)(void);
extern u16 save_card_request_slot;
extern s32 save_card_step_0039BAC8;
extern s32 save_screen_flags_0039BAC8;
extern void save_card_clear_answers(void);
typedef struct { u8 pad[0x18]; u16 h18; u8 pad2[0x148 - 0x1A]; s32 x148; u8 pad3[0x10]; s32 x15C; s32 pad4; s32 x164; } S_3969B8;
extern S_3969B8 memory_card_state_0039BB88[];
extern void (*save_card_load_start_callback)(void);
extern u16 save_card_request_slot;
extern s32 save_card_step_0039BB88;
typedef struct { u8 pad[8]; s32 f8; u8 pad2[0x170]; s32 f17C; } S_142430_396A28;
extern S_142430_396A28 memory_card_state_0039BBF8;
extern s32 save_card_step_0039BBF8;
extern s32 save_screen_flags_0039BBF8;
extern s32 save_screen_flags[];
extern s32 save_card_step[];
extern void (*save_card_create_done_callback)(void);
extern s32 save_screen_flags[];
extern s32 save_card_step[];
extern s32 memory_card_type[];
extern s32 save_card_step_0039BD20;
extern void (*save_card_load_done_callback)(void);
extern s32 save_screen_flags[];
extern s32 save_card_step[];
typedef struct { u8 pad[0x15C]; s32 f15C; u8 pad2[4]; s32 f164; u8 pad3[4]; s32 f16C; } S_396BC0;
extern S_396BC0 memory_card_state_0039BD90;
extern s32 save_screen_flags_0039BD90;
extern s32 save_card_step_0039BD90;
extern s32 save_screen_flags[];
extern s32 save_card_step[];

/* localdecomp:start func_0039BE18 */
__asm__(".extern D_001D62F8, 4");
typedef struct { u8 pad0[0x24]; s32 f24; u8 pad28[0x15C - 0x28]; s32 f15C; s32 pad160; s32 f164; s32 pad168; s32 f16C; u8 pad170[0xC]; s32 f17C; } SaveCardWaitView;
extern SaveCardWaitView memory_card_state_0039BE18[];
extern void (*save_card_save_done_callback)();
extern s32 save_card_step_0039BE18;
extern s32 save_screen_flags_0039BE18;
/* Save screen state 25: waits for the save to finish, then shows the failure message or returns
   to state 1, and runs the after-save callback once. */
void save_card_state_saving(void) {
    SaveCardWaitView *card = memory_card_state_0039BE18;
    s32 flags = save_screen_flags_0039BE18 & ~2;
    save_screen_flags_0039BE18 = flags;
    if (card->f15C == 2) {
        if (card->f164 < 0) {
            if (card->f16C != 0 || card->f24 != 0) {
                card->f17C = 0;
                save_screen_flags_0039BE18 = flags | 0x440;
                save_card_step_0039BE18 = 0x18;
            } else {
                card->f17C = 1;
                save_card_step_0039BE18 = 1;
            }
            if (save_card_save_done_callback != 0) {
                save_card_save_done_callback();
                save_card_save_done_callback = 0;
            }
        }
    }
}
/* localdecomp:end func_0039BE18 */

/* localdecomp:start func_0039BEB8 */
typedef struct { u8 p0[8]; s32 f8; u8 p1[4]; s32 f10; u8 p2[0x15C-0x14]; s32 f15C; u8 p3[4]; s32 f164; u8 p4[4]; s32 f16C; u8 p5[0x17C-0x170]; s32 f17C; } SaveCardStatusView;
extern SaveCardStatusView memory_card_state_0039BEB8[];
extern s32 save_card_step_0039BEB8;
extern s32 save_screen_flags_0039BEB8;
#define P D_142430_0039BEB8[0]
/* Save screen state 28: when the card is free, shows the warning (state 3) on a card problem,
   otherwise returns to state 1. */
void save_card_state_verify_card(void) {
    if (P.f15C != 2) return; if (P.f164 >= 0) return; if (P.f16C != 0 || (P.f8 == 2 && P.f10 != 0)) { P.f17C = 0; save_card_step_0039BEB8 = 3; save_screen_flags_0039BEB8 = (save_screen_flags_0039BEB8 & 0x40) | 1; } else { P.f17C = 1; save_card_step_0039BEB8 = 1; }
}
/* localdecomp:end func_0039BEB8 */

/* localdecomp:start func_0039BF40 */
typedef struct { u32 b0:5; u32 f5:1; u32 b6:7; u32 f13:1; u32 rest:18; } SaveCardAnswerBits;
extern s32 memory_card_type[];
extern s32 save_card_step_0039BF40;
extern union { s32 i; SaveCardAnswerBits b; } D_001D4CEC_0039BF40;
/* Save screen state 26, warning about an unformatted card: either answer (flags 0x2020) goes
   back to the unformatted state. */
void save_card_state_prompt_begin_unformatted(void) {
    if (memory_card_type[0] != 2) { save_card_step_0039BF40 = 4; return; }
    if (D_001D4CEC_0039BF40.i & 0x2020) {
        save_card_step_0039BF40 = 7;
        D_001D4CEC_0039BF40.b.f5 = 0;
        D_001D4CEC_0039BF40.b.f13 = 0;
    }
}
/* localdecomp:end func_0039BF40 */

/* localdecomp:start func_0039BF98 */
typedef struct { char pad0[8]; s32 x8; } SaveCardTypeView;
extern SaveCardTypeView memory_card_state_0039BF98;
extern s32 save_card_step_0039BF98;
extern s32 save_screen_flags_0039BF98;
/* Save screen state 27, warning about a card without a save: either answer (flags 0x2020) goes
   back to the no-save state. */
void save_card_state_prompt_begin_no_save(void) {
    s32 v;
    if (memory_card_state_0039BF98.x8 != 2) { save_card_step_0039BF98 = 4; return; }
    if (save_screen_flags_0039BF98 & 0x2020) {
        save_card_step_0039BF98 = 0xE;
        save_screen_flags_0039BF98 &= ~0x20;
        save_screen_flags_0039BF98 &= ~0x2000;
    }
}
/* localdecomp:end func_0039BF98 */

/* localdecomp:start func_0039BFF0 */
extern s32 memory_card_type[];
extern u32 save_screen_flags_0039BFF0;
extern s32 save_card_step_0039BFF0;
extern void save_card_clear_answers(void);
/* Save screen state 33, asks before overwriting a slot: 'no' (flag 0x20) returns to the has-save
   state, 'yes' (flag 0x2000) starts the save. */
void save_card_state_prompt_overwrite(void) {
    s32 next_state;
    if (memory_card_type[0] != 2) {
        next_state = 4;
    } else {
        u32 flags = save_screen_flags_0039BFF0;
        if (flags & 0x20) {
            save_card_clear_answers();
            next_state = 0x12;
        } else if (flags & 0x2000) {
            next_state = 0x1D;
        } else {
            return;
        }
    }
    save_card_step_0039BFF0 = next_state;
}
/* localdecomp:end func_0039BFF0 */

/* localdecomp:start func_0039C050 */
typedef struct { u8 pad0[0x10]; s32 f10; u8 pad14[0x148 - 0x14]; s32 f148; } SaveCardCreateView;
typedef struct { u32 b0:1, b1:1, b2:1, b3:1, b4:1, b5:1, b6:1, b7:1, b8:1, b9:1, b10:1, b11:1, b12:1, b13:1, b14:1, rest:17; } F_4CEC_396E80;
extern SaveCardCreateView memory_card_state_0039C050[];
__asm__(".extern D_001D62FC_0039C050, 4");
__asm__(".extern D_001D6300_0039C050, 4");
__asm__(".extern D_001D62F4, 4");
__asm__(".extern D_001D62F8_0039C050, 4");
__asm__(".extern D_001D6304_0039C050, 4");
__asm__(".extern D_001D9FA0, 1");
extern s32 save_card_load_start_callback_0039C050;
extern s32 save_card_load_done_callback_0039C050;
extern s32 save_card_save_start_callback;
extern s32 save_card_save_done_callback_0039C050;
extern s32 save_card_create_done_callback_0039C050;
extern s8 save_card_is_load;
extern F_4CEC_396E80 save_screen_flags_f_396E80;
extern s8 save_card_trouble;
extern s32 save_card_select_slot_0039C050();
extern void save_card_clear_answers(void);
/* Selects the save slot and, if it is valid, flags a new request (0x10), clears the other
   requests and callbacks and keeps callback as the after-create one. Returns 0 for a bad slot. */
s32 save_card_request_create(s32 slot, s32 callback_fn) {
    s32 ok = save_card_select_slot_0039C050(slot);
    if (ok) {
        SaveCardCreateView *card = memory_card_state_0039C050;
        save_screen_flags_f_396E80.b4 = 1;
        save_screen_flags_f_396E80.b2 = 0;
        save_screen_flags_f_396E80.b1 = 0;
        save_screen_flags_f_396E80.b6 = 0;
        save_card_create_done_callback_0039C050 = callback_fn;
        card->f148 = 0;
        card->f10 = 0;
        save_card_save_start_callback = 0;
        save_card_save_done_callback_0039C050 = 0;
        save_card_load_start_callback_0039C050 = 0;
        save_card_load_done_callback_0039C050 = 0;
        save_card_trouble = 0;
        save_card_is_load = 0;
        save_card_clear_answers();
    }
    return ok;
}
/* localdecomp:end func_0039C050 */

/* localdecomp:start func_0039C0E8 */
__asm__(".extern D_001D62F4, 4");
__asm__(".extern D_001D62F8_0039C0E8, 4");
__asm__(".extern D_001D6308_0039C0E8, 4");
__asm__(".extern D_001D62FC_0039C0E8, 4");
__asm__(".extern D_001D6300_0039C0E8, 4");
__asm__(".extern D_001D6304_0039C0E8, 4");
__asm__(".extern D_001D9FA0, 1");
typedef struct { u8 pad[0x10]; s32 x10; u8 padA[0x134]; s32 x148; } S_a;
extern void save_card_clear_answers(void);
extern s32 save_card_save_start_callback;
extern s32 save_card_save_done_callback_0039C0E8;
extern s32 save_card_request_slot_0039C0E8;
extern s32 save_card_load_start_callback_0039C0E8;
extern s32 save_card_load_done_callback_0039C0E8;
extern s32 save_card_create_done_callback_0039C0E8;
extern s8 save_card_is_load;
extern s32 save_screen_flags_0039C0E8;
extern s8 save_card_trouble;
extern S_a memory_card_state_0039C0E8[];
/* Requests a save to a slot: stores the two save callbacks, sets the save flag (2) and clears
   the load, message and overwrite flags. */
void save_card_request_save(s32 on_start, s32 slot, s32 on_done) {
    S_a *card = memory_card_state_0039C0E8;
    s32 x;
    save_card_save_start_callback = on_start;
    save_card_save_done_callback_0039C0E8 = on_done;
    save_card_request_slot_0039C0E8 = slot;
    card->x148 = 0;
    save_card_load_start_callback_0039C0E8 = 0;
    save_card_load_done_callback_0039C0E8 = 0;
    save_card_create_done_callback_0039C0E8 = 0;
    save_card_trouble = 0;
    save_card_is_load = 0;
    save_card_clear_answers();
    card->x10 = 0;
    save_screen_flags_0039C0E8 &= ~4; save_screen_flags_0039C0E8 |= 2; save_screen_flags_0039C0E8 &= ~0x40; save_screen_flags_0039C0E8 &= ~0x10; save_screen_flags_0039C0E8 &= ~0x4000;
}
/* localdecomp:end func_0039C0E8 */

extern s32 save_screen_flags_g;
/* localdecomp:start func_0039C170 */
/* Reached with lui in retail, as the assembler expands an access to a global it does not know to be
   small: declared sized (gcc leaves the access to the assembler as one macro), then with a section
   attribute, which keeps gcc's .extern size hint out of the assembly. */
extern s32 save_screen_flags_0039BD90_lui;
__asm__(".extern D_001D4CEC_0039BD90_lui, 16");
/* PAL candidate for `save_card_request_overwrite` (frontbin).

   Retail reaches the flags word at 0x001D4CEC with lui/%lo on both sides:
   the load with the high half in the register it loads into (the assembler's
   expansion, as in func_0039BE90 / func_0039C060), the store with lui $at
   (the .extern size hint keeps the global out of the small data area, so the
   assembler expands the reference, as in func_0039BBB8 / func_0039BC70). */

extern void save_card_request_save_0039C170();
extern s32 save_screen_flags_0039C170;
__asm__(".extern D_001D4CEC_0039C170, 16");
/* Requests a save like `save_card_request_save`, and sets flag 0x4000 so a used slot is overwritten without
   asking. */
void save_card_request_overwrite(void *on_start, s32 slot, void *on_done) {
    s32 flags;
    save_card_request_save_0039C170(on_start, slot, on_done);
    flags = save_screen_flags_0039BD90_lui;
    save_screen_flags_0039C170 = flags | 0x4000;
}
/* localdecomp:end func_0039C170 */

/* localdecomp:start func_0039C1A0 */
typedef struct { u8 pad0[0x10]; s32 f10; u8 pad14[0x148 - 0x14]; s32 f148; } SaveCardLoadView;
typedef struct { u32 b0:1, b1:1, b2:1, b3:1, b4:1, b5:1, b6:1, b7:1, b8:1, b9:1, b10:1, b11:1, b12:1, b13:1, b14:1, rest:17; } F_4CEC_396FD0;
extern SaveCardLoadView memory_card_state_0039C1A0[];
__asm__(".extern D_001D62FC_0039C1A0, 4");
__asm__(".extern D_001D6300_0039C1A0, 4");
__asm__(".extern D_001D6308_0039C1A0, 4");
__asm__(".extern D_001D62F4, 4");
__asm__(".extern D_001D62F8_0039C1A0, 4");
__asm__(".extern D_001D6304_0039C1A0, 4");
__asm__(".extern D_001D9FA8, 1");
extern s32 save_card_load_start_callback_0039C1A0;
extern s32 save_card_load_done_callback_0039C1A0;
extern s32 save_card_request_slot_0039C1A0;
extern s32 save_card_save_start_callback;
extern s32 save_card_save_done_callback_0039C1A0;
extern s32 save_card_create_done_callback_0039C1A0;
extern s8 save_card_trouble;
extern F_4CEC_396FD0 save_screen_flags_f_396FD0;
extern s8 save_card_is_load_0039C1A0;
extern void save_card_clear_answers(void);
/* Requests a load from a slot: stores the two load callbacks, sets the load flag (4) and clears
   the save, message and overwrite flags. */
void save_card_request_load(s32 on_start, s32 slot, s32 on_done) {
    SaveCardLoadView *card = memory_card_state_0039C1A0;
    save_card_load_start_callback_0039C1A0 = on_start;
    save_card_load_done_callback_0039C1A0 = on_done;
    card->f148 = 0;
    card->f10 = 0;
    save_card_request_slot_0039C1A0 = slot;
    save_card_save_start_callback = 0;
    save_card_save_done_callback_0039C1A0 = 0;
    save_card_create_done_callback_0039C1A0 = 0;
    save_card_trouble = 0;
    save_card_clear_answers();
    save_card_is_load_0039C1A0 = 1;
    save_screen_flags_f_396FD0.b2 = 1;
    save_screen_flags_f_396FD0.b1 = 0;
    save_screen_flags_f_396FD0.b6 = 0;
    save_screen_flags_f_396FD0.b4 = 0;
    save_screen_flags_f_396FD0.b14 = 0;
}
/* localdecomp:end func_0039C1A0 */

/* localdecomp:start func_0039C228 */
/* `save_card_select_slot` (boot_elf), PAL.
   The only change from the US draft is the `.extern` size hint below: retail stores the
   argument through $gp (sw $4, -0x65C0($gp)), and with @ps2as the file is assembled by
   SN's Ps2EeAs, which reaches a global through $gp only when it knows the global's size
   (the same idiom the neighbouring blocks of src/boot_elf/text/39BE18.c use for
   `save_card_save_start_callback`, `save_card_save_done_callback`, `save_card_load_done_callback`, ...). Without the hint the store is
   lui $at, 0x1d / sw $a0, 0x62f0($at) (hi/lo), which is one instruction too many and
   shifts the branch offset. It declares a size; it generates no code. */

extern s32 save_screen_flags_g;
extern s32 save_card_chosen_slot;
__asm__(".extern D_001D62F0, 4");
/* Records a chosen save slot (0 to 3) and sets flag 0x1000. Returns 1, or 0 when the slot is out
   of range. */
s32 save_card_select_slot(u32 slot) {
    if (slot >= 4) return 0;
    save_card_chosen_slot = slot;
    save_screen_flags_g |= 0x1000;
    return 1;
}
/* localdecomp:end func_0039C228 */

extern s32 save_screen_flags[];
extern s32 D_00142578[];

/* localdecomp:start func_0039C250 */
extern s32 save_screen_flags_0039C250;
extern s32 D_00142578[];
/* Flags a re-check of the card (0x800) and clears the card word at +0x148. */
void save_card_request_recheck(void) {
    D_00142578[0] = 0;
    save_screen_flags_0039C250 |= 0x800;
}
/* localdecomp:end func_0039C250 */

/* localdecomp:start func_0039C270 */
extern s32 save_screen_flags_0039C270;
/* Answers 'yes' to the current save screen prompt (flag 0x2000). */
void save_card_answer_yes(void) {
    save_screen_flags_0039C270 |= 0x2000;
}
/* localdecomp:end func_0039C270 */
