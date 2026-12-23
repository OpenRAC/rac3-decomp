#include "common.h"

/* localdecomp:start func_L13_003C4F60 */
extern u8 D_001A71C4[];
extern s32 D_00142660[];
extern u8 D_001A30B0[];
extern f32 D_L13_001DEB70[] __attribute__((section(".sdata")));
extern f32 D_L13_001DEB80[] __attribute__((section(".sdata")));
extern f32 D_L13_001DEB90[] __attribute__((section(".sdata")));
extern void func_L13_003C5430(void *);
extern void func_L01_004450F0(void *, s32, s32);
extern u8 *func_L01_00447490(void *, s32, s32);
extern s32 func_003A52A0(s32, s32, void *);
extern f32 func_0038D0B0(f32);
extern s32 func_0038DBD8(s32, s32, f32);
extern void func_L01_0043B9E8(void *, s32, s32, s32);
extern s32 func_L01_004561B8(void *);
extern void func_L13_003C54F8(void *);
extern void func_L01_00448890(void *, void *, s32, f32, f32, f32, f32);
extern s32 func_0038CAD0(void *);
extern void func_L13_003C56A0(void *);
extern f32 func_L03_00435A08(f32 *, f32 *, f32, f32, f32);
extern f32 func_003C41A0(f32 *, void *, f32, f32, f32, f32);
extern void func_003A4F28(s32);
extern void func_L13_003C5838(void *);
extern void func_L13_003C59E8(void *);
extern void func_003C2880(void *);
extern f32 func_0038DB48(f32);
extern void func_L01_0044E850(void *, void *, s32, f32, f32);
extern void func_L01_00451DB8(void *, void *, s32, s32, f32);

/* Update of what is probably a slot machine. A hit from damage of class 0x47 (or 0x57 when flag
   0x254 is set) pays 10 bolts and pulls the lever, the three reels then spin and ease to the
   chosen symbols, and the prize is paid out once they settle. Every frame it drives the reel and
   lever joints and the color pulse. */
