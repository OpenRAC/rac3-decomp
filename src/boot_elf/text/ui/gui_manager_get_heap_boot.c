#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/ui/gui_manager_get_heap_boot.h"
#include "structs/boot_elf_records.h"
#include "structs/gui.h"
#include "structs/ui_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 gui_screen_state();
extern s32 gui_screen_init(s32 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
extern s32 gui_manager_add_page();
extern s32 gui_manager_init_pool();
extern s32 gui_manager_select_page();
extern s32 gui_sweep_step();
extern void gui_screen_stop(void *p);
extern s32 gui_manager_current_page();
extern s32 gui_manager_pool();
extern void gui_screen_stop(void *);
extern s32 gui_screen_init(s32 *, s32, s32, s32, s32, s32);
extern s32 gui_object_release();
extern void gui_object_add_ref();
extern s32 gui_sweep_all();
extern void gui_screen_run_stop();
extern void gui_screen_run_start();
extern void gui_screen_set_state();
extern void gui_screen_run_update();
extern void gui_screen_run_pre_draw();
extern void gui_screen_run_post_draw();
/* --- end of declarations from other files --- */

extern struct GuiSweepSweeper *gui_sweep_init();

/* declarations of 3E6A58.c's earlier functions */
extern s32 gui_pool_get(s32 idx);

typedef struct {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ s32 unk_04;
} GuiManagerGetHeapBootManager;


LINKER_REMNANT("asm/boot_elf/remnants", func_003E7068);

/* localdecomp:start func_003E7078 */
 
/* Returns GUI heap number index from the manager's data. */
s32 gui_manager_pool(GuiManagerGetHeapBootManager *manager, s32 index) {
    return (((GuiManagerPoolGuiManagerData *)manager->unk_04))->arr[index];
}
/* localdecomp:end func_003E7078 */

/* localdecomp:start func_003E7090 */
/* Stores value in entry number index (under 8) of the table at the start of the manager's data
   if that entry is empty. Returns 1 if stored. */
s32 gui_manager_add_page(GuiManagerGetHeapBootManager *manager, u32 index, s32 value) {
    if (index < 8) {
        s32 *entry = ((s32 *)manager->unk_04) + index;
        if (*entry == 0) {
            *entry = value;
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_003E7090 */

/* localdecomp:start func_003E70C8 */
extern s32 gui_pool_get(s32);

typedef struct {
    /* 0x00 */ u8 pad_00[0x18];
    /* 0x18 */ s32 unk_18;
} GuiManagerGetHeapBootOffset;

/* Gives the manager heap number index over the given buffer, if the slot is empty, block_count
   (probably a count of blocks) is under 400 and size (probably in bytes) is below 0x32000.
   Returns 1 if it did. */
s32 gui_manager_init_pool(GuiManagerGetHeapBootManager *manager, s32 index, s32 size, s32 buffer, s32 block_count) {
    s32 offset;

    if ((buffer != 0) && (block_count < 0x190)) {
        if (size <= 0x31FFF) {
            offset = index * 4;
            if ((((GuiManagerGetHeapBootOffset *)((manager->unk_04) + offset))->unk_18) == 0) {
                (((GuiManagerGetHeapBootOffset *)((manager->unk_04) + offset))->unk_18) = gui_pool_get(index);
                block_pool_init(gui_pool_get(index), block_count, buffer, size);
                return 1;
            }
            goto block_5;
        }
        /* Duplicate return node #6. Try simplifying control flow for better match */
        return 0;
    }
block_5:
    return 0;
}
/* localdecomp:end func_003E70C8 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003E7198);

/* localdecomp:start func_003E71A0 */
typedef struct 
{
  u8 pad[0x14];
  int index;
} SubStruct;
typedef struct 
{
  u8 pad;
  SubStruct *sub;
} MainStruct;
/* Returns the manager's current context, or 0 if the manager has no data. */
s32 gui_manager_current_page(MainStruct *manager)
{
  SubStruct *data = manager->sub;
  int *entry;
  if (data != 0)
  {
    int *contexts = (int *) data;
    int current = data->index;
    entry = &contexts[current];
    return *entry;
  }
  return 0;
}
/* localdecomp:end func_003E71A0 */

/* localdecomp:start func_003E71C8 */
extern s32 word_slot_is_set(s32 *);

typedef struct {
    /* 0x00 */ u8 pad_00[0x14];
    /* 0x14 */ s32 unk_14;
} GuiManagerGetHeapBootData;

/* Makes context number index (under 8) current if that entry is filled. Returns 1 if it did, 0
   otherwise or when `word_slot_is_set` reports the manager's first word non-zero. */
s32 gui_manager_select_page(s32 *manager, s32 index) {
    u8 *data;
    if (word_slot_is_set(manager) != 0) {
        return 0;
    }
    data = (u8 *)manager[1];
    if (data != 0 && (u32)index < 8 && *(s32 *)(data + (index << 2)) != 0) {
        ((GuiManagerGetHeapBootData *)data)->unk_14 = index;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003E71C8 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003E7230);

/* localdecomp:start func_003E7238 */
/* Initializes a range sweeper: the first and last index, an argument and a callback, with the
   current position zeroed. */
struct GuiSweepSweeper *gui_sweep_init(struct GuiSweepSweeper *sweeper, s32 first, s32 last, s32 arg, s32 callback_fn) {
    sweeper->unk_08 = first;
    sweeper->last = last;
    sweeper->callback_fn = callback_fn;
    sweeper->context = arg;
    sweeper->unk_00 = 0;
    return sweeper;
}
/* localdecomp:end func_003E7238 */

/* localdecomp:start func_003E7258 */
/* Calls the sweeper's callback for every index from its first to its last. Returns 1 if any call
   returned non-zero. */
s32 gui_sweep_all(GuiManagerPoolView *sweeper) {
    u32 i;
    s32 any = 0;
    for (i = sweeper->unk_08; i <= sweeper->unk_04; i++) {
        any |= sweeper->unk_10(sweeper->unk_0C, i) != 0;
    }
    return any;
}
/* localdecomp:end func_003E7258 */

/* localdecomp:start func_003E72D0 */
/* Calls the sweeper's callback for the next n indices (the second argument), wrapping at the end
   of the range, so the work is spread over frames. Returns 1 if any call returned non-zero. */
s32 gui_sweep_step(GuiSweep *sweeper, s32 n) {
    s32 any = 0;
    u32 next, wrapped;
    while (n > 0) {
        n--;
        any |= (sweeper->fn(sweeper->c, sweeper->i) != 0);
        next = sweeper->i + 1;
        sweeper->i = next;
        wrapped = sweeper->max < next ? sweeper->wrap : next;
        sweeper->i = wrapped;
    }
    return any;
}
/* localdecomp:end func_003E72D0 */

/* localdecomp:start func_003E7358 */
extern void gui_screen_reset_state(void *);

typedef struct {
    /* 0x00 */ s32 state;
} GuiManagerGetHeapBootScreen;

/* Initializes a screen record with its five callbacks (enter, leave, update, first draw, second
   draw) and state 0. Returns the record. */
s32 gui_screen_init(s32 *screen, s32 enter, s32 leave, s32 update, s32 draw, s32 draw_after) {
    screen[1] = enter;
    screen[2] = leave;
    screen[3] = update;
    screen[4] = draw;
    screen[5] = draw_after;
    gui_screen_reset_state(screen);
    return (s32)screen;
}
/* localdecomp:end func_003E7358 */

/* localdecomp:start func_003E7398 */
/* Sets the screen's state to 0 (off). */
void gui_screen_reset_state(void *screen) {
    *(s32 *)screen = 0;
}
/* localdecomp:end func_003E7398 */

/* localdecomp:start func_003E73A0 */
/* Returns the screen's state. */
s32 gui_screen_state(GuiManagerGetHeapBootScreen *screen) {
    return screen->state;
}
/* localdecomp:end func_003E73A0 */

/* localdecomp:start func_003E73A8 */
/* Sets the screen's state. */
void gui_screen_set_state(void *screen, s32 state) {
    ((GuiManagerGetHeapBootScreen *)screen)->state = state;
}
/* localdecomp:end func_003E73A8 */

/* localdecomp:start func_003E73B0 */
extern void gui_screen_set_state(void *, s32);
 
/* Sets the screen's state to 0, which makes the context leave and drop it on its next update. */
void gui_screen_stop(void *screen) {
    gui_screen_set_state(screen, 0);
}
/* localdecomp:end func_003E73B0 */

/* localdecomp:start func_003E73D0 */
/* Calls the screen's enter callback if it has one. */
void gui_screen_run_start(void *screen) {
    void (*callback_fn)() = ((struct GuiScreen *) screen)->enter;
    if (callback_fn != 0) {
        callback_fn();
    }
}
/* localdecomp:end func_003E73D0 */

/* localdecomp:start func_003E73F8 */
/* Calls the screen's leave callback if it has one. */
void gui_screen_run_stop(void *screen) {
    void (*callback_fn)() = ((struct GuiScreen *) screen)->leave;
    if (callback_fn != 0) {
        callback_fn();
    }
}
/* localdecomp:end func_003E73F8 */

/* localdecomp:start func_003E7420 */
/* Calls the screen's update callback if it has one. */
void gui_screen_run_update(void *screen) {
    void (*callback_fn)() = ((struct GuiScreen *) screen)->update;
    if (callback_fn != 0) {
        callback_fn();
    }
}
/* localdecomp:end func_003E7420 */

/* localdecomp:start func_003E7448 */
/* Calls the screen's first draw callback if it has one. */
void gui_screen_run_pre_draw(void *screen) {
    void (*callback_fn)() = ((struct GuiScreen *) screen)->pre_draw;
    if (callback_fn != 0) {
        callback_fn();
    }
}
/* localdecomp:end func_003E7448 */

/* localdecomp:start func_003E7470 */
/* Calls the screen's second draw callback if it has one. */
void gui_screen_run_post_draw(void *screen) {
    void (*callback_fn)() = ((struct GuiScreen *) screen)->post_draw;
    if (callback_fn != 0) {
        callback_fn();
    }
}
/* localdecomp:end func_003E7470 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003E7498);


extern char gui_object_vtable[];

/* localdecomp:start func_003E74A0 */
/* Constructs the base of a reference-counted GUI object: no references and the base vtable.
   Returns the object. */
void **gui_object_construct(void **object) { object[0] = 0; object[2] = gui_object_vtable; return object; }
/* localdecomp:end func_003E74A0 */

/* localdecomp:start func_003E74B8 */
/* Base type test: true only for type id 0. */
s32 gui_object_is_kind(s32 object, s32 type_id) {
    return type_id == 0;
}
/* localdecomp:end func_003E74B8 */

/* localdecomp:start func_003E74C0 */
/* Takes a reference on the object. */
void gui_object_add_ref(s32 *ref_count) {
    *ref_count += 1;
}
/* localdecomp:end func_003E74C0 */

/* localdecomp:start func_003E74D0 */
// Define the context structure passing through $a0

/* Drops a reference, not going below 0, and returns the number left. */
// Signature must take the context pointer ($a0) and return an s32 ($v0)
/* Drops one use of an object and returns how many are left. */
s32 gui_object_release(CounterContext* object) {
    // 0: lw $v0, 0($a0)
    s32 count = object->counter;

    // 4: beqz $v0
    if (count != 0) {
        // 8: addiu $v0, $v0, -1
        // c: sw $v0, 0($a0)
        object->counter = count - 1;
    }

    // 14: lw $v0, 0($a0) (Scheduled cleanly into the jr $ra delay slot)
    return object->counter;
}
/* localdecomp:end func_003E74D0 */

/* localdecomp:start func_003E74E8 */
extern u8 gui_object_vtable_g;
extern s32 operator_delete();
/* Base destructor: restores the base vtable and frees the object if bit 0 of flags is set. */
void gui_object_destroy(struct BarWidgetDestroyRecord *object, s32 flags) {
    object->block_8 = &gui_object_vtable_g;
    if (flags & 1) operator_delete(object);
}
/* localdecomp:end func_003E74E8 */

/* localdecomp:start func_003E7518 */
extern void packet_set_gs_register(s32, unsigned long);
/* Writes 0x33001 to GS register 0x47 (the pixel test settings). */
void gui_set_gs_test(void) {
    packet_set_gs_register(0x47, 0x33001);
}
/* localdecomp:end func_003E7518 */
