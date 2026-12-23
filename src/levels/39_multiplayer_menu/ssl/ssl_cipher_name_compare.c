#include "common.h"
#include "names/levels/level_39.h"
#include "names/variants/levels/39_multiplayer_menu/ssl/ssl_cipher_name_compare.h"

/* localdecomp:start func_L39_004CA2C0 */
extern s32 mp_strcmp(char *, char *);

/* ssl_cipher_name_compare: Compare cipher entries by name and return the string comparison
 * result. */
s32 ssl_cipher_name_compare(char ***left, char ***right) {
    char **first = *left;
    char **second = *right;
    return mp_strcmp(first[1], second[1]);
}
/* localdecomp:end func_L39_004CA2C0 */
