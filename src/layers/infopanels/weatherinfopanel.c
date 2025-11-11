/*
 * weatherinfopanel.c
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

#include "generated/appinfo.h"

#include "weatherinfopanel.h"



// define panel layout/ widget positions
#define COURSE_OF_THE_SUN_COORDINATE    	(GPoint(0,    0))

#ifdef PBL_PLATFORM_EMERY
	#define SUNRISE_FRAME					(GRect(17,    -1, 50,  20))
	#define SUNSET_FRAME					(GRect(135,   -1, 50,  20))
#else
	#define SUNRISE_FRAME					(GRect(8,    -1, 40,  14))
	#define SUNSET_FRAME					(GRect(104,  -1, 32,  14))
#endif

#ifdef PBL_PLATFORM_EMERY
	#define SUNHOURS_FRAME			    	(GRect(120,   9, 50,  20))
#elif PBL_COLOR
	#define SUNHOURS_FRAME			    	(GRect(70,    5, 40,  16))
#else
	#define SUNHOURS_FRAME			    	(GRect(60,    3, 40,  16))
#endif

#ifdef PBL_PLATFORM_CHALK
	#define LAST_UPDATE_FRAME				(GRect(0,   26,  44, 14))
	#define LOCATION_FRAME   				(GRect(34,  26, 110, 14))

	#define ICON_COORDINATE    				(GPoint(1,   38))
	#define TEMPERATURE_FRAME				(GRect(50,   36,  94, 45))
	#define MIN_TEMPERATURE_FRAME 			(GRect(58,   71,  50, 30))
	#define MAX_TEMPERATURE_FRAME 			(GRect(97,  71,  44, 30))
#elif PBL_PLATFORM_EMERY
	#define LAST_UPDATE_FRAME				(GRect(0                  , CONTENT_HEIGHT - 18,  58, 18))
	#define LOCATION_FRAME   				(GRect(CONTENT_WIDTH - 145, CONTENT_HEIGHT - 18, 145, 18))

	#define ICON_COORDINATE    				(GPoint(5,                  ADDITIONAL_CONTENT_HEIGHT + 5))
	#define TEMPERATURE_FRAME				(GRect(CONTENT_WIDTH - 122, ADDITIONAL_CONTENT_HEIGHT,      123, 58))
	#define MIN_TEMPERATURE_FRAME 			(GRect(CONTENT_WIDTH - 112, ADDITIONAL_CONTENT_HEIGHT + 55,  50, 40))
	#define MAX_TEMPERATURE_FRAME 			(GRect(CONTENT_WIDTH - 47,  ADDITIONAL_CONTENT_HEIGHT + 55,  45, 40))

	#define S_MIN_TEMPERATURE_FRAME 		(GRect(CONTENT_WIDTH - 112, ADDITIONAL_CONTENT_HEIGHT + OBSCURED_CONTENT_HEIGHT - 14,  45, 20))
	#define S_MAX_TEMPERATURE_FRAME 		(GRect(CONTENT_WIDTH - 45,  ADDITIONAL_CONTENT_HEIGHT + OBSCURED_CONTENT_HEIGHT - 14,  45, 20))
#else
	#define LAST_UPDATE_FRAME				(GRect(0                  , CONTENT_HEIGHT - 14,  44, 14))
	#define LOCATION_FRAME   				(GRect(CONTENT_WIDTH - 110, CONTENT_HEIGHT - 14, 110, 14))

	#define ICON_COORDINATE    				(GPoint(1,                  ADDITIONAL_CONTENT_HEIGHT + 2))
	#define TEMPERATURE_FRAME				(GRect(CONTENT_WIDTH - 94,  ADDITIONAL_CONTENT_HEIGHT,       94, 45))
	#define MIN_TEMPERATURE_FRAME 			(GRect(CONTENT_WIDTH - 86,  ADDITIONAL_CONTENT_HEIGHT + 35,  55, 30))
	#define MAX_TEMPERATURE_FRAME 			(GRect(CONTENT_WIDTH - 55,  ADDITIONAL_CONTENT_HEIGHT + 35,  55, 30))
#endif



static const uint32_t WEATHER_ICONS[] = {
		RESOURCE_ID_ICON_CLEAR_DAY,
		RESOURCE_ID_ICON_CLEAR_NIGHT,
		RESOURCE_ID_ICON_WIND,
		RESOURCE_ID_ICON_COLD,
		RESOURCE_ID_ICON_HAIL,
		RESOURCE_ID_ICON_PARTLY_CLOUDY_DAY,
		RESOURCE_ID_ICON_PARTLY_CLOUDY_NIGHT,
		RESOURCE_ID_ICON_FOG,
		RESOURCE_ID_ICON_RAIN,
		RESOURCE_ID_ICON_SNOW,
		RESOURCE_ID_ICON_SLEET,
		RESOURCE_ID_ICON_SNOW_SLEET,
		RESOURCE_ID_ICON_RAIN_SLEET,
		RESOURCE_ID_ICON_RAIN_SNOW,
		RESOURCE_ID_ICON_RAIN_THUNDER,
		RESOURCE_ID_ICON_CLOUDY,
		RESOURCE_ID_ICON_THUNDER,
		RESOURCE_ID_ICON_DRIZZLE,
		RESOURCE_ID_ICON_NOT_AVAILABLE
};

#if PBL_PLATFORM_EMERY
static const uint32_t S_WEATHER_ICONS[] = {
		RESOURCE_ID_ICON_S_CLEAR_DAY,
		RESOURCE_ID_ICON_S_CLEAR_NIGHT,
		RESOURCE_ID_ICON_S_WIND,
		RESOURCE_ID_ICON_S_COLD,
		RESOURCE_ID_ICON_S_HAIL,
		RESOURCE_ID_ICON_S_PARTLY_CLOUDY_DAY,
		RESOURCE_ID_ICON_S_PARTLY_CLOUDY_NIGHT,
		RESOURCE_ID_ICON_S_FOG,
		RESOURCE_ID_ICON_S_RAIN,
		RESOURCE_ID_ICON_S_SNOW,
		RESOURCE_ID_ICON_S_SLEET,
		RESOURCE_ID_ICON_S_SNOW_SLEET,
		RESOURCE_ID_ICON_S_RAIN_SLEET,
		RESOURCE_ID_ICON_S_RAIN_SNOW,
		RESOURCE_ID_ICON_S_RAIN_THUNDER,
		RESOURCE_ID_ICON_S_CLOUDY,
		RESOURCE_ID_ICON_S_THUNDER,
		RESOURCE_ID_ICON_S_DRIZZLE,
		RESOURCE_ID_ICON_S_NOT_AVAILABLE
};
#endif



// UI elements
static Layer *layer = NULL;
static InfoPanelVisibility *visibility;

// data
static char sunsetText[10] 					= "";
static char sunriseText[10] 				= "";
static char sunhoursText[7] 				= "";

static uint weatherIconID 					= 18;
static char temperatureText[7] 			    = "";
static char maxTemperatureText[10] 			= "";
static char minTemperatureText[7] 			= "";

static char updateTimeText[7] 				= "";
static char locationText[21]				= VERSION_LABEL;

// flag indicates that data is available
static bool hasData = false;



/**
 * Set data methods
 */

