#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void func_0039A6E0(void);
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
extern void func_0039AA38(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_0039A6E0 */
extern void func_0038CB78(void *, s32, s32);
extern u8 D_0016C690[];
/* Clears the gadget buffer area and marks its three resident-gadget slots empty (-1). */
void func_0039A6E0(void) {
    s32 *p;
    s32 i;
    func_0038CB78(D_0016C690, 0, 0x35840);
    *(s16 *)(D_0016C690 + 0x14) = -1;
    p = (s32 *)(D_0016C690 + 0x3C);
    for (i = 2; i >= 0; i--) {
        *p-- = -1;
    }
}
/* localdecomp:end func_0039A6E0 */

/* localdecomp:start func_0039A748 */
extern s32 D_001D600C;
typedef struct { u8 pad[0x34]; s32 arr[8]; } T_00395958;
extern T_00395958 D_0016C690_0039A748;
typedef struct { s32 f0; s32 f4; } S_00395958;

/* Disc read callback for a gadget: when the read succeeded, records the gadget as resident in
   its slot. Marks the request free either way. */
void func_0039A748(S_00395958 *request, s32 success) {
    if (success != 0) {
        if (request->f4 >= 0) {
            D_0016C690_0039A748.arr[request->f4] = request->f0;
            if (request->f4 == D_001D600C) {
                D_001D600C = request->f4 ^ 1;
            }
        }
    }
    request->f0 = -1;
}
/* localdecomp:end func_0039A748 */

typedef struct { s32 f0; s32 f4; s32 f8; s32 fC; s32 f10; } E_003959A8;
typedef struct { u8 pad[0x458C]; s32 g458C; E_003959A8 el[0x30]; } S_003959A8;
typedef struct { s32 w0; s32 w4; s32 w8; s32 wC; } L_003959A8;
typedef struct { s32 f0; s32 f4; u8 *f8; } A_003959A8;
extern S_003959A8 D_160C40_0039A798;
extern void func_11F0A0();
extern s32 func_11F1E0();
extern s32 func_11F1C0();
extern s32 func_003A2630();
/* localdecomp:start func_0039A798 */
/* Reached with lui in retail, as the assembler expands an access to a global it does not know to be
   small: declared sized (gcc leaves the access to the assembler as one macro), then with a section
   attribute, which keeps gcc's .extern size hint out of the assembly. */
extern s32 D_001D4B38_0039A798;
__asm__(".extern D_001D4B38_0039A798, 16");
extern void func_0039A748();
/* Disc read callback for a gadget's sound data: sends it to the sound processor's buffer for the
   slot, waits for the transfer, then reads the gadget's own data. Cancels the request when the
   read failed. */
void func_0039A798(A_003959A8 *request, s32 success) {
    s32 sound_sectors;
    s32 slot_offset;
    s32 base;
    s32 dma_id;
    u8 *buffer;
    s32 *sizes;
    L_003959A8 dma;
    if (success == 0) {
        request->f0 = -1;
        return;
    }
    sound_sectors = D_160C40_0039A798.el[request->f0].f10;
    if (sound_sectors != 0) {
        slot_offset = request->f4 * 0xC800;
        buffer = request->f8;
        base = D_001D4B38_0039A798;
        base = base + slot_offset;
        dma.w0 = (s32)buffer;
        dma.w4 = base;
        dma.w8 = sound_sectors << 11;
        dma.wC = 0;
        sizes = (s32 *)(buffer + 0x18);
        *(s32 *)(buffer + 0x14) = 0xC000;
        sizes[10] = 0xC000;
        sizes[11] = 0xC000;
        func_11F0A0(0);
        dma_id = func_11F1E0(&dma, 1);
        while (func_11F1C0(dma_id) >= 0) {
        }
    }
    func_003A2630(request->f8, D_160C40_0039A798.el[request->f0].f4 + D_160C40_0039A798.g458C, D_160C40_0039A798.el[request->f0].f8, func_0039A748, request);
}
/* localdecomp:end func_0039A798 */

typedef struct { s32 f0; s32 f4; s32 f8; s32 fC; s32 f10; } E_00395AC8;
typedef struct { u8 pad[0x458C]; s32 g458C; E_00395AC8 el[0x30]; } S_00395AC8;
extern S_00395AC8 D_160C40_0039A8B8;
typedef struct { u8 pad[0x34]; s32 f34[3]; } T_00395AC8;
extern T_00395AC8 D_16C690_0039A8B8;
extern s32 D_001D6000_0039A8B8;
extern s32 D_001D6004_0039A8B8;
__asm__(".extern D_001D6004_0039A8B8, 16");
extern u8 D_001D6008_0039A8B8;
extern s32 func_003A2630();
extern void func_0039A798();
/* localdecomp:start func_0039A8B8 */
extern void func_0039A748();
/* Starts reading a gadget into buffer for a slot, its sound data first unless skip_sounds is
   set. Returns the read call's result, or 0 when the gadget has no data or another read is
   pending. */
s32 func_0039A8B8(s32 gadget_index, s32 slot, s32 buffer, s32 skip_sounds) {
    s32 pending;
    if (D_160C40_0039A8B8.el[gadget_index].f8 != 0) {
        pending = D_001D6000_0039A8B8;
        if (pending == -1) {
            D_001D6000_0039A8B8 = gadget_index;
            D_001D6004_0039A8B8 = slot;
            (&D_001D6004_0039A8B8)[1] = buffer;
            if (slot >= 0) {
                D_16C690_0039A8B8.f34[slot] = pending;
            }
            if (D_160C40_0039A8B8.el[gadget_index].f10 != 0 && skip_sounds == 0) {
                return func_003A2630(buffer, D_160C40_0039A8B8.el[gadget_index].fC + D_160C40_0039A8B8.g458C, D_160C40_0039A8B8.el[gadget_index].f10, func_0039A798, &D_001D6000_0039A8B8);
            }
            return func_003A2630(buffer, D_160C40_0039A8B8.el[gadget_index].f4 + D_160C40_0039A8B8.g458C, D_160C40_0039A8B8.el[gadget_index].f8, func_0039A748, &D_001D6000_0039A8B8);
        }
        return 0;
    }
    return 0;
}
/* localdecomp:end func_0039A8B8 */

/* localdecomp:start func_0039A9B0 */
typedef struct { s32 k; u8 pad[0x10]; } E_395BC0;
typedef struct { u8 pad[0x4590]; E_395BC0 e[0x30]; } S_395BC0;
typedef struct { u8 d[0xC800]; } B_395BC0;
typedef struct { u8 pad[0x34]; s32 f34[3]; B_395BC0 blk[1]; } S_395BC0b;
extern S_395BC0 D_160C40_0039A9B0;
extern S_395BC0b D_16C690_0039A9B0;
/* Looks up the gadget with this id and reads it into the given slot, unless the slot already
   holds it. */
void func_0039A9B0(s32 gadget_id, s32 slot) {
    s32 index;
    for (index = 0; index < 0x30; index++) {
        if (D_160C40_0039A9B0.e[index].k == gadget_id) break;
    }
    if (index == 0x30) return;
    if (D_16C690_0039A9B0.f34[slot] == index) return;
    func_0039A8B8(index, slot, &D_16C690_0039A9B0.blk[slot], 0);
}
/* localdecomp:end func_0039A9B0 */

/* localdecomp:start func_0039AA38 */
/* Reached with lui in retail, as the assembler expands an access to a global it does not know to be
   small: declared sized (gcc leaves the access to the assembler as one macro), then with a section
   attribute, which keeps gcc's .extern size hint out of the assembly. */
extern s32 D_001D4C40_0039AA38;
__asm__(".extern D_001D4C40_0039AA38, 16");
typedef struct { u8 pad[0x10]; s32 f10; u8 pad2[0xDC]; } E_395C48;
typedef struct { s32 id; s32 pad[4]; } F_395C48;
typedef struct { u8 pad[0x4590]; F_395C48 e[0x30]; } S_395C48;
typedef struct { u8 pad[0x34]; s32 v[3]; } T_395C48;
typedef struct { u8 pad[0x25F8]; s32 f25F8; u8 pad2[0x18]; s32 f2614; } A_395C48;
extern A_395C48 D_1A4BE0;
extern u8 D_001425C0[];
extern s32 D_00142674[];
extern s16 D_001CCFD4[];
extern E_395C48 D_001DAA40[];
extern S_395C48 D_160C40_0039AA38;
extern T_395C48 D_16C690_0039AA38;
extern s32 func_0039AC08(s32);
static __inline__ s32 get_395C48(s32 n) {
    E_395C48 *e = &D_001DAA40[D_001425C0[n]];
    return e->f10;
}
/* Loads a gadget ahead of time into one of the three slots, avoiding the slots that hold the
   gadgets the hero currently has out or selected. Does nothing when it is already resident. */
void func_0039AA38(s32 gadget_id) {
    s32 held_id, gun_id, held_slot, gun_slot, slot, queued_item, queued_index;
    if (func_0039AC08(gadget_id) != 0) return;
    if (D_001CCFD4[0] != 0) return;
    slot = 0;
    held_id = get_395C48(D_1A4BE0.f2614);
    gun_id = get_395C48(D_001D4C40_0039AA38); /* through $gp (a plain sized extern) it schedules differently */
    if (gun_id == held_id) {
        gun_id = get_395C48(D_00142674[0]);
    }
    gun_slot = -1;
    if (held_id == gadget_id) held_id = -1;
    if (gun_id == gadget_id) gun_id = -1;
    held_slot = -1;
    for (; slot < 3; slot++) {
        s32 e = D_160C40_0039AA38.e[D_16C690_0039AA38.v[slot]].id;
        if (held_id == e) held_slot = slot;
        if (gun_id == e) gun_slot = slot;
    }
    for (slot = 0; slot == held_slot || slot == gun_slot; slot++);
    queued_item = D_1A4BE0.f25F8;
    if (queued_item != 0) {
        queued_index = D_16C690_0039AA38.v[slot];
        if (queued_index != -1) {
            if (get_395C48(queued_item) == D_160C40_0039AA38.e[queued_index].id) {
                D_1A4BE0.f25F8 = 0;
            }
        }
    }
    func_0039A9B0(gadget_id, slot);
}
/* localdecomp:end func_0039AA38 */

LINKER_REMNANT("asm/remnants", func_0039AC00);

/* localdecomp:start func_0039AC08 */
typedef struct { s32 id; s32 pad[4]; } E_395E18;
typedef struct { u8 pad[0x4590]; E_395E18 e[0x30]; } S_395E18;
typedef struct { u8 pad[0x34]; s32 v[3]; } T_395E18;
extern S_395E18 D_160C40[];
extern T_395E18 D_16C690[];
/* Returns 1 when the gadget is loaded in one of the three slots, or when the id is not a gadget
   that needs loading; otherwise 0. */
s32 func_0039AC08(s32 gadget_id) {
    s32 index, slot;
    for (index = 0; index < 0x30; index++) if (D_160C40[0].e[index].id == gadget_id) break;
    if (index == 0x30) return 1;
    for (slot = 0; slot < 3; slot++) if (D_16C690[0].v[slot] == index) break;
    return slot != 3;
}
/* localdecomp:end func_0039AC08 */

LINKER_REMNANT("asm/remnants", func_0039AC98);
