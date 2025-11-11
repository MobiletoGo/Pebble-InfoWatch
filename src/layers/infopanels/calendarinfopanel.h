/*
 * calendarinfopanel.h
 *
 *  Created on: 23.07.2014
 *     Author: Holger Dahm
 * 
 * Copyright (c) 2025 Mobile to Go <info@mobile-to-go.de>
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <https://www.gnu.org/licenses/>. 
 */

#pragma once

#include "libs/routines/guielementroutines.h"



/**
 * Set data methods
 */

void addPublicHoliday(uint index, int date, const char* name);

void setDateSwitchDelay(uint value);

/**
 * Standard InfoPanel interface methods
 */

void cleanupCalendar(uint mode);

/**
 * Draw InfoPanel interface methods
 */

void drawCalendarInfoPanel(GContext *ctx, bool unobstructed);

/**
 * Create/Destroy InfoPanel interface methods
 */

void createCalendarInfoPanel(Layer *infoPanelLayer, InfoPanelVisibility *infoPanelVisibility);

void prepareShowCalendarInfoPanel(uint mode, bool isLayerShown);

void destroyCalendarInfoPanel();
