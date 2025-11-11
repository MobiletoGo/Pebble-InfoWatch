/*
 * dailystepsinfopanel.h
 *
 *  Created on: 12.02.2016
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

#ifndef PBL_PLATFORM_APLITE



/**
 * Set data methods
 */

void setDailyStepActiveMode(uint value);

void setWalkedDistance(uint value);

void setWalkedDistanceUnit(uint value);

void setDailyStepsSwitchDelay(uint value);

/**
 * Standard InfoPanel interface methods
 */

void cleanupDailySteps(uint mode);

bool requestDailySteps(uint mode);

bool hasDailySteps(uint mode);

/**
 * Draw InfoPanel interface methods
 */

void drawDailyStepsInfoPanel(GContext *ctx, bool unobstructed);

/**
 * Create/Destroy InfoPanel interface methods
 */

void createDailyStepsInfoPanel(Layer *infoPanelLayer, InfoPanelVisibility *infoPanelVisibility);

void prepareDailyStepsInfoPanel(uint mode, bool isLayerShown);

void destroyDailyStepsInfoPanel();

#endif
