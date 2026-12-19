#include "structs/mp_voice_encoder.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern void *(*D_00240780)(s32, s32);
extern u16 D_00240788;
extern s32 D_0024078C;
extern s32 func_0018D8E0(VoiceSynth **, VoiceSynth **, VoiceSynth **);
extern s32 func_0018E458(DecoderHandle **, DecoderHandle **, DecoderHandle **);

/* localdecomp:start func_0018E258 */
s32 func_0018E258(DecoderHandle **first, DecoderHandle **second, DecoderHandle **third)
{
    DecoderHandle *a;
    DecoderHandle *b;
    DecoderHandle *c;

    if (!first || !second || !third) {
        return 6170;
    }
    *first = 0;
    *second = 0;
    *third = 0;
    a = D_00240780(1, sizeof(*a));
    if (!a) {
        return 6000;
    }
    *first = a;
    a->type = 11;
    a->magic = 0xFACE;
    b = D_00240780(1, sizeof(*b));
    if (!b) {
        return 6000;
    }
    *second = b;
    b->type = 11;
    b->magic = 0xFACE;
    c = D_00240780(1, sizeof(*c));
    if (!c) {
        return 6000;
    }
    *third = c;
    c->type = 11;
    c->magic = 0xFACE;
    if (D_0024078C == 3) {
        a->work = D_00240780(4096, 1);
        if (!a->work) {
            return 6000;
        }
        a->scratch = D_00240780(4096, 1);
        if (!a->scratch) {
            return 6000;
        }
        b->work = D_00240780(4096, 1);
        if (!b->work) {
            return 6000;
        }
        b->scratch = D_00240780(4096, 1);
        if (!b->scratch) {
            return 6000;
        }
        c->work = D_00240780(4096, 1);
        if (!c->work) {
            return 6000;
        }
        c->scratch = D_00240780(4096, 1);
        if (!c->scratch) {
            return 6000;
        }
    }
    if (func_0018D8E0(&a->state, &b->state, &c->state)) {
        func_0018E458(first, second, third);
        return 6000;
    }
    D_00240788++;
    return 0;
}
/* localdecomp:end func_0018E258 */

extern void (*D_00240784)(void *);

extern s32 func_0018DB38(VoiceSynth **, VoiceSynth **, VoiceSynth **);

/* localdecomp:start func_0018E458 */
s32 func_0018E458(DecoderHandle **first, DecoderHandle **second, DecoderHandle **third)
{
    DecoderHandle *a;
    DecoderHandle *b;
    DecoderHandle *c;

    if (!first || !second || !third) {
        return 6170;
    }
    if (!*first || (*first)->magic != 0xFACE) {
        return 6100;
    }
    if ((*first)->type != 11) {
        return 6115;
    }
    if (!*second || (*second)->magic != 0xFACE) {
        return 6100;
    }
    /* PAL checks the third type here, before testing that handle for null. */
    if ((*third)->type != 11) {
        return 6115;
    }
    if (!*third || (*third)->magic != 0xFACE) {
        return 6100;
    }
    D_00240788--;
    a = *first;
    b = *second;
    c = *third;
    a->magic = 0;
    b->magic = 0;
    c->magic = 0;
    func_0018DB38(&a->state, &b->state, &c->state);
    if (a->work) {
        D_00240784(a->work);
        a->work = 0;
    }
    if (a->scratch) {
        D_00240784(a->scratch);
        a->scratch = 0;
    }
    if (b->work) {
        D_00240784(b->work);
        b->work = 0;
    }
    if (b->scratch) {
        D_00240784(b->scratch);
        b->scratch = 0;
    }
    if (c->work) {
        D_00240784(c->work);
        c->work = 0;
    }
    if (c->scratch) {
        D_00240784(c->scratch);
        c->scratch = 0;
    }
    if (a) {
        D_00240784(a);
    }
    if (b) {
        D_00240784(b);
    }
    if (c) {
        D_00240784(c);
    }
    return 0;
}
/* localdecomp:end func_0018E458 */
