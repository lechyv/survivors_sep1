/*
 * File:    credits.c
 * Author:  Wee Jie
 * Brief:   Credits screen. DigiPen logo and copyright are fixed at the top,
 *          followed by Team Members, Instructors, President and Executives.
 */
#include <stddef.h>         // NULL
#include "cprocessing.h"
#include "credits.h"
#include "splash.h"         // DIGIPEN_COPYRIGHT, DIGIPEN_LOGO_FILE, Draw_Image_Fit
#include "mainmenu.h"       // Main_Menu_Init/Update/Exit, menu_draw_button
#include "utils.h"          // IsAreaClicked

#define CREDITS_LINE_GAP     34.0f   // space between names
#define CREDITS_SECTION_GAP  60.0f   // space before the next heading

 // TODO: replace with everyone's full names
static const char* teamMembers[] =
{
	"Lee Cheng Yu, Elvis",
	"Brandon Koh Jun Xian",
	"Ng Wee Jie",
	"Javier Wong Kong Wei"
};

// TODO: replace with your instructors' names
static const char* instructors[] =
{
	"Gerald Wong Han Feng",
	"Dr. Soroor Malekmohammadai Faradounbeh",
	"Tommy Tan Chee Wei"
};

static const char* president[] =
{
	"Claude Comair"
};

static const char* executives[] =
{
	"CHU Jason Yeu Tat",
	"Michael GATS",
	"TAN Chek Ming",
	"Prasanna Kumar GHALI",
	"Mandy WONG",
	"Johnny DEEK"
};

// number of entries in an array (works for the arrays above)
#define COUNT_OF(array) ((int)(sizeof(array) / sizeof((array)[0])))

static CP_Image creditsLogo = NULL;

// Draws a heading and the names under it. Returns the y where the next section can start.
static float Credits_DrawSection(const char* heading, const char* names[], int count, float x, float y)
{
	CP_Settings_TextAlignment(CP_TEXT_ALIGN_H_CENTER, CP_TEXT_ALIGN_V_MIDDLE);

	CP_Settings_Fill(CP_Color_Create(255, 230, 80, 255));   // heading: gold
	CP_Settings_TextSize(24.0f);
	CP_Font_DrawText(heading, x, y);

	CP_Settings_Fill(CP_Color_Create(255, 255, 255, 255));  // names: white
	CP_Settings_TextSize(18.0f);
	for (int i = 0; i < count; i++)
	{
		CP_Font_DrawText(names[i], x, y + CREDITS_LINE_GAP * (float)(i + 1));
	}

	return y + CREDITS_LINE_GAP * (float)count + CREDITS_SECTION_GAP;
}

void Credits_Init(void)
{
	creditsLogo = CP_Image_Load(DIGIPEN_LOGO_FILE);
}

void Credits_Update(void)
{
	float width = (float)CP_System_GetWindowWidth();
	float height = (float)CP_System_GetWindowHeight();
	float centerX = width / 2.0f;
	float backY = height * 0.90f;

	// ----- back to the main menu (not destructive, so no confirmation) -----
	if (CP_Input_KeyTriggered(KEY_ESCAPE) ||
		IsAreaClicked(centerX, backY, 300.0f, 60.0f, CP_Input_GetMouseX(), CP_Input_GetMouseY()) == 1)
	{
		CP_Engine_SetNextGameState(Main_Menu_Init, Main_Menu_Update, Main_Menu_Exit);
		return;
	}

	CP_Graphics_ClearBackground(CP_Color_Create(92, 170, 250, 255));   // sky blue, same as the menu

	// ----- top: DigiPen logo and copyright on a white panel -----
	CP_Settings_NoStroke();
	CP_Settings_RectMode(CP_POSITION_CENTER);
	CP_Settings_Fill(CP_Color_Create(255, 255, 255, 255));
	CP_Graphics_DrawRect(centerX, height * 0.15f, width * 0.85f, height * 0.25f);

	if (creditsLogo != NULL)
	{
		Draw_Image_Fit(creditsLogo, centerX, height * 0.12f, width * 0.5f, height * 0.15f, 255);
	}

	CP_Settings_Fill(CP_Color_Create(40, 40, 40, 255));
	CP_Settings_TextSize(14.0f);
	CP_Settings_TextAlignment(CP_TEXT_ALIGN_H_CENTER, CP_TEXT_ALIGN_V_MIDDLE);
	CP_Font_DrawText(DIGIPEN_COPYRIGHT, centerX, height * 0.235f);

	// ----- two columns of names -----
	float leftX = width * 0.30f;
	float rightX = width * 0.70f;
	float startY = height * 0.36f;

	float y = Credits_DrawSection("TEAM MEMBERS", teamMembers, COUNT_OF(teamMembers), leftX, startY);
	Credits_DrawSection("INSTRUCTORS", instructors, COUNT_OF(instructors), leftX, y);

	y = Credits_DrawSection("PRESIDENT", president, COUNT_OF(president), rightX, startY);
	Credits_DrawSection("EXECUTIVES", executives, COUNT_OF(executives), rightX, y);

	// ----- back button -----
	menu_draw_button(centerX, backY, 300.0f, 60.0f, "BACK",
		CP_Color_Create(110, 70, 200, 255), CP_Color_Create(150, 110, 230, 255));
}

void Credits_Exit(void)
{
	if (creditsLogo != NULL)
	{
		CP_Image_Free(&creditsLogo);
		creditsLogo = NULL;
	}
}
