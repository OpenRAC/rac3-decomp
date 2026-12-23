#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/save/save_card_run_state.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void save_card_run_state(void);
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

/* localdecomp:start func_0039B1C0 */
__asm__(".extern D_001D4CE8_g_00395FF0, 4");
__asm__(".extern D_001D9FA4_g_00395FF0, 4");
typedef struct { u8 p0[8]; s32 f8; u8 pC[4]; s32 f10; u8 p14[0x10]; s32 f24; u8 p28[0x144]; s32 f16C; } SaveScreenRunCardView;
extern SaveScreenRunCardView memory_card_state_0039B1C0[];
extern u8 save_card_trouble;
extern s32 save_card_step_g_00395FF0;
extern s32 save_card_step_0039B1C0;
extern volatile s32 save_screen_flags_0039B1C0;
extern s32 save_screen_state_frames_g_00395FF0;
extern s32 save_screen_state_frames;
extern void (*save_card_state_handlers[])(void);
/* Runs the save screen once per frame: notes card trouble, moves to the failure states when a
   save or load has failed, calls the current state's handler and counts the frames spent in that
   state. */
void save_card_run_state(void) {
    SaveScreenRunCardView *card = memory_card_state_0039B1C0;
    s32 previous_state;
    s32 flags;
    if (card->f16C != 0 || (card->f8 == 2 && card->f10 != 0) || card->f24 > 0) {
        save_card_trouble = 1;
    }
    previous_state = save_card_step_g_00395FF0;
    flags = save_screen_flags_0039B1C0;
    if (flags & 0x80) {
        save_card_step_0039B1C0 = 0x18;
        save_screen_flags_0039B1C0 = (flags & -129) | 0x40;
        flags = save_screen_flags_0039B1C0;
    }
    if (flags & 0x100) {
        save_card_step_0039B1C0 = 0x16;
        save_screen_flags_0039B1C0 = (flags & -257) | 0x40;
    }
    save_card_state_handlers[save_card_step_0039B1C0]();
    save_screen_state_frames_g_00395FF0 = save_screen_state_frames + 1;
    if (save_card_step_0039B1C0 != previous_state) {
        save_screen_state_frames = 0;
    }
}
/* localdecomp:end func_0039B1C0 */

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

/* localdecomp:start func_0039B2D0 */
typedef struct { 
    u8 pad[0x10]; 
    s32 f10; 
    u8 pad2[0x150]; 
    s32 job;
    s32 job_card;
    u8 pad3[0x10]; 
    s32 f17C; 
} S_142430x;

extern S_142430x memory_card_state_short;
extern s32 save_card_step_g;

/* Save screen state 0: resets the card fields it uses and goes to state 4. */
void save_card_state_init(void) {
    S_142430x *card = &memory_card_state_short;
    save_card_step_g = 4;
    card->f17C = 0;
    card->f10 = 0;
}
/* localdecomp:end func_0039B2D0 */

/* localdecomp:start func_0039B2F0 */
typedef struct { u8 p0[8]; s32 f8; u8 pC[4]; s32 f10; u8 p14[0x168]; s32 f17C; } SaveScreenGoodSaveCardView;
__asm__(".extern D_001D4CE8_00396122, 4");
__asm__(".extern D_001D4CEC_00396122, 4");
extern SaveScreenGoodSaveCardView memory_card_state_0039B2F0;
extern s32 save_card_step_00396122;
extern s32 save_screen_flags_00396122;
extern s32 save_card_step_0039B2F0;
extern s32 save_screen_flags_0039B2F0;
/* Save screen state 1, the card has a usable save: waits for a save or load request or a
   failure, and leaves when the card stops being ready. */
