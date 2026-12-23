#include "common.h"

/* localdecomp:start func_L39_005A0440 */
#include "vu0.h"

typedef int u128_005A0440 __attribute__((mode(TI)));

typedef struct {
    u8 pad0[4];
    u16 w;
    s16 h;
    s16 nmip;
    s16 cbp;
    s16 tbp2;
    s16 tbp3;
} Tex_005A0440;

typedef union {
    struct {
        unsigned long d0;
        unsigned long r8;
        unsigned long d10;
        unsigned long r18;
        unsigned long d20;
        unsigned long r28;
        unsigned long d30;
        unsigned long r38;
        unsigned long d40;
        unsigned long r48;
    } q;
    struct {
        s32 f0;
        s32 f4;
        s32 f8;
        s32 fC;
        s32 f10;
        s32 f14;
        s32 f18;
        s32 f1C;
        s32 f20;
        s32 f24;
        s32 f28;
        s32 f2C;
        s32 f30;
        s32 f34;
    } w;
} Rec_005A0440;

typedef struct {
    s32 f0;
    s32 pad4[3];
} Sub_005A0440;

typedef struct {
    s32 f[3];
    u8 b[4];
    f32 f10;
    f32 f14;
    f32 f18;
    s32 f1C;
    s32 f20;
    u8 pad24[0xC];
    s32 f30;
    s32 f34;
    u8 pad38[6];
    s16 f3E;
    u8 pad40[6];
    s16 f46;
    f32 f48;
} Obj_005A0440;

extern s32 D_L39_0024C9E0;
__asm__(".extern D_L39_0024C9E0, 16");
extern u8 D_L39_002BA740[];
extern s16 D_L39_002BA640[];
extern u8 *D_L39_002BA440[];
extern s32 D_L39_002C1740[];
extern u8 D_L39_002C1B40[];
extern unsigned long D_L39_00268A40[];
extern s32 D_001FC450[];

/* Registers and prepares a loaded scenery class, probably a tie class with three levels of
   detail: records its scale in the class tables, turns its offsets into pointers and writes each
   texture's GS registers, using the texture entries if given and the preset table otherwise. */
void func_L39_005A0440(Obj_005A0440 *tie_class, Tex_005A0440 *tex, u128_005A0440 *remap, s32 class_index) {
    s32 i;
    s32 j;
    s32 k;
    u8 *class_remap;
    Rec_005A0440 *block;

    D_L39_002BA740[class_index] = D_L39_0024C9E0;
    D_L39_002BA640[D_L39_0024C9E0] = class_index;
    D_L39_002BA440[D_L39_0024C9E0] = (u8 *)tie_class;
    tie_class->f46 = D_L39_0024C9E0;
    D_L39_002C1740[D_L39_0024C9E0++] = tie_class->f48 * 1024.0f;
    tie_class->f20 = -1;
    tie_class->f3E = 0;

    for (i = 0; i < 3; i++) {
        if (tie_class->f[i] != 0) {
            tie_class->f[i] += (s32)tie_class;
            for (j = 0; j < tie_class->b[i]; j++) {
                ((Sub_005A0440 *)tie_class->f[i])[j].f0 += tie_class->f[i];
            }
        }
    }
    if (tie_class->b[1] == 0) {
        tie_class->f14 = 8190.0f;
    }
    if (tie_class->b[2] == 0) {
        tie_class->f18 = 8192.0f;
    }
    tie_class->f30 = 0;
    tie_class->f34 += (s32)tie_class;
    tie_class->f1C += (s32)tie_class;

    class_remap = D_L39_002C1B40 + (D_L39_002BA740[class_index] << 4);
    *(u128_005A0440 *)class_remap = *remap;

    block = (Rec_005A0440 *)tie_class->f1C;
    for (k = 0; k < tie_class->b[3]; k++) {
        s32 t = class_remap[k];
        s32 lod_k = block->w.f10;
        s32 min_filter = block->w.f14;
        s32 wrap_s = block->w.f30;
        s32 wrap_t = block->w.f34;

        if (tex != 0) {
            Tex_005A0440 *e = &tex[t];
            s32 base = D_001FC450[8] >> 8;
            s32 w = (s16)e->w;
            s32 tw = 30 - plzcw_asm(w);
            s32 th = 30 - plzcw_asm(e->h);
            s32 mip_buffer_width = w >> 7;
            s32 buffer_width = w >> 6;
            s32 clut_block = e->cbp + base;
            s32 mip_count = e->nmip - 1;
            s32 mip2_block = e->tbp2 + base;
            s32 mip3_block = e->tbp3 + base;
            if (buffer_width < 1) buffer_width = 1;
            if (mip_buffer_width < 1) mip_buffer_width = 1;

            block->q.d0 = ((unsigned long)0 << 0) | ((unsigned long)buffer_width << 14) | ((unsigned long)0x13 << 20) |
                      ((unsigned long)tw << 26) | ((unsigned long)th << 30) | ((unsigned long)1 << 34) |
                      ((unsigned long)0 << 35) | ((unsigned long)clut_block << 37) |
                      ((unsigned long)0 << 51) | ((unsigned long)0 << 55) | ((unsigned long)0 << 56) |
                      ((unsigned long)4 << 61);
            block->q.d10 = ((unsigned long)0 << 0) | ((unsigned long)mip_count << 2) | ((unsigned long)1 << 5) |
                       ((unsigned long)min_filter << 6) | ((unsigned long)0 << 9) | ((unsigned long)0 << 19) |
                       ((unsigned long)lod_k << 32);
            block->q.d20 = ((unsigned long)0 << 0) | ((unsigned long)mip_buffer_width << 14) | ((unsigned long)mip2_block << 20) |
                       ((unsigned long)1 << 34) | ((unsigned long)mip3_block << 40) | ((unsigned long)1 << 54);
            block->q.d30 = ((unsigned long)wrap_s << 0) | ((unsigned long)wrap_t << 2) | ((unsigned long)t << 24);
        } else {
            unsigned long v0 = D_L39_00268A40[t * 3];
            unsigned long v1 = D_L39_00268A40[t * 3 + 1];
            unsigned long v2 = D_L39_00268A40[t * 3 + 2];
            block->q.d0 = v0;
            block->q.d10 = (v1 & 0x1C) | ((unsigned long)1 << 5) | ((unsigned long)min_filter << 6) | ((unsigned long)lod_k << 32);
            block->q.d20 = v2;
            block->q.d30 = ((unsigned long)wrap_s << 0) | ((unsigned long)wrap_t << 2) | ((unsigned long)t << 24);
        }
        block++;
    }
}
/* localdecomp:end func_L39_005A0440 */

