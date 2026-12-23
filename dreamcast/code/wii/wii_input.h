#pragma once
#include "../qcommon/q_shared.h"

void     Wii_Input_Init(void);
void     Wii_Input_USBHIDInit(void);
void     Wii_Input_Frame(void);
void     Wii_Input_SaveBinds(void);
void     Wii_Input_Shutdown(void);
qboolean Wii_Input_HomePressed(void);
qboolean Wii_Input_AimAssistBlocked(void);
qboolean Wii_Input_PointerAim(float *x, float *y);
