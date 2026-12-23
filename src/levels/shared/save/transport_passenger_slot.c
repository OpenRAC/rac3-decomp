#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001dfb40.h"
#include "names/variants/levels/shared/save/transport_passenger_slot.h"

typedef struct {
    u8 pad0[257];
    u8 hide_squad;
    u8 pad102[1724 - 258];
    s32 stop;
} TransportVars;
typedef struct {
    u8 pad0[32];
    u8 state;
    u8 pad21[104 - 33];
    TransportVars *pVars;
} TransportMoby;

typedef struct {
    u8 pad0[0x700];
    s32 tbl[16];
} TransportDeparturePaths;

/* localdecomp:start func_L01_003C64E0 */
#include "vu0.h"

typedef struct {
    u8 pad0[0xCC];
    s32 cuboid;
    u8 padD0[0xE0 - 0xD0];
    s32 alt_chunk;
    u8 padE4[0x101 - 0xE4];
    u8 x101;
} TransportSlotVars;
typedef struct {
    u8 pad0[0x10];
    u8 pos[0x10];
    u8 pad20[0x68 - 0x20];
    TransportSlotVars *v;
    u8 pad6C[0xC0 - 0x6C];
    u8 mtx[0x38];
    f32 xF8;
} TransportSlotMoby;

extern u8 D_L01_002BB340_003C64E0[][16];
extern u8 D_L01_002BB390_003C64E0[][16];
extern int level_chunk_current_003C64E0[];
extern u8 *level_cuboids_l01_003C64E0;
extern f32 D_L01_001DEE28_003C64E0;
__asm__(".extern D_L01_001DEE28_003C64E0, 4");
extern f32 D_L01_001DEE40_003C64E0;
__asm__(".extern D_L01_001DEE40_003C64E0, 4");
extern void vec_rotate_by_matrix(void *, void *, void *);
extern void mat3_from_euler_vu0(void *, void *);
extern f32 angle_add(f32, f32);

/* Writes the position and yaw of passenger slot idx of the transport, from one of two offset
   tables, relative to the transport or to its set cuboid in the alternate chunk. */
void transport_passenger_slot(TransportSlotMoby *moby, s32 slot, void *position_out, f32 *yaw_out) {
    TransportSlotVars *vars = moby->v;
    if (vars->x101) {
        vec_rotate_by_matrix(position_out, D_L01_002BB340_003C64E0[slot], moby->mtx);
        vec_add_ab(position_out, position_out, moby->pos);
        *yaw_out = angle_add(moby->xF8, (&D_L01_001DEE28_003C64E0)[slot]);
    } else if (vars->cuboid != -1 && level_chunk_current_003C64E0[0] == vars->alt_chunk) {
        u8 matrix[0x30];
        u8 *box = level_cuboids_l01_003C64E0 + vars->cuboid * 128;
        mat3_from_euler_vu0(matrix, box + 0x70);
        vec_rotate_by_matrix(position_out, D_L01_002BB390_003C64E0[slot], matrix);
        vec_add_ab(position_out, position_out, box + 0x30);
        *yaw_out = angle_add(*(f32 *)(box + 0x78), (&D_L01_001DEE40_003C64E0)[slot]);
    } else {
        vec_rotate_by_matrix(position_out, D_L01_002BB390_003C64E0[slot], moby->mtx);
        vec_add_ab(position_out, position_out, moby->pos);
        *yaw_out = angle_add(moby->xF8, (&D_L01_001DEE40_003C64E0)[slot]);
    }
}
/* localdecomp:end func_L01_003C64E0 */

/* localdecomp:start func_L01_003C6628 */
typedef struct {
    u8 pad0[0x6B0];
    s32 x6B0;
    u8 pad6B4[4];
    s32 x6B8;
    s32 stop;
} TransportStartVars;
typedef struct {
    u8 pad0[0x68];
    TransportStartVars *v;
} TransportStartMoby;

