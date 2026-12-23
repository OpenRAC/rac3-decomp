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

/* declared by functions of L01_003B2F80.c, which this file was cut from */
extern Fn_003B52B0 *func_L01_00326D78(s32);

/* localdecomp:start func_L01_003B7568 */
typedef void (*Fn_003B7568)(u8 *, s32);

extern Fn_003B7568 *func_L01_00326D78(s32);
extern u8 *func_L01_003B64F0(u8 *, f32, f32, s32 *);
extern u8 *func_L01_003B6AB0(u8 *a0, s32 *a1, s32 a2, s32 a3, Fn_003B7568 *cb);
extern s32 func_L01_003B69E0(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4);
extern void func_L01_003B69A0_003B7568(void *a, void *b, u8 *o);
extern void func_L01_003B6A80(void *a, char *b, char *c);
extern s32 func_L01_003B6B68_003B7568(u8 *a0, u8 *a1, f32 f, s32 a2, s32 a3, s32 a4);
extern u8 *D_L01_001E001C_003B7568;
extern s32 D_L01_001E0058_003B7568;
extern u16 *D_L01_0021DE20[];

/* Returns the moby at an index of the level's moby array. */
static __inline__ u8 *moby_003B7568(s32 index) {
    return D_L01_001E001C_003B7568 + (index << 8);
}

/* Spawns up to count class 0x1AB4 mobys, each with a two-eyed Tyhrranoid (0x16E4) when a point
   is free and four one-eyed ones (0x16BD), and links them to it. */
void func_L01_003B7568(u8 *self, u8 *spawner, s32 count, f32 f) {
    s32 group;
    s32 i;
    Fn_003B7568 *iface;
    Fn_003B7568 *rider_iface;
    f32 clearance;
    f32 rider_clearance;
    s32 set_index;
    s32 rider_set_index;
    u8 *group_slots;

    iface = func_L01_00326D78(0x1AB4);
    if (iface[1] != 0) {
        clearance = ((f32 (*)(void))iface[1])();
    } else {
        clearance = 0.0f;
    }
    rider_clearance = 0.0f;
    rider_iface = func_L01_00326D78(0x16E4);
    if (rider_iface != 0 && rider_iface[1] != 0) {
        rider_clearance = ((f32 (*)(void))rider_iface[1])();
    }
    group = 0xFF;
    i = 0;
    group_slots = spawner + 0xF0;
    for (; i < count; i++) {
        u8 *point;
        s32 slot;
        u8 *moby;
        u8 *rider;
        s32 troop_group;

        point = func_L01_003B64F0(spawner, f, clearance, &set_index);
        if (point == 0) {
            *(s32 *)(spawner + 0x24) = 1;
            break;
        }
        if (set_index < 0) {
            slot = *(s32 *)(spawner + 0x124);
        } else {
            slot = *(s32 *)(group_slots + (set_index << 2));
        }
        moby = func_L01_003B6AB0(self, (s32 *)spawner, (s32)point, 0x1AB4, iface);
        if (moby == 0) {
            return;
        }
        *(s32 *)(spawner + 0x118) = (moby - D_L01_001E001C_003B7568) >> 8;
        if ((*(s32 *)(spawner + 0x28) != 0 && count >= 2) || slot >= 0) {
            group = func_L01_003B69E0((s32)self, (s32)spawner, (s32)moby, group, slot);
        }
        rider = 0;
        point = func_L01_003B64F0(spawner, 0.0f, rider_clearance, &rider_set_index);
        if (point != 0) {
            if (rider_set_index < 0) {
                slot = *(s32 *)(spawner + 0x124);
            } else {
                slot = *(s32 *)(group_slots + (rider_set_index << 2));
            }
            rider = func_L01_003B6AB0(self, (s32 *)spawner, (s32)point, 0x16E4, rider_iface);
            if (rider != 0) {
                if ((*(s32 *)(spawner + 0x28) != 0 && count >= 2) || slot >= 0) {
                    group = func_L01_003B69E0((s32)self, (s32)spawner, (s32)rider, group, slot);
                }
                func_L01_003B69A0_003B7568(self, spawner, rider);
            }
        }
        troop_group = func_L01_003B6B68_003B7568(self, spawner, 0.0f, 0x16BD, 4, 0);
        func_L01_003B69A0_003B7568(self, spawner, moby);
        ((void (*)(u8 *, u8 *, s32))iface[6])(moby, rider, troop_group);
        if (*(s32 *)(spawner + 0x120) != 0) {
            if (rider != 0) {
                ((void (*)(void *, u8 *, u8 *, s32, s32))func_L01_003B6A80)(self, spawner, rider, 0, 0);
            }
            if (troop_group != -1) {
                u16 *entry;
                for (entry = D_L01_0021DE20[troop_group]; (troop_group & 0xFF) != 0xFF && troop_group <= D_L01_001E0058_003B7568 && entry != 0 && ((s16)entry[-1] >= 0 || entry == D_L01_0021DE20[troop_group]); entry++) {
                    moby = moby_003B7568(*entry & 0x7FFF);
                    if (moby == 0) break;
                    ((void (*)(void *, u8 *, u8 *, s32, s32))func_L01_003B6A80)(self, spawner, moby, 0, 0);
                }
            }
        }
    }
}
/* localdecomp:end func_L01_003B7568 */
