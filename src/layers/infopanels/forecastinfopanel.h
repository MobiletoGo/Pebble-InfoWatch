/*
 * forecastinfopanel.h
 *
 *  Created on: 28.02.2014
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

void setUnits(const char* temperatureUnit, const char* lengthUnit);

void setShownForecastValues(uint value);

void addForecast(uint index, uint rainValue, uint rainProbability, int temperature, uint sunMinutes);

void setForecastSwitchDelay(uint value);

/**
 * Standard InfoPanel interface methods
 */

void cleanupForecast(uint mode);

bool hasForecastGraph(uint mode);

/**
 * Draw InfoPanel interface methods
 */

void drawForecastInfoPanel(GContext *ctx, bool unobstructed);

/**
 * Create/Destroy InfoPanel interface methods
 */

void createForecastInfoPanel(Layer *infoPanelLayer, InfoPanelVisibility *infoPanelVisibility);

void prepareShowForecastInfoPanel(uint mode, bool isLayerShown);

void destroyForecastInfoPanel();
