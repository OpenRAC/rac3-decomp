#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/shared_weapons_records.h"
#include "structs/moby.h"
#include "structs/weapons_types.h"
#include "structs/particle.h"

/* localdecomp:start func_L39_00547818 */
#include "vu0.h"


extern void vec_rotate_axis_us(void *, void *, void *, f32);
extern void vec_scale_us(void *, void *, f32);
extern f32 rand_range_mp_us(f32, f32);
extern f32 angle_add_us(f32, f32);
extern f32 rand_range_signed_mp_us(f32, f32);
extern struct Particle *particle_spawn_smoke_us(void *, f32, f32, f32, f32, s32, void *, u32, s32);
extern struct Particle *particle_spawn_ember_us(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
extern void quaternion_from_axis_angle_us(void *, void *, f32);
extern void quat_rotate_vec_us(void *, void *, void *);
extern f32 func_L39_005B25C8_00547818(void);
extern void dir_from_angles_us(void *, f32, f32, f32);
extern s32 colour_swap_channels(u32, s32);
extern s32 rand_int_mp_us(s32, s32);
extern struct Particle *particle_spawn_fire_smoke_us(void *, void *, s32, s32, s32, s32, s32, s32, s32, f32);

typedef struct {
    /* 0x000 */ u8 pad_00[0x2D0];
    /* 0x2D0 */ s32 unk_2D0;
} WeaponMuzzleBlastFxMpData;


/* Spawns a burst of 20 smoke and ember particle pairs around a position, steered along a direction
 * rotated step by step around the source object's axis, then two sparks with random velocities. */
void weapon_muzzle_blast_fx_mp_us(struct Moby *self, vu0_v4 *pos) {
    vu0_v4 q;
    vu0_v4 dir;
    vu0_v4 up = { 0.3f, -1.0f, 0.0f };
    vu0_v4 center;
    vu0_v4 step;
    vu0_v4 p60;
    vu0_v4 drift;
    vu0_v4 off;
    vu0_v4 p90;
    u8 *p;
    f32 ang;
    f32 life;
    f32 scale;
    s32 i;
    s32 j;
    s32 n;
    struct Particle *e;
    SmokeData *sub;

    up.w = 1.0f;
    ang = 0.0f;
    p = ((WeaponMuzzleBlastFxVars *)self->pvar)->ratchet;
    if (p == 0) {
        return;
    }
    center = *pos;
    vec_rotate_axis_us(&up, p + 0x380, p + 0x390, DEG_TO_RAD(20.0f));
    dir = up;
    qzero(&drift);
    if (((WeaponMuzzleBlastFxMpData *)p)->unk_2D0 != 0) {
        vec_scale_us(&drift, p + 0x140, 1.7f);
    }
    vec_scale_us(&off, p + 0x380, 0.4f);
    vec_add_ab(&center, &center, &off);
    for (i = 0; i < 20; i++) {
        ang = angle_add_us(ang, rand_range_mp_us(0.0f, DEG_TO_RAD(36.0f)));
        vec_scale_us(&step, &dir, rand_range_mp_us(0.20000001788f, 0.2666666806f));
        vec_add_ab(&step, &step, &drift);
        p60.x = center.x + rand_range_signed_mp_us(0.0f, 0.3f);
        p60.y = center.y + rand_range_signed_mp_us(0.0f, 0.3f);
        p60.z = center.z + rand_range_signed_mp_us(0.0f, 0.3f);
        n = rand_range_signed_mp_us(1.0f, 2.0f);
        e = particle_spawn_smoke_us(&p60, 0.0f, 1.0f, 1.01f, rand_range_mp_us(0.2f, 0.75f) * 210000.0f,
                              n, p + 0x140, 0x7F202020, 0);
        if (e != 0) {
            e->blend = 0x44;
            e->timer = 60;
            e->draw_range = 0x44;
            sub = &e->data.smoke;
            sub->drift.w = 5.0f;
            sub->state = 3;
            sub->alpha = 0x30;
            sub->fade_frames = e->timer;
        }
        p60.x = center.x + rand_range_signed_mp_us(0.0f, 0.6f);
        p60.y = center.y + rand_range_signed_mp_us(0.0f, 0.6f);
        p60.z = center.z + rand_range_signed_mp_us(0.0f, 0.6f);
        life = rand_range_mp_us(0.2f, 1.75f);
        vec_sub_ab(&p60, &p60, &step);
        particle_spawn_ember_us(&p60, &step, 6, 0x7F, 0x404040, n, life * 210000.0f, 500.0f, 0.95f, 0.0f, 0.0f);
        if (fabs_asm(ang) > 1e-5f) {
            quaternion_from_axis_angle_us(&q, p + 0x380, ang);
            quat_rotate_vec_us(&dir, &up, &q);
        }
    }
    vec_scale_us(&up, p + 0x380, rand_range_mp_us(8.0f, 12.0f) * NTSC_FRAME_TIME);
    scale = 0.5f;
    for (j = 0; j < 2; j++) {
        f32 pitch = rand_range_mp_us(DEG_TO_RAD(900.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(80.0f));
        f32 yaw = func_L39_005B25C8_00547818();
        dir_from_angles_us(&p90, scale * (rand_range_mp_us(7.0f, 10.5f) * NTSC_FRAME_TIME), yaw, pitch);
        vec_add_ab(&p90, &p90, &up);
        p90.z += 0.05000000447f;
        {
            s32 c0 = colour_swap_channels(0x4F007FFF, 0);
            s32 c1 = colour_swap_channels(0x1F00007F, 0);
            particle_spawn_fire_smoke_us(pos, &p90, c0, c1, rand_int_mp_us(60, 120), 1, -1, -1, 0, scale * 40000.0f);
        }
    }
}
/* localdecomp:end func_L39_00547818 */
