#ifndef STRUCTS_MP_VOICE_VU0_H
#define STRUCTS_MP_VOICE_VU0_H

/* The EE loads the VU0 microprogram counter in VI27, synchronizes the two
 * pipelines and launches the microprogram. PAL 0018BD64 through 0018BD7C.
 * No clobber list: an asm that is only ASM_OPERANDS makes cse flush its whole
 * table (gcc 2.95 cse_insn), so values such as n * 4 are computed again after
 * each launch, as PAL 001842A0 does. */
static __inline__ void runVoiceMicroprogram(s32 entry)
{
    __asm__(
        ".set push\n\t"
        ".set noreorder\n\t"
        "ctc2.ni %0, $vi27\n\t"
        "sync.p\n\t"
        "sync\n\t"
        "sync.p\n\t"
        "vnop\n\t"
        "vcallmsr $vi27\n\t"
        "vnop\n\t"
        ".set pop\n"
        : : "r"(entry));
}
#endif
