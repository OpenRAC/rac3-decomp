#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
extern u8 *func_003AB5D0(u8 *);
/* --- end of declarations from other files --- */

/* declarations of 3ACE50.c's earlier functions (tools/port_from_us.py) */
typedef struct { f32 x, y; } V2_003A7690;
typedef struct { s32 a, b, c, d, e, f; } T6_003A7690;
typedef struct {
    f32 *pos;        
    u8 pad4[4];
    u32 *color;      
    u32 *font;       
    u8 sub10[0x3C];  
    u8 sub4C[0x13C]; 
    s32 w;           
    s32 h;           
    s32 count;       
    u8 pad194[8];
    s32 xoff;        
    u8 pad1A0[4];
    s32 mode;        
    u8 pad1A8[8];
    f32 f1B0;        
    u8 pad1B4[4];
    s32 text[1];     
} O_003A7690;
extern V2_003A7690 D_001D8440[];
extern V2_003A7690 D_001D8448[];
extern f32 D_001D8450;
extern T6_003A7690 D_001D8458[];
extern T6_003A7690 D_001D8470[];
extern s32 D_001D55E8;
extern void func_0038C6F0_003ACFF0(s32, s32, s32, s32, s32, u32 *);
extern void func_003AB288(void *, f32, f32, f32, f32);
extern void func_003AB3B0(void *, f32, f32, f32, f32);
extern void func_003AB750(void *);
extern void func_0038E530(s32);
extern void func_0038EBC8_003ACFF0(unsigned long, s32, s32, f32, f32, f32, f32, s32, s32, unsigned long, f32, f32);
void func_003877A0();
void func_003ACFF0(void *);
void func_003AD628(void *);
typedef struct { u8 pad0[0xB0]; f32 fB0; } S_00225980_003A7CD0_003A7CD0;
extern S_00225980_003A7CD0_003A7CD0 D_00225900[];

LINKER_REMNANT("asm/boot_elf/remnants", func_003AD6E0);

/* localdecomp:start func_003AD7A8 */
/* Tween constructor: zeroes the four quadwords of key values at +0x30 and returns the object. */
void *func_003AD7A8(u8 *tween) {
    s32 i;
    s32 *key_values = (s32 *)(tween + 0x30);
    for (i = 3; i != -1; i--) {
        key_values[0] = 0;
        key_values[1] = 0;
        key_values[2] = 0;
        key_values[3] = 0;
        key_values += 4;
    }
    return tween;
}
/* localdecomp:end func_003AD7A8 */

typedef struct { u8 p0[0x18]; f32 time; s32 direction; s32 mode; f32 speed; s8 running; u8 p29[3]; s32 target; u8 p30[0x50]; s32 interpolator; s32 key_count; } S_3A7E80;
extern u8 func_003AD8F0_003AD7E0[];
extern u8 func_003AD928_003AD7E0[];
/* localdecomp:start func_003AD7E0 */
typedef void (*Set5_3AD7E0)(void *, s32, f32, f32, f32, f32, f32);
typedef void (*Set2_3AD7E0)(void *, s32, f32, f32);

/* Resets a tween to its default: stopped, no target or interpolator, speed 0.005 per frame, and
   two keys running from all zeros at time 0 to all ones at time 1. */
void func_003AD7E0(S_3A7E80 *tween)
{
    f32 zero;
    tween->time = 0;
    tween->running = 0;
    zero = tween->time;
    tween->target = 0;
    tween->interpolator = 0;
    tween->speed = 0.005f;
    ((Set5_3AD7E0)func_003AD8F0_003AD7E0)(tween, 0, zero, zero, zero, zero, zero);
    ((Set5_3AD7E0)func_003AD8F0_003AD7E0)(tween, 1, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f);
    tween->key_count = 2;
    ((Set2_3AD7E0)func_003AD928_003AD7E0)(tween, 0, zero, zero);
    tween->mode = 0;
    tween->direction = 1;
}
/* localdecomp:end func_003AD7E0 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003AD898);

/* localdecomp:start func_003AD8A0 */
/* Sets the block a tween writes its result to. */
void func_003AD8A0(void *tween, s32 target) {
    *(s32 *)((u8 *)tween + 0x2C) = target;
}
/* localdecomp:end func_003AD8A0 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003AD8A8);

/* localdecomp:start func_003AD8B8 */
typedef struct {
    char pad_0[0x18];   /* Offset 0x00 down to 0x18 */
    f32 float_field;    /* Offset 0x18 - Targeted by lwc1/swc1 */
    char pad_1C[0xC];   /* Padding from 0x1C to 0x28 */
    char byte_flag;     /* Offset 0x28 - Targeted by sb $v0, 0x28($a0) */
} InitContext;

/* Puts a tween at time 1.0 and marks it running. */
void func_003AD8B8(InitContext* tween) {
    // 0: lui $at, 0x3f80
    // 4: mtc1 $at, $f1
    register f32 constant_one __asm__("$f1") = 1.0f;

    // FENCE 1: Blocks 'li $v0, 1' from climbing to offset 0:
    __asm__ __volatile__ ("");

    // 8: li $v0, 1
    tween->byte_flag = 1;

    // c: lwc1 $f0, 0x18($a0)
    (void)((volatile InitContext*)tween)->float_field;

    // MEMORY CLOBBER FENCE:
    // This tells ee-gcc that all previous memory actions (the lwc1 load) must be 
    // completely processed and finalized before any subsequent memory instructions 
    // are evaluated. This forces 'sb' perfectly down to offset 10:!
    __asm__ __volatile__ ("" : : : "memory");

    // 18: swc1 $f1, 0x18($a0)
    tween->float_field = constant_one;
}
/* localdecomp:end func_003AD8B8 */

