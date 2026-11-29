/*
 * File:    main.c
 * Author:  Wee Jie
 */
#define _CRTDBG_MAP_ALLOC
#include <stdlib.h>
#include <crtdbg.h>
#include "cprocessing.h"
#include "splash.h"

 // main() the starting point for the program
 // CP_Engine_SetNextGameState() tells CProcessing which functions to use for init, update and exit
 // The game now starts on the splash screen (DigiPen logo, then team logo), which then opens the main menu
 // CP_Engine_Run() is the core function that starts the simulation
int main(void)
{
	_CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);
	CP_Engine_SetNextGameState(Splash_Init, Splash_Update, Splash_Exit);
	CP_System_SetWindowSize(1600, 900);
	CP_Engine_Run(0);
	return 0;
}
