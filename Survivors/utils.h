#pragma once
/*
 * File:    utils.h
 * Author:  Wee Jie
 */
int IsAreaClicked(float area_center_x, float area_center_y, float area_width, float area_height, float click_x, float click_y);
int IsCircleClicked(float circle_center_x, float circle_center_y, float diameter, float click_x, float click_y);
int IsAreaHovered(float area_center_x, float area_center_y, float area_width, float area_height);
