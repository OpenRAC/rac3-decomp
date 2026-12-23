#include "common.h"
#include "names/us/levels/level_19.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L19_003BA380 (src/levels/shared/L19_003BA380.c): 60 frames for 50, speed 1/15 for 0.08, timeout 121 for 101 */
/* localdecomp:start func_L19_003B86C0 */
#include "vu0.h"

extern u8 hero_position_us[];
extern s32 frame_counter_thran_us;
extern s32 moby_group_total_thran_us;
extern u8 *moby_array_base_thran_us;
__asm__(".extern D_L19_001DF71C, 16");
extern u8 *moby_groups_thran_us[];
extern void moby_set_state(void *, s32, s32);
extern s32 func_0037E1D8(s32);
extern s32 func_0039FE80(s32, s32, void *);
extern void moby_spark_burst(void *, void *, void *, void *, void *, s32, s32);
extern f32 func_00388978(f32);
extern s32 func_003894A0(s32, s32, f32);
extern s32 damage_queue_get(void *, s32, s32);
extern s32 moby_state_entered(void *);
extern void sliding_segments_extend(void *);
extern void func_00388830(void *, void *, f32);
extern void func_L01_0044ED60(void *, s32, void *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);
extern void func_003BD360(void *);

void sliding_segments_switch_update_us(u8 *o) {
    vu0_v4 v10;
    vu0_v4 v20;
    vu0_v4 v30;
    vu0_v4 v40;
    u16 *lst;
    u8 *obj;
    s32 cnt;
    s32 col;
    u16 t;
    u8 st;

    st = o[0x20];
    if (st == 0) {
        *(u16 *)(o + 0x34) |= 0x10;
        moby_set_state(o, 1, -1);
    } else if (st == 1) {
        if (o[0x31] != 0 && func_0037E1D8(0x3C) == 0) {
            func_0039FE80(0, 0, o);
            *(vu0_q *)&v30 = 0;
            *(vu0_q *)&v10 = 0;
            *(vu0_q *)&v20 = 0;
            *(vu0_q *)&v40 = 0;
            v10.y = -0.4f;
            v10.z = 11.44f;
            v20.z = 15.67f;
            v30.x = -2.0f;
            v30.y = -3.5f;
            v10.w = 1.0f;
            v20.y = -0.5f;
            v20.w = 1.0f;
            v30.z = 2.0f;
            v30.w = 1.0f;
            v40.x = 2.0f;
            v40.y = -0.5f;
            v40.w = 1.0f;
            moby_spark_burst(o, &v10, &v20, &v30, &v40, 5, 0);
        }
        cnt = frame_counter_thran_us;
        col = func_003894A0(0xA0000080, 0x40000040, func_00388978((f32)(cnt % 60) / 60.0f * 6.2831855f - 3.1415927f) * 0.5f + 0.5f);
        *(s32 *)(o + 0x78) = col;
        if (damage_queue_get(o, -1, 0) != 0) {
            moby_set_state(o, 2, -1);
        }
    } else if (st == 2) {
        if (moby_state_entered(o) != 0) {
            func_0039FE80(1, 0, o);
            t = *(u16 *)(o + 0x34) & 0xFFEF;
            *(vu0_q *)&v30 = 0;
            *(vu0_q *)&v40 = 0;
            *(vu0_q *)&v10 = 0;
            *(vu0_q *)&v20 = 0;
            *(u16 *)(o + 0x34) = t;
            v10.y = -0.4f;
            v10.z = 11.44f;
            v20.z = 15.67f;
            v30.x = -4.0f;
            v30.y = -7.0f;
            v10.w = 1.0f;
            v20.y = -0.5f;
            v20.w = 1.0f;
            v30.z = 4.0f;
            v30.w = 1.0f;
            v40.x = 4.0f;
            v40.y = -0.5f;
            v40.z = -1.0f;
            v40.w = 1.0f;
            moby_spark_burst(o, &v10, &v20, &v30, &v40, 0x28, 0);
            if (o[0x21] != 0xFF) {
                lst = (u16 *)moby_groups_thran_us[o[0x21]];
                while (o[0x21] != 0xFF && moby_group_total_thran_us >= o[0x21] && lst != 0 && (((s16 *)lst)[-1] >= 0 || lst == (u16 *)moby_groups_thran_us[o[0x21]])) {
                    obj = moby_array_base_thran_us + ((*lst & 0x7FFF) << 8);
                    if (obj == 0) {
                        break;
                    }
                    if (*(s16 *)(obj + 0xAA) == 0x1A8E) {
                        sliding_segments_extend(obj);
                        lst++;
                    } else {
                        lst++;
                        if (*(s16 *)(obj + 0xAA) == 0x1A77) {
                            *(s32 *)(*(u8 **)(obj + 0x68) + 0xC) = 1;
                        }
                    }
                }
            }
            vec_sub_ba(&v10, o + 0x10, hero_position_us);
            func_00388830(&v10, &v10, 0.06666667f);
            func_L01_0044ED60(o, 0xFF, &v10, 1.0f, 2.0f, 0.5f, 1.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
            *(u16 *)(o + 0x34) |= 0x41;
            *(s32 *)(o + 0x98) = 0;
        }
        if (*(u16 *)(o + 0x96) >= 0x79) {
            func_003BD360(o);
            return;
        }
    }
    *(u16 *)(o + 0x96) = *(u16 *)(o + 0x96) + 1;
}
/* localdecomp:end func_L19_003B86C0 */
