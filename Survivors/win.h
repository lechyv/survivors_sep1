#pragma once
/*
 * File:    win.h
 * Author:  Brandon
 */
void win_init(void);
void win_start(void);
int win_active(void);
void win_draw(int coins, float timeSurvived);