#include "common.h"

/* declared by functions of L32_003B5828.c, which this file was cut from */
extern void func_L01_004450F0(void *, s32, s32);
extern void func_L32_003B7190(void *, void *);
s32 func_003A52A0(s32, s32, void *);
void func_L01_004450F0(void *, s32, s32);

/* localdecomp:start func_L32_003B7190 */
#include "vu0.h"

extern void func_003C4DA8(void *, void *, void *, void *);
extern void func_L30_003A2C68(void *, s32);
extern void func_003C2F58(void *, s32, void *);
extern s32 func_003A52A0(s32, s32, void *);
extern s32 func_L32_003B6618(void *);
extern s32 func_L01_003303B8(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                              s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
__asm__(".extern D_L32_001DEE1C, 4");
extern f32 D_L32_001DEE1C;
__asm__(".extern D_L32_001DEE38, 4");
extern f32 D_L32_001DEE38;

/* Carries the platform's enemies, and their paths, along by this frame's movement (in state 1
   they are destroyed instead), then makes explosions and kicks the platform vertically as it
   crosses its x marks. */
void func_L32_003B7190(void *moby_ptr, void *previous_pos_ptr) {
    u8 *moby = (u8 *)moby_ptr;
    f32 *previous_pos = (f32 *)previous_pos_ptr;
    u8 *pvars = *(u8 **)(moby + 0x68);
    vu0_v4 delta;
    vu0_v4 v;
    vu0_v4 w;
    u8 **carried;
    f32 *marks;
    s32 i;
    s32 j;
    s32 point;

    vec_sub_ab(&delta, moby + 0x10, previous_pos);
    func_003C4DA8(pvars + 0x30, &delta, moby + 0xF0, moby + 0xF0);
    if (moby[0x20] != 1) {
        carried = (u8 **)(pvars + 0x150);
        for (i = 0; i < 48; i++) {
            if (carried[i] != 0 && carried[i][0x20] >= 0xFD) {
                carried[i] = 0;
            }
        }
        for (i = 0; i < 48; i++) {
            if (carried[i] != 0) {
                u8 *s = *(u8 **)(carried[i] + 0x68);
                if (s != 0) {
                    f32 *x = (f32 *)(s + 0x80);
                    f32 *z = (f32 *)(s + 0x100);
                    for (j = 0; j < 32; j++) {
                        x[j] += delta.x;
                        z[j] += delta.z;
                    }
                    vec_add_ba(s + 0x30, s + 0x30, &delta);
                    vec_add_ab(s + 0x10, s + 0x10, &delta);
                    vec_add_ba(carried[i] + 0x10, carried[i] + 0x10, &delta);
                }
            }
        }
    } else {
        carried = (u8 **)(pvars + 0x150);
        for (i = 0; i < 48; i++) {
            if (carried[i] != 0) {
                func_L30_003A2C68(carried[i], 0x42);
                carried[i] = 0;
            }
        }
    }
    *(f32 *)(pvars + 0x254) += D_L32_001DEE1C;
    if (*(f32 *)(pvars + 0x254) > 1.0f) {
        point = func_L32_003B6618(moby);
        *(f32 *)(pvars + 0x254) -= 1.0f;
        if (point >= 0) {
            func_003C2F58(moby, point % 8 + 2, &w);
            w.y += D_L32_001DEE38;
        }
    }
    marks = (f32 *)(pvars + 0xB0);
    for (i = 0; i < 16; i++) {
        if (previous_pos[0] < marks[i] && marks[i] <= *(f32 *)(moby + 0x10)) {
            f32 *add = (f32 *)(pvars + 0xF0);
            *(f32 *)(pvars + 0x148) += add[i];
            if (i < 8) {
                func_003C2F58(moby, i + 2, &v);
                func_L01_003303B8(&v, 0, 0x19, 0x14, 0x14, 0x14, 0x2D, 1, 0.9f, 0.0f, 0.0f, 2.0f, 1, 1, 0, 0, 1, 1,
                                  0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF,
                                  0x280000FF, 0x3064FF, 0);
                func_003A52A0(1, 0, moby);
            }
        }
    }
    if (previous_pos[0] < *(f32 *)(pvars + 0x238) && *(f32 *)(pvars + 0x238) <= *(f32 *)(moby + 0x10)) {
        func_003C2F58(moby, 1, &v);
        func_L01_003303B8(&v, 0, 0x19, 0x14, 0x14, 0x14, 0x2D, 1, 0.9f, 0.0f, 0.0f, 2.0f, 1, 1, 0, 0, 1, 1,
                          0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF,
                          0x280000FF, 0x3064FF, 0);
        func_003A52A0(1, 0, moby);
    }
}
/* localdecomp:end func_L32_003B7190 */

/* localdecomp:start func_L32_003B7610 */
#include "vu0.h"
typedef struct {
    s32 count;
    s32 end;
    s32 start;
    s32 id;
    u8 pad[0x200];
} E_003B7610;

typedef struct {
    u8 pad0[0x80];
    E_003B7610 e[4];
    s32 slot[4];
    s32 f8D0;
    s32 f8D4;
    f32 f8D8;
    f32 f8DC;
    f32 f8E0;
    f32 f8E4;
    s32 f8E8;
    f32 f8EC;
    f32 f8F0;
} V_003B7610;

extern void *func_L31_0034E0F0(void *, s32, s32, s32, s32);
extern void func_L01_004AA7E8(void *, s32);
extern s32 func_L01_004561B8(void *);
extern void func_L32_003B7BE8(u8 *);
extern void func_L01_004450F0(void *, s32, s32);
extern s32 func_00382380(void *, s32, s32);
extern s32 func_L01_00456250(void *);
extern u8 *func_L32_003B8390(u8 *, f32, f32);
extern s32 func_L01_0044E1B8(void *, f32);
extern void func_0038D000(void *, void *, void *);
extern f32 func_003C4088(f32, f32, f32);
extern s32 func_L32_0039FE78(void *, void *, s32, f32 *, f32 *);
extern void func_L32_003B81F0(u8 *, s32);
extern s32 func_003A52A0(s32, s32, void *);
extern f32 func_L01_004395E0(void *);
extern void func_003C3A10(void *, s32, s32, s32);
extern void func_L32_003B7AB0(u8 *);
extern u8 D_001A4C60[];
extern s32 D_L32_001DEF70;
__asm__(".extern D_L32_001DEF70, 4");
extern f32 D_L32_001DEF74;
__asm__(".extern D_L32_001DEF74, 4");
extern f32 D_L32_001DEF78;
__asm__(".extern D_L32_001DEF78, 4");
extern f32 D_L32_001DEF7C;
__asm__(".extern D_L32_001DEF7C, 4");
extern f32 D_L32_001DEF80;
__asm__(".extern D_L32_001DEF80, 4");
extern f32 D_L32_001DEF84;
__asm__(".extern D_L32_001DEF84, 4");

/* Update of a vid-comic enemy spawner. While the hero is inside its cuboid it runs a repeating
   timeline of up to four waves, spawning enemies along each wave's paths into a flock and
   playing its opening animation; state 0x42 is its destruction. */
void func_L32_003B7610(u8 *moby) {
    V_003B7610 *pvars = *(V_003B7610 **)(moby + 0x68);
    f32 spawn_pos[4] __attribute__((aligned(16)));
    f32 param_low;
    f32 param_high;
    s32 cycle_frame;
    s32 wave_active;
    s32 i;
    s32 j;
    f32 t;
    f32 f;

    switch (moby[0x20]) {
    case 0x42:
        if (func_L01_004561B8(moby)) {
            func_L01_003303B8(moby + 0x10, 0, 25, 20, 20, 20, 45, 1, 0.9f, 0.0f, 0.0f, 2.0f,
                              1, 1, 0, 0, 1, 1, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            func_L31_0034E0F0(moby + 0x10, 3, 10, 0, 0xF0);
            *(s32 *)(moby + 0x98) = 0;
            *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x41) & 0xEFFF;
            func_L01_004AA7E8(moby, 1);
        }
        break;
    case 0:
        func_L32_003B7BE8(moby);
        func_L01_004450F0(moby, 1, -1);
        break;
    case 1:
        pvars->f8E8++;
        cycle_frame = pvars->f8E8 % pvars->f8D4;
        wave_active = 0;
        if (func_00382380(D_001A4C60, pvars->f8D0, 0) != 0 && func_L01_00456250(moby) == 0) {
            for (i = 0; i < 4; i++) {
                if (pvars->e[i].id != -1 && pvars->e[i].start <= cycle_frame && cycle_frame <= pvars->e[i].end) {
                    s32 *slots = pvars->slot;
                    s32 *slot = &slots[i];
                    if (*slot == 0) {
                        *slot = (s32)func_L32_003B8390(moby + 0x10, pvars->f8EC, pvars->f8F0);
                    }
                    if (func_L01_0044E1B8(moby, D_L32_001DEF80)) {
                        f32 *pv = spawn_pos;
                        t = (f32)(cycle_frame - pvars->e[i].start) / (f32)(pvars->e[i].end - pvars->e[i].start);
                        qzero(spawn_pos);
                        spawn_pos[2] = D_L32_001DEF84;
                        func_0038D000(pv, pv, moby + 0xC0);
                        vec_add_ab(spawn_pos, spawn_pos, moby + 0x10);
                        param_high = func_003C4088(pvars->f8DC, pvars->f8D8, t);
                        param_low = func_003C4088(pvars->f8E4, pvars->f8E0, t);
                        for (j = 0; j < pvars->e[i].count; j++) {
                            s32 r = func_L32_0039FE78(spawn_pos, &pvars->e[i], 1, &param_low, &param_high);
                            if (slots[i] != 0) {
                                func_L32_003B81F0((u8 *)slots[i], r);
                            }
                        }
                        func_003A52A0(0, 0, moby);
                    }
                    wave_active = 1;
                } else {
                    s32 *slots = pvars->slot;
                    s32 *slot = &slots[i];
                    if (*slot != 0) {
                        *(s32 *)(*(u8 **)((u8 *)*slot + 0x68) + 0x88) = 0;
                        *slot = 0;
                    }
                }
            }
        } else {
            pvars->f8E8 = 0;
        }
        if (wave_active) {
            if (moby[0x43] != 1 || D_L32_001DEF74 <= func_L01_004395E0(moby)) {
                func_003C3A10(moby, 1, (s32)D_L32_001DEF7C, (D_L32_001DEF70 * 5 + 2) / 6);
            }
            f = D_L32_001DEF78;
        } else {
            if (moby[0x43] != 0) {
                func_003C3A10(moby, 0, 0, (D_L32_001DEF70 * 5 + 2) / 6);
            }
            f = 1.0f;
        }
        *(f32 *)(moby + 0x48) = f;
        break;
    }
    func_L32_003B7AB0(moby);
}
/* localdecomp:end func_L32_003B7610 */
