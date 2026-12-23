#include "common.h"

/* localdecomp:start func_L39_00574F20 */
#include "vu0.h"

typedef struct {
    u32 x : 10;
    u32 y : 10;
    u32 z : 10;
} Dims_00574F20;

typedef struct {
    Dims_00574F20 size;
    u8 *data;
    u8 pad8[8];
} Grid_00574F20;

typedef struct {
    u8 pad0[0x18];
    u8 flags;
    u8 pad19[7];
} Ent_00574F20;

extern u8 D_L39_0024DE00[];
extern Ent_00574F20 *D_L39_0024BB6C_00574F20;
extern Grid_00574F20 *D_L39_0024BC8C;
extern u8 D_001FE020[];
extern vu0_v4 D_L39_0024B7B0 __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024B7B0, 4");
extern f32 D_L39_0024B7A0;
__asm__(".extern D_L39_0024B7A0, 4");
extern void func_0038D000(void *, void *, void *);
extern void func_0038CE20(void *, void *, f32);
extern s32 func_L39_005F35D8(s32, s32, void *, s32);
extern s32 func_L39_005F3760(u32, s32);
extern f32 func_L01_003EFA80(f32, f32, f32);
extern f32 func_L01_003EFAA0(f32 *, f32, f32);

/* Update of a box sound emitter whose volume comes from a 3D grid of bytes: while the listener
   is inside, samples the grid at its position with trilinear interpolation and sets the sound to
   that volume. */
void func_L39_00574F20(u8 *emitter) {
    vu0_v4 to_listener;
    vu0_v4 local;
    f32 corners[4];
    vu0_v4 t;
    s32 *pvars;
    Grid_00574F20 *grid;
    s32 flags;
    u8 *slot;
    s32 x, y, z;
    s32 x1, y1, z1;
    f32 fx, fy, fz;
    f32 near_layer, far_layer;
    s32 volume;

    pvars = *(s32 **)(emitter + 8);
    vec_sub_ab(&to_listener, D_L39_0024DE00, emitter + 0x40);
    to_listener.w = 0.0f;
    func_0038D000(&local, &to_listener, emitter + 0x50);
    flags = 0x19;
    if (fabs_asm(local.x) <= 1.0f && fabs_asm(local.y) <= 1.0f && fabs_asm(local.z) <= 1.0f) {
        if (D_L39_0024BB6C_00574F20[pvars[1]].flags) flags = 0x1D;
        slot = D_001FE020 + (pvars[5] << 7);
        if (*(u8 **)(slot + 0x100) != emitter || slot[0xD0] == 0) {
            pvars[5] = func_L39_005F35D8(pvars[1], flags, emitter, 0x400);
        }
        grid = &D_L39_0024BC8C[pvars[6]];
        func_0038CE20(&t, &local, 0.5f);
        vec_add_ab(&t, &t, &D_L39_0024B7B0);
        func_0038CE20(&local, &t, (f32)grid->size.x);
        fz = local.z;
        z = fz;
        fy = local.y;
        y = fy;
        fx = local.x;
        x = fx;
        fx -= (f32)x;
        fy -= (f32)y;
        fz -= (f32)z;
        {
            s32 px = x;
            s32 py = y;
            s32 pz = z;
            if (px == grid->size.x) px--;
            if (py == grid->size.y) py--;
            if (pz == grid->size.z) pz--;
            corners[0] = grid->data[px + py * grid->size.x + pz * grid->size.x * grid->size.y];
        }
        x1 = x + 1;
        {
            s32 px = x1;
            s32 py = y;
            s32 pz = z;
            if (px == grid->size.x) px--;
            if (py == grid->size.y) py--;
            if (pz == grid->size.z) pz--;
            corners[1] = grid->data[px + py * grid->size.x + pz * grid->size.x * grid->size.y];
        }
        y1 = y + 1;
        {
            s32 px = x;
            s32 py = y1;
            s32 pz = z;
            if (px == grid->size.x) px--;
            if (py == grid->size.y) py--;
            if (pz == grid->size.z) pz--;
            corners[2] = grid->data[px + py * grid->size.x + pz * grid->size.x * grid->size.y];
        }
        {
            s32 px = x1;
            s32 py = y1;
            s32 pz = z;
            if (px == grid->size.x) px--;
            if (py == grid->size.y) py--;
            if (pz == grid->size.z) pz--;
            corners[3] = grid->data[px + py * grid->size.x + pz * grid->size.x * grid->size.y];
        }
        near_layer = func_L01_003EFAA0(corners, fx, fy);
        z1 = z + 1;
        {
            s32 px = x;
            s32 py = y;
            s32 pz = z1;
            if (px == grid->size.x) px--;
            if (py == grid->size.y) py--;
            if (pz == grid->size.z) pz--;
            corners[0] = grid->data[px + py * grid->size.x + pz * grid->size.x * grid->size.y];
        }
        {
            s32 px = x1;
            s32 py = y;
            s32 pz = z1;
            if (px == grid->size.x) px--;
            if (py == grid->size.y) py--;
            if (pz == grid->size.z) pz--;
            corners[1] = grid->data[px + py * grid->size.x + pz * grid->size.x * grid->size.y];
        }
        {
            s32 px = x;
            s32 py = y1;
            s32 pz = z1;
            if (px == grid->size.x) px--;
            if (py == grid->size.y) py--;
            if (pz == grid->size.z) pz--;
            corners[2] = grid->data[px + py * grid->size.x + pz * grid->size.x * grid->size.y];
        }
        {
            s32 px = x1;
            s32 py = y1;
            s32 pz = z1;
            if (px == grid->size.x) px--;
            if (py == grid->size.y) py--;
            if (pz == grid->size.z) pz--;
            corners[3] = grid->data[px + py * grid->size.x + pz * grid->size.x * grid->size.y];
        }
        far_layer = func_L01_003EFAA0(corners, fx, fy);
        volume = (s32)(func_L01_003EFA80(near_layer, far_layer, fz) * D_L39_0024B7A0);
        func_L39_005F3760(pvars[5], volume > 0x400 ? 0x400 : volume);
    }
}
/* localdecomp:end func_L39_00574F20 */

