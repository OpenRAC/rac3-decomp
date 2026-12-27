#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_00508FD0 */
typedef struct {
    s32 unk_00;
    s32 unk_04;
    s32 unk_08;
} KeyBitString;
typedef struct {
    s32 unk_00;
    s32 unk_04;
    s32 unk_08;
    KeyBitString *unk_0C;
} PublicKeyInfoSlots;

extern void mem_set_checked(void *, s32, s32);
extern void *codec_run_with_output_sink(void *, s32, PublicKeyInfoSlots *, s32);
extern void codec_error_to_public(void *);
extern s32 public_key_info_template[];

/*
 * Sends an update to the key store (`codec_run_with_output_sink` with `public_key_info_template`)
 * built from the two words of arg3 and the given values. Parameters: arg0 the target, arg1 and
 * arg2 the values, arg3 a two-word key.
 */
void key_store_update(s32 target, s32 value_a, s32 value_b, KeyBitString *key) {
    KeyBitString a;
    PublicKeyInfoSlots b;

    mem_set_checked(&b, 0, sizeof(b));
    b.unk_04 = value_a;
    b.unk_08 = value_b;
    a.unk_00 = key->unk_00;
    a.unk_04 = key->unk_04;
    a.unk_08 = 0;
    b.unk_0C = &a;
    codec_error_to_public(codec_run_with_output_sink(public_key_info_template, 0, &b, target));
}
/* localdecomp:end func_L39_00508FD0 */
