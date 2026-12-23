#include "common.h"
#include "names/levels/data_41.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_41.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/weapons/delayed_blast_prop_update.h"

/* localdecomp:start func_L41_00414548 */
#include "vu0.h"
typedef struct { u8 p0[0x20]; u8 b20; u8 p21[0xF]; u8 b30; u8 p31[3]; u16 h34; u8 p36[0x32]; s32 *vars; u8 p6C[0x3C]; u8 bA8; } BlastPropMoby;
typedef struct { s32 explode_time; u8 p4[4]; s32 parts[4]; s32 part_count; } BlastPropVars;
typedef struct { s32 w0; s32 w4; u8 p8[2]; u8 bA; u8 bB; } BlastPuffData;
typedef struct { u8 p0[0xA]; u16 hA; u8 p0C[0x14]; BlastPuffData s20; } BlastPuff;
typedef struct { u8 b[8]; } BlastDebrisRange;
typedef struct { u32 q[8]; } __attribute__((aligned(16))) Q_414548;
extern const Q_414548 blast_prop_debris_speed_range;
extern BlastDebrisRange blast_prop_debris_life_range[];
extern BlastDebrisRange blast_prop_debris_size_range[];
extern u8 *moby_array;
__asm__(".extern D_L41_0024865C, 16");
extern u8 mp_network_state[];
extern s32 blast_prop_fuse_ticks;
extern s32 net_app_channel_11;
extern s32 net_time[];
extern s32 mp_map_id;
extern f32 D_L41_00247554, D_L41_00247558, D_L41_0024755C, blast_prop_smoke_size, blast_prop_smoke_speed, blast_prop_smoke_count;
extern s32 D_L41_00247560, D_L41_00247564, blast_prop_smoke_colour;
extern u8 blast_prop_smoke_direction[8];
extern u8 *level_cuboids_l41;
__asm__(".extern D_L41_00248700, 16");
__asm__(".extern D_L41_00247550, 4");
__asm__(".extern D_L41_00247554, 4");
__asm__(".extern D_L41_00247558, 4");
__asm__(".extern D_L41_0024755C, 4");
__asm__(".extern D_L41_00247560, 4");
__asm__(".extern D_L41_00247564, 4");
__asm__(".extern D_L41_00247568, 4");
__asm__(".extern D_L41_0024756C, 4");
__asm__(".extern D_L41_00247570, 4");
__asm__(".extern D_L41_00247574, 4");
extern s32 damage_queue_get(void *, s32, s32);
extern void dme_send_app(s32, s32, s32, s32, s32, void *);
extern void ambient_sound_start(s32, s32, void *, s32);
extern void vec_scale(void *, void *, f32);
extern s32 rand_int_mp(s32, s32);
extern f32 rand_range_mp(f32, f32);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern u8 *particle_spawn_smoke(void *, f32, f32, f32, f32, s32, void *, u32, s32);
extern void moby_burst_debris(void *, void *, void *, void *, s32, s32, s32, s32, s32, s32, s32);
extern void moby_remove(void *);

/* delayed_blast_prop_update: update of a prop that blows up after being hit: state 0 counts its linked parts (pVar +0x8, four entries); a first hit sets a timer (pVar +0x0 = net time + `blast_prop_fuse_ticks`) and sends it to the other consoles with dme_send_app (channel 0x40 | id).
 * When the timer runs out it plays the level's explosion sounds, throws puffs of smoke from its parts and debris (`moby_burst_debris`), and removes itself.
 * @param moby the prop */
void delayed_blast_prop_update(BlastPropMoby *moby) {
    BlastPropVars *prop_vars = (BlastPropVars *)moby->vars;
    BlastDebrisRange life_range = blast_prop_debris_life_range[0];
    BlastDebrisRange size_range = blast_prop_debris_size_range[0];
    Q_414548 speed_range = blast_prop_debris_speed_range;
    s32 i;
    s32 part_slot;
    if (moby->b20 == 0) {
        prop_vars->explode_time = -1;
        moby->b20 = 1;
        moby->b30 = 0xFF;
        moby->h34 |= 0x4000;
        prop_vars->part_count = 0;
        for (i = 0; i < 4; i++) {
            if (prop_vars->parts[i] > 0) {
                prop_vars->part_count++;
            }
        }
    }
    if (prop_vars->explode_time == -1) {
        if (damage_queue_get(moby, -1, 0)) {
            u8 *net_state = mp_network_state;
            s32 payload[2];
            prop_vars->explode_time = *(s32 *)(net_state + 0x128) + blast_prop_fuse_ticks;
            payload[0] = ((u8 *)moby - moby_array) >> 8 & 0xFF;
            payload[1] = prop_vars->explode_time;
            if (*(s32 *)(net_state + 0x170) == 0) {
                dme_send_app(net_state[0x7D4] | 0x40, *(s32 *)(net_state + 4), -1, net_app_channel_11, 8, payload);
            }
            moby->bA8 = 0xFF;
        }
    }
    if (prop_vars->explode_time >= 0 && prop_vars->explode_time < net_time[0]) {
        vu0_v4 spawn_pos;
        vu0_v4 smoke_velocity;
        vu0_v4 random_offset;
        if (mp_map_id == 0x29) {
            ambient_sound_start(0x13, 0, moby, 0);
            ambient_sound_start(0x14, 0, moby, 0);
        }
        if (prop_vars->part_count > 0) {
            vec_scale(&smoke_velocity, blast_prop_smoke_direction, blast_prop_smoke_speed * 0.020000001f);
            i = 0;
            part_slot = 0;
            while ((f32)i < blast_prop_smoke_count) {
                u8 *part_matrix = level_cuboids_l41 + (prop_vars->parts[part_slot] << 7);
                s32 r = rand_int_mp(D_L41_00247560, D_L41_00247564);
                BlastPuff *puff;
                random_offset.x = rand_range_mp(-1.0f, 1.0f);
                random_offset.y = rand_range_mp(-1.0f, 1.0f);
                random_offset.z = rand_range_mp(-1.0f, 1.0f);
                vec_rotate_by_matrix(&spawn_pos, &random_offset, part_matrix);
                vec_add_ba(&spawn_pos, &spawn_pos, part_matrix + 0x30);
                puff = (BlastPuff *)particle_spawn_smoke(&spawn_pos, D_L41_00247554, D_L41_00247558, D_L41_0024755C, blast_prop_smoke_size * 210000.0f, r, &smoke_velocity, blast_prop_smoke_colour, 0);
                if (puff) {
                    BlastPuffData *puff_data = &puff->s20;
                    puff->hA = 0x4B;
                    puff_data->w4 = 2;
                    puff_data->bA = 0x80;
                    puff_data->bB = puff->hA;
                }
                i++;
                part_slot++;
                if (!(part_slot < prop_vars->part_count)) {
                    part_slot = 0;
                }
            }
        }
        moby_burst_debris(moby, &speed_range, &size_range, &life_range, 0xFFFF, -1, -1, 1, 0xFFFF, 0xFF, 0);
        moby_remove(moby);
    }
}
/* localdecomp:end func_L41_00414548 */
