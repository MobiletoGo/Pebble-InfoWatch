/*
 * layerbounds.inc
 *
 *  Created on: 22.09.2016 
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

// pebble device sizes and content positioning/ scaling of app
#ifdef PBL_PLATFORM_EMERY
	#define WATCH_HEIGHT                   100 // watch height
	#define WATCH_WIDTH                    200 // watch width

	#define CONTENT_HEIGHT                 128 // content height
	#define CONTENT_WIDTH                  200 // content width
#else
	#define WATCH_HEIGHT                    78 // watch height
	#define WATCH_WIDTH                    144 // watch width

	#define CONTENT_HEIGHT                  90 // content height
	#define CONTENT_WIDTH                  144 // content width
#endif

#ifdef PBL_PLATFORM_CHALK
	#define DISPLAY_HEIGHT                 180 // watch face height
	#define DISPLAY_WIDTH                  180 // watch face width

	#define WATCH_FRAME                    (GRect(  0,  0, DISPLAY_WIDTH, DISPLAY_HEIGHT ))
	#define CONTENT_FRAME                  (GRect( 18, 45, CONTENT_WIDTH, CONTENT_HEIGHT ))

	#define OBSCURED_HEIGHT                0
#elif PBL_PLATFORM_EMERY
	#define DISPLAY_HEIGHT                 228 // watch face height (=168 * 1,36)
	#define DISPLAY_WIDTH                  200 // watch face width  (=144 * 1,39)

	#define WATCH_FRAME                    (GRect(  0,  0,            WATCH_WIDTH,   WATCH_HEIGHT  ))
	#define CONTENT_FRAME                  (GRect(  0,  WATCH_HEIGHT, CONTENT_WIDTH, CONTENT_HEIGHT))

	#define OBSCURED_HEIGHT                58
#else
	#define DISPLAY_HEIGHT                 168 // watch face height
	#define DISPLAY_WIDTH                  144 // watch face width

	#define WATCH_FRAME                    (GRect(  0,  0,            WATCH_WIDTH,   WATCH_HEIGHT  ))
	#define CONTENT_FRAME                  (GRect(  0,  WATCH_HEIGHT, CONTENT_WIDTH, CONTENT_HEIGHT))

	#define OBSCURED_HEIGHT                48
#endif

#define DISPLAY_CENTER 		               GPoint(DISPLAY_WIDTH/2, DISPLAY_HEIGHT/2)

#ifdef PBL_PLATFORM_EMERY
	#define ADDITIONAL_CONTENT_HEIGHT       	32 // additional content height
	#define OBSCURED_ADDITIONAL_CONTENT_HEIGHT  67
	#define DEFAULT_CONTENT_HEIGHT          	95 // default content height
	#define OBSCURED_CONTENT_HEIGHT             35
#else
	#define ADDITIONAL_CONTENT_HEIGHT       	25 // additional content height
	#define OBSCURED_ADDITIONAL_CONTENT_HEIGHT  39
	#define DEFAULT_CONTENT_HEIGHT          	64 // default content height
	#define OBSCURED_CONTENT_HEIGHT             15
#endif

// usable content frames
#define ADDITIONAL_CONTENT_FRAME           (GRect(0,  0,                             CONTENT_WIDTH, ADDITIONAL_CONTENT_HEIGHT))
#define OBSCURED_ADDITIONAL_CONTENT_FRAME  (GRect(0,  0, 							 CONTENT_WIDTH, OBSCURED_ADDITIONAL_CONTENT_HEIGHT))
#define DEFAULT_CONTENT_FRAME              (GRect(0,  ADDITIONAL_CONTENT_HEIGHT + 1, CONTENT_WIDTH, DEFAULT_CONTENT_HEIGHT))
#define OBSCURED_CONTENT_FRAME             (GRect(0,  ADDITIONAL_CONTENT_HEIGHT + 1, CONTENT_WIDTH, OBSCURED_CONTENT_HEIGHT))

#define FULL_CONTENT_FRAME                 ((GRect) { .origin = ADDITIONAL_CONTENT_FRAME.origin, .size = (GSize) { .w = CONTENT_WIDTH, .h = CONTENT_HEIGHT } })
