#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "vu0.h"

LINKER_REMNANT("asm/levels", func_L39_005A0008);

/* localdecomp:start func_L39_005A0010 */

typedef struct {
    s32 unk_00;
    s32 unk_04;
    s32 unk_08;
    s32 unk_0C;
} MpMobyClassPacket;

typedef struct {
    u8 pad0[0xA];
    s16 unk_0A;
    u8 padC[4];
} MpMobyTextureEntry;

typedef struct {
    u8 unk_00;
    u8 pad1[0xB];
    s32 unk_0C;
} MpMobyTexRemapEntry;

typedef struct {
    u8 pad0[0x10];
    u8 unk_10;
    u8 pad11[3];
    s32 unk_14;
    u8 pad18[4];
    s32 unk_1C[1];
} MpMobySequence;

typedef struct {
    s32 groups;
    u8 unk_04;
    u8 unk_05;
    u8 unk_06;
    u8 pad7;
    u8 unk_08;
    u8 pad9[2];
    u8 unk_0B;
    u8 unk_0C;
    u8 padD[3];
    s32 unk_10;
    s32 unk_14;
    s32 unk_18;
    s32 unk_1C;
    s32 unk_20;
    u8 pad24[4];
    s32 unk_28;
    u8 unk_2C;
    u8 pad2D[0x1A];
    u8 unk_47;
    s32 tbl[1];
} MpMobyClassHeader;

extern s32 mp_vram_layout[];
extern u8 shared_texture_registers_mp[];
extern u8 mp_moby_class_slot_by_id[];
extern u8 moby_class_remaps_mp[];
extern void texture_packets_setup(s32, void *, void *, s32);

typedef struct {
    /* 0x00 */ unsigned long unk_00;
    /* 0x08 */ u8 pad_08[0x10];
} SharedTextureRegisterEntry;


/* Prepares a loaded moby class: turns its offsets (packets, tables, animation sequences) into
   pointers, remaps its texture indices through remap, writes the CLUT block numbers it needs and
   builds its texture registers. A class_index of 0 or more also stores the class's 16-byte
   remap. */
void moby_class_prepare_mp(MpMobyClassHeader *moby_class, MpMobyTextureEntry *textures, u8 *remap, s32 class_index)
{
    s32 packet_count;
    MpMobyClassPacket *r;
    s32 k;
    s32 q;

    packet_count = moby_class->unk_04 + moby_class->unk_05 + moby_class->unk_06;
    if (moby_class->unk_2C != 0) {
        packet_count += *((u8 *)moby_class + (moby_class->unk_2C << 4) + 1);
    }
    if (moby_class->groups != 0) {
        moby_class->groups = (s32)moby_class + moby_class->groups;
        r = (MpMobyClassPacket *)moby_class->groups;
        for (k = 0; k < packet_count; k++) {
            r->unk_00 = r->unk_00 + (s32)moby_class;
            r->unk_08 = r->unk_08 + (s32)moby_class;
            r++;
        }
    }
    if (moby_class->unk_10 != 0) {
        moby_class->unk_10 = (s32)moby_class + moby_class->unk_10;
    }
    if (moby_class->unk_14 != 0) {
        moby_class->unk_14 = (s32)moby_class + moby_class->unk_14;
    }
    if (moby_class->unk_18 != 0) {
        moby_class->unk_18 = (s32)moby_class + moby_class->unk_18;
    }
    if (moby_class->unk_1C != 0) {
        s32 cnt;
        s32 i;

        moby_class->unk_1C = (s32)moby_class + moby_class->unk_1C;
        cnt = *(s32 *)moby_class->unk_1C;
        for (i = 0; i < cnt; i++) {
            ((s32 *)moby_class->unk_1C)[i + 1] = ((s32 *)moby_class->unk_1C)[i + 1] + (s32)moby_class;
        }
    }
    if (moby_class->unk_20 != 0) {
        MpMobyTexRemapEntry *e;

        moby_class->unk_20 = (s32)moby_class + moby_class->unk_20;
        e = (MpMobyTexRemapEntry *)moby_class->unk_20;
        for (;;) {
            u8 *d;

            e->unk_0C = e->unk_0C + (s32)moby_class;
            d = (u8 *)e;
            if (e->unk_00 != 0xFF) {
                do {
                    *d = remap[*d];
                    d++;
                } while (*d != 0xFF);
            }
            if (e->unk_0C < 0) {
                break;
            }
            e++;
        }
    }
    if (moby_class->unk_0B != 0) {
        u8 hi = moby_class->unk_0B >> 4;
        s32 lo = moby_class->unk_0B & 0xF;
        s16 *clut_blocks = (s16 *)(moby_class->unk_20 - ((lo * hi) << 10) - 0x10);
        s32 m;
        s16 v;

        for (m = 0; m < hi; m++) {
            if (textures != 0) {
                v = textures[remap[m]].unk_0A;
                clut_blocks[m] = v + (mp_vram_layout[8] >> 8);
            } else {
                clut_blocks[m] = (u16)((((SharedTextureRegisterEntry *)shared_texture_registers_mp)[remap[m]].unk_00 >> 37) & 0x3FFF);
            }
        }
    }
    if (moby_class->unk_28 != 0) {
        moby_class->unk_28 = (s32)moby_class + moby_class->unk_28;
    }
    for (q = 0; q < moby_class->unk_0C; q++) {
        MpMobySequence *o;
        s32 t;

        if (moby_class->tbl[q] != 0) {
            o = (MpMobySequence *)((s32)moby_class + moby_class->tbl[q]);
            moby_class->tbl[q] = (s32)o;
            if (moby_class->unk_08 == 0) {
                if (o->unk_10 >= 2) {
                    o->unk_10 = 1;
                }
            }
            if (o->unk_14 != 0) {
                o->unk_14 = (s32)o + o->unk_14;
            }
            for (t = 0; t < o->unk_10; t++) {
                o->unk_1C[t] = (s32)moby_class + o->unk_1C[t];
            }
        }
    }
    if (class_index >= 0) {
        ((vu0_q *)moby_class_remaps_mp)[mp_moby_class_slot_by_id[class_index]] = *(vu0_q *)remap;
    }
    if (moby_class->groups != 0) {
        texture_packets_setup(moby_class->groups, textures, remap, packet_count);
    }
    if (moby_class->unk_47 == 0xFF) {
        moby_class->unk_47 = 0;
    }
}
/* localdecomp:end func_L39_005A0010 */
