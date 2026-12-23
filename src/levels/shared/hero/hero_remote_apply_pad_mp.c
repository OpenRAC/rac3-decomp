#include "common.h"
#include "names/levels/shared.h"

typedef struct GuberEvent { u32 w0; s32 w4; s32 w8; u8 p0[0x49]; u8 b55; u8 p1x; struct GuberEvent *next; } GuberEvent;
typedef struct N_65FE10 { u8 pad[0x58]; struct N_65FE10 *next; } N_65FE10;
typedef void (*Fn_6600D8)(void *, void *);
typedef struct {
    u32 pad0 : 4;
    u32 cap : 6;
    u32 pad1 : 22;
} GuberEventHeader;

/* localdecomp:start func_L39_00663900 */
extern void pad_process_report_mp(u8 *a, u8 *b, int c);

/* Loads the next received input into a remote player's stand-in pad: saves the previous button
   words, clears the current ones and applies the 20 bytes held in his player data. */
void hero_remote_apply_pad_mp(u8 *ratchet)
{
    *(int *)(*(u8 **)(ratchet + 9524) + 428) = *(int *)(*(u8 **)(ratchet + 9524) + 840);
    *(int *)(*(u8 **)(ratchet + 9524) + 416) = 0;
    *(int *)(*(u8 **)(ratchet + 9524) + 444) = *(int *)(*(u8 **)(ratchet + 9524) + 432);
    *(int *)(*(u8 **)(ratchet + 9524) + 432) = 0;
    pad_process_report_mp(*(u8 **)(ratchet + 9524), *(u8 **)(ratchet + 9560) + 3148, 20);
}
/* localdecomp:end func_L39_00663900 */