void save_card_state_good_save(void) {
    if (memory_card_state_0039B2F0.f17C == 0 && memory_card_state_0039B2F0.f8 != 2) {
        save_card_step_00396122 = 4;
        return;
    }
    if (memory_card_state_0039B2F0.f17C != 0 && memory_card_state_0039B2F0.f8 != 2) {
        memory_card_state_0039B2F0.f17C = 0;
        save_card_step_0039B2F0 = 3;
        save_screen_flags_00396122 = save_screen_flags_00396122 | 1;
        return;
    }
    if (save_screen_flags_0039B2F0 & 4) {
        save_card_step_00396122 = 0x1E;
        return;
    }
    if (save_screen_flags_0039B2F0 & 2) {
        save_card_step_00396122 = 0x1D;
        return;
    }
    if (memory_card_state_0039B2F0.f17C == 0 || (memory_card_state_0039B2F0.f8 == 2 && memory_card_state_0039B2F0.f10 != 0)) {
        save_card_step_00396122 = 5;
        return;
    }
    if (save_screen_flags_0039B2F0 & 0x80) {
        save_card_step_0039B2F0 = 0x18;
        save_screen_flags_00396122 = (save_screen_flags_0039B2F0 ^ 0x80) | 0x40;
        return;
    }
    if (save_screen_flags_0039B2F0 & 0x100) {
        save_card_step_0039B2F0 = 0x16;
        save_screen_flags_00396122 = (save_screen_flags_0039B2F0 ^ 0x100) | 0x40;
        return;
    }
    if (save_screen_flags_0039B2F0 & 0x200) {
        save_screen_flags_0039B2F0 = save_screen_flags_0039B2F0 ^ 0x200;
        save_card_step_0039B2F0 = 0x1C;
    }
}
/* localdecomp:end func_0039B2F0 */

/* localdecomp:start func_0039B418 */
/* Ps2EeAs only uses $gp for this if it knows it is small before the use. */
__asm__(".extern D_001D6300_0039B418, 4");
extern s32 save_card_step_0039B418;
extern s32 (*save_card_load_done_callback)();
typedef struct { u8 pad0[0x16C]; s32 f16C; u8 pad170[0xC]; s32 f17C; } SaveScreenAfterLoadCardView;
extern SaveScreenAfterLoadCardView memory_card_state_0039B418[];

/* Save screen state 2: runs the pending after-load callback once and goes to state 1. */
void save_card_state_after_load(void) {
    if (save_card_load_done_callback != 0) {
        save_card_load_done_callback();
        save_card_load_done_callback = 0;
    }
    if (memory_card_state_0039B418->f16C == 0) {
        memory_card_state_0039B418->f17C = 1;
    }
    save_card_step_0039B418 = 1;
}
/* localdecomp:end func_0039B418 */

extern u8 save_screen_flags_0039B468;
extern s32 save_card_step_0039B468;
/* localdecomp:start func_0039B468 */
/* Save screen state 3, a warning is showing: goes to state 4 once flag bit 0 is cleared. */
void save_card_state_warning_front(void) {
    if ((save_screen_flags_0039B468 ^ 1) & 1) {
        save_card_step_0039B468 = 4;
    }
}
/* localdecomp:end func_0039B468 */

/* localdecomp:start func_0039B490 */

extern S_142430x memory_card_state_short;
extern s32 save_card_step_g;

/* Save screen state 4: cancels the card job and goes on to check the card (state 6). */
void save_card_state_clear_jobs(void) {
    S_142430x *card = &memory_card_state_short;
    card->job = -1;
    save_card_step_g = 6;
    card->job_card = -1;
}
/* localdecomp:end func_0039B490 */

/* localdecomp:start func_0039B4B8 */
extern S_142430x memory_card_state_short;
extern s32 save_card_step_g;
/* Save screen state 5: the same as state 4, cancels the card job and goes to state 6. */
void save_card_state_clear_jobs_alt(void) {
    S_142430x *card = &memory_card_state_short;
    card->job = -1;
    save_card_step_g = 6;
    card->job_card = -1;
}
/* localdecomp:end func_0039B4B8 */

/* localdecomp:start func_0039B4E0 */
extern s32 memory_card_state_0039B4E0[];
extern s32 save_card_step_0039B4E0;
extern s32 save_screen_flags_0039B4E0;
/* Save screen state 6: once a card is ready, goes to the unformatted state when it is not
   formatted, otherwise to the formatted state. */
void save_card_state_check_card(void) {
    s32 *card = memory_card_state_0039B4E0;
    save_screen_flags_0039B4E0 &= ~0x20;
    if (card[2] == 2) {
        if (card[5] == 0) {
            save_card_step_0039B4E0 = 7;
            return;
        }
        if (card[4]) {
            card[4] = 0;
            save_card_step_0039B4E0 = 0xB;
            return;
        }
        save_card_step_0039B4E0 = 0xB;
    }
}
/* localdecomp:end func_0039B4E0 */

