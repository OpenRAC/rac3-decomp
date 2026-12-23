#include "common.h"

typedef struct {
    u8 pad[0x34];
    u16 h34;
    u8 pad36[0x32];
    s32 *w68;
} Moby_003B3CC0;
typedef struct {
    u8 pad0[0x10];
    s32 w10;
    u8 pad14[0x1C - 0x14];
    s32 w1C;
    u8 pad20[0x30 - 0x20];
    s32 w30;
} S_3B4CC0b;
typedef struct {
    u8 pad0[0x68];
    S_3B4CC0b *p68;
} S_3B4CC0;
typedef int u128_3B5048 __attribute__((mode(TI)));
typedef struct { u8 p0[0x10]; s32 w10; u8 p14[0x30]; u16 h44; } C_3B5048;
typedef struct { u8 p0[0x81]; u8 b81; u16 h82; } V_3B5048;
typedef struct {
    u8 p0[0x10]; u128_3B5048 pos; u8 b20; u8 b21; u8 p22[2]; C_3B5048 *w24; u8 p28[8];
    u8 b30; u8 b31; u16 h32; u16 h34; u8 p36[0x32]; V_3B5048 *w68; u8 p6C[0x13]; u8 b7F; u8 p80[0x15]; u8 b95;
    u8 p96[2]; s32 w98; u8 p9C[0x24]; u8 vC0[0x30]; u128_3B5048 vF0;
} M_3B5048;
typedef struct { f32 f0; s16 h4; } A_3B5048;
typedef struct { s16 h0; s16 h2; u8 b4; u8 b5; u8 b6; u8 p7[0x13]; u8 b1A; u8 p1B[0x1D]; s16 h38; } B_3B5048;
typedef struct { u8 p0[8]; void *w8; } E_3B5048;
typedef struct Obj_003B51A0 {
    u8 pad[0x24];
    s32 w24;
    u8 pad28[0x3C];
    void (*fn64)(struct Obj_003B51A0 *);
} Obj_003B51A0;
typedef void (*Fn_003B52B0)(u8 *, s32);

extern void func_L01_004450F0(s32, s32, s32);
extern u8 *D_L01_001E001C;
extern void func_L01_003B3368(u8 *a0);
extern u8 *func_L01_003B3430(u8 *a0);
extern u8 *D_L01_001E0100[];
extern void func_L01_004F50C8(u8 *, u8 *, s32, s32);
extern void func_L01_003EE650(s32);
extern s32 func_L01_003B3548(u8 *);

/* localdecomp:start func_L01_003B6848 */
extern void func_0038D308(void *, void *);
extern E_3B5048 *func_L01_00449050(M_3B5048 *);
extern void func_003C3938(M_3B5048 *, s32, s32);
extern A_3B5048 *func_00382348(M_3B5048 *);
extern void func_L01_00326AF0(M_3B5048 *, A_3B5048 *);
extern B_3B5048 *func_L01_00448FF0(M_3B5048 *);
extern void func_L01_0043B9E8(M_3B5048 *, s32, s32, s32);

/* Resets a pooled moby for reuse: copies the placement from source (if given), links it to its
   owner, restores visibility, collision class, animation, health and tint, and enters state 0. */
