#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"

struct HudTexCounts {
    unsigned char pad0[0x14];
    int mid_ends[8];
    int ends[16];
    int loaded[16];
};
struct HudBank {
    int unk_00;
    int off4;
    int off8;
    int offC;
    int off10;
    unsigned char pad14[0x40];
    int has54;
    int size58;
    int has5C;
    int has60;
    int has64;
    unsigned char pad68[0x2C];
    int unk_94;
    int unk_98;
    int unk_9C;
    int unk_A0;
    int unk_A4;
};
struct HudTexPage {
    unsigned int source_address;
    unsigned short gs_block_offset;
    unsigned char width_log2;
    unsigned char height_log2;
};
struct HudState {
    int serial;
    int unk_04;
    int unk_08;
    int z;
    int heap_cur;
    int heap_end;
    union {
        struct HudTexCounts *counts;
        struct HudBank *bank;
    } header;
    void *anim_defs;
    void *frame_refs;
    struct HudTexPage *image_pages;
    struct HudTexPage *palette_pages;
};

/* localdecomp:start func_L39_0059C088 */
extern struct HudState level_texture_tables_mp __attribute__((section(".sdata")));
extern void hud_link_bank(int, int);
extern int mp_hud_upload_base[];
extern int D_001D7420_sda;
extern void gs_upload_image_mp(unsigned int, int, int, int, int, int);

typedef struct {
    /* 0x00 */ u8 pad_00[0x34];
    /* 0x34 */ int unk_34;
} HudSendResidentBankBankBytes;


/* Uploads every image page of HUD texture bank `bank` to video memory and records where each one
   went. If the bank has no data address yet, it first links bank 0 to base. */
void hud_send_resident_bank(int bank, int base, int immediate)
{
    struct HudTexCounts *counts;
    int gs_address;
    int bank_bytes;
    int first;
    int end;
    int i;
    int gs_block;
    int width_log2;
    int height_log2;
    int size;
    if (level_texture_tables_mp.header.counts->loaded[bank] == 0) {
        hud_link_bank(0, base);
        gs_address = mp_hud_upload_base[0];
    } else {
        gs_address = mp_hud_upload_base[0];
    }
    counts = level_texture_tables_mp.header.counts;
    bank_bytes = bank << 2;
    first = bank == 0 ? 0 : counts->ends[bank - 1];
    i = first;
    end = ((HudSendResidentBankBankBytes *)((unsigned char *)level_texture_tables_mp.header.counts + bank_bytes))->unk_34;
    do {
        for (; i < end; i++) {
            gs_block = gs_address >> 8;
            width_log2 = level_texture_tables_mp.image_pages[i].width_log2;
            height_log2 = level_texture_tables_mp.image_pages[i].height_log2;
            size = 1 << (width_log2 + height_log2);
            gs_upload_image_mp(level_texture_tables_mp.image_pages[i].source_address, gs_block, 0x1B, width_log2,
                          height_log2, immediate);
            gs_address += size * 4;
            level_texture_tables_mp.image_pages[i].gs_block_offset = gs_block;
            D_001D7420_sda = gs_address;
        }
    } while (0);
}
/* localdecomp:end func_L39_0059C088 */