/* localdecomp:start func_L39_00575528 */
#include "vu0.h"
typedef struct {
    u8 pad0[0x18];
    u8 flags;
    u8 pad19[7];
} Ent_00575528;
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_00575528;
extern u8 D_L39_0024DE00[];
extern Ent_00575528 *D_L39_0024BB6C;
extern u8 D_001FE020[];
extern void func_0038D000(void *, void *, void *);
extern s32 func_0038CAD0(void *);
extern s32 func_L39_005F35D8(s32, s32, void *, s32);
extern s32 func_L39_005B4398(s32);
extern void func_L39_005F3088(s32);

/* Update of a box sound emitter: keeps its sound playing (restarting it after a random delay)
   while the listener is inside the box, and stops it outside. */
void func_L39_00575528(u8 *emitter) {
    s32 *pvars = *(s32 **)(emitter + 8);
    V4_00575528 to_listener;
    V4_00575528 local;
    s32 flags = 0x19;
    u8 *sound_slot;

    vec_sub_ab(&to_listener, D_L39_0024DE00, emitter + 0x40);
    to_listener.w = 0.0f;
    func_0038D000(&local, &to_listener, emitter + 0x50);
    if (fabs_asm(local.x) <= 1.0f && fabs_asm(local.y) <= 1.0f && fabs_asm(local.z) <= 1.0f) {
        if (D_L39_0024BB6C[pvars[0]].flags) flags |= 4;
        sound_slot = D_001FE020 + (pvars[4] << 7);
        if (*(u8 **)(sound_slot + 0x100) != emitter || !sound_slot[0xD0]) {
            if (func_0038CAD0(pvars + 3)) {
                pvars[4] = func_L39_005F35D8(pvars[0], flags, emitter, 0x400);
                if (pvars[2] > 0) {
                    pvars[3] = (s32)((pvars[1] + func_L39_005B4398(pvars[2] - pvars[1])) * 50.0f);
                }
            } else {
                pvars[4] = -1;
            }
        } else {
            *(s32 *)(sound_slot + 0x118) = flags;
        }
    } else {
        s32 index = pvars[4];
        if (index != -1) {
            u8 *stop_slot = D_001FE020 + (index << 7);
            if (*(u8 **)(stop_slot + 0x100) == emitter && stop_slot[0xD0]) func_L39_005F3088(index);
        }
        pvars[4] = -1;
    }
}
/* localdecomp:end func_L39_00575528 */