/* localdecomp:start func_L39_005A0818 */
typedef int u128_005A0818 __attribute__((mode(TI)));

typedef struct {
    u8 pad0[4];
    u16 w;
    s16 h;
    s16 nmip;
    s16 cbp;
    s16 tbp2;
    s16 tbp3;
} Tex_005A0818;

typedef union {
    struct {
        unsigned long d0;
        unsigned long r8;
        unsigned long d10;
        unsigned long r18;
        unsigned long d20;
        unsigned long r28;
        unsigned long d30;
        unsigned long r38;
    } q;
    struct {
        s32 f0;
        s32 f4;
        s32 f8;
        s32 fC;
        s32 f10;
        s32 f14;
        s32 f18;
        s32 f1C;
        s32 f20;
        s32 f24;
        s32 f28;
        s32 f2C;
        s32 f30;
        s32 f34;
        s32 f38;
        s32 f3C;
    } w;
} Rec_005A0818;

typedef struct {
    s32 f0;
    s32 f4;
} Ent_005A0818;

typedef struct {
    u8 pad0[0x10];
    f32 f10;
    u8 pad14[2];
    s16 f16;
    s32 f18;
    s32 f1C;
    u8 pad20[6];
    u16 f26;
    s16 f28;
    u8 pad2A[2];
    s32 f2C;
    u8 pad30[0x10];
    Ent_005A0818 list[1];
} Obj_005A0818;

extern s32 D_L39_0024C8F0;
extern u8 D_L39_002B6BA0[];
extern s16 D_L39_002B6B20[];
extern u8 *D_L39_002B6A20[];
extern s32 D_L39_002B83A0[];
extern u8 D_L39_002B89A0[];

/* Registers and prepares a loaded scenery class, probably a shrub class: records its scale in
   the class tables, turns its offsets into pointers, builds the GS registers of its own
   billboard texture (from ti, or the last preset entry) and of every packet in its lists. */
