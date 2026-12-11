/* k9/a3 retake4 (2026-12-10): unchanged at 72. Tested the idea that the first func_0038CF00 call was written in
 * both arms of the colour if/else and merged by jump2 cross-jumping (retail's `b` to the join plus the
 * `daddu s0,v0` shape looked like a cross-jumped tail; LESSONS rows 123/125/191). It is not that: the call (and
 * f's / 150.0f) in both arms gives 629, the call plus the sprite in both arms 654, the call alone in both arms
 * with / 150.0f after the join 630. The arms do merge, but the duplicated pseudos change local-alloc's order from
 * the first insn on (player moves from $s4 to $s6, the frame slots 0xA4..0xB4 shift, charged takes a stack slot
 * at 0xA0 instead of $fp), so the whole function reallocates. Whatever stopped cse1 from merging the sprite's
 * &p->target_pos with the call's argument in retail is not an arm duplication at the colour join. */
/* k9/b5 retake3 (2026-12-10): unchanged at 72. Mechanism of the target_pos rows (from -ds/-dG dumps): here
 * cse1 makes pseudo 300 = p+0x40 at the first func_0038CF00 call (insn 783, after code_label 780, the join of
 * the colour if/else), moves it into $a1, and reuses 300 for the inlined sprite's pos and every later use in
 * the same extended block, so 300 lives in $s1. Retail's `addiu $a1,$s2,0x40` + `move $s6,$a1` (and $s6 as the
 * sprite's $a3) is what gcse PRE gives when those later uses reach gcse as separate computations of
 * (plus p 64): PRE then inserts reaching reg = 300 after the first computation (300 dies there and ties to
 * $a1) and replaces the later ones with it. So in retail cse1 did not merge the sprite's &p->target_pos with
 * the call's. Spellings that do not change this (72, same bytes): (u8 *)p + 0x40 or (void *) casts at the
 * first call, a cast pos for the sprite, f split from the / 150.0f, a (void *) camera argument. */
/* func_L39_005210A0 near miss (k9, 2026-12-10): 72 differences, all register names (same instructions,
   same order, same frame 0x120). Rebuilt from the PAL assembly: PAL constants (f470 >= 19, h50 = 17,
   f30C >= 13, counter >= 8 / 18), func_L39_0061C4D0 takes two arguments (the 1 in $a2 is o->state's),
   func_L39_006472D0's int argument is last (as in func_L39_00549510), the config entry through the
   file family's inline (&D[D[1].b21] or &D[1], so +0x80 stays a separate addiu), and the vector
   arguments as &p->direction in the asm operands but the hoisted pointer in calls.
   The 0xA0 slot: retail spills func_L39_00639D90's result ("charged") and reloads it dead in the
   delay slot of `beqz target_data`. That is the trace of a second test of charged whose two arms
   compiled identically and were cross-jumped after reload (jump2), leaving only the reload: written
   here as `if (charged) {lead; aim} else {lead; aim}`. Only with the aim tail (cc88/vsub/cf68/
   target_id/target) in both arms does target outrank charged for $fp, so charged spills as in retail;
   with only the lead block duplicated charged takes $fp (567 diff). Using &p->direction in the arms'
   func_0038CF68 puts the four gcse pseudos in retail's slot order (second 0xA4, a1A40 0xA8,
   right 0xAC, &hit 0xB0).
   Still different: o is $s5 (retail $s4) with &b/&c in $s1/$s4 (retail $s5), the hoisted direction
   p+0x20 is $s6 (retail $s1) and &p->target_pos $s1 (retail $s6), the h50/h52 block's temporaries,
   and lw 0x58($s2) into $v0 (retail $v1). Retail forms &p->target_pos as `addiu $a1,$s2,0x40` with
   `move $s6,$a1` after the first func_0038CF00 (a gcse copy of the argument register: the later uses
   were not CSE'd to the first computation); here CSE keeps one pseudo from the first argument. */
#include "common.h"
#include "vu0.h"
#include "structs/moby.h"