/* localdecomp:start func_0039B548 */
typedef struct { u32 b0:1, b1:1, b2:1, b3:1, b4:1, b5:1, b6:1, b7:1, b8:1, b9:1, b10:1, b11:1, b12:1, b13:1, b14:1, rest:17; } SaveCardFlagBits;
extern SaveCardFlagBits save_screen_flags_f;
extern s32 memory_card_type[];
extern u8 D_001D5BDD;
extern s32 save_card_step_g;
/* Save screen state 7, unformatted card: offers to format it when the player wants to save. */
void save_card_state_unformatted_front(void) {
    if (memory_card_type[0] != 2) {
        save_card_step_g = 4;
        return;
    }
    if (D_001D5BDD != 0 || (*(s32 *)&save_screen_flags_f & 0x12)) save_card_step_g = 8;
}
/* localdecomp:end func_0039B548 */

/* localdecomp:start func_0039B598 */
extern s32 memory_card_state_0039B598[];
extern s32 save_card_step_0039B598;
extern s32 save_screen_flags_0039B598;
extern u8 front_end_active;
extern void save_card_clear_answers(void);
/* Save screen state 8, asks to format the card: 'no' (flag 0x20) backs out, 'yes' (flag 8)
   starts the format. */
void save_card_state_prompt_format_front(void) {
    s32 flags;
    if (memory_card_state_0039B598[2] != 2) {
        save_card_step_0039B598 = 4;
        return;
    }
    flags = save_screen_flags_0039B598;
    if (flags & 0x20) {
        save_card_clear_answers();
        if (front_end_active) save_card_step_0039B598 = 0x1A;
        else save_card_step_0039B598 = 7;
    } else if (flags & 8) {
        save_screen_flags_0039B598 = flags ^ 8;
        save_card_step_0039B598 = 9;
    }
}
/* localdecomp:end func_0039B598 */

extern S_142430x memory_card_state_short;
extern s32 save_card_step_g;
/* localdecomp:start func_0039B628 */
/* Save screen state 9: orders the card format (job 3) if the card is free and goes on to wait
   for it. */
void save_screen_state_format_pending(void) {
    S_142430x *card = &memory_card_state_short;
    card->f10 = 0;
    if (card->job < 0) {
        card->job_card = 0;
        card->job = 3;
    }
    save_card_step_g = 10;
}
/* localdecomp:end func_0039B628 */

/* localdecomp:start func_0039B658 */
typedef struct { u8 pad[0x15C]; s32 manager_state; s32 x160; s32 job; s32 x168; s32 error; } SaveScreenFormatWaitCardView;
extern SaveScreenFormatWaitCardView memory_card_state_0039B658[];
extern s32 save_screen_flags_0039B658;
extern s32 save_card_step_0039B658;
/* Save screen state 10: waits for the format, then goes to the failure message or on to create a
   save. */
void save_screen_state_formatting(void) {
    SaveScreenFormatWaitCardView *card = memory_card_state_0039B658;
    if (card->manager_state == 2 && card->job < 0) {
        if (card->error) {
            save_card_step_0039B658 = 0x13;
            save_screen_flags_0039B658 |= 0x40;
        } else {
            save_card_step_0039B658 = 0x10;
        }
    }
}
/* localdecomp:end func_0039B658 */

/* localdecomp:start func_0039B6B8 */
extern s32 memory_card_type[];
extern s32 save_screen_flags_0039B6B8;
extern s32 save_card_step_0039B6B8;
/* Save screen state 11, formatted card: looks for a save once a save, load or re-check is
   requested. */
void save_card_state_formatted(void) {
    s32 flags;
    if (memory_card_type[0] != 2) {
        save_card_step_0039B6B8 = 4;
        return;
    }
    flags = save_screen_flags_0039B6B8;
    if (flags & 0x806) {
        save_card_step_0039B6B8 = 0xC;
        return;
    }
    if (flags & 0x200) {
        save_card_step_0039B6B8 = 0x1C;
    }
}
/* localdecomp:end func_0039B6B8 */

/* localdecomp:start func_0039B708 */
typedef struct { u32 b0:11; u32 f11:1; u32 rest:20; } SaveScreenSearchFlagBits;
extern s32 memory_card_state_0039B708[];
extern s32 save_card_step_0039B708;
extern union { s32 i; SaveScreenSearchFlagBits b; } D_001D4CEC_0039B708;
/* Save screen state 12: when the card is free, orders a search for save files (job 7). */
void save_card_state_check_save(void) {
    s32 *card_words = memory_card_state_0039B708;
    if (card_words[0x15C/4] == 2 && card_words[0x164/4] < 0) {
        card_words[0x164/4] = 7;
        card_words[4] = 0;
card_words[0x168/4] = 0;
        save_card_step_0039B708 = 0xD;
        D_001D4CEC_0039B708.b.f11 = 0;
    }
}
/* localdecomp:end func_0039B708 */

