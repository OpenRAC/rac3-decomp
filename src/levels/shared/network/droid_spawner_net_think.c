#include "common.h"
#include "names/levels/data_40.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_40.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/network/droid_spawner_net_think.h"
#include "structs/spline.h"
#include "pvars/shared_network.h"
#include "structs/moby.h"
#include "structs/shared_gameplay_records.h"
#include "structs/vector.h"
#include "structs/network_types.h"

/* declared by functions of L40_00420998.c, which this file was cut from */
extern f32 rand_range_mp(void);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);

/* localdecomp:start func_L40_00421550 */
#include "vu0.h"
typedef struct {
    /* 0x000 */ u8 pad[0x310];
    /* 0x310 */ s32 unk_310[6];
    /* 0x328 */ s32 unk_328[6];
} DroidSpawnerSlotVars;
extern s32 *map_path_table[];
__asm__(".extern D_L40_0024112C_00421550, 16");
extern s32 frame_counter;
extern void *team_code_table[];
extern s32 net_time[];
__asm__(".extern D_L40_002476F0, 4");
__asm__(".extern D_L40_002476F4, 4");
__asm__(".extern D_L40_002476F8, 4");
extern f32 droid_spawn_height_offset;
extern f32 droid_spawn_angle_min;
extern f32 droid_spawn_angle_max;
extern s32 droid_spawner_find_free_slot(struct Moby *);
extern f32 vec_distance_xy(void *, void *);
extern s32 rand_below_mp(s32);
extern struct MsgRecord *net_msg_alloc(void);
extern s32 net_msg_header(s32 type, s32 uid, s32 time, s32 kind, struct MsgRecord *msg);
extern s32 target_find(struct Moby *m, s32 team, s32 a2, f32 range, f32 b, f32 c, void *a3);
extern s32 target_resolve(s32 uid, vu0_v4 *pos, s32 a2, s32 a3);
extern f32 angle_add(f32, f32);
extern void vec_set_length(void *, void *, f32);
extern f32 raycast_down_height_front(void *, s32, s32, f32);
extern s32 shock_droid_net_send_create(s32, void *);
extern s32 guber_find_unit(s32);

/*
 * The Shock Droid spawner's network think. State 0 starts it; state 1 walks the spawner along its
 * path table (`map_path_table`, one step when it is within 1 of its current point), looks for a
 * free droid slot (droid_spawner_find_free_slot) and for a target (target_find), picks a spawn
 * spot 3.5 to 5 away from itself and sends it (kind 0) before going to state 2; state 2 waits 43
 * frames and creates the droid there (shock_droid_net_send_create), then after its spawn time
 * returns to state 1.
 * @param moby the spawner.
 */
void droid_spawner_net_think(struct Moby *moby) {
    struct DroidSpawnerNetThinkVars *vars = moby->pvar;
    s32 uid = *(s32 *)moby->guber;
    vu0_v4 pos;

    switch (vars->unk_2A4) {
    case 0:
        vars->unk_2A4 = 1;
        break;
    case 1:
    {
        s32 target = -1;
        s32 *path;
        s32 i;
        struct MsgRecord *msg;
        u8 *cursor;
        f32 a;
        f32 ang;

        vars->unk_45C = droid_spawner_find_free_slot(moby);
        if (vars->path_index != -1) {
            path = map_path_table[vars->path_index];
            /* BUG: a random number below 1 is always 0. */
            if ((frame_counter & 0x3F) == (((s32)moby >> 8) & 0x3F) &&
                vec_distance_xy(&moby->position, &((SplinePath *) path)->points[vars->unk_2C4]) < 1.0f &&
                rand_below_mp(1) == 0) {
                if (vars->unk_340 == 0) {
                    vars->unk_340 = 1;
                }
                i = vars->unk_2C4 + vars->unk_340;
                vars->unk_2C4 = i;
                if (i < 0) {
                    vars->unk_2C4 = 1;
                    vars->unk_340 = 1;
                } else if (i >= path[0]) {
                    vars->unk_340 = -1;
                    vars->unk_2C4 = i - 2;
                }
                msg = net_msg_alloc();
                if (msg == 0) {
                    return;
                }
                cursor = (u8 *)msg + net_msg_header(1, uid, net_time[0] + 500, 1, msg);
                *(s32 *)cursor = vars->unk_2C4;
                cursor += 4;
                msg->msg = cursor - (u8 *)msg;
            }
        }
        if (vars->unk_45C != -1) {
            target = target_find(moby, ((DroidSpawnerTeamTable *)team_code_table[0])->a[vars->unk_290], 0,
                                  vars->current_target, -1.0f, 10.0f, 0);
        }
        if (target == -1) {
            return;
        }
        if (target_resolve(target, &pos, -1, 0) == 0) {
            return;
        }
        vars->unk_29C = -1;
        vars->position.z = 0.0f;
        a = ((f32 (*)(f32, f32))rand_range_mp)(3.5f, 5.0f);
        ang = angle_add(moby->rotation.z, ((f32 (*)(f32, f32))rand_range_mp)(droid_spawn_angle_min, droid_spawn_angle_max) * 0.017453292f);
        vars->position.x = fast_cos(ang) * a;
        vars->position.y = fast_sin(ang) * a;
        vars->position.z = 0.0f;
        vec_set_length(&vars->position, &vars->position, a);
        vec_add_ba(&vars->position, &vars->position, &moby->position);
        vars->position.z += droid_spawn_height_offset;
        vars->position.z = raycast_down_height_front(&vars->position, 0, 0, 0.5f);
        vars->unk_2A8 = 0;
        vars->unk_2A4 = 2;
        msg = net_msg_alloc();
        if (msg == 0) {
            return;
        }
        cursor = (u8 *)msg + net_msg_header(1, uid, net_time[0] + 500, 0, msg);
        *(Vec3f *)cursor = *(Vec3f *)&vars->position;
        cursor += 0xC;
        msg->msg = cursor - (u8 *)msg;
        break;
    }
    case 2:
        if (++vars->unk_2A8 >= 43 && vars->unk_29C == -1) {
            vars->unk_29C = shock_droid_net_send_create(((DroidSpawnerSlotVars *)vars)->unk_310[vars->unk_45C], &vars->position);
        }
        if ((vars->unk_44C * 5 + 2) / 6 < vars->unk_2A8) {
            vars->unk_2A4 = 1;
            ((DroidSpawnerSlotVars *)vars)->unk_328[vars->unk_45C] = guber_find_unit(vars->unk_29C);
        }
        break;
    }
}
/* localdecomp:end func_L40_00421550 */
