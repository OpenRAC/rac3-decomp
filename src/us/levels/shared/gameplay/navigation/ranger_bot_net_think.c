#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_40.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "structs/shared_gameplay_records.h"
#include "vu0.h"
#include "structs/globals_gameplay.h"
#include "structs/gameplay_types.h"

/* NTSC-U version of `ranger_bot_net_think`. Constants changed from PAL to NTSC-U: 26 -> 31. */
extern s32 net_time_us[];
extern struct MsgRecord *net_msg_alloc(void);
extern s32 net_msg_header_us(s32, void *, s32, void *, void *);

/* localdecomp:start func_L40_003EDC90 */


extern struct NetPlayerSlots net_player_slots_us[];
extern u8 *coll_hit_moby_l40_us[];
extern s32 frame_counter_l40_us;
extern s32 *D_L40_0028FF00[];
extern u8 scramble_table_us[];

extern struct RangerBotNetPlayer *guber_find_player(u32);
extern f32 dist2_xy(void *, void *);
extern f32 vec_distance_xy_us(void *, void *);
extern s32 target_find(void *, s32, s32, s32, f32, f32, f32);
extern u8 *target_resolve(s32, void *, s32, s32);
extern s32 coll_line_us(void *, void *, s32, void *, s32);
extern int segment_clear_of_walls_mp(void *, void *, void *);
extern s32 rand_below_mp_us(s32);
extern s32 rand_int_mp_us(s32, s32);
extern void squad_bot_pick_aim_point(struct Moby *);
extern void vec4_copy_discard(vu0_v4 *);


/* Probably the network sync for a moby in multiplayer: depending on its kind, builds and sends
 * update packets (position, target or path index) when the values changed, including following a
 * path to the nearest point. */
