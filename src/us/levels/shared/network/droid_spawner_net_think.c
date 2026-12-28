#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_40.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_network.h"
#include "structs/moby.h"
#include "structs/shared_gameplay_records.h"
#include "vu0.h"
#include "structs/vector.h"
#include "structs/network_types.h"

/* localdecomp:start func_L40_00420CB0 */


extern s32 net_time_us[];
extern s32 frame_counter_l40_us;
extern s32 *D_L40_0028FF00[];
extern void *team_code_table_us[];
extern f32 D_001DBFE0_sda;
extern f32 D_001DBFE4_sda;
extern f32 D_001DBFE8_sda;
__asm__(".extern D_001DBFE0_sda, 4");
__asm__(".extern D_001DBFE4_sda, 4");
__asm__(".extern D_001DBFE8_sda, 4");

extern s32 droid_spawner_find_free_slot(void *);
extern f32 vec_distance_xy_us(void *, void *);
extern s32 rand_below_mp_us(s32);
extern f32 rand_range_mp_us(f32, f32);
extern f32 angle_add_us(f32, f32);
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);
extern void vec_set_length_us(void *, void *, f32);
extern f32 raycast_down_height_us(void *, s32, s32, f32);
extern s32 target_find(void *, s32, s32, s32, f32, f32, f32);
extern u8 *target_resolve(s32, void *, s32, s32);
extern s32 shock_droid_net_send_create_us(void *, void *);
extern struct MsgRecord *net_msg_alloc(void);
extern s32 net_msg_header_us(s32, void *, s32, void *, void *);
extern s32 guber_find_unit(s32);

typedef struct {
    /* 0x000 */ u8 pad_00[0x310];
    /* 0x310 */ s32 unk_310;
    /* 0x314 */ u8 pad_314[0x14];
    /* 0x328 */ s32 unk_328;
} DroidSpawnerNetThinkData;


/* Steps a path-following moby: state 1 advances along a waypoint table, finds a target and picks a
 * random landing point at ground height; state 2 counts frames and starts an effect. Both write to
 * a shared buffer. */
void droid_spawner_net_think_us(struct Moby *a0) {
    struct DroidSpawnerNetThinkVars *v;
    s32 uid;
    s32 *tbl;
    s32 target;
    struct MsgRecord *p;
    u8 *q;
    f32 r1;
    f32 ang;
    Vec3f out;

    v = a0->pvar;
    uid = *(s32 *)a0->guber;
    switch (v->unk_2A4) {
    case 0:
        v->unk_2A4 = 1;
        break;
    case 1:
        target = -1;
        v->unk_45C = droid_spawner_find_free_slot(a0);
        if (v->path_index != -1) {
            tbl = D_L40_0028FF00[v->path_index];
            if ((frame_counter_l40_us & 0x3F) == (((s32)a0 >> 8) & 0x3F)) {
                if (vec_distance_xy_us(&a0->position, (u8 *)tbl + ((v->unk_2C4 << 4) + 0x10)) < 1.0f) {
                    /* BUG: a random number below 1 is always 0. */
                    if (rand_below_mp_us(1) == 0) {
                        if (v->unk_340 == 0) {
                            v->unk_340 = 1;
                        }
                        v->unk_2C4 += v->unk_340;
                        if (v->unk_2C4 < 0) {
                            v->unk_2C4 = 1;
                            v->unk_340 = 1;
                        } else if (v->unk_2C4 >= *tbl) {
                            v->unk_340 = -1;
                            v->unk_2C4 -= 2;
                        }
                        p = net_msg_alloc();
                        if (p == 0) {
                            return;
                        }
                        q = (u8 *)p + net_msg_header_us(1, (void *)uid, net_time_us[0] + 0x1F4, (void *)1, p);
                        *(s32 *)q = v->unk_2C4;
                        q += 4;
                        p->msg = q - (u8 *)p;
                    }
                }
            }
        }
        if (v->unk_45C != -1) {
            target = target_find(a0, ((DroidSpawnerTeamTable *)team_code_table_us[0])->a[v->unk_290], 0, 0,
                                       v->current_target, -1.0f, 10.0f);
        }
        if (target == -1) {
            return;
        }
        if (target_resolve(target, &out, -1, 0) == 0) {
            return;
        }
        v->unk_29C = -1;
        *(s32 *)&v->position.z = 0;
        r1 = rand_range_mp_us(3.5f, 5.0f);
        ang = angle_add_us(a0->rotation.z, rand_range_mp_us(D_001DBFE4_sda, D_001DBFE8_sda) * DEG_TO_RAD(1.0f));
        v->position.x = fast_cos_us(ang) * r1;
        v->position.y = fast_sin_us(ang) * r1;
        *(s32 *)&v->position.z = 0;
        vec_set_length_us(&v->position, &v->position, r1);
        vec_add_ba(&v->position, &v->position, &a0->position);
        v->position.z = v->position.z + D_001DBFE0_sda;
        v->position.z = raycast_down_height_us(&v->position, 0, 0, 0.5f);
        v->unk_2A8 = 0;
        v->unk_2A4 = 2;
        p = net_msg_alloc();
        if (p == 0) {
            return;
        }
        q = (u8 *)p + net_msg_header_us(1, (void *)uid, net_time_us[0] + 0x1F4, 0, p);
        *(Vec3f *)q = *(Vec3f *)&v->position;
        q += 12;
        p->msg = q - (u8 *)p;
        break;
    case 2:
        if (++v->unk_2A8 >= 0x33) {
            if (v->unk_29C == -1) {
                v->unk_29C = shock_droid_net_send_create_us((void *)(((DroidSpawnerNetThinkData *)((u8 *)v + (v->unk_45C << 2)))->unk_310), &v->position);
            }
        }
        if (v->unk_2A8 > v->unk_44C) {
            v->unk_2A4 = 1;
            ((DroidSpawnerNetThinkData *)((u8 *)v + (v->unk_45C << 2)))->unk_328 = guber_find_unit(v->unk_29C);
        }
        break;
    }
}
/* localdecomp:end func_L40_00420CB0 */
