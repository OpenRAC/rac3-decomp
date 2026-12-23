/* NTSC-U counterpart of func_L39_005210A0 (src/levels/shared/L39_005203E0.c): PAL's C with NTSC-U names and 60 Hz values (1.4f -> 1.1666667f; 19, 17, 13, 8, 18 -> 23, 20, 16, 9, 21). */
#include "common.h"

typedef int u128_t __attribute__((mode(TI)));
typedef struct {
    u128_t v0, v1, v2;
    u128_t matrix[3];
} Local_51FC18;

typedef struct __attribute__((packed)) { s32 values[2]; } Pair;

/* declared by functions of L39_0051F740.c, which this file was cut from */
extern void func_L39_005BA378(void *, void *, s32);
extern void func_00388830(void *, void *, f32);
extern void func_00388758(void *, void *, void *);
extern void func_003886E8(void *, void *, f32);
extern void func_L39_0051FF78(char *);
extern void func_L39_005201C8(char *);

#include "vu0.h"
#include "structs/moby.h"
/* localdecomp:start func_L39_00520C08 */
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
extern u8 D_L39_004998A0[];
extern u8 D_L39_004702E0[];
extern Cfg_005210A0 D_L39_0049C950[];
extern vu0_v4 D_L39_0025F860;
extern f32 D_L39_0024AAB0,D_L39_0024AAC0;
__asm__(".extern D_L39_0024AAB0, 4");
__asm__(".extern D_L39_0024AAC0, 4");
extern void func_L39_00619D58(void *,void *);
extern void func_L01_00441E00(void *,s32,s32,s32,s32);
extern void func_003888C8(void *,void *,void *);
extern void func_00388830(void *,void *,f32);
extern void func_003886E8(void *,void *,f32);
extern void func_00388550(void *,void *,s32);
extern s32 func_L39_005FD580(void *,void *,s32,f32);
extern void func_L01_003F4D78(s32,void *,u32,void *,s32,s32,s32,f32,f32,f32,f32,f32,f32,f32);
extern f32 func_00388730(void *,void *);
extern struct Moby *func_L39_00644AA0(void *,void *,void *,f32,f32,f32,f32,f32,s32);
extern u8 *func_0037E0B8(void *);
extern s32 func_L39_00637548(void *);
extern u32 func_003894A0(u32,u32,f32);
extern f32 func_003887C8(void *,void *);
extern u32 func_L39_0061B008(void *);
extern s32 func_L39_00670988(void *,s32,s32,void *);
extern s32 func_L39_00670B50(void *,s32);
extern void func_L39_0061F5C0(void *,s32);
extern void func_003BE4F0(void *,s32,s32,s32);
extern s32 func_L01_003F0118(void *,void *);
extern void *func_L39_0061AA60(u32);
extern void func_L39_005F0CE0(s32,s32,void *);
extern s32 func_003CE740(void *, void *, s32, void *, void *);
extern f32 func_00388770(void *);
extern s32 func_L39_00646268(void *,s32);
extern void func_L39_00533110(void *,void *,void *,void *,s32,s32,f32);
extern void func_L39_00521B48(void *);
extern void func_L01_004026A0(void (*)(void *),void *);
extern void func_L39_00521728();
extern void func_L39_0061FAE8(void *);
extern void func_L01_003F0338(s32,void *);
extern s32 func_L01_003F0080(s32,void *);
#define DECODE_005210A0(out, keyp, buf) DECODE_TO_005210A0(out, keyp, buf, (buf).b)
#define DECODE_TO_005210A0(out, keyp, buf, dst) { \
    u8 *key = (keyp); u8 *dst_; s32 n_, k_, m_, i_; \
    if (*(key) == 0) out = 0; \
    else { \
        n_ = *(key); m_ = n_ + 1; k_ = ((s32)(key) - n_) & 7; \
        dst_ = (dst); \
        for (i_ = 0; i_ < 40; i_ += 5) *dst_++ = D_L39_004998A0[m_ + ((k_ + i_) & 7) * 255]; \
        (buf).w[0] ^= (u32)(key); \
        (buf).w[1] ^= (buf).w[0]; \
        out = (buf).w[1]; \
    } }

static __inline__ Cfg_005210A0 *cfg_005210A0(void *g, s32 id) {
    return func_L39_00646268(g, id) ? &D_L39_0049C950[D_L39_0049C950[id].b21] : &D_L39_0049C950[id];
}

static __inline__ void sprite_005210A0(Player_005210A0 *g, void *self, u32 col, void *pos, s32 id, f32 scale) {
    if (g->b1A14) func_L01_003F4D78(g->b24C9, self, col, pos, id, -1, 4, scale, 0.0f, 90.0f, 0.5f, 0.5f, 40.0f, 40.0f);
}

