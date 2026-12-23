#include "common.h"

typedef int u128_4B75B0 __attribute__((mode(TI)));
typedef struct { u8 a; u8 pad[3]; u16 id; u8 pad2[58]; u128_4B75B0 v0; u128_4B75B0 v1; } Ent_004B75B0;

/* localdecomp:start func_L04_004BB1A0 */
extern u8 *func_L04_004BAD40(void);
extern void func_003A5598(u8 *p, s32 i, s32 v);
extern Ent_004B75B0 D_L04_00239370[];

/* Creates a line-sound record and sets fields from n / 2 (field id, value pointer) pairs.
   Returns a handle (slot in the high half, id in the low half), or -1 if n is odd or no record
   is free. */
u32 func_L04_004BB1A0(s32 count, s32 *pairs) {
    u8 *record;
    s32 i;
    u32 handle;

    if (count & 1) {
        handle = -1;
    } else {
        record = func_L04_004BAD40();
        if (record != 0 && count > 0) {
            i = 0;
            do {
                i += 2;
                func_003A5598(record, pairs[0], pairs[1]);
                pairs += 2;
            } while (i < count);
        }
        handle = -1;
        if (record != 0) {
            handle = *(u16 *)(record + 4) | ((u32)(record - (u8 *)D_L04_00239370) / 96 << 16);
        }
    }
    return handle;
}
/* localdecomp:end func_L04_004BB1A0 */

/* localdecomp:start func_L04_004BB268 */
extern u32 func_L04_004BB1A0(s32, s32 *);

/* Creates a line-sound record with no fields set; callers read the new handle from the return
   register. */
void func_L04_004BB268(void) {
    func_L04_004BB1A0(0, 0);
}
/* localdecomp:end func_L04_004BB268 */

/* localdecomp:start func_L04_004BB288 */
extern Ent_004B75B0 D_L04_00239370[];
/* Sets the radius of the line sound with this handle. Returns 0 if the handle is stale. */
s32 func_L04_004BB288(u32 handle, f32 radius) {
    u32 slot = handle >> 16;
    Ent_004B75B0 *found = 0;
    if (slot < 12) {
        Ent_004B75B0 *record = &D_L04_00239370[slot];
        if (record->a != 0 && record->id == (handle & 0xFFFF)) found = record;
    }
    if (found) {
        *(f32 *)((u8 *)found + 8) = radius;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L04_004BB288 */

/* localdecomp:start func_L04_004BB2E0 */
extern Ent_004B75B0 D_L04_00239370[];
/* Sets the two endpoints of the line sound with this handle. Returns 0 if the handle is stale. */
s32 func_L04_004BB2E0(u32 handle, u128_4B75B0 *start, u128_4B75B0 *end) {
    u32 slot = handle >> 16;
    Ent_004B75B0 *found = 0;
    if (slot < 12) {
        Ent_004B75B0 *record = &D_L04_00239370[slot];
        if (record->a != 0 && record->id == (handle & 0xFFFF)) found = record;
    }
    if (found) {
        found->v0 = *start;
        found->v1 = *end;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L04_004BB2E0 */

/* localdecomp:start func_L04_004BB348 */
extern Ent_004B75B0 D_L04_00239370[];
/* Sets the three words at +0x10, +0x14 and +0x18 of the line sound with this handle (the second
   is the owning moby). Returns 0 if the handle is stale. */
s32 func_L04_004BB348(u32 handle, s32 value_10, s32 owner, s32 value_18) {
    u8 *found = 0;
    u32 slot = handle >> 16;
    if (slot < 12) {
        u8 *record = ((u8 *)&D_L04_00239370) + slot * 96;
        if (record[0] != 0 && *(u16 *)(record + 4) == (handle & 0xFFFF)) {
            found = record;
        }
    }
    if (found != 0) {
        *(s32 *)(found + 16) = value_10;
        *(s32 *)(found + 20) = owner;
        *(s32 *)(found + 24) = value_18;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L04_004BB348 */

/* localdecomp:start func_L04_004BB3A8 */
extern Ent_004B75B0 D_L04_00239370[];
typedef struct { u8 b0; s8 s[3]; u16 h4; u8 p6[0xE]; s32 f14; u8 p18[0x48]; } S_4B7678;
extern u8 D_001A30B0[];
extern void func_003A4F28(s32);

/* Frees the line sound with this handle and stops those of its three sound slots that still
   belong to its owner. Returns 0 if the handle is stale. */
s32 func_L04_004BB3A8(u32 handle) {
    u32 slot = handle >> 16;
    S_4B7678 *found = 0;
    s32 sound_index;
    u8 *sound_slot;

    if (slot < 12) {
        S_4B7678 *record = &((S_4B7678 *)&D_L04_00239370)[slot];
        if (record->b0 != 0) {
            if (record->h4 == (handle & 0xFFFF)) {
                found = record;
            }
        }
    }
    if (found == 0) {
        return 0;
    }
    found->b0 = 0;
    sound_index = found->s[0];
    if (sound_index != -1) {
        sound_slot = D_001A30B0 + sound_index * 128;
        if (*(s32 *)(sound_slot + 0xDC) == found->f14 && sound_slot[0xD0] != 0) {
            func_003A4F28(sound_index);
        }
    }
    found->s[0] = -1;
    sound_index = found->s[1];
    if (sound_index != -1) {
        sound_slot = D_001A30B0 + sound_index * 128;
        if (*(s32 *)(sound_slot + 0xDC) == found->f14 && sound_slot[0xD0] != 0) {
            func_003A4F28(sound_index);
        }
    }
    found->s[1] = -1;
    sound_index = found->s[2];
    if (sound_index != -1) {
        sound_slot = D_001A30B0 + sound_index * 128;
        if (*(s32 *)(sound_slot + 0xDC) == found->f14 && sound_slot[0xD0] != 0) {
            func_003A4F28(sound_index);
        }
    }
    found->s[2] = -1;
    return 1;
}
/* localdecomp:end func_L04_004BB3A8 */