void ranger_bot_net_think_us(struct Moby *a0) {
    struct SquadBotVars *v;
    s32 uid;
    f32 best;
    s32 idx;
    s32 target;
    s32 found;
    s32 i;
    vu0_v4 out;
    vu0_v4 pos;

    if (a0 == 0) {
        return;
    }
    v = a0->pvar;
    uid = *(s32 *)a0->guber;
    if (v->unk_33D == 0) {
        best = 99999.0f;
        idx = -1;
        if (v->state == 0) {
            v->unk_304 = -1;
            v->state = 1;
            v->unk_308 = -1;
        }
        switch (v->state) {
        case 1: {
            struct NetPlayerSlots *e;
            struct MsgRecord *p;
            u8 *q;
            for (i = 0; i < 8; i++) {
                struct RangerBotNetThinkEnt *ent = (struct RangerBotNetThinkEnt *)net_player_slots_us[i].ent;
                struct RangerBotNetPlayer *pl;
                u8 *m;
                f32 d;
                if (ent == 0) {
                    continue;
                }
                pl = guber_find_player(ent->unk_38);
                if (pl == 0) {
                    continue;
                }
                m = pl->unk_2558;
                if (m != 0) {
                    out = ((RangerBotNetThinkDataView *)m)->scratch_pos;
                } else {
                    out = ((struct Moby *)pl->ratchet_moby)->position;
                }
                d = dist2_xy(&a0->position, &out);
                if (d <= best) {
                    if (v->team == -1 ||
                        ((struct RangerBotNetThinkEnt *)net_player_slots_us[i].ent)->unk_40 == v->team) {
                        best = d;
                        idx = i;
                    }
                }
            }
            if (!(best < 400.0f)) {
                return;
            }
            p = net_msg_alloc();
            if (p == 0) {
                return;
            }
            q = (u8 *)p + net_msg_header_us(1, (void *)uid, net_time_us[0] + 0x1F4, 0, p);
            e = &net_player_slots_us[idx];
            *(s32 *)q = ((struct RangerBotNetThinkEnt *)e->ent)->unk_38;
            q += 4;
            v->unk_304 = ((struct RangerBotNetThinkEnt *)e->ent)->unk_38;
            p->msg = q - (u8 *)p;
            v->state = 0x17;
            break;
        }
        case 2: {
            struct MsgRecord *p;
            u8 *q;
            p = net_msg_alloc();
            if (p == 0) {
                return;
            }
            q = (u8 *)p + net_msg_header_us(1, (void *)uid, net_time_us[0] + 0x1F4, 0, p);
            *(s32 *)q = v->unk_26C;
            q += 4;
            v->unk_304 = v->unk_26C;
            p->msg = q - (u8 *)p;
            v->state = 0x17;
            break;
        }
        case 23: {
            struct RangerBotNetPlayer *pl;
            u8 *m;
            struct MsgRecord *p;
            u8 *q;
            if (a0->state == 0x18) {
                v->state = 0x18;
            }
            target = -1;
            pl = guber_find_player(v->unk_304);
            if (pl != 0 && pl->unk_2558 != 0) {
                target = target_find(a0, ((RangerBotNetPlayerUnk2558Unk04 *)((RangerBotNetPlayerUnk2558 *)pl->unk_2558)->unk_04)->team, 1, 0,
                                           43.0f, -1.0f, 30.0f);
            }
            if (++v->counter2 >= 61) {
                v->counter2 = 0;
            }
            found = 0;
            if (target != -1) {
                m = target_resolve(target, &out, -1, 1);
                if (m != 0) {
                    pos = *(vu0_v4 *)&a0->position;
                    pos.z += 0.5f;
                    out.z += 0.1f;
                    if (coll_line_us(&pos, &out, 0x10, a0, 0) == 0 ||
                        (coll_hit_moby_l40_us[0] != 0 && coll_hit_moby_l40_us[0] == m)) {
                        found = 1;
                    } else {
                        target = -1;
                    }
                }
            }
            if (target != -1 && found) {
                p = net_msg_alloc();
                if (p == 0) {
                    return;
                }
                q = (u8 *)p + net_msg_header_us(1, (void *)uid, net_time_us[0] + 0x1F4, (void *)1, p);
                *(s32 *)q = target;
                q += 4;
                p->msg = q - (u8 *)p;
                v->unk_2A4 = target;
                v->state = 0xC;
                return;
            }
            pl = guber_find_player(v->unk_304);
            if (pl == 0) {
                return;
            }
            {
                u8 *g = pl->ride;
                if (g == 0) {
                    return;
                }
                if (((RangerBotNetThinkRide *)g)->unk_2FC == 2) {
                    return;
                }
            }
            p = net_msg_alloc();
            if (p == 0) {
                return;
            }
            p->msg = net_msg_header_us(1, (void *)uid, net_time_us[0] + 0x1F4, (void *)4, p);
            v->state = 0x1B;
            break;
        }
        case 12: {
            struct RangerBotNetPlayer *pl;
            u8 *m;
            struct MsgRecord *p;
            u8 *q;
            if (++v->counter >= 31) {
                v->counter = 0;
                target = -1;
                pl = guber_find_player(v->unk_304);
                if (pl != 0 && (u8 *)pl->unk_2558 != 0) {
                    target = target_find(a0, ((RangerBotNetPlayerUnk2558Unk04 *)((RangerBotNetPlayerUnk2558 *)pl->unk_2558)->unk_04)->team, 1, 0,
                                               48.0f, -1.0f, 30.0f);
                }
                if (++v->counter2 >= 61) {
                    v->counter2 = 0;
                }
                if (v->unk_2A4 != target) {
                    found = 0;
                    if (target != -1) {
                        m = target_resolve(target, &out, -1, 1);
                        if (m != 0) {
                            pos = *(vu0_v4 *)&a0->position;
                            pos.z += 0.5f;
                            out.z += 0.1f;
                            if (coll_line_us(&pos, &out, 0x10, a0, 0) == 0 ||
                                (coll_hit_moby_l40_us[0] != 0 && coll_hit_moby_l40_us[0] == m)) {
                                found = 1;
                            } else {
                                target = -1;
                            }
                        }
                    }
                    if (found || target == -1) {
                        p = net_msg_alloc();
                        if (p == 0) {
                            return;
                        }
                        q = (u8 *)p + net_msg_header_us(1, (void *)uid, net_time_us[0] + 0x1F4, (void *)1, p);
                        *(s32 *)q = target;
                        q += 4;
                        p->msg = q - (u8 *)p;
                        v->state = 0xC;
                        v->unk_2A4 = target;
                    }
                } else {
                    if ((frame_counter_l40_us & 0x3F) == (((s32)a0 >> 8) & 0x3F) &&
                        target_resolve(target, &out, -1, 1) != 0 &&
                        segment_clear_of_walls_mp(&a0->position, &out, 0) == 0) {
                        target = -1;
                        p = net_msg_alloc();
                        if (p == 0) {
                            return;
                        }
                        q = (u8 *)p + net_msg_header_us(1, (void *)uid, net_time_us[0] + 0x1F4, (void *)1, p);
                        *(s32 *)q = target;
                        q += 4;
                        p->msg = q - (u8 *)p;
                        v->state = 0xC;
                        v->unk_2A4 = target;
                    }
                }
                if (target == -1) {
                    v->state = 0x17;
                }
            }
            pl = guber_find_player(v->unk_304);
            if (pl == 0) {
                return;
            }
            {
                u8 *g = pl->ride;
                if (g == 0) {
                    return;
                }
                if (((RangerBotNetThinkRide *)g)->unk_2FC == 2) {
                    return;
                }
            }
            p = net_msg_alloc();
            if (p == 0) {
                return;
            }
            p->msg = net_msg_header_us(1, (void *)uid, net_time_us[0] + 0x1F4, (void *)4, p);
            v->state = 0x1B;
            break;
        }
        case 27: {
            struct RangerBotNetPlayer *pl;
            struct MsgRecord *p;
            u8 *q;
            s32 x;
            f32 f;
            f32 zero;
            s32 ok;
            s32 r;
            f32 fr;
            struct RangerBotNetRecord *src;

            pl = guber_find_player(v->unk_304);
            if (pl == 0) {
                return;
            }
            if ((u8 *)pl->ride != 0) {
                return;
            }
            {
                u8 *b;
                u8 *pp = &pl->unk_00[6628];
                long t;
                x = 0;
                t = *pp;
                if (t != 0) {
                    s32 mm, k, j;
                    s32 n = *pp;
                    mm = n + 1;
                    k = ((s32)pp - n) & 7;
                    b = (u8 *)&out;
                    for (j = 0; j < 40; j += 5) {
                        *b++ = scramble_table_us[mm + ((k + j) & 7) * 255];
                    }
                    ((u32 *)&out)[0] ^= (u32)pp;
                    ((u32 *)&out)[1] ^= ((u32 *)&out)[0];
                    x = ((u32 *)&out)[1];
                }
            }
            if ((x ^ 0x39) == 0) {
                return;
            }
            {
                u8 *b;
                u8 *pp = &pl->unk_00[9334];
                long t;
                t = *pp;
                zero = 0.0f;
                if (t == 0) {
                    f = zero;
                } else {
                    s32 mm, k, j;
                    s32 n = *pp;
                    mm = n + 1;
                    k = ((s32)pp - n) & 7;
                    b = (u8 *)&out;
                    for (j = 0; j < 40; j += 5) {
                        *b++ = scramble_table_us[mm + ((k + j) & 7) * 255];
                    }
                    ((u32 *)&out)[0] ^= (u32)pp;
                    ((u32 *)&out)[1] ^= ((u32 *)&out)[0];
                    f = out.y;
                }
            }
            ok = f > zero;
            if (!(u8)ok) {
                return;
            }
            p = net_msg_alloc();
            if (p == 0) {
                return;
            }
            q = (u8 *)p + net_msg_header_us(1, (void *)uid, net_time_us[0] + 0x1F4, (void *)5, p);
            fr = rand_int_mp_us(3, 7);
            r = rand_int_mp_us(3, 7);
            src = pl->ratchet_moby;
            {
                f32 px = fr + src->unk_10;
                f32 py = (f32)r + src->unk_14;
                f32 pz = src->unk_18;
                *(f32 *)q = px;
                q += 4;
                *(f32 *)q = py;
                q += 4;
                *(f32 *)q = pz;
                q += 4;
            }
            p->msg = q - (u8 *)p;
            v->state = 7;
            break;
        }
        case 24:
            if (a0->state == 0x18) {
                return;
            }
            /* fallthrough */
        case 7:
            v->state = 0x17;
            break;
        }
    } else {
        s32 st;
        if (v->state == 0) {
            v->state = 1;
        }
        st = v->state;
        switch (st) {
        case 1:
            if (v->team != -1) {
                struct MsgRecord *p;
                u8 *q;
                target = target_find(a0, v->team, 1, 0, 35.0f, -1.0f, 30.0f);
                if (target == -1) {
                    return;
                }
                p = net_msg_alloc();
                if (p == 0) {
                    return;
                }
                q = (u8 *)p + net_msg_header_us(1, (void *)uid, net_time_us[0] + 0x1F4, (void *)1, p);
                *(s32 *)q = target;
                q += 4;
                p->msg = q - (u8 *)p;
                v->unk_2A4 = target;
                v->state = 0xC;
            } else {
                struct MsgRecord *p;
                u8 *q;
                if (rand_below_mp_us(2500000 - 1) == 0) {
                    squad_bot_pick_aim_point(a0);
                }
                if (v->unk_2B0 == 0) {
                    return;
                }
                v->unk_2B0 = 0;
                p = net_msg_alloc();
                if (p == 0) {
                    return;
                }
                q = (u8 *)p + net_msg_header_us(1, (void *)uid, net_time_us[0] + 0x1F4, (void *)7, p);
                *(UnalignedBlock16 *)q = *(UnalignedBlock16 *)&v->scratch_pos;
                q += 0x10;
                p->msg = q - (u8 *)p;
                out = *(vu0_v4 *)&v->scratch_pos;
                vec4_copy_discard(&out);
            }
            break;
        case 12: {
            s32 *path;
            struct MsgRecord *p;
            u8 *q;
            s32 tg;
            path = 0;
            if (v->map_path_index != -1) {
                path = D_L40_0028FF00[v->map_path_index];
            }
            tg = target_find(a0, v->team, 1, 0, 42.0f, -1.0f, 30.0f);
            if (v->unk_2A4 != tg) {
                p = net_msg_alloc();
                if (p == 0) {
                    return;
                }
                q = (u8 *)p + net_msg_header_us(1, (void *)uid, net_time_us[0] + 0x1F4, (void *)1, p);
                *(s32 *)q = tg;
                q += 4;
                p->msg = q - (u8 *)p;
                v->state = st;
                v->unk_2A4 = tg;
            }
            if (tg == -1) {
                v->state = 1;
                return;
            }
            idx = v->best_index;
            if (v->map_path_index == -1) {
                return;
            }
            if (vec_distance_xy_us(&a0->position, (u8 *)path + (idx * 16 + 16)) < 0.5f) {
                s32 j;
                best = 99999.0f;
                if (target_resolve(v->unk_2A4, &out, -1, 1) == 0) {
                    return;
                }
                for (j = 0; j < path[0]; j++) {
                    f32 d = vec_distance_xy_us(&out, (u8 *)path + j * 16 + 16);
                    if (d < best) {
                        best = d;
                        idx = j;
                    }
                }
            }
            if (v->map_path_index == -1) {
                return;
            }
            if (idx == v->best_index) {
                return;
            }
            v->best_index = idx;
            p = net_msg_alloc();
            if (p == 0) {
                return;
            }
            q = (u8 *)p + net_msg_header_us(1, (void *)uid, net_time_us[0] + 0x1F4, (void *)3, p);
            *(s32 *)q = idx;
            q += 4;
            p->msg = q - (u8 *)p;
            break;
        }
        }
    }
}
/* localdecomp:end func_L40_003EDC90 */
