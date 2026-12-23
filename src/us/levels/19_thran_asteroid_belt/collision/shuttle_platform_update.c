#include "common.h"
#include "names/us/levels/level_19.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L19_003CA288 (src/levels/19_thran_asteroid_belt/L19_003C9F00.c) */
#include "vu0.h"
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_3C9F00;
typedef struct { u8 pad[0x30]; V_3C9F00 v; u8 pad2[0x40]; } ShuttlePlatformCuboidUs;
extern ShuttlePlatformCuboidUs *D_L19_001DF800_003C81D0;

/* localdecomp:start func_L19_003C81D0 */
extern s32 hero_health_us[];
extern u8 sound_slots_base_us[];
extern s32 moby_state_entered(u8 *);
extern s32 func_0039FE80(s32, s32, u8 *);
extern void func_0039FB08(s32);
extern f32 func_00388800(void *, void *);
extern void func_00388830(void *, void *, f32);
extern void moby_set_state(void *, s32, s32);
extern s32 timer_tick_seconds(void *);
extern void func_003BF838(u8 *, void *, void *, void *);

/* Steps a moby that moves back and forth between two points: it plays a looping sound, moves toward
 * the target at its speed, and swaps the two points and changes state when it arrives. */
void shuttle_platform_update_us(u8 *obj) {
    u8 *v = *(u8 **)(obj + 0x68);
    V_3C9F00 pos;
    V_3C9F00 f0;
    V_3C9F00 t;

    if (v == 0 || hero_health_us[0] <= 0)
        return;
    pos = *(V_3C9F00 *)(obj + 0x10);
    f0 = *(V_3C9F00 *)(obj + 0xF0);
    switch (obj[0x20]) {
    case 0: {
        s32 id;
        *(V_3C9F00 *)(v + 0x150) = pos;
        *(s32 *)(v + 0x144) = -1;
        id = *(s32 *)(v + 0x130);
        if (id != -1) {
            *(V_3C9F00 *)(v + 0x160) = D_L19_001DF800_003C81D0[id].v;
            moby_set_state(obj, 1, -1);
        } else {
            moby_set_state(obj, 3, -1);
        }
        break;
    }
    case 1:
        if (moby_state_entered(obj) != 0) {
            s32 id;
            u8 *e;
            id = *(s32 *)(v + 0x144);
            if (id == -1 || (e = sound_slots_base_us + (id << 7), *(u8 **)(e + 0xDC) != obj) || e[0xD0] == 0)
                *(s32 *)(v + 0x144) = func_0039FE80(0, 4, obj);
        }
        if (func_00388800(obj + 0x10, v + 0x160) <= 0.88f) {
            t = *(V_3C9F00 *)(v + 0x150);
            *(V_3C9F00 *)(v + 0x150) = *(V_3C9F00 *)(v + 0x160);
            *(V_3C9F00 *)(v + 0x160) = t;
            *(f32 *)(v + 0x13C) = *(f32 *)(v + 0x138);
            moby_set_state(obj, 2, -1);
        } else {
            vec_sub_ba(&t, v + 0x160, obj + 0x10);
            func_00388830(&t, &t, *(f32 *)(v + 0x134) * 0.016666668f);
            vec_add_ba(obj + 0x10, &t, obj + 0x10);
        }
        break;
    case 2:
        if (moby_state_entered(obj) != 0) {
            s32 id;
            u8 *e;
            id = *(s32 *)(v + 0x144);
            if (id != -1 && (e = sound_slots_base_us + (id << 7), *(u8 **)(e + 0xDC) == obj) && e[0xD0] != 0)
                func_0039FB08(id);
            *(s32 *)(v + 0x144) = -1;
        }
        if (timer_tick_seconds(v + 0x13C) != 0)
            moby_set_state(obj, 1, -1);
        break;
    }
    vec_sub_ba(&t, obj + 0x10, &pos);
    func_003BF838(v + 0x30, &t, &f0, obj + 0xF0);
}
/* localdecomp:end func_L19_003C81D0 */
