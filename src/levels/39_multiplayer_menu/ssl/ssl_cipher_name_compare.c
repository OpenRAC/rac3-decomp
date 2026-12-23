#include "common.h"

/* localdecomp:start func_L39_004CA2C0 */
extern s32 func_1205B0(char *, char *);

/* ssl_cipher_name_compare: Compare cipher entries by name and return the string comparison
 * result. */
s32 func_L39_004CA2C0(char ***left, char ***right) {
    char **first = *left;
    char **second = *right;
    return func_1205B0(first[1], second[1]);
}
/* localdecomp:end func_L39_004CA2C0 */