void func_L13_003C4F60(u8 *moby) {
    u8 *pvars;
    u8 *spin_timer;
    u8 *hit;
    u8 *lever_layer;
    u8 *pulse_phase;
    u8 *sound_slot;
    s32 i;
    s32 sound_id;
    s32 hit_class_or_bolts;
    s32 base_color;
    s32 pulse_color;
    s32 b;
    s32 stop_sound_id;
    f32 *pa;
    f32 *pb;
    f32 *pc;
    f32 *accel_table;
    f32 *decel_table;
    f32 *max_speed_table;
    f32 reel_motion;
    f32 fl;
    f32 ang;

    pvars = *(u8 **)(moby + 0x68);
    *(s32 *)(pvars + 0x254) = D_001A71C4[0] == 1;
    switch (moby[0x20]) {
    case 0:
        func_L13_003C5430(moby);
        func_L01_004450F0(moby, 1, -1);
        break;
    case 1:
        hit = func_L01_00447490(moby, 0x10000, 0);
        if (hit != 0 && (hit = *(u8 **)(hit + 0x20)) != 0) {
            hit_class_or_bolts = *(s16 *)(hit + 0xAA);
            if (hit_class_or_bolts == 0x47 || (hit_class_or_bolts == 0x57 && *(s32 *)(pvars + 0x254) != 0)) {
                hit_class_or_bolts = D_00142660[0];
                if (hit_class_or_bolts >= 10) {
                    D_00142660[0] = hit_class_or_bolts - 10;
                    func_L01_004450F0(moby, 2, -1);
                    func_003A52A0(0, 0, moby);
                }
            }
        }
        if (*(s32 *)(pvars + 0x260) != 0) {
            base_color = (pvars[0x266] << 16) | (pvars[0x265] << 8) | pvars[0x264];
            pulse_color = func_0038DBD8(base_color, 0x80A0A0A0, func_0038D0B0(*(f32 *)(pvars + 0x258)) * 0.35f + 0.35f);
            b = (pulse_color >> 16) & 0xFF;
            func_L01_0043B9E8(moby, pulse_color & 0xFF, (pulse_color >> 8) & 0xFF, b);
        }
        break;
    /* Lever pulled: pick the prize and pull the lever down. */
    case 2:
        if (func_L01_004561B8(moby) != 0) {
            func_L13_003C54F8(moby);
            *(f32 *)(pvars + 0x21C) = 1.5707964f;
            *(s32 *)(pvars + 0x22C) = 0x25;
            func_L01_0043B9E8(moby, pvars[0x264], pvars[0x265], pvars[0x266]);
        }
        func_L01_00448890(pvars + 0x20C, pvars + 0x23C, 0, *(f32 *)(pvars + 0x21C), 0.008377581f, 0.012566371f, 0.62831855f);
        if (func_0038CAD0(pvars + 0x22C) != 0) {
            func_L01_004450F0(moby, 3, -1);
        }
        break;
    /* Lever released: the reels spin until they reach their targets. */
    case 3:
        if (func_L01_004561B8(moby) != 0) {
            *(s32 *)(pvars + 0x21C) = 0;
            func_L13_003C56A0(moby);
            *(s32 *)(pvars + 0x22C) = 0x32;
            sound_id = *(s32 *)(pvars + 0x268);
            if (sound_id == -1 || (sound_slot = D_001A30B0 + sound_id * 0x80, *(u8 **)(sound_slot + 0xDC) != moby) || sound_slot[0xD0] == 0) {
                *(s32 *)(pvars + 0x268) = func_003A52A0(1, 4, moby);
            }
        }
        spin_timer = pvars + 0x22C;
        func_L03_00435A08((f32 *)(pvars + 0x20C), (f32 *)(pvars + 0x23C), *(f32 *)(pvars + 0x21C), 3.0f, 0.85f);
        reel_motion = 0.0f;
        max_speed_table = D_L13_001DEB90;
        decel_table = D_L13_001DEB80;
        accel_table = D_L13_001DEB70;
        for (i = 0; i < 3; i++) {
            reel_motion += func_003C41A0((f32 *)(pvars + 0x200) + i, (f32 *)(pvars + 0x230) + i, *((f32 *)(pvars + 0x210) + i), accel_table[i], decel_table[i], max_speed_table[i]);
        }
        if (func_0038CAD0(spin_timer) != 0 && reel_motion < 0.004363323f) {
            stop_sound_id = *(s32 *)(pvars + 0x268);
            if (stop_sound_id != -1) {
                sound_slot = D_001A30B0 + stop_sound_id * 0x80;
                if (*(u8 **)(sound_slot + 0xDC) == moby && sound_slot[0xD0] != 0) {
                    func_003A4F28(stop_sound_id);
                }
            }
            *(s32 *)(pvars + 0x268) = -1;
            func_L13_003C5838(moby);
            if (*(s32 *)(pvars + 0x250) != 0) {
                func_L13_003C59E8(moby);
                func_003C2880(moby);
                return;
            }
            func_L01_004450F0(moby, 1, -1);
        }
        break;
    }
    i = 0;
    lever_layer = pvars + 0x180;
    pulse_phase = pvars + 0x258;
    for (; i < 3; i++) {
        f32 x = *(f32 *)(pvars + 0x200 + i * 4);
        if (i == 1) {
            x = -x;
        }
        *(f32 *)(pvars + i * 0x80 + 0x68) = func_0038DB48(x);
        func_L01_0044E850(moby, pvars + i * 0x80, i, 0.25132743f, 0.25132743f);
    }
    *(f32 *)(pvars + 0x1E0) = func_0038DB48(*(f32 *)(pvars + 0x20C));
    func_L01_0044E850(moby, lever_layer, 3, 0.25132743f, 0.25132743f);
    func_L01_00451DB8(moby, pulse_phase, 0x80A0A0A0, 0x80505050, *(f32 *)(pvars + 0x25C));
    moby[0xA8] = 0xFF;
}
/* localdecomp:end func_L13_003C4F60 */
