#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_00366400 (src/levels/shared/L01_00363E68.c). */
#include "common.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"

/* localdecomp:start func_L01_00365678 */
/* The sound-slot checks: slot handles live in the player at 0x27D4-0x27DC; a handle is valid while
   its 128-byte slot (`sound_slots_base_us`) still names this moby as owner and is active. */
typedef int Q_00366400 __attribute__((mode(TI)));
typedef struct {
    u8 pad0[0x1224];
    s32 x1224;
    u8 pad1228[0x25C0 - 0x1228];
    u8 *x25C0;
    s32 x25C4;
    u8 pad25C8[0x27D4 - 0x25C8];
    s32 x27D4;
    s32 x27D8;
    s32 x27DC;
} RefractorHeroView;
extern RefractorHeroView hero_us;
extern u8 sound_slots_base_us[];
extern u8 *refractor_beam_receiver_us;
extern s32 refractor_flash_timer_us, refractor_last_hit_moby_us, refractor_last_hit_frame_us, refractor_power_timer_us, refractor_power_frame_us, refractor_beam_state_us;
extern s32 refractor_beam_sources_us[] __attribute__((section(".sdata")));
extern s32 refractor_beam_indices_us[] __attribute__((section(".sdata")));
__asm__(".extern D_L01_001E1C00_00365678, 16");
extern s32 D_L01_001E1C00_00365678[] __attribute__((section(".sdata")));
extern f32 D_L01_001E1CA0_00365678, D_L01_001E1CA8_00365678, D_L01_001E1CE8_00365678;
extern s32 D_L01_001E1CA4_00365678, D_L01_001E1CE0_00365678, D_L01_001E1CEC_00365678;
extern u8 D_L01_001E1CF0_00365678[] __attribute__((section(".sdata")));
extern u8 D_L01_001E1CF4_00365678[] __attribute__((section(".sdata")));
extern u8 D_L01_001E1D00_00365678[] __attribute__((section(".sdata")));
extern Q_00366400 D_L01_001E1D60 __attribute__((section(".sdata")));
extern Q_00366400 D_L01_001E1D70_00365678 __attribute__((section(".sdata")));
static __inline__ u8 *slot_00366400(s32 idx) {
    return sound_slots_base_us + (idx << 7);
}
extern void func_0039FB08(s32);
#define slot_free_00366400(self, h) { \
    if ((h) != -1 && *(u8 **)(slot_00366400(h) + 0xDC) == (self) && slot_00366400(h)[0xD0] != 0) { \
        func_0039FB08(h); \
    } \
    (h) = -1; \
}
#define slot_bad_00366400(self, h) ((h) == -1 || *(u8 **)(slot_00366400(h) + 0xDC) != (self) || slot_00366400(h)[0xD0] == 0)
void refractor_update(u8 *self) {
    extern void *class_vtable_get(s32, s32, s32);
    extern s32 func_0039FE80(s32, s32, void *);
    extern void moby_set_state(void *, s32, s32);
    extern s32 func_00388398(void *);
    extern void refractor_spinner_init(void *, void *, void *, void *, s32);
    extern void refractor_spinner_update(void *, void *, void *, s32, s32);
    extern void refractor_blend_update(void);
    extern void refractor_muzzle_update(void *);
    extern void refractor_sphere_update(void);
    extern void refractor_beam_update(void *);
    extern void refractor_glow_spawn(void *);
    extern void refractor_draw(void);
    extern void draw_callback_add(void *, void *);
    s32 i;

    if (hero_us.x1224 == 3 || hero_us.x25C4 == 0x74) {
        if (refractor_beam_receiver_us != 0) {
            void **vt = (void **)class_vtable_get(0x1860, 0, 8);
            ((void (*)(void *, void *, s32))vt[1])(refractor_beam_receiver_us, self, 0);
            refractor_beam_receiver_us = 0;
        }
        slot_free_00366400(self, hero_us.x27D4);
        slot_free_00366400(self, hero_us.x27D8);
        slot_free_00366400(self, hero_us.x27DC);
        return;
    }
    if (slot_bad_00366400(self, hero_us.x27D4)) {
        hero_us.x27D4 = func_0039FE80(1, 4, self);
    }
    switch (self[0x20]) {
    case 0:
        {
            s32 k;
            for (k = 0; k < 4; k++) {
                refractor_beam_sources_us[k] = 0;
                refractor_beam_indices_us[k] = -1;
                D_L01_001E1C00_00365678[k] = 0;
            }
        }
        D_L01_001E1CA8_00365678 = 0.75f;
        D_L01_001E1CE8_00365678 = 1.0f;
        D_L01_001E1CA0_00365678 = 0.0f;
        D_L01_001E1CA4_00365678 = 0;
        D_L01_001E1CE0_00365678 = 0;
        refractor_spinner_init(self, D_L01_001E1CF0_00365678, D_L01_001E1CF4_00365678, D_L01_001E1D00_00365678, 0);
        refractor_flash_timer_us = 0;
        refractor_beam_receiver_us = 0;
        refractor_last_hit_moby_us = 0;
        refractor_last_hit_frame_us = 0;
        refractor_power_timer_us = 0;
        refractor_power_frame_us = 0;
        refractor_beam_state_us = 0;
        D_L01_001E1D60 = *(Q_00366400 *)(self + 0x10);
        D_L01_001E1D70_00365678 = *(Q_00366400 *)(self + 0x10);
        D_L01_001E1CEC_00365678 = 12;
        func_0039FE80(0, 0, self);
        moby_set_state(self, 1, -1);
        break;
    case 1:
        if (func_00388398(&D_L01_001E1CEC_00365678) != 0) {
            moby_set_state(self, 2, -1);
        } else {
            if ((u32)(hero_us.x25C4 - 0x17) >= 4) {
                return;
            }
            moby_set_state(self, 5, -1);
            return;
        }
        break;
    case 2:
        if ((u32)(hero_us.x25C4 - 0x17) < 4) {
            moby_set_state(self, 4, -1);
        } else {
            if (D_L01_001E1CA8_00365678 < 1.2000000476837158f) {
                D_L01_001E1CA8_00365678 += 0.03999999910593033f;
                if (1.2000000476837158f < D_L01_001E1CA8_00365678) {
                    D_L01_001E1CA8_00365678 = 1.2000000476837158f;
                }
            }
            if (D_L01_001E1CE8_00365678 < 14.0f) {
                D_L01_001E1CE8_00365678 += 0.400000006f;
                if (14.0f < D_L01_001E1CE8_00365678) {
                    D_L01_001E1CE8_00365678 = 14.0f;
                }
            }
            if (D_L01_001E1CA8_00365678 == 1.2000000476837158f && D_L01_001E1CE8_00365678 == 14.0f) {
                moby_set_state(self, 3, -1);
            }
        }
        break;
    case 3:
        if (refractor_beam_state_us == 1) {
            if (slot_bad_00366400(self, hero_us.x27D8)) {
                hero_us.x27D8 = func_0039FE80(2, 4, self);
            }
        } else {
            slot_free_00366400(self, hero_us.x27D8);
        }
        for (i = 0; i < 4; i++) {
            if (D_L01_001E1C00_00365678[i] != 0) {
                break;
            }
        }
        if (i < 4) {
            if (slot_bad_00366400(self, hero_us.x27DC)) {
                hero_us.x27DC = func_0039FE80(3, 4, self);
            }
        } else {
            slot_free_00366400(self, hero_us.x27DC);
        }
        if ((u32)(hero_us.x25C4 - 0x17) < 4) {
            moby_set_state(self, 4, -1);
            D_L01_001E1CE8_00365678 -= 0.699999988f;
            if (D_L01_001E1CE8_00365678 < 1.0f) {
                D_L01_001E1CE8_00365678 = 1.0f;
                D_L01_001E1CA8_00365678 = 0.75f;
                moby_set_state(self, 5, -1);
            }
        }
        break;
    case 4:
        D_L01_001E1CE8_00365678 -= 0.699999988f;
        if (D_L01_001E1CE8_00365678 < 1.0f) {
            D_L01_001E1CE8_00365678 = 1.0f;
            D_L01_001E1CA8_00365678 = 0.75f;
            moby_set_state(self, 5, -1);
        }
        break;
    case 5:
        slot_free_00366400(self, hero_us.x27D4);
        slot_free_00366400(self, hero_us.x27D8);
        slot_free_00366400(self, hero_us.x27DC);
        if ((u32)(hero_us.x25C4 - 0x17) < 4) {
            return;
        }
        D_L01_001E1CEC_00365678 = 12;
        moby_set_state(self, 1, -1);
        break;
    default:
        break;
    }
    func_00388398(&refractor_flash_timer_us);
    {
        s32 on = D_L01_001E1CA0_00365678 > 0.0f;
        refractor_spinner_update(D_L01_001E1CF0_00365678, D_L01_001E1CF4_00365678, D_L01_001E1D00_00365678, 1, on);
    }
    refractor_blend_update();
    refractor_muzzle_update(self);
    refractor_sphere_update();
    refractor_beam_update(self);
    refractor_glow_spawn(self);
    draw_callback_add(refractor_draw, hero_us.x25C0);
}
/* localdecomp:end func_L01_00365678 */
