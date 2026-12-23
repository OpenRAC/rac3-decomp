#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/ui/gui_manager_pool.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 gui_screen_state();
extern s32 gui_screen_init(s32 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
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
extern s32 *gui_sweep_init();
/* --- end of declarations from other files --- */

/* declarations of 3E66A0.c's earlier functions */
extern s32 gui_pool_get(s32 idx);

LINKER_REMNANT("asm/remnants", func_003E6CB0);

/* localdecomp:start func_003E6CC0 */
typedef struct { u8 pad[0x18]; s32 arr[1]; } GuiManagerData;
 
/* Returns memory pool i of the GUI manager. */
s32 gui_manager_pool(void *manager, s32 index) {
    return (*(GuiManagerData **)((u8 *)manager + 0x4))->arr[index];
}
/* localdecomp:end func_003E6CC0 */

/* localdecomp:start func_003E6CD8 */
/* Stores page v as GUI manager page i (below 8) if that entry is empty. Returns 1 when stored. */
s32 gui_manager_add_page(void *manager, u32 index, s32 page) {
    if (index < 8) {
        s32 *q = *(s32 **)((u8 *)manager + 0x4) + index;
        if (*q == 0) {
            *q = page;
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_003E6CD8 */

/* localdecomp:start func_003E6D10 */
extern s32 gui_pool_get(s32);
/* Sets up GUI memory pool arg1 over the buffer arg3 of arg2 bytes (at most 0x31FFF) with blocks
   of arg4 bytes (below 0x190). Returns 1, or 0 if the pool already exists or a limit is
   exceeded. */
s32 gui_manager_init_pool(void *manager, s32 index, s32 bytes, s32 buffer, s32 block_size) {
    s32 offset;

    if ((buffer != 0) && (block_size < 0x190)) {
        if (bytes <= 0x31FFF) {
            offset = index * 4;
            if ((*(s32 *)((u8 *)((*(s32 *)((u8 *)manager + 4)) + offset) + 0x18)) == 0) {
                (*(s32 *)((u8 *)((*(s32 *)((u8 *)manager + 4)) + offset) + 0x18)) = gui_pool_get(index);
                block_pool_init(gui_pool_get(index), block_size, buffer, bytes);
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
/* localdecomp:end func_003E6D10 */

LINKER_REMNANT("asm/remnants", func_003E6DE0);

/* localdecomp:start func_003E6DE8 */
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
/* Returns the GUI manager's current page, or 0 when the manager has no data yet. */
s32 gui_manager_current_page(MainStruct *manager)
{
  SubStruct *data = manager->sub;
  int *new_var;
  if (data != 0)
  {
    int *pages = (int *) data;
    int current = data->index;
    new_var = &pages[current];
    return *new_var;
  }
  return 0;
}
/* localdecomp:end func_003E6DE8 */

/* localdecomp:start func_003E6E10 */
extern s32 word_slot_is_set(s32 *);
/* Makes page a1 current if it exists and the manager's first word is zero. Returns 1 on success. */
s32 gui_manager_select_page(s32 *manager, s32 index) {
    u8 *data;
    if (word_slot_is_set(manager) != 0) {
        return 0;
    }
    data = (u8 *)manager[1];
    if (data != 0 && (u32)index < 8 && *(s32 *)(data + (index << 2)) != 0) {
        *(s32 *)(data + 0x14) = index;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003E6E10 */

LINKER_REMNANT("asm/remnants", func_003E6E78);

/* localdecomp:start func_003E6E80 */
/* Constructs a sweep over the indices up to b that wraps to a, calling d(c, index); the cursor
   starts at 0. Returns p. */
s32 *gui_sweep_init(s32 *sweep, s32 first, s32 last, s32 context, s32 callback) {
    sweep[2] = first;
    sweep[1] = last;
    sweep[4] = callback;
    sweep[3] = context;
    sweep[0] = 0;
    return sweep;
}
/* localdecomp:end func_003E6E80 */

/* localdecomp:start func_003E6EA0 */
typedef struct { s32 x0; u32 x4; u32 x8; s32 xC; s32 (*x10)(s32, u32); } S_3E1950;
/* Calls the sweep's callback for every index from its first to its last; returns 1 if any call
   returned nonzero. */
s32 gui_sweep_all(S_3E1950 *sweep) {
    u32 i;
    s32 any = 0;
    for (i = sweep->x8; i <= sweep->x4; i++) {
        any |= sweep->x10(sweep->xC, i) != 0;
    }
    return any;
}
/* localdecomp:end func_003E6EA0 */

/* localdecomp:start func_003E6F18 */
typedef struct { u32 i, max, wrap; s32 c; s32 (*fn)(s32, u32); } GuiSweep;
/* Calls the sweep's callback for the next n indices, advancing the cursor and wrapping past the
   last; returns 1 if any call returned nonzero. */
s32 gui_sweep_step(GuiSweep *sweep, s32 count) {
    s32 any = 0;
    u32 x, v;
    while (count > 0) {
        count--;
        any |= (sweep->fn(sweep->c, sweep->i) != 0);
        x = sweep->i + 1;
        sweep->i = x;
        v = sweep->max < x ? sweep->wrap : x;
        sweep->i = v;
    }
    return any;
}
/* localdecomp:end func_003E6F18 */

/* localdecomp:start func_003E6FA0 */
extern void gui_screen_reset_state(void *);
/* Constructs a GUI screen record with five callbacks (start, stop, update, pre-draw, post-draw)
   and state 0. Returns the record. */
s32 gui_screen_init(s32 *screen, s32 on_start, s32 on_stop, s32 on_update, s32 on_pre_draw, s32 on_post_draw) {
    screen[1] = on_start;
    screen[2] = on_stop;
    screen[3] = on_update;
    screen[4] = on_pre_draw;
    screen[5] = on_post_draw;
    gui_screen_reset_state(screen);
    return (s32)screen;
}
/* localdecomp:end func_003E6FA0 */

/* localdecomp:start func_003E6FE0 */
/* Sets a screen's state to 0 (not running). */
void gui_screen_reset_state(void *screen) {
    *(s32 *)screen = 0;
}
/* localdecomp:end func_003E6FE0 */

/* localdecomp:start func_003E6FE8 */
/* Returns a screen's state: 0 stopped, 1 running. */
s32 gui_screen_state(void *screen) {
    return *(s32 *)((u8 *)screen + 0x0);
}
/* localdecomp:end func_003E6FE8 */

/* localdecomp:start func_003E6FF0 */
/* Sets a screen's state. */
void gui_screen_set_state(void *screen, s32 state) {
    *(s32 *)((u8 *)screen + 0x0) = state;
}
/* localdecomp:end func_003E6FF0 */

/* localdecomp:start func_003E6FF8 */
extern void gui_screen_set_state(void *, s32);
 
/* Stops a screen (state 0); the page calls its stop callback on the next update. */
void gui_screen_stop(void *screen) {
    gui_screen_set_state(screen, 0);
}
/* localdecomp:end func_003E6FF8 */

/* localdecomp:start func_003E7018 */
/* Calls the screen's start callback if it has one. */
void gui_screen_run_start(void *screen) {
    void (*callback)() = *(void (**)())((u8 *)screen + 0x4);
    if (callback != 0) {
        callback();
    }
}
/* localdecomp:end func_003E7018 */

/* localdecomp:start func_003E7040 */
/* Calls the screen's stop callback if it has one. */
void gui_screen_run_stop(void *screen) {
    void (*callback)() = *(void (**)())((u8 *)screen + 0x8);
    if (callback != 0) {
        callback();
    }
}
/* localdecomp:end func_003E7040 */

/* localdecomp:start func_003E7068 */
/* Calls the screen's update callback if it has one. */
void gui_screen_run_update(void *screen) {
    void (*callback)() = *(void (**)())((u8 *)screen + 0xC);
    if (callback != 0) {
        callback();
    }
}
/* localdecomp:end func_003E7068 */

/* localdecomp:start func_003E7090 */
/* Calls the screen's pre-draw callback if it has one. */
void gui_screen_run_pre_draw(void *screen) {
    void (*callback)() = *(void (**)())((u8 *)screen + 0x10);
    if (callback != 0) {
        callback();
    }
}
/* localdecomp:end func_003E7090 */

/* localdecomp:start func_003E70B8 */
/* Calls the screen's post-draw callback if it has one. */
void gui_screen_run_post_draw(void *screen) {
    void (*callback)() = *(void (**)())((u8 *)screen + 0x14);
    if (callback != 0) {
        callback();
    }
}
/* localdecomp:end func_003E70B8 */

LINKER_REMNANT("asm/remnants", func_003E70E0);

typedef struct {
    s32 field_0;        /* Offset 0x00 - Targeted by sw $zero, 0($a0) */
    s32 field_4;        /* Offset 0x04 - Padding */
    void* field_8;      /* Offset 0x08 - Targeted by sw $v0, 8($a0) */
} TargetStruct;

extern char gui_object_vtable[];
/* localdecomp:start func_003E70E8 */
extern char gui_object_vtable[];
/* Base constructor of GUI objects: reference count 0 and the base vtable at +8. Returns p. */
void **gui_object_construct(void **object) { object[0] = 0; object[2] = gui_object_vtable; return object; }
/* localdecomp:end func_003E70E8 */

/* localdecomp:start func_003E7100 */
/* Returns 1 when arg1 is 0; probably the base class's type test. */
s32 gui_object_is_kind(s32 arg0, s32 type) {
    return type == 0;
}
/* localdecomp:end func_003E7100 */

/* localdecomp:start func_003E7108 */
/* Adds a reference to a GUI object. */
void gui_object_add_ref(s32 *ref_count) {
    *ref_count += 1;
}
/* localdecomp:end func_003E7108 */

/* localdecomp:start func_003E7118 */
// Define the context structure passing through $a0
typedef struct {
    s32 counter; /* Offset 0x00 - Targeted by lw/sw operations */
} CounterContext;

/* Drops a reference to a GUI object, not going below 0, and returns the count left. */
// Signature must take the context pointer ($a0) and return an s32 ($v0)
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
/* localdecomp:end func_003E7118 */

/* localdecomp:start func_003E7130 */
extern u8 gui_object_vtable_g;
extern s32 operator_delete();
/* Destructor of the GUI object base class: restores the base vtable and frees the object when
   bit 0 of f is set. */
void gui_object_destroy(u8 *object, s32 flags) {
    *(u8 **)(object + 8) = &gui_object_vtable_g;
    if (flags & 1) operator_delete(object);
}
/* localdecomp:end func_003E7130 */

/* localdecomp:start func_003E7160 */
extern void packet_set_gs_register(s32, unsigned long);
/* Sets the GS TEST_1 register (0x47) to 0x33001. */
void gui_set_gs_test(void) {
    packet_set_gs_register(0x47, 0x33001);
}
/* localdecomp:end func_003E7160 */
