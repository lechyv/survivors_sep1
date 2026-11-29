/*
 * File:    win.c
 * Author:  Brandon
 */
#include <stdio.h>	//Needed for snprintf
#include "cprocessing.h"
#include "win.h"
#include "game.h"
#include "mainmenu.h"
#include "utils.h"
#include "buff.h"
#include "confirm.h"	//"Are you sure?" window before restart / main menu - Wee Jie

static int did_player_win = 0;	//1 once the boss is defeated and the victory screen is showing, otherwise 0

//Resets the victory state when a new game starts
void win_init(void)
{
	did_player_win = 0;
}

//Turns on the victory screen
void win_start(void)
{
	did_player_win = 1;
}

//Returns 1 if the victory screen is showing
int win_active(void)
{
	return did_player_win;
}

//Draws the victory screen, restart and main menu buttons
void win_draw(int coins, float timeSurvived)
{
	if (did_player_win == 0)	//If statement to check if player has won
	{
		return;
	}

	float width = (float)CP_System_GetWindowWidth();	//Window width in pixels
	float height = (float)CP_System_GetWindowHeight();	//Window height in pixels
	float centerX = width / 2.0f;	//Horizontal centre, shared by all text and buttons

	float restartY = height * 0.60f;	//Y-coordinate of the restart button
	float menuY = height * 0.72f;		//Y-coordinate of the main menu button
	float mouseX = CP_Input_GetMouseX();
	float mouseY = CP_Input_GetMouseY();

	//Input is ignored while the confirm window is open - Wee Jie
	if (Confirm_IsOpen() == 0)
	{
		//R key or clicking RESTART: ask, then start a new game
		if (CP_Input_KeyTriggered(KEY_R) || IsAreaClicked(centerX, restartY, 300.0f, 60.0f, mouseX, mouseY) == 1)
		{
			Confirm_Ask("RESTART THE GAME?", "A NEW RUN WILL START FROM SWARM 1.", CONFIRM_RESTART);
		}
		//Q key or clicking MAIN MENU: ask, then go back to the main menu
		else if (CP_Input_KeyTriggered(KEY_Q) || IsAreaClicked(centerX, menuY, 300.0f, 60.0f, mouseX, mouseY) == 1)
		{
			Confirm_Ask("RETURN TO MAIN MENU?", "YOUR RESULTS WILL BE LOST.", CONFIRM_MAIN_MENU);
		}
	}

	CP_Settings_NoStroke();
	CP_Settings_RectMode(CP_POSITION_CORNER);
	CP_Settings_Fill(CP_Color_Create(0, 0, 0, 180));
	CP_Graphics_DrawRect(0.0f, 0.0f, width, height);

	CP_Settings_TextAlignment(CP_TEXT_ALIGN_H_CENTER, CP_TEXT_ALIGN_V_MIDDLE);
	CP_Settings_Fill(CP_Color_Create(255, 215, 0, 255));
	CP_Settings_TextSize(60.0f);
	CP_Font_DrawText("VICTORY!", centerX, height * 0.25f);

	char text[64];
	int minutes = (int)timeSurvived / 60;
	int seconds = (int)timeSurvived % 60;

	CP_Settings_TextSize(18.0f);

	//Stats sit above the buttons so nothing is covered
	snprintf(text, sizeof(text), "ENEMIES KILLED: %d", Buff_GetKills());
	CP_Font_DrawText(text, centerX, height * 0.37f);

	snprintf(text, sizeof(text), "COINS COLLECTED: %d", coins);
	CP_Font_DrawText(text, centerX, height * 0.43f);

	snprintf(text, sizeof(text), "TIME SURVIVED: %d:%02d", minutes, seconds);
	CP_Font_DrawText(text, centerX, height * 0.49f);

	menu_draw_button(centerX, restartY, 300.0f, 60.0f, "RESTART", CP_Color_Create(40, 160, 80, 255), CP_Color_Create(70, 200, 110, 255));
	menu_draw_button(centerX, menuY, 300.0f, 60.0f, "MAIN MENU", CP_Color_Create(110, 70, 200, 255), CP_Color_Create(150, 110, 230, 255));
}