void func_L39_00520C08(struct Moby *o) {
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
    s32 eight;
    vu0_v4 *direction;
    vu0_v4 *direction2;
    u8 *cb;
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
        func_L39_00619D58(o, &p->player);
        p->h66 = 1;
    }
    player = p->player;
    DECODE_005210A0(decoded, &player->key, a);
    second = &p->origin[1];
    right = &o->matrix[1];
    if ((decoded ^ 1) == 0) player->vtable->set(player, 0x1D, 1, 0, 1);
    if (o->prev_seq == o->cur_seq && (o->anim_flags & 2)) func_L01_00441E00(o, 1, 0, 2, 0);
    target = 0;
    func_003888C8(&a.v, &D_L39_0024AAB0, o->matrix);
    vec_add_ab(&a.v, &a.v, &o->position);
    p->origin[0] = a.v;
    func_003888C8(&b, &D_L39_0024AAC0, o->matrix);
    eight = 8; /* FAKEMATCH: stand-in operand for the constant 8 in the status tests (permuter) */
    vec_add_ab(&b, &b, &o->position);
    p->origin[1] = b;
    direction = &p->direction;
    func_00388830(direction, right, -1.0f);
    if (player->f1310) {
        func_00388550(&c.v, p->h64 ? second : &p->origin[0], 0x10);
        vec_sub_ab(&p->direction, &player->v12B0, &c.v);
        if (player->f1250 > 0.8f) {
            sprite_005210A0(player, o, func_L39_005FD580(&player->f1338, &player->f133C, 1, 150.0f), 0, 0x56, 0.7f);
            target = player->target;
        } else {
            sprite_005210A0(player, o, func_L39_005FD580(&player->f1338, &player->f133C, 0, 150.0f), 0, 0x56, 0.7f);
            if (func_00388730(direction, right) > 0.0f) func_00388830(direction, player->camera + 0x200, 20.0f);
            else func_00388830(direction, direction, 20.0f);
        }
    } else {
        direction2 = direction; /* FAKEMATCH: second name for direction, read before the store (permuter) */
        p->direction = player->v3B0;
        func_00388830(direction2, direction, 20.0f);
        target = func_L39_00644AA0(player, p, direction, 0.05235988f, 0.05235988f, 35.0f, 0.7853982f, 0.6108652353286743f, 1);
    }
    if (player->b1A08) {
        func_00388830(direction, right, -20.0f);
        target = 0;
    }
    if (target) {
        p->target_pos = *(vu0_v4 *)&target->position;
        target_data = func_0037E0B8(target);
        cb = c.b; /* FAKEMATCH: decode destination taken before the target_data test (permuter) */
        if (target_data) {
            func_003886E8(&c.v, &target->matrix[2], *(f32 *)(target_data + 0x10));
            vec_add_ab(&p->target_pos, &p->target_pos, &c.v);
        }
        DECODE_TO_005210A0(decoded, &player->key, c, cb);
        if ((decoded ^ 0x1D) != 0) {
            ratio = (player->f1250 - 0.8f) / 0.19999999f;
            if (ratio > 1.0f) ratio = 1.0f;
            else if (ratio < 0.0f) ratio = 0.0f;
            charged = func_L39_00637548(player);
            {
            register s32 col __asm__("$16");
            register void *tpos __asm__("$22");
            register void *arg __asm__("$5");
            if (charged) col = func_003894A0(0xFF0FFFFF, 0xFF0F0FFF, ratio);
            else col = 0xFF0F0FFF;
            arg = &p->target_pos;
            tpos = arg;
            /* FAKEMATCH: tpos (not arg) as the argument: arg is already $5, so passing it emits a dead $5 = $5 copy;
             * that one extra insn grows gcse's expression hash table (371 -> 373 buckets) and rotates the spill slots */
            f = func_003887C8(player->camera, tpos) / 150.0f;
            sprite_005210A0(player, o, col, tpos, 0x26, fabs_asm(0.9f - f * 0.65f));
            }
            if (charged) {
                if (target_data) {
                d = func_003887C8(p, &p->target_pos);
                func_003886E8(&c.v, &player->v1240, (d / 1.1666667f) * 0.8f);
                vec_add_ab(&p->target_pos, &p->target_pos, &c.v);
            }
                func_00388550(&c.v, p->h64 ? second : &p->origin[0], 0x10);
                vec_sub_ba(&p->direction, &p->target_pos, &c.v);
                func_00388830(&p->direction, &p->direction, 20.0f);
                p->target_id = func_L39_0061B008(target);
                p->target = target;
            } else {
                if (target_data) {
                d = func_003887C8(p, &p->target_pos);
                func_003886E8(&c.v, &player->v1240, (d / 1.1666667f) * 0.8f);
                vec_add_ab(&p->target_pos, &p->target_pos, &c.v);
            }
                func_00388550(&c.v, p->h64 ? second : &p->origin[0], 0x10);
                vec_sub_ba(&p->direction, &p->target_pos, &c.v);
                func_00388830(&p->direction, &p->direction, 20.0f);
                p->target_id = func_L39_0061B008(target);
                p->target = target;
            }
        } else {
            func_00388550(&c.v, p->h64 ? second : &p->origin[0], 0x10);
            vec_sub_ba(&p->direction, &p->target_pos, &c.v);
            func_00388830(&p->direction, &p->direction, 20.0f);
            p->target_id = func_L39_0061B008(target);
            p->target = target;
        }
    } else {
        p->target = 0;
        p->target_id = 0xFFFFFFFF;
    }
    /* FAKEMATCH: colour (dead here) reused for the status result, a stand-in for a separate local (permuter) */
    colour = func_L39_00670988(player->a1A40, 0, 1, &hit);
    if (((u8)func_L39_00670B50(player->a1A40, 0) && player->f470 >= 23) || colour == eight || colour == 4) {
        /* FAKEMATCH: 20 (PAL 17) pinned to $a0 (statement-expression pin), as in retail */
        p->h50 = ({ register s32 k __asm__("$4") = 20; k; });
        /* FAKEMATCH: h52 loaded into a $v1 pin (block scope; costs no extra insn) */
        { register s16 t __asm__("$3") = p->h52; p->h52 = t + 1; }
        /* FAKEMATCH: barrier keeps sh 0x52 before sw 0x6c, so the 0x6c store goes into the bne delay slot */
        __asm__ volatile("");
        p->counter = 0;
        if (colour == eight) {
            func_L39_0061F5C0(player, -1);
            o->anim_speed = 3.0f;
            if (o->cur_seq != 2) func_003BE4F0(o, 2, 0, 0);
            o->anim_speed = 3.0f;
            p->h66 = 1;
            p->sound = func_L01_003F0118(D_L39_004702E0, player->sound);
            other = 0;
            if (hit.target_id != 0xFFFFFFFF) {
                handle = func_L39_0061AA60(hit.target_id);
                if (handle) other = (*(VTable_005210A0 **)((u8 *)handle + 0x14))->object(handle);
            }
            func_00388550(&previous, p->h64 ? second : &p->origin[0], 0x10);
            p->h64 = !p->h64;
            if (other) {
                aim.x = hit.point[0]; aim.y = hit.point[1]; aim.z = hit.point[2]; aim.w = 0.0f;
                vec_add_ab(&aim, &aim, &other->position);
                vec_sub_ab(&c.v, &aim, &previous);
                func_00388830(&c.v, &c.v, 1.1666667f);
            } else {
                c.v.x = hit.normal[0]; c.v.y = hit.normal[1]; c.v.z = hit.normal[2]; c.v.w = 0.0f;
                func_003886E8(&aim, right, -1.0f);
                func_00388830(&c.v, &c.v, 1.0f);
                if (func_00388730(&c.v, &aim) < 0.866f) c.v = aim;
                func_003886E8(&c.v, &c.v, 1.1666667f);
            }
            func_L39_005F0CE0(3, 0, o);
            if (func_003CE740(&o->position, &previous, 0, (void *)({ register Player_005210A0 *pl __asm__("$3") = p->player; pl->f424; }), 0)) {
                vec_sub_ba(&aim, &D_L39_0025F860, &o->position);
                f = func_00388770(&aim);
                func_00388830(&aim, &aim, f - 0.05f);
                vec_add_ab(&previous, &aim, &o->position);
                func_00388830(&c.v, right, -1.1666667f);
            }
            func_L39_00533110(o, player, &previous, &c.v, 0x10001, 1, cfg_005210A0(player, 1)->f30);
            func_L01_004026A0(func_L39_00521B48, o);
            func_L39_00521728(o);
        } else if (colour == 4 && p->h66 == 1) {
            func_L39_005F0CE0(4, 0, o);
            p->h66 = 0;
        }
    } else {
        p->counter++;
        if (player->f30C >= 16 && p->counter >= 9) func_L39_0061FAE8(player);
        if (p->counter >= 21) p->h66 = 1;
        if (p->h50 <= 0) p->h52 = 0;
    }
    if (colour != eight || !player->b1A07) {
        if (p->sound >= 0) {
            func_L01_003F0338(p->sound, player->sound);
            p->sound = -1;
        }
    }
    if (p->sound > 0 && !func_L01_003F0080(p->sound - 1, player->sound)) p->sound = -1;
}
/* localdecomp:end func_L39_00520C08 */
