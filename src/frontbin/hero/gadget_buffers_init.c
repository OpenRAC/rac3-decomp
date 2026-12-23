#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/hero/gadget_buffers_init.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void gadget_buffers_init(void);
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
extern void gadget_prefetch(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_0039A6E0 */
extern void fill_words(void *, s32, s32);
extern u8 gadget_buffer_area[];
/* Clears the gadget buffer area and marks its three resident-gadget slots empty (-1). */
void gadget_buffers_init(void) {
    s32 *p;
    s32 i;
    fill_words(gadget_buffer_area, 0, 0x35840);
    *(s16 *)(gadget_buffer_area + 0x14) = -1;
    p = (s32 *)(gadget_buffer_area + 0x3C);
    for (i = 2; i >= 0; i--) {
        *p-- = -1;
    }
}
/* localdecomp:end func_0039A6E0 */

/* localdecomp:start func_0039A748 */
extern s32 gadget_next_slot;
typedef struct { u8 pad[0x34]; s32 arr[8]; } GadgetResidentSlots;
extern GadgetResidentSlots gadget_buffer_area_0039A748;
typedef struct { s32 f0; s32 f4; } S_00395958;

/* Disc read callback for a gadget: when the read succeeded, records the gadget as resident in
   its slot. Marks the request free either way. */
void gadget_read_done(S_00395958 *request, s32 success) {
    if (success != 0) {
        if (request->f4 >= 0) {
            gadget_buffer_area_0039A748.arr[request->f4] = request->f0;
            if (request->f4 == gadget_next_slot) {
                gadget_next_slot = request->f4 ^ 1;
            }
        }
    }
    request->f0 = -1;
}
/* localdecomp:end func_0039A748 */

typedef struct { s32 f0; s32 f4; s32 f8; s32 fC; s32 f10; } GadgetTocEntry;
typedef struct { u8 pad[0x458C]; s32 g458C; GadgetTocEntry el[0x30]; } GadgetTocView;
typedef struct { s32 w0; s32 w4; s32 w8; s32 wC; } GadgetSoundDma;
typedef struct { s32 f0; s32 f4; u8 *f8; } GadgetReadRequest;
extern GadgetTocView disc_toc_0039A798;
extern void flush_cache_syscall();
extern s32 sif_set_dma_syscall();
extern s32 sif_dma_status_syscall();
extern s32 disc_read_start_callback();
/* localdecomp:start func_0039A798 */
/* Reached with lui in retail, as the assembler expands an access to a global it does not know to be
   small: declared sized (gcc leaves the access to the assembler as one macro), then with a section
   attribute, which keeps gcc's .extern size hint out of the assembly. */
extern s32 gadget_sound_bank_iop_base;
__asm__(".extern D_001D4B38_0039A798, 16");
extern void gadget_read_done();
/* Disc read callback for a gadget's sound data: sends it to the sound processor's buffer for the
   slot, waits for the transfer, then reads the gadget's own data. Cancels the request when the
   read failed. */
void gadget_sounds_read(GadgetReadRequest *request, s32 success) {
    s32 sound_sectors;
    s32 slot_offset;
    s32 base;
    s32 dma_id;
    u8 *buffer;
    s32 *sizes;
    GadgetSoundDma dma;
    if (success == 0) {
        request->f0 = -1;
        return;
    }
    sound_sectors = disc_toc_0039A798.el[request->f0].f10;
    if (sound_sectors != 0) {
        slot_offset = request->f4 * 0xC800;
        buffer = request->f8;
        base = gadget_sound_bank_iop_base;
        base = base + slot_offset;
        dma.w0 = (s32)buffer;
        dma.w4 = base;
        dma.w8 = sound_sectors << 11;
        dma.wC = 0;
        sizes = (s32 *)(buffer + 0x18);
        *(s32 *)(buffer + 0x14) = 0xC000;
        sizes[10] = 0xC000;
        sizes[11] = 0xC000;
        flush_cache_syscall(0);
        dma_id = sif_set_dma_syscall(&dma, 1);
        while (sif_dma_status_syscall(dma_id) >= 0) {
        }
    }
    disc_read_start_callback(request->f8, disc_toc_0039A798.el[request->f0].f4 + disc_toc_0039A798.g458C, disc_toc_0039A798.el[request->f0].f8, gadget_read_done, request);
}
/* localdecomp:end func_0039A798 */

typedef struct { s32 f0; s32 f4; s32 f8; s32 fC; s32 f10; } E_00395AC8;
typedef struct { u8 pad[0x458C]; s32 g458C; E_00395AC8 el[0x30]; } S_00395AC8;
extern S_00395AC8 disc_toc_0039A8B8;
typedef struct { u8 pad[0x34]; s32 f34[3]; } T_00395AC8;
extern T_00395AC8 gadget_buffer_area_0039A8B8;
extern s32 D_001D6000_0039A8B8;
extern s32 D_001D6004_0039A8B8;
__asm__(".extern D_001D6004_0039A8B8, 16");
extern u8 D_001D6008_0039A8B8;
extern s32 disc_read_start_callback();
extern void gadget_sounds_read();
/* localdecomp:start func_0039A8B8 */
extern void gadget_read_done();
/* Starts reading a gadget into buffer for a slot, its sound data first unless skip_sounds is
   set. Returns the read call's result, or 0 when the gadget has no data or another read is
   pending. */
s32 gadget_read(s32 gadget_index, s32 slot, s32 buffer, s32 skip_sounds) {
    s32 pending;
    if (disc_toc_0039A8B8.el[gadget_index].f8 != 0) {
        pending = D_001D6000_0039A8B8;
        if (pending == -1) {
            D_001D6000_0039A8B8 = gadget_index;
            D_001D6004_0039A8B8 = slot;
            (&D_001D6004_0039A8B8)[1] = buffer;
            if (slot >= 0) {
                gadget_buffer_area_0039A8B8.f34[slot] = pending;
            }
            if (disc_toc_0039A8B8.el[gadget_index].f10 != 0 && skip_sounds == 0) {
                return disc_read_start_callback(buffer, disc_toc_0039A8B8.el[gadget_index].fC + disc_toc_0039A8B8.g458C, disc_toc_0039A8B8.el[gadget_index].f10, gadget_sounds_read, &D_001D6000_0039A8B8);
            }
            return disc_read_start_callback(buffer, disc_toc_0039A8B8.el[gadget_index].f4 + disc_toc_0039A8B8.g458C, disc_toc_0039A8B8.el[gadget_index].f8, gadget_read_done, &D_001D6000_0039A8B8);
        }
        return 0;
    }
    return 0;
}
/* localdecomp:end func_0039A8B8 */

/* localdecomp:start func_0039A9B0 */
typedef struct { s32 k; u8 pad[0x10]; } E_395BC0;
typedef struct { u8 pad[0x4590]; E_395BC0 e[0x30]; } S_395BC0;
typedef struct { u8 d[0xC800]; } GadgetSlotBuffer;
typedef struct { u8 pad[0x34]; s32 f34[3]; GadgetSlotBuffer blk[1]; } GadgetSlotArea;
extern S_395BC0 disc_toc_0039A9B0;
extern GadgetSlotArea gadget_buffer_area_0039A9B0;
/* Looks up the gadget with this id and reads it into the given slot, unless the slot already
   holds it. */
void gadget_preload(s32 gadget_id, s32 slot) {
    s32 index;
    for (index = 0; index < 0x30; index++) {
        if (disc_toc_0039A9B0.e[index].k == gadget_id) break;
    }
    if (index == 0x30) return;
    if (gadget_buffer_area_0039A9B0.f34[slot] == index) return;
    gadget_read(index, slot, &gadget_buffer_area_0039A9B0.blk[slot], 0);
}
/* localdecomp:end func_0039A9B0 */

/* localdecomp:start func_0039AA38 */
/* Reached with lui in retail, as the assembler expands an access to a global it does not know to be
   small: declared sized (gcc leaves the access to the assembler as one macro), then with a section
   attribute, which keeps gcc's .extern size hint out of the assembly. */
extern s32 equipped_gun;
__asm__(".extern D_001D4C40_0039AA38, 16");
typedef struct { u8 pad[0x10]; s32 f10; u8 pad2[0xDC]; } WeaponGadgetEntry;
typedef struct { s32 id; s32 pad[4]; } F_395C48;
typedef struct { u8 pad[0x4590]; F_395C48 e[0x30]; } S_395C48;
typedef struct { u8 pad[0x34]; s32 v[3]; } T_395C48;
typedef struct { u8 pad[0x25F8]; s32 f25F8; u8 pad2[0x18]; s32 f2614; } HeroGadgetView;
extern HeroGadgetView hero;
extern u8 item_weapon_rows[];
extern s32 recent_gun_second[];
extern s16 front_disc_read_state[];
extern WeaponGadgetEntry weapon_table[];
extern S_395C48 disc_toc_0039AA38;
extern T_395C48 gadget_buffer_area_0039AA38;
extern s32 gadget_is_ready(s32);
static __inline__ s32 get_395C48(s32 n) {
    WeaponGadgetEntry *e = &weapon_table[item_weapon_rows[n]];
    return e->f10;
}
/* Loads a gadget ahead of time into one of the three slots, avoiding the slots that hold the
   gadgets the hero currently has out or selected. Does nothing when it is already resident. */
void gadget_prefetch(s32 gadget_id) {
    s32 held_id, gun_id, held_slot, gun_slot, slot, queued_item, queued_index;
    if (gadget_is_ready(gadget_id) != 0) return;
    if (front_disc_read_state[0] != 0) return;
    slot = 0;
    held_id = get_395C48(hero.f2614);
    gun_id = get_395C48(equipped_gun); /* through $gp (a plain sized extern) it schedules differently */
    if (gun_id == held_id) {
        gun_id = get_395C48(recent_gun_second[0]);
    }
    gun_slot = -1;
    if (held_id == gadget_id) held_id = -1;
    if (gun_id == gadget_id) gun_id = -1;
    held_slot = -1;
    for (; slot < 3; slot++) {
        s32 e = disc_toc_0039AA38.e[gadget_buffer_area_0039AA38.v[slot]].id;
        if (held_id == e) held_slot = slot;
        if (gun_id == e) gun_slot = slot;
    }
    for (slot = 0; slot == held_slot || slot == gun_slot; slot++);
    queued_item = hero.f25F8;
    if (queued_item != 0) {
        queued_index = gadget_buffer_area_0039AA38.v[slot];
        if (queued_index != -1) {
            if (get_395C48(queued_item) == disc_toc_0039AA38.e[queued_index].id) {
                hero.f25F8 = 0;
            }
        }
    }
    gadget_preload(gadget_id, slot);
}
/* localdecomp:end func_0039AA38 */

LINKER_REMNANT("asm/remnants", func_0039AC00);

/* localdecomp:start func_0039AC08 */
typedef struct { s32 id; s32 pad[4]; } E_395E18;
typedef struct { u8 pad[0x4590]; E_395E18 e[0x30]; } S_395E18;
typedef struct { u8 pad[0x34]; s32 v[3]; } T_395E18;
extern S_395E18 disc_toc[];
extern T_395E18 gadget_buffer_area_short[];
/* Returns 1 when the gadget is loaded in one of the three slots, or when the id is not a gadget
   that needs loading; otherwise 0. */
s32 gadget_is_ready(s32 gadget_id) {
    s32 index, slot;
    for (index = 0; index < 0x30; index++) if (disc_toc[0].e[index].id == gadget_id) break;
    if (index == 0x30) return 1;
    for (slot = 0; slot < 3; slot++) if (gadget_buffer_area_short[0].v[slot] == index) break;
    return slot != 3;
}
/* localdecomp:end func_0039AC08 */

LINKER_REMNANT("asm/remnants", func_0039AC98);
