#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "common.h"

#include "vu0.h"
#include "vu0.h"
extern vu0_v4 D_L01_001E1AC0_003649E8 __attribute__((section(".sdata")));
extern vu0_v4 D_L01_001E1AD0_003649E8 __attribute__((section(".sdata")));
extern s16 D_L01_001E1B10_003649E8[] __attribute__((section(".sdata")));
typedef struct {
    s16 ring;
    s16 seg;
    f32 dist;
    u8 pad8[4];
    s32 fast;
    f32 t;
    f32 rate;
    f32 speed;
    u8 *part;
} SuckVortexBolt;
extern f32 D_L01_001E1AE8[] __attribute__((section(".sdata")));
typedef struct {
    u8 pad0;
    u8 level;
    u8 pad2[0xEE];
} WeaponUpgradeRow;
void func_L01_00364180(void);
typedef struct {
    /* 0x00 */ f32 u, v;
} SuckArcUv;
extern void dir_from_angles_us(vu0_v4 *v, f32 a, f32 b, f32 c);
extern void func_L01_00364180();
#include "vu0.h"
typedef struct {
    s16 idx;
    s16 pad2;
    f32 len;
    u8 pad8[4];
    s32 flag;
    u8 pad10[12];
    u8 *obj;
} Rope;
extern s32 D_L01_001E1CC0, D_L01_001E1CC8, D_L01_001E1CCC, D_L01_001E1CD0, D_L01_001E1CD4, D_L01_001E1D00;
extern s32 D_L01_001E1B60[] __attribute__((section(".sdata")));
extern s32 D_L01_001E1B70[] __attribute__((section(".sdata")));
extern s32 D_L01_001E1B80_00366400[] __attribute__((section(".sdata")));
extern f32 D_L01_001E1C20, D_L01_001E1C28, D_L01_001E1C68;
extern s32 D_L01_001E1C24, D_L01_001E1C60, D_L01_001E1C6C;
extern u8 D_L01_001E1C70_00366400[] __attribute__((section(".sdata")));
extern u8 D_L01_001E1C74_00366400[] __attribute__((section(".sdata")));
extern u8 D_L01_001E1C80_00366400[] __attribute__((section(".sdata")));
extern vu0_q D_L01_001E1CE0_00366400 __attribute__((section(".sdata")));
extern vu0_q D_L01_001E1CF0_00366400 __attribute__((section(".sdata")));
extern void sound_stop_us(s32);
#define slot_free_00366400(self, h) { \
    if ((h) != -1 && (u8 *)((struct SoundSlot *)slot_00366400(h))->owner == (u8 *)(self) && ((struct SoundSlot *)slot_00366400(h))->state != 0) { \
        sound_stop_us(h); \
    } \
    (h) = -1; \
}
#define slot_bad_00366400(self, h) ((h) == -1 || (u8 *)((struct SoundSlot *)slot_00366400(h))->owner != (u8 *)(self) || ((struct SoundSlot *)slot_00366400(h))->state == 0)
#include "vu0.h"
extern vu0_v4 D_L01_001E1C40_00366BE0[1] __attribute__((section(".sdata")));
extern vu0_v4 D_L01_001E1C50_00366BE0[1] __attribute__((section(".sdata")));
extern vu0_q D_L01_001E1C30_00366CD0 __attribute__((section(".sdata")));
extern vu0_q D_L01_001E1C40 __attribute__((section(".sdata")));
extern vu0_q D_L01_001E1C50 __attribute__((section(".sdata")));
extern vu0_q D_L01_001E1C30[1] __attribute__((section(".sdata")));
#include "vu0.h"
#include "vu0.h"
extern s32 D_L01_001E1B80[] __attribute__((section(".sdata")));
extern vu0_v4 D_L01_001E1B90[] __attribute__((section(".sdata")));
extern vu0_v4 D_L01_001E1BD0[] __attribute__((section(".sdata")));
extern s32 D_L01_001E1C10[] __attribute__((section(".sdata")));
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
typedef struct {
    void (*unk_00)(void *, void *);
    void (*unk_04)(void *, void *, s32);
} BeamReceiverOps;
typedef struct {
    struct Hero *(*unk_00)(void *, void *);
    s32 (*unk_04)(void *, void *, void *);
} BeamSourceOps;
typedef struct {
    u8 pad0[0x18];
    struct Hero *unk_18;
    s16 unk_1C;
} BeamDamageRecord;
extern vu0_v4 D_L01_001E1C40_00367780[1] __attribute__((section(".sdata")));
extern struct Hero D_L01_001E1CE0_00367780 __attribute__((section(".sdata")));
extern vu0_v4 D_L01_001E1C50_00367780[1] __attribute__((section(".sdata")));
#include "vu0.h"
#include "vu0.h"
extern s32 D_L01_001E1B80_003687C8[] __attribute__((section(".sdata")));
extern s32 D_L01_001E1C10_003687C8[] __attribute__((section(".sdata")));
extern vu0_v4 D_L01_001E1B90_003687C8[] __attribute__((section(".sdata")));
extern vu0_v4 D_L01_001E1BD0_003687C8[] __attribute__((section(".sdata")));
extern vu0_v4 D_L01_001E1C40_00368B30 __attribute__((section(".sdata")));
extern vu0_v4 D_L01_001E1C50_00368B30 __attribute__((section(".sdata")));
#include "vu0.h"
#include "vu0.h"
extern vu0_q D_L01_001DD7F0[] __attribute__((section(".sdata")));
extern u8 zero_vector_us_l01[] __attribute__((section(".sdata")));
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "structs/globals_render.h"
#include "structs/weapon.h"
#include "structs/sound.h"
extern s32 suck_refract_roll_third_a, suck_refract_roll_third_b;
extern vu0_v4 D_L01_001E2A40_0036A560;


/* localdecomp:start func_L01_0036A560 */
#include "vu0.h"
extern f32 fast_atan2_us(f32, f32);
extern f32 rand_range_us(f32, f32);
extern f32 rand_range_signed_us(f32, f32);
extern f32 angle_add_us(f32, f32);
extern void particle_spawn_ember_us(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);

/* Where a Shock Blaster ray ends: throws 15 embers from around `end_pos`, within about 80 degrees
   of the direction to the camera. */
void shock_blaster_ray_end_us(vu0_v4 *origin) {
    vu0_v4 delta, velocity, position;
    f32 angle, speed, tilt, yaw;
    f32 life;
    s32 type, i;

    vec_sub_ab(&delta, &D_L01_001E2A40_0036A560, origin);
    angle = fast_atan2_us(delta.x, delta.y);
    for (i = 14; i >= 0; i--) {
        speed = rand_range_us(0.5f, 1.0f);
        type = rand_range_signed_us(1.0f, 2.0f);
        rand_range_us(0.05f, 0.2f);
        life = 210000.0f;
        tilt = rand_range_us(0.0f, 1.3962634f);
        yaw = angle_add_us(angle, rand_range_signed_us(0.0f, 1.3962634f));
        dir_from_angles_us(&velocity, speed * 0.0166666675f, yaw, tilt);
        position.x = origin->x + rand_range_signed_us(0.0f, 0.1f);
        position.y = origin->y + rand_range_signed_us(0.0f, 0.1f);
        position.z = origin->z + rand_range_signed_us(0.0f, 0.1f);
        particle_spawn_ember_us(&position, &velocity, 30, 127, 0x7F7F7F, type,
            rand_range_us(0.05f, 0.2f) * life, 500.0f, 1.0f, 0.0f, 2.0f);
    }
}
/* localdecomp:end func_L01_0036A560 */
