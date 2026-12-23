#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001d6694.h"
#include "names/variants/levels/shared/hero/hero_point_in_front.h"

typedef struct {
    char pad0[0x10];
    u8 count;
} Anim;
typedef struct {
    char pad0[0x48];
    Anim *anims[1];
} Class;
typedef struct {
    char pad0[0x24];
    Class *cls;
    char pad28[0x40 - 0x28];
    u8 unk40;
    u8 unk41;
    u8 unk42;
    u8 unk43;
    s32 unk44;
    char pad48[0x58 - 0x48];
    s32 unk58;
    s32 unk5C;
} Moby;
typedef struct {
    char data[0x600];
} Buf;
typedef struct {
    u8 pad0[0xC20];
    s32 xC20;
    s32 xC24;
    s32 xC28;
} hero_t;
typedef struct {
    u8 pad0[0x20];
    u8 b32;
    u8 pad21[0x34 - 0x21];
    u16 h52;
    u8 pad36[0xAA - 0x36];
    s16 h170;
} M_50C8E8;
typedef struct {
    M_50C8E8 *p[3];
    u8 padC[0x28 - 0xC];
    s32 w40;
    u8 pad2C[0x50 - 0x2C];
} HeroItemMobySlot;
typedef struct {
    u8 pad0[0xBF8];
    M_50C8E8 *p3064;
    u8 padBFC[0x1200 - 0xBFC];
    HeroItemMobySlot e[1];
    u8 pad1250[0x12FC - 0x1250];
    M_50C8E8 *p4860;
    u8 pad1300[0x1A24 - 0x1300];
    M_50C8E8 *p6692;
    u8 pad1A28[0x25E4 - 0x1A28];
    u8 b9700;
} HeroItemMobys;
typedef struct {
    u8 pad0[0x44];
    s16 h68;
    u8 pad46[0x1A0 - 0x46];
    M_50C8E8 *arr[1];
} PlayingScene;
typedef struct {
    u8 pad0[0x20];
    s16 h32;
} K_50C8E8;
typedef struct {
    f32 m[16];
} HeroMatrix;
typedef struct {
    f32 v[4];
} V_0050D430;
typedef struct {
    f32 v[4];
} __attribute__((aligned(16))) Vec4_50D4D8;
typedef struct {
    u8 pad0[64];
    Vec4_50D4D8 m;
    u8 pad50[9636];
    u8 b25F4;
} G_50D4D8;
typedef int u128_t __attribute__((mode(TI)));
typedef union {
    u128_t q;
    f32 f[4];
} Vec4;
typedef struct {
    u8 m0[64];
    u8 m40[9716 - 64];
    u8 mode;
} S_50D530;
typedef struct {
    f32 m0[4][4];
    f32 m1[4][4];
    u8 pad[0x25F4 - 0x80];
    u8 mode;
} HeroGravityFrame;
typedef struct {
    f32 v[4];
} __attribute__((aligned(16))) Vec4_00511618;
typedef struct {
    u8 m0[64];
    u8 m40[9716 - 64];
    u8 mode;
} S_50D870;
typedef struct {
    u8 pad[138];
    u16 h8A;
    u8 pad2[240 - 140];
} WeaponRowAmmo;
typedef struct {
    u8 pad0[0x8A];
    u16 h8A;
    u8 pad8C[0xF0 - 0x8C];
} S_50DA08;
typedef struct {
    u8 arr[0x40];
} S_50DA08a;
typedef struct {
    s32 arr[0x40];
} S_50DA08b;
typedef struct {
    u8 pad0[52];
    s32 x34;
} G_0050F828;

typedef struct {
    u8 pad0[0x78];
    s32 color78;
} TintedMoby;
typedef struct {
    u8 pad0[0x1340];
    TintedMoby *p1340;
    TintedMoby *p1344;
    TintedMoby *p1348;
    u8 pad134C[0x1390 - 0x134C];
    TintedMoby *p1390;
    u8 pad1394[0x2890 - 0x1394];
    f32 f2890;
    f32 f2894;
    f32 f2898;
    f32 f289C;
} HeroItemPulseState;

typedef struct JointLayer {
    u8 pad0;
    u8 hooked;
    u8 pad2[0x1E];
    f32 scale[3];
    u8 pad2C[0x14];
} JointLayer;

extern s32 game_mode_current;

/* localdecomp:start func_L01_00511038 */
typedef struct { f32 x,y,z,w; } __attribute__((aligned(16))) Vector_00511038;
extern hero_t hero;
/* Builds a point at a distance and angle in the hero's frame, at the given height, rotates it by
   his matrix and, if add_position is set, adds his position. */
void hero_point_in_front(char *target, s32 add_position, f32 magnitude, f32 angle, f32 height) {
 extern f32 fast_cos(f32);
 extern f32 fast_sin(f32);
 extern void vec4_transform(V_0050D430 *, V_0050D430 *, HeroMatrix *);
 f32 *out = (f32 *)target;
 out[0] = fast_cos(angle) * magnitude;
 out[1] = fast_sin(angle) * magnitude;
 out[2] = height;
 vec4_transform((V_0050D430 *)out, (V_0050D430 *)out, (HeroMatrix *)&hero);
 if (add_position) {
  __asm__("lqc2 $vf2, %1\n\tlqc2 $vf1, %0\n\tvadd.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, %0"
          : "+m"(*(Vector_00511038 *)out)
          : "m"(*(Vector_00511038 *)((u8 *)&hero + 0x80))
          : "vf1", "vf2");
 }
}
/* localdecomp:end func_L01_00511038 */

/* localdecomp:start func_L01_005110E8 */
#include "vu0.h"
extern hero_t hero;
/* Turns a point given in the hero's frame (x forward, y left, z up) into world axes and, if
   translate is set, adds his position. */
void hero_point_local(V_0050D430 *out, int translate, float x, float y, float z) {
    extern void vec4_transform(V_0050D430 *, V_0050D430 *, HeroMatrix *);
    HeroMatrix *matrix = (HeroMatrix *)&hero;
    qzero(out);
    out->v[0] = x;
    out->v[1] = y;
    out->v[2] = z;
    vec4_transform(out, out, matrix);
    if (translate) {
        __asm__("lqc2 $vf2, %1\n\tlqc2 $vf1, %2\n\tvadd.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, %0"
            : "=m"(*out) : "m"(*(V_0050D430 *)((u8 *)matrix+0x80)), "m"(*out) : "vf1", "vf2");
    }
}
/* localdecomp:end func_L01_005110E8 */

/* localdecomp:start func_L01_00511158 */
extern void hero_lower_along_up(f32);
/* Raises a point by height along the hero's up (`hero_lower_along_up` with the height negated). The
   out and point pointers pass straight through. */
