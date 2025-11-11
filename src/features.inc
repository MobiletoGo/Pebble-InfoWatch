/*
 * features.inc
 *
 *  Created on: 13.10.2016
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

#ifdef PBL_PLATFORM_APLITE
	// enable short messages mode
	#define SHORT_MESSAGES
#endif

#ifndef PBL_PLATFORM_APLITE
	// enable safe implementation mode
	#define SAFE_MODE
#endif

// enable app cleanup mode
// Note: in case it's enabled not all (font, layer as well as infopanel) memory
// is cleaned up in case app finalizes!!
#define CLEANUP_APP

// enable accelerator control features to handle twitch or turns of wrist
#define ACCELERATOR_CONTROL

#ifndef PBL_PLATFORM_APLITE
	// enable full error appmessages
	#define EXTENDED_APPMESSAGES

	// enable extended diagram UI features
	#define EXTENDED_DIAGRAM_UI
#endif

// enable map UI features
//#define MAP_UI

// enable map grid UI features
//#define MAP_GRID_UI

// enable calendar UI features
#define CALENDAR_UI

#ifndef PBL_PLATFORM_APLITE
	// enable health UI features
	#define HEALTH_UI
#endif

#if defined(CALENDAR_UI) || defined(HEALTH_UI)
	#define SHORT_DAYNAME
#else
	// enable short day names
	//#define SHORT_DAYNAME
#endif