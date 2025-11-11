/*
 * maproutines.c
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

#include "maproutines.h"



#ifdef MAP_UI

#ifdef PBL_PLATFORM_EMERY
	#define X_LABEL_HIGHT		 23
#else
	#define X_LABEL_HIGHT		 18
#endif



/**
 * Helper methods
 */

void setMapValues(Map *map, uint index, long longitude, long latitude, const char* locationName) {
    Location *location = &map->values[index];

    location->longitude = longitude;
    location->latitude  = latitude;
    STRLCPY(location->name, locationName);

    map->numValues++;

    setMaxAndMin(&map->longitudeBounds, longitude);
    setMaxAndMin(&map->latitudeBounds, latitude);
}

/**
 * Map methods
 */

void drawMap(GContext *ctx, Map *map) {
	GRect bounds = GRect( 0, map->yPadding, WATCH_WIDTH, map->hight );

#ifdef PBL_COLOR
    // draw background and round border
    setColors(ctx, GColorBlack);
    drawColoredInfoBox(ctx, true, GColorInchworm, false, bounds, true);
#else
    // draw round border
    drawInfoBox(ctx, false, true, bounds, true);
#endif

    long longitudeValueScale = getBoundsDistance(&map->longitudeBounds);
    long latitudeValueScale  = getBoundsDistance(&map->latitudeBounds);

    // draw gid
#ifdef MAP_GRID_UI
#ifdef PBL_COLOR
    setColors(ctx, GColorDarkGray);
#endif

    uint xScaleCount = longitudeValueScale / map->xScale;
    uint yScaleCount = latitudeValueScale / map->yScale;
    uint xSteps      = WATCH_WIDTH / xScaleCount;
    uint ySteps      = map->hight / yScaleCount;

    uint value = xSteps/2;

    for(uint index = 0; index < xScaleCount; index++) {
    	drawVLine(ctx, value, map->yPadding + 2, map->yPadding + map->hight - 3);
        value += xSteps;
    }

    value = map->yPadding + ySteps/2;

    for(uint index = 0; index < yScaleCount; index++) {
    	drawHLine(ctx, 2, WATCH_WIDTH - 4, value);
        value += ySteps;
    }
#endif

    // draw locations
    GSize labelSize = GSize(90, 11);

    for(uint index = 0; index<map->numValues; index++) {
        Location *location = &map->values[index];

        int xValue = (location->longitude - map->longitudeBounds.minValue) * WATCH_WIDTH / longitudeValueScale;
        int yValue = (location->latitude  - map->latitudeBounds.minValue)  * map->hight  / latitudeValueScale;

        // Note: values are calculated by using upper labelSize definition
        GTextOverflowMode direction = GTextAlignmentCenter;
        int xText                   = xValue - 45;

        if (xText < 2) {
        	direction = GTextAlignmentLeft;
        	xText     = 2;
        }
        else if (WATCH_WIDTH - 47 < xText) {
        	direction = GTextAlignmentRight;
        	xText     = WATCH_WIDTH - 92;
        }

        int yText = yValue - X_LABEL_HIGHT < 0 ? yValue + 2 : yValue - X_LABEL_HIGHT;

		bool isCenter = (location->latitude == 0 && location->longitude == 0);

#ifdef PBL_COLOR
		setColors(ctx, isCenter ? GColorRed : GColorBlack);
	    graphics_context_set_fill_color(ctx, isCenter ? GColorRed : GColorBlack);
#else
	    graphics_context_set_fill_color(ctx, getColor());
#endif
        graphics_fill_circle(ctx, GPoint(xValue, map->yPadding + yValue), isCenter ? 2 : 3);
        graphics_draw_text(ctx, location->name, map->locationFont, (GRect) { .origin = { xText, map->yPadding + yText }, .size = labelSize }, GTextOverflowModeFill, direction, NULL);
    }
}

#endif