void hero_raise_along_up(f32 height) {
    hero_lower_along_up(-height);
}
/* localdecomp:end func_L01_00511158 */

/* localdecomp:start func_L01_00511178 */
/* Moves a point the given distance forward along the facing of the hero's body moby, using its
   yaw in gravity mode 0 and its full rotation otherwise. */
void hero_offset_forward(Vec4 *out, Vec4 *in, f32 distance) {
    extern f32 fast_cos(f32);
    extern f32 fast_sin(f32);
    extern void matrix_from_angles(HeroMatrix *, u8 *);
    extern void vec4_transform(V_0050D430 *, V_0050D430 *, HeroMatrix *);
    HeroMatrix rotation;
    Vec4 offset;
    u8 *ratchet=(u8 *)&hero;
    switch(ratchet[0x25F4]) {
        case 0:
            out->q=in->q;
            out->f[0]+=fast_cos(*(f32 *)(*(u8 **)(ratchet+0x25C0)+0xF8))*distance;
            out->f[1]+=fast_sin(*(f32 *)(*(u8 **)(ratchet+0x25C0)+0xF8))*distance;
            break;
        case 1:
        case 2:
            offset.f[0]=fast_cos(0.0f)*distance;
            offset.f[1]=fast_sin(0.0f)*distance;
            offset.f[2]=0.0f;
            matrix_from_angles(&rotation, *(u8 **)(ratchet+0x25C0)+0xF0);
            vec4_transform((V_0050D430 *)&offset,(V_0050D430 *)&offset,&rotation);
            __asm__("lqc2 $vf1, %1\n\tlqc2 $vf2, %2\n\tvadd.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, %0" : "=m"(*out) : "m"(*in), "m"(offset) : "vf1", "vf2");
            break;
    }
}
/* localdecomp:end func_L01_00511178 */

/* localdecomp:start func_L01_00511280 */
#include "vu0.h"
/* Moves a point the given height along the hero's up: z in gravity mode 0, else the body moby's
   z axis. */
void hero_offset_up(Vec4 *out,Vec4 *in,f32 height) {
    extern void matrix_from_angles(HeroMatrix *,u8 *);
    extern void vec4_transform(V_0050D430 *,V_0050D430 *,HeroMatrix *);
    HeroMatrix rotation;
    Vec4 offset;
    u8 *ratchet=(u8 *)&hero;
    s32 mode=ratchet[0x25F4];
    switch(mode) {
    case 0:
        out->q=in->q;
        out->f[2]+=height;
        break;
    case 1:
    case 2:
        qzero(&offset);
        offset.f[2]=height;
        matrix_from_angles(&rotation,*(u8 **)(ratchet+0x25C0)+0xF0);
        vec4_transform((V_0050D430 *)&offset,(V_0050D430 *)&offset,&rotation);
        __asm__("lqc2 $vf1, %1\n\tlqc2 $vf2, %2\n\tvadd.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, %0"
             : "=m"(*out) : "m"(*in),"m"(offset) : "vf1","vf2");
        break;
    }
}
/* localdecomp:end func_L01_00511280 */

/* localdecomp:start func_L01_00511320 */
extern void vec_set_length(void *, void *, f32);
extern f32 vec3_dot(void *, void *);
extern void vec_scale(void *, void *, f32);

static __inline__ void sub_00511320(Vec4 *d, Vec4 *a, Vec4 *b) {
    __asm__("lqc2 $vf1, %1\n\tlqc2 $vf2, %2\n\tvsub.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, %0"
            : "=m"(*d) : "m"(*a), "m"(*b) : "vf1", "vf2");
}

/* Removes from a vector its component along the hero's up, leaving the part in his ground plane. */
void hero_remove_up_component(Vec4 *out, Vec4 *in) {
    Vec4 up_part;
    u8 *ratchet = (u8 *)&hero;

    switch (ratchet[0x25F4]) {
    case 0:
        out->q = in->q;
        out->f[2] = 0.0f;
        break;
    case 1:
        vec_set_length(&up_part, ratchet + 0x2C0, 1.0f);
        vec_scale(&up_part, &up_part, vec3_dot(&up_part, in));
        sub_00511320(out, in, &up_part);
        break;
    case 2:
        vec_scale(&up_part, ratchet + 0x2E0, vec3_dot(ratchet + 0x2E0, in));
        sub_00511320(out, in, &up_part);
        break;
    }
}
/* localdecomp:end func_L01_00511320 */

/* localdecomp:start func_L01_00511408 */
extern hero_t hero;
extern f32 vec_length_xy(V_0050D430 *);
extern void matrix_from_angles(HeroMatrix *, u8 *);
extern void matrix_transpose_rotation(HeroMatrix *, HeroMatrix *);
extern void vec4_transform(V_0050D430 *, V_0050D430 *, HeroMatrix *);
/* Returns the length of a vector across the hero's up (its horizontal length in his frame). */
f32 hero_frame_length_xy(V_0050D430 *vector) {
    u8 *ratchet = ((u8 *)&(*(HeroItemMobys *)&hero));
    HeroMatrix rotation, inverse;
    V_0050D430 local;
    switch (ratchet[9716]) {
    case 0:
        return vec_length_xy(vector);
    case 1:
    case 2:
        matrix_from_angles(&rotation, *(u8 **)(ratchet + 9664) + 240);
        matrix_transpose_rotation(&inverse, &rotation);
        vec4_transform(&local, vector, &inverse);
        return vec_length_xy(&local);
    }
    return 0.0f;
}
/* localdecomp:end func_L01_00511408 */

/* localdecomp:start func_L01_005114B0 */
extern hero_t hero;
extern void vec_rotate_by_matrix(Vec4_50D4D8 *, f32 *, Vec4_50D4D8 *);
/* Returns a vector's component along the hero's up: z in gravity mode 0, else z after turning it
   into his frame. */
f32 hero_up_component(f32 *vector) {
    Vec4_50D4D8 local;
    switch ((*(G_50D4D8 *)&hero).b25F4) {
    case 0:
        return vector[2];
    case 1:
    case 2:
        vec_rotate_by_matrix(&local, vector, &(*(G_50D4D8 *)&hero).m);
        return local.v[2];
    }
    return 0.0f;
}
/* localdecomp:end func_L01_005114B0 */

/* localdecomp:start func_L01_00511508 */
extern void vec4_transform(V_0050D430 *, V_0050D430 *, HeroMatrix *);
extern hero_t hero;



