#ifndef STRUCTS_KERNEL_PRINT_OUTPUT_H
#define STRUCTS_KERNEL_PRINT_OUTPUT_H

#include "common.h"

/* Takes one character of formatted text. It gets the caller's own value, the room that is left
 * (which it lowers) and the character. */
typedef s32 PrintOutput(s32 context, s32 *remaining, s32 character);

#endif