/* localdecomp:start func_L39_005210A0 */
typedef struct Player_005210A0 Player_005210A0;
typedef union { vu0_v4 v; u32 w[4]; u8 b[16]; } Buf_005210A0;
typedef struct {
    u8 pad0[0x10];
    struct Moby *(*object)(void *);
    u8 pad14[0x20];
    void (*set)(void *,s32,s32,s32,s32);
} VTable_005210A0;
struct Player_005210A0 {
    u8 pad0[0x14];
    VTable_005210A0 *vtable;
    u8 pad18[0x2F4];
    s32 f30C;
    u8 pad310[0xA0];
    vu0_v4 v3B0;
    u8 pad3C0[0x64];
    s32 f424;
    u8 pad428[0x48];
    s32 f470;
    u8 pad474[0xDB8];
    struct Moby *target;
    u8 pad1230[0x10];
    vu0_v4 v1240;
    f32 f1250;
    u8 pad1254[0x5C];
    vu0_v4 v12B0;
    u8 pad12C0[0x50];
    s32 f1310;
    u8 pad1314[0x24];
    s32 f1338, f133C;
    u8 pad1340[0x6A4];
    u8 key;
    u8 pad19E5[0x22];
    u8 b1A07, b1A08;
    u8 pad1A09[0xB];
    u8 b1A14;
    u8 pad1A15[0x2B];
    u8 a1A40[0x10];
    u8 pad1A50[0xA79];
    u8 b24C9;
    u8 pad24CA[0x66];
    u8 *camera; void *sound;
};
typedef struct {
    vu0_v4 origin[2], direction;
    u8 pad30[0x10];
    vu0_v4 target_pos;
    s16 h50,h52;
    s32 sound;
    Player_005210A0 *player;
    u32 target_id;
    s16 h60,h62,h64,h66;
    s32 f68,counter;
    struct Moby *target;
} P_005210A0;
typedef struct {
    u8 pad0[0x2C];
    u32 target_id;
    f32 point[3], normal[3];
    u8 pad48[8];
} Hit_005210A0;
typedef struct { u8 pad0[0x21]; s8 b21; u8 pad22[0x30 - 0x22]; f32 f30; u8 pad34[0x80 - 0x34]; } Cfg_005210A0;
extern u8 D_L39_004997E0[];
extern u8 D_L39_004701E0[];
extern Cfg_005210A0 D_L39_0049C890[];
extern vu0_v4 D_L39_0025F760;
extern f32 D_L39_0024A9A0,D_L39_0024A9B0;
__asm__(".extern D_L39_0024A9A0, 4");
__asm__(".extern D_L39_0024A9B0, 4");
extern void func_L39_0061C4D0(void *,void *);
extern void func_L01_00444F38(void *,s32,s32,s32,s32);
extern void func_0038D000(void *,void *,void *);
extern void func_0038CF68(void *,void *,f32);
extern void func_0038CE20(void *,void *,f32);
extern void func_0038CC88(void *,void *,s32);
extern s32 func_L39_005FFD20(void *,void *,s32,f32);
extern void func_L01_003F6F20(s32,void *,u32,void *,s32,s32,s32,f32,f32,f32,f32,f32,f32,f32);
extern f32 func_0038CE68(void *,void *);
extern struct Moby *func_L39_006472D0(void *,void *,void *,f32,f32,f32,f32,f32,s32);
extern u8 *func_00382348(void *);
extern s32 func_L39_00639D90(void *);
extern u32 func_0038DBD8(u32,u32,f32);
extern f32 func_0038CF00(void *,void *);
extern u32 func_L39_0061D780(void *);
extern s32 func_L39_006732D0(void *,s32,s32,void *);
extern s32 func_L39_00673498(void *,s32);
extern void func_L39_00621D60(void *,s32);
extern void func_003C3A10(void *,s32,s32,s32);
extern s32 func_L01_003F2058(void *,void *);
extern void *func_L39_0061D1D8(u32);
extern void func_L39_005F33E0(s32,s32,void *);
extern s32 func_003D3CB0(void *, void *, s32, void *, void *);
extern f32 func_0038CEA8(void *);
extern s32 func_L39_00648AE0(void *,s32);
extern void func_L39_00533790(void *,void *,void *,void *,s32,s32,f32);
extern void func_L39_00521FE0(void *);
extern void func_L01_00404A10(void (*)(void *),void *);
extern void func_L39_00521BC0();
extern void func_L39_00622288(void *);
extern void func_L01_003F2278(s32,void *);
extern s32 func_L01_003F1FC0(s32,void *);
#define DECODE_005210A0(out, keyp, buf) { \
    u8 *key = (keyp); u8 *dst_; s32 n_, k_, m_, i_; \
    if (*(key) == 0) out = 0; \
    else { \
        n_ = *(key); m_ = n_ + 1; k_ = ((s32)(key) - n_) & 7; \
        dst_ = (buf).b; \
        for (i_ = 0; i_ < 40; i_ += 5) *dst_++ = D_L39_004997E0[m_ + ((k_ + i_) & 7) * 255]; \
        (buf).w[0] ^= (u32)(key); \
        (buf).w[1] ^= (buf).w[0]; \
        out = (buf).w[1]; \
    } }

