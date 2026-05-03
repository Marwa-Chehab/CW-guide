/*
    This file is part of the ChipWhisperer Example Targets
    Copyright (C) 2012-2020 NewAE Technology Inc.

    This program is free software: you can redistribute it and/or modify
    it under the terms of the GNU General Public License as published by
    the Free Software Foundation, either version 3 of the License, or
    (at your option) any later version.

    This program is distributed in the hope that it will be useful,
    but WITHOUT ANY WARRANTY; without even the implied warranty of
    MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
    GNU General Public License for more details.

    You should have received a copy of the GNU General Public License
    along with this program.  If not, see <http://www.gnu.org/licenses/>.
*/

#include "hal.h"
#include <stdint.h>
#include <stdlib.h>

#include "simpleserial.h"

uint8_t test (uint8_t* in, uint8_t len)
{

  	volatile uint32_t reg[31] = {0};

	asm(
	"li x5, 0x300\n"
    	"li x6, 0x500\n"
    	"li x7, 0x2\n"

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
    	);

    	trigger_high();

    	asm(
    	"ADDI x0, x0, 0 \n" // to test skip & repeat 16
    	"ADDI x0, x0, 0 \n"
    	"ADDI x0, x0, 0\n"
    	"ADDI x0, x0, 0\n"
    	"ADDI x0, x0, 0\n"
    	"ADDI x0, x0, 0\n"
    	"ADDI x0, x0, 0\n"
    	"ADDI x0, x0, 0\n"
    	"ADDI x0, x0, 0\n"
      	"ADDI x0, x0, 0\n"


    	);

    asm(
      ".option push\n"
      ".option norvc\n"
      "addi x19, x19, 0x10\n" //
      "addi x23, x23, 0x100\n"  // 
      "sub x22, x5,x18   \n"   // 
      "addi x20,x20,0x40 \n" // 
      "add x21, x6, x5 \n"  // 
      "addi x24, x24, 0x200\n"
      "addi x25, x25, 0x30\n" // 
      "addi x27, x27, 0x60 \n"  // 
      "xor x26, x7, x18 \n"   //
      "xor x28, x6, x5 \n"   // 
      "addi x29, x29, 0x20\n"  // 
      "sub x30, x6,x7   \n"   // 
      "xor x31, x7, x5\n"
 
      ".option pop\n"
 	  );

 	asm(
    	"ADDI x0, x0, 0\n"
    	"ADDI x0, x0, 0\n"
    	"ADDI x0, x0, 0\n"
    	"ADDI x0, x0, 0\n"
    	"ADDI x0, x0, 0\n"
    	"ADDI x0, x0, 0\n"
    	"ADDI x0, x0, 0\n"
    	"ADDI x0, x0, 0\n"
    	"ADDI x0, x0, 0\n"
    	"ADDI x0, x0, 0\n"
    	);

 	trigger_low();


    	asm(
	"sw x1, %0\n"
	 : "=m" (reg[0])
	);
	asm(
	"sw x2, %0\n"
	 : "=m" (reg[1])
	);
	asm(
	"sw x3, %0\n"
	 : "=m" (reg[2])
	);
	asm(
	"sw x4, %0\n"
	 : "=m" (reg[3])
	);
	asm(
	"sw x5, %0\n"
	 : "=m" (reg[4])
	);
	asm(
	"sw x6, %0\n"
	 : "=m" (reg[5])
	);
	asm(
	"sw x7, %0\n"
	 : "=m" (reg[6])
	);
	asm(
	"sw x8, %0\n"
	 : "=m" (reg[7])
	);
	asm(
	"sw x9, %0\n"
	 : "=m" (reg[8])
	);
	asm(
	"sw x10, %0\n"
	 : "=m" (reg[9])
	);
	asm(
	"sw x11, %0\n"
	 : "=m" (reg[10])
	);
	asm(
	"sw x12, %0\n"
	 : "=m" (reg[11])
	);
	asm(
	"sw x13, %0\n"
	 : "=m" (reg[12])
	);
	asm(
	"sw x14, %0\n"
	 : "=m" (reg[13])
	);
	asm(
	"sw x15, %0\n"
	 : "=m" (reg[14])
	);
	asm(
	"sw x16, %0\n"
	 : "=m" (reg[15])
	);
	asm(
	"sw x17, %0\n"
	 : "=m" (reg[16])
	);
	asm(
	"sw x18, %0\n"
	 : "=m" (reg[17])
	);
	asm(
	"sw x19, %0\n"
	 : "=m" (reg[18])
	);
	asm(
	"sw x20, %0\n"
	 : "=m" (reg[19])
	);
	asm(
	"sw x21, %0\n"
	 : "=m" (reg[20])
	);
	asm(
	"sw x22, %0\n"
	 : "=m" (reg[21])
	);
	asm(
	"sw x23, %0\n"
	 : "=m" (reg[22])
	);
	asm(
	"sw x24, %0\n"
	 : "=m" (reg[23])
	);
	asm(
	"sw x25, %0\n"
	 : "=m" (reg[24])
	);
	asm(
	"sw x26, %0\n"
	 : "=m" (reg[25])
	);
	asm(
	"sw x27, %0\n"
	 : "=m" (reg[26])
	);
	asm(
	"sw x28, %0\n"
	 : "=m" (reg[27])
	);
	asm(
	"sw x29, %0\n"
	 : "=m" (reg[28])
	);
	asm(
	"sw x30, %0\n"
	 : "=m" (reg[29])
	);
	asm(
	"sw x31, %0\n"
	 : "=m" (reg[30])
	);


  simpleserial_put('r', 124, (uint8_t*)reg);

    return 0x00;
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
    simpleserial_addcmd('b', 0, blocage);
    simpleserial_addcmd('t', 0, test);
    while(1)
      simpleserial_get();
}



