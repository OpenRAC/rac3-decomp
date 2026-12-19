#include "structs/mp_voice_encoder.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
extern void func_0019D368(void);
extern s32 func_0019D248(s32 decoder, u8 *data);
extern void func_0019D210(VoiceHandle *);
/* --- end of declarations from other files --- */

typedef struct {
    u8 bytes[8];
} VoicePacket;

extern u8 D_002406E0[];
extern VoicePacket D_0023EE60[];
extern VoicePacket D_0023F260[];
extern VoicePacket D_0023F660[];

extern u8 D_002406E8;
extern u8 D_002406E9[] __attribute__((section(".sdata")));
extern u8 D_002406EA[] __attribute__((section(".sdata")));
/* Linker name of the first of the three decoder state words. */
extern s32 D_002417A8;
extern s32 D_002417AC[] __attribute__((section(".sdata")));
extern s32 D_002417B0[] __attribute__((section(".sdata")));
extern s32 func_0018A118(VoiceHandle *, u16);
extern s32 func_0018A160(VoiceHandle *, u16);

/* localdecomp:start func_0019D210 */
void func_0019D210(VoiceHandle *encoder)
{
    func_0018A118(encoder, 300);
    func_0018A160(encoder, 160);
}
/* localdecomp:end func_0019D210 */

/* localdecomp:start func_0019D248 */
s32 func_0019D248(s32 decoder, u8 *data)
{
    /* The PAL test includes a count of 128. Keep its exact comparison. */
    switch (decoder) {
    case 0:
        if (D_002406E0[0] <= 128) {
            D_0023EE60[D_002406E0[0]] = *(VoicePacket *)data;
            D_002406E0[0]++;
            return 8;
        }
        return 0;
    case 1:
        if (D_002406E0[1] <= 128) {
            D_0023F260[D_002406E0[1]] = *(VoicePacket *)data;
            D_002406E0[1]++;
            return 8;
        }
        return 0;
    case 2:
        if (D_002406E0[2] <= 128) {
            D_0023F660[D_002406E0[2]] = *(VoicePacket *)data;
            D_002406E0[2]++;
            return 8;
        }
        return 0;
    }
    return 0;
}
/* localdecomp:end func_0019D248 */

/* localdecomp:start func_0019D368 */
void func_0019D368(void)
{
    D_002417A8 = 0;
    D_002406E0[0] = 0;
    D_002406E0[2] = 0;
    D_002406E0[1] = 0;
    D_002417AC[0] = 0;
    D_002417B0[0] = 0;
    D_002406EA[0] = 0;
    D_002406E9[0] = 0;
    D_002406E8 = 0;
}
/* localdecomp:end func_0019D368 */
