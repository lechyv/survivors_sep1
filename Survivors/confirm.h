#pragma once

// What happens when the player answers YES
#define CONFIRM_RESTART   0   // start a new run
#define CONFIRM_MAIN_MENU 1   // go back to the main menu
#define CONFIRM_EXIT      2   // close the game

// Opens the "ARE YOU SURE?" window.
//   question: big line, e.g. "RESTART THE GAME?"
//   detail:   small line under it, e.g. "THIS RUN WILL BE LOST." ("" for none)
//   action:   one of the CONFIRM_ values above
void Confirm_Ask(const char* question, const char* detail, int action);

int  Confirm_IsOpen(void);   // 1 while the window is showing
void Confirm_Close(void);    // closes it without doing anything (call in every Init)

// Call LAST in an Update function: draws the window and handles YES / NO
void Confirm_Draw(void);
