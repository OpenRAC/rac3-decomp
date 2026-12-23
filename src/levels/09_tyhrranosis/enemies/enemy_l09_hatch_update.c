#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_09.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_09.h"
#include "names/levels/shared.h"

typedef struct {
    u8 pad[4];
    s32 (*f4)(void *);
    s32 (*f8)(void *);
} V_003CDA30;

typedef struct {
    s32 (*f0)(void *);
    u8 pad[4];
    s32 (*f8)(void *);
} HatchMemberMethods;

/* localdecomp:start func_L09_003CD520 */
extern u16 *moby_groups[];
extern u8 *moby_array;
__asm__(".extern D_L09_001E009C, 16");
extern u8 *D_L09_001E009C_sda;
extern s32 D_L09_001E00D8_sda;
extern u8 progress_flags[][16];
extern s32 moby_state_entered(void *);
extern void moby_set_state(void *, s32, s32);
extern HatchMemberMethods *class_vtable_get(s32, s32, s32);
extern s32 timer_tick(void *);
extern s32 point_in_cuboid(void *, s32, s32);
extern void moby_play_sound(s32, s32, void *);
extern f32 cosine_ease(f32, f32, f32);

/* Update of a hinged hatch that swings open, activates the mobys of a group and swings shut
   again once none that are still active remain in its cuboids. A linked moby is told whether the
   first cuboid is occupied. */
void enemy_l09_hatch_update(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    u8 first_clear;
    u8 all_clear;
    u16 *member;
    u8 *enemy;
    HatchMemberMethods *methods;
    s32 t;

    switch (moby[0x20]) {
    case 0: {
        s32 t0;
        s32 level;
        u8 *q;
        *(s16 *)(moby + 0x32) = 200;
        moby[0x30] = 200;
        t0 = *(s32 *)(pvars + 4);
        if (t0 != -1) {
            q = D_L09_001E009C_sda + (t0 << 8);
            *(s16 *)(q + 0x32) = 200;
            q[0x30] = 200;
        }
        level = *(s32 *)0x1D545C;
        *(f32 *)(pvars + 0xC) = 0.01f;
        if ((progress_flags[level][moby[0xB0]] & 0x80) && *(s32 *)(pvars + 0x1C) != 0) {
            moby_set_state(moby, 3, -1);
        } else {
            moby_set_state(moby, 1, -1);
        }
        break;
    }
    case 1:
        if (moby_state_entered(moby) != 0) {
            *(f32 *)(moby + 0xF0) = -1.5707964f;
        }
        break;
    case 2:
        if (moby_state_entered(moby) != 0) {
            *(s32 *)(pvars + 8) = 100;
            moby_play_sound(0, 0, moby);
        }
        if (timer_tick(pvars + 8) != 0) {
            moby_set_state(moby, 3, -1);
        } else {
            *(f32 *)(moby + 0xF0) = cosine_ease(0.0f, -1.5707964f, (f32)*(s32 *)(pvars + 8) * *(f32 *)(pvars + 0xC));
        }
        break;
    case 3:
        first_clear = 1;
        all_clear = 1;
        if (moby_state_entered(moby) != 0) {
            *(s32 *)(moby + 0xF0) = 0;
            if (moby[0xBC] == 1) {
                HatchMemberMethods *wake_methods;
                u8 *woken;
                for (member = moby_groups[*(s32 *)(pvars + 0x10)];
                     (*(s32 *)(pvars + 0x10) & 0xFF) != 0xFF && *(s32 *)(pvars + 0x10) <= D_L09_001E00D8_sda && member != 0 &&
                     ((s16)member[-1] >= 0 || member == moby_groups[*(s32 *)(pvars + 0x10)]);
                     member++) {
                    woken = moby_array + ((*member & 0x7FFF) << 8);
                    if (woken == 0) {
                        break;
                    }
                    wake_methods = class_vtable_get(*(s16 *)(woken + 0xAA), 5, 0xC);
                    if (wake_methods != 0) {
                        if (wake_methods->f8(woken) != 0) {
                            wake_methods->f0(woken);
                        }
                    }
                }
            }
        }
        if (moby[0xBC] == 1) {
            for (member = moby_groups[*(s32 *)(pvars + 0x10)];
                 (*(s32 *)(pvars + 0x10) & 0xFF) != 0xFF && *(s32 *)(pvars + 0x10) <= D_L09_001E00D8_sda && member != 0 &&
                 ((s16)member[-1] >= 0 || member == moby_groups[*(s32 *)(pvars + 0x10)]);
                 member++) {
                enemy = moby_array + ((*member & 0x7FFF) << 8);
                if (enemy == 0) {
                    break;
                }
                methods = class_vtable_get(*(s16 *)(enemy + 0xAA), 5, 0xC);
                if (methods != 0) {
                    if (methods->f8(enemy) == 0) {
                        if (point_in_cuboid(enemy + 0x10, *(s32 *)(pvars + 0x14), 0) != 0) {
                            first_clear = 0;
                        }
                    }
                    if (first_clear == 0 ||
                        (*(s16 *)(enemy + 0xAA) != 0x18AD && methods->f8(enemy) == 0 &&
                         point_in_cuboid(enemy + 0x10, *(s32 *)(pvars + 0x18), 0) != 0)) {
                        all_clear = 0;
                    }
                }
            }
        } else {
            first_clear = 0;
            all_clear = 0;
        }
        {
            s32 t2;
            u8 *e2;
            t2 = *(s32 *)(pvars + 4);
            if (t2 != -1) {
                e2 = D_L09_001E009C_sda + (t2 << 8);
                if (*(s16 *)(e2 + 0xAA) == 0x1A77) {
                    *(s32 *)(*(u8 **)(e2 + 0x68) + 0xC) = (u8)(first_clear ^ 1);
                }
            }
        }
        if (all_clear != 0) {
            moby_set_state(moby, 4, -1);
        }
        break;
    case 4:
        if (moby_state_entered(moby) != 0) {
            s32 t3;
            u8 *e3;
            *(s32 *)(pvars + 8) = 100;
            t3 = *(s32 *)(pvars + 4);
            if (t3 != -1) {
                e3 = moby_array + (t3 << 8);
                if (*(s16 *)(e3 + 0xAA) == 0x1A77) {
                    *(s32 *)(*(u8 **)(e3 + 0x68) + 0xC) = 0;
                }
            }
        }
        if (timer_tick(pvars + 8) != 0) {
            moby_set_state(moby, 1, -1);
        } else {
            *(f32 *)(moby + 0xF0) = cosine_ease(-1.5707964f, 0.0f, (f32)*(s32 *)(pvars + 8) * *(f32 *)(pvars + 0xC));
        }
        break;
    }
}
/* localdecomp:end func_L09_003CD520 */