/* Copies a vector with its component along the hero's up replaced by the given value. */
void hero_set_up_component(Vec4 *out, Vec4 *in, f32 height) {
    S_50D530 *ratchet = &(*(S_50D530 *)&hero);
    s32 gravity_mode = ratchet->mode;

    if (gravity_mode == 0) {
        out->q = in->q;
        out->f[2] = height;
        return;
    }
    if (gravity_mode < 0) {
        return;
    }
    if (gravity_mode < 3) {
        ((void (*)(Vec4 *, Vec4 *, void *))vec4_transform)(out, in, ratchet->m40);
        out->f[2] = height;
        ((void (*)(Vec4 *, Vec4 *, void *))vec4_transform)(out, out, ratchet->m0);
    }
}
/* localdecomp:end func_L01_00511508 */

/* localdecomp:start func_L01_00511588 */
extern void vec4_transform(V_0050D430 *, V_0050D430 *, HeroMatrix *);
extern hero_t hero;

extern void set_vector_length_xy(f32 *, f32 *, f32);

/* Sets the length of a vector's part across the hero's up, keeping the component along it. */
void hero_frame_set_length_xy(f32 *out, f32 *in, f32 length) {
    switch ((*(HeroGravityFrame *)&hero).mode) {
    case 0:
        set_vector_length_xy(out, in, length);
        break;
    case 1:
    case 2:
        ((void (*)(f32 *, f32 *, void *))vec4_transform)(out, in, (*(HeroGravityFrame *)&hero).m1);
        set_vector_length_xy(out, out, length);
        ((void (*)(f32 *, f32 *, void *))vec4_transform)(out, out, (*(HeroGravityFrame *)&hero).m0);
        break;
    }
}
/* localdecomp:end func_L01_00511588 */

/* localdecomp:start func_L01_00511618 */
extern void vec4_transform(V_0050D430 *, V_0050D430 *, HeroMatrix *);
extern hero_t hero;


/* Copies a vector with its component along the hero's up multiplied by scale. */
void hero_scale_up_component(Vec4_00511618 *out, Vec4_00511618 *in, f32 scale)
{
    u8 *ratchet = ((u8 *)&hero);

    switch (ratchet[9716]) {
    case 0:
        *out = *in;
        out->v[2] *= scale;
        break;
    case 1:
    case 2:
        ((void (*)(Vec4_00511618 *, Vec4_00511618 *, void *))vec4_transform)(out, in, ratchet + 64);
        out->v[2] *= scale;
        ((void (*)(Vec4_00511618 *, Vec4_00511618 *, void *))vec4_transform)(out, out, ratchet);
        break;
    }
}
/* localdecomp:end func_L01_00511618 */

/* localdecomp:start func_L01_005116A8 */
extern void vec4_transform(V_0050D430 *, V_0050D430 *, HeroMatrix *);
extern hero_t hero;

/* Scales a vector's two components across the hero's up. In gravity mode 0 it scales result in
   place and ignores source; in modes 1 and 2 it reads source, scales it in the hero's frame and
   writes to result. */
void hero_scale_across_up(f32 *result, f32 *source, f32 scale) {
    u8 *ratchet = ((u8 *)&hero);

    switch (ratchet[9716]) {
    case 0:
        result[0] = result[0] * scale;
        result[1] = result[1] * scale;
        break;
    case 1:
    case 2:
        ((void (*)(f32 *, f32 *, void *))vec4_transform)(result, source, ratchet + 64);
        result[0] = result[0] * scale;
        result[1] = result[1] * scale;
        ((void (*)(f32 *, f32 *, void *))vec4_transform)(result, result, ratchet);
        break;
    }
}
/* localdecomp:end func_L01_005116A8 */

/* localdecomp:start func_L01_00511748 */
extern hero_t hero;
extern f32 hero_up_component(f32 *a0);

/* hero_ticks_to_apex: the height of the top of his arc from pos and vel, and the whole ticks until it */
f32 hero_ticks_to_apex(f32 gravity, f32 *pos, f32 *vel, s32 *ticks) {
    s32 apex_ticks;
    s32 rise_ticks;
    f32 apex;

    /* the hero's gravity mode, as `hero_up_component` reads it */
    switch ((*(G_50D4D8 *)&hero).b25F4) {
    case 0:
        /* n ticks of speed vel.z, losing gravity a tick: the drop is gravity * n(n+1)/2 */
        apex_ticks = vel[2] / gravity;
        apex = pos[2] + vel[2] * (f32)apex_ticks - (f32)((apex_ticks * apex_ticks + apex_ticks) >> 1) * gravity;
        if (ticks != 0) {
            *ticks = apex_ticks;
        }
        return apex;
    case 1:
    case 2:
        rise_ticks = hero_up_component(vel) / gravity;
        if (ticks != 0) {
            *ticks = rise_ticks;
        }
        return pos[2] + vel[2] * 0.5f;
    }
    return 0.0f;
}
/* localdecomp:end func_L01_00511748 */

/* localdecomp:start func_L01_00511848 */
extern f32 vec_length_xy(V_0050D430 *);
extern void vec4_transform(V_0050D430 *, V_0050D430 *, HeroMatrix *);
extern hero_t hero;


extern f32 fast_atan2(f32, f32);

/* Returns a vector's angle from the hero's ground plane, atan2 of its up component and its
   length across up. */
f32 hero_frame_angle_from_up(Vec4 *vector)
{
    S_50D870 *ratchet = &(*(S_50D870 *)&hero);
    s32 gravity_mode = ratchet->mode;
    Vec4 local;

    if (gravity_mode == 0) {
        return fast_atan2(vector->f[2], ((f32 (*)(Vec4 *))vec_length_xy)(vector));
    }
    if (gravity_mode < 0) {
        return 0.0f;
    }
    if (gravity_mode >= 3) {
        return 0.0f;
    }
    local.q = vector->q;
    ((void (*)(Vec4 *, Vec4 *, void *))vec4_transform)(&local, &local, ratchet->m40);
    return fast_atan2(local.f[2], ((f32 (*)(Vec4 *))vec_length_xy)(&local));
}
/* localdecomp:end func_L01_00511848 */

/* localdecomp:start func_L01_005118D0 */

extern s32 held_item[];
extern u8 item_weapon_rows[];
extern WeaponRowAmmo weapon_table_l01[];
extern s32 item_ammo[];

/* Takes n rounds from an item (-1 means the held one). Returns 1 on success, 0 if there are not
   enough; an item with no maximum always succeeds. */
s32 ammo_use(s32 item, s32 rounds) {
    if (item == -1) {
        item = held_item[0];
    }
    if ((item_weapon_rows[item] + weapon_table_l01)->h8A == 0) {
        return 1;
    }
    if (item_ammo[item] < rounds) {
        return 0;
    }
    item_ammo[item] -= rounds;
    return 1;
}
/* localdecomp:end func_L01_005118D0 */

