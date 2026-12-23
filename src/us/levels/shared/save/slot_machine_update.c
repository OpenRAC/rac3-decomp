#include "common.h"
#include "names/us/levels/level_13.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L13_003C4F60 (src/levels/shared/L13_003C4F60.c): 37 -> 45; 0.00837758 -> 0.00581776; 0.0125664 -> 0.00872665; 0.628319 -> 0.523599; 50 -> 60; 0.251327 -> 0.174533 */
/* localdecomp:start func_L13_003C2D98 */
extern u8 hero_body_kind_us[];
extern s32 player_bolts_us[];
extern u8 sound_slots_base_us[];
extern f32 D_L13_001DEBA0_003C2D98[] __attribute__((section(".sdata")));
extern f32 D_L13_001DEBB0_003C2D98[] __attribute__((section(".sdata")));
extern f32 slot_machine_reel_max_speeds_us[] __attribute__((section(".sdata")));
extern void slot_machine_init(void *);
extern void moby_set_state(void *, s32, s32);
extern u8 *damage_queue_get(void *, s32, s32);
extern s32 func_0039FE80(s32, s32, void *);
extern f32 func_00388978(f32);
extern s32 func_003894A0(s32, s32, f32);
extern void moby_set_colour(void *, s32, s32, s32);
extern s32 moby_state_entered(void *);
extern void slot_machine_pick_prize(void *);
extern void angle_approach(void *, void *, s32, f32, f32, f32, f32);
extern s32 func_00388398(void *);
extern void slot_machine_set_reel_targets(void *);
extern f32 spring_step_scalar(f32 *, f32 *, f32, f32, f32);
extern f32 func_003BEC60(f32 *, void *, f32, f32, f32, f32);
extern void func_0039FB08(s32);
extern void slot_machine_pay_out(void *);
extern void slot_machine_explode(void *);
extern void func_003BD360(void *);
extern f32 func_00389410(f32);
extern void joint_layer_drive(void *, void *, s32, f32, f32);
extern void moby_colour_pulse(void *, void *, s32, s32, f32);

void slot_machine_update(u8 *o) {
    u8 *s;
    u8 *p;
    u8 *q;
    u8 *q1;
    u8 *q2;
    u8 *e;
    s32 i;
    s32 id;
    s32 n;
    s32 c;
    s32 r;
    s32 b;
    s32 id2;
    f32 *pa;
    f32 *pb;
    f32 *pc;
    f32 *ta;
    f32 *tb;
    f32 *tc;
    f32 sum;
    f32 fl;
    f32 ang;

    s = *(u8 **)(o + 0x68);
    *(s32 *)(s + 0x254) = hero_body_kind_us[0] == 1;
    switch (o[0x20]) {
    case 0:
        slot_machine_init(o);
        moby_set_state(o, 1, -1);
        break;
    case 1:
        q = damage_queue_get(o, 0x10000, 0);
        if (q != 0 && (q = *(u8 **)(q + 0x20)) != 0) {
            n = *(s16 *)(q + 0xAA);
            if (n == 0x47 || (n == 0x57 && *(s32 *)(s + 0x254) != 0)) {
                n = player_bolts_us[0];
                if (n >= 10) {
                    player_bolts_us[0] = n - 10;
                    moby_set_state(o, 2, -1);
                    func_0039FE80(0, 0, o);
                }
            }
        }
        if (*(s32 *)(s + 0x260) != 0) {
            c = (s[0x266] << 16) | (s[0x265] << 8) | s[0x264];
            r = func_003894A0(c, 0x80A0A0A0, func_00388978(*(f32 *)(s + 0x258)) * 0.35f + 0.35f);
            b = (r >> 16) & 0xFF;
            moby_set_colour(o, r & 0xFF, (r >> 8) & 0xFF, b);
        }
        break;
    case 2:
        if (moby_state_entered(o) != 0) {
            slot_machine_pick_prize(o);
            *(f32 *)(s + 0x21C) = 1.5707964f;
            *(s32 *)(s + 0x22C) = 0x2D;
            moby_set_colour(o, s[0x264], s[0x265], s[0x266]);
        }
        angle_approach(s + 0x20C, s + 0x23C, 0, *(f32 *)(s + 0x21C), 0.00581776444f, 0.00872664619f, 0.52359879f);
        if (func_00388398(s + 0x22C) != 0) {
            moby_set_state(o, 3, -1);
        }
        break;
    case 3:
        if (moby_state_entered(o) != 0) {
            *(s32 *)(s + 0x21C) = 0;
            slot_machine_set_reel_targets(o);
            *(s32 *)(s + 0x22C) = 0x3C;
            id = *(s32 *)(s + 0x268);
            if (id == -1 || (e = sound_slots_base_us + id * 0x80, *(u8 **)(e + 0xDC) != o) || e[0xD0] == 0) {
                *(s32 *)(s + 0x268) = func_0039FE80(1, 4, o);
            }
        }
        p = s + 0x22C;
        spring_step_scalar((f32 *)(s + 0x20C), (f32 *)(s + 0x23C), *(f32 *)(s + 0x21C), 3.0f, 0.85f);
        sum = 0.0f;
        tc = slot_machine_reel_max_speeds_us;
        tb = D_L13_001DEBB0_003C2D98;
        ta = D_L13_001DEBA0_003C2D98;
        for (i = 0; i < 3; i++) {
            sum += func_003BEC60((f32 *)(s + 0x200) + i, (f32 *)(s + 0x230) + i, *((f32 *)(s + 0x210) + i), ta[i], tb[i], tc[i]);
        }
        if (func_00388398(p) != 0 && sum < 0.004363323f) {
            id2 = *(s32 *)(s + 0x268);
            if (id2 != -1) {
                e = sound_slots_base_us + id2 * 0x80;
                if (*(u8 **)(e + 0xDC) == o && e[0xD0] != 0) {
                    func_0039FB08(id2);
                }
            }
            *(s32 *)(s + 0x268) = -1;
            slot_machine_pay_out(o);
            if (*(s32 *)(s + 0x250) != 0) {
                slot_machine_explode(o);
                func_003BD360(o);
                return;
            }
            moby_set_state(o, 1, -1);
        }
        break;
    }
    i = 0;
    q1 = s + 0x180;
    q2 = s + 0x258;
    for (; i < 3; i++) {
        f32 x = *(f32 *)(s + 0x200 + i * 4);
        if (i == 1) {
            x = -x;
        }
        *(f32 *)(s + i * 0x80 + 0x68) = func_00389410(x);
        joint_layer_drive(o, s + i * 0x80, i, 0.174532935f, 0.174532935f);
    }
    *(f32 *)(s + 0x1E0) = func_00389410(*(f32 *)(s + 0x20C));
    joint_layer_drive(o, q1, 3, 0.174532935f, 0.174532935f);
    moby_colour_pulse(o, q2, 0x80A0A0A0, 0x80505050, *(f32 *)(s + 0x25C));
    o[0xA8] = 0xFF;
}
/* localdecomp:end func_L13_003C2D98 */
