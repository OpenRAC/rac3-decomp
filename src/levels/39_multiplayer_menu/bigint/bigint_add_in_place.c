#include "common.h"
#include "names/levels/level_39.h"

/* declared by functions of L39_005128F8.c, which this file was cut from */
extern void mem_set_checked(void *, s32, s32);

/* localdecomp:start func_L39_005148F8 */
typedef struct { s32 cap; s32 n; unsigned long *d; } BigNum;
extern s32 bigint_grow_keep(s32, void *);
extern void mem_set_checked(void *, s32, s32);
/* Adds a big number into another in place, total = total + addend, extending total with zero
   words first when it is shorter, and growing it by one word when the final carry is set.
   Parameters: addend the number added, total the number added into. Returns 0 or the grow error. */
s32 bigint_add_in_place(BigNum *addend, BigNum *total) {
    unsigned long *dest;
    unsigned long *source;
    unsigned long sum;
    unsigned long with_carry;
    unsigned long word;
    unsigned long carry;
    s32 i;
    s32 err;

    if (total->n < addend->n) {
        i = addend->n;
        if (total->cap < i) {
            err = bigint_grow_keep(i + 1, total);
            if (err != 0) {
                return err;
            }
        }
        mem_set_checked(total->d + total->n, 0, (i - total->n) * 8);
        total->n = i;
    }
    dest = total->d;
    source = addend->d;
    carry = 0;
    for (i = 0; i < addend->n; i++) {
        sum = *dest + *source;
        with_carry = sum + carry;
        carry = 0;
        *dest++ = with_carry;
        if (sum < *source++ || with_carry < sum) {
            carry = 1;
        }
    }
    if (carry == 0) {
        return 0;
    }
    for (; i < total->n; i++) {
        word = *dest + carry;
        carry = word == 0;
        *dest = word;
        if (carry == 0) {
            break;
        }
        dest++;
    }
    if (carry == 0) {
        return 0;
    }
    i = total->n + 1;
    if (total->cap < i) {
        err = bigint_grow_keep(i, total);
        if (err != 0) {
            return err;
        }
    }
    total->d[i - 1] = 1;
    total->n = i;
    return 0;
}
/* localdecomp:end func_L39_005148F8 */

/* localdecomp:start func_L39_00514AA0 */
typedef struct { s32 cap; s32 n; unsigned long *d; } S_00514AA0;

/* Subtracts a big number from another in place, num = num - subtrahend, with borrow propagation,
   then trims the zero top words of num. Returns 0, or 0x109 when subtrahend is longer or a
   borrow is left over. Parameters: subtrahend the number taken away, num the number reduced. */
s32 bigint_sub_in_place(S_00514AA0 *subtrahend, S_00514AA0 *num) {
    s32 num_words = num->n;
    unsigned long *num_data = num->d;
    unsigned long *sub_data = subtrahend->d;
    s32 sub_words = subtrahend->n;
    s32 borrow = 0;
    s32 i;
    s32 j;

    if (num_words < sub_words) {
        return 0x109;
    }
    for (i = 0; i < sub_words; i++) {
        unsigned long word = num_data[i];
        unsigned long lowered;
        num_data[i] = word - sub_data[i];
        borrow = word < num_data[i];
        if (borrow) {
            for (j = i + 1; j < num_words; j++) {
                word = num_data[j];
                lowered = word - 1;
                num_data[j] = lowered;
                borrow = word < lowered;
                if (!borrow) {
                    break;
                }
            }
        }
    }
    if (borrow) {
        return 0x109;
    }
    while (num->d[num->n - 1] == 0 && num->n >= 2) {
        num->n--;
    }
    return 0;
}
/* localdecomp:end func_L39_00514AA0 */
