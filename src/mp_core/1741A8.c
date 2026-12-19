#include "structs/mp_dme.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

typedef struct {
    s32 offset;
    s32 size;
    s32 count;
    s32 group;
    u8 name[16];
} Field_1741A8;

typedef struct {
    s32 size;
    s32 count;
    u8 name[32];
    Field_1741A8 *fields[64];
    s32 offsets[64];
} Group_1741A8;

typedef struct {
    SessionApi base;
    void *ids[64];
    Field_1741A8 fields[0x400];
    Group_1741A8 groups[16];
} Session_1741A8;

typedef struct {
    u8 bytes[16];
} Name_1741A8;

extern Session_1741A8 *D_001A1B70;
extern s32 D_001A30B8;
extern s32 D_001E7CB0[];
extern char *func_00120D28(char *, const char *, u32);

/* localdecomp:start func_001741A8 */
/* Registers field `count` x `size` at `offset` (group, optional 16-byte name); its index goes to *out. */
s32 func_001741A8(s32 *out, s32 offset, s32 size, s32 group, s32 count, Name_1741A8 *name) {
    u32 total = 0;
    s32 i;
    s32 n;
    s32 used;
    Field_1741A8 *field;

    if (out == 0) {
        return 0x17;
    }
    if (size <= 0) {
        return 0x17;
    }
    if (count <= 0) {
        return 0x17;
    }
    n = D_001A30B8;
    if (n >= 0x40) {
        return 8;
    }
    used = D_001A1B70->base.fieldd0;
    if ((u32)used >= 0x400) {
        return 8;
    }
    for (i = 0; i < n; i++) {
        total += D_001A1B70->fields[used - n + i].size * D_001A1B70->fields[used - n + i].count;
    }
    total += size * count;
    if (total >= 0x1DB) {
        return 0x1F;
    }
    field = &D_001A1B70->fields[D_001A1B70->base.fieldd0];
    if (field == 0) {
        return 10;
    }
    field->offset = offset;
    field->size = size;
    field->group = group;
    field->count = count;
    if (name != 0) {
        *(Name_1741A8 *)field->name = *name;
    }
    D_001E7CB0[D_001A30B8] = D_001A1B70->base.fieldd0;
    *out = D_001A30B8;
    D_001A30B8++;
    D_001A1B70->base.fieldd0++;
    return 0;
}
/* localdecomp:end func_001741A8 */
/* localdecomp:start func_001742E0 */
void func_001742E0(Group_1741A8 *dest, Group_1741A8 *source, s32 base) {
    s32 i;
    Field_1741A8 *field;

    if (dest == 0) {
        return;
    }
    if (source == 0) {
        return;
    }
    for (i = 0; i < source->count; i++) {
        field = source->fields[i];
        if (field->group >= 0x10) {
            if (dest->count >= 0x40) {
                return;
            }
            func_001742E0(dest, &D_001A1B70->groups[field->group - 0x10], base + field->offset);
        } else {
            dest->offsets[dest->count] = base + field->offset;
            dest->fields[dest->count] = field;
            dest->count++;
        }
    }
}
/* localdecomp:end func_001742E0 */
/* localdecomp:start func_00174408 */
s32 func_00174408(s32 *out, u8 *name, s32 count) {
    s32 i = 0;
    Group_1741A8 *group;
    Field_1741A8 *field;

    if (out == 0) {
        return 0x17;
    }
    if (name == 0) {
        return 0x17;
    }
    if (count <= 0) {
        return 0x17;
    }
    if ((u32)D_001A1B70->base.fieldcc >= 0x10) {
        return 8;
    }
    group = &D_001A1B70->groups[D_001A1B70->base.fieldcc];
    if (group == 0) {
        return 10;
    }
    group->size = count;
    group->count = 0;
    func_00120D28((char *)group->name, (char *)name, 0x20);
    for (i = 0; i < D_001A30B8; i++) {
        if (group->count >= 0x40) {
            return 8;
        }
        field = &D_001A1B70->fields[D_001E7CB0[i]];
        if (field == 0) {
            continue;
        }
        if (field->group >= 0x10) {
            func_001742E0(group, &D_001A1B70->groups[field->group - 0x10], field->offset);
        } else {
            group->offsets[group->count] = field->offset;
            group->fields[group->count] = field;
            group->count++;
        }
    }
    *out = D_001A1B70->base.fieldcc;
    D_001A1B70->base.fieldcc++;
    return 0;
}
/* localdecomp:end func_00174408 */
/* localdecomp:start func_001745C0 */
s32 func_001745C0(s32 *out, void *value) {
    Session_1741A8 *session;
    s32 index;

    if (out == 0) {
        return 0x17;
    }
    session = D_001A1B70;
    index = session->base.fieldd4;
    *out = index;
    session->ids[index] = value;
    D_001A1B70->base.fieldd4++;
    return 0;
}
/* localdecomp:end func_001745C0 */
