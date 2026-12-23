#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_004F1638 (src/levels/shared/L01_004EF3A8.c). */
#include "common.h"

/* localdecomp:start func_L01_004ED860 */
#include "vu0.h"
typedef struct { f32 f0; f32 f4; s32 n; } HeroThrustStep;
typedef struct {
    s32 start;
    s32 end;
    u8 pad8[0xC];
    HeroThrustStep *steps;
    s32 idx;
    s32 count;
    f32 value;
} HeroThrustTable;
typedef struct {
    u8 pad0[0x80];
    vu0_v4 pos;
    u8 pad90[0xF0 - 0x90];
    vu0_v4 vel;
    u8 pad100[0x1B8 - 0x100];
    s32 timer;
    u8 pad1BC[0x400 - 0x1BC];
    HeroThrustTable seq;
    u8 pad424[0x430 - 0x424];
    vu0_v4 anchor;
    u8 pad440[0x46C - 0x440];
    u8 b46C;
    u8 b46D;
    u8 b46E;
    u8 pad46F;
    f32 f470;
    u8 pad474[4];
    f32 f478;
    s16 h47C;
    u8 pad47E[2];
    f32 f480;
    f32 f484;
    u8 pad488[0x4D8 - 0x488];
    f32 f4D8;
    f32 f4DC;
    u8 pad4E0[8];
    s16 h4E8;
    u8 pad4EA[0x4F0 - 0x4EA];
    f32 f4F0;
    u8 pad4F4[0x25C0 - 0x4F4];
    void *moby;
    s32 state;
    u8 pad25C8[0x279C - 0x25C8];
    s32 effect;
    u8 pad27A0[0x2884 - 0x27A0];
    s16 h2884;
} Hero_4F1638_004F1638;
typedef struct { u8 pad[0xD0]; u8 active; u8 padD1[0xDC - 0xD1]; void *owner; u8 padE0[0x80 - 0xE0 + 0x80]; } SoundSlot;
typedef struct { u8 pad[0x1a0]; s32 mask; } PadState;
extern Hero_4F1638_004F1638 hero_us;
extern u8 heli_pack_owned_us[];
extern u8 sound_slots_base_us[];
extern PadState *D_001D52FC_004ED860;
extern void hero_set_up_component(void *, void *, f32);
extern void hero_lower_along_up(void *, void *, f32);
extern f32 hero_up_component(void *);
extern s32 hero_item_in_slot(s32);
extern void hero_loop_sound_start(s32, s32, s32);
extern void func_0039FB08(s32);
extern void hero_point_local(void *, f32, f32, f32, s32);
extern s32 func_003CE740(void *, void *, s32, void *, void *);
extern f32 func_003BEBF8(f32 *, f32, f32);
extern s32 func_0039E928(s32, s32);
extern void hero_offset_up(void *, void *, f32);
void hero_jump_vertical_us(void) {
    vu0_v4 delta, end, start;
    f32 speed, dist, cap, len;
    s32 flag, idle;
    s32 id;
    SoundSlot *slot;
    HeroThrustTable *seq;

    if (!((hero_us.state == 0x1B && hero_us.timer < 4) || (hero_us.state == 0x48 && hero_us.timer < 13))) {
        if (hero_us.timer < hero_us.h47C) {
            hero_set_up_component(&hero_us.vel, &hero_us.vel, 0.0f);
            hero_lower_along_up(&hero_us.vel, &hero_us.vel, 0.0133333337f);
        } else if (hero_us.b46C) {
            hero_set_up_component(&hero_us.vel, &hero_us.vel, 0.0f);
            hero_lower_along_up(&hero_us.vel, &hero_us.vel, 0.0150000006f);
        } else {
            hero_lower_along_up(&hero_us.vel, &hero_us.vel, hero_us.f4F0);
            len = hero_up_component(&hero_us.vel);
            if (len < -hero_us.f470) len = -hero_us.f470;
            hero_set_up_component(&hero_us.vel, &hero_us.vel, len);
        }
    }
    if (hero_us.state == 0xE) {
        speed = 0.116666675f;
        flag = 0;
        if (heli_pack_owned_us[0] != 0 && hero_us.h2884 == 0) flag = hero_item_in_slot(3) == 3;
        vec_sub_ab(&delta, &hero_us.pos, &hero_us.anchor);
        dist = hero_up_component(&delta);
        if (flag) {
            if (hero_us.b46E == 0) {
                hero_loop_sound_start(4, (s32)hero_us.moby, 0xD);
            } else {
                id = hero_us.effect;
                if (id != -1) {
                    slot = (SoundSlot *)(sound_slots_base_us + id * 128);
                    if (slot->owner == hero_us.moby && slot->active) func_0039FB08(id);
                }
                hero_us.effect = -1;
            }
        }
        hero_point_local(&start, 0.0f, 0.0f, 1.0f, 1);
        hero_point_local(&end, 0.0f, 0.0f, 2.70000005f, 1);
        if (func_003CE740(&start, &end, 2, 0, 0) == 0) {
            if (dist > 2.79999995f) speed *= 0.469999999f;
            else if (dist > 2.20000005f) speed *= 0.699999988f;
        } else {
            if (dist > 2.09999990f) speed *= 0.449999988f;
            else if (dist > 1.70000005f) speed *= 0.699999988f;
        }
        speed *= 1.25f;
        if (hero_us.timer < 8) {
            cap = hero_up_component(&hero_us.vel);
            if (cap < speed) func_003BEBF8(&cap, speed, 0.0416666679f);
            hero_set_up_component(&hero_us.vel, &hero_us.vel, cap);
        }
    } else {
        idle = 0;
        if (hero_us.f480 == 0.0f && hero_us.f484 == 0.0f) idle = 1;
        if ((D_001D52FC_004ED860->mask & func_0039E928(0x40, 0)) || idle || hero_us.state == 0x12) {
            if (hero_us.f478 < hero_us.f4DC && !(hero_us.h4E8 < hero_us.timer)) {
                hero_us.f478 += (hero_us.f4DC - hero_us.f4D8) / (f32)hero_us.h4E8;
                if (hero_us.f4DC < hero_us.f478) hero_us.f478 = hero_us.f4DC;
                hero_us.f480 += sqrt_asm(2.0f * hero_us.f478 * hero_us.f4F0) - hero_us.f484 - hero_us.f480;
            }
        }
        if (!(hero_us.timer < hero_us.h47C) && 0.0f < hero_us.f480) {
            hero_offset_up(&hero_us.vel, &hero_us.vel, hero_us.f480);
            hero_us.f484 += hero_us.f480;
            hero_us.f480 = 0.0f;
        }
        if (hero_us.b46D && !(hero_us.timer < hero_us.seq.start) && hero_us.timer < hero_us.seq.end) {
            seq = &hero_us.seq;
            seq->count++;
            while (seq->idx == -1 || seq->count >= seq->steps[seq->idx].n) {
                seq->idx++;
                seq->count = 0;
                if (seq->steps[seq->idx].f0 != -999999.0f) seq->value = seq->steps[seq->idx].f0 * 0.000277777785f;
            }
            if (seq->count > 0) seq->value += seq->steps[seq->idx].f4 * 0.000277777785f;
            hero_offset_up(&hero_us.vel, &hero_us.vel, seq->value);
        }
    }
}
/* localdecomp:end func_L01_004ED860 */