void func_L39_005A0818(Obj_005A0818 *shrub_class, Tex_005A0818 *tex, u128_005A0818 *remap, s16 *ti, s32 class_index) {
    s32 i;
    s32 j;
    u8 *class_remap;
    Rec_005A0818 *r;

    D_L39_002B6BA0[class_index] = D_L39_0024C8F0;
    D_L39_002B6B20[D_L39_0024C8F0] = class_index;
    D_L39_002B6A20[D_L39_0024C8F0] = (u8 *)shrub_class;
    shrub_class->f26 = D_L39_0024C8F0;
    D_L39_002B83A0[D_L39_0024C8F0++] = shrub_class->f10 * 1024.0f;
    shrub_class->f18 = 0;
    shrub_class->f16 = 0;
    if (shrub_class->f2C != 0) {
        shrub_class->f2C += (s32)shrub_class;
    }
    {
        s32 n;

        for (n = 0; n < shrub_class->f28; n++) {
            shrub_class->list[n].f0 += (s32)shrub_class;
        }
    }
    if (shrub_class->f1C != 0) {
        s32 wrap_s;
        s32 wrap_t;

        shrub_class->f1C += (s32)shrub_class;
        r = (Rec_005A0818 *)shrub_class->f1C;
        wrap_s = r->w.f10;
        wrap_t = r->w.f14;
        if (ti != 0) {
            s32 buf[4];
            s32 b;

            for (b = 0; b < 4; b++) {
                buf[b] = ti[0] >> (b + 6);
                if (buf[b] <= 0) buf[b] = 1;
            }
            {
                s32 base = D_001FC450[8] >> 8;
                s32 tw = 30 - plzcw_asm(ti[0]);
                s32 th = 30 - plzcw_asm(ti[1]);
                s32 mxl = ti[2] - 1;
                s32 cbp = ti[3] + base;
                s32 tbp0 = ti[4] + base;
                s32 tbp1 = ti[5] + base;
                s32 tbp2 = ti[6] + base;
                s32 tbp3 = ti[7] + base;

                r->q.d10 = ((unsigned long)mxl << 2) | ((unsigned long)1 << 5) | ((unsigned long)wrap_t << 6) |
                           ((unsigned long)wrap_s << 32);
                r->q.d20 = ((unsigned long)tbp0 << 0) | ((unsigned long)buf[0] << 14) | ((unsigned long)0x13 << 20) |
                           ((unsigned long)tw << 26) | ((unsigned long)th << 30) | ((unsigned long)1 << 34) |
                           ((unsigned long)cbp << 37) | ((unsigned long)4 << 61);
                r->q.d30 = ((unsigned long)tbp1 << 0) | ((unsigned long)buf[1] << 14) | ((unsigned long)tbp2 << 20) |
                           ((unsigned long)buf[2] << 34) | ((unsigned long)tbp3 << 40) | ((unsigned long)buf[3] << 54);
            }
        } else {
            s32 d;

            for (d = 0; D_L39_00268A40[(d + 1) * 3] != 0; d++) {
            }
            {
                unsigned long v0 = D_L39_00268A40[d * 3];
                unsigned long v1 = D_L39_00268A40[d * 3 + 1];
                unsigned long v2 = D_L39_00268A40[d * 3 + 2];
                r->q.d20 = v0;
                r->q.d30 = v2;
                r->q.d10 = (v1 & 0x1C) | ((unsigned long)1 << 5) | ((unsigned long)wrap_t << 6) | ((unsigned long)wrap_s << 32);
            }
        }
    }

    class_remap = D_L39_002B89A0 + (D_L39_002B6BA0[class_index] << 4);
    *(u128_005A0818 *)class_remap = *remap;

    for (i = 0; i < shrub_class->f28; i++) {
        u8 *sub = (u8 *)shrub_class->list[i].f0;
        s32 *g = (s32 *)(sub + 0x10);
        Rec_005A0818 *block = (Rec_005A0818 *)((u8 *)g + (g[1] << 4) + 0x10);

        for (j = 0; j < g[0]; j++) {
            s32 t = class_remap[block->w.f20];
            s32 lod_k = block->w.f0;
            s32 min_filter = block->w.f4;
            s32 wrap_s = block->w.f10;
            s32 wrap_t = block->w.f14;

            if (tex != 0) {
                Tex_005A0818 *e = &tex[t];
                s32 base = D_001FC450[8] >> 8;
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

                block->q.d0 = ((unsigned long)mxl << 2) | ((unsigned long)1 << 5) | ((unsigned long)min_filter << 6) |
                            ((unsigned long)lod_k << 32);
                block->q.d10 = ((unsigned long)wrap_s << 0) | ((unsigned long)wrap_t << 2) | ((unsigned long)t << 24);
                block->q.d20 = ((unsigned long)tbw1 << 14) | ((unsigned long)tbp2 << 20) | ((unsigned long)1 << 34) |
                             ((unsigned long)tbp3 << 40) | ((unsigned long)1 << 54);
                block->q.d30 = ((unsigned long)tbw << 14) | ((unsigned long)0x13 << 20) | ((unsigned long)tw << 26) |
                             ((unsigned long)th << 30) | ((unsigned long)1 << 34) | ((unsigned long)cbp << 37) |
                             ((unsigned long)4 << 61);
            } else {
                unsigned long v0 = D_L39_00268A40[t * 3];
                unsigned long v1 = D_L39_00268A40[t * 3 + 1];
                unsigned long v2 = D_L39_00268A40[t * 3 + 2];
                block->q.d0 = (v1 & 0x1C) | ((unsigned long)1 << 5) | ((unsigned long)min_filter << 6) | ((unsigned long)lod_k << 32);
                block->q.d10 = ((unsigned long)wrap_s << 0) | ((unsigned long)wrap_t << 2) | ((unsigned long)t << 24);
                block->q.d20 = v2;
                block->q.d30 = v0;
            }
            block++;
        }
    }
}
/* localdecomp:end func_L39_005A0818 */

