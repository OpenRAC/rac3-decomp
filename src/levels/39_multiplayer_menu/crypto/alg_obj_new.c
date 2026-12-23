#include "common.h"
#include "names/levels/level_39.h"

/* declared by functions of L39_00508470.c, which this file was cut from */
extern s32 pool_alloc(void *, s32 **, s32);
extern void mem_set_checked(void *, s32, s32);

/* localdecomp:start func_L39_00508758 */
typedef struct {
    u8 b[8];
} AlgObjectValue;

typedef struct {
    s32 pad0[3];
    void *unkC;
    u8 *unk10;
    AlgObjectValue unk14;
    s32 unk1C;
    s32 unk20;
} AlgObjectRecord;

typedef struct {
    void *vtbl;
    s32 pad4[3];
    AlgObjectRecord *obj;
    s32 unk14;
} AlgObjectHeader;

extern void *lib_malloc(s32);
extern void mem_clear_12(void *);
extern void lib_free(void *);
extern u8 alg_software_object_type[];

/* alg_obj_new: Creates a table object: allocates a 0x24-byte control record and a buffer of count words plus 0x20 bytes (8-byte aligned inside), links them, optionally copies an 8-byte value into the record, allocates the table from the pool and fills it with 0xFF. Returns 0, or 0x206 on out-of-memory.
 * Parameters: arg0 receives the table, count the word count, arg2 and arg3 stored in the record, arg4 an optional 8-byte value. */
s32 alg_obj_new(void **out_table, s32 count, s32 arg_a, s32 arg_b, AlgObjectValue *value) {
    s32 table_bytes;
    AlgObjectRecord *rec;
    AlgObjectHeader *header;
    u8 *p;

    rec = lib_malloc(0x24);
    if (rec == 0) {
        return 0x206;
    }
    mem_set_checked(rec, 0, 0x24);
    mem_clear_12(rec);
    table_bytes = count * 4;
    p = lib_malloc(table_bytes + 0x20);
    if (p == 0) {
        lib_free(rec);
        return 0x206;
    }
    mem_set_checked(p, 0, table_bytes + 0x20);
    header = (AlgObjectHeader *)p;
    p += 0x18;
    header->vtbl = alg_software_object_type;
    header->obj = rec;
    header->unk14 = 0;
    rec->unk20 = arg_b;
    rec->unk1C = arg_a;
    p = p - ((u32)p & 7) + 8;
    rec->unk10 = p;
    if (value != 0) {
        rec->unk14 = *value;
    }
    if (pool_alloc(rec, (s32 **)out_table, table_bytes) != 0) {
        lib_free(header->obj);
        lib_free(header);
        return 0x206;
    }
    mem_set_checked(*out_table, 0xFF, table_bytes);
    rec->unkC = *out_table;
    ((void **)((u8 *)*out_table + table_bytes))[-2] = header;
    ((void **)((u8 *)*out_table + table_bytes))[-1] = 0;
    return 0;
}
/* localdecomp:end func_L39_00508758 */
