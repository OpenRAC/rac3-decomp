#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"

LINKER_REMNANT("asm/levels", func_L39_005A0008);

/* localdecomp:start func_L39_005A0010 */
typedef int u128_t __attribute__((mode(TI)));

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
} MpMobyClassPacket;

typedef struct {
    u8 pad0[0xA];
    s16 fA;
    u8 padC[4];
} MpMobyTextureEntry;

typedef struct {
    u8 b0;
    u8 pad1[0xB];
    s32 fC;
} MpMobyTexRemapEntry;

typedef struct {
    u8 pad0[0x10];
    u8 b10;
    u8 pad11[3];
    s32 f14;
    u8 pad18[4];
    s32 f1C[1];
} MpMobySequence;

typedef struct {
    s32 f0;
    u8 b4;
    u8 b5;
    u8 b6;
    u8 pad7;
    u8 b8;
    u8 pad9[2];
    u8 bB;
    u8 bC;
    u8 padD[3];
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1C;
    s32 f20;
    u8 pad24[4];
    s32 f28;
    u8 b2C;
    u8 pad2D[0x1A];
    u8 b47;
    s32 tbl[1];
} MpMobyClassHeader;

extern s32 mp_vram_layout[];
extern u8 shared_texture_registers_mp[];
extern u8 mp_moby_class_slot_by_id[];
extern u8 moby_class_remaps_mp[];
extern void texture_packets_setup(s32, void *, void *, s32);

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

    packet_count = moby_class->b4 + moby_class->b5 + moby_class->b6;
    if (moby_class->b2C != 0) {
        packet_count += *((u8 *)moby_class + (moby_class->b2C << 4) + 1);
    }
    if (moby_class->f0 != 0) {
        moby_class->f0 = (s32)moby_class + moby_class->f0;
        r = (MpMobyClassPacket *)moby_class->f0;
        for (k = 0; k < packet_count; k++) {
            r->f0 = r->f0 + (s32)moby_class;
            r->f8 = r->f8 + (s32)moby_class;
            r++;
        }
    }
    if (moby_class->f10 != 0) {
        moby_class->f10 = (s32)moby_class + moby_class->f10;
    }
    if (moby_class->f14 != 0) {
        moby_class->f14 = (s32)moby_class + moby_class->f14;
    }
    if (moby_class->f18 != 0) {
        moby_class->f18 = (s32)moby_class + moby_class->f18;
    }
    if (moby_class->f1C != 0) {
        s32 cnt;
        s32 i;

        moby_class->f1C = (s32)moby_class + moby_class->f1C;
        cnt = *(s32 *)moby_class->f1C;
        for (i = 0; i < cnt; i++) {
            ((s32 *)moby_class->f1C)[i + 1] = ((s32 *)moby_class->f1C)[i + 1] + (s32)moby_class;
        }
    }
    if (moby_class->f20 != 0) {
        MpMobyTexRemapEntry *e;

        moby_class->f20 = (s32)moby_class + moby_class->f20;
        e = (MpMobyTexRemapEntry *)moby_class->f20;
        for (;;) {
            u8 *d;

            e->fC = e->fC + (s32)moby_class;
            d = (u8 *)e;
            if (e->b0 != 0xFF) {
                do {
                    *d = remap[*d];
                    d++;
                } while (*d != 0xFF);
            }
            if (e->fC < 0) {
                break;
            }
            e++;
        }
    }
    if (moby_class->bB != 0) {
        u8 hi = moby_class->bB >> 4;
        s32 lo = moby_class->bB & 0xF;
        s16 *clut_blocks = (s16 *)(moby_class->f20 - ((lo * hi) << 10) - 0x10);
        s32 m;
        s16 v;

        for (m = 0; m < hi; m++) {
            if (textures != 0) {
                v = textures[remap[m]].fA;
                clut_blocks[m] = v + (mp_vram_layout[8] >> 8);
            } else {
                clut_blocks[m] = (u16)((*(unsigned long *)(shared_texture_registers_mp + remap[m] * 0x18) >> 37) & 0x3FFF);
            }
        }
    }
    if (moby_class->f28 != 0) {
        moby_class->f28 = (s32)moby_class + moby_class->f28;
    }
    for (q = 0; q < moby_class->bC; q++) {
        MpMobySequence *o;
        s32 t;

        if (moby_class->tbl[q] != 0) {
            o = (MpMobySequence *)((s32)moby_class + moby_class->tbl[q]);
            moby_class->tbl[q] = (s32)o;
            if (moby_class->b8 == 0) {
                if (o->b10 >= 2) {
                    o->b10 = 1;
                }
            }
            if (o->f14 != 0) {
                o->f14 = (s32)o + o->f14;
            }
            for (t = 0; t < o->b10; t++) {
                o->f1C[t] = (s32)moby_class + o->f1C[t];
            }
        }
    }
    if (class_index >= 0) {
        *(u128_t *)(moby_class_remaps_mp + (mp_moby_class_slot_by_id[class_index] << 4)) = *(u128_t *)remap;
    }
    if (moby_class->f0 != 0) {
        texture_packets_setup(moby_class->f0, textures, remap, packet_count);
    }
    if (moby_class->b47 == 0xFF) {
        moby_class->b47 = 0;
    }
}
/* localdecomp:end func_L39_005A0010 */
