/*
 * weatherinfopanel.h
 *
 *  Created on: 01.01.2014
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

void setWeatherData(uint iconID, const char* temperature, const char* maxTemperature, const char* minTemperature, const char* sunrise, const char* sunset, const char* sunhours, const char* location);

/**
 * Standard InfoPanel interface methods
 */

void cleanupWeather(uint mode);

bool hasWeather(uint mode);

/**
 * Draw InfoPanel interface methods
 */

void drawWeatherInfoPanel(GContext *ctx, bool unobstructed);

/**
 * Create/Destroy InfoPanel interface methods
 */

void createWeatherInfoPanel(Layer *infoPanelLayer, InfoPanelVisibility *infoPanelVisibility);
