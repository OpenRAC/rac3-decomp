/* The first split in the PAL multiplayer program. The two raw ranges
   exclude the entire receive table, including its instruction padding. */
INPUT(config/mp_core/symbol_addrs_resolved.txt)

SECTIONS
{
    .before 0x0 : AT(0x0)
    {
        build/mp_core/asm/mp_core/before.s.o(.data);
    }

    .text 0x198A38 : AT(0x9A9B8)
    {
        build/mp_core/src/core.c.o(.text);
    }

    .after 0x2000000 : AT(0x9AFD0)
    {
        build/mp_core/asm/mp_core/after.s.o(.data);
    }

    /DISCARD/ :
    {
        *(*);
    }
}