/* Returns 1 when the transport's current stop is its default or alternate starting stop. */
s32 transport_at_start_stop(TransportStartMoby *moby) {
    TransportStartVars *vars = moby->v;
    if (vars->stop == vars->x6B0) return 1;
    if (vars->x6B8 != -1 && vars->stop == vars->x6B8) return 1;
    return 0;
}
/* localdecomp:end func_L01_003C6628 */

/* localdecomp:start func_L01_003C6668 */
extern int level_chunk_current[];
/* Returns 1 when the transport has an alternate cuboid and the current level chunk is its
   alternate chunk. */
int transport_in_alt_chunk(char *moby) {
    moby = *(char **)(moby + 104);
    if (*(int *)(moby + 204) == -1) {
        return 0;
    }
    return level_chunk_current[0] == *(int *)(moby + 224);
}
/* localdecomp:end func_L01_003C6668 */

/* localdecomp:start func_L01_003C6698 */
extern int transport_start_stop(char *, char *);
/* Returns the transport's current stop, or -1 when it is at its starting stop. */
int transport_stop_unless_start(char *moby)
{
    char *vars = *(char **)(moby + 104);
    int start = transport_start_stop(moby, vars);
    int stop = -1;
    if (*(int *)(vars + 1724) != start) {
        stop = *(int *)(vars + 1724);
    }
    return stop;
}
/* localdecomp:end func_L01_003C6698 */

/* localdecomp:start func_L01_003C66D8 */
extern int transport_start_stop(char *, char *);
/* Calls `transport_start_stop`, the starting-stop lookup, with the transport's pvars. */
void transport_start_stop_call(void *moby) {
    ((void (*)(void *, s32))transport_start_stop)(moby, *(s32 *)((u8 *)moby + 0x68));
}
/* localdecomp:end func_L01_003C66D8 */

/* localdecomp:start func_L01_003C66F8 */
extern void transport_ramp_reset_shut(s32 unused, u8 *s);
extern int transport_start_stop(char *, char *);


extern s32 transport_last_stop_index;
__asm__(".extern D_L01_001DEE54, 4");
extern void ship_set_destination(TransportMoby *, TransportVars *, s32);
extern void moby_set_state(TransportMoby *, s32, s32);
extern void transport_show(TransportMoby *, TransportVars *);

/* Sends the transport to stop id (the starting stop if negative) and, unless it is in state 4 or
   5, resets it to arriving there with the ramp shut. */
void transport_set_stop(TransportMoby *moby, s32 stop, s32 hide_squad) {
    TransportVars *vars = moby->pVars;
    s32 previous_stop;

    if (stop < 0) {
        stop = ((s32 (*)(TransportMoby *, TransportVars *))transport_start_stop)(moby, vars);
    }
    previous_stop = vars->stop;
    vars->stop = stop;
    transport_last_stop_index = stop;
    vars->hide_squad = hide_squad;
    ship_set_destination(moby, vars, stop != previous_stop);
    if ((u32)(moby->state - 4) >= 2) {
        moby_set_state(moby, 3, -1);
        ((void (*)(TransportMoby *, TransportVars *))transport_ramp_reset_shut)(moby, vars);
        transport_show(moby, vars);
    }
}
/* localdecomp:end func_L01_003C66F8 */

/* localdecomp:start func_L01_003C67A0 */
extern void transport_hide(void *, TransportVars *);


/* Dismisses a landed transport (state 4): it goes on to leave if the stop has a departure path,
   else it is put away at once. */
void transport_dismiss(TransportMoby *moby) {
    TransportVars *vars;

    if (moby->state == 4) {
        vars = moby->pVars;
        if (((TransportDeparturePaths *)vars)->tbl[vars->stop] != -1) {
            moby_set_state(moby, 5, -1);
        } else {
            transport_hide(moby, vars);
        }
    }
}
/* localdecomp:end func_L01_003C67A0 */

