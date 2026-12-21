#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern void *mp_libc_context[];
extern char *environment_find(void *, const char *, s32 *);

LINKER_REMNANT("asm/mp_core/remnants", func_0011C088);

/* localdecomp:start func_0011C090 */
/* getenv: Look up name in the current environment and return its value string or null. */
char * func_0011C090(const char *name) {
    s32 index;

    return environment_find(mp_libc_context[0], name, &index);
}
/* localdecomp:end func_0011C090 */

extern char ***mp_environment_slot;
extern void environment_lock(void *);
extern void environment_unlock(void *);
extern s32 func_00120B70(const char *, const char *, u32);

/* localdecomp:start environment_find */
/* environment_find: Search the environment under the lock for context. Match name up to the
 * first equals sign. On success store the entry index in offset and return its value,
 * otherwise return null. */
char *environment_find(void *context, const char *name, s32 *offset) {
    const char *cursor;
    s32 length;
    char **entry;

    environment_lock(context);
    if (*mp_environment_slot == 0)
        return 0;
    length = 0;
    for (cursor = name; *cursor && *cursor != '='; ++cursor)
        length++;
    for (entry = *mp_environment_slot; *entry; ++entry)
        if (!func_00120B70(*entry, name, length) && *(cursor = *entry + length) == '=') {
            *offset = entry - *mp_environment_slot;
            environment_unlock(context);
            return (char *)(++cursor);
        }
    environment_unlock(context);
    return 0;
}
/* localdecomp:end environment_find */
LINKER_REMNANT("asm/mp_core/remnants", func_0011C200);