/* localdecomp:start func_L01_00511950 */
/* Returns the item number unchanged. ammo_add uses the result to choose whose rounds to change. */
s32 item_ammo_owner(s32 item) {
    return item;
}
/* localdecomp:end func_L01_00511950 */

/* localdecomp:start func_L01_00511958 */
extern u8 item_weapon_rows[];
extern s32 item_ammo[];
extern WeaponRowAmmo weapon_table_l01[];

/* Adds rounds to an item, capped at its weapon row's maximum. Returns the number that did not
   fit. */
s32 ammo_add(s32 item, s32 rounds) {
    s32 ammo_item = item_ammo_owner(item);
    s32 *ammo = &item_ammo[ammo_item];
    WeaponRowAmmo *row;
    s32 total = *ammo + rounds;

    *ammo = total;
    row = &weapon_table_l01[item_weapon_rows[ammo_item]];
    if (row->h8A != 0) {
        s32 overflow = total - row->h8A;
        if (overflow <= 0) {
            return 0;
        }
        *ammo = row->h8A;
        return overflow;
    }
    return 0;
}
/* localdecomp:end func_L01_00511958 */

/* localdecomp:start func_L01_005119E0 */
extern s32 item_ammo[];
extern WeaponRowAmmo weapon_table_l01[];
extern u8 item_weapon_rows[];



extern s32 held_item[];

/* Returns an item's rounds (-1 means the held one), or 1 for an item without ammo. */
s32 ammo_get(s32 item) {
    if (item == -1) {
        item = held_item[0];
    }
    if (((*(S_50DA08a *)&item_weapon_rows).arr[item] + ((S_50DA08 *)&weapon_table_l01))->h8A == 0) {
        return 1;
    }
    return (*(S_50DA08b *)&item_ammo).arr[item];
}
/* localdecomp:end func_L01_005119E0 */

/* localdecomp:start func_L01_00511A40 */
extern hero_t hero;
extern void hero_change_state(s32, s32);

/* Stores a goal position, yaw and flag for the hero and puts him in state 0x66, which walks him
   there, unless he is already in states 0x66 to 0x69. */
void hero_move_to(u128_t *position, s32 flag, f32 yaw) {
    u128_t *goal = (u128_t *)((char *)&hero + 0x1B40);
    char *ratchet = (char *)goal - 0x1B40;

    *goal = *position;
    *(f32 *)(ratchet + 0x1B4C) = yaw;
    *(s32 *)(ratchet + 0x1B50) = flag;
    if ((u32)(*(s32 *)(ratchet + 0x25C4) - 0x66) >= 4) {
        hero_change_state(0x66, 2);
    }
}
/* localdecomp:end func_L01_00511A40 */

LINKER_REMNANT("asm/levels", func_L01_00511A90);

/* localdecomp:start func_L01_00511A98 */
extern int hero_state[];
/* Reports how far a forced move (hero_move_to) has got: 2 in state 0x68, 1 in states 0x66, 0x67
   and 0x69, else 0. */
s32 hero_move_to_status(void)
{
    s32 state = hero_state[0];
    if (state == 104) goto two;
    if (state > 104) goto right;
    if (state < 102) goto zero;
    goto one;
right:
    if (state != 105) goto zero;
    return 1;
two:
    return 2;
one:
    return 1;
zero:
    return 0;
}
/* localdecomp:end func_L01_00511A98 */

/* localdecomp:start func_L01_00511AE8 */
extern hero_t hero;
extern void hero_change_state(s32, s32);

/* Changes to state 0 when the hero's value at +0x170 (probably his speed) is under 0.054 or he
   is in state 0x69, else to state 3. */
void hero_state_stop_or_run(void) {
    u8 *ratchet = ((u8 *)&hero);

    if (*(f32 *)(ratchet + 0x170) < 0.054000005f) {
        hero_change_state(0, 1);
    } else if (*(s32 *)(ratchet + 0x25C4) == 0x69) {
        hero_change_state(0, 1);
    } else {
        hero_change_state(3, 1);
    }
}
/* localdecomp:end func_L01_00511AE8 */

/* localdecomp:start func_L01_00511B50 */
#include "vu0.h"

typedef struct {
    u32 b0 : 1;
    u32 b1 : 1;
} CarryPinFlags;

static __inline__ u8 *hero_00511B50(void)
{
    return (u8 *)&hero;
}

/* Carries the hero with the moving platform he stands on or last left: adds its move this frame
   to his velocity and its turn to his yaw, pinning him in the platform's frame while he stands
   still. Off the platform the last carry dies away. */
