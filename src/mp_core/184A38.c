#include "structs/mp_voice_encoder.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern s32 D_0024078C;
__asm__(".extern D_0024078C, 16");
extern s32 D_00240798;
extern s32 D_002407A8;
__asm__(".extern D_002407A8, 16");
extern s32 D_002407AC;
__asm__(".extern D_002407AC, 16");
extern s32 D_002407B0;
__asm__(".extern D_002407B0, 16");
extern u8 D_001BDFA0[];
extern u8 D_001BE4B0[];
extern void func_001845F0(s32);
extern void func_001846B8(s32);

typedef struct {
    u8 pad00[4];
    void *source;
    void *dest;
} Buffer_184AB0;

typedef struct {
    u8 pad00[0x1C];
    Buffer_184AB0 *buffer;
} Voice_184AB0;
extern void func_00184998(void *source, u32 address, s32 size);
extern void *func_00184FF8(void *, const void *, s32);
extern void func_00184A00(void);

/* localdecomp:start func_00184A38 */
s32 func_00184A38(void) {
    if (D_0024078C == 4) {
        func_001845F0(D_00240798);
        func_00184998(D_001BDFA0, 0x70003210, D_002407AC);
        func_00184FF8((void *)D_002407A8, D_001BE4B0, D_002407B0);
        func_00184A00();
        D_00240798 = 1;
    }
    return 0;
}
/* localdecomp:end func_00184A38 */
/* localdecomp:start func_00184AB0 */
s32 func_00184AB0(Voice_184AB0 *voice) {
    if (D_0024078C == 4) {
        func_001846B8(D_00240798);
        func_00184998(D_001BDFA0, 0x70003210, D_002407AC);
        func_00184FF8((void *)D_002407A8, D_001BE4B0, D_002407B0);
        func_00184A00();
        D_00240798 = 1;
    }
    func_00184FF8(voice->buffer->dest, voice->buffer->source, 0x3210);
    return 0;
}
/* localdecomp:end func_00184AB0 */
