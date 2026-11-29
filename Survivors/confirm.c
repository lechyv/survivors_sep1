/*
 * File:    confirm.c
 * Author:  Wee Jie
 * Brief:   "Are you sure?" window with YES / NO, shown before any destructive action
 *          (restarting, going back to the main menu, exiting the game).
 */
#include <stddef.h>         // NULL
#include "cprocessing.h"
#include "confirm.h"
#include "game.h"           // Game_Init/Update/Exit (restart)
#include "mainmenu.h"       // Main_Menu_Init/Update/Exit, menu_draw_button
#include "utils.h"          // IsAreaClicked

#define CONFIRM_PANEL_WIDTH   700.0f
#define CONFIRM_PANEL_HEIGHT  300.0f
#define CONFIRM_BUTTON_WIDTH  220.0f
#define CONFIRM_BUTTON_HEIGHT 60.0f

static int confirmOpen = 0;          // 1 while the window is showing
static int confirmJustOpened = 0;    // 1 on the frame it opened, so that click/key isn't counted again
static int confirmAction = CONFIRM_EXIT;
static const char* confirmQuestion = "";
static const char* confirmDetail = "";

void Confirm_Ask(const char* question, const char* detail, int action)
{
	confirmQuestion = (question != NULL) ? question : "";
	confirmDetail = (detail != NULL) ? detail : "";
	confirmAction = action;
	confirmOpen = 1;
	confirmJustOpened = 1;
}

int Confirm_IsOpen(void)
{
	return confirmOpen;
}

void Confirm_Close(void)
{
	confirmOpen = 0;
	confirmJustOpened = 0;
}

// The player said YES: close the window, then do what was asked
static void Confirm_DoAction(void)
{
	int action = confirmAction;
	Confirm_Close();

	if (action == CONFIRM_RESTART)
	{
		// already in the game state, so Forced is needed to run Game_Init again
		CP_Engine_SetNextGameStateForced(Game_Init, Game_Update, Game_Exit);
	}
	else if (action == CONFIRM_MAIN_MENU)
	{
		CP_Engine_SetNextGameState(Main_Menu_Init, Main_Menu_Update, Main_Menu_Exit);
	}
	else
	{
		CP_Engine_Terminate();
	}
}

void Confirm_Draw(void)
{
	if (confirmOpen == 0)
	{
		return;
	}

	float width = (float)CP_System_GetWindowWidth();
	float height = (float)CP_System_GetWindowHeight();
	float centerX = width / 2.0f;
	float centerY = height / 2.0f;

	float yesX = centerX - 150.0f;
	float noX = centerX + 150.0f;
	float buttonY = centerY + 70.0f;

	// ----- input (skipped on the frame the window opened) -----
	if (confirmJustOpened == 0)
	{
		float mouseX = CP_Input_GetMouseX();
		float mouseY = CP_Input_GetMouseY();

		if (IsAreaClicked(yesX, buttonY, CONFIRM_BUTTON_WIDTH, CONFIRM_BUTTON_HEIGHT, mouseX, mouseY) == 1)
		{
			Confirm_DoAction();
			return;
		}
		if (IsAreaClicked(noX, buttonY, CONFIRM_BUTTON_WIDTH, CONFIRM_BUTTON_HEIGHT, mouseX, mouseY) == 1 ||
			CP_Input_KeyTriggered(KEY_ESCAPE))
		{
			Confirm_Close();   // NO: just close, nothing else happens
			return;
		}
	}
	confirmJustOpened = 0;

	// ----- darken everything behind the window -----
	CP_Settings_NoStroke();
	CP_Settings_RectMode(CP_POSITION_CORNER);
	CP_Settings_Fill(CP_Color_Create(0, 0, 0, 160));
	CP_Graphics_DrawRect(0.0f, 0.0f, width, height);

	// ----- panel -----
	CP_Settings_RectMode(CP_POSITION_CENTER);
	CP_Settings_Fill(CP_Color_Create(40, 20, 80, 255));
	CP_Settings_Stroke(CP_Color_Create(255, 255, 255, 255));
	CP_Settings_StrokeWeight(3.0f);
	CP_Graphics_DrawRect(centerX, centerY, CONFIRM_PANEL_WIDTH, CONFIRM_PANEL_HEIGHT);

	// ----- question and detail -----
	CP_Settings_NoStroke();
	CP_Settings_TextAlignment(CP_TEXT_ALIGN_H_CENTER, CP_TEXT_ALIGN_V_MIDDLE);

	CP_Settings_Fill(CP_Color_Create(255, 255, 255, 255));
	CP_Settings_TextSize(26.0f);
	CP_Font_DrawText(confirmQuestion, centerX, centerY - 70.0f);

	CP_Settings_Fill(CP_Color_Create(200, 200, 200, 255));
	CP_Settings_TextSize(16.0f);
	CP_Font_DrawText(confirmDetail, centerX, centerY - 20.0f);

	// ----- YES (red: the destructive choice) and NO (green: the safe choice) -----
	menu_draw_button(yesX, buttonY, CONFIRM_BUTTON_WIDTH, CONFIRM_BUTTON_HEIGHT, "YES",
		CP_Color_Create(190, 50, 50, 255), CP_Color_Create(230, 80, 80, 255));
	menu_draw_button(noX, buttonY, CONFIRM_BUTTON_WIDTH, CONFIRM_BUTTON_HEIGHT, "NO",
		CP_Color_Create(40, 160, 80, 255), CP_Color_Create(70, 200, 110, 255));

	// ----- hint -----
	CP_Settings_Fill(CP_Color_Create(200, 200, 200, 255));
	CP_Settings_TextSize(12.0f);
	CP_Font_DrawText("ESC: NO", centerX, centerY + 125.0f);
}