/* localdecomp:start func_0039B760 */
typedef struct { u8 p0[8]; s32 card_status; s32 fC; u8 p10[8]; s16 save_slot; u8 p1A[6]; s32 f20; u8 p24[0x15C - 0x24]; s32 manager_state; u8 p160[4]; s32 job; u8 p168[4]; s32 error; } SaveScreenSearchResultCardView;
extern SaveScreenSearchResultCardView memory_card_state_0039B760[];
extern s32 save_card_step_0039B760;
/* Save screen state 13: waits for the search, then goes to the has-save, no-save or
   not-enough-room state. */
void save_card_state_looking(void) {
    SaveScreenSearchResultCardView *card = memory_card_state_0039B760;
    if (card->manager_state != 2) return;
    if (card->job >= 0) return;
    if (card->error != 0) {
        save_card_step_0039B760 = 0xE;
        return;
    }
    if (card->card_status != 2) {
        save_card_step_0039B760 = 4;
        return;
    }
    if (card->save_slot == -2) {
        if (card->fC + card->f20 < 0x258) {
            save_card_step_0039B760 = 0x15;
            return;
        }
        save_card_step_0039B760 = 0xE;
        return;
    }
    if (card->save_slot >= -1) {
        save_card_step_0039B760 = 0x12;
    }
}
/* localdecomp:end func_0039B760 */

/* localdecomp:start func_0039B7F8 */
typedef struct { u8 pad0[0x10]; s32 x10; u8 pad[0x15C-0x14]; s32 x15C; s32 x160; s32 x164; s32 x168; s32 x16C; } SaveScreenResearchCardView;
extern SaveScreenResearchCardView memory_card_state_0039B7F8[];
extern s32 save_screen_flags_0039B7F8;
extern s32 save_card_step_0039B7F8;
/* Save screen state 31: after a save file has been created, orders another search for saves (job
   7). */
void save_card_state_recheck_pending(void) {
    SaveScreenResearchCardView *card = memory_card_state_0039B7F8;
    if (card->x15C == 2 && card->x164 < 0) {
        card->x164 = 7;
        card->x10 = 0;
        card->x168 = 0;
        save_screen_flags_0039B7F8 &= ~0x800;
        save_card_step_0039B7F8 = 0x20;
    }
}
/* localdecomp:end func_0039B7F8 */

/* localdecomp:start func_0039B850 */
typedef struct { u8 p0[8]; s32 f8; s32 fC; u8 p10[8]; s16 f18; u8 p1A[2]; s32 f1C; s32 f20; u8 p24[0x138]; s32 f15C; u8 p160[4]; s32 f164; u8 p168[4]; s32 f16C; } SaveScreenCreatedCardView;
__asm__(".extern D_001D4CEC_00396682, 4");
__asm__(".extern D_001D62F0_0039B850, 4");
__asm__(".extern D_001D6304_0039B850, 4");
extern SaveScreenCreatedCardView memory_card_state_0039B850;
extern s32 save_screen_flags_00396682;
extern s32 save_screen_flags_0039B850;
extern s32 save_card_step_0039B850;
extern void (*save_card_create_done_callback)(void);
extern s32 save_card_chosen_slot;
/* Save screen state 32: waits for the search that follows creating a save, applies a slot chosen
   meanwhile (flag 0x1000), then runs the after-create callback once. */
