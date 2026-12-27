#include "common.h"
#include "names/levels/level_39.h"
#include "structs/multiplayer_menu_records.h"

/* localdecomp:start func_L39_004F9A88 */
extern void CRYPTO_free(void *);

/*
 * Frees an OBJECT: its name strings and its content when it owns them (flags 4 and 8) and the
 * object itself when it is heap allocated (flag 1). A null pointer is ignored. Parameter p is the
 * object.
 */
void ASN1_OBJECT_free(struct ASN1OBJECTFreeValue *p) {
    if (p == 0) {
        return;
    }
    if (p->unk_14 & 4) {
        if (p->unk_00 != 0) {
            CRYPTO_free(p->unk_00);
        }
        if (p->unk_04 != 0) {
            CRYPTO_free(p->unk_04);
        }
        p->unk_04 = 0;
        p->unk_00 = 0;
    }
    if (p->unk_14 & 8) {
        if (p->unk_10 != 0) {
            CRYPTO_free(p->unk_10);
        }
        p->unk_10 = 0;
        p->unk_0C = 0;
    }
    if (p->unk_14 & 1) {
        CRYPTO_free(p);
    }
}
/* localdecomp:end func_L39_004F9A88 */
