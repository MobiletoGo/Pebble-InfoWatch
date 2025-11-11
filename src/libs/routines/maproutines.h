/*
 * maproutines.h
 *
 *  Created on: 12.10.2016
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

#include "libs/routines/graphroutines.h"



#ifdef MAP_UI

typedef struct {
    long longitude;
    long latitude;

    char name[18];
} Location;

typedef struct {
    int yPadding;
    int hight;

    uint xScale;
    uint yScale;
    GFont locationFont;

    uint numValues;
    Bounds longitudeBounds;
    Bounds latitudeBounds;
    Location values[];
} Map;

/**
 * Helper methods
 */

void setMapValues(Map *map, uint index, long longitude, long latitude, const char* locationName);

/**
 * Map methods
 */

void drawMap(GContext *ctx, Map *map);

#endif
