/*
 * dailystepsinfopanel.c
 *
 *  Created on: 12.02.2016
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

#ifndef PBL_PLATFORM_APLITE

#include "generated/appinfo.h"

#include "libs/routines/healthgraphroutines.h"

#include "layers/infopanellayer.h"

#include "dailystepsinfopanel.h"



#ifdef PBL_PLATFORM_EMERY
	#define ICON_COORDINATE    				(GPoint(5,                  ADDITIONAL_CONTENT_HEIGHT + 5))

	#define CURRENT_STEPS_FRAME				(GRect(CONTENT_WIDTH - 122, ADDITIONAL_CONTENT_HEIGHT -  2,  125, 58))
	#define MIN_STEPS_FRAME 			    (GRect(CONTENT_WIDTH - 102, ADDITIONAL_CONTENT_HEIGHT + 50,   98, 40))
	#define MAX_STEPS_FRAME 			    (GRect(CONTENT_WIDTH - 102, ADDITIONAL_CONTENT_HEIGHT + 70,   98, 40))
	#define S_MIN_STEPS_FRAME 				(GRect(CONTENT_WIDTH - 160, ADDITIONAL_CONTENT_HEIGHT + OBSCURED_CONTENT_HEIGHT - 14,  75, 20))
	#define S_MAX_STEPS_FRAME 				(GRect(CONTENT_WIDTH -  80, ADDITIONAL_CONTENT_HEIGHT + OBSCURED_CONTENT_HEIGHT - 14,  75, 20))

	#define LAST_UPDATE_FRAME				(GRect(0,    CONTENT_HEIGHT - 18,  58, 18))
#else
	#define ICON_COORDINATE    				(GPoint(5,                 ADDITIONAL_CONTENT_HEIGHT +  2))

	#define CURRENT_STEPS_FRAME				(GRect(CONTENT_WIDTH - 94, ADDITIONAL_CONTENT_HEIGHT -  2,  96, 45))
	#define MIN_STEPS_FRAME 			    (GRect(CONTENT_WIDTH - 79, ADDITIONAL_CONTENT_HEIGHT + 34,  76, 30))
	#define MAX_STEPS_FRAME 			    (GRect(CONTENT_WIDTH - 79, ADDITIONAL_CONTENT_HEIGHT + 49,  76, 30))

	#define LAST_UPDATE_FRAME				(GRect(0,    CONTENT_HEIGHT - 14,  44, 14))
#endif

static const uint32_t ICONS[] = {
		RESOURCE_ID_ICON_PIG,
		RESOURCE_ID_ICON_STARFISH,
		RESOURCE_ID_ICON_CAT,
		RESOURCE_ID_ICON_FROG,
		RESOURCE_ID_ICON_SNAIL,
		RESOURCE_ID_ICON_TURTLE,
		RESOURCE_ID_ICON_SNAKE,
		RESOURCE_ID_ICON_LION,
		RESOURCE_ID_ICON_KANGOROO,
		RESOURCE_ID_ICON_RABBIT,
		RESOURCE_ID_ICON_DELPHINE,
		RESOURCE_ID_ICON_LEOPARD
};

#ifdef PBL_PLATFORM_EMERY
static const uint32_t S_ICONS[] = {
		RESOURCE_ID_ICON_S_PIG,
		RESOURCE_ID_ICON_S_STARFISH,
		RESOURCE_ID_ICON_S_CAT,
		RESOURCE_ID_ICON_S_FROG,
		RESOURCE_ID_ICON_S_SNAIL,
		RESOURCE_ID_ICON_S_TURTLE,
		RESOURCE_ID_ICON_S_SNAKE,
		RESOURCE_ID_ICON_S_LION,
		RESOURCE_ID_ICON_S_KANGOROO,
		RESOURCE_ID_ICON_S_RABBIT,
		RESOURCE_ID_ICON_S_DELPHINE,
		RESOURCE_ID_ICON_S_LEOPARD
};
#endif



// UI elements
static Layer *layer = NULL;
static DoubleTabIcons tabIcons;
static InfoPanelVisibility *visibility;

// Define switch timer
static HDTimer switchTimer;
// flag indicates if distance is shown
static bool isDistanceShown = false;

// data
static uint iconID 				        = 0;

static char stepsText[11] 			    = "";
static char maxStepsText[16] 			= "";
static char minStepsText[16] 			= "";

static char distanceText[11] 			= "";
static char maxDistanceText[16] 		= "";
static char minDistanceText[16] 		= "";

static char updateTimeText[7] 			= "";

// flag indicates that active mode is enabled
static bool isActiveMode	= false;
// flag indicates that feet measurement is enabled
static bool isFeet	        = false;
// flag indicates that distance shall be shown too
static bool showDistance    = true;

// flag indicates that data is available
static bool hasData 		= false;



/**
 * Set data methods
 */