/* localdecomp:start func_L39_005A0DB0 */
#include "vu0.h"
typedef struct { s32 pixels; s16 width, height, storage, base, first, second; } Tex_005A0DB0;
typedef struct {
    u8 pad0[0x10];
    u8 *packets;
    u8 pad14[8];
    u16 offset;
    u8 pad1E[0xA];
    u8 count;
    u8 pad29[0x17];
} Rec_005A0DB0;

extern Rec_005A0DB0 *D_L39_0024C9A0;
extern s32 D_L39_0024C9A4;
extern f32 D_L39_0024C9AC;
extern f32 D_L39_0024C9B0[3];
extern s32 D_L39_00268BD8 __attribute__((section(".data")));
extern s32 D_L39_001FC450[];
extern void func_003CEDF8(void);

/* from rac2-decomp's func_00292B88 (its storage arm, inlined here) */
/* Loads a table of records that trails the header: stores the count, a scale with its 6x, 4x and
   2x multiples and one more word, turns each record's offset into a pointer, then builds the GS
   texture registers of every 0x50-byte packet the records own. */
void func_L39_005A0DB0(u8 *header, Tex_005A0DB0 *textures) {
    Rec_005A0DB0 *records;
    s32 i, j, m;
    f32 scale;

    D_L39_0024C9A4 = *(s32 *)(header + 4);
    scale = *(f32 *)(header + 8);
    D_L39_0024C9AC = scale;
    D_L39_00268BD8 = *(s32 *)(header + 0xC);
    D_L39_0024C9B0[0] = scale * 6.0f;
    D_L39_0024C9B0[1] = scale * 4.0f;
    D_L39_0024C9B0[2] = scale + scale;
    func_003CEDF8();
    records = (Rec_005A0DB0 *)(header + *(s32 *)header);
    D_L39_0024C9A0 = records;
    for (m = 0; m < D_L39_0024C9A4; m++) {
        records[m].packets = (u8 *)records + (s32)records[m].packets;
    }
    for (i = 0; i < D_L39_0024C9A4; i++) {
        for (j = 0; j < D_L39_0024C9A0[i].count; j++) {
            long *packet = (long *)(D_L39_0024C9A0[i].packets + D_L39_0024C9A0[i].offset + j * 0x50);
            s32 vram_block = D_L39_001FC450[8] >> 8;
            s32 tex_index = ((s32 *)packet)[0];
            s32 lod_k = ((s32 *)packet)[4];
            s32 min_filter = ((s32 *)packet)[5];
            Tex_005A0DB0 *texture_entry = &textures[tex_index];
            s32 buffer_width = texture_entry->width >> 6;
            s32 mip_buffer_width = texture_entry->width >> 7;
            s32 log_width, log_height, clut_block, mip2_block, mip3_block, mip_count, wrap_s, wrap_t;
            long format, tex, tex_address, flags, control, other, other_address;
            if (buffer_width <= 0) buffer_width = 1;
            if (mip_buffer_width <= 0) mip_buffer_width = 1;
            log_width = 30 - plzcw_asm(texture_entry->width);
            log_height = 30 - plzcw_asm(texture_entry->height);
            clut_block = texture_entry->base + vram_block;
            mip2_block = texture_entry->first + vram_block;
            mip3_block = texture_entry->second + vram_block;
            mip_count = texture_entry->storage;
            format = ((long)log_width << 26) | 0x01300000;
            tex = (((long)buffer_width << 14) | format) | ((long)log_height << 30);
            tex_address = 0x400000000L | ((long)clut_block << 37);
            tex |= tex_address;
            tex |= 0x8000000000000000UL;
            *packet = tex;
            wrap_s = ((s32 *)packet)[8];
            wrap_t = ((s32 *)packet)[9];
            flags = ((long)min_filter << 6) | 0x20;
            control = ((long)(mip_count - 1) << 2) | flags;
            control |= (long)lod_k << 32;
            packet += 2;
            *packet = control;
            packet += 2;
            *packet = wrap_s | ((long)wrap_t << 2) | ((long)tex_index << 24);
            packet += 2;
            other = ((long)mip_buffer_width << 14) | ((long)mip2_block << 20);
            other_address = ((long)mip3_block << 40) | 0x400000000L;
            other |= other_address;
            other |= 0x40000000000000L;
            *packet = other;
            packet[2] = 0;
        }
    }
}
/* localdecomp:end func_L39_005A0DB0 */