/* localdecomp:start func_L39_005756C0 */
typedef struct Ent_003F02D8 {
    f32 near_distance;
    f32 far_distance;
    u8 pad8[4];
    s32 volume;
    u8 pad10[8];
    u8 flags;
    u8 pad19[7];
} Ent_003F02D8;

typedef struct Sub_003F02D8 {
    s32 sound_ids[4];
    s32 min_delay;
    s32 max_delay;
    s32 delay_timer;
    s32 ambient_slot;
    s32 point_slot;
    s32 current;
    s32 pad28;
    s32 requested;
} Sub_003F02D8;

extern s32 D_L39_0024BB6C_005756C0;
extern vu0_v4 D_L39_0024DE00_005756C0[];
extern u8 D_001FE020[];
extern u8 D_001FE100_005756C0[];
extern void func_0038D000(void *, void *, void *);
extern f32 func_0038CEA8(void *);
extern s32 func_0038CAD0(void *);
extern s32 func_L39_005F35D8(s32, s32, void *, s32);
extern void func_L39_005F3088(s32);
extern s32 func_L39_005F3760(u32, s32);
extern s32 func_L39_005B4398(s32);

/* Like the falloff box emitter func_L39_00573DE0, but it can switch between four sounds: when a
   new one is requested, both slots are stopped before playing on with it. */
