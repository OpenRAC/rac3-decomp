#include "common.h"
#include "version.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/globals_save.h"
#include "structs/pad.h"
#include "structs/save_types.h"

/*
 * NTSC-U version of `mp_card_dialog_input` in src/levels/shared/save/mp_card_dialog_draw.c: the
 * game-mode struct `mp_memcard_block_us` sits at another address in the NTSC-U core.
 */
/* localdecomp:start func_L39_005E10A8 */
extern s32 D_L39_00240578;
extern CardDialogFlagBits card_dialog_flags_mp_us;
extern s32 D_001D8294_sda;
extern u8 D_L39_00242B2C;
extern u8 D_L39_00242B2D;
extern u8 memcard_load_requested_mp_us;
extern struct Pad *mp_active_pad_us;
extern struct MpMemcardBlock mp_memcard_block_us;
extern void game_mode_pop_mp(s32, s32);
extern void save_request_create_us(s32, s32);
extern void func_L01_003EFA70_005E10A8(void);
extern void mp_l39_request_first_level_us(void);
__asm__(".extern D_001D8294_sda, 4");
/* Handles button presses for the memory card dialog according to its state, updating the dialog
   flags, moving on to the next step or closing it. */
void mp_card_dialog_input_us(void) {
    u32 p;
    switch (D_L39_00240578) {
    case 3:
        if (mp_active_pad_us->pressed & ASIA_OR(0x20, 0x40)) {
            card_dialog_flags_mp_us.unk_00 = 0;
            D_001D8294_sda++;
        }
        break;
    case 8:
        p = mp_active_pad_us->pressed;
        if (p & 0x20) {
            card_dialog_flags_mp_us.b3 = 1;
        } else if (p & 0x10) {
            if (D_L39_00242B2D) { mp_l39_request_first_level_us(); break; }
            card_dialog_flags_mp_us.b5 = 1;
            card_dialog_flags_mp_us.b1 = 0;
            card_dialog_flags_mp_us.b2 = 0;
            if (D_L39_00242B2C == 0) game_mode_pop_mp(6, 0);
        }
        break;
    case 15:
        p = mp_active_pad_us->pressed;
        if (p & 0x20) {
            save_request_create_us(0, 0);
        } else if (p & 0x10) {
            if (D_L39_00242B2D) { mp_l39_request_first_level_us(); break; }
            card_dialog_flags_mp_us.b5 = 1;
            card_dialog_flags_mp_us.b1 = 0;
            card_dialog_flags_mp_us.b2 = 0;
            if (D_L39_00242B2C == 0) D_001D8294_sda++;
        }
        break;
    case 22:
        if (mp_active_pad_us->pressed & ASIA_OR(0x20, 0x40)) {
            card_dialog_flags_mp_us.b6 = 0;
            card_dialog_flags_mp_us.b10 = 0;
            card_dialog_flags_mp_us.b1 = 0;
            card_dialog_flags_mp_us.b2 = 0;
            if (D_L39_00242B2C == 0) D_001D8294_sda++; else D_001D8294_sda++;
        }
        break;
    case 19: case 20: case 24: {
        struct MpMemcardBlock *e = &mp_memcard_block_us;
        if (e->type != 2) { mp_l39_request_first_level_us(); break; }
        if (e->result == 0) D_L39_00240578 = 11;
        else if (e->result == -1) { e->result = 0; D_L39_00240578 = 11; }
        else if (e->result == -2) D_L39_00240578 = 7;
        else D_L39_00240578 = 14;
        D_001D8294_sda++;
        break;
    }
    case 14:
        if (memcard_load_requested_mp_us == 0) break;
    case 4: case 5: case 7:
        if (mp_active_pad_us->pressed & 0x40) {
            card_dialog_flags_mp_us.b1 = 0;
            card_dialog_flags_mp_us.b2 = 0;
            D_001D8294_sda++;
        }
        break;
    case 21:
        if (D_L39_00242B2C != 0 && memcard_load_requested_mp_us == 0) {
            if (mp_active_pad_us->pressed & ASIA_OR(0x20, 0x40)) {
                func_L01_003EFA70_005E10A8();
                card_dialog_flags_mp_us.b1 = 0;
                card_dialog_flags_mp_us.b2 = 0;
                card_dialog_flags_mp_us.b5 = 1;
                mp_l39_request_first_level_us();
            }
#ifdef VERSION_ASIA
            else if (mp_active_pad_us->pressed & 0x40) {
                card_dialog_flags_mp_us.b1 = 0;
                card_dialog_flags_mp_us.b2 = 0;
                D_001D8294_sda++;
            }
#endif
        } else if (D_L39_00242B2D) {
            if (mp_active_pad_us->pressed & ASIA_OR(0x20, 0x40)) mp_l39_request_first_level_us();
        } else if (mp_active_pad_us->pressed & ASIA_OR(0x20, 0x40)) {
            card_dialog_flags_mp_us.b1 = 0;
            card_dialog_flags_mp_us.b2 = 0;
            D_001D8294_sda++;
        }
        break;
    case 26: case 27:
        p = mp_active_pad_us->pressed;
        if (p & ASIA_OR(0x20, 0x40)) {
            func_L01_003EFA70_005E10A8();
            card_dialog_flags_mp_us.b1 = 0;
            card_dialog_flags_mp_us.b2 = 0;
            card_dialog_flags_mp_us.b5 = 1;
            mp_l39_request_first_level_us();
        } else if (p & 0x10) {
            card_dialog_flags_mp_us.b5 = 1;
            D_001D8294_sda++;
        }
        break;
    case 6:
        if (D_L39_00242B2C != 0) {
            if (memcard_load_requested_mp_us == 0) {
                if (mp_active_pad_us->pressed & ASIA_OR(0x20, 0x40)) {
                    func_L01_003EFA70_005E10A8();
                    card_dialog_flags_mp_us.b1 = 0;
                    card_dialog_flags_mp_us.b2 = 0;
                    mp_l39_request_first_level_us();
                }
                if (mp_active_pad_us->pressed & 0x10) {
                    card_dialog_flags_mp_us.b5 = 1;
                    card_dialog_flags_mp_us.b1 = 0;
                    card_dialog_flags_mp_us.b2 = 0;
                    D_001D8294_sda++;
                }
            } else if (mp_active_pad_us->pressed & 0x40) {
                card_dialog_flags_mp_us.b5 = 1;
                card_dialog_flags_mp_us.b1 = 0;
                card_dialog_flags_mp_us.b2 = 0;
                D_001D8294_sda++;
            }
        } else if (D_L39_00242B2D) {
            if (mp_active_pad_us->pressed & 0x20) mp_l39_request_first_level_us();
        } else if (mp_active_pad_us->pressed & 0x40) {
            card_dialog_flags_mp_us.b5 = 1;
            card_dialog_flags_mp_us.b1 = 0;
            card_dialog_flags_mp_us.b2 = 0;
            D_001D8294_sda++;
        }
        break;
    case 1: case 11: case 18:
        if (!card_dialog_flags_mp_us.b1 && !card_dialog_flags_mp_us.b2) D_001D8294_sda++;
        break;
    case 2: case 9: case 10: case 12: case 13: case 16: case 17: case 23: case 25:
    case 28: case 29: case 30:
#ifndef VERSION_ASIA
    case 31: case 32:
#endif
        break;
    }
}
/* localdecomp:end func_L39_005E10A8 */