void setDailyStepActiveMode(uint value) {
	isActiveMode = value;
}

void setWalkedDistanceUnit(uint value) {
	isFeet = value;
}

void setWalkedDistance(uint value) {
	showDistance = value;
}

void setDailyStepsSwitchDelay(uint value) {
	switchTimer.timeout_ms = value * 1000;
}

/**
 * Standard InfoPanel interface methods
 */

void cleanupDailySteps(uint mode) {
	hasData = false;
}

bool requestDailySteps(uint mode) {
	// get daily step count
    //APP_LOG(APP_LOG_LEVEL_DEBUG, "Daily steps:");
	HealthBoundedValue healthValue;
	healthValue.valueDenominator   = 1; // no unit conversation
	healthValue.evaluationDuration = 7; // 7 days
	healthValue.healthMetric       = HealthMetricStepCount;

	getHealthValueOfDay(&healthValue);

    // initialize local data
    uint iconNumber    = healthValue.value / (isActiveMode ? 1500 : 1000);
    uint maxIconNumber = sizeof(ICONS)/sizeof(uint32_t) - 1;

    iconID     = (iconNumber > maxIconNumber ? maxIconNumber : iconNumber);

    getValueUnitString(stepsText, sizeof(stepsText), "%ld%s", healthValue.value, 0, 5, "");
    getValueUnitString(minStepsText, sizeof(minStepsText), "l:%ld %s", healthValue.bounds.minValue, 0, 5, "steps");
    getValueUnitString(maxStepsText, sizeof(maxStepsText), "h:%ld %s", healthValue.bounds.maxValue, 0, 5, "steps");

	// get daily estimated distance
	healthValue.healthMetric       = HealthMetricWalkedDistanceMeters;
	healthValue.valueDenominator   = isFeet ? 0.304804 : 1; // switch to feet if requested

	getHealthValueOfDay(&healthValue);

    getValueUnitString(distanceText, sizeof(distanceText), "%ld%s", healthValue.value, 0, 5, "");
    getValueUnitString(minDistanceText, sizeof(minDistanceText), "l:%ld %s", healthValue.bounds.minValue, 0, isFeet ? 4 : 5, isFeet ? "ft" : "m");
    getValueUnitString(maxDistanceText, sizeof(maxDistanceText), "h:%ld %s", healthValue.bounds.maxValue, 0, isFeet ? 4 : 5, isFeet ? "ft" : "m");

    clock_copy_time_string(updateTimeText, sizeof(updateTimeText));

    hasData = true;

    setGotData();

    return true;
}

bool hasDailySteps(uint mode) {
	return hasData;
}

/**
 * Draw InfoPanel interface methods
 */

