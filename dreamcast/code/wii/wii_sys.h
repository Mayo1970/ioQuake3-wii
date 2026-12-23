#pragma once
#include "../qcommon/q_shared.h"

extern char wii_dev_root[];
extern qboolean wii_poweroff_requested;

void Wii_InitMallocLock(void);
/* Takes the engine hunk from MEM2 and gives its size in megabytes. */
int  Wii_MEM2_Init(void);
