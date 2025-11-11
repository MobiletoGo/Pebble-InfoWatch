/*
 * watchcontroller.h
 *
 *  Created on: 17.12.2015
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

#include <pebble.h>
#include "features.inc"



// WatchController structure of individual callback functions
typedef struct {
	void (*timer)();
#ifdef ACCELERATOR_CONTROL
	void (*detectedTurn)();
	void (*detectedTwitch)();
#endif
	void (*detectedTap)();
} WatchControllerCallbacks;



/**
 * Set/ get data methods
 */

void setTimerDelay(uint value);

void setWatchControllerMode(uint value);

void setTwitchMode(uint value);

bool isWatchVisible();

bool isWatchHeavilyMoved();

bool isWatchPaused();

/**
 * start/ stop watchcontroller
 */

void startWatchController();

void stopWatchController();

/**
 * Initialize/ finalize watchcontroller
 */

void initializeWatchController(WatchControllerCallbacks *callbacks);

void finalizedWatchController();