void save_card_state_recheck(void) {
    s32 next_state;
    s32 value;
    s32 flags;
    s32 flags_now;
    value = memory_card_state_0039B850.f15C;
    if (value == 2 && memory_card_state_0039B850.f164 < 0) {
        if (memory_card_state_0039B850.f16C != 0) {
            flags = save_screen_flags_00396682;
            next_state = 0x18; save_card_step_0039B850 = next_state; save_screen_flags_00396682 = flags | 0x40;
            goto cb;
        }
        if (memory_card_state_0039B850.f8 != value) {
            save_card_step_0039B850 = 4;
        } else {
            value = memory_card_state_0039B850.f18;
            if (value == -2) {
                if (memory_card_state_0039B850.fC + memory_card_state_0039B850.f20 >= 0x258) {
                    flags = save_screen_flags_0039B850;
                    next_state = 0x18; save_card_step_0039B850 = next_state; save_screen_flags_00396682 = flags | 0x40;
                } else {
                    save_card_step_0039B850 = 0x15;
                }
            } else if (value < -1) {
            } else if (value != -1) {
                save_card_step_0039B850 = 0x12;
            } else {
                flags_now = save_screen_flags_0039B850;
                if (flags_now & 0x1000) {
                    s32 slot = *(u16 *)&save_card_chosen_slot;
                    save_card_chosen_slot = value;
                    memory_card_state_0039B850.f18 = slot;
                    save_screen_flags_0039B850 = flags_now & ~0x1000;
                }
                save_card_step_0039B850 = 0x12;
            }
        }
cb:
        if (save_card_create_done_callback != 0) {
            save_card_create_done_callback();
            save_card_create_done_callback = 0;
        }
    }
}
/* localdecomp:end func_0039B850 */

/* localdecomp:start func_0039B950 */
extern s32 memory_card_type[];
extern s32 save_card_step_g;
extern s32 save_screen_flags_g;
/* Save screen state 14, formatted card without a save: offers to create one when the player
   wants to save. */
void save_card_state_no_save(void) {
    if (memory_card_type[0] != 2) {
        save_card_step_g = 4;
        return;
    }
    if (save_screen_flags_g & 0x12) save_card_step_g = 15;
}
/* localdecomp:end func_0039B950 */

/* localdecomp:start func_0039B990 */
extern s32 memory_card_type[];
extern s32 save_screen_flags_0039B990;
extern s32 save_card_step_0039B990;
extern u8 front_end_active;
/* Save screen state 15, asks to create a save file: 'no' (flag 0x20) backs out, 'yes' (flag
   0x2000) goes on to create it. */
void save_card_state_prompt_create_save(void) {
    s32 flags;
    if (memory_card_type[0] != 2) { save_card_step_0039B990 = 4; return; }
    flags = save_screen_flags_0039B990;
    if (flags & 0x20) {
        save_screen_flags_0039B990 = flags ^ 0x20;
        if (front_end_active != 0) { save_card_step_0039B990 = 0x1B; } else { save_card_step_0039B990 = 0xE; }
        return;
    }
    if (flags & 0x2000) { save_card_step_0039B990 = 0x10; }
}
/* localdecomp:end func_0039B990 */

/* localdecomp:start func_0039BA00 */
typedef struct { u8 pad[0x15C]; s32 x15C; s32 x160; s32 x164; s32 x168; s32 x16C; } SaveScreenCreateOrderCardView;
extern SaveScreenCreateOrderCardView memory_card_state_0039BA00[];
extern s32 save_screen_flags_0039BA00;
extern s32 save_card_step_0039BA00;
/* Save screen state 16: when the card is free, orders a new save file (job 9). */
void save_card_state_create_save_pending(void) {
    SaveScreenCreateOrderCardView *card = memory_card_state_0039BA00;
    if (card->x15C == 2 && card->x164 < 0) {
        card->x164 = 9;
        save_screen_flags_0039BA00 &= ~2;
        save_screen_flags_0039BA00 &= ~0x10;
        card->x168 = 0;
        save_card_step_0039BA00 = 0x11;
    }
}
/* localdecomp:end func_0039BA00 */

/* localdecomp:start func_0039BA60 */
typedef struct { u8 pad[0x18]; s16 f18; u8 padA[0x12E]; s32 f148; u8 padB[0x10]; s32 f15C; u8 pad2[4]; s32 f164; u8 pad3[4]; s32 f16C; } SaveScreenCreateWaitCardView;
extern SaveScreenCreateWaitCardView memory_card_state_0039BA60;
extern s32 save_screen_flags_0039BA60;
extern s32 save_card_step_0039BA60;
/* Save screen state 17: waits for the new save file. Shows the failure message on an error,
   otherwise selects slot 0 and searches again. */
void save_card_state_creating_save(void) {
    SaveScreenCreateWaitCardView *card = &memory_card_state_0039BA60;
    if (card->f15C == 2 && card->f164 < 0) {
        if (card->f16C != 0) {
            save_card_step_0039BA60 = 0x14;
            save_screen_flags_0039BA60 |= 0x40;
        } else {
            card->f148 = 0;
            card->f18 = 0;
            save_card_step_0039BA60 = 0x1F;
        }
    }
}
/* localdecomp:end func_0039BA60 */

