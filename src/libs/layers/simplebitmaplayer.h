/*
 * simplebitmaplayer.h
 *
 *  Created on: 05.12.2015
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



// bitmap data structure
typedef struct {
	GColor backgroundColor;

	GRect bitmapFrame;
	uint32_t bitmapResourceID;
} Bitmap;



/**
 * Set data methods
 */

void setBackgroundColor(Layer *layer, GColor color);

/**
 * Create/Destroy interface methods
 */

Layer* createBitmapLayer(Layer* parentLayer, GRect frame, uint32_t resourceID);

void destroyBitmapLayer(Layer** bitmapLayer);
