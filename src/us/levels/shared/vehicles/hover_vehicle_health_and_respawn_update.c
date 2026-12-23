#include "common.h"
#include "names/us/levels/level_09.h"
#include "names/us/levels/shared.h"
#include "vu0.h"

/* localdecomp:start func_L09_003C5F38 */
typedef int Q_003C5F38 __attribute__((mode(TI)));
extern u8 *moby_array_base_tyhrranosis_us;
extern u8 D_001DE8D0_sda[8];
__asm__(".extern D_001DE8D0_sda, 8");
extern u8 hero_us[];
extern u8 *damage_queue_get(void *, s32, s32);
extern void func_003DF7C0(s32);
extern void func_003883C8(void *);
extern void hover_vehicle_hit_shake_us(void *);
extern void func_L09_003C5D58(void *, s32);
extern void moby_set_state(void *, s32, s32);
extern void hover_vehicle_wreck_effects(void *, s32, void *);
extern void hover_vehicle_dismount_hero_us(void *);
extern void rumble_start_id(s32, s32);
extern void hover_vehicle_explode(void *);

/* Updates a damageable moby: shows the health HUD, applies a hit's damage to its health with a
 * 60-frame cooldown, sets the death state when health hits 0, and respawns it after a delay in
 * state 10. */
void hover_vehicle_damage_update_us(u8 *obj) {
    u8 *vars = *(u8 **)(obj + 0x68);
    u8 *hit = damage_queue_get(obj, 1, 0);
    Q_003C5F38 v;
    func_003DF7C0(30);
    func_003883C8(vars + 0x36);
    if (hit != 0) {
        if (*(s16 *)(vars + 0x36) <= 0) {
            if (obj[0xBC] != 9 && obj[0xBC] != 11 && obj[0xBC] != 10) {
                *(f32 *)(vars + 0x30) -= *(f32 *)(hit + 0x2C);
                hover_vehicle_hit_shake_us(obj);
                *(s16 *)(vars + 0x36) = 60;
                if (*(f32 *)(vars + 0x30) < 0.0f) *(f32 *)(vars + 0x30) = 0.0f;
                if (*(f32 *)(vars + 0x30) <= 0.0f) {
                    obj[0xBC] = 9;
                    *(s16 *)(obj + 0x96) = 0;
                }
            }
        }
        obj[0xA8] = 255;
    }
    if (obj[0xBC] == 10) {
        if (*(u16 *)(obj + 0x96) >= 201) {
            s32 idx;
            u8 *q;
            if (*(s32 *)(vars + 0x7D4)) func_L09_003C5D58(obj, 1);
            *(s32 *)(obj + 0x98) = *(s32 *)(*(u8 **)(obj + 0x24) + 0x10);
            *(u16 *)(obj + 0x34) &= 0xFFBE;
            obj[0xBC] = 0;
            moby_set_state(obj, 1, -1);
            *(Q_003C5F38 *)(obj + 0x10) = *(Q_003C5F38 *)(*(u8 **)(vars + 0x6D0) + 0xE0);
            *(Q_003C5F38 *)(obj + 0xF0) = *(Q_003C5F38 *)(*(u8 **)(vars + 0x6D0) + 0xF0);
            *(f32 *)(vars + 0x30) = (f32)*(s16 *)(vars + 0x34);
            idx = *(s32 *)(vars + 0x758);
            if (idx != -1) {
                q = moby_array_base_tyhrranosis_us + (idx << 8);
                *(u16 *)(q + 0x34) &= 0xFFBE;
                *(u16 *)(q + 0x34) |= *(u16 *)(*(u8 **)(q + 0x24) + 0x44) & 0x1000;
                *(s32 *)(q + 0x98) = *(s32 *)(*(u8 **)(q + 0x24) + 0x10);
            }
        }
    } else if (obj[0xBC] == 9) {
        hover_vehicle_wreck_effects(obj, 6, D_001DE8D0_sda);
        if (*(u16 *)(obj + 0x96) >= 91) {
            u8 *hero;
            obj[0xBC] = 10;
            moby_set_state(obj, 4, -1);
            *(s32 *)(obj + 0x98) = 0;
            *(u16 *)(obj + 0x34) |= 0x41;
            hero = hero_us;
            if (*(u8 **)(hero + 0x19E0) == obj) {
                qzero(&v);
                hover_vehicle_dismount_hero_us(obj);
                *(s32 *)(hero + 0x2850) = 0;
                *(s32 *)(vars + 0x7D4) = 1;
                rumble_start_id(0x1C, 0);
            } else {
                *(s32 *)(vars + 0x7D4) = 0;
            }
            hover_vehicle_explode(obj);
        }
    }
}
/* localdecomp:end func_L09_003C5F38 */