void func_L39_005756C0(u8 *emitter)
{
    Sub_003F02D8 *pvars = *(Sub_003F02D8 **)(emitter + 8);
    vu0_v4 to_listener;
    vu0_v4 local;
    vu0_v4 offset;
    Ent_003F02D8 *sound_def;
    s32 inside;
    s32 flags;
    f32 falloff;
    f32 distance;
    s32 ambient_volume;
    s32 point_volume;

    if (pvars->requested != -1) {
        {
            s32 idx = pvars->ambient_slot;
            u8 *slot;

            if (idx != -1) {
                slot = D_001FE020 + (idx << 7);
                if (*(u8 **)(slot + 0x100) == emitter && slot[0xD0]) func_L39_005F3088(idx);
            }
        }
        pvars->ambient_slot = -1;
        {
            s32 idx = pvars->point_slot;
            u8 *slot;

            if (idx != -1) {
                slot = D_001FE020 + (idx << 7);
                if (*(u8 **)(slot + 0x100) == emitter && slot[0xD0]) func_L39_005F3088(idx);
            }
        }
        pvars->current = pvars->requested;
        pvars->point_slot = -1;
        pvars->requested = -1;
    }
    vec_sub_ba(&to_listener, D_L39_0024DE00_005756C0, emitter + 0x40);
    to_listener.w = 0;
    inside = 1;
    func_0038D000(&local, &to_listener, emitter + 0x50);
    if (local.x > 1.0f) {
        local.x = 1.0f;
        inside = 0;
    }
    if (local.x < -1.0f) {
        local.x = -1.0f;
        inside = 0;
    }
    if (local.y > 1.0f) {
        local.y = 1.0f;
        inside = 0;
    } else if (local.y < -1.0f) {
        local.y = -1.0f;
        inside = 0;
    }
    if (local.z > 1.0f) {
        local.z = 1.0f;
        inside = 0;
    } else if (local.z < -1.0f) {
        local.z = -1.0f;
        inside = 0;
    }
    sound_def = (Ent_003F02D8 *)(pvars->sound_ids[pvars->current] * 32 + D_L39_0024BB6C_005756C0);
    flags = 0;
    if (sound_def->flags) flags |= 4;
    if (inside == 1) {
        {
            s32 idx = pvars->ambient_slot;
            u8 *slot;

            if (idx != -1) {
                slot = D_001FE020 + (idx << 7);
                if (*(u8 **)(slot + 0x100) == emitter && slot[0xD0]) func_L39_005F3088(idx);
            }
        }
        pvars->ambient_slot = -1;
        {
            s32 idx = pvars->point_slot;
            u8 *slot;

            if (idx == -1 || (slot = D_001FE020 + (idx << 7), *(u8 **)(slot + 0x100) != emitter) || slot[0xD0] == 0) {
                if (func_0038CAD0(&pvars->delay_timer)) {
                    pvars->point_slot = func_L39_005F35D8(pvars->sound_ids[pvars->current], flags | 0x110, emitter, 0x400);
                    if (pvars->max_delay > 0) {
                        pvars->delay_timer = (s32)((pvars->min_delay + func_L39_005B4398(pvars->max_delay - pvars->min_delay)) * 50.0f);
                    }
                }
            }
        }
        return;
    }
    falloff = 1.0f;
    func_0038D000(&local, &local, emitter + 0x10);
    vec_add_ba(&local, &local, emitter + 0x40);
    vec_sub_ab(&offset, D_L39_0024DE00_005756C0, &local);
    distance = func_0038CEA8(&offset);
    if (sound_def->far_distance < distance) {
        {
            s32 idx = pvars->ambient_slot;
            u8 *slot;

            if (idx != -1) {
                slot = D_001FE020 + (idx << 7);
                if (*(u8 **)(slot + 0x100) == emitter && slot[0xD0]) func_L39_005F3088(idx);
            }
        }
        pvars->ambient_slot = -1;
        {
            s32 idx = pvars->point_slot;
            u8 *slot;

            if (idx != -1) {
                slot = D_001FE020 + (idx << 7);
                if (*(u8 **)(slot + 0x100) == emitter && slot[0xD0]) func_L39_005F3088(idx);
            }
        }
        pvars->point_slot = -1;
    } else {
        falloff = distance * (falloff / (sound_def->far_distance - sound_def->near_distance));
    }
    if (falloff < 0.2f) {
        f32 t = (0.2f - falloff) * 5.0f;
        f32 u = 1.0f - t;
        f32 k = sound_def->volume / sqrt_asm(t * t + u * u);

        point_volume = t * k;
        ambient_volume = u * k;
        {
            s32 idx = pvars->point_slot;
            u8 *slot;

            if (idx == -1 || (slot = D_001FE020 + (idx << 7), *(u8 **)(slot + 0x100) != emitter) || slot[0xD0] == 0) {
                pvars->point_slot = func_L39_005F35D8(pvars->sound_ids[pvars->current], flags | 0x110, emitter, 0x400);
            }
        }
        func_L39_005F3760(pvars->point_slot, point_volume);
    } else {
        {
            s32 idx = pvars->point_slot;
            u8 *slot;

            if (idx != -1) {
                slot = D_001FE020 + (idx << 7);
                if (*(u8 **)(slot + 0x100) == emitter && slot[0xD0]) {
                    func_L39_005F3088(idx);
                    pvars->point_slot = -1;
                }
            }
        }
        ambient_volume = sound_def->volume * (1.0f - falloff);
    }
    {
        s32 idx = pvars->ambient_slot;
        u8 *slot;

        if (idx == -1 || (slot = D_001FE020 + (idx << 7), *(u8 **)(slot + 0x100) != emitter) || slot[0xD0] == 0) {
            if (ambient_volume > 0) pvars->ambient_slot = func_L39_005F35D8(pvars->sound_ids[pvars->current], flags | 0x10, emitter, 0x400);
        }
    }
    if (pvars->ambient_slot != -1) {
        *(vu0_q *)(D_001FE100_005756C0 + (pvars->ambient_slot << 7)) = *(vu0_q *)&local;
    }
    func_L39_005F3760(pvars->ambient_slot, ambient_volume);
}
/* localdecomp:end func_L39_005756C0 */
