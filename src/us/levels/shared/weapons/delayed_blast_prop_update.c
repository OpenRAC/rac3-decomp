#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_41.h"
#include "names/us/levels/shared.h"
#include "structs/shared_gameplay_records.h"
#include "structs/moby.h"
#include "structs/weapons_types.h"
#include "structs/globals_network.h"
/* localdecomp:start func_L41_00413C98 */
#include "vu0.h"
typedef struct {
    /* 0x00 */ s32 explode_time;
    /* 0x04 */ u8 unk_04[4];
    /* 0x08 */ s32 parts[4];
    /* 0x18 */ s32 counter;
} BlastPropVars;
extern const DelayedBlastPropUpdateView D_L41_00247710_00413C98;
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
extern void dme_send_app_us(s32, s32, s32, s32, s32, void *);
extern void ambient_sound_start(s32, s32, void *, s32);
extern void vec_scale_us(void *, void *, f32);
extern s32 rand_int_mp_us(s32, s32);
extern f32 rand_range_mp_us(f32, f32);
extern void vec_rotate_by_matrix_us(void *, void *, void *);
extern u8 *particle_spawn_smoke_us(void *, f32, f32, f32, f32, s32, void *, u32, s32);
extern void moby_burst_debris_us(void *, void *, void *, void *, s32, s32, s32, s32, s32, s32, s32);
extern void moby_remove_us(void *);

/* Update of a prop that blows up after being hit: state 0 counts its linked parts (pVar +0x8,
   four entries); a first hit sets a timer (pVar +0x0 = net time + `blast_prop_fuse_ticks`) and
   sends it to the other consoles with dme_send_app (channel 0x40 | id). When the timer runs out
   it plays the level's explosion sounds, throws puffs of smoke from its parts and debris
   (`moby_burst_debris`), and removes itself. @param moby the prop */
void delayed_blast_prop_update_us(struct Moby *obj) {
    BlastPropVars *vars = obj->pvar;
    BlastDebrisRange b20 = D_L41_002476F8_00413C98[0];
    BlastDebrisRange b30 = blast_prop_debris_size_range_us[0];
    DelayedBlastPropUpdateView q40 = D_L41_00247710_00413C98;
    s32 i;
    s32 j;
    if (obj->state == 0) {
        vars->explode_time = -1;
        obj->state = 1;
        obj->update_dist = 0xFF;
        obj->mode_flags |= 0x4000;
        vars->counter = 0;
        for (i = 0; i < 4; i++) {
            if (vars->parts[i] > 0) {
                vars->counter++;
            }
        }
    }
    if (vars->explode_time == -1) {
        if (damage_queue_get(obj, -1, 0)) {
            struct MpNetworkState *g = mp_network_state_us;
            s32 idx[2];
            vars->explode_time = g->time + blast_prop_fuse_ticks_us;
            idx[0] = ((u8 *)obj - moby_array_base_l41_us) >> 8 & 0xFF;
            idx[1] = vars->explode_time;
            if (g->offline == 0) {
                dme_send_app_us(g->reliable | 0x40, g->connection, -1, D_L41_00240754, 8, idx);
            }
            obj->hit = 0xFF;
        }
    }
    if (vars->explode_time >= 0 && vars->explode_time < net_time_us[0]) {
        vu0_v4 v;
        vu0_v4 o;
        vu0_v4 t;
        if (D_L41_0024145C == 0x29) {
            ambient_sound_start(0x13, 0, obj, 0);
            ambient_sound_start(0x14, 0, obj, 0);
        }
        if (vars->counter > 0) {
            vec_scale_us(&o, blast_prop_smoke_direction_us, blast_prop_smoke_speed_us * 0.0166666675f);
            i = 0;
            j = 0;
            while ((f32)i < blast_prop_smoke_count_us) {
                u8 *m = level_cuboids_l41_us + (vars->parts[j] << 7);
                s32 r = rand_int_mp_us(D_L41_002476E0, D_L41_002476E4);
                BlastPuff *e;
                t.x = rand_range_mp_us(-1.0f, 1.0f);
                t.y = rand_range_mp_us(-1.0f, 1.0f);
                t.z = rand_range_mp_us(-1.0f, 1.0f);
                vec_rotate_by_matrix_us(&v, &t, m);
                vec_add_ba(&v, &v, m + 0x30);
                e = (BlastPuff *)particle_spawn_smoke_us(&v, D_L41_002476D4, D_L41_002476D8, D_L41_002476DC, blast_prop_smoke_size_us * 210000.0f, r, &o, blast_prop_smoke_colour_us, 0);
                if (e) {
                    BlastPuffData *s = &e->puff_data;
                    e->unk_0A = 0x5A;
                    s->unk_04 = 2;
                    s->unk_0A = 0x80;
                    s->unk_0B = e->unk_0A;
                }
                i++;
                j++;
                if (!(j < vars->counter)) {
                    j = 0;
                }
            }
        }
        moby_burst_debris_us(obj, &q40, &b30, &b20, 0xFFFF, -1, -1, 1, 0xFFFF, 0xFF, 0);
        moby_remove_us(obj);
    }
}
/* localdecomp:end func_L41_00413C98 */
