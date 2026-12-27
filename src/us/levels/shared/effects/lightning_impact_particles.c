#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "structs/shared_effects_records.h"
#include "common.h"
#include "vu0.h"

typedef struct {
    f32 v[4];
} __attribute__((aligned(16))) LightningImpactParticlesVec4;

#include "vu0.h"
typedef struct {
    /* 0x00 */ s32 v[2];
} LightningImpactParticlesCometSparkKinds;
extern f32 angle_add_us(f32, f32);
extern void vec_scale_us(f32 *, f32 *, f32);
typedef struct {
    f32 verts[4][4];
    u32 color[4];
    f32 uv[8];
    unsigned long unk_70;
    unsigned long tex;
    unsigned long reg80;
    unsigned long prim;
} LightningImpactParticlesGlowQuad;
extern f32 fast_atan2_us(f32 a, f32 b);
#include "vu0.h"
extern vu0_v4 D_L01_001E2A40_00399680;
typedef struct {
    u8 unk_00;
    u8 level;
    u8 pad2[0x4A];
    f32 unk_4C;
    u8 pad50[0xA0];
} MissileSpawnStats;
typedef struct {
    u8 unk_00;
    u8 level;
    u8 pad2[0x6A];
    f32 unk_6C;
    u8 pad70[0x80];
} MissileBlastStats;
typedef struct {
    /* 0x000 */ f32 x, y, z, w;
    /* 0x010 */ u8 pad[0x450];
} LightningImpactParticlesMissileCameraView;
extern f32 fast_atan2_us(f32, f32);
extern f32 rand_range_signed_us(f32, f32);
extern f32 rand_range_us(f32, f32);
extern void dir_from_angles_us(void *, f32, f32, f32);
extern f32 hero_gravity_down_us[];
#include "vu0.h"
#include "structs/moby.h"
#include "structs/weapon.h"
#include "structs/effects_types.h"


/* localdecomp:start func_L01_00399680 */
extern BoltHitTextureView particle_type_textures_us[1];
/* Effects where a lightning bolt hits: 20 rounds of a dark smoke puff and a spark thrown roughly
   toward the camera. */
void lightning_bolt_hit_effects_us(f32 *origin) {
    extern f32 fast_atan2_us(f32, f32);
    extern f32 rand_range_us(f32, f32);
    extern f32 rand_range_signed_us(f32, f32);
    extern f32 angle_add_us(f32, f32);
    extern void dir_from_angles_us(void *, f32, f32, f32);
    extern struct LightningBoltHitParticle *particle_spawn_smoke_us(void *, f32, f32, f32, f32, s32, void *, u32, s32);
    extern struct LightningBoltHitParticle *particle_spawn_ember_us(void *, void *, s32, s32, u32, s32, f32, f32, f32, f32, f32);
    vu0_v4 delta, velocity, position;
    f32 angle, lifetime, radius, pitch, yaw;
    s32 i, size;
    s32 alpha = 0x7F;
    s32 color;
    s32 flags = 0x44;
    struct LightningBoltHitParticle *p;
    struct LightningBoltHitParticleData *d;
    vec_sub_ab(&delta, &D_L01_001E2A40_00399680, origin);
    angle = fast_atan2_us(delta.x, delta.y);
    for (i = 0; i < 20; i++) {
        color = (alpha << 24) | 0xFF8040;
        vec_scale_us((f32 *)&velocity, hero_gravity_down_us, -(rand_range_us(0.2f, 3.0f) * 0.0166666675f));
        size = rand_range_signed_us(1.0f, 2.0f);
        lifetime = rand_range_us(0.3f, 0.75f) * 210000.0f;
        position.x = origin[0] + rand_range_signed_us(0.0f, 0.2f);
        position.y = origin[1] + rand_range_signed_us(0.0f, 0.2f);
        position.z = origin[2] + rand_range_signed_us(0.0f, 0.2f);
        p = particle_spawn_smoke_us(&position, 0.0f, 1.0f, 1.01f, lifetime, size, &velocity, 0x7F202020, 0);
        if (p != 0) {
            p->unk_0A = 90;
            d = (u8 *)p + 0x20;
            p->flags = flags;
            p->flags2 = flags;
            d->unk_1C = 5.0f;
            d->unk_04 = 3;
            d->unk_0A = 0x30;
            d->unk_0B = p->unk_0A;
        }
        radius = rand_range_us(1.0f, 2.0f);
        pitch = rand_range_us(0.0f, 1.39626336f);
        yaw = rand_range_signed_us(0.0f, 1.39626336f);
        yaw = angle_add_us(angle, yaw);
        dir_from_angles_us(&velocity, radius * 0.0166666675f, yaw, pitch);
        position.x = origin[0] + rand_range_signed_us(0.0f, 0.1f);
        position.y = origin[1] + rand_range_signed_us(0.0f, 0.1f);
        position.z = origin[2] + rand_range_signed_us(0.0f, 0.1f);
        lifetime = rand_range_us(0.1f, 0.3f) * 210000.0f;
        p = particle_spawn_ember_us(&position, &velocity, 30, alpha, color, size, lifetime, 500.0f, 1.0f, 0.0f, 0.0f);
        if (p != 0) p->unk_02 = particle_type_textures_us[0].unk_184[6];
    }
}
/* localdecomp:end func_L01_00399680 */