void func_L01_003B6848(void *owner, M_3B5048 *moby, M_3B5048 *source) {
    C_3B5048 *moby_class;
    A_3B5048 *health_record;
    B_3B5048 *tint_record;
    moby->b7F = 0;
    if (owner != 0) {
        moby->b21 = 255;
    }
    if (source != 0) {
        V_3B5048 *source_vars = source->w68;
        moby->b30 = source_vars->b81;
        moby->h32 = source_vars->h82;
        moby->pos = source->pos;
        moby->vF0 = source->vF0;
        func_0038D308(moby->vC0, &moby->vF0);
    }
    func_L01_00449050(moby)->w8 = owner;
    moby->b20 = 0;
    moby->h34 &= ~2;
    moby_class = moby->w24;
    moby->b95 = 0;
    if (moby_class != 0) {
        moby->h34 &= ~0x45;
        moby->h34 |= moby_class->h44 & 0x1000;
        moby->w98 = moby_class->w10;
        moby->b31 = 1;
        func_003C3938(moby, 0, 0);
    }
    health_record = func_00382348(moby);
    if (health_record != 0) {
        if (source != 0) {
            func_L01_00326AF0(moby, health_record);
        }
        health_record->f0 = health_record->h4;
    }
    tint_record = func_L01_00448FF0(moby);
    if (tint_record != 0) {
        tint_record->b1A = 0;
        tint_record->h38 = 0;
        if (tint_record->h0 != 0) {
            tint_record->h0 = 0;
            func_L01_0043B9E8(moby, tint_record->b4, tint_record->b5, tint_record->b6);
            tint_record->h2 = 1;
        }
    }
}
/* localdecomp:end func_L01_003B6848 */

/* localdecomp:start func_L01_003B69A0 */

extern void func_003C7C38(Obj_003B51A0 *);

/* Runs a moby's update function once, then refreshes its bounds if it has a class. The first two
   arguments are unused. */
void func_L01_003B69A0(void *a, void *b, Obj_003B51A0 *moby) {
    moby->fn64(moby);
    if (moby->w24) func_003C7C38(moby);
}
/* localdecomp:end func_L01_003B69A0 */

/* localdecomp:start func_L01_003B69E0 */
extern s32 func_L01_003272A8(s32);
extern s32 func_L01_0043B618(s32);
extern void func_L01_003272F0(s32, u8);
extern s32 func_L01_0043B750(s32, s32);

/* Puts a spawned moby into a moby group and returns the group index, or 255 on failure. With a
   non-negative slot the group is shared through the controller's table; a group of 255 allocates
   a new one. */
s32 func_L01_003B69E0(s32 self, s32 spawner, s32 moby, s32 group, s32 slot) {
    s32 no_slot = 0;
    if (slot < 0) no_slot = 1;
    if (no_slot == 0) {
        group = func_L01_003272A8(slot);
    }
    if (group == 255) {
        group = func_L01_0043B618(moby);
        if (no_slot == 0) {
            func_L01_003272F0(slot, group);
        }
    } else if (func_L01_0043B750(group, moby) == 0) {
        group = 255;
    }
    return group;
}
/* localdecomp:end func_L01_003B69E0 */

/* localdecomp:start func_L01_003B6A80 */
extern void func_L01_004095C8(char *, char *, char *);
/* When the spawner's flag at +0x120 is 1, calls class 7721's interface with the new moby, its
   position and its angles (probably a spawn-in effect). */
void func_L01_003B6A80(void *self, char *spawner, char *moby) {
    if (*(int *)(spawner + 288) == 1) {
        func_L01_004095C8(moby, moby + 16, moby + 240);
    }
}
/* localdecomp:end func_L01_003B6A80 */

/* localdecomp:start func_L01_003B6AB0 */
extern void func_L01_003B6848(void *owner, M_3B5048 *m, M_3B5048 *src);

extern u8 *func_L01_00326A10(s32);

/* Takes a moby of the class from its pool, places it like the source moby and runs its class
   setup. Counts it if it has the spawned class and remembers the first such moby at +0x11C.
   Returns 0 if the pool is empty. */
u8 *func_L01_003B6AB0(u8 *self, s32 *spawner, s32 source, s32 class_id, Fn_003B52B0 *iface) {
    u8 *moby;

    moby = func_L01_00326A10(class_id);
    if (moby == 0) {
        return 0;
    }
    ((void (*)(u8 *, u8 *, s32))func_L01_003B6848)(self, moby, source);
    (*iface)(moby, source);
    if (class_id == spawner[0]) {
        spawner[48]++;
        if (spawner[71] == 0) {
            *(u8 **)&spawner[71] = moby;
        }
    }
    return moby;
}
/* localdecomp:end func_L01_003B6AB0 */
