#include "common.h"
#include "names/levels/level_39.h"

/* declared by functions of L39_004BB4C0.c, which this file was cut from */
extern s32 (*ssl_name_compare_hook[])(void);
extern s32 (*ssl_name_count_hook[])(void);
extern s32 (*ssl_name_entry_hook[])(void);
extern s32 (*ssl_store_new_hook[])(void);
extern s32 (*ssl_find_subject_hook[])(void);
extern s32 (*ssl_store_ctx_new_hook[])(void);
extern s32 ERR_put_error(s32, s32, s32, s32, s32);

/* declared by functions of L39_004BBE70.c, which this file was cut from */
extern s32 ERR_put_error(s32, s32, s32, s32, s32);

/* localdecomp:start func_L39_004BBF98 */
typedef struct {
    s32 type;
    s32 pad04;
    long data;
    s32 length;
    s32 pad14[3];
} SslNameEntryField;

__asm__(".extern D_L39_00443424, 16");
extern s32 (*ssl_name_entry_parts_hook[])(s32, SslNameEntryField *, SslNameEntryField *);
extern s32 ERR_put_error(s32, s32, s32, s32, s32);

/* ssl_unpack_name_entry: Split entry into object identifier and value. Copy each requested type,
 * length and data pointer on success. Return the method status or zero. */
s32 ssl_unpack_name_entry(s32 entry, s32 *oid_type, s32 *oid_size, long *oid, s32 *value_type, s32 *value, long *value_size) {
    SslNameEntryField object;
    SslNameEntryField attribute;
    s32 ret;

    if (ssl_name_entry_parts_hook[0] == 0) {
        ERR_put_error(26, 123, 14, 0, 0);
        return 0;
    }
    ret = ssl_name_entry_parts_hook[0](entry, &object, &attribute);
    if (ret == 1) {
        if (oid_type != 0) *oid_type = object.type;
        if (oid_size != 0) *oid_size = object.length;
        if (oid != 0) *oid = object.data;
        if (value_type != 0) *value_type = attribute.type;
        if (value != 0) *value = attribute.length;
        if (value_size != 0) *value_size = attribute.data;
    }
    return ret;
}
/* localdecomp:end func_L39_004BBF98 */

LINKER_REMNANT("asm/levels", func_L39_004BC088);
