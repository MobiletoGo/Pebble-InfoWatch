/*
 * spritelayercontroller.h
 *
 *  Created on: 22.01.2016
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

#include "libs/layers/spritelayer.h"



typedef struct {
	Layer* layer;
	Sprite sprite; // used to have a copy of the original sprite - duplicated native struct fields
} SpriteLayer;



/**
 * Set/ get data methods
 */

void setDummySpriteMode(bool value);

void setNightActivity(uint value);

void setChargePercent(uint value);

void setProbability(uint value);

bool isLowBatteryMode(uint value);

/**
 * SpriteLayer management
 */

SpriteLayer* getAvailableSpriteLayer();

void stopAllSpriteLayers();

/**
 * Initialize/ finalize spritelayercontroller
 */

void initializeSpriteLayerController(Layer* (*determineSpriteCallback)(Sprite *sprite, bool dummyMode, uint allocatedSpriteLayerCount));

void finalizedSpriteLayerController();
