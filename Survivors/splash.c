/*
 * File:    splash.c
 * Author:  Wee Jie
 * Brief:   Startup splash: DigiPen logo + copyright, then the team logo.
 *          Each screen stays for at least 2 seconds before it can be skipped.
 */
#include <stddef.h>         // NULL
#include "cprocessing.h"
#include "splash.h"
#include "mainmenu.h"

#define SPLASH_FADE_TIME  0.5f    // seconds to fade in, and to fade out
#define SPLASH_HOLD_TIME  2.0f    // seconds fully visible (requirement: at least 2)
#define SPLASH_PHASE_TIME (SPLASH_FADE_TIME + SPLASH_HOLD_TIME + SPLASH_FADE_TIME)   // 3.0s per screen
#define SPLASH_SKIP_AFTER (SPLASH_FADE_TIME + SPLASH_HOLD_TIME)                     // can skip after 2.5s

static CP_Image digipenLogo = NULL;
static CP_Image teamLogo = NULL;
static CP_Font splashFont;
static float splashTimer;   // seconds since the current screen started
static int splashPhase;     // 0 = DigiPen logo, 1 = team logo

void Draw_Image_Fit(CP_Image image, float cx, float cy, float maxW, float maxH, int alpha)
{
	if (image == NULL)
	{
		return;
	}

	float w = (float)CP_Image_GetWidth(image);
	float h = (float)CP_Image_GetHeight(image);
	if (w <= 0.0f || h <= 0.0f)
	{
		return;
	}

	// shrink or grow by the same amount in both directions so the logo isn't stretched
	float scale = maxW / w;
	if (h * scale > maxH)
	{
		scale = maxH / h;
	}

	CP_Settings_ImageMode(CP_POSITION_CENTER);
	CP_Image_Draw(image, cx, cy, w * scale, h * scale, alpha);
}

// 0.0 -> 1.0 while fading in, 1.0 while holding, 1.0 -> 0.0 while fading out
static float Splash_Visibility(float t)
{
	float v = 1.0f;
	if (t < SPLASH_FADE_TIME)
	{
		v = t / SPLASH_FADE_TIME;
	}
	else if (t > SPLASH_FADE_TIME + SPLASH_HOLD_TIME)
	{
		v = (SPLASH_PHASE_TIME - t) / SPLASH_FADE_TIME;
	}

	if (v < 0.0f) v = 0.0f;
	if (v > 1.0f) v = 1.0f;
	return v;
}

void Splash_Init(void)
{
	CP_System_SetWindowTitle("Survivor");

	splashFont = CP_Font_Load("Assets/press-start.ttf");
	CP_Font_Set(splashFont);

	digipenLogo = CP_Image_Load(DIGIPEN_LOGO_FILE);
	teamLogo = CP_Image_Load(TEAM_LOGO_FILE);

	splashTimer = 0.0f;
	splashPhase = 0;
}

void Splash_Update(void)
{
	// the first frame can have a long dt while files load, so cap it.
	// Otherwise the DigiPen logo could be cut short.
	float dt = CP_System_GetDt();
	if (dt > 0.1f)
	{
		dt = 0.1f;
	}
	splashTimer += dt;

	// skipping is only allowed once the logo has been fully visible for 2 seconds
	int skip = 0;
	if (splashTimer >= SPLASH_SKIP_AFTER &&
		(CP_Input_MouseClicked() || CP_Input_KeyTriggered(KEY_SPACE) ||
			CP_Input_KeyTriggered(KEY_ENTER) || CP_Input_KeyTriggered(KEY_ESCAPE)))
	{
		skip = 1;
	}

	if (splashTimer >= SPLASH_PHASE_TIME || skip == 1)
	{
		splashPhase += 1;
		splashTimer = 0.0f;

		if (splashPhase >= 2)
		{
			CP_Engine_SetNextGameState(Main_Menu_Init, Main_Menu_Update, Main_Menu_Exit);
			return;
		}
	}

	float width = (float)CP_System_GetWindowWidth();
	float height = (float)CP_System_GetWindowHeight();
	float centerX = width / 2.0f;
	int alpha = (int)(255.0f * Splash_Visibility(splashTimer));

	CP_Graphics_ClearBackground(CP_Color_Create(255, 255, 255, 255));   // white, so the logos show clearly

	CP_Settings_NoStroke();
	CP_Settings_TextAlignment(CP_TEXT_ALIGN_H_CENTER, CP_TEXT_ALIGN_V_MIDDLE);

	if (splashPhase == 0)
	{
		// ----- DigiPen logo and copyright, on their own -----
		if (digipenLogo != NULL)
		{
			Draw_Image_Fit(digipenLogo, centerX, height * 0.42f, width * 0.5f, height * 0.5f, alpha);
		}
		else
		{
			CP_Settings_Fill(CP_Color_Create(200, 0, 0, alpha));
			CP_Settings_TextSize(24.0f);
			CP_Font_DrawText("DIGIPEN LOGO MISSING", centerX, height * 0.42f);
		}

		CP_Settings_Fill(CP_Color_Create(40, 40, 40, alpha));
		CP_Settings_TextSize(14.0f);
		CP_Font_DrawText(DIGIPEN_COPYRIGHT, centerX, height * 0.85f);
	}
	else
	{
		// ----- team logo -----
		if (teamLogo != NULL)
		{
			Draw_Image_Fit(teamLogo, centerX, height * 0.5f, width * 0.5f, height * 0.6f, alpha);
		}
		else
		{
			CP_Settings_Fill(CP_Color_Create(200, 0, 0, alpha));
			CP_Settings_TextSize(24.0f);
			CP_Font_DrawText("TEAM LOGO MISSING", centerX, height * 0.5f);
		}
	}
}

void Splash_Exit(void)
{
	// the splash only runs once, so its pictures can be freed now
	if (digipenLogo != NULL)
	{
		CP_Image_Free(&digipenLogo);
		digipenLogo = NULL;
	}
	if (teamLogo != NULL)
	{
		CP_Image_Free(&teamLogo);
		teamLogo = NULL;
	}
}
