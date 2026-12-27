#include "common.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L01_0041C4A0 */
typedef struct {
    u8 pad[0x14];
    int a[8];
    int b[16];
    int base[8];
} HudBankHeader;

extern int hud_bank_header[];
extern int hud_sprite_textures[];
extern int hud_bank_first_records[];

typedef struct {
    /* 0x00 */ int unk_00;
    /* 0x04 */ s16 unk_04;
    /* 0x06 */ u8 pad_06[0x2];
} HudSpriteTextureEntry;

typedef struct {
    /* 0x00 */ int unk_00;
    /* 0x04 */ u8 pad_04[0x4];
} HudBankFirstRecordEntry;



/* Unlinks HUD bank n: turns the pointers in its two sets of 8-byte records back into offsets
   marked with the top bit and forgets the bank's base. For bank 0 it first clears a halfword in
   every record of the second set. */
void unlink_hud_bank(int bank) {
    int bank_base = ((HudBankHeader *)hud_bank_header[0])->base[bank];
    int i;
    int end;
    int start;
    int j;

    if (bank == 0) {
        for (j = 0; j < ((HudBankHeader *)hud_bank_header[0])->b[0]; j++) {
            ((HudSpriteTextureEntry *)hud_sprite_textures[0])[j].unk_04 = 0;
        }
    }
    start = bank != 0 ? ((HudBankHeader *)hud_bank_header[0])->a[bank - 1] : 0;
    end = ((HudBankHeader *)hud_bank_header[0])->a[bank];
    for (i = start; i < end; i++) {
        ((HudBankFirstRecordEntry *)hud_bank_first_records[0])[i].unk_00 -= bank_base;
        ((HudBankFirstRecordEntry *)hud_bank_first_records[0])[i].unk_00 |= 0x80000000;
    }
    start = bank != 0 ? ((HudBankHeader *)hud_bank_header[0])->b[bank - 1] : 0;
    end = ((HudBankHeader *)hud_bank_header[0])->b[bank];
    for (i = start; i < end; i++) {
        ((HudSpriteTextureEntry *)hud_sprite_textures[0])[i].unk_00 -= bank_base;
        ((HudSpriteTextureEntry *)hud_sprite_textures[0])[i].unk_00 |= 0x80000000;
    }
    ((HudBankHeader *)hud_bank_header[0])->base[bank] = 0;
}
/* localdecomp:end func_L01_0041C4A0 */
