#include "common.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001e001c.h"
#include "names/variants/levels/shared/moby/moby_find_by_uid.h"
#include "structs/moby.h"
#include "structs/ui_types.h"


typedef struct {
    s32 offset;
    s32 data;
    u16 size;
    s16 kind;
    s16 arg1;
    s16 arg0;
} GuiLayoutEntry;
typedef struct {
    s32 count;
    GuiLayoutEntry entries[1];
} GuiLayoutTable;


/* declared by functions of L01_004A32E0.c, which this file was cut from */
extern void checkpoint_moby_patches_apply(void);

/* localdecomp:start func_L01_004A3A90 */
/* Ported from rac4-decomp/src/overlays/shared/L00_00665120.c. */
extern struct Moby *moby_array;
extern struct Moby *moby_array_end;
__asm__(".extern D_L01_001E001C, 16");
__asm__(".extern D_L01_001E0020, 16");
/*
 * Returns the moby whose halfword (probably its unique id) equals `uid`, or 0. The first argument
 * is not used.
 */
u8 *moby_find_by_uid(s32 unused, s32 uid) {
    struct Moby *moby;
    for (moby = moby_array; moby != moby_array_end; moby++) {
        if (*(s16 *)&moby->uid == uid) {
            return (u8 *)moby;
        }
    }
    return 0;
}
/* localdecomp:end func_L01_004A3A90 */

/* localdecomp:start func_L01_004A3AD0 */


extern u8 *moby_find_by_uid(s32 a, s32 b);
extern void copy_memory_aligned(void *dst, void *src, s32 size);

/* Applies a table of saved patches: each entry finds a moby by id and copies `size` bytes into
   it, or into its pvars when the entry's kind is not 1. Entries whose moby is gone are skipped. */
void moby_patches_apply(GuiLayoutTable *table) {
    s32 i;
    for (i = 0; i < table->count; i++) {
        GuiLayoutEntry *entry = &table->entries[i];
        struct Moby *moby = (struct Moby *)moby_find_by_uid(entry->arg0, entry->arg1);
        if (moby != 0) {
            u8 *target;
            if (entry->kind == 1) {
                target = (u8 *)entry->offset + (s32)moby;
            } else {
                target = (u8 *)entry->offset + (s32)(moby)->pvar;
            }
            copy_memory_aligned(target, &entry->data, entry->size);
        }
    }
}
/* localdecomp:end func_L01_004A3AD0 */

/* localdecomp:start func_L01_004A3B88 */
extern u8 checkpoint_saved_moby_patches[];
extern void moby_patches_apply_004A3B88(void *a0);

/* Applies the moby patch table of the saved checkpoint (`checkpoint_saved_moby_patches`). */
void checkpoint_moby_patches_apply(void) {
    moby_patches_apply_004A3B88(checkpoint_saved_moby_patches);
}
/* localdecomp:end func_L01_004A3B88 */
