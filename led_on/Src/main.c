#include<stdint.h>

int main(void)
{
	uint32_t *pClkCtrlReg =   (uint32_t*)0x40023830;
	uint32_t *pPortAModeReg = (uint32_t*)0x40020000;
	uint32_t *pPortAOutReg =  (uint32_t*)0x40020014;

	//1. enable the clock for GPOIA peripheral in the AHB1ENR (SET the 3rd bit position)
	*pClkCtrlReg |= ( 1 );

	//2. configure the mode of the IO pin as output
	//a. clear the 24th and 25th bit positions (CLEAR)
	*pPortAModeReg &= ~( 3 << 10);
	//b. make 24th bit position as 1 (SET)
	*pPortAModeReg |= ( 1 << 10);

	//3.SET 5th bit of the output data register to make I/O pin-5 as HIGH
	*pPortAOutReg |= ( 0 );

    while(1);
}
