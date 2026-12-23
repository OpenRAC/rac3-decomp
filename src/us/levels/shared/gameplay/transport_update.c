#include "names/us/levels/level_03.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L03_00397E90 (src/levels/shared/L03_00397E90.c). */
#include "common.h"
/* localdecomp:start func_L03_00396818 */
typedef int Q_00397E90 __attribute__((mode(TI)));

typedef struct {
    u8 pad0[0x4D8];
    s32 id;
    f32 speed;
    f32 target;
    s32 timer;
    s32 effect;
} TransportVars;

extern void transport_l03_init(u8 *);
extern void moby_attachments_place(void *, void *);
extern u8 *cuboids_starship_phoenix_us;
extern u8 story_flag_08_us[], sound_slots_base_us[], hero_position_us[];
extern s32 message_slot0_owner_us[];
extern u8 *hero_pad_us;
extern s16 D_001A4DF2[];
extern u16 D_001A801C[], D_001A8538[];
extern s32 D_001A74A4[];
extern u8 item_owned_flags_us[] __attribute__((section(".sdata")));
extern u8 player_bolts_us[], story_flags_us[], story_flag_14_us[];
extern s32 func_0039FE80(s32, s32, void *);
extern void func_0039FB08(s32);
extern s32 func_0037E0F0(void *, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void transport_fold_parts(u8 *, s32, s32);
extern void transport_spread_parts(u8 *, s32, s32);
extern s32 message_slot_show(s32, s32, s32, s32, s32, s32, s32);
extern void hero_change_state_us(s32, s32);
extern s32 moby_state_entered(void *);
extern void camera_moby_collision_disable(s32);
extern void camera_moby_collision_restore(s32);
extern s32 func_00388398(void *);
extern void help_show(s32, s32);
extern f32 func_003BEC60(f32 *, void *, f32, f32, f32, f32);
extern s32 func_00399F90(void);
extern void help_queue_add(s32, s32);
extern void transport_show_first_set(u8 *);
extern void transport_hide_second_set(u8 *);
extern void transport_set_at_far_end(u8 *);

void transport_update(u8 *a) {
    TransportVars *d;
    s32 i;
    transport_l03_init(a);
    d = *(TransportVars **)(a + 0x68);
    moby_attachments_place(a, d);
    *(Q_00397E90 *)(cuboids_starship_phoenix_us + (d->id << 7) + 0x30) = *(Q_00397E90 *)(a + 0x10);
    switch (a[0x20]) {
    case 1:
        if (story_flag_08_us[0]) {
            { s32 h = d->effect; u8 *p;
            if (h == -1 || ((p = sound_slots_base_us + (h << 7)), (*(u8 **)(p + 0xDC) != a || p[0xD0] == 0)))
                d->effect = func_0039FE80(1, 4, a); }
            moby_set_state(a, 2, -1);
        }
        break;
    case 2:
        transport_fold_parts(a, 0, 3);
        break;
    case 3:
        if (func_0037E0F0(hero_position_us, d->id, 0)) moby_set_state(a, 4, -1);
        break;
    case 4:
        if (!func_0037E0F0(hero_position_us, d->id, 0)) {
            moby_set_state(a, 3, -1);
            break;
        }
        message_slot_show(0, 11, 0xA26, 1, 0, 0, 0);
        if (message_slot0_owner_us[0] == 11 && (*(s32 *)(hero_pad_us + 0x1A4) & 0x10)) {
            *(s32 *)(hero_position_us + 0x2844) = 1;
            hero_change_state_us(0x74, 1);
            { s32 h = d->effect; u8 *p;
            if (h == -1 || ((p = sound_slots_base_us + (h << 7)), (*(u8 **)(p + 0xDC) != a || p[0xD0] == 0)))
                d->effect = func_0039FE80(1, 4, a); }
            moby_set_state(a, 5, -1);
        }
        break;
    case 5:
        transport_spread_parts(a, 0, 6);
        break;
    case 6:
        if (moby_state_entered(a)) {
            camera_moby_collision_disable(0);
            d->timer = 150;
        }
        D_001A4DF2[0] = 4;
        if (func_00388398(&d->timer) && !D_001A801C[0]) help_show(0xB88, 0x2B);
        func_003BEC60((f32 *)(a + 0x14), &d->speed, 325.0f, 0.00222222228f, 0.00222222228f, 0.266666681f);
        if (*(f32 *)(a + 0x14) == 325.0f) {
            { s32 h = d->effect; u8 *p;
            if (h != -1 && ((p = sound_slots_base_us + (h << 7)), (*(u8 **)(p + 0xDC) == a && p[0xD0]))) func_0039FB08(h); }
            d->effect = -1;
            d->effect = func_0039FE80(1, 4, a);
            camera_moby_collision_restore(0);
            moby_set_state(a, 7, -1);
        }
        break;
    case 7:
        transport_fold_parts(a, 1, 9);
        break;
    case 9:
        if (func_0037E0F0(hero_position_us, d->id, 0)) moby_set_state(a, 10, -1);
        break;
    case 10: {
        s32 on = 1;
        message_slot_show(0, 11, 0xA27, on, 0, 0, 0);
        if (message_slot0_owner_us[0] == 11 && (*(s32 *)(hero_pad_us + 0x1A4) & 0x10)) {
            D_001A74A4[0] = on;
            hero_change_state_us(0x74, 1);
            { s32 h = d->effect; u8 *p;
            if (h == -1 || ((p = sound_slots_base_us + (h << 7)), (*(u8 **)(p + 0xDC) != a || p[0xD0] == 0)))
                d->effect = func_0039FE80(1, 4, a); }
            moby_set_state(a, 11, -1);
        } else if (!func_0037E0F0(hero_position_us, d->id, 0)) {
            moby_set_state(a, 9, -1);
        }
        break;
    }
    case 11:
        transport_spread_parts(a, 1, 12);
        break;
    case 12:
        if (moby_state_entered(a)) camera_moby_collision_disable(0);
        if (item_owned_flags_us[4] && !D_001A8538[0]) help_show(0xCF1, 0x98);
        D_001A4DF2[0] = 4;
        func_003BEC60((f32 *)(a + 0x14), &d->speed, d->target, 0.00222222228f, 0.00222222228f, 0.266666681f);
        if (*(f32 *)(a + 0x14) == d->target) {
            u8 *gs = player_bolts_us;
            for (i = 1; i < 5; i++) {
                if ((u32)i < 8 && ((story_flags_us[0x3E] >> i) & 1)
                    && ((u32)i >= 8 || (((story_flags_us[0x75] >> i) ^ 1) & 1))
                    && *(s16 *)(gs + 0x40) < i) {
                    if ((u32)i < 8) story_flags_us[0x75] |= 1 << i;
                    func_00399F90();
                    help_show(0xC9A, 0x5D);
                    switch (i) {
                    case 2: help_queue_add(0x15FA, 0x131); break;
                    case 3: help_queue_add(0x15FB, 0x132); break;
                    }
                }
            }
            { s32 h = d->effect; u8 *p;
            if (h != -1 && ((p = sound_slots_base_us + (h << 7)), (*(u8 **)(p + 0xDC) == a && p[0xD0]))) func_0039FB08(h); }
            d->effect = -1;
            d->effect = func_0039FE80(1, 4, a);
            moby_set_state(a, 2, -1);
            camera_moby_collision_restore(0);
        }
        break;
    case 13:
        if (story_flag_14_us[0]) {
            transport_show_first_set(a);
            transport_hide_second_set(a);
            transport_set_at_far_end(a);
            moby_set_state(a, 9, -1);
        }
        break;
    }
}
/* localdecomp:end func_L03_00396818 */
