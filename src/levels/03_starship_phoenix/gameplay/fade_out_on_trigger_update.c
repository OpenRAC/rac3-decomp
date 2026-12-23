#include "common.h"

/* localdecomp:start func_L03_00399278 */
extern f32 D_001DE350_sda; __asm__(".extern D_001DE350_sda, 4");
extern s32 func_L01_00456250(void *);
extern void func_L01_004450F0(u8 *, s32, s32);
extern void func_L01_004AA7E8(void *, s32);
/* Update of a moby that fades away when triggered: once faded out it loses collision, is hidden
   and its sounds stop. */
void func_L03_00399278(u8 *moby)
{
    s32 state = moby[0x20];
    f32 *opacity = *(f32 **)(moby + 0x68);
    f32 next_opacity;
    switch (state) {
    case 0:
        *(u16 *)(moby + 0x34) |= 0x2000;
        *opacity = 1.0f;
        func_L01_004450F0(moby, 1, -1);
        break;
    case 1:
        if (func_L01_00456250(moby)) {
            func_L01_004450F0(moby, 2, -1);
        }
        break;
    case 2:
        moby[0x23] = (s32)(*opacity * 128.0f);
        next_opacity = *opacity - D_001DE350_sda * 1.2f;
        *opacity = next_opacity;
        if (next_opacity <= 0.0f) {
            *opacity = 0.0f;
            *(s32 *)(moby + 0x98) = 0;
            *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x41) & 0xEFFF;
            func_L01_004AA7E8(moby, 1);
            func_L01_004450F0(moby, 3, -1);
        }
        break;
    }
}
/* localdecomp:end func_L03_00399278 */

/* localdecomp:start func_L03_003993A0 */
#include "vu0.h"
typedef struct {
    u8 pad0[0x40];
    f32 f40;
    f32 f44;
    u8 f48[0x5C - 0x48];
    s32 i5C;
    s32 i60;
    u8 pad64[0x70 - 0x64];
    f32 f70;
    f32 f74;
    s16 h78;
    s16 h7A;
    u8 pad7C[4];
    u8 b80;
    u8 b81;
} S_003993A0;
typedef struct { u8 pad0[0x10]; vu0_v4 pos; u8 b20; u8 pad21[0x47]; S_003993A0 *p68; u8 pad6C[0x95 - 0x6C]; u8 b95; } A_003993A0;
extern void func_L03_00399868(u8 *);
extern void func_003C41A0(f32 *, void *, f32, f32, f32, f32);
extern void func_003A4F28(s32);
extern s32 func_L01_004AAC98(s32, s32, u8 *, s32);
extern void func_L01_004450F0(u8 *, s32, s32);
extern void func_L03_00399D30(void *);
extern void func_L03_0039A118(void *);
extern s32 func_0038CB00(void *);
extern void func_L03_003998E8(void *);
extern s32 func_00382498(s32, s32);
extern void func_L03_00399F38(void *);
extern void func_L01_004048D0(void *, u8 *);
extern void func_L03_0039A1F8(void *);
extern f32 func_0038DAB8(f32, f32);
extern s32 func_L03_00399BD8(u8 *, s32);
extern f32 func_0038DB48(f32);
extern f32 func_0038D0B0(f32);
extern f32 func_0038D098(f32);
extern f32 func_003824E0(f32, f32);
extern void func_L03_0039A780(void *);

/* Update of an enemy spawner platform: it sinks into the floor, is loaded, rises with the new
   enemies and shows electric arcs and flashes. */
