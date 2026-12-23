#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_003AC0F0 */
extern void func_00121760();
extern void *func_003AA070();
extern char D_001D8230[];
extern char D_001D8270[];
extern char D_001D82A0[];
extern s32 D_001D5C84;
/* Parses a loaded 3D widget archive: turns each entry's offset into a pointer, prepares that
   model and counts it in D_001D5C84, logging before and after. */
void func_003AC0F0(s32 *archive)
{
  s32 *entry;
  s32 count;
  s32 *entries;
  entries = archive + 7;
  func_00121760(D_001D8230);
  entry = entries;
  count = archive[6];
  func_00121760(D_001D8270, entry, count);
  if (count > 0)
  {
    do
    {
      entry[1] += (s32) archive;
      func_003AA070(entry[1]);
      entry += 2;
      D_001D5C84 = D_001D5C84 + 1;
      count--;
    }
    while (count != 0);
  }
  func_00121760(D_001D82A0);
}
/* localdecomp:end func_003AC0F0 */