void hero_platform_carry(void)
{
    extern u8 *moby_moving_collision();
    extern f32 vec_length(void *);
    extern f32 fast_cos(f32);
    extern f32 fast_sin(f32);
    extern f32 fast_atan2(f32, f32);
    extern f32 angle_sub(f32, f32);
    extern f32 angle_add(f32, f32);
    extern f32 approach_float(f32 *, f32, f32);
    extern void set_vector_length_xy(f32 *, f32 *, f32);
    extern s32 moby_carry_pose(void *, void *, void *, void *, void *, void *);
    extern s32 moby_pin_set(void *, void *, void *, void *, void *, void *);
    extern s32 moby_pin_apply(void *, void *, void *, void *, void *, void *);
    Vec4 t0, t10, t20, t30, t40, t50, t60, t70, t80, t90, tA0;
    f32 carry_z, carry_length;
    u8 *collision;
    s32 carry_mode = 0;
    s32 can_pin = 0;
    f32 air_frames = 0.0f;
    f32 old_yaw = *(f32 *)(hero_00511B50() + 0x98);

    if (*(s32 *)(hero_00511B50() + 0x25CC) == 0 || *(s32 *)(hero_00511B50() + 0x25CC) == 12) {
        can_pin = *(s32 *)(hero_00511B50() + 0x25C4) != 0x68;
    }
    if (*(s32 *)(hero_00511B50() + 0x25CC) == 4) {
        if (hero_00511B50()[0x46C] != 0) {
            can_pin = 1;
        }
    }
    if (*(s16 *)(hero_00511B50() + 0x36E) == 0) {
        if (*(s32 *)(hero_00511B50() + 0x35C) != 0) {
            carry_mode = 1;
            if (*(s32 *)(hero_00511B50() + 0x3C0) != *(s32 *)(hero_00511B50() + 0x35C)) {
                ((CarryPinFlags *)(hero_00511B50() + 0x3C4))->b0 = 0;
            }
            *(s32 *)(hero_00511B50() + 0x3C0) = *(s32 *)(hero_00511B50() + 0x35C);
        } else {
            *(s32 *)(hero_00511B50() + 0x3C0) = 0;
            *(s32 *)(hero_00511B50() + 0x3C4) &= ~1;
            *(s32 *)(hero_00511B50() + 0x3C4) &= ~2;
        }
    } else if (*(s32 *)(hero_00511B50() + 0x25C4) == 0x1B && *(s32 *)(hero_00511B50() + 0x538) != 0) {
        *(s32 *)(hero_00511B50() + 0x3C0) = *(s32 *)(hero_00511B50() + 0x538);
        carry_mode = 1;
    } else if (*(s32 *)(hero_00511B50() + 0x25CC) == 3 && *(s32 *)(hero_00511B50() + 0x538) != 0) {
        *(s32 *)(hero_00511B50() + 0x3C0) = *(s32 *)(hero_00511B50() + 0x538);
        carry_mode = 1;
    } else if (*(s32 *)(hero_00511B50() + 0x3C0) != 0) {
        air_frames = (f32)*(s16 *)(hero_00511B50() + 0x36E);
        carry_mode = 1;
        if (*(s32 *)(hero_00511B50() + 0x25CC) == 4) {
            if (*(s32 *)(hero_00511B50() + 0x1B8) >= *(s16 *)(hero_00511B50() + 0x47C) - 1) {
                if (air_frames < 2.0f) {
                    air_frames = 2.0f;
                }
            }
        }
    } else {
        *(s32 *)(hero_00511B50() + 0x3C0) = 0;
        *(s32 *)(hero_00511B50() + 0x3C4) &= ~1;
        *(s32 *)(hero_00511B50() + 0x3C4) &= ~2;
    }

    if (carry_mode == 0) {
        return;
    }
    collision = moby_moving_collision(*(s32 *)(hero_00511B50() + 0x3C0));
    if (collision == 0) {
        return;
    }

    if ((can_pin && vec_length(hero_00511B50() + 0x160) == 0.0f && *(s16 *)(hero_00511B50() + 0x36E) == 0 && *(s16 *)(hero_00511B50() + 0x216) == 0)
        || *(s32 *)(hero_00511B50() + 0x25CC) == 3) {
        if ((hero_00511B50()[0x3C4] ^ 1) & 1) {
            if (*(s32 *)(hero_00511B50() + 0x25CC) == 3) {
                f32 pi;

                t20.q = *(u128_t *)(hero_00511B50() + 0x500);
                pi = 3.1415925f;
                t20.f[0] += fast_cos(angle_add(*(f32 *)(hero_00511B50() + 0x524), pi)) * *(f32 *)(hero_00511B50() + 0x284);
                t20.f[1] += fast_sin(angle_add(*(f32 *)(hero_00511B50() + 0x524), pi)) * *(f32 *)(hero_00511B50() + 0x284);
                if (hero_00511B50()[0x25E4] == 0) {
                    t20.f[2] -= -1.43f;
                } else {
                    t20.f[2] -= -2.5f;
                }
                moby_carry_pose(*(void **)(hero_00511B50() + 0x25C0), *(void **)(hero_00511B50() + 0x3C0), hero_00511B50() + 0x500, hero_00511B50() + 0x90, &t30, &t40);
                moby_carry_pose(*(void **)(hero_00511B50() + 0x25C0), *(void **)(hero_00511B50() + 0x3C0), &t20, hero_00511B50() + 0x90, &t20, &t40);
                moby_pin_set(*(void **)(hero_00511B50() + 0x25C0), *(void **)(hero_00511B50() + 0x3C0), hero_00511B50() + 0x500, hero_00511B50() + 0x90, hero_00511B50() + 0x370, &t40);
                moby_pin_set(*(void **)(hero_00511B50() + 0x25C0), *(void **)(hero_00511B50() + 0x3C0), &t20, hero_00511B50() + 0x90, hero_00511B50() + 0x390, &t40);
            } else if (*(s32 *)(collision + 0x3C) & 4) {
                moby_pin_set(*(void **)(hero_00511B50() + 0x25C0), *(void **)(hero_00511B50() + 0x3C0), hero_00511B50() + 0x80, hero_00511B50() + 0x90, hero_00511B50() + 0x370, &t20);
            } else {
                moby_carry_pose(*(void **)(hero_00511B50() + 0x25C0), *(void **)(hero_00511B50() + 0x3C0), hero_00511B50() + 0x80, hero_00511B50() + 0x90, &t30, &t40);
                moby_pin_set(*(void **)(hero_00511B50() + 0x25C0), *(void **)(hero_00511B50() + 0x3C0), &t30, &t40, hero_00511B50() + 0x370, &t20);
            }
            *(s32 *)(hero_00511B50() + 0x3C4) |= 1;
        }
    } else {
        *(s32 *)(hero_00511B50() + 0x3C4) &= ~1;
    }

    if (can_pin && *(f32 *)(hero_00511B50() + 0x1A4) == 0.0f && *(s16 *)(hero_00511B50() + 0x36E) == 0) {
        if (!(*(s32 *)(hero_00511B50() + 0x3C4) & 2)) {
            moby_pin_set(*(void **)(hero_00511B50() + 0x25C0), *(void **)(hero_00511B50() + 0x3C0), hero_00511B50() + 0x80, hero_00511B50() + 0x90, &t20, hero_00511B50() + 0x380);
            *(s32 *)(hero_00511B50() + 0x3C4) |= 2;
        }
    } else {
        *(s32 *)(hero_00511B50() + 0x3C4) &= ~2;
    }

    if (*(s32 *)(hero_00511B50() + 0x3C4) & 3) {
        carry_mode = 2;
    }
    qzero(&t20);
    qzero(&t30);
    /* Off the ground: bleed off the remembered carry, unless the collision flags (bit 2) keep
       the hero riding rigidly. */
    if (air_frames != 0.0f) {
        s32 collision_flags;
        f32 len = vec_length_xy((void *)(hero_00511B50() + 0x3B0));

        collision_flags = *(s32 *)(collision + 0x3C);
        carry_z = *(f32 *)(hero_00511B50() + 0x3B8);
        carry_length = len;
        if (!(collision_flags & 2)) {
            f32 k = 2.0f;

            if (collision_flags & 0x10) {
                k = 20.0f;
            }
            if (hero_00511B50()[0x25E4] == 5) {
                if (k < 23.0f) {
                    k = 23.0f;
                }
            }
            k *= 0.00040000002f;
            approach_float(&carry_z, 0.0f, air_frames * 0.010000001f);
            approach_float(&carry_length, 0.0f, k * air_frames);
            if (hero_00511B50()[0x25E4] == 5 && *(s32 *)(hero_00511B50() + 0x25CC) == 4) {
                if (carry_z < 0.0f) {
                    carry_z = 0.0f;
                }
            }
            set_vector_length_xy(t20.f, (f32 *)((u8 *)&hero + 0x3B0), carry_length);
            t20.f[2] = carry_z;
        } else if (*(s32 *)(hero_00511B50() + 0x3C0) != 0) {
            moby_carry_pose(*(void **)(hero_00511B50() + 0x25C0), *(void **)(hero_00511B50() + 0x3C0), hero_00511B50() + 0x80, hero_00511B50() + 0x90, &t0, &t10);
            if (*(s16 *)(hero_00511B50() + 0x226) == 0) {
                *(u128_t *)(hero_00511B50() + 0x90) = t10.q;
            }
            vec_sub_ab(&t20, &t0, (u8 *)&hero + 0x80);
            *(u128_t *)(hero_00511B50() + 0x3B0) = t20.q;
        } else {
            t20.q = *(u128_t *)(hero_00511B50() + 0x3B0);
        }
        t30.q = t20.q;
    } else if (carry_mode == 1) {
        moby_carry_pose(*(void **)(hero_00511B50() + 0x25C0), *(void **)(hero_00511B50() + 0x3C0), hero_00511B50() + 0x80, hero_00511B50() + 0x90, &t0, &t10);
        if (*(s16 *)(hero_00511B50() + 0x226) == 0) {
            *(u128_t *)(hero_00511B50() + 0x90) = t10.q;
        }
        vec_sub_ab(&t20, &t0, (u8 *)&hero + 0x80);
        *(u128_t *)(hero_00511B50() + 0x3B0) = t20.q;
    } else if (carry_mode == 2) {
        moby_carry_pose(*(void **)(hero_00511B50() + 0x25C0), *(void **)(hero_00511B50() + 0x3C0), hero_00511B50() + 0x80, hero_00511B50() + 0x90, &t40, &t50);
        moby_pin_apply(*(void **)(hero_00511B50() + 0x25C0), *(void **)(hero_00511B50() + 0x3C0), hero_00511B50() + 0x370, hero_00511B50() + 0x380, &t60, &t70);
        moby_pin_apply(*(void **)(hero_00511B50() + 0x25C0), *(void **)(hero_00511B50() + 0x3C0), hero_00511B50() + 0x390, hero_00511B50() + 0x380, &t80, &t90);
        if (*(s16 *)(hero_00511B50() + 0x226) == 0) {
            s32 s = *(s32 *)(hero_00511B50() + 0x25C4);

            if ((s == 1 || s == 0x1D) && hero_00511B50()[0x25E5] != 0) {
                *(f32 *)(hero_00511B50() + 0x98) = t50.f[2];
            } else if (*(s32 *)(hero_00511B50() + 0x3C4) & 2) {
                *(f32 *)(hero_00511B50() + 0x98) = t70.f[2];
            } else {
                *(f32 *)(hero_00511B50() + 0x98) = t50.f[2];
            }
        }
        if (*(s32 *)(hero_00511B50() + 0x3C4) & 1) {
            if (*(s32 *)(hero_00511B50() + 0x25CC) == 3) {
                tA0.f[0] = fast_cos(*(f32 *)(hero_00511B50() + 0x524)) * 0.45f;
                tA0.f[1] = fast_sin(*(f32 *)(hero_00511B50() + 0x524)) * 0.45f;
                tA0.f[2] = 0.0f;
                vec_add_ab(&tA0, &tA0, &t80);
                if (hero_00511B50()[0x25E4] == 0) {
                    tA0.f[2] += -1.43f;
                } else {
                    tA0.f[2] += -2.5f;
                }
                vec_sub_ab(&t20, &t40, (u8 *)&hero + 0x80);
                *(u128_t *)((u8 *)&hero + 0x500) = tA0.q;
                *(f32 *)((u8 *)&hero + 0x524) = fast_atan2(t60.f[0] - t80.f[0], t60.f[1] - t80.f[1]);
            } else {
                f32 len;

                vec_sub_ab(&t20, &t60, (u8 *)&hero + 0x80);
                len = vec_length(&t20);
                if (len < 0.0001f) {
                    *(u128_t *)(hero_00511B50() + 0x80) = t60.q;
                    qzero(&t20);
                } else if (2.0f < len) {
                    *(s32 *)(hero_00511B50() + 0x3C4) &= ~2;
                    *(s32 *)(hero_00511B50() + 0x3C4) &= ~1;
                    qzero(&t20);
                }
                vec_add_ba((u8 *)&hero + 0x500, (u8 *)&hero + 0x500, &t20);
                vec_sub_ab(&tA0, &t20, (u8 *)&hero + 0x150);
                if (0.1f < vec_length(&tA0)) {
                    *(s32 *)(hero_00511B50() + 0x3C4) &= ~1;
                }
            }
        } else {
            vec_sub_ba(&t20, &t40, (u8 *)&hero + 0x80);
            t30.q = t20.q;
        }
        *(u128_t *)((u8 *)&hero + 0x3B0) = t20.q;
    }
    vec_add_ba((u8 *)&hero + 0x100, (u8 *)&hero + 0x100, &t20);
    *(f32 *)(hero_00511B50() + 0x10C) = angle_sub(*(f32 *)(hero_00511B50() + 0x98), old_yaw);
}
/* localdecomp:end func_L01_00511B50 */

