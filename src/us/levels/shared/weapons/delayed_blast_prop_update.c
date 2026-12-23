#include "common.h"
#include "names/us/levels/level_41.h"
#include "names/us/levels/shared.h"
/* localdecomp:start func_L41_00413C98 */
#include "vu0.h"
typedef struct { u8 p0[0x20]; u8 b20; u8 p21[0xF]; u8 b30; u8 p31[3]; u16 h34; u8 p36[0x32]; s32 *vars; u8 p6C[0x3C]; u8 bA8; } BlastPropMoby;
typedef struct { s32 w0; u8 p4[4]; s32 w8[4]; s32 w18; } BlastPropVars;
typedef struct { s32 w0; s32 w4; u8 p8[2]; u8 bA; u8 bB; } BlastPuffData;
typedef struct { u8 p0[0xA]; u16 hA; u8 p0C[0x14]; BlastPuffData s20; } BlastPuff;
typedef struct { u8 b[8]; } BlastDebrisRange;
typedef struct { u32 q[8]; } __attribute__((aligned(16))) Q_414548;
extern const Q_414548 D_L41_00247710_00413C98;
extern BlastDebrisRange D_L41_002476F8_00413C98[];
extern BlastDebrisRange blast_prop_debris_size_range_us[];
extern u8 *moby_array_base_l41_us;
__asm__(".extern D_L41_002487DC, 16");
extern u8 mp_network_state_us[];
extern s32 blast_prop_fuse_ticks_us;
extern s32 D_L41_00240754;
extern s32 net_time_us[];
extern s32 D_L41_0024145C;
extern f32 D_L41_002476D4, D_L41_002476D8, D_L41_002476DC, blast_prop_smoke_size_us, blast_prop_smoke_speed_us, blast_prop_smoke_count_us;
extern s32 D_L41_002476E0, D_L41_002476E4, blast_prop_smoke_colour_us;
extern u8 blast_prop_smoke_direction_us[8];
extern u8 *level_cuboids_l41_us;
__asm__(".extern D_L41_00248880, 16");
__asm__(".extern D_L41_002476D0, 4");
__asm__(".extern D_L41_002476D4, 4");
__asm__(".extern D_L41_002476D8, 4");
__asm__(".extern D_L41_002476DC, 4");
__asm__(".extern D_L41_002476E0, 4");
__asm__(".extern D_L41_002476E4, 4");
__asm__(".extern D_L41_002476E8, 4");
__asm__(".extern D_L41_002476EC, 4");
__asm__(".extern D_L41_002476F0, 4");
__asm__(".extern D_L41_002476F4, 4");
extern s32 damage_queue_get(void *, s32, s32);
extern void func_0014AD08(s32, s32, s32, s32, s32, void *);
extern void ambient_sound_start(s32, s32, void *, s32);
extern void func_003886E8(void *, void *, f32);
extern s32 rand_int_mp_us(s32, s32);
extern f32 rand_range_mp_us(f32, f32);
extern void func_003888C8(void *, void *, void *);
extern u8 *particle_spawn_smoke_us(void *, f32, f32, f32, f32, s32, void *, u32, s32);
extern void moby_burst_debris(void *, void *, void *, void *, s32, s32, s32, s32, s32, s32, s32);
extern void func_003BD360(void *);

void delayed_blast_prop_update(BlastPropMoby *obj) {
    BlastPropVars *vars = (BlastPropVars *)obj->vars;
    BlastDebrisRange b20 = D_L41_002476F8_00413C98[0];
    BlastDebrisRange b30 = blast_prop_debris_size_range_us[0];
    Q_414548 q40 = D_L41_00247710_00413C98;
    s32 i;
    s32 j;
    if (obj->b20 == 0) {
        vars->w0 = -1;
        obj->b20 = 1;
        obj->b30 = 0xFF;
        obj->h34 |= 0x4000;
        vars->w18 = 0;
        for (i = 0; i < 4; i++) {
            if (vars->w8[i] > 0) {
                vars->w18++;
            }
        }
    }
    if (vars->w0 == -1) {
        if (damage_queue_get(obj, -1, 0)) {
            u8 *g = mp_network_state_us;
            s32 idx[2];
            vars->w0 = *(s32 *)(g + 0x128) + blast_prop_fuse_ticks_us;
            idx[0] = ((u8 *)obj - moby_array_base_l41_us) >> 8 & 0xFF;
            idx[1] = vars->w0;
            if (*(s32 *)(g + 0x170) == 0) {
                func_0014AD08(g[0x7D4] | 0x40, *(s32 *)(g + 4), -1, D_L41_00240754, 8, idx);
            }
            obj->bA8 = 0xFF;
        }
    }
    if (vars->w0 >= 0 && vars->w0 < net_time_us[0]) {
        vu0_v4 v;
        vu0_v4 o;
        vu0_v4 t;
        if (D_L41_0024145C == 0x29) {
            ambient_sound_start(0x13, 0, obj, 0);
            ambient_sound_start(0x14, 0, obj, 0);
        }
        if (vars->w18 > 0) {
            func_003886E8(&o, blast_prop_smoke_direction_us, blast_prop_smoke_speed_us * 0.0166666675f);
            i = 0;
            j = 0;
            while ((f32)i < blast_prop_smoke_count_us) {
                u8 *m = level_cuboids_l41_us + (vars->w8[j] << 7);
                s32 r = rand_int_mp_us(D_L41_002476E0, D_L41_002476E4);
                BlastPuff *e;
                t.x = rand_range_mp_us(-1.0f, 1.0f);
                t.y = rand_range_mp_us(-1.0f, 1.0f);
                t.z = rand_range_mp_us(-1.0f, 1.0f);
                func_003888C8(&v, &t, m);
                vec_add_ba(&v, &v, m + 0x30);
                e = (BlastPuff *)particle_spawn_smoke_us(&v, D_L41_002476D4, D_L41_002476D8, D_L41_002476DC, blast_prop_smoke_size_us * 210000.0f, r, &o, blast_prop_smoke_colour_us, 0);
                if (e) {
                    BlastPuffData *s = &e->s20;
                    e->hA = 0x5A;
                    s->w4 = 2;
                    s->bA = 0x80;
                    s->bB = e->hA;
                }
                i++;
                j++;
                if (!(j < vars->w18)) {
                    j = 0;
                }
            }
        }
        moby_burst_debris(obj, &q40, &b30, &b20, 0xFFFF, -1, -1, 1, 0xFFFF, 0xFF, 0);
        func_003BD360(obj);
    }
}
/* localdecomp:end func_L41_00413C98 */
