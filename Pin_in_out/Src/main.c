#include<stdint.h>

int main(void)
{
	uint32_t *pClkCtrlReg =   (uint32_t*)0x40023830;
	uint32_t *pPortAModeReg = (uint32_t*)0x40020000;
	uint32_t *pPortAreadpin = (uint32_t*)0x40020010;
	uint32_t *pPortAOutReg =  (uint32_t*)0x40020014;

	//1. enable the clock for GPOIA peripheral in the AHB1ENR
	*pClkCtrlReg |= ( 1 );

	*pPortAModeReg &= ~( 3 << 0);


	*pPortAModeReg &= ~( 3 << 10);

	*pPortAModeReg |= ( 1 << 10);


    while(1){
    	uint8_t pinstatus = (*pPortAreadpin & 1);
    	if(pinstatus){
    		*pPortAOutReg |=(1<<5);
    	}
    	else{
    		*pPortAOutReg &= ~(1<<5);

    	}
    }
}