void func_L03_003993A0(u8 *moby_bytes) {
    A_003993A0 *moby = (A_003993A0 *)moby_bytes;
    S_003993A0 *pvars;
    func_L03_00399868(moby_bytes);
    pvars = moby->p68;
    /* Byte 0x95 moves the platform (lower, load, rise); byte 0x20 below drives the effects. */
    switch (moby->b95) {
    case 1:
        break;
    case 2:
        func_003C41A0((f32 *)(moby_bytes + 0x18), pvars->f48, pvars->f44, 0.0032000002f, 0.0032000002f, 0.16000001f);
        if (*(f32 *)(moby_bytes + 0x18) <= pvars->f44) {
            func_003A4F28(pvars->i5C);
            pvars->b80 = 0;
            pvars->h78 = 100;
            pvars->i60 = func_L01_004AAC98(1, 4, moby_bytes, 0x18EC);
            func_L01_004450F0(moby_bytes, 1, 3);
        }
        break;
    case 3:
        func_L03_00399D30(moby_bytes);
        if (pvars->h78 < 0 && (pvars->h78 % 4) == 0) func_L03_0039A118(moby_bytes);
        if (func_0038CB00(&pvars->h78)) {
            func_L03_003998E8(moby_bytes);
            pvars->b81 = 0;
            pvars->h78 = 100;
            pvars->h7A = ((func_00382498(-3, 3) + 20) * 5 + 2) / 6;
            pvars->i5C = func_L01_004AAC98(0, 4, moby_bytes, 0x18EC);
            func_L01_004450F0(moby_bytes, 2, 4);
        }
        break;
    case 4: {
        int finished = 1;
        func_0038CB00(&pvars->h78);
        if (pvars->h78 > 0) {
            func_L03_00399F38(moby_bytes);
            finished = 0;
        }
        if (*(f32 *)(moby_bytes + 0x18) < pvars->f40) {
            func_003C41A0((f32 *)(moby_bytes + 0x18), pvars->f48, pvars->f40, 0.00040000002f, 0.00040000002f, 0.080000006f);
            finished = 0;
        }
        if (finished) {
            func_003A4F28(pvars->i60);
            pvars->i60 = -1;
            func_003A4F28(pvars->i5C);
            func_L01_004450F0(moby_bytes, 0, 1);
        }
        break;
    }
    }
    switch (moby->b20) {
    case 0:
        break;
    case 1:
        func_L01_004048D0(func_L03_0039A1F8, moby_bytes);
        break;
    case 2:
        pvars->f74 = func_0038DAB8(pvars->f74, 0.06283186f);
        func_L01_004048D0(func_L03_0039A1F8, moby_bytes);
        if (func_0038CB00(&pvars->h7A)) {
            func_L03_00399BD8(&pvars->b80, 4);
            if (pvars->b80 == 15) {
                pvars->h7A = ((func_00382498(-3, 3) + 20) * 5 + 2) / 6;
                func_L01_004450F0(moby_bytes, 3, -1);
            } else {
                pvars->h7A = ((func_00382498(-3, 3) + 20) * 5 + 2) / 6;
            }
        }
        break;
    case 3:
        pvars->f74 = func_0038DAB8(pvars->f74, 0.06283186f);
        func_L01_004048D0(func_L03_0039A1F8, moby_bytes);
        if (func_0038CB00(&pvars->h7A)) {
            s32 r = func_L03_00399BD8(&pvars->b81, 4);
            if (r != -1) {
                vu0_v4 position;
                vu0_v4 point;
                vu0_v4 offset;
                f32 angle = func_0038DB48(pvars->f74 + (f32)r * 1.5707964f);
                position = moby->pos;
                *(vu0_q *)&offset = 0;
                position.z += 1.7f;
                offset.x = pvars->f70 * func_0038D0B0(angle);
                offset.y = pvars->f70 * func_0038D098(angle);
                point = offset;
                vec_add_ab(&point, &position, &point);
                point.z = func_003824E0(pvars->f44, position.z);
                func_L03_0039A780(&point);
            }
            if (pvars->b81 == 15) {
                pvars->h7A = ((func_00382498(-3, 3) + 30) * 5 + 2) / 6;
                func_L01_004450F0(moby_bytes, 4, -1);
            } else {
                pvars->h7A = ((func_00382498(-3, 3) + 20) * 5 + 2) / 6;
            }
        }
        break;
    case 4:
        func_L01_004048D0(func_L03_0039A1F8, moby_bytes);
        if (func_0038CB00(&pvars->h7A)) {
            vu0_v4 position;
            position = moby->pos;
            position.z += 1.7f;
            func_L03_0039A780(&position);
            func_003A4F28(pvars->i60);
            pvars->i60 = -1;
            func_L01_004450F0(moby_bytes, 0, -1);
        }
        break;
    }
}
/* localdecomp:end func_L03_003993A0 */

/* localdecomp:start func_L03_00399868 */
extern f32 func_00382538(void);
extern void func_L01_003F5E88(u8 *);
extern void func_L01_004450F0(u8 *, s32, s32);

/* First-frame setup of a spawner: stores its raised height and the lowered one 6.8 units below
   and picks a random effect angle. */
void func_L03_00399868(u8 *moby)
{
    u8 *pvars;

    if (moby[0x95] == 0) {
        pvars = *(u8 **)(moby + 0x68);
        *(f32 *)(pvars + 0x40) = *(f32 *)(moby + 0x18);
        *(f32 *)(pvars + 0x44) = *(f32 *)(moby + 0x18) - 6.8f;
        *(f32 *)(pvars + 0x74) = func_00382538();
        pvars[0x7F] = 15;
        func_L01_003F5E88(moby);
        func_L01_004450F0(moby, 0, 1);
    }
}
/* localdecomp:end func_L03_00399868 */

