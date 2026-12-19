/* Rebuild both EE code sections at their in-game addresses. Loader
   metadata, data, VU microcode and ELF tables come from the local disc. */
INPUT(config/mp_core/symbol_addrs_resolved.txt)
_gp = 0x247FC0;

SECTIONS
{
    .before 0x0 : AT(0x0)
    {
        build/mp_core/asm/mp_core/before.s.o(.data);
    }

    .core_text 0x118E80 : AT(0x1AE00)
    {
        build/mp_core/src/core.c.o(.text);
    }

    .between 0x19D550 : AT(0x9F4D0)
    {
        build/mp_core/asm/mp_core/between.s.o(.data);
    }

    /* Place compiler-generated pools and switch tables inside core.rdata.
       tools/core_rodata.py resolves each one against the local ELF. */
    .core_rdata 0x1B3300 : AT(0xB5280)
    {
        build/mp_core/asm/mp_core/data/core_rdata.data.s.o(.data);
    }

    .gap_core_bss 0x1C2AD0 : AT(0xC4A50)
    {
        build/mp_core/asm/mp_core/gap_core_bss.s.o(.data);
    }

    /* .data and the three lvl vtables after it, up to .text. .text's switch
       tables and other read-only data sit inside .data; tools/core_rodata.py
       cuts this section around each C file's read-only data. */
    .data 0x278480 : AT(0x17A400)
    {
        build/mp_core/asm/mp_core/data/data.data.s.o(.data);
    }

    .text 0x27B100 : AT(0x17D080)
    {
        build/mp_core/src/text.c.o(.text);
    }

    .after 0x2000000 : AT(0x1A29B8)
    {
        build/mp_core/asm/mp_core/after.s.o(.data);
    }

    /DISCARD/ :
    {
        *(*);
    }
}
