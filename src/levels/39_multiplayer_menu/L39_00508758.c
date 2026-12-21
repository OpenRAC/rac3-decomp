#include "common.h"

/* declared by functions of L39_00508470.c, which this file was cut from */
extern s32 func_L39_004F6060(void *, s32 **, s32);
extern void func_L39_004F74E8(void *, s32, s32);

/* localdecomp:start func_L39_00508758 */
typedef struct {
    u8 b[8];
} S8_00508758;

typedef struct {
    s32 pad0[3];
    void *unkC;
    u8 *unk10;
    S8_00508758 unk14;
    s32 unk1C;
    s32 unk20;
} Obj_00508758;

typedef struct {
    void *vtbl;
    s32 pad4[3];
    Obj_00508758 *obj;
    s32 unk14;
} Buf_00508758;

extern void *func_L39_004F7590(s32);
extern void func_L39_004F5F80(void *);
extern void func_L39_004F7620(void *);
extern u8 D_L39_0046F010[];

/* alg_obj_new: Creates a table object: allocates a 0x24-byte control record and a buffer of count words plus 0x20 bytes (8-byte aligned inside), links them, optionally copies an 8-byte value into the record, allocates the table from the pool and fills it with 0xFF. Returns 0, or 0x206 on out-of-memory.
 * Parameters: arg0 receives the table, count the word count, arg2 and arg3 stored in the record, arg4 an optional 8-byte value. */
s32 func_L39_00508758(void **out_table, s32 count, s32 arg_a, s32 arg_b, S8_00508758 *value) {
    s32 table_bytes;
    Obj_00508758 *rec;
    Buf_00508758 *header;
    u8 *p;

    rec = func_L39_004F7590(0x24);
    if (rec == 0) {
        return 0x206;
    }
    func_L39_004F74E8(rec, 0, 0x24);
    func_L39_004F5F80(rec);
    table_bytes = count * 4;
    p = func_L39_004F7590(table_bytes + 0x20);
    if (p == 0) {
        func_L39_004F7620(rec);
        return 0x206;
    }
    func_L39_004F74E8(p, 0, table_bytes + 0x20);
    header = (Buf_00508758 *)p;
    p += 0x18;
    header->vtbl = D_L39_0046F010;
    header->obj = rec;
    header->unk14 = 0;
    rec->unk20 = arg_b;
    rec->unk1C = arg_a;
    p = p - ((u32)p & 7) + 8;
    rec->unk10 = p;
    if (value != 0) {
        rec->unk14 = *value;
    }
    if (func_L39_004F6060(rec, (s32 **)out_table, table_bytes) != 0) {
        func_L39_004F7620(header->obj);
        func_L39_004F7620(header);
        return 0x206;
    }
    func_L39_004F74E8(*out_table, 0xFF, table_bytes);
    rec->unkC = *out_table;
    ((void **)((u8 *)*out_table + table_bytes))[-2] = header;
    ((void **)((u8 *)*out_table + table_bytes))[-1] = 0;
    return 0;
}
/* localdecomp:end func_L39_00508758 */