void drawDailyStepsInfoPanel(GContext *ctx, bool unobstructed) {
	// set colors
	setDefaultColors(ctx, false);

	if (visibility->isAdditionalShown) {
		char textValue[20]  = "";
		xsprintf(textValue, strlen(stepsText) > 0 ? "%s steps" : "%sN/A", stepsText);
#ifdef PBL_PLATFORM_EMERY
		drawTabBox(ctx, true, visibility->isLayerShown && !isDistanceShown, tabIcons, textValue);
#else
		drawTabBox(ctx, true, unobstructed && visibility->isLayerShown && !isDistanceShown, tabIcons, textValue);
#endif

		xsprintf(textValue, strlen(distanceText) > 0 ? (isFeet ? "%s ft" : "%s m") : "%sN/A" , distanceText);
#ifdef PBL_PLATFORM_EMERY
		drawTabBox(ctx, false, visibility->isLayerShown && isDistanceShown, tabIcons, textValue);
#else
		drawTabBox(ctx, false, unobstructed && visibility->isLayerShown && isDistanceShown, tabIcons, textValue);
#endif
	}

#ifdef PBL_PLATFORM_EMERY
	if (visibility->isLayerShown) {
		// draw daily step icon
		drawGraphic(ctx, unobstructed ? ICONS[iconID] : S_ICONS[iconID], ICON_COORDINATE, true);

		// draw text fields
		graphics_draw_text(ctx, isDistanceShown ? distanceText : stepsText, unobstructed ? getFontTall() : getFontMedium(false), CURRENT_STEPS_FRAME, GTextOverflowModeFill, GTextAlignmentCenter, NULL);

		if (!unobstructed) {
			graphics_draw_text(ctx, isDistanceShown ? minDistanceText : minStepsText, getFontTiny(false), S_MIN_STEPS_FRAME, GTextOverflowModeFill, GTextAlignmentLeft, NULL);
			graphics_draw_text(ctx, isDistanceShown ? maxDistanceText : maxStepsText, getFontTiny(false), S_MAX_STEPS_FRAME, GTextOverflowModeFill, GTextAlignmentLeft, NULL);

			// nothing remains to do
			return;
		}
#else
	if (unobstructed && visibility->isLayerShown) {
		// draw daily step icon
		drawGraphic(ctx, ICONS[iconID], ICON_COORDINATE, true);

		// draw text fields
		graphics_draw_text(ctx, isDistanceShown ? distanceText : stepsText, getFontTall(), CURRENT_STEPS_FRAME, GTextOverflowModeFill, GTextAlignmentCenter, NULL);
#endif
		graphics_draw_text(ctx, isDistanceShown ? minDistanceText : minStepsText, getFontSmall(), MIN_STEPS_FRAME, GTextOverflowModeFill, GTextAlignmentLeft, NULL);
		graphics_draw_text(ctx, isDistanceShown ? maxDistanceText : maxStepsText, getFontSmall(), MAX_STEPS_FRAME, GTextOverflowModeFill, GTextAlignmentLeft, NULL);

		graphics_draw_text(ctx, updateTimeText, getFontTiny(false), LAST_UPDATE_FRAME, GTextOverflowModeFill, GTextAlignmentLeft, NULL);
	}
}

/**
 * HDTimer interface methods
 */

static bool switchInfo() {
	// switch state
	bool oldValue   = isDistanceShown;
	isDistanceShown = showDistance && !isDistanceShown;

	if (oldValue != isDistanceShown) {
		// only redraw if something changed ;)
		markLayerDirty(layer);
	}

	return hasDailySteps(0) && visibility->isLayerShown;
}

/**
 * Create/Destroy InfoPanel interface methods
 */

void createDailyStepsInfoPanel(Layer *infoPanelLayer, InfoPanelVisibility *infoPanelVisibility) {
	// initialize local data structures
	setDailyStepsSwitchDelay(10);
	switchTimer.callback 	= &switchInfo;

	initializeDoubleTabIcons(&tabIcons,
			RESOURCE_ID_SMALL_STEPS,    RESOURCE_ID_I_SMALL_STEPS,
			RESOURCE_ID_SMALL_DISTANCE, RESOURCE_ID_I_SMALL_DISTANCE );

    // initialize assigned layer
    layer      = infoPanelLayer;
    visibility = infoPanelVisibility;
}

void prepareDailyStepsInfoPanel(uint mode, bool isLayerShown) {
	if (isLayerShown) {
		// start timer
		reinitializeTimer(&switchTimer, switchTimer.timeout_ms);
	}
}

void destroyDailyStepsInfoPanel() {
	// stop timer
	finalizeTimer(&switchTimer);
}

#endif
