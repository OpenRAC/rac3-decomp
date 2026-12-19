#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void func_00178228(PeerState *ctx, u32 id);
/* --- end of declarations from other files --- */

typedef struct {
    u8 type;
    u8 flags;
    u16 size;
    u16 source;
    u16 sequence;
} PeerHeader_178228;

extern u32 func_00175FA0(u32 *state);
extern s32 func_00176F48(PeerState *, u32, const void *, const void *, u32);

/* localdecomp:start func_00178228 */
void func_00178228(PeerState *ctx, u32 id) {
    PeerHeader_178228 header;
    u16 current;

    current = ctx->current;
    header.type = 0x81;
    header.size = 2;
    header.sequence = func_00175FA0((u32 *)ctx);
    header.flags = 0;
    header.source = ctx->localId;
    func_00176F48(ctx, id, &header, &current, 2);
}
/* localdecomp:end func_00178228 */
/* localdecomp:start func_00178298 */
typedef struct {
    void *(*create)(void);
    void (*f4)(void *);
    void (*f8)(void *);
    s32 (*fC)(void *, void *, s32);
    s32 (*f10)(void *, void *, s32, s32);
} StreamOps_178298;

typedef struct {
    s32 type;
    s32 mode;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1C;
    void (*f20)(void *);
    void (*f24)(void *);
    s32 (*f28)(void *, void *, s32);
    s32 (*f2C)(void *, void *, s32, s32);
    u8 pad30[8];
    void *base;
    void *context;
} Stream_178298;

extern s32 func_00152150(void *out, unsigned long size);
extern u32 func_00178D78(void);
extern void func_00178538();
extern void func_00178D90(void);
extern void func_00178D98(void);
extern s32 func_00178DA0(void);
extern s32 func_00178DA8(void);
extern StreamOps_178298 *D_001A1B7C;
extern StreamOps_178298 *D_001A1B80;
extern StreamOps_178298 *D_001A1B84;

void *func_00178298(void *base, s32 type, s32 mode) {
    Stream_178298 *s;

    s = 0;
    func_00152150(&s, 0xA20);
    if (s == 0) {
        return 0;
    }
    s->type = type;
    s->mode = mode;
    s->base = base;
    if (s->mode == 1) {
        switch (s->type) {
        case 0x21:
        case 0x3F:
            s->context = (void *)func_00178D78();
            s->f20 = (void (*)(void *))func_00178D98;
            s->f24 = (void (*)(void *))func_00178D90;
            s->f8 = 0;
            s->fC = 0;
            s->f10 = 0;
            s->f14 = 0;
            s->f18 = 0;
            s->f1C = 0;
            s->f28 = (s32 (*)(void *, void *, s32))func_00178DA0;
            s->f2C = (s32 (*)(void *, void *, s32, s32))func_00178DA8;
            break;
        case 0x22:
            s->f8 = 0x140;
            s->fC = 0x21;
            s->f10 = 0x140;
            s->f14 = 0x140;
            s->f18 = 0x140;
            s->f1C = 0x140;
            if (D_001A1B7C != 0) {
                s->context = D_001A1B7C->create();
                s->f20 = D_001A1B7C->f4;
                s->f24 = D_001A1B7C->f8;
                s->f28 = D_001A1B7C->fC;
                s->f2C = D_001A1B7C->f10;
            }
            break;
        case 0x23:
            s->f8 = 0x168;
            s->fC = 7;
            s->f10 = 0x168;
            s->f14 = 0x168;
            s->f18 = 0x168;
            s->f1C = 0x168;
            if (D_001A1B84 != 0) {
                s->context = D_001A1B84->create();
                s->f20 = D_001A1B84->f4;
                s->f24 = D_001A1B84->f8;
                s->f28 = D_001A1B84->fC;
                s->f2C = D_001A1B84->f10;
            }
            break;
        case 0x24:
            s->f8 = 0x140;
            s->fC = 8;
            s->f10 = 0x140;
            s->f14 = 0x140;
            s->f18 = 0x140;
            s->f1C = 0x140;
            if (D_001A1B80 != 0) {
                s->context = D_001A1B80->create();
                s->f20 = D_001A1B80->f4;
                s->f24 = D_001A1B80->f8;
                s->f28 = D_001A1B80->fC;
                s->f2C = D_001A1B80->f10;
            }
            break;
        }
    } else if (s->mode == 2) {
        switch (s->type) {
        case 0x21:
        case 0x3F:
            s->context = (void *)func_00178D78();
            s->f20 = (void (*)(void *))func_00178D98;
            s->f24 = (void (*)(void *))func_00178D90;
            s->f8 = 0;
            s->fC = 0;
            s->f10 = 0;
            s->f14 = 0;
            s->f18 = 0;
            s->f1C = 0;
            s->f28 = (s32 (*)(void *, void *, s32))func_00178DA0;
            s->f2C = (s32 (*)(void *, void *, s32, s32))func_00178DA8;
            break;
        case 0x22:
            s->f8 = 0x140;
            s->fC = 0x21;
            s->f10 = 0x140;
            s->f14 = 0x140;
            s->f18 = 0x140;
            s->f1C = 0x140;
            if (D_001A1B7C != 0) {
                s->context = D_001A1B7C->create();
                s->f20 = D_001A1B7C->f4;
                s->f24 = D_001A1B7C->f8;
                s->f28 = D_001A1B7C->fC;
                s->f2C = D_001A1B7C->f10;
            }
            break;
        case 0x23:
            s->f8 = 0x168;
            s->fC = 7;
            s->f10 = 0x168;
            s->f14 = 0x168;
            s->f18 = 0x168;
            s->f1C = 0x168;
            if (D_001A1B84 != 0) {
                s->context = D_001A1B84->create();
                s->f20 = D_001A1B84->f4;
                s->f24 = D_001A1B84->f8;
                s->f28 = D_001A1B84->fC;
                s->f2C = D_001A1B84->f10;
            }
            break;
        case 0x24:
            s->f8 = 0x140;
            s->fC = 8;
            s->f10 = 0x140;
            s->f14 = 0x140;
            s->f18 = 0x140;
            s->f1C = 0x140;
            if (D_001A1B80 != 0) {
                s->context = D_001A1B80->create();
                s->f20 = D_001A1B80->f4;
                s->f24 = D_001A1B80->f8;
                s->f28 = D_001A1B80->fC;
                s->f2C = D_001A1B80->f10;
            }
            break;
        }
    } else {
        func_00178538(s);
        s = 0;
    }
    if (s != 0 && s->context == 0) {
        func_00178538(s);
        s = 0;
    }
    return s;
}
/* localdecomp:end func_00178298 */