/* localdecomp:start func_L01_00512490 */
extern hero_t hero;
extern s32 spline_wall_push(s32 a0, u8 *a1, u8 *a2, f32 f);
/* Applies the spline boundary numbered at hero +0x2886 to the hero's position, with the radius
   at +0x284; when it pushes him back, sets the timer at +0x216 to 4. */
void hero_apply_path_limit(void) {
    u8 *ratchet = ((u8 *)&hero);
    if (spline_wall_push(*(s16 *)(ratchet + 10374), ratchet + 128, ratchet + 128, *(f32 *)(ratchet + 644))) {
        *(s16 *)(ratchet + 534) = 4;
    }
}
/* localdecomp:end func_L01_00512490 */

/* localdecomp:start func_L01_005124D8 */
extern f32 angle_add(f32, f32);
extern f32 fast_sin(f32);
extern s32 colour_lerp(s32, s32, f32);
extern void moby_colour_pulse(TintedMoby *, f32 *, s32, s32, f32);

/* Pulses the colors of the hero's item mobys in slots 4 and 5, advancing a phase for each one.
   Game mode 2 uses different colors and speeds. */
void hero_item_colors_update(void)
{
    TintedMoby *moby;

    moby = ((HeroItemPulseState *)&hero)->p1340;
    if (moby != 0) {
        if (game_mode_current == 2)
            ((HeroItemPulseState *)&hero)->f2890 = angle_add(((HeroItemPulseState *)&hero)->f2890, 0.0244346114f);
        else
            ((HeroItemPulseState *)&hero)->f2890 = angle_add(((HeroItemPulseState *)&hero)->f2890, 0.0418879057f);
        moby->color78 = colour_lerp(0xd2d2d2, 0x285050,
                                      fast_sin(((HeroItemPulseState *)&hero)->f2890) * 0.5f + 0.5f);
    }
    moby = ((HeroItemPulseState *)&hero)->p1344;
    if (moby != 0) {
        if (game_mode_current != 2) {
            f32 phase;
            s32 target_color;

            phase = angle_add(((HeroItemPulseState *)&hero)->f2894, 0.0593411946f);
            ((HeroItemPulseState *)&hero)->f2894 = phase;
            target_color = 0x1ee628;
            if (phase > 0.0f && phase < 1.9198622f) {
                target_color = 0x1e1ed2;
            }
            moby->color78 = colour_lerp(moby->color78, target_color, 0.07f);
        } else {
            ((HeroItemPulseState *)&hero)->f2894 = angle_add(((HeroItemPulseState *)&hero)->f2894, 0.0314159265f);
            moby->color78 = colour_lerp(0x1e1ed2, 0x1e1e50,
                                          fast_sin(((HeroItemPulseState *)&hero)->f2894) * 0.5f + 0.5f);
        }
    }
    if (((HeroItemPulseState *)&hero)->p1348 != 0) {
        if (game_mode_current == 2)
            moby_colour_pulse(((HeroItemPulseState *)&hero)->p1348, &((HeroItemPulseState *)&hero)->f2898, 0xdcdcdc, 0x323232, 0.0314159265f);
        else
            moby_colour_pulse(((HeroItemPulseState *)&hero)->p1348, &((HeroItemPulseState *)&hero)->f2898, 0xdcdcdc, 0x323232, 0.0488692228f);
    }
    moby = ((HeroItemPulseState *)&hero)->p1390;
    if (moby != 0) {
        f32 slot5_phase;
        s32 target_color;

        slot5_phase = angle_add(((HeroItemPulseState *)&hero)->f289C, 0.0593411946f);
        ((HeroItemPulseState *)&hero)->f289C = slot5_phase;
        target_color = 0x5a5a5a;
        if (slot5_phase > 0.0f && slot5_phase < 1.2217305f) {
            target_color = 0xaac8aa;
        }
        moby->color78 = colour_lerp(moby->color78, target_color, 0.15f);
    }
}
/* localdecomp:end func_L01_005124D8 */

