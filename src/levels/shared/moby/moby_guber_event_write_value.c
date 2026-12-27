#include "common.h"
#include "names/levels/shared.h"
#include "pvars/shared_moby.h"
#include "structs/moby.h"

/* declared by functions of L40_00424920.c, which this file was cut from */
extern u8 *moby_guber_event_find(s32, s32, s32);

/* localdecomp:start func_L40_00424E68 */
extern void guber_event_set_times(void *, s32, s32);

/* Writes a float and 8 bytes into the moby's kind-2 event (creating it with priority 250 when
   none is queued) and sets its send priority from the float: 0 when the float is at least 5
   percent of the health (pVar +0x34), else 250. @param moby the moby @param bytes the 8 bytes
   @param value the float */
void moby_guber_event_write_value(struct Moby *moby, void *bytes, f32 value) {
    struct MobyGuberEventWriteValueVars *pvar = moby->pvar;
    u8 *event = moby_guber_event_find((s32)moby, 2, 1);
    if (event != 0) {
        f32 t;
        event[0x54] = 0;
        t = value;
        guber_event_write(event, &t, 4);
        guber_event_write(event, bytes, 8);
    } else {
        f32 t2;
        event = (u8 *)moby_guber_event_new(moby, 2, 0, 250);
        t2 = value;
        guber_event_write(event, &t2, 4);
        guber_event_write(event, bytes, 8);
    }
    if ((f32)pvar->unk_34 * 0.05f <= value) {
        guber_event_set_times(event, 0, 250);
    } else {
        guber_event_set_times(event, 250, 250);
    }
}
/* localdecomp:end func_L40_00424E68 */
