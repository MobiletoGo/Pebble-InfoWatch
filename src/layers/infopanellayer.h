/*
 * infopanellayer.h
 *
 *  Created on: 15.12.2015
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



/**
 * Set data methods
 */

void setInfoPanelUnobstructed(bool value);

/*
 * Show/ hide (additional) InfoPanel
 */

void showAdditionalInfoPanel();

void hideAdditionalInfoPanel();

void showInfoPanel();

void hideInfoPanel();

/**
 * Error handling
 */

void setRequestError(char* reason);

void setServerError(char* reason);

/**
 * Handle server side still processing, no data or got data events
 */

void setStillProcessing(char* reason);

void setNoDataWillBeSend(char* reason);

void setGotData();

/**
 * Set data methods
 */

void setFixLayer(uint value);

void setReloadDelay(uint value);

void setVibration(uint value);

void setForecastGraph(uint value);

void setCalendar(uint value);

#ifndef PBL_PLATFORM_APLITE
void setDailySteps(uint value);
#endif

void setEndtime(uint32_t endtime);

void setConnectionState(bool connected);

/*
 * New app properties will be set start/ stop all currently running processing
 */

void startInfoPanelProcessing();

void stopInfoPanelProcessing();

/**
 * Create/Destroy interface methods
 */

Layer* createInfoPanelLayer(Layer* parentLayer);

void markInfoPanelLayerDirty();

void destroyInfoPanelLayer();
