#include "common.h"
#include "names/us/levels/level_10.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L10_0035A158 (src/levels/10_zeldrin_starport/L10_00359EA0.c) */
#include "vu0.h"

/* localdecomp:start func_L10_00358E38 */
typedef int u128_t_35A158 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_35A158;
__asm__(".extern D_L10_001DD794, 4");
extern s32 vent_jet_frames_us;
extern u8 sound_slots_base_us[];
extern u8 D_L10_001D66B0_00358E38[8];
extern void moby_emit_jet_us(u8 *, void *, void *, f32);
extern void moby_set_state(void *, s32, s32);
extern s32 damage_queue_get(void *, s32, s32);
extern s32 func_0039FE80(s32, s32, void *);
extern void func_0039FB08(s32);
extern void func_L01_0044ED60(void *, s32, void *, f32, s32, s32, s32, f32, f32, s32, f32, f32, f32, f32, f32, s32, s32, s32);
extern void func_L01_0044EBF8(void *, s32, f32);
extern void func_003BD360(void *);
extern void func_003886E8(void *, void *, f32);
extern s32 func_00388398(void *);

/* Steps a breakable moby's state machine: waits for a hit, then breaks with a sound,
 * func_L01_0044ED60 (probably crate_debris_spawn) and func_L01_0044EBF8 (probably
 * bolts_drop_level), plays a looping sound while active and removes the moby at the end. */
void breakable_vent_update_us(u8 *m) {
    s32 *v = *(s32 **)(m + 0x68);
    V4_35A158 a;
    V4_35A158 b;
    V4_35A158 c;
    V4_35A158 d;
    V4_35A158 e;
    u128_t_35A158 z;
    f32 s;
    s32 h;
    u8 *q;

    switch (m[0x20]) {
    case 0: {
        s32 t = vent_jet_frames_us;
        v[2] = -1;
        v[0] = t;
        moby_set_state(m, 1, -1);
        break;
    }
    case 1:
        if (damage_queue_get(m, -1, 0) != 0) {
            func_0039FE80(0, 0, m);
            func_L01_0044ED60(m, 0x7FF, D_L10_001D66B0_00358E38, 2.0f, 0xFF, 0xB4, 0, 3.5f, 2.0f, 0, 4.0f, -1.0f, -1.0f, 1.0f, 1.0f, 0x23, 0, 3);
            m[0x31] = 0;
            *(s32 *)(m + 0x98) = 0;
            *(u16 *)(m + 0x34) |= 1;
            func_L01_0044EBF8(m, 1, 0.0f);
            moby_set_state(m, 2, -1);
        }
        break;
    case 2:
        {
            s32 k = v[2];
            if (k == -1 || *(u8 **)((q = sound_slots_base_us + (k << 7)) + 0xDC) != m || q[0xD0] == 0) {
                v[2] = func_0039FE80(1, 4, m);
            }
        }
        z = 0;
        *(u128_t_35A158 *)&a = z;
        *(u128_t_35A158 *)&b = z;
        *(u128_t_35A158 *)&c = z;
        *(u128_t_35A158 *)&d = z;
        a.z = -1.0f;
        b.z = 1.0f;
        c.z = 3.0f;
        d.z = -4.15f;
        s = *(f32 *)(m + 0x2C) / *(f32 *)(*(u8 **)(m + 0x24) + 0x24);
        func_003886E8(&e, &c, s);
        vec_add_ab(&c, &e, m + 0x10);
        func_003886E8(&e, &d, s);
        vec_add_ab(&d, &e, m + 0x10);
        moby_emit_jet_us(m, &c, &a, s);
        moby_emit_jet_us(m, &d, &b, s);
        if (func_00388398(v) != 0) {
            moby_set_state(m, 3, -1);
        }
        break;
    case 3:
        h = v[2];
        if (h != -1) {
            q = sound_slots_base_us + (h << 7);
            if (*(u8 **)(q + 0xDC) == m && q[0xD0] != 0) {
                func_0039FB08(h);
            }
        }
        v[2] = -1;
        func_003BD360(m);
        return;
    }
    m[0xA8] = 0xFF;
}
/* localdecomp:end func_L10_00358E38 */
