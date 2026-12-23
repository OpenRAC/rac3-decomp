#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
extern void func_003BB5A8(s32);
extern s32 func_003BB760(s32);
/* --- end of declarations from other files --- */

/* declarations of 3BB3B8.c's earlier functions (tools/port_from_us.py) */
extern s32 D_0037FA44[];
typedef struct {
    char pad_0[0x74];
    s32 field_74;      
    s32 field_78;       
} TargetStruct_0037BA20;
extern TargetStruct_0037BA20 D_0037F9D0;
extern s32 D_0037FA44[];
extern s8 D_001D8BF0[1];
typedef struct { u8 pad[0xC]; u8 *buf[4]; } S_3B5CA0;
extern S_3B5CA0 D_0037F9D0_003BB538[];
extern u8 D_002D0040[];
extern void func_0038CF58();

/* localdecomp:start func_003BB5A8 */
typedef struct { u32 a; u32 b; } E_3B5D10;
extern E_3B5D10 D_001DA1B0_003BB5A8[1];
extern u8 D_001D5BDC;
extern u8 D_00280FC0[];
/* Lays out the table of seven reusable buffers: small ones (0x12C00 bytes) and large ones
   (0x4F000 bytes), taken from D_00280FC0 and from a second region starting at address 0. How
   many of each depends on D_001D5BDC and arg; unused entries are cleared. */
void func_003BB5A8(s32 arg) {
    s32 A, B, C, D, slot, limit;
    u32 main_addr = (u32)D_00280FC0;
    u32 other_addr = 0;
    if (D_001D5BDC != 0) {
        A = 0; B = 0; C = 1; D = 0;
    } else if (arg == 0) {
        A = 1; B = 1; C = 0; D = 0;
    } else {
        A = 3; B = 1; C = 2; D = 1;
    }
    slot = 0;
    limit = A;
    for (; slot < limit; slot++) {
        D_001DA1B0_003BB5A8[slot].a = main_addr;
        D_001DA1B0_003BB5A8[slot].b = 0;
        main_addr += 0x12C00;
    }
    limit += B;
    for (; slot < limit; slot++) {
        D_001DA1B0_003BB5A8[slot].a = other_addr;
        D_001DA1B0_003BB5A8[slot].b = 0;
        other_addr += 0x12C00;
    }
    limit += C;
    for (; slot < limit; slot++) {
        D_001DA1B0_003BB5A8[slot].a = main_addr;
        D_001DA1B0_003BB5A8[slot].b = 1;
        main_addr += 0x4F000;
    }
    limit += D;
    for (; slot < limit; slot++) {
        D_001DA1B0_003BB5A8[slot].a = other_addr;
        D_001DA1B0_003BB5A8[slot].b = 1;
        other_addr += 0x4F000;
    }
    for (; slot < 7; slot++) {
        D_001DA1B0_003BB5A8[slot].b = 0;
        D_001DA1B0_003BB5A8[slot].a = 0;
    }
}
/* localdecomp:end func_003BB5A8 */

extern void *D_001DA1B0[];
extern u32 D_001DA1B4[];
extern s32 func_003BB8E8(s32);
extern void func_0038CF58();
/* localdecomp:start func_003BB760 */
extern s32 D_001DA1B0_003BB760[2];
extern u32 D_001DA1B4_003BB760[2];
/* Takes a free buffer of the small class (mode 0) or large class (otherwise), marks it in use,
   fills it with 0xDEADBEEF and returns its address, or 0 if none is free. */
s32 func_003BB760(s32 mode) {
    extern s32 func_003BB8E8(s32);
    extern void func_0038CF58();
    s32 slot;
    u32 *flags_base=(u32 *)&D_001DA1B0_003BB760[1];
    for(slot=0;slot<7;slot++) {
        u32 class_bits=mode ? (((u8 *)flags_base)[slot*8]^1) : flags_base[slot*2];
        if(!(class_bits&1) && D_001DA1B0_003BB760[slot*2]!=0) {
            u32 *flags=(u32 *)(slot*8+(s32)flags_base);
            if(!(*flags&2)) {
                s32 size;
                *flags|=2;
                size=func_003BB8E8(D_001DA1B0_003BB760[slot*2]);
                func_0038CF58(D_001DA1B0_003BB760[slot*2],0xDEADBEEF,size);
                return D_001DA1B0_003BB760[slot*2];
            }
        }
    }
    return 0;
}
/* localdecomp:end func_003BB760 */

/* localdecomp:start func_003BB820 */
typedef struct { s32 id; s32 fl; } E_3B5F88;
typedef struct { u8 pad[4]; s16 f4; } S_3B5F88;
/* 8-byte (small) aliases: Ps2EeAs builds each address with one adjacent lui/addiu, as retail. */
extern E_3B5F88 D_001DA1B0_003BB820[1];
extern s32 D_001DA1B4_003BB820[2];
extern s32 D_001DA1B4_003B5F88b[2];
extern S_3B5F88 D_1CCFD0_003BB820[];
extern void func_003A2958();
/* Releases the in-use buffer at the given address; if the entry also has bit 2 set it clears it
   and, when D_1CCFD0+4 is nonzero, calls func_003A2958. Always returns 0. */
s32 func_003BB820(s32 address) {
    s32 slot;
    s32 flags_base = (s32)D_001DA1B4_003BB820;
    for (slot = 0; slot < 7; slot++) {
        if (D_001DA1B0_003BB820[slot].id == address) {
            s32 *t = D_001DA1B4_003B5F88b;
            s32 flags = *(s32 *)(flags_base + slot * 8);
            if (flags & 2) {
                if (flags & 4) {
                    *(s32 *)(flags_base + slot * 8) = flags ^ 4;
                    if (D_1CCFD0_003BB820->f4 != 0) func_003A2958();
                }
                t[slot * 2] &= ~2;
                return 0;
            }
        }
    }
    return 0;
}
/* localdecomp:end func_003BB820 */
