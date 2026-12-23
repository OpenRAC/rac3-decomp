#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_005E3618 (src/levels/shared/L39_005E31D8.c): the game-mode struct `mp_memcard_block_us` sits at another address in the NTSC-U core */
/* localdecomp:start func_L39_005E10A8 */
typedef struct { u32 b0:1, b1:1, b2:1, b3:1, b4:1, b5:1, b6:1, b7:1, b8:1, b9:1, b10:1, rest:21; } CardDialogFlagBits;
typedef struct { u8 pad[0x1A4]; s32 f1A4; } CardDialogPad;
typedef struct { u8 pad0[8]; s32 f8; u8 pad0c[4]; s32 f10; } CardDialogMemcard;
extern s32 D_L39_00240578;
extern CardDialogFlagBits card_dialog_flags_mp_us;
extern s32 D_001D8294_sda;
extern u8 D_L39_00242B2C;
extern u8 D_L39_00242B2D;
extern u8 memcard_load_requested_mp_us;
extern CardDialogPad *mp_active_pad_us;
extern CardDialogMemcard mp_memcard_block_us;
extern void game_mode_pop_mp(s32, s32);
extern void save_request_create(s32, s32);
extern void func_L01_003EFA70_005E10A8(void);
extern void mp_l39_request_first_level_us(void);
__asm__(".extern D_001D8294_sda, 4");
void mp_card_dialog_input_us(void) {
    u32 p;
    switch (D_L39_00240578) {
    case 3:
        if (mp_active_pad_us->f1A4 & 0x40) {
            card_dialog_flags_mp_us.b0 = 0;
            D_001D8294_sda++;
        }
        break;
    case 8:
        p = mp_active_pad_us->f1A4;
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
        p = mp_active_pad_us->f1A4;
        if (p & 0x20) {
            save_request_create(0, 0);
        } else if (p & 0x10) {
            if (D_L39_00242B2D) { mp_l39_request_first_level_us(); break; }
            card_dialog_flags_mp_us.b5 = 1;
            card_dialog_flags_mp_us.b1 = 0;
            card_dialog_flags_mp_us.b2 = 0;
            if (D_L39_00242B2C == 0) D_001D8294_sda++;
        }
        break;
    case 22:
        if (mp_active_pad_us->f1A4 & 0x40) {
            card_dialog_flags_mp_us.b6 = 0;
            card_dialog_flags_mp_us.b10 = 0;
            card_dialog_flags_mp_us.b1 = 0;
            card_dialog_flags_mp_us.b2 = 0;
            if (D_L39_00242B2C == 0) D_001D8294_sda++; else D_001D8294_sda++;
        }
        break;
    case 19: case 20: case 24: {
        CardDialogMemcard *e = &mp_memcard_block_us;
        if (e->f8 != 2) { mp_l39_request_first_level_us(); break; }
        if (e->f10 == 0) D_L39_00240578 = 11;
        else if (e->f10 == -1) { e->f10 = 0; D_L39_00240578 = 11; }
        else if (e->f10 == -2) D_L39_00240578 = 7;
        else D_L39_00240578 = 14;
        D_001D8294_sda++;
        break;
    }
    case 14:
        if (memcard_load_requested_mp_us == 0) break;
    case 4: case 5: case 7:
        if (mp_active_pad_us->f1A4 & 0x40) {
            card_dialog_flags_mp_us.b1 = 0;
            card_dialog_flags_mp_us.b2 = 0;
            D_001D8294_sda++;
        }
        break;
    case 21:
        if (D_L39_00242B2C != 0 && memcard_load_requested_mp_us == 0) {
            if (mp_active_pad_us->f1A4 & 0x40) {
                func_L01_003EFA70_005E10A8();
                card_dialog_flags_mp_us.b1 = 0;
                card_dialog_flags_mp_us.b2 = 0;
                card_dialog_flags_mp_us.b5 = 1;
                mp_l39_request_first_level_us();
            }
        } else if (D_L39_00242B2D) {
            if (mp_active_pad_us->f1A4 & 0x40) mp_l39_request_first_level_us();
        } else if (mp_active_pad_us->f1A4 & 0x40) {
            card_dialog_flags_mp_us.b1 = 0;
            card_dialog_flags_mp_us.b2 = 0;
            D_001D8294_sda++;
        }
        break;
    case 26: case 27:
        p = mp_active_pad_us->f1A4;
        if (p & 0x40) {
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
                if (mp_active_pad_us->f1A4 & 0x40) {
                    func_L01_003EFA70_005E10A8();
                    card_dialog_flags_mp_us.b1 = 0;
                    card_dialog_flags_mp_us.b2 = 0;
                    mp_l39_request_first_level_us();
                }
                if (mp_active_pad_us->f1A4 & 0x10) {
                    card_dialog_flags_mp_us.b5 = 1;
                    card_dialog_flags_mp_us.b1 = 0;
                    card_dialog_flags_mp_us.b2 = 0;
                    D_001D8294_sda++;
                }
            } else if (mp_active_pad_us->f1A4 & 0x40) {
                card_dialog_flags_mp_us.b5 = 1;
                card_dialog_flags_mp_us.b1 = 0;
                card_dialog_flags_mp_us.b2 = 0;
                D_001D8294_sda++;
            }
        } else if (D_L39_00242B2D) {
            if (mp_active_pad_us->f1A4 & 0x20) mp_l39_request_first_level_us();
        } else if (mp_active_pad_us->f1A4 & 0x40) {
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
    case 28: case 29: case 30: case 31: case 32:
        break;
    }
}
/* localdecomp:end func_L39_005E10A8 */
