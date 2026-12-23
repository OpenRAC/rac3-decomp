#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_004DEA00 */
extern void *evp_get_first_word_b(void *);
extern void *obj_nid2sn(void *);
extern void *obj_nid2ln(void *);
extern s32 OBJ_NAME_add(void *, s32, void *);
/* evp_add_cipher: Register cipher under its short and long names. Return zero on failure or the
 * final registration result. */
s32 evp_add_cipher(void *cipher)
{
    void *nid = evp_get_first_word_b(cipher);
    if (OBJ_NAME_add(obj_nid2sn(nid), 2, cipher) == 0) {
        return 0;
    }
    return OBJ_NAME_add(obj_nid2ln(nid), 2, cipher);
}
/* localdecomp:end func_L39_004DEA00 */

/* localdecomp:start func_L39_004DEA68 */
extern void *gui_screen_get_state(void *);
extern void *level_widget_get_size(void *);
extern void *obj_nid2sn(void *);
extern void *obj_nid2ln(void *);
extern s32 OBJ_NAME_add(void *, s32, void *);

/* evp_add_digest: Register both names of digest and any distinct key type aliases. Return zero
 * on failure or the final registration result. */
s32 evp_add_digest(void *digest) {
    void *nid;
    void *short_name;
    void *alias_nid;
    s32 status;

    nid = gui_screen_get_state(digest);
    short_name = obj_nid2sn(nid);
    if (OBJ_NAME_add(short_name, 1, digest) == 0) {
        return 0;
    }
    status = OBJ_NAME_add(obj_nid2ln(nid), 1, digest);
    if (status == 0) {
        return 0;
    }
    alias_nid = level_widget_get_size(digest);
    if (nid != alias_nid && alias_nid != 0) {
        if (OBJ_NAME_add(obj_nid2sn(alias_nid), 0x8001, short_name) == 0) {
            return 0;
        }
        status = OBJ_NAME_add(obj_nid2ln(alias_nid), 0x8001, short_name);
    }
    return status;
}
/* localdecomp:end func_L39_004DEA68 */
