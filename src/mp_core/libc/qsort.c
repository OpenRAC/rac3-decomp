#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_0011E788 */
typedef s32 cmp_t_11E788(const void *, const void *);

/* swapfunc_11E788: Exchange bytes between left and right. Use words when swapMode allows it. */
static __inline__ void swapfunc_11E788(char *left, char *right, s32 bytes, s32 swapMode)
{
    if (swapMode <= 1) {
        long remaining = bytes / sizeof(long);
        long *first = (long *)left;
        long *second = (long *)right;
        do {
            long saved = *first;
            *first++ = *second;
            *second++ = saved;
        } while (--remaining > 0);
    } else {
        long remaining = bytes / sizeof(char);
        char *first = (char *)left;
        char *second = (char *)right;
        do {
            char saved = *first;
            *first++ = *second;
            *second++ = saved;
        } while (--remaining > 0);
    }
}

/* med3_11E788: Return the median of the three element pointers according to compare. */
static __inline__ char *med3_11E788(char *first, char *middle, char *last, cmp_t_11E788 *compare)
{
    return compare(first, middle) < 0 ?
           (compare(middle, last) < 0 ? middle : (compare(first, last) < 0 ? last : first))
          : (compare(middle, last) > 0 ? middle : (compare(first, last) < 0 ? first : last));
}

/* qsort: Sort count elements of width bytes at base in place using compare. Partition around
 * a median and use insertion sort on small or already ordered ranges. */
void func_0011E788(void *base, u32 count, u32 width, cmp_t_11E788 *compare)
{
    char *equalLeft, *scanLeft, *scanRight, *equalRight, *left, *middle, *right;
    s32 stride, span, swapMode, swapped;

loop:
    swapMode = ((char *)base - (char *)0) % sizeof(long) || width % sizeof(long) ? 2 : width == sizeof(long) ? 0 : 1;
    swapped = 0;
    if (count < 7) {
        for (middle = (char *)base + width; middle < (char *)base + count * width; middle += width)
            for (left = middle; left > (char *)base && compare(left - width, left) > 0; left -= width)
                if (swapMode == 0) {
                    long saved = *(long *)(left);
                    *(long *)(left) = *(long *)(left - width);
                    *(long *)(left - width) = saved;
                } else
                    swapfunc_11E788(left, left - width, width, swapMode);
        return;
    }
    middle = (char *)base + (count / 2) * width;
    if (count > 7) {
        left = base;
        right = (char *)base + (count - 1) * width;
        /* For large ranges, take the median of three sampled medians. */
        if (count > 40) {
            stride = (count / 8) * width;
            left = med3_11E788(left, left + stride, left + 2 * stride, compare);
            middle = med3_11E788(middle - stride, middle, middle + stride, compare);
            right = med3_11E788(right - 2 * stride, right - stride, right, compare);
        }
        middle = med3_11E788(left, middle, right, compare);
    }
    if (swapMode == 0) {
        long saved = *(long *)(base);
        *(long *)(base) = *(long *)(middle);
        *(long *)(middle) = saved;
    } else
        swapfunc_11E788(base, middle, width, swapMode);
    equalLeft = scanLeft = (char *)base + width;

    scanRight = equalRight = (char *)base + (count - 1) * width;
    for (;;) {
        while (scanLeft <= scanRight && (span = compare(scanLeft, base)) <= 0) {
            if (span == 0) {
                swapped = 1;
                if (swapMode == 0) {
                    long saved = *(long *)(equalLeft);
                    *(long *)(equalLeft) = *(long *)(scanLeft);
                    *(long *)(scanLeft) = saved;
                } else
                    swapfunc_11E788(equalLeft, scanLeft, width, swapMode);
                equalLeft += width;
            }
            scanLeft += width;
        }
        while (scanLeft <= scanRight && (span = compare(scanRight, base)) >= 0) {
            if (span == 0) {
                swapped = 1;
                if (swapMode == 0) {
                    long saved = *(long *)(scanRight);
                    *(long *)(scanRight) = *(long *)(equalRight);
                    *(long *)(equalRight) = saved;
                } else
                    swapfunc_11E788(scanRight, equalRight, width, swapMode);
                equalRight -= width;
            }
            scanRight -= width;
        }
        if (scanLeft > scanRight)
            break;
        if (swapMode == 0) {
            long saved = *(long *)(scanLeft);
            *(long *)(scanLeft) = *(long *)(scanRight);
            *(long *)(scanRight) = saved;
        } else
            swapfunc_11E788(scanLeft, scanRight, width, swapMode);
        swapped = 1;
        scanLeft += width;
        scanRight -= width;
    }
    if (swapped == 0) {
        for (middle = (char *)base + width; middle < (char *)base + count * width; middle += width)
            for (left = middle; left > (char *)base && compare(left - width, left) > 0; left -= width)
                if (swapMode == 0) {
                    long saved = *(long *)(left);
                    *(long *)(left) = *(long *)(left - width);
                    *(long *)(left - width) = saved;
                } else
                    swapfunc_11E788(left, left - width, width, swapMode);
        return;
    }

    right = (char *)base + count * width;
    span = (equalLeft - (char *)base) < (scanLeft - equalLeft) ? equalLeft - (char *)base : scanLeft - equalLeft;
    if (span > 0)
        swapfunc_11E788(base, scanLeft - span, span, swapMode);
    span = (equalRight - scanRight) < (right - equalRight - width) ? equalRight - scanRight : right - equalRight - width;
    if (span > 0)
        swapfunc_11E788(scanLeft, right - span, span, swapMode);
    if ((span = scanLeft - equalLeft) > width)
        func_0011E788(base, span / width, width, compare);
    /* Iterate on the right partition to avoid a second recursive call. */
    if ((span = equalRight - scanRight) > width) {
        base = right - span;
        count = span / width;
        goto loop;
    }
}
/* localdecomp:end func_0011E788 */
TEXT_FILL(1);