void setWeatherData(uint iconID, const char* temperature, const char* maxTemperature, const char* minTemperature, const char* sunrise, const char* sunset, const char* sunhours, const char* location) {
    weatherIconID = iconID;

    STRLCPY(temperatureText, temperature);
    STRLCPY(maxTemperatureText, maxTemperature);
    STRLCPY(minTemperatureText, minTemperature);
    STRLCPY(sunriseText, sunrise);
    STRLCPY(sunsetText, sunset);
    STRLCPY(sunhoursText, sunhours);

    clock_copy_time_string(updateTimeText, sizeof(updateTimeText));
    STRLCPY(locationText, location);

    hasData = true;

    // layer update is triggered in infopanellayer.c (setGotData)
}

/**
 * Standard InfoPanel interface methods
 */

void cleanupWeather(uint mode) {
	hasData = false;
}

bool hasWeather(uint mode) {
	return hasData;
}

/**
 * Draw InfoPanel interface methods
 */

void drawWeatherInfoPanel(GContext *ctx, bool unobstructed) {
	// set colors
#ifdef PBL_COLOR
	graphics_context_set_text_color(ctx, GColorWhite);
#else
	setDefaultColors(ctx, false);
#endif

	if (visibility->isAdditionalShown) {
		// draw background
		drawGraphic(ctx, RESOURCE_ID_SUN_BACKGROUND, COURSE_OF_THE_SUN_COORDINATE, true);

		// draw text fields
		graphics_draw_text(ctx, sunriseText, getFontTiny(false), SUNRISE_FRAME, GTextOverflowModeFill, GTextAlignmentLeft, NULL);
		graphics_draw_text(ctx, sunsetText, getFontTiny(false), SUNSET_FRAME, GTextOverflowModeFill, GTextAlignmentRight, NULL);
#ifndef PBL_COLOR
		graphics_context_set_text_color(ctx, getInvertedColor());
#endif
		graphics_draw_text(ctx, sunhoursText, getFontSmall(), SUNHOURS_FRAME, GTextOverflowModeFill, GTextAlignmentCenter, NULL);
	}

	setDefaultColors(ctx, false);

#ifdef PBL_PLATFORM_EMERY
	if (visibility->isLayerShown) {
		// draw weather icon
		drawGraphic(ctx, unobstructed ? WEATHER_ICONS[weatherIconID % 19] : S_WEATHER_ICONS[weatherIconID % 19], ICON_COORDINATE, true);

		// draw text fields
		graphics_draw_text(ctx, temperatureText, unobstructed ? getFontTall() : getFontMedium(false), TEMPERATURE_FRAME, GTextOverflowModeFill, GTextAlignmentCenter, NULL);

		if (!unobstructed) {
			graphics_draw_text(ctx, minTemperatureText, getFontTiny(false), S_MIN_TEMPERATURE_FRAME, GTextOverflowModeFill, GTextAlignmentLeft, NULL);
			graphics_draw_text(ctx, maxTemperatureText, getFontTiny(false), S_MAX_TEMPERATURE_FRAME, GTextOverflowModeFill, GTextAlignmentRight, NULL);

			// nothing remains to do
			return;
		}
#else
	if (unobstructed && visibility->isLayerShown) {
		// draw weather icon
		drawGraphic(ctx, WEATHER_ICONS[weatherIconID % 19], ICON_COORDINATE, true);

		// draw text fields
		graphics_draw_text(ctx, temperatureText, getFontTall(), TEMPERATURE_FRAME, GTextOverflowModeFill, GTextAlignmentCenter, NULL);
#endif
		graphics_draw_text(ctx, minTemperatureText, getFontSmall(), MIN_TEMPERATURE_FRAME, GTextOverflowModeFill, GTextAlignmentLeft, NULL);
		graphics_draw_text(ctx, maxTemperatureText, getFontSmall(), MAX_TEMPERATURE_FRAME, GTextOverflowModeFill, GTextAlignmentRight, NULL);

		graphics_draw_text(ctx, updateTimeText, getFontTiny(false), LAST_UPDATE_FRAME, GTextOverflowModeFill, GTextAlignmentLeft, NULL);
		graphics_draw_text(ctx, locationText, getFontTiny(false), LOCATION_FRAME, GTextOverflowModeFill, GTextAlignmentRight, NULL);
	}
}

/**
 * HDTimer interface methods
 */

/*// Define switch timer
static HDTimer switchTimer;

static bool switchInfo() {
	weatherIconID++;
	markLayerDirty(layer);

	return true;
}*/

/**
 * Create/Destroy InfoPanel interface methods
 */

void createWeatherInfoPanel(Layer *infoPanelLayer, InfoPanelVisibility *infoPanelVisibility) {
    // initialize assigned layer
    layer      = infoPanelLayer;
    visibility = infoPanelVisibility;

/*	// initialize local data structures
    switchTimer.timeout_ms = 3 * 1000;
	switchTimer.callback 	= &switchInfo;

	reinitializeTimer(&switchTimer, switchTimer.timeout_ms);*/
}