/* localdecomp:start func_L01_00512750 */
extern PlayingScene playing_scene;
extern hero_t hero;
extern s32 game_mode_current;
extern void hero_spawn_item_mobys(void);
extern void hero_attach_matrices(s32);
extern void hero_place_item_mobys(s32);
extern void hero_item_colors_update(void);

#define MOBY_FLAGS(p) (*(u16 *)((u8 *)(p) + 52))

/* In game modes 2 and 6, keeps the hero and his items drawn: spawns the item mobys if missing,
   sets flag 0x800 on two moby classes, places the items, pulses their colors and unhides them. */
void hero_menu_model_update(s32 ratchet_moby) {
    u8 *moby;
    u8 *ratchet;
    u8 *moby_list;
    s32 i;
    u8 *shown;

    if (game_mode_current != 2 && game_mode_current != 6) {
        return;
    }
    ratchet = ((u8 *)&hero);
    if (*(u8 **)(ratchet + 4768) == 0) {
        hero_spawn_item_mobys();
    }
    moby_list = ((u8 *)&playing_scene);
    for (i = 0; i < *(s16 *)(moby_list + 68); i++) {
        moby = ((u8 **)(moby_list + 416))[i];
        if (moby != 0 && (*(s16 *)(moby + 170) == 1290 || *(s16 *)(moby + 170) == 3412)) {
            MOBY_FLAGS(moby) |= 0x800;
        }
    }
    hero_attach_matrices(ratchet_moby);
    hero_place_item_mobys(ratchet_moby);
    hero_item_colors_update();
    shown = ((u8 *)&hero);
    if (*(u8 **)(shown + 4768) != 0) MOBY_FLAGS(*(u8 **)(shown + 4768)) &= ~1;
    if (*(u8 **)(shown + 4688) != 0) MOBY_FLAGS(*(u8 **)(shown + 4688)) &= ~1;
    if (*(u8 **)(shown + 4692) != 0) MOBY_FLAGS(*(u8 **)(shown + 4692)) &= ~1;
    if (*(u8 **)(shown + 4928) != 0) MOBY_FLAGS(*(u8 **)(shown + 4928)) &= ~1;
    if (*(u8 **)(shown + 4932) != 0) MOBY_FLAGS(*(u8 **)(shown + 4932)) &= ~1;
    if (*(u8 **)(shown + 4936) != 0) MOBY_FLAGS(*(u8 **)(shown + 4936)) &= ~1;
    if (*(u8 **)(shown + 5008) != 0) MOBY_FLAGS(*(u8 **)(shown + 5008)) &= ~1;
}
/* localdecomp:end func_L01_00512750 */

/* localdecomp:start func_L01_005128D8 */
extern hero_t hero;

extern u8 *moby_spawn(s32 a0, s32 a1);
extern void hero_attach_matrices(s32 a0);
extern void hero_place_item_mobys(s32 a0);

/* Spawns the moby of class 1290 for item slot 2 if it is missing, sets it up, then poses the
   hero and places his items. */
void hero_model_slot2_item_spawn(s32 ratchet_moby) {
    u8 *ratchet = ((u8 *)&hero);
    u8 *g2;
    u8 *moby;
    u8 *p;

    *(s32 *)(ratchet + 4808) = 23;
    if (*(s32 *)(ratchet + 4768) == 0) {
        moby = moby_spawn(1290, 128);
        if (moby != 0) {
            *(s16 *)(moby + 50) = 32;
            moby[49] = 1;
            *(unsigned long *)(moby + 56) = 0x20202000000000L;
            *(u16 *)(moby + 52) |= 2;
            *(s32 *)(moby + 100) = 0;
            p = *(u8 **)(moby + 36);
            if (p != 0 && p[6] != 0) {
                moby[99] = 16;
            }
            *(u16 *)(moby + 52) |= 0x800;
            g2 = ((u8 *)&hero);
            *(u8 **)(g2 + 4768) = moby;
            *(s32 *)(g2 + 4804) = 2;
        }
    }
    hero_attach_matrices(ratchet_moby);
    hero_place_item_mobys(ratchet_moby);
}
/* localdecomp:end func_L01_005128D8 */

