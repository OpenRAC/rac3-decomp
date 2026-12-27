#include "common.h"
#include "names/levels/data_01.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "structs/shared_moby_records.h"
#include "structs/moby_types.h"

/* localdecomp:start func_L01_00427220 */
#include "vu0.h"


typedef struct {
    s32 unk_00;
    s32 pad4[3];
} TieClassPart;


extern s32 tie_class_count;
__asm__(".extern D_L01_001E0ED0, 16");
extern u8 tie_class_slot_table[];
extern s16 tie_class_ids_by_slot[];
extern u8 *tie_class_table[];
extern s32 D_L01_00243800[];
extern u8 tie_class_texture_indices[];
extern unsigned long class_texture_gs_regs[];
extern s32 gs_buffer_addresses_level[];

/* Registers a tie class: records it under class_id, turns the offsets in its data into pointers,
   stores its 16 texture indices and fills its GS texture register packets. The registers come
   from textures, or from the already built texture list when textures is null. */
void tie_class_register(TieClassData *tie_class, TieTextureEntry *textures, vu0_q *texture_indices, s32 class_id) {
    s32 i;
    s32 j;
    s32 k;
    u8 *indices;
    TieClassRegisterView *packet;

    tie_class_slot_table[class_id] = tie_class_count;
    tie_class_ids_by_slot[tie_class_count] = class_id;
    tie_class_table[tie_class_count] = (u8 *)tie_class;
    tie_class->unk_46 = tie_class_count;
    D_L01_00243800[tie_class_count++] = tie_class->unk_48 * 1024.0f;
    tie_class->unk_20 = -1;
    tie_class->unk_3E = 0;

    for (i = 0; i < 3; i++) {
        if (tie_class->f[i] != 0) {
            tie_class->f[i] += (s32)tie_class;
            for (j = 0; j < tie_class->b[i]; j++) {
                ((TieClassPart *)tie_class->f[i])[j].unk_00 += tie_class->f[i];
            }
        }
    }
    if (tie_class->b[1] == 0) {
        tie_class->unk_14 = 8190.0f;
    }
    if (tie_class->b[2] == 0) {
        tie_class->unk_18 = 8192.0f;
    }
    tie_class->unk_30 = 0;
    tie_class->unk_34 += (s32)tie_class;
    tie_class->packet += (s32)tie_class;

    indices = tie_class_texture_indices + (tie_class_slot_table[class_id] << 4);
    *(vu0_q *)indices = *texture_indices;

    packet = (TieClassRegisterView *)tie_class->packet;
    for (k = 0; k < tie_class->b[3]; k++) {
        s32 t = indices[k];
        s32 k10 = packet->w.f10;
        s32 k14 = packet->w.f14;
        s32 k30 = packet->w.f30;
        s32 k34 = packet->w.f34;

        if (textures != 0) {
            TieTextureEntry *e = &textures[t];
            s32 base = gs_buffer_addresses_level[8] >> 8;
            s32 w = (s16)e->w;
            s32 tw = 30 - plzcw_asm(w);
            s32 th = 30 - plzcw_asm(e->h);
            s32 tbw1 = w >> 7;
            s32 tbw = w >> 6;
            s32 cbp = e->cbp + base;
            s32 mxl = e->nmip - 1;
            s32 tbp2 = e->tbp2 + base;
            s32 tbp3 = e->tbp3 + base;
            if (tbw < 1) tbw = 1;
            if (tbw1 < 1) tbw1 = 1;

            packet->q.d0 = ((unsigned long)0 << 0) | ((unsigned long)tbw << 14) | ((unsigned long)0x13 << 20) |
                      ((unsigned long)tw << 26) | ((unsigned long)th << 30) | ((unsigned long)1 << 34) |
                      ((unsigned long)0 << 35) | ((unsigned long)cbp << 37) |
                      ((unsigned long)0 << 51) | ((unsigned long)0 << 55) | ((unsigned long)0 << 56) |
                      ((unsigned long)4 << 61);
            packet->q.d10 = ((unsigned long)0 << 0) | ((unsigned long)mxl << 2) | ((unsigned long)1 << 5) |
                       ((unsigned long)k14 << 6) | ((unsigned long)0 << 9) | ((unsigned long)0 << 19) |
                       ((unsigned long)k10 << 32);
            packet->q.d20 = ((unsigned long)0 << 0) | ((unsigned long)tbw1 << 14) | ((unsigned long)tbp2 << 20) |
                       ((unsigned long)1 << 34) | ((unsigned long)tbp3 << 40) | ((unsigned long)1 << 54);
            packet->q.d30 = ((unsigned long)k30 << 0) | ((unsigned long)k34 << 2) | ((unsigned long)t << 24);
        } else {
            unsigned long v0 = class_texture_gs_regs[t * 3];
            unsigned long v1 = class_texture_gs_regs[t * 3 + 1];
            unsigned long v2 = class_texture_gs_regs[t * 3 + 2];
            packet->q.d0 = v0;
            packet->q.d10 = (v1 & 0x1C) | ((unsigned long)1 << 5) | ((unsigned long)k14 << 6) | ((unsigned long)k10 << 32);
            packet->q.d20 = v2;
            packet->q.d30 = ((unsigned long)k30 << 0) | ((unsigned long)k34 << 2) | ((unsigned long)t << 24);
        }
        packet++;
    }
}
/* localdecomp:end func_L01_00427220 */

