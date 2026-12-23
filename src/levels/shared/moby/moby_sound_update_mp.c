#include "common.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_005AA700 */
extern u8 mp_sound_state[];
extern void sound_stop_mp(int);
extern int moby_play_sound_mp(int, int, char *);

/* Keeps a moby's sound slot (+0x6D, 0xFF for none) in step with the sound it asks for (+0x6C):
   drops a slot taken by another moby, stops the sound when the request changes or the moby's
   flags forbid it, and otherwise starts the requested one. */
void moby_sound_update_mp(void *moby_ptr)
{
    u8 *moby = (u8 *)moby_ptr;
    if (moby[0x6D] != 0xFF) {
        u8 *slot = mp_sound_state + moby[0x6D] * 0x80;
        if (*(int *)(slot + 0xDC) != (int)moby) {
            moby[0x6D] = 0xFF;
        } else if (*(short *)(slot + 0xCA) != moby[0x6C] ||
                   (*(unsigned short *)(moby + 0x34) & 0x40) != 0 ||
                   (*(unsigned short *)(moby + 0x7C) & 0x8000) != 0) {
            sound_stop_mp(moby[0x6D]);
            moby[0x6D] = 0xFF;
        }
    } else if (moby[0x6C] != 0xFF &&
               (*(unsigned short *)(moby + 0x34) & 0x40) == 0 &&
               (*(long *)(moby + 0x78) & 0x0004800000000000L) == 0) {
        moby[0x6D] = (u8)moby_play_sound_mp(moby[0x6C], 4, (char *)moby);
    }
}
/* localdecomp:end func_L39_005AA700 */
