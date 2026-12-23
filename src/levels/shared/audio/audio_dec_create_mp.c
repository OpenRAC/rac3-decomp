#include "common.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_006080C0 */
typedef u32 _DWORD;
int sound_open_movie(unsigned int arg0, int arg1, int arg2, unsigned int arg3, int arg4, unsigned int arg5);

/* from rac4-decomp's func_004EF6D0, renamed, constants adapted */
/* Initializes an audio decoder over buffer for the given stream mode and allocates its IOP
   playback buffer, whose size depends on the mode (24576 for 2, 1024 for 3, else 49152). Returns
   0 if the allocation fails, else 1. */
int audio_dec_create_mp(_DWORD *dec, int buffer, int buffer_size, int mode)
{
  int iop_address;
  dec[13] = buffer;
  dec[16] = buffer_size;
  *dec = 0;
  dec[1] = mode;
  dec[12] = 0;
  dec[14] = 0;
  dec[15] = 0;
  dec[17] = 0;
  dec[20] = 0;
  dec[22] = 0;
  dec[23] = 0;
  if (mode == 2)
  {
    dec[19] = 24576;
  }
  else
    if (mode == 3)
  {
    dec[19] = 1024;
  }
  else
  {
    dec[19] = 49152;
  }
  iop_address = sound_open_movie((int) dec[19], 4096, 1024, 0, 2, (int) dec[1]);
  dec[18] = iop_address;
  if (iop_address < 0)
    return 0;
  return 1;
}
/* localdecomp:end func_L39_006080C0 */

/* localdecomp:start func_L39_00608158 */
void sound_movie_command_3c();

/* Releases the audio decoder's IOP resources through sound command 0x3C. Returns 1. */
s32 audio_dec_delete_mp(void) {
    sound_movie_command_3c();
    return 1;
}
/* localdecomp:end func_L39_00608158 */