/* localdecomp:start func_L03_003998E8 */
#include "vu0.h"
typedef struct { u8 pad0[4]; s32 i4; u8 pad8[0x18 - 8]; s16 h18; u8 pad1A[3]; u8 b1D; } T_003998E8;
typedef struct { u8 pad0[0x64]; s32 idx[3]; f32 f70; u8 pad74[0x7C - 0x74]; u8 cnt[3]; } S_003998E8;
typedef struct { u8 pad0[0x10]; vu0_v4 pos; u8 pad20[0x48]; S_003998E8 *p68; u8 pad6C[0xF8 - 0x6C]; f32 fF8; } A_003998E8;
extern u16 *D_L03_0021C620[];
extern u8 *D_L03_001DF99C;
__asm__(".extern D_L03_001DF99C, 16");
extern s32 D_L03_001DF9D8;
extern T_003998E8 *func_L03_0032F6A8(void *);
extern void func_L03_0032F6F8(s32, void *);

/* Places the loaded enemies on the spawner in growing rings and activates them. */
void func_L03_003998E8(void *moby_arg) {
    A_003998E8 *moby = moby_arg;
    S_003998E8 *pvars = moby->p68;
    int type;
    int in_ring = 0;
    int ring_size = 1;
    f32 radius = 0.0f;
    f32 angle_step = 1.0f;
    f32 angle = radius;
    for (type = 0; type < 3; type++) {
        s16 *entry;
        if (pvars->cnt[type] == 0) continue;
        entry = (s16 *)D_L03_0021C620[pvars->idx[type]];
        while ((pvars->idx[type] & 0xFF) != 0xFF && D_L03_001DF9D8 >= pvars->idx[type] && entry != 0 &&
               (entry[-1] >= 0 || entry == (s16 *)D_L03_0021C620[pvars->idx[type]])) {
            u8 *enemy = D_L03_001DF99C + ((*(u16 *)entry & 0x7FFF) << 8);
            if (enemy == 0) break;
            if (enemy[0x20] == 1) {
                T_003998E8 *record = func_L03_0032F6A8(enemy);
                f32 offset[4];
                record->h18 = func_00382498(-25, 25) + 100;
                record->b1D = type;
                enemy[0x23] = 0;
                qzero(offset);
                if (radius != 0.0f) {
                    offset[0] = radius * func_0038D0B0(angle);
                    offset[1] = radius * func_0038D098(angle);
                }
                vec_add_ab(enemy + 0x10, &moby->pos, offset);
                in_ring++;
                func_L03_0032F6F8(record->i4, enemy);
                *(f32 *)(enemy + 0xF8) = moby->fF8;
                if (in_ring >= ring_size) {
                    ring_size += 3;
                    angle_step = 1.0f / (f32)ring_size;
                    in_ring = 0;
                    radius = radius + 1.05f;
                } else {
                    angle = func_0038DAB8(angle, angle_step * 6.2831855f);
                }
                pvars->cnt[type]--;
            }
            if (pvars->cnt[type] == 0) break;
            entry++;
        }
    }
    pvars->f70 = radius + 0.6f;
    if (in_ring == 0) pvars->f70 = pvars->f70 - 1.05f;
}
/* localdecomp:end func_L03_003998E8 */

/* localdecomp:start func_L03_00399BD8 */
extern s32 func_00382498(s32, s32);

/* Sets a random one of the clear bits among the low n of the mask and returns its number, or -1
   if all are set. */
s32 func_L03_00399BD8(u8 *mask, s32 bits) {
    s32 i;
    s32 first;
    s32 bit;

    first = func_00382498(0, bits - 1);
    for (i = 0; i < bits; i++) {
        bit = (first + i) % bits;
        if ((((*mask >> bit) ^ 1) & 1)) {
            *mask |= 1 << bit;
            return bit;
        }
    }
    return -1;
}
/* localdecomp:end func_L03_00399BD8 */

/* localdecomp:start func_L03_00399C68 */
extern s32 func_L01_004AAC98(s32, s32, u8 *, s32);
extern void func_L01_004450F0(u8 *, s32, s32);

/* Loads an idle spawner with the given numbers of the three enemy types and starts its cycle. */
void func_L03_00399C68(u8 *spawner, s32 count_a, s32 count_b, s32 count_c)
{
    if (spawner[0x95] == 1) {
        u8 *pvars = *(u8 **)(spawner + 0x68);
        pvars[0x7C] = count_a;
        pvars[0x7D] = count_b;
        pvars[0x7E] = count_c;
        *(s32 *)(pvars + 0x5C) = func_L01_004AAC98(0, 4, spawner, 0x18EC);
        func_L01_004450F0(spawner, 0, 2);
    }
}
/* localdecomp:end func_L03_00399C68 */

/* localdecomp:start func_L03_00399CE0 */
/* Puts an initialized spawner back to its raised, idle state. */
void func_L03_00399CE0(u8 *spawner) {
    if (spawner[0x95] != 0) {
        u8 *pvars = *(u8 **)(spawner + 0x68);
        *(f32 *)(spawner + 0x18) = *(f32 *)(pvars + 0x40);
        pvars[0x7F] = 15;
        func_L01_004450F0(spawner, 0, 1);
    }
}
/* localdecomp:end func_L03_00399CE0 */