/* localdecomp:start func_L01_005129A8 */
extern f32 angle_add(f32, f32);
extern f32 fast_sin(f32);
extern s32 colour_lerp(s32, s32, f32);

/* Pulses the given moby's color between two greys, and copies the color to the item slot 2 moby. */
void hero_model_color_pulse(char *moby) {
    u8 *target = (u8 *)moby;
    u8 *g = ((u8 *)&hero);
    f32 phase;
    f32 blend;
    s32 color;
    u8 *item_moby;

    phase = angle_add(*(f32 *)(g + 0x2810), 0.073303834f);
    *(f32 *)(g + 0x2810) = phase;
    blend = fast_sin(phase) * 0.5f + 0.5f;
    color = colour_lerp(0x808C8C8C, 0x80464646, blend);
    *(s32 *)(target + 0x78) = color;
    item_moby = *(u8 **)(g + 0x12A0);
    if (item_moby != 0) {
        *(s32 *)(item_moby + 0x78) = color;
    }
}
/* localdecomp:end func_L01_005129A8 */

/* localdecomp:start func_L01_00512A30 */
extern u8 cheat_big_head;
extern u8 cheat_big_clank;
extern s32 hero_item_slot1_moby[];
__asm__(".extern D_L01_001DBD38, 4");
__asm__(".extern D_L01_001DBD3C, 4");
extern f32 hero_head_scale;
extern f32 big_clank_scale;
extern s32 hero_model_scale_layer;
extern u8 hero_model_scale_layer_hooked;
extern f32 hero_model_scale_x;
extern f32 hero_model_scale_y;
extern f32 hero_model_scale_z;
extern JointLayer hero_model_shrink_layers[];

extern void joint_layer_hook(char *, s32, void *);
extern void hero_model_slot2_item_spawn(s32);
extern void hero_model_color_pulse(char *);
extern void hero_menu_model_update(s32);

/* Sets up a hero model moby: hooks joint layers to scale parts of it (sizes depend on two option
   bytes and the class), then either spawns its item moby or updates its colors and items. */
void hero_model_setup(char *moby, int spawn_item)
{
    JointLayer *layer;
    int i;

    if (cheat_big_head)
        hero_head_scale = 1.57f;
    else
        hero_head_scale = 0.875f;
    if (cheat_big_clank)
        big_clank_scale = 1.8f;
    else
        big_clank_scale = 1.0f;
    if (hero_model_scale_layer_hooked == 0) {
        joint_layer_hook(moby, 24, &hero_model_scale_layer);
        if (*(short *)(moby + 0xAA) == 0xF6B) {
            hero_model_scale_x = 0.92f;
            (&hero_model_scale_x)[1] = 0.92f;
            hero_model_scale_z = 0.92f;
        } else {
            hero_model_scale_z = hero_head_scale;
            hero_model_scale_x = hero_head_scale * 0.97f;
            hero_model_scale_y = hero_head_scale * 0.97f;
        }
    }
    if (*(short *)(moby + 0xAA) == 0xF6B)
        return;
    if (spawn_item) {
        hero_model_slot2_item_spawn((s32)moby);
        return;
    }
    if (hero_item_slot1_moby[0]) {
        layer = hero_model_shrink_layers;
        for (i = 0; i < 2; i++, layer++) {
            if (layer->hooked == 0) {
                joint_layer_hook(moby, i + 22, layer);
                layer->scale[0] = 0.01f;
                layer->scale[1] = 0.01f;
                layer->scale[2] = 0.01f;
            }
        }
    }
    hero_model_color_pulse(moby);
    hero_menu_model_update((s32)moby);
}
/* localdecomp:end func_L01_00512A30 */

/* localdecomp:start func_L01_00512BE0 */

extern void hero_attach_matrices(s32);
extern void copy_matrix_rows3(void *, void *);
extern void refresh_moby_spatial_bounds_from_basis(void *);
extern void build_pose_frame(void *, void *, s32, s32, s32);
extern u8 hero_attach_position_4[];
extern u8 hero_prop_pose_buffer_1[];
extern u8 hero_prop_pose_buffer_2[];
extern u8 hero_prop_pose_buffer_3[];
extern u8 D_L01_001DBD60[];
extern u8 D_L01_001DBD70[];
extern u8 D_L01_001DBD88[];

/* Poses the hero, then places up to three mobys (any may be null) on three of his attach
   matrices and gives each a one-frame pose built into its own buffer. */
void hero_place_attached_mobys(s32 ratchet_moby, u8 *first, u8 *second, u8 *third) {
    u8 *attach_position;

    hero_attach_matrices(ratchet_moby);
    attach_position = hero_attach_position_4;
    *(u128_t *)(first + 16) = *(u128_t *)attach_position;
    copy_matrix_rows3(first + 192, attach_position - 48);
    refresh_moby_spatial_bounds_from_basis(first);
    build_pose_frame(D_L01_001DBD60, hero_prop_pose_buffer_1, *(s32 *)(first + 36), 0, ratchet_moby);
    *(u8 **)(first + 88) = hero_prop_pose_buffer_1;
    *(s32 *)(first + 68) = 0;
    *(u8 **)(first + 92) = hero_prop_pose_buffer_1;
    *(s32 *)(first + 64) = 0;
    if (second != 0) {
        *(u128_t *)(second + 16) = *(u128_t *)(attach_position - 128);
        copy_matrix_rows3(second + 192, attach_position - 176);
        refresh_moby_spatial_bounds_from_basis(second);
        build_pose_frame(D_L01_001DBD70, hero_prop_pose_buffer_2, *(s32 *)(second + 36), 0, ratchet_moby);
        *(u8 **)(second + 88) = hero_prop_pose_buffer_2;
        *(s32 *)(second + 68) = 0;
        *(u8 **)(second + 92) = hero_prop_pose_buffer_2;
        *(s32 *)(second + 64) = 0;
    }
    if (third != 0) {
        *(u128_t *)(third + 16) = *(u128_t *)(attach_position - 64);
        copy_matrix_rows3(third + 192, attach_position - 112);
        refresh_moby_spatial_bounds_from_basis(third);
        build_pose_frame(D_L01_001DBD88, hero_prop_pose_buffer_3, *(s32 *)(third + 36), 0, ratchet_moby);
        *(u8 **)(third + 88) = hero_prop_pose_buffer_3;
        *(s32 *)(third + 68) = 0;
        *(u8 **)(third + 92) = hero_prop_pose_buffer_3;
        *(s32 *)(third + 64) = 0;
    }
}
/* localdecomp:end func_L01_00512BE0 */
