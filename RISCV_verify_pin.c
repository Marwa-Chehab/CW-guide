/*
 * ChipWhisperer password check in RISC-V inline asm (verify "touch")
 * — keeps the same public API / SimpleSerial behavior as the CW example.
 */

#include "hal.h"
#include <stdint.h>
#include <stdlib.h>
#include "simpleserial.h"

static const char passwd_ref[6] = "touch";   // 5 bytes + NUL (we compare 5 only)

#if SS_VER == SS_VER_2_1
uint8_t password(uint8_t cmd, uint8_t scmd, uint8_t len, uint8_t* in)
#else
uint8_t password(uint8_t* in, uint8_t len)
#endif
{
    volatile uint8_t passok = 1;   // cleared to 0 on any mismatch

    // --- prologue / prep (optional register inits / timing pad like your style)
    asm volatile(
        "li x5,  0x300\n"
        "li x6,  0x500\n"
        "li x7,  0x600\n"
        "li x18, 0x1\n"
        "li x19, 0x2\n"
        "li x20, 0x4\n"
        "li x21, 0x8\n"
        "li x22, 0x10\n"
        "li x23, 0x20\n"
        "li x24, 0x40\n"
        "li x25, 0x80\n"
        "li x26, 0x100\n"
        "li x27, 0x200\n"
        "li x28, 0x400\n"
        "li x29, 0x800\n"
        "li x30, 0x1000\n"
        "li x31, 0x2000\n"
        :
        :
        : "memory"
    );

    trigger_high();                 // ===== start capture window =====

    // (Optional) fixed NOP pad for alignment/timing (same as your example)
    asm volatile(
        "addi x0, x0, 0\n""addi x0, x0, 0\n""addi x0, x0, 0\n""addi x0, x0, 0\n"
        "addi x0, x0, 0\n""addi x0, x0, 0\n""addi x0, x0, 0\n""addi x0, x0, 0\n"
        "addi x0, x0, 0\n""addi x0, x0, 0\n"
        :
        :
        : "memory"
    );

    // ----- core verify loop in RV asm: compare in[0..4] to "touch" -----
    asm volatile(
        ".option push\n"
        ".option norvc\n"              // force 32-bit encodings for repeatable timing

        "mv    t4, %0          \n"     // t4 = in          (candidate buffer)
        "mv    t3, %1          \n"     // t3 = passwd_ref  (reference string)
        "li    t2, 0           \n"     // t2 = cnt = 0
        "li    t1, 5           \n"     // t1 = limit = 5

        "1:                     \n"     // for (cnt = 0; cnt < 5; cnt++)
        "bge   t2, t1, 2f      \n"     //   if (cnt >= 5) break;

        "add   t5, t4, t2      \n"     //   t5 = in + cnt
        "lbu   t6, 0(t5)       \n"     //   t6 = in[cnt]        (zero-extend byte)

        "add   t7, t3, t2      \n"     //   t7 = passwd_ref + cnt
        "lbu   t0, 0(t7)       \n"     //   t0 = passwd_ref[cnt]

        "beq   t6, t0, 3f      \n"     //   if equal -> skip clear
        "sb    x0, 0(%2)       \n"     //   passok = 0  (store zero via &passok)
        "3:                     \n"
        "addi  t2, t2, 1       \n"     //   cnt++
        "j     1b              \n"     // loop
        "2:                     \n"     // done

        ".option pop\n"
        :
        : "r"(in), "r"(passwd_ref), "r"(&passok)
        : "t0","t1","t2","t3","t4","t5","t6","t7","memory"
    );

    // (Optional) second NOP pad (symmetry)
    asm volatile(
        "addi x0, x0, 0\n""addi x0, x0, 0\n""addi x0, x0, 0\n""addi x0, x0, 0\n"
        "addi x0, x0, 0\n""addi x0, x0, 0\n""addi x0, x0, 0\n""addi x0, x0, 0\n"
        "addi x0, x0, 0\n""addi x0, x0, 0\n"
        :
        :
        : "memory"
    );

    trigger_low();                  // ===== end capture window =====

    // Report single byte result, identical behavior to the CW C version
    simpleserial_put('r', 1, (uint8_t*)&passok);
    return 0x00;
}

// (Optional) keep other example commands if you want them available too)
#if SS_VER == SS_VER_2_1
uint8_t glitch_loop(uint8_t cmd, uint8_t scmd, uint8_t len, uint8_t* in)
#else
uint8_t glitch_loop(uint8_t* in, uint8_t len)
#endif
{
    volatile uint32_t cnt = 0;
    trigger_high();
    for (volatile uint16_t i=0;i<50;i++)
        for (volatile uint16_t j=0;j<50;j++)
            cnt++;
    trigger_low();
    simpleserial_put('r', 4, (uint8_t*)&cnt);
#if SS_VER == SS_VER_2_1
    return (cnt != 2500) ? 0x10 : 0x00;
#else
    return (cnt != 2500);
#endif
}

uint8_t blocage (uint8_t* in, uint8_t len)

{
	volatile uint8_t ok = 1;
	simpleserial_put('r', 1, (uint8_t*)&ok);

	return 0x00;

}

int main(void)
{
    platform_init();
    init_uart();
    trigger_setup();

    simpleserial_init();
#if SS_VER == SS_VER_2_1
    simpleserial_addcmd(0x01, 5, password);   // same as CW example
#else
    simpleserial_addcmd('p', 5, password);    // same as CW example
#endif
    simpleserial_addcmd('g', 0, glitch_loop); // optional
 simpleserial_addcmd('b', 0, blocage); // optional
    while(1) simpleserial_get();
}

