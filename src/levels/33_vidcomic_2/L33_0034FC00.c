#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L33_0034FC00 */
extern f32 D_L33_001DD814;
__asm__(".extern D_L33_001DD814, 4");
extern s32 D_L33_001DD818;
__asm__(".extern D_L33_001DD818, 4");
extern s32 D_L33_001DD81C;
__asm__(".extern D_L33_001DD81C, 4");
extern f32 D_L33_001DD820;
__asm__(".extern D_L33_001DD820, 4");
extern f32 D_L33_001DD830;
__asm__(".extern D_L33_001DD830, 4");
extern f32 D_L33_001DD834;
__asm__(".extern D_L33_001DD834, 4");
extern f32 D_L33_001DD838;
__asm__(".extern D_L33_001DD838, 4");
extern f32 D_L33_001DD844;
__asm__(".extern D_L33_001DD844, 4");
extern f32 D_L33_001DD848;
__asm__(".extern D_L33_001DD848, 4");

typedef struct {
    u8 pad0[4];
    s32 color;
    s8 roll;
    u8 pad9;
    s16 frames_left;
    f32 scale;
    vu0_v4 pos;
} Pt_0034FC00;

typedef struct {
    u8 *owner;
    s32 active;
    s16 lifetime;
    u16 flags;
    u8 padC[2];
    u16 roll_params;
    f32 velocity_x;
    f32 velocity_z;
    u8 pad18[4];
    f32 accel_z;
} Em_0034FC00;

/* Particle update for the drops trailing a flying glob: on the first frame starts at a random
   point of the glob with a velocity that does not point along the glob's motion, then falls,
   fades in alpha with age, rolls and shrinks. */
void func_L33_0034FC00(u8 *particle, u8 *particle_data) {
    extern void func_00382580(void *, f32, f32);
    extern f32 func_0038CE68(void *, void *);
    extern void func_L02_003BA9F8(void *, void *, void *, void *);
    extern void func_0038CE20(void *, void *, f32);
    extern void func_0038CF68(void *, void *, f32);
    extern f32 func_003C4088(f32, f32, f32);
    extern s32 func_0038DBD8(s32, s32, f32);
    extern f32 func_L03_0034B148(s32, s32, f32);
    extern f32 func_003824E0(f32, f32);
    Pt_0034FC00 *drop = (Pt_0034FC00 *)particle;
    Em_0034FC00 *data = (Em_0034FC00 *)particle_data;
    u8 *owner;
    u8 *owner_velocity;
    s32 active;
    f32 radius;
    f32 roll_range;
    f32 base_roll;
    vu0_v4 offset;
    vu0_v4 velocity;
    vu0_v4 across;
    vu0_v4 along;

    if (data == 0) {
        return;
    }
    owner = data->owner;
    active = data->active;
    if (owner == 0) {
        return;
    }
    if (active == 0) {
        return;
    }
    owner_velocity = *(u8 **)(owner + 0x68);
    if (data->flags & 1) {
        if (owner_velocity == 0) {
            drop->frames_left = 0;
            return;
        }
        radius = D_L33_001DD814 * *(f32 *)(owner + 0xC) * 0.0009765625f;
        func_00382580(&offset, radius, radius);
        *(vu0_q *)&velocity = *(vu0_q *)&offset;
        if (func_0038CE68(&velocity, owner_velocity) < 0.0f) {
            func_L02_003BA9F8(&velocity, owner_velocity, &along, &across);
            func_0038CE20(&along, &along, -1.0f);
            vec_add_ab(&velocity, &along, &across);
        }
        vec_add_ba(&drop->pos, &offset, owner + 0x10);
        velocity.x = velocity.x * D_L33_001DD848;
        func_0038CF68(&velocity, &velocity, D_L33_001DD844);
        data->velocity_z = velocity.z;
        data->velocity_x = velocity.x;
        data->accel_z = func_003C4088(D_L33_001DD820, -D_L33_001DD820, velocity.z / D_L33_001DD844 * 0.5f + 0.5f);
        drop->color = func_0038DBD8(D_L33_001DD818, D_L33_001DD81C, func_003824E0(0.0f, 1.0f));
        drop->scale = func_003824E0(D_L33_001DD838, D_L33_001DD834);
    }
    data->velocity_z += data->accel_z;
    drop->pos.x += data->velocity_x;
    drop->pos.z += data->velocity_z;
    drop->color = (drop->color & 0xFFFFFF) | ((s32)((f32)drop->frames_left / (f32)data->lifetime * 128.0f) << 24);
    roll_range = D_L33_001DD830 * (f32)data->lifetime * (f32)(data->roll_params >> 8) * 0.00390625f;
    base_roll = (f32)(data->roll_params & 0xFF);
    drop->roll = (s32)func_003C4088(base_roll, base_roll + (base_roll + roll_range), func_L03_0034B148(drop->frames_left, data->lifetime, 0.0f)) % 256;
    drop->scale = drop->scale * ((f32)drop->frames_left / (f32)(drop->frames_left + 1));
}
/* localdecomp:end func_L33_0034FC00 */

/* localdecomp:start func_L33_0034FEE8 */
extern u8 *func_003C24B0(s32, s32);
extern void func_L01_00456160(u8 *, u8 *);
extern void func_003C7DD8(void *);
extern f32 func_003824E0(f32, f32);
extern f32 func_0038DB48(f32);
extern void func_L01_004450F0(void *, s32, s32);
extern void func_L03_0034B218(u8 *, s32, s32, f32, s32, void *);
extern s32 func_003A52A0(s32, s32, void *);
void func_L33_0034F9D8(u8 *, f32, f32, s32, s32, s32, f32, f32, f32);
extern void func_L31_003ABD70(u8 *, u8 *);
void func_L33_0034FC00(u8 *, u8 *);

typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) V_0034FEE8;

typedef struct {
    u8 obj[0x10];
    s32 val;
} E_0034FEE8;

extern E_0034FEE8 D_L33_001E1810 __attribute__((section(".sdata")));
extern E_0034FEE8 D_L33_001E1830 __attribute__((section(".sdata")));
extern s32 D_L33_001DD7D0;
__asm__(".extern D_L33_001DD7D0, 4");
extern s32 D_L33_001DD7D4;
__asm__(".extern D_L33_001DD7D4, 4");
extern f32 D_L33_001DD7DC;
__asm__(".extern D_L33_001DD7DC, 4");
extern f32 D_L33_001DD7E0;
__asm__(".extern D_L33_001DD7E0, 4");
extern s32 D_L33_001DD7F8;
__asm__(".extern D_L33_001DD7F8, 4");
extern s32 D_L33_001DD7FC;
__asm__(".extern D_L33_001DD7FC, 4");
extern f32 D_L33_001DD80C;
__asm__(".extern D_L33_001DD80C, 4");
extern s32 D_L33_001DD810;
__asm__(".extern D_L33_001DD810, 4");
extern s32 D_L33_001DD824;
__asm__(".extern D_L33_001DD824, 4");
extern s32 D_L33_001DD828;
__asm__(".extern D_L33_001DD828, 4");
extern s32 D_L33_001DD82C;
__asm__(".extern D_L33_001DD82C, 4");
extern f32 D_L33_001DD83C;
__asm__(".extern D_L33_001DD83C, 4");
extern s32 D_L33_001DD840;
__asm__(".extern D_L33_001DD840, 4");

typedef struct {
    V_0034FEE8 src;
    u8 pad10[4];
    f32 gravity;
    s32 f18;
    void *owner;
    f32 radius;
    s32 sound_handle;
    f32 spin;
    u8 pad2C[0x10];
    s32 split_class;
} P_0034FEE8;

typedef struct {
    u8 pad0[0x10];
    V_0034FEE8 pos;
    u8 pad20[3];
    u8 alpha;
    u8 *pclass;
    u8 pad28[4];
    f32 scale;
    u8 pad30[4];
    u16 flags;
    u8 pad36[0x68 - 0x36];
    P_0034FEE8 *pvars;
    u8 pad6C[0x98 - 0x6C];
    s32 f98;
    u8 pad9C[0xF0 - 0x9C];
    f32 rotX;
    f32 rotY;
    f32 rotZ;
} M_0034FEE8;

/* Spawns a glob (class 0x174B) at pos with the given velocity, owner, opacity, gravity, radius,
   size and spin; returns it or 0. A bouncy glob starts in state 2 with preset splitting,
   otherwise state 1, with a sound when asked. */
void *func_L33_0034FEE8(void *position, void *velocity, void *owner, s32 bouncy, s32 play_sound, f32 opacity, f32 gravity, f32 radius, f32 size, f32 spin) {
    M_0034FEE8 *glob;
    P_0034FEE8 *pvars;

    glob = (M_0034FEE8 *)func_003C24B0(0x174B, 0x80);
    if (glob == 0) {
        return 0;
    }
    func_L01_00456160((u8 *)glob, 0);
    glob->pos = *(V_0034FEE8 *)position;
    func_003C7DD8(glob);
    glob->flags &= ~5;
    glob->rotX = func_0038DB48(func_003824E0(-D_L33_001DD7DC, D_L33_001DD7DC));
    glob->rotY = func_0038DB48(func_003824E0(0.0f, 6.2831855f));
    glob->rotZ = func_0038DB48(func_003824E0(-D_L33_001DD7E0, D_L33_001DD7E0));
    glob->scale = size * *(f32 *)(glob->pclass + 0x24);
    glob->alpha = (s32)(opacity * 128.0f);
    if (glob->alpha < 0x7F) {
        glob->flags |= 8;
    }
    pvars = glob->pvars;
    *(vu0_q *)pvars = *(vu0_q *)velocity;
    pvars->gravity = gravity;
    pvars->f18 = D_L33_001DD7D4;
    pvars->owner = owner;
    pvars->radius = radius;
    pvars->sound_handle = -1;
    pvars->spin = spin;
    pvars->split_class = -1;
    glob->f98 = 0;
    func_L01_004450F0(glob, 1, -1);
    if (D_L33_001DD7D0 == 0) {
        func_L03_0034B218(D_L33_001E1810.obj, D_L33_001DD7F8, D_L33_001DD7FC, D_L33_001DD80C, D_L33_001DD810, (void *)func_L31_003ABD70);
        func_L03_0034B218(D_L33_001E1830.obj, D_L33_001DD828, D_L33_001DD82C, D_L33_001DD83C, D_L33_001DD840, (void *)func_L33_0034FC00);
        D_L33_001DD7D0 = 1;
        D_L33_001E1830.val = D_L33_001DD824;
    }
    if (bouncy) {
        func_L33_0034F9D8((u8 *)glob, 0.5f, -0.008f, 3, 5, 0x174B, 0.4f, 0.3f, 0.7f);
        func_L01_004450F0(glob, 2, -1);
    } else {
        if (play_sound) {
            func_003A52A0(0, 0, glob);
        }
        func_L01_004450F0(glob, 1, -1);
    }
    return glob;
}
/* localdecomp:end func_L33_0034FEE8 */