/* localdecomp:start func_003AD8D8 */
/* Sets the interpolator a tween uses to blend between keys. */
void func_003AD8D8(void *tween, s32 interpolator) {
    *(s32 *)((u8 *)tween + 0x80) = interpolator;
}
/* localdecomp:end func_003AD8D8 */

/* localdecomp:start func_003AD8E0 */
/* Sets the tween's running flag and returns the previous one. */
u8 func_003AD8E0(void *tween, u8 running) {
    u8 was_running = *((u8 *)tween + 0x28);
    *((u8 *)tween + 0x28) = running;
    return was_running;
}
/* localdecomp:end func_003AD8E0 */

/* localdecomp:start func_003AD8F0 */
typedef struct { u8 pad[0x30]; f32 values[4][4]; f32 times[4]; } S_3A7F90;
/* Sets key `key` of a tween: its time `time` and its four values. */
void func_003AD8F0(S_3A7F90 *tween, s32 key, f32 time, f32 v0, f32 v1, f32 v2, f32 v3) {
    tween->values[key][0] = v0;
    tween->values[key][1] = v1;
    tween->values[key][2] = v2;
    tween->values[key][3] = v3;
    tween->times[key] = time;
}
/* localdecomp:end func_003AD8F0 */

/* localdecomp:start func_003AD928 */
typedef struct { f32 a[3]; f32 b[3]; } V_7FC8;
/* Sets the two curve tangents of key `key`. */
void func_003AD928(V_7FC8 *tween, s32 key, f32 tangent_a, f32 tangent_b) {
    tween->a[key] = tangent_a; tween->b[key] = tangent_b;
}
/* localdecomp:end func_003AD928 */

/* localdecomp:start func_003AD940 */
/* Sets how many keys a tween has. */
void func_003AD940(void *tween, s32 count) {
    *(s32 *)((u8 *)tween + 0x84) = count;
}
/* localdecomp:end func_003AD940 */

/* localdecomp:start func_003AD948 */
/* Sets the tween's play direction (1 forwards, -1 backwards). If it is not running it starts
   from the matching end. */
void func_003AD948(u8 *tween, s32 direction) {
    *(s32 *)(tween + 0x1C) = direction;
    if (tween[0x28] == 0) {
        if (direction == 1) *(f32 *)(tween + 0x18) = 0.0f;
        else *(f32 *)(tween + 0x18) = 1.0f;
        tween[0x28] = 1;
    }
}
/* localdecomp:end func_003AD948 */

/* localdecomp:start func_003AD988 */
/* Sets the tween's mode word at +0x20 (the callers here pass 0). */
void func_003AD988(void *tween, s32 mode) {
    *(s32 *)((u8 *)tween + 0x20) = mode;
}
/* localdecomp:end func_003AD988 */

/* localdecomp:start func_003AD990 */
/* Sets how far a tween's time advances per step. */
void func_003AD990(void *tween, f32 speed) {
    *(f32 *)((u8 *)tween + 0x24) = speed;
}
/* localdecomp:end func_003AD990 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003AD998);

/* Candidate for func_003AD9C0 (boot_elf, PAL retail).
   The two globals are declared with an incomplete array type: the compiler
   only puts a symbol in the small data section (and reaches it through $gp)
   when its size is known and small, so an array of unknown size is addressed
   with %hi/%lo, as retail does. */

/* localdecomp:start func_003AD9C0 */
extern s32 D_001D8118[];
extern s32 D_001D8100[];

/* Constructor of a weapon HUD panel (ammo, bolts and quick select): constructs all of its
   widgets, tweens and the two interpolators. */
u8 *func_003AD9C0(u8 *panel) {
    u8 *q;
    u8 *a, *b, *c;
    s32 i;
    func_003AB5D0(panel);
    func_003AB5D0(panel + 0x3C);
    func_003AB5D0(panel + 0x78);
    func_003ABD70(panel + 0xD0);
    func_003ABAF0(panel + 0x110);
    func_003AB5D0(panel + 0x140);
    func_003AB5D0(panel + 0x17C);
    func_003ABD70(panel + 0x1D0);
    func_003ABAF0(panel + 0x210);
    func_003AB5D0(panel + 0x244);
    func_003AB5D0(panel + 0x280);
    q = panel + 0x2BC;
    for (i = 7; i != -1; i--) { func_003AB5D0(q); q += 0x3C; }
    func_003AB5D0(panel + 0x49C);
    func_003AB5D0(panel + 0x4D8);
    func_003AB5D0(panel + 0x514);
    func_003AB5D0(panel + 0x550);
    func_003AB5D0(panel + 0x58C);
    func_003ABAF0(panel + 0x5C8);
    func_003ABAF0(panel + 0x5F8);
    func_003AB5D0(panel + 0x628);
    q = panel + 0x664;
    for (i = 7; i != -1; i--) { func_003ABAF0(q); q += 0x30; }
    func_003AD7A8(panel + 0x7E8);
    func_003AD7A8(panel + 0x870);
    func_003AD7A8(panel + 0x8F8);
    func_003AD7A8(panel + 0x980);
    func_003AD7A8(panel + 0xA08);
    func_003AD7A8(panel + 0xA90);
    func_003AAF20(panel + 0xB18);
    *(u8 **)(panel + 0xB18) = (u8 *)D_001D8118;
    func_003AAF20(panel + 0xB1C);
    *(u8 **)(panel + 0xB1C) = (u8 *)D_001D8100;
    return panel;
}
/* localdecomp:end func_003AD9C0 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003ADB88);