/* localdecomp:start func_L01_004275F8 */


typedef struct {
    s32 unk_00;
    s32 unk_04;
} ShrubClassMeshEntry;

typedef struct {
    u8 pad0[0x10];
    f32 unk_10;
    u8 pad14[2];
    s16 unk_16;
    s32 unk_18;
    s32 unk_1C;
    u8 pad20[6];
    u16 unk_26;
    s16 unk_28;
    u8 pad2A[2];
    s32 unk_2C;
    u8 pad30[0x10];
    ShrubClassMeshEntry list[1];
} ShrubClass;

extern s32 shrub_class_count;
extern u8 shrub_class_slot_table[];
extern s16 shrub_class_ids_by_slot[];
extern u8 *shrub_classes[];
extern s32 D_L01_00239DF0[];
extern u8 shrub_class_texture_indices[];

/* Registers a shrub class: records it under class_id, relocates its data, stores its 16 texture
   indices, fills the billboard's texture registers (from billboard when not null) and fills the
   texture registers of each of its draw packets. */
void shrub_class_register(ShrubClass *shrub_class, TieTextureEntry *textures, vu0_q *texture_indices, struct ShrubClassRegisterBillboard *billboard, s32 class_id) {
    s32 i;
    s32 j;
    u8 *indices;
    TieClassPrepareView *r;

    shrub_class_slot_table[class_id] = shrub_class_count;
    shrub_class_ids_by_slot[shrub_class_count] = class_id;
    shrub_classes[shrub_class_count] = (u8 *)shrub_class;
    shrub_class->unk_26 = shrub_class_count;
    D_L01_00239DF0[shrub_class_count++] = shrub_class->unk_10 * 1024.0f;
    shrub_class->unk_18 = 0;
    shrub_class->unk_16 = 0;
    if (shrub_class->unk_2C != 0) {
        shrub_class->unk_2C += (s32)shrub_class;
    }
    {
        s32 n;

        for (n = 0; n < shrub_class->unk_28; n++) {
            shrub_class->list[n].unk_00 += (s32)shrub_class;
        }
    }
    if (shrub_class->unk_1C != 0) {
        s32 k10;
        s32 k14;

        shrub_class->unk_1C += (s32)shrub_class;
        r = (TieClassPrepareView *)shrub_class->unk_1C;
        k10 = r->w.f10;
        k14 = r->w.f14;
        if (billboard != 0) {
            s32 buf[4];
            s32 b;

            for (b = 0; b < 4; b++) {
                buf[b] = billboard->unk_00 >> (b + 6);
                if (buf[b] <= 0) buf[b] = 1;
            }
            {
                s32 base = gs_buffer_addresses_level[8] >> 8;
                s32 tw = 30 - plzcw_asm(billboard->unk_00);
                s32 th = 30 - plzcw_asm(billboard->unk_02);
                s32 mxl = billboard->unk_04 - 1;
                s32 cbp = billboard->unk_06 + base;
                s32 tbp0 = billboard->unk_08 + base;
                s32 tbp1 = billboard->unk_0A + base;
                s32 tbp2 = billboard->unk_0C + base;
                s32 tbp3 = billboard->unk_0E + base;

                r->q.d10 = ((unsigned long)mxl << 2) | ((unsigned long)1 << 5) | ((unsigned long)k14 << 6) |
                           ((unsigned long)k10 << 32);
                r->q.d20 = ((unsigned long)tbp0 << 0) | ((unsigned long)buf[0] << 14) | ((unsigned long)0x13 << 20) |
                           ((unsigned long)tw << 26) | ((unsigned long)th << 30) | ((unsigned long)1 << 34) |
                           ((unsigned long)cbp << 37) | ((unsigned long)4 << 61);
                r->q.d30 = ((unsigned long)tbp1 << 0) | ((unsigned long)buf[1] << 14) | ((unsigned long)tbp2 << 20) |
                           ((unsigned long)buf[2] << 34) | ((unsigned long)tbp3 << 40) | ((unsigned long)buf[3] << 54);
            }
        } else {
            s32 d;

            for (d = 0; class_texture_gs_regs[(d + 1) * 3] != 0; d++) {
            }
            {
                unsigned long v0 = class_texture_gs_regs[d * 3];
                unsigned long v1 = class_texture_gs_regs[d * 3 + 1];
                unsigned long v2 = class_texture_gs_regs[d * 3 + 2];
                r->q.d20 = v0;
                r->q.d30 = v2;
                r->q.d10 = (v1 & 0x1C) | ((unsigned long)1 << 5) | ((unsigned long)k14 << 6) | ((unsigned long)k10 << 32);
            }
        }
    }

    indices = shrub_class_texture_indices + (shrub_class_slot_table[class_id] << 4);
    *(vu0_q *)indices = *texture_indices;

    for (i = 0; i < shrub_class->unk_28; i++) {
        u8 *sub = (u8 *)shrub_class->list[i].unk_00;
        s32 *g = (s32 *)(sub + 0x10);
        TieClassPrepareView *pkt = (TieClassPrepareView *)((u8 *)g + (g[1] << 4) + 0x10);

        for (j = 0; j < g[0]; j++) {
            s32 t = indices[pkt->w.f20];
            s32 k0 = pkt->w.f0;
            s32 k4 = pkt->w.f4;
            s32 k10 = pkt->w.f10;
            s32 k14 = pkt->w.f14;

            if (textures != 0) {
                TieTextureEntry *e = &textures[t];
                s32 base = gs_buffer_addresses_level[8] >> 8;
                s32 w = (s16)e->w;
                s32 tbw = w >> 6;
                s32 tbw1 = w >> 7;
                s32 tw, th, cbp, mxl, tbp2, tbp3;
                if (tbw < 1) tbw = 1;
                if (tbw1 < 1) tbw1 = 1;
                tw = 30 - plzcw_asm(w);
                th = 30 - plzcw_asm(e->h);
                cbp = e->cbp + base;
                mxl = e->nmip - 1;
                tbp2 = e->tbp2 + base;
                tbp3 = e->tbp3 + base;

                pkt->q.d0 = ((unsigned long)mxl << 2) | ((unsigned long)1 << 5) | ((unsigned long)k4 << 6) |
                            ((unsigned long)k0 << 32);
                pkt->q.d10 = ((unsigned long)k10 << 0) | ((unsigned long)k14 << 2) | ((unsigned long)t << 24);
                pkt->q.d20 = ((unsigned long)tbw1 << 14) | ((unsigned long)tbp2 << 20) | ((unsigned long)1 << 34) |
                             ((unsigned long)tbp3 << 40) | ((unsigned long)1 << 54);
                pkt->q.d30 = ((unsigned long)tbw << 14) | ((unsigned long)0x13 << 20) | ((unsigned long)tw << 26) |
                             ((unsigned long)th << 30) | ((unsigned long)1 << 34) | ((unsigned long)cbp << 37) |
                             ((unsigned long)4 << 61);
            } else {
                unsigned long v0 = class_texture_gs_regs[t * 3];
                unsigned long v1 = class_texture_gs_regs[t * 3 + 1];
                unsigned long v2 = class_texture_gs_regs[t * 3 + 2];
                pkt->q.d0 = (v1 & 0x1C) | ((unsigned long)1 << 5) | ((unsigned long)k4 << 6) | ((unsigned long)k0 << 32);
                pkt->q.d10 = ((unsigned long)k10 << 0) | ((unsigned long)k14 << 2) | ((unsigned long)t << 24);
                pkt->q.d20 = v2;
                pkt->q.d30 = v0;
            }
            pkt++;
        }
    }
}
/* localdecomp:end func_L01_004275F8 */