static __inline__ Cfg_005210A0 *cfg_005210A0(void *g, s32 id) {
    return func_L39_00648AE0(g, id) ? &D_L39_0049C890[D_L39_0049C890[id].b21] : &D_L39_0049C890[id];
}

static __inline__ void sprite_005210A0(Player_005210A0 *g, void *self, u32 col, void *pos, s32 id, f32 scale) {
    if (g->b1A14) func_L01_003F6F20(g->b24C9, self, col, pos, id, -1, 4, scale, 0.0f, 90.0f, 0.5f, 0.5f, 40.0f, 40.0f);
}

void func_L39_005210A0(struct Moby *o) {
    Buf_005210A0 a;
    vu0_v4 b;
    Buf_005210A0 c;
    Hit_005210A0 hit;
    vu0_v4 previous, aim;
    struct Moby *target;
    struct Moby *other;
    u8 *target_data;
    void *handle;
    s32 colour;
    s32 charged;
    s32 status;
    vu0_v4 *direction;
    vu0_v4 *second;
    Vec4f *right;
    P_005210A0 *p = o->pvar;
    Player_005210A0 *player;
    u32 decoded;
    f32 ratio;
    f32 f;
    f32 d;
    if ((u8)o->state == 0) {
        o->pad_30[0] = 0xFF;
        p->sound = -1;
        p->h52 = 0;
        o->state = 1;
        func_L39_0061C4D0(o, &p->player);
        p->h66 = 1;
    }
    player = p->player;
    DECODE_005210A0(decoded, &player->key, a);
    direction = &p->direction;
    second = &p->origin[1];
    right = &o->matrix[1];
    if ((decoded ^ 1) == 0) player->vtable->set(player, 0x1D, 1, 0, 1);
    if (o->prev_seq == o->cur_seq && (o->anim_flags & 2)) func_L01_00444F38(o, 1, 0, 2, 0);
    target = 0;
    func_0038D000(&a.v, &D_L39_0024A9A0, o->matrix);
    vec_add_ab(&a.v, &a.v, &o->position);
    p->origin[0] = a.v;
    func_0038D000(&b, &D_L39_0024A9B0, o->matrix);
    vec_add_ab(&b, &b, &o->position);
    p->origin[1] = b;
    func_0038CF68(direction, right, -1.0f);
    if (player->f1310) {
        func_0038CC88(&c.v, p->h64 ? second : &p->origin[0], 0x10);
        vec_sub_ab(&p->direction, &player->v12B0, &c.v);
        if (player->f1250 > 0.8f) {
            sprite_005210A0(player, o, func_L39_005FFD20(&player->f1338, &player->f133C, 1, 150.0f), 0, 0x56, 0.7f);
            target = player->target;
        } else {
            sprite_005210A0(player, o, func_L39_005FFD20(&player->f1338, &player->f133C, 0, 150.0f), 0, 0x56, 0.7f);
            if (func_0038CE68(direction, right) > 0.0f) func_0038CF68(direction, player->camera + 0x200, 20.0f);
            else func_0038CF68(direction, direction, 20.0f);
        }
    } else {
        p->direction = player->v3B0;
        func_0038CF68(direction, direction, 20.0f);
        target = func_L39_006472D0(player, p, direction, 0.05235988f, 0.05235988f, 35.0f, 0.7853982f, 0.6108652353286743f, 1);
    }
    if (player->b1A08) {
        func_0038CF68(direction, right, -20.0f);
        target = 0;
    }
    if (target) {
        p->target_pos = *(vu0_v4 *)&target->position;
        target_data = func_00382348(target);
        if (target_data) {
            func_0038CE20(&c.v, &target->matrix[2], *(f32 *)(target_data + 0x10));
            vec_add_ab(&p->target_pos, &p->target_pos, &c.v);
        }
        DECODE_005210A0(decoded, &player->key, c);
        if ((decoded ^ 0x1D) != 0) {
            ratio = (player->f1250 - 0.8f) / 0.19999999f;
            if (ratio > 1.0f) ratio = 1.0f;
            else if (ratio < 0.0f) ratio = 0.0f;
            charged = func_L39_00639D90(player);
            if (charged) colour = func_0038DBD8(0xFF0FFFFF, 0xFF0F0FFF, ratio);
            else colour = 0xFF0F0FFF;
            f = func_0038CF00(player->camera, &p->target_pos) / 150.0f;
            sprite_005210A0(player, o, colour, &p->target_pos, 0x26, fabs_asm(0.9f - f * 0.65f));
            if (charged) {
                if (target_data) {
                d = func_0038CF00(p, &p->target_pos);
                func_0038CE20(&c.v, &player->v1240, (d / 1.4000001f) * 0.8f);
                vec_add_ab(&p->target_pos, &p->target_pos, &c.v);
            }
                func_0038CC88(&c.v, p->h64 ? second : &p->origin[0], 0x10);
                vec_sub_ba(&p->direction, &p->target_pos, &c.v);
                func_0038CF68(&p->direction, &p->direction, 20.0f);
                p->target_id = func_L39_0061D780(target);
                p->target = target;
            } else {
                if (target_data) {
                d = func_0038CF00(p, &p->target_pos);
                func_0038CE20(&c.v, &player->v1240, (d / 1.4000001f) * 0.8f);
                vec_add_ab(&p->target_pos, &p->target_pos, &c.v);
            }
                func_0038CC88(&c.v, p->h64 ? second : &p->origin[0], 0x10);
                vec_sub_ba(&p->direction, &p->target_pos, &c.v);
                func_0038CF68(&p->direction, &p->direction, 20.0f);
                p->target_id = func_L39_0061D780(target);
                p->target = target;
            }
        } else {
            func_0038CC88(&c.v, p->h64 ? second : &p->origin[0], 0x10);
            vec_sub_ba(&p->direction, &p->target_pos, &c.v);
            func_0038CF68(&p->direction, &p->direction, 20.0f);
            p->target_id = func_L39_0061D780(target);
            p->target = target;
        }
    } else {
        p->target = 0;
        p->target_id = 0xFFFFFFFF;
    }
    status = func_L39_006732D0(player->a1A40, 0, 1, &hit);
    if (((u8)func_L39_00673498(player->a1A40, 0) && player->f470 >= 19) || status == 8 || status == 4) {
        p->h50 = 17;
        p->h52++;
        p->counter = 0;
        if (status == 8) {
            func_L39_00621D60(player, -1);
            o->anim_speed = 3.0f;
            if (o->cur_seq != 2) func_003C3A10(o, 2, 0, 0);
            o->anim_speed = 3.0f;
            p->h66 = 1;
            p->sound = func_L01_003F2058(D_L39_004701E0, player->sound);
            other = 0;
            if (hit.target_id != 0xFFFFFFFF) {
                handle = func_L39_0061D1D8(hit.target_id);
                if (handle) other = (*(VTable_005210A0 **)((u8 *)handle + 0x14))->object(handle);
            }
            func_0038CC88(&previous, p->h64 ? second : &p->origin[0], 0x10);
            p->h64 = !p->h64;
            if (other) {
                aim.x = hit.point[0]; aim.y = hit.point[1]; aim.z = hit.point[2]; aim.w = 0.0f;
                vec_add_ab(&aim, &aim, &other->position);
                vec_sub_ab(&c.v, &aim, &previous);
                func_0038CF68(&c.v, &c.v, 1.4000001f);
            } else {
                c.v.x = hit.normal[0]; c.v.y = hit.normal[1]; c.v.z = hit.normal[2]; c.v.w = 0.0f;
                func_0038CE20(&aim, right, -1.0f);
                func_0038CF68(&c.v, &c.v, 1.0f);
                if (func_0038CE68(&c.v, &aim) < 0.866f) c.v = aim;
                func_0038CE20(&c.v, &c.v, 1.4000001f);
            }
            func_L39_005F33E0(3, 0, o);
            if (func_003D3CB0(&o->position, &previous, 0, (void *)p->player->f424, 0)) {
                vec_sub_ba(&aim, &D_L39_0025F760, &o->position);
                f = func_0038CEA8(&aim);
                func_0038CF68(&aim, &aim, f - 0.05f);
                vec_add_ab(&previous, &aim, &o->position);
                func_0038CF68(&c.v, right, -1.4000001f);
            }
            func_L39_00533790(o, player, &previous, &c.v, 0x10001, 1, cfg_005210A0(player, 1)->f30);
            func_L01_00404A10(func_L39_00521FE0, o);
            func_L39_00521BC0(o);
        } else if (status == 4 && p->h66 == 1) {
            func_L39_005F33E0(4, 0, o);
            p->h66 = 0;
        }
    } else {
        p->counter++;
        if (player->f30C >= 13 && p->counter >= 8) func_L39_00622288(player);
        if (p->counter >= 18) p->h66 = 1;
        if (p->h50 <= 0) p->h52 = 0;
    }
    if (status != 8 || !player->b1A07) {
        if (p->sound >= 0) {
            func_L01_003F2278(p->sound, player->sound);
            p->sound = -1;
        }
    }
    if (p->sound > 0 && !func_L01_003F1FC0(p->sound - 1, player->sound)) p->sound = -1;
}
/* localdecomp:end func_L39_005210A0 */
