#include "common.h"
#include "names/us/levels/level_40.h"
#include "names/us/levels/shared.h"
/* localdecomp:start func_L40_00423C70 */
#include "vu0.h"

extern s32 frame_counter_l40_us;
extern s32 pickup_break_sound_frame_us;
extern s32 D_L40_002499CC;
extern s32 D_L40_00248500_00423C70;
extern s32 pickup_debris_last_frame_us;
__asm__(".extern D_L40_00247890, 4");
extern s32 pickup_debris_recent_count_us;
__asm__(".extern D_L40_00247894, 4");

struct L40_00424540_obj {
    u8 pad[0xAA];
    s16 type;
};

void pickup_collect_effects(u8 *obj, s32 unused, u8 *src) {
    extern s32 moby_play_sound_mp(s32, s32, void *);
    extern u8 *particle_spawn_dust_us(void *, s32, s32, f32, f32, f32, f32, f32);
    extern f32 int_approach(s32 *, s32, s32);
    extern void func_L01_0044ED60(void *, s32, u8 *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);
    extern void moby_set_state(void *, s32, s32);
    vu0_v4 pos;
    vu0_v4 dir;
    vu0_v4 zero;
    s32 i;
    s32 c;
    s32 mask;
    s32 d;
    s32 r;

    if (abs_asm(frame_counter_l40_us - pickup_break_sound_frame_us) >= 2) {
        r = moby_play_sound_mp(0, 0, obj);
        *(vu0_q *)&dir = 0;
        dir.z = 0.5f;
        sound_set_offset_mp(r, &dir);
        pickup_break_sound_frame_us = frame_counter_l40_us;
    }
    if (abs_asm(frame_counter_l40_us - D_L40_002499CC) >= 2) {
        D_L40_002499CC = frame_counter_l40_us;
    }
    *(vu0_q *)&pos = *(vu0_q *)(obj + 0x10);
    pos.z = pos.z + 0.3f;
    particle_spawn_dust_us(&pos, 1, 0x40808080, 0.3f, 1.01f, 1.075f, 0.05f, 50000.0f);
    for (i = 0; i < 5; i++) {
        particle_spawn_dust_us(&pos, 1, 0x40808080, 0.3f, 1.01f, 1.07f, 0.05f, 50000.0f);
    }
    if (src != 0) {
        *(vu0_q *)&dir = *(vu0_q *)(src + 0x10);
    } else {
        qzero(&dir);
        dir.z = 1.0f;
    }
    d = abs_asm(frame_counter_l40_us - pickup_debris_last_frame_us);
    if (d >= 0xF1) {
        pickup_debris_last_frame_us = frame_counter_l40_us;
        pickup_debris_recent_count_us = 0;
    } else if (frame_counter_l40_us != pickup_debris_last_frame_us) {
        int_approach(&pickup_debris_recent_count_us, 0, d >> 2);
        pickup_debris_last_frame_us = frame_counter_l40_us;
    }
    if (D_L40_00248500_00423C70 >= 0xFB && pickup_debris_recent_count_us < 5) {
        c = 4;
    } else if (D_L40_00248500_00423C70 >= 0xC9 && pickup_debris_recent_count_us < 10) {
        c = 3;
    } else if (D_L40_00248500_00423C70 >= 0x97 && pickup_debris_recent_count_us < 15) {
        c = 2;
    } else {
        c = 0;
        if (D_L40_00248500_00423C70 >= 0x65) {
            c = pickup_debris_recent_count_us < 20;
        }
    }
    if (c != 0) {
        mask = 0;
        pickup_debris_recent_count_us = pickup_debris_recent_count_us + c;
        switch (((struct L40_00424540_obj *)obj)->type) {
        case 0x1FF:
        case 0x1ABA:
        case 0x1ABB:
        case 0x1ABC:
        case 0x1ABD:
        case 0x1ABE:
        case 0x1ABF:
        case 0x1AC0:
        case 0x1AC1:
        case 0x1AF2:
        case 0x1B09:
        case 0x1B0A:
        case 0x1B0B:
        case 0x1B4B:
            switch (c) {
            case 1:
                mask = 1;
                break;
            case 2:
                mask = 5;
                break;
            case 3:
            default:
                mask = 0x25;
                break;
            }
            break;
        case 0x1F5:
        case 0x200:
            mask = (1 << (c - 1)) - 1;
            if (!(mask < 0x10)) {
                mask = 0xF;
            }
            break;
        }
        if (mask != 0) {
            qzero(&zero);
            func_L01_0044ED60(obj, mask, (u8 *)&zero, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
        }
    }
    *(u16 *)(obj + 0x34) = *(u16 *)(obj + 0x34) | 1;
    moby_set_state(obj, 3, -1);
    *(s32 *)(obj + 0x98) = 0;
    obj[0xBC] = 0xF;
}
/* localdecomp:end func_L40_00423C70 */
