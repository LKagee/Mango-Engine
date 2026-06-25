#include <stdio.h>

#define GP0_r *(volatile unsigned int*)0x1F801810
#define GP1_r *(volatile unsigned int*)0x1F801814
#define FUNC(type) __attribute__((always_inline)) static inline type

typedef enum {
	GPU_STAT_CMD_READY = (1 << 26)

} GP1Status;

FUNC(void) GP1(unsigned int cmd) {
	GP1_r = cmd;
}

FUNC(void) GP0(unsigned int cmd) {
	GP0_r = cmd;
}

FUNC(void) GPU_Wait() {
	while(!(GPU_STAT_CMD_READY & GP1_r))
		__asm__ volatile("");
}

FUNC(void) GPU_ResetBuffer() {
	GP1((unsigned int)0x01000000);
}

FUNC(void) GPU_Reset() {
	GP1((unsigned int)0x00000000);
}

FUNC(void) GPU_EnableDisplay() {
	GP1((unsigned int)0x03000001);
}

FUNC(void) GPU_Init() {

	GPU_Wait();
	GPU_ResetBuffer();
	GPU_EnableDisplay();

	
}

