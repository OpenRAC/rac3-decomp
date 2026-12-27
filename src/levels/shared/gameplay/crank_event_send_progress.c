#include "common.h"
#include "names/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "structs/shared_gameplay_records.h"

/* localdecomp:start func_L40_0041B6B8 */
extern struct EventRecord *moby_guber_event_new(void *a, s32 b, s32 c);
extern void guber_event_write(void *a, void *b, s32 n);

/*
 * Sends the crank's progress event (kind 0): the progress float, a value word, the owner slot
 * (pVar +0x50) and a type byte.
 * @param crank the crank moby.
 */
void crank_event_send_progress(struct Moby *crank, s32 kind, s32 value, f32 progress) {
    u8 c[16];
    struct {
        f32 progress;
        s32 i;
        s32 p;
    } buf;
    struct CrankVars *crank_vars = crank->pvar;
    struct EventRecord *event = moby_guber_event_new(crank, 0, 0);
    buf.progress = progress;
    guber_event_write(event, &buf.progress, 4);
    buf.i = value;
    guber_event_write(event, &buf.i, 4);
    buf.p = crank_vars->mp_player_index;
    guber_event_write(event, &buf.p, 4);
    c[0] = kind;
    guber_event_write(event, c, 1);
}
/* localdecomp:end func_L40_0041B6B8 */

/* localdecomp:start func_L40_0041B770 */
extern s32 net_time[];

/*
 * Sends the crank's grab event (kind 1): the player slot taking it (-1 to let go; then with a
 * 250-tick delay) and the current net time.
 * @param crank the crank moby
 * @param player_slot the grabbing player's slot, or -1.
 */
void crank_event_send_grab(void *crank, s32 player_slot) {
    s32 buf[2];
    struct EventRecord *event;
    if (player_slot == -1) {
        event = ((void *(*)(void *, s32, s32, s32))moby_guber_event_new)(crank, 1, 0, 250);
    } else {
        event = ((void *(*)(void *, s32, s32, s32))moby_guber_event_new)(crank, 1, 0, -1);
    }
    buf[0] = player_slot;
    guber_event_write(event, &buf[0], 4);
    buf[1] = net_time[0];
    guber_event_write(event, &buf[1], 4);
}
/* localdecomp:end func_L40_0041B770 */
