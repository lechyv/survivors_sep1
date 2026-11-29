/*
 * File:    mainmenu.c
 * Author:  Wee Jie
 */
#include <stddef.h>         // NULL
#include "cprocessing.h"
#include "mainmenu.h"
#include "game.h"
#include "utils.h" 
#include "diff.h"
#include "credits.h"
#include "confirm.h"
#include "controls.h"

int menuDifficulty = difficulty_normal;
CP_Font menuFont;
CP_Sound menuMusic = NULL;

void menu_draw_button(float x, float y, float w, float h, const char* label,
	CP_Color color, CP_Color hoverColor)
{
	if (IsAreaHovered(x, y, w, h) == 1)
	{
		CP_Settings_Fill(hoverColor);
	}
	else
	{
		CP_Settings_Fill(color);
	}

	CP_Settings_Stroke(CP_Color_Create(255, 255, 255, 255));
	CP_Settings_StrokeWeight(3.0f);
	CP_Settings_RectMode(CP_POSITION_CENTER);
	CP_Graphics_DrawRect(x, y, w, h);

	CP_Settings_NoStroke();
	CP_Settings_Fill(CP_Color_Create(255, 255, 255, 255));
	CP_Settings_TextSize(h * 0.55f);
	CP_Settings_TextAlignment(CP_TEXT_ALIGN_H_CENTER, CP_TEXT_ALIGN_V_MIDDLE);
	CP_Font_DrawText(label, x, y);
}

void Main_Menu_Init(void)
{
	CP_System_SetWindowTitle("Survivor");
	menuFont = CP_Font_Load("Assets/press-start.ttf");
	CP_Font_Set(menuFont);

	Confirm_Close();   // never open the menu with a leftover confirm window

	menuMusic = CP_Sound_LoadMusic("Assets/Audio/menu_music.wav");

	if (menuMusic != NULL)
	{
		CP_Sound_PlayAdvanced(menuMusic, 0.30f, 1.0f, 1, CP_SOUND_GROUP_MUSIC);
	}
}

void Main_Menu_Update(void)
{
	float centerX = (float)CP_System_GetWindowWidth() / 2.0f;
	float height = (float)CP_System_GetWindowHeight();

	float startY = height * 0.42f;
	float controlsY = height * 0.53f;
	float creditsY = height * 0.64f;
	float exitY = height * 0.75f;

	float mouseX = CP_Input_GetMouseX();
	float mouseY = CP_Input_GetMouseY();

	/* ----- buttons (ignored while the confirm window is open) ----- */
	if (Confirm_IsOpen() == 0)
	{
		if (CP_Input_KeyTriggered(KEY_ENTER) || IsAreaClicked(centerX, startY, 300.0f, 60.0f, mouseX, mouseY) == 1)
		{
			CP_Engine_SetNextGameState(Diff_Select_Init, Diff_Select_Update, Diff_Select_Exit);
			return;
		}
		if (IsAreaClicked(centerX, controlsY, 300.0f, 60.0f, mouseX, mouseY) == 1)
		{
			controlsFromMenu = 1;   // controls screen goes back to the menu instead of starting the game
			CP_Engine_SetNextGameState(Controls_Init, Controls_Update, Controls_Exit);
			return;
		}
		if (IsAreaClicked(centerX, creditsY, 300.0f, 60.0f, mouseX, mouseY) == 1)
		{
			CP_Engine_SetNextGameState(Credits_Init, Credits_Update, Credits_Exit);
			return;
		}
		if (CP_Input_KeyTriggered(KEY_ESCAPE) || IsAreaClicked(centerX, exitY, 300.0f, 60.0f, mouseX, mouseY) == 1)
		{
			Confirm_Ask("EXIT THE GAME?", "THE GAME WILL CLOSE.", CONFIRM_EXIT);   // exit only after YES
		}
	}

	CP_Graphics_ClearBackground(CP_Color_Create(92, 170, 250, 255));   // sky blue

	CP_Settings_NoStroke();
	CP_Settings_Fill(CP_Color_Create(255, 255, 255, 255));
	CP_Settings_TextSize(100.0f);
	CP_Settings_TextAlignment(CP_TEXT_ALIGN_H_CENTER, CP_TEXT_ALIGN_V_MIDDLE);
	CP_Font_DrawText("SURVIVOR", centerX, height * 0.22f);

	// green START, gold CONTROLS, purple CREDITS, red EXIT
	menu_draw_button(centerX, startY, 300.0f, 60.0f, "START",
		CP_Color_Create(40, 160, 80, 255), CP_Color_Create(70, 200, 110, 255));
	menu_draw_button(centerX, controlsY, 300.0f, 60.0f, "CONTROLS",
		CP_Color_Create(200, 140, 20, 255), CP_Color_Create(235, 175, 50, 255));
	menu_draw_button(centerX, creditsY, 300.0f, 60.0f, "CREDITS",
		CP_Color_Create(110, 70, 200, 255), CP_Color_Create(150, 110, 230, 255));
	menu_draw_button(centerX, exitY, 300.0f, 60.0f, "EXIT",
		CP_Color_Create(190, 50, 50, 255), CP_Color_Create(230, 80, 80, 255));

	// Instructions for controls
	CP_Settings_Fill(CP_Color_Create(40, 20, 80, 255));
	CP_Settings_TextSize(24.0f);
	CP_Font_DrawText("WASD: Move    SPACE: Dash     Esc/P: Pause", centerX, height * 0.90f);

	Confirm_Draw();   // last, so the window covers the menu
}

void Main_Menu_Exit(void)
{
	if (menuMusic != NULL)
	{
		CP_Sound_StopGroup(CP_SOUND_GROUP_MUSIC);
		CP_Sound_Free(menuMusic);
		menuMusic = NULL;
	}
}
