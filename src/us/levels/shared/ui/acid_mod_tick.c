#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_0031AD78 (src/levels/shared/L01_00314158.c). */
#include "common.h"
typedef struct { u8 pad[20]; s32 id; u8 pad2[8]; } E_31ABE0;
typedef int u128_t __attribute__((mode(TI)));
typedef struct { u8 pad0[0x25C0]; s32 x25C0; u8 pad25C4[0x2850 - 0x25C4]; s32 x2850; } HeroHealthView;
extern void moby_set_colour(u8 *, s32, s32, s32);
#include "vu0.h"
#include "vu0.h"
extern void moby_set_colour(u8 *, s32, s32, s32);
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
extern HeroHealthView hero_us;
extern void damage_info_fill(void *, void *, s32, f32, void *);
extern void damage_queue(void *, void *);
extern HeroHealthView hero_us;
#include "vu0.h"
extern HeroHealthView hero_us;
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"

/* localdecomp:start func_L01_0031A920 */
typedef struct {
    f32 pos[4]; u8 pad10[8]; u8 kind, flag; u16 target; s32 pad1C; s32 active; u8 pad24[12];
} __attribute__((aligned(16))) Damage_0031AD78;
typedef struct { s32 timer; s32 color; s32 color2; f32 phase; f32 amount; u8 *owner; u8 *source; s32 delay; } AcidSlot;
extern HeroHealthView hero_us;
extern E_31ABE0 acid_mod_slots_us[];
extern f32 func_00389380(f32, f32);
extern f32 *func_0037E0B8(u8 *);
extern void func_003886E8(f32 *, f32 *, f32);
extern void func_00388830(f32 *, f32 *, f32);
extern s32 func_00388398(void *);
extern void acid_mod_restore_color(u8 *);
extern f32 func_00388960(f32);
extern s32 func_003894A0(s32, s32, f32);
extern void moby_set_colour(u8 *, s32, s32, s32);
extern void draw_callback_add(void *, u8 *);
extern u8 acid_mod_fx_us[];
void acid_mod_tick_us(u8 *m) {
    f32 direction[4] __attribute__((aligned(16)));
    Damage_0031AD78 damage;
    s32 i;
    AcidSlot *a;
    u8 *obj;
    f32 *health;
    s32 dead, color;
    *(u128_t *)(m + 0x10) = *(u128_t *)&hero_us;
    for (i = 0; i < 30; i++) {
        if (!acid_mod_slots_us[i].id) continue;
        a = (AcidSlot *)&acid_mod_slots_us[i];
        dead = 1;
        a->phase = func_00389380(a->phase, 0.209439531f);
        obj = a->owner;
        if (*(s8 *)(obj + 0x20) < 0) dead = 1; else dead = 0;
        if (*(s32 *)(obj + 0x98) == 0) dead = 1;
        health = func_0037E0B8(obj);
        if (health) {
            *health -= a->amount;
            if (*health <= 0.0f) {
                func_003886E8(direction, (f32 *)(a->owner + 0xC0), -1.0f);
                func_00388830(damage.pos, damage.pos, 0.00166666682f);
                {
                    u8 *src = a->source;
                    *(u8 **)(m + 0xB8) = src;
                    damage_info_fill(damage.pos, src, 0x1010000, 0.001f, direction);
                }
                *(u128_t *)damage.pos = *(u128_t *)direction;
                damage.pos[3] = 5627.9248046875f;
                damage.kind = 5;
                damage.active = 1;
                damage.flag = 1;
                damage.target = *(u16 *)(a->owner + 0xAA);
                damage_queue(a->owner, &damage);
                dead = 1;
            }
        } else dead = 1;
        if (func_00388398(a)) dead = 1;
        if (dead) {
            acid_mod_restore_color((u8 *)a);
            a->owner = 0;
        } else if (a->delay == 0) {
            color = func_003894A0(a->color, a->color2, (func_00388960(a->phase) + 1.0f) * 0.5f);
            moby_set_colour(a->owner, color & 255, (color >> 8) & 255, (color >> 16) & 255);
        } else {
            a->delay--;
        }
    }
    draw_callback_add(acid_mod_fx_us, m);
}
/* localdecomp:end func_L01_0031A920 */