/* localdecomp:start func_L01_003C6808 */
extern s32 level_current;
extern u8 progress_flags[];
extern void progress_flag_set(s32);
/* Sets the moby's own progress flag (+0xB0) if it has one that is not yet set. */
void transport_set_progress_flag(u8 *moby) {
    if (moby[176] != 255) {
        if (!(progress_flags[moby[176] + level_current * 16] & 0x80)) {
            progress_flag_set(moby[176]);
        }
    }
}
/* localdecomp:end func_L01_003C6808 */

/* localdecomp:start func_L01_003C6860 */
extern u8 hero[];
extern u8 hero_position[];
extern s32 point_in_cuboid(void *, s32, s32);

/* Returns 1 when the hero stands on one of the transport's six part mobys or is inside its
   boarding cuboid. */
s32 transport_hero_aboard(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0x68);
    s32 *parts = (s32 *)(vars + 0x40);
    s32 i = 0;
    s32 part;
    s32 cuboid;
    s32 inside;
    u8 *ratchet = hero;

    while (i < 6) {
        part = *parts;
        i++;
        if (part != 0 && *(s32 *)(ratchet + 0x35C) == part) {
            return 1;
        }
        parts++;
    }
    cuboid = *(s32 *)(vars + 0xCC);
    if (cuboid != -1) {
        inside = point_in_cuboid(hero_position, cuboid, 0);
        if (inside != 0) {
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_L01_003C6860 */

/* localdecomp:start func_L01_003C68E8 */
#include "vu0.h"

extern f32 D_L01_001DEE00_003C68E8;
__asm__(".extern D_L01_001DEE00_003C68E8, 4");
extern u8 hero_position[];
extern void hero_move_to(void *, s32, f32);
extern void vec_set_length(void *, void *, f32);
extern void vec_scale(void *, void *, f32);
extern f32 fast_atan2(f32, f32);
extern void hero_change_state(s32, s32);

/* Walks the hero off the transport to a point the given distance (plus a base) from where he
   stands, along the direction given or the transport's forward axis. Adding 1000 to the distance
   selects walk mode 2; a total of zero or less keeps him where he is. */
void transport_walk_hero(u8 *moby, f32 *direction, f32 distance) {
    vu0_v4 goal;
    f32 length = D_L01_001DEE00_003C68E8 + distance;
    u8 *vars = *(u8 **)(moby + 0x68);
    f32 yaw;

    if (length <= 0.0f) {
        hero_move_to(hero_position, 0, *(f32 *)(hero_position + 0x18));
        return;
    }
    if (distance > 1000.0f) {
        length -= 1000.0f;
        vars[0x100] = 2;
    } else {
        vars[0x100] = 1;
    }
    if (direction != 0) {
        vec_set_length(&goal, direction, length);
        yaw = fast_atan2(direction[0], direction[1]);
    } else {
        vec_scale(&goal, moby + 0xC0, length);
        yaw = *(f32 *)(moby + 0xF8);
    }
    vec_add_ab(&goal, &goal, hero_position);
    hero_move_to(&goal, 1, yaw);
    if (*(s32 *)(hero_position + 0x2544) == 0x68) {
        hero_change_state(0x66, 2);
    }
}
/* localdecomp:end func_L01_003C68E8 */

/* localdecomp:start func_L01_003C69F8 */
extern u8 *level_cuboids_l01_003C69F8;
extern s32 D_L01_001DF95C_003C69F8;
extern f32 D_L01_001DEC70_003C69F8;
__asm__(".extern D_L01_001DEC70_003C69F8, 4");
extern s32 hero_moby[];
extern f32 vec_distance(void *, void *);
extern void transport_teleport(void *, void *, void *, void *);
extern void transport_show_for_flight_003C69F8(TransportMoby *, TransportVars *, s32);
extern void ship_flight_start_003C69F8(TransportMoby *, TransportVars *, s32, s32, s32);
extern void transport_show_003C69F8(TransportMoby *, TransportVars *);
extern void transport_ramp_reset_shut_003C69F8(s32 unused, u8 *s);
extern void camera_scripted_set_003C69F8(s32, void *, void *, s32, s32, s32);
extern void transport_camera_update_003C69F8(TransportMoby *, TransportVars *);
extern void transport_seat_hero_003C69F8(TransportMoby *, TransportVars *, s32);
extern void environment_apply_nearest_point_003C69F8(s32);
extern void moby_set_state_003C69F8(TransportMoby *, s32, s32);
typedef struct {
    u8 pad0[0xB0];
    s32 wB0;
    u8 padB4[0xC8 - 0xB4];
    s32 wC8;
    u8 padCC[0x6BC - 0xCC];
    s32 stop;
    u8 pad6C0[0x760 - 0x6C0];
    s32 a[4];
    s32 b[4];
    s32 c[4];
    s32 d[4];
} TransportDepartStops;

/* Starts a ride away from the current stop: loads its flight chunk, moves the transport to the
   boarding cuboid if it has strayed, starts the departure path and scripted camera, seats the
   hero and enters state 8. Returns 0 if the stop has no departure path. */
s32 transport_ride_depart(TransportMoby *moby) {
    TransportVars *vars = moby->pVars;
    TransportDepartStops *stops = (TransportDepartStops *)vars;
    u8 *box;
    u8 *camera_box;

    if (stops->d[stops->stop] == -1) {
        return 0;
    }
    transport_show_for_flight_003C69F8(moby, vars, stops->stop);
    box = level_cuboids_l01_003C69F8 + (stops->b[stops->stop] << 7);
    if (D_L01_001DEC70_003C69F8 < vec_distance((u8 *)moby + 0x10, box + 0x30)) {
        transport_teleport(moby, vars, box + 0x30, box + 0x70);
    }
    ship_flight_start_003C69F8(moby, vars, stops->d[stops->stop], -1, 0);
    stops->wC8 = 0;
    transport_show_003C69F8(moby, vars);
    if (stops->wB0 != 2) {
        transport_ramp_reset_shut_003C69F8((s32)moby, (u8 *)vars);
    }
    camera_box = level_cuboids_l01_003C69F8 + (stops->a[stops->stop] << 7);
    camera_scripted_set_003C69F8(0, camera_box + 0x30, camera_box + 0x70, 4, 0, 0);
    transport_camera_update_003C69F8(moby, vars);
    transport_seat_hero_003C69F8(moby, vars, 1);
    environment_apply_nearest_point_003C69F8(hero_moby[0]);
    D_L01_001DF95C_003C69F8 = 1;
    moby_set_state_003C69F8(moby, 8, -1);
    return 1;
}
/* localdecomp:end func_L01_003C69F8 */

/* localdecomp:start func_L01_003C6B98 */
/* Returns 1 unless the transport is in state 8 or 9, flying away with the hero. */
s32 transport_not_departing(u8 *moby) {
    u32 limit = 1;
    return limit < (u8)(moby[32] - 8);
}
/* localdecomp:end func_L01_003C6B98 */

/* localdecomp:start func_L01_003C6BB0 */
extern u8 *level_cuboids_l01_003C6BB0;
extern s32 D_L01_001DF95C_003C6BB0;
extern f32 transport_arrive_start_speed;
__asm__(".extern D_L01_001DEC8C, 4");
extern s32 hero_moby[];

extern void transport_show_for_flight(TransportMoby *, TransportVars *, s32);
extern void ship_flight_start(TransportMoby *, TransportVars *, s32, s32, s32);
extern void camera_scripted_set(s32, void *, void *, s32, s32, s32);
extern void transport_camera_update(TransportMoby *, TransportVars *);
extern void transport_seat_hero(TransportMoby *, TransportVars *, s32);
extern void environment_apply_nearest_point(s32);
typedef struct {
    u8 pad0[0xC8];
    f32 fC8;
    u8 padCC[0x104 - 0xCC];
    s32 w104;
    u8 pad108[0x760 - 0x108];
    s32 a[4];
    s32 b[4];
    s32 c[4];
} TransportArriveStops;

/* Starts a ride arriving at stop idx (the starting stop if negative): loads its flight chunk,
   starts the arrival path and scripted camera, seats the hero and enters state 11. Returns 0 if
   the stop has no arrival path. */
s32 transport_ride_arrive(TransportMoby *moby, s32 stop) {
    TransportVars *vars = moby->pVars;
    TransportArriveStops *stops = (TransportArriveStops *)vars;
    u8 *box;

    if (stop < 0) {
        stop = transport_start_stop((char *)moby, (char *)vars);
    }
    if (stops->c[stop] == -1) {
        return 0;
    }
    stops->w104 = stop;
    transport_show_for_flight(moby, vars, stop);
    ship_flight_start(moby, vars, stops->c[stop], stops->b[stop], 1);
    stops->fC8 = transport_arrive_start_speed * 0.020000001f;
    transport_show(moby, vars);
    transport_ramp_reset_shut((s32)moby, (u8 *)vars);
    box = level_cuboids_l01_003C6BB0 + (stops->a[stop] << 7);
    camera_scripted_set(0, box + 0x30, box + 0x70, 4, 0, 0);
    transport_camera_update(moby, vars);
    transport_seat_hero(moby, vars, 1);
    environment_apply_nearest_point(hero_moby[0]);
    D_L01_001DF95C_003C6BB0 = 1;
    moby_set_state(moby, 0xB, -1);
    return 1;
}
/* localdecomp:end func_L01_003C6BB0 */

/* localdecomp:start func_L01_003C6D00 */
/* Returns 1 unless the transport is in state 11, flying in with the hero. */
s32 transport_not_arriving(u8 *moby) {
    return moby[32] != 11;
}
/* localdecomp:end func_L01_003C6D00 */

/* localdecomp:start func_L01_003C6D10 */
extern void transport_scenery_shown(void *, s32);
/* Returns nothing itself: calls `transport_scenery_shown` with the transport's pvars, the check that its
   scenery group is switched on. */
void transport_group_on_call(void *moby) {
    transport_scenery_shown(moby, *(s32 *)((u8 *)moby + 0x68));
}
/* localdecomp:end func_L01_003C6D10 */

/* localdecomp:start func_L01_003C6D30 */
extern f32 transport_bob_height;
__asm__(".extern D_L01_001DEC54, 4");
extern f32 transport_bob_height_speed;
__asm__(".extern D_L01_001DEC58, 4");
extern f32 transport_bob_extra_tilt_phase;
__asm__(".extern D_L01_001DEC5C, 4");
extern f32 transport_bob_extra_tilt;
__asm__(".extern D_L01_001DEC60, 4");
extern f32 transport_bob_tilt;
__asm__(".extern D_L01_001DEC64, 4");
extern f32 transport_bob_tilt_speed_a;
__asm__(".extern D_L01_001DEC68, 4");
extern f32 transport_bob_tilt_speed_b;
__asm__(".extern D_L01_001DEC6C, 4");
extern f32 fast_sin(f32);
extern f32 fast_cos(f32);

typedef struct {
    u8 pad0[0xB4];
    f32 height_phase;
    f32 xB8;
    f32 xBC;
} TransportBobVars;

/* Advances the transport's three bobbing phases and returns this frame's height offset and two
   tilt angles. */
void transport_bob(void *moby, TransportBobVars *vars, f32 *height_out, f32 *tilt_x_out, f32 *tilt_y_out) {
    vars->height_phase = angle_add(vars->height_phase, transport_bob_height_speed * 0.017453292f * 0.020000001f);
    *height_out = fast_sin(vars->height_phase) * transport_bob_height;
    *tilt_x_out = transport_bob_tilt * fast_sin(vars->xB8) * fast_sin(vars->xBC) * 1.5f;
    *tilt_y_out = transport_bob_tilt * fast_sin(vars->xB8) * fast_cos(vars->xBC);
    vars->xB8 = angle_add(vars->xB8, transport_bob_tilt_speed_a * 0.017453292f * 0.020000001f);
    vars->xBC = angle_add(vars->xBC, transport_bob_tilt_speed_b * 0.017453292f * 0.020000001f);
    *tilt_y_out += fast_sin(vars->height_phase + transport_bob_extra_tilt_phase) * transport_bob_extra_tilt;
}
/* localdecomp:end func_L01_003C6D30 */

/* localdecomp:start func_L01_003C6E78 */
/* Starts lowering the ramp if it is shut or closing. */
void transport_ramp_open(void *moby, s32 *vars) {
    switch (vars[0xB0 / 4]) {
    case 0:
        vars[0xB0 / 4] = 1;
        break;
    case 1:
    case 2:
        break;
    case 3:
        vars[0xB0 / 4] = 1;
        break;
    }
}
/* localdecomp:end func_L01_003C6E78 */

/* localdecomp:start func_L01_003C6EC0 */
extern int frame_counter;
/* Starts raising the ramp if it is open or opening, noting the frame. */
void transport_ramp_close(int moby, unsigned char *vars) { int ramp_state = *(int *)(vars + 0xB0); if (ramp_state < 3) { if (ramp_state > 0) { int frame = frame_counter; *(int *)(vars + 0xB0) = 3; *(int *)(vars + 0xA4) = frame; } } }
/* localdecomp:end func_L01_003C6EC0 */

/* localdecomp:start func_L01_003C6EF0 */
extern u8 sound_slots_base[];
extern void sound_stop(s32 a0);
/* Resets the ramp to shut at once and stops its sound. */
void transport_ramp_reset_shut(s32 unused, u8 *vars) {
    s32 sound_slot;
    u8 *sound;

    *(s32 *)(vars + 1652) = 0;
    sound_slot = *(s32 *)(vars + 160);
    *(s32 *)(vars + 1684) = 0;
    *(s32 *)(vars + 1704) = 0;
    *(s32 *)(vars + 176) = 0;
    if (sound_slot != -1) {
        sound = sound_slots_base + sound_slot * 128;
        if (*(s32 *)(sound + 220) == *(s32 *)(vars + 76) && sound[208] != 0) {
            sound_stop(sound_slot);
        }
    }
    *(s32 *)(vars + 160) = -1;
}
/* localdecomp:end func_L01_003C6EF0 */

/* localdecomp:start func_L01_003C6F68 */
extern f32 ship_ramp_open_angle;
__asm__(".extern D_L01_001DEC1C, 4");
extern f32 ship_ramp_extension_length;
__asm__(".extern D_L01_001DEC3C, 4");
extern void ship_ramp_open(void *, void *);

typedef struct {
    u8 pad0[0x4C];
    s32 x4C;
    u8 pad50[0xA0 - 0x50];
    s32 xA0;
    u8 padA4[0xB0 - 0xA4];
    s32 ramp_state;
    u8 padB4[0x674 - 0xB4];
    f32 ramp_angle;
    u8 pad678[0x694 - 0x678];
    f32 x694;
    u8 pad698[0x6A8 - 0x698];
    f32 ramp_extension;
} TransportRampVars;

/* Sets the ramp fully open at once, poses it and stops its sound. */
void transport_ramp_snap_open(void *moby, s32 vars_addr) {
    TransportRampVars *vars = (TransportRampVars *)vars_addr;
    s32 sound_slot;
    u8 *sound;

    vars->ramp_state = 2;
    vars->ramp_extension = ship_ramp_extension_length;
    vars->ramp_angle = ship_ramp_open_angle * 0.017453292f;
    vars->x694 = ship_ramp_open_angle * 0.017453292f;
    ship_ramp_open(moby, vars);
    sound_slot = vars->xA0;
    if (sound_slot != -1) {
        sound = sound_slots_base + sound_slot * 128;
        if (*(s32 *)(sound + 0xDC) == vars->x4C && sound[0xD0] != 0) {
            sound_stop(sound_slot);
        }
    }
    vars->xA0 = -1;
}
/* localdecomp:end func_L01_003C6F68 */
