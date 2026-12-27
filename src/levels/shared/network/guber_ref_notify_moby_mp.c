#include "common.h"
#include "names/levels/shared.h"
#include "structs/moby.h"


/* localdecomp:start func_L39_0066DD88 */
/* Returns whether the word of obj equals value. */
s32 func_L39_0066DD88(struct Moby *obj, s32 value) {
    return *(s32 *)&obj->next == value;
}
/* localdecomp:end func_L39_0066DD88 */

/* localdecomp:start func_L39_0066DD98 */
/* Does nothing. */
void func_L39_0066DD98(void) {

}
/* localdecomp:end func_L39_0066DD98 */

/* localdecomp:start func_L39_0066DDA0 */
/* Does nothing. */
void func_L39_0066DDA0(void) {

}
/* localdecomp:end func_L39_0066DDA0 */

/* localdecomp:start func_L39_0066DDA8 */
typedef void (*F_66B4A0)(s32, s32);

typedef struct {
    u8 pad0[0xC];
    F_66B4A0 fnC;
} MobyHandlerTable;

typedef struct {
    u8 pad0[0x18];
    s32 moby;
} GuberMobyLink;

typedef struct {
    s32 uid;
    u8 pad4[0x10 - 0x4];
    s32 moby;
    F_66B4A0 fn14;
    s32 unk_18;
} GuberMobyRef;

extern GuberMobyLink *guber_find(s32 a0);
extern MobyHandlerTable *moby_class_interface(s32 a0);

/*
 * Looks up the moby for the reference's object ID, takes the handler of its class interface and,
 * if there is one, calls it with 1. Clears the stored time.
 */
void guber_ref_notify_moby_mp(GuberMobyRef *ref) {
    MobyHandlerTable *interface;
    ref->moby = guber_find(ref->uid)->moby;
    interface = moby_class_interface(ref->moby);
    if (interface != 0) {
        ref->fn14 = interface->fnC;
        ref->fn14(ref->moby, 1);
    } else {
        ref->fn14 = 0;
    }
    ref->unk_18 = 0;
}
/* localdecomp:end func_L39_0066DDA8 */
