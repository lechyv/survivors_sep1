#pragma once
/*
 * File:    splash.h
 * Author:  Wee Jie
 * Brief:   Startup splash: DigiPen logo + copyright, then the team logo.
 *          Each screen stays for at least 2 seconds before it can be skipped.
 */
#include "cprocessing.h"

// Copyright line required on the splash and credits screens (\xC2\xA9 is the (c) symbol)
#define DIGIPEN_COPYRIGHT "All content \xC2\xA9 2026 DigiPen Institute of Technology Singapore. All Rights Reserved."

// Picture files (change these to match the files in your Assets folder)
#define DIGIPEN_LOGO_FILE "Assets/DigiPen_Singapore_WEB_RED.png"
#define TEAM_LOGO_FILE    "Assets/SurvivorLogo.png"

// Splash state: DigiPen logo + copyright, then the team logo, then the main menu
void Splash_Init(void);
void Splash_Update(void);
void Splash_Exit(void);

// Draws a picture centred on (cx, cy), as big as possible inside maxW x maxH
// without stretching it. Also used by the credits screen.
void Draw_Image_Fit(CP_Image image, float cx, float cy, float maxW, float maxH, int alpha);
