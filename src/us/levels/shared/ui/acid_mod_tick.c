#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "common.h"
#include "structs/enemy.h"
extern void moby_set_colour(u8 *, s32, s32, s32);
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
extern struct Hero hero_us;
extern void damage_info_fill(void *, void *, s32, f32, void *);
extern void damage_queue(void *, void *);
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
#include "vu0.h"
#include "structs/moby.h"
#include "structs/shared_effects_records.h"
#include "structs/globals_ui.h"
#include "structs/ui_types.h"

/* localdecomp:start func_L01_0031A920 */
typedef struct {
    /* 0x00 */ s32 timer;
    /* 0x04 */ s32 color;
    /* 0x08 */ s32 color2;
    /* 0x0C */ f32 phase;
    /* 0x10 */ f32 amount;
    /* 0x14 */ u8 *owner;
    /* 0x18 */ u8 *source;
    /* 0x1C */ s32 delay;
} AcidSlot;
extern struct AcidModSlots acid_mod_slots_us[];
extern f32 angle_add_us(f32, f32);
extern struct DamageRecord *moby_damage_record_us(u8 *);
extern void vec_scale_us(f32 *, f32 *, f32);
extern void vec_set_length_us(f32 *, f32 *, f32);
extern s32 timer_tick_us(void *);
extern void acid_mod_restore_color(u8 *);
extern f32 fast_cos_us(f32);
extern s32 colour_lerp_us(s32, s32, f32);
extern void draw_callback_add(void *, u8 *);
extern u8 acid_mod_fx_us[];
/* Ticks the acid mod's 30 slots: takes health off each target, kills it with a damage hit when
   health runs out, tints it pulsing green, and frees the slot when the time ends or the target is
   gone. Then queues the drip effect. */
void acid_mod_tick_us(struct Moby *m) {
    f32 direction[4] __attribute__((aligned(16)));
    Damage damage;
    s32 i;
    AcidSlot *a;
    struct ClassL01_0034bf98Record *obj;
    struct DamageRecord *health;
    s32 dead, color;
    m->position = hero_us.facing_dir;
    for (i = 0; i < 30; i++) {
        if (!acid_mod_slots_us[i].id) continue;
        a = (AcidSlot *)&acid_mod_slots_us[i];
        dead = 1;
        a->phase = angle_add_us(a->phase, DEG_TO_RAD(720.0f) * NTSC_FRAME_TIME);
        obj = a->owner;
        if (obj->state < 0) dead = 1; else dead = 0;
        if (obj->collision == 0) dead = 1;
        health = moby_damage_record_us(obj);
        if (health) {
            health->health -= a->amount;
            if (health->health <= 0.0f) {
                vec_scale_us(direction, (f32 *)(a->owner + 0xC0), -1.0f);
                vec_set_length_us(damage.pos, damage.pos, 0.00166666682f);
                {
                    u8 *src = a->source;
                    m->parent = src;
                    damage_info_fill(damage.pos, src, 0x1010000, 0.001f, direction);
                }
                *(vu0_q *)damage.pos = *(vu0_q *)direction;
                damage.pos[3] = 5627.9248046875f;
                damage.kind = 5;
                damage.active = 1;
                damage.flag = 1;
                damage.target = ((struct Moby *)a->owner)->oclass;
                damage_queue(a->owner, &damage);
                dead = 1;
            }
        } else dead = 1;
        if (timer_tick_us(a)) dead = 1;
        if (dead) {
            acid_mod_restore_color((u8 *)a);
            a->owner = 0;
        } else if (a->delay == 0) {
            color = colour_lerp_us(a->color, a->color2, (fast_cos_us(a->phase) + 1.0f) * 0.5f);
            moby_set_colour(a->owner, color & 255, (color >> 8) & 255, (color >> 16) & 255);
        } else {
            a->delay--;
        }
    }
    draw_callback_add(acid_mod_fx_us, m);
}
/* localdecomp:end func_L01_0031A920 */
