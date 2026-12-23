#include "common.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L40_00413200 */
extern s32 moby_guber_event_new(s32, s32, s32, s32);
extern void guber_event_write(s32, void *, s32);

/* vehicle_pad_event_send_board: sends a vehicle pad's "board" event (moby_guber_event_new with the player index as its kind) carrying the player index, a 16-byte position, the facing angle and the has_vehicle word.
 * vehicle_pad_net_event reads it back on every console.
 * @param pad the pad moby
 * @param player_index local player slot
 * @param position where the player stands
 * @param has_vehicle 1 when a vehicle is linked
 * @param facing the player's heading */
void vehicle_pad_event_send_board(s32 pad, s32 player_index, void *position, s32 has_vehicle, f32 facing) {
    s32 event;
    s32 x;
    f32 y;
    s32 z;

    event = moby_guber_event_new(pad, player_index, 0, -1);
    x = player_index;
    guber_event_write(event, &x, 4);
    guber_event_write(event, position, 16);
    y = facing;
    guber_event_write(event, &y, 4);
    z = has_vehicle;
    guber_event_write(event, &z, 4);
}
/* localdecomp:end func_L40_00413200 */