/* localdecomp:start func_0039BAC8 */
__asm__(".extern D_001D6308, 2");
__asm__(".extern D_001D62F4_0039BAC8, 4");
typedef struct { u8 pad[0x18]; u16 h18; u8 pad2[0x15C - 0x1A]; s32 x15C; s32 pad4; s32 x164; } SaveScreenSaveStartCardView;
extern SaveScreenSaveStartCardView memory_card_state_0039BAC8[];
extern void (*save_card_save_start_callback)(void);
extern u16 save_card_request_slot;
extern s32 save_card_step_0039BAC8;
extern s32 save_screen_flags_0039BAC8;
extern void save_card_clear_answers(void);
/* Save screen state 29: starts the save if the chosen slot is empty or overwriting is already
   allowed (flags 0x6000), otherwise asks before overwriting. */
void save_card_state_save_pending(void) {
    SaveScreenSaveStartCardView *card = memory_card_state_0039BAC8;
    if (card->x15C == 2 && card->x164 < 0) {
        if (*(s32 *)((u8 *)card + *(s32 *)&save_card_request_slot * 0x1C + 0x30) == -1 || (save_screen_flags_0039BAC8 & 0x6000) != 0) {
            save_card_clear_answers();
            save_screen_flags_0039BAC8 &= ~0x4000;
            if (save_card_save_start_callback) {
                save_card_save_start_callback();
                save_card_save_start_callback = 0;
            }
            card->h18 = save_card_request_slot;
            save_card_step_0039BAC8 = 0x19;
        } else {
            save_card_step_0039BAC8 = 0x21;
        }
    }
}
/* localdecomp:end func_0039BAC8 */

/* localdecomp:start func_0039BB88 */
/* Ps2EeAs only uses $gp for these if it knows they are small before the use. */
__asm__(".extern D_001D62FC, 4");
__asm__(".extern D_001D6308, 2");
typedef struct { u8 pad[0x18]; u16 h18; u8 pad2[0x148 - 0x1A]; s32 x148; u8 pad3[0x10]; s32 x15C; s32 pad4; s32 x164; } SaveScreenLoadStartCardView;
extern SaveScreenLoadStartCardView memory_card_state_0039BB88[];
extern void (*save_card_load_start_callback)(void);
extern u16 save_card_request_slot;
extern s32 save_card_step_0039BB88;
/* Save screen state 30: runs the load-start callback, sets the chosen slot and goes on to wait
   for the load. */
void save_card_state_load_pending(void) {
    SaveScreenLoadStartCardView *card = memory_card_state_0039BB88;
    if (card->x15C == 2 && card->x164 < 0) {
        if (save_card_load_start_callback) {
            save_card_load_start_callback();
            save_card_load_start_callback = 0;
        }
        card->h18 = save_card_request_slot;
        card->x148 = 0;
        save_card_step_0039BB88 = 0x17;
    }
}
/* localdecomp:end func_0039BB88 */

/* localdecomp:start func_0039BBF8 */
typedef struct { u8 pad[8]; s32 f8; u8 pad2[0x170]; s32 f17C; } SaveScreenHasSaveCardView;
extern SaveScreenHasSaveCardView memory_card_state_0039BBF8;
extern s32 save_card_step_0039BBF8;
extern s32 save_screen_flags_0039BBF8;
/* Save screen state 18, the card holds a save: acts on load, save, re-check and failure flags,
   and leaves when the card is no longer ready. */
void save_card_state_has_save(void) {
    s32 flags = save_screen_flags_0039BBF8;
    if (flags & 4) save_card_step_0039BBF8 = 0x1E;
    if (flags & 2) save_card_step_0039BBF8 = 0x1D;
    if (flags & 0x800) save_card_step_0039BBF8 = 0xC;
    if (flags & 0x80) {
        save_card_step_0039BBF8 = 0x18;
        save_screen_flags_0039BBF8 = (flags ^ 0x80) | 0x40;
        return;
    }
    if (flags & 0x100) {
        save_card_step_0039BBF8 = 0x16;
        save_screen_flags_0039BBF8 = (flags ^ 0x100) | 0x40;
        return;
    }
    if (memory_card_state_0039BBF8.f8 != 2) {
        save_card_step_0039BBF8 = 4;
        return;
    }
    if (memory_card_state_0039BBF8.f17C) save_card_step_0039BBF8 = 1;
}
/* localdecomp:end func_0039BBF8 */
