#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
extern void (*D_00246F00[])(s32);
extern void (*D_00247100[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_0028CE58 */
/* A stream channel (rac2-decomp's StreamChannel, 0x28 bytes here). */
typedef struct {
    u32 handle;
    s16 track;
    s16 volume;
    s16 flags;
    s16 state;
    s16 fade;
    s16 unknown;
    s16 crossfade;
    s16 unknown2;
    s32 poll_interval;
    s32 sample_rate;
    u8 pad1C[0xC];
} Channel_0028CE58;
typedef struct {
    u8 pad00[0x2C];
    s16 field2c;
    u8 pad2E[0x3C - 0x2E];
    s16 nextTrack;
    s16 field3e;
    u8 pad40[4];
    Channel_0028CE58 channel[4];
} StreamState_0028CE58;
extern StreamState_0028CE58 D_00225660_0028CE58;
__asm__(".extern D_00225660_0028CE58, 16");
extern s32 D_002424D0;
/* Retail sets the wait counter through $gp and counts it down through %hi/%lo. */
extern s32 D_00244520;
extern s32 D_00244520_0028CE58;
__asm__(".extern D_00244520_0028CE58, 16");
extern void func_00194670(void);
extern s32 func_00194730(void);
extern s32 func_00193590(void);
extern s32 func_00139E08();
extern s32 func_00194948(s32);

/* Stops the streams: waits (at most 180 polls) for the stream service, then resets the four
   channels. */
void func_0028CE58(void) {
    StreamState_0028CE58 *s;

    D_002424D0 = 1;
    D_00244520 = 0xB4;
    func_00194670();
    func_00194730();
    while (func_00193590() != 0) {
        func_00139E08(0);
        if (D_00244520_0028CE58 == 0) {
            break;
        }
        D_00244520_0028CE58--;
    }
    func_00194948(1);
    s = &D_00225660_0028CE58;
    s->channel[0].state = 0;
    s->channel[0].flags = 0;
    s->channel[0].handle = 0;
    if (s->nextTrack != -1) {
        s->channel[0].track = s->nextTrack;
    }
    s->channel[1].state = 0;
    s->channel[1].flags = 0;
    s->channel[1].handle = 0;
    s->channel[2].state = 0;
    s->channel[2].flags = 0;
    s->channel[2].handle = 0;
    s->channel[3].state = 0;
    s->channel[3].flags = 0;
    s->channel[3].handle = 0;
    s->field2c = 0;
    s->nextTrack = -1;
    s->field3e = -1;
    D_002424D0 = 0;
}
/* localdecomp:end func_0028CE58 */
LINKER_REMNANT("asm/mp_core/remnants", func_0028CF28);
