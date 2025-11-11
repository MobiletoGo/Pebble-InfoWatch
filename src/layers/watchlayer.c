/*
 * watchlayer.c
 *
 *  Created on: 12.12.2015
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

#include "libs/routines/guielementroutines.h"

#include "controls/languagemanager.h"

#include "layers/infopanellayer.h"

#include "watchlayer.h"



#ifdef PBL_PLATFORM_CHALK
	#define BLUETOOTH_ICON_COORDINATE       (GPoint(85, 152))

	#define BATTERY_ICON_COORDINATE         (GPoint(85,  15))
	#define BATTERY_TEXT_FRAME              (GRect( 63,  13, 22, 10))

	#define WEEKDAY_FRAME	 				(GRect(40,  24, 100, 25))
	#define STATUS_FRAME      				(GRect(40,  25, 100, 25))
	#define KW_FRAME      					(GRect(35, 137, 110, 25))
	#define DATE_FRAME      				(GRect(35, 133, 110, 25))

	// hand UI elements
	const GPathInfo HOUR_POINTS = {
	  6,
	  (GPoint []) {
		{ 4,-37},
		{ 3,-40},
		{-3,-40},
		{-4,-37},
		{-4,  0},
		{ 4,  0},
	  }
	};
	static GPath *hourPath;

	const GPathInfo MIN_POINTS = {
	  6,
	  (GPoint []) {
		{ 4,-57},
		{ 3,-61},
		{-3,-61},
		{-4,-57},
		{-4,  0},
		{ 4,  0},
	  }
	};
#elif PBL_PLATFORM_EMERY
	#define BLUETOOTH_ICON_COORDINATE       (GPoint(WATCH_WIDTH - 70,   6))

	#define BATTERY_ICON_COORDINATE         (GPoint(WATCH_WIDTH - 26,  9))
	#define BATTERY_TEXT_FRAME              (GRect(WATCH_WIDTH - 50 ,   5, 22, 10))

	#define WEEKDAY_FRAME	 				(GRect(2,  1, WATCH_WIDTH - 4, 32))
	#define STATUS_FRAME      				(GRect(2,  2, WATCH_WIDTH - 4, 32))
	#define TIME_FRAME       				(GRect(0, 11, WATCH_WIDTH    , 80))
	#define KW_FRAME      					(GRect(2, 75, WATCH_WIDTH - 4, 32))
	#define DATE_FRAME      				(GRect(2, 71, WATCH_WIDTH - 4, 32))
#else
	#define BLUETOOTH_ICON_COORDINATE       (GPoint(WATCH_WIDTH - 54,   4))

	#define BATTERY_ICON_COORDINATE         (GPoint(WATCH_WIDTH - 26,  7))
	#define BATTERY_TEXT_FRAME              (GRect(WATCH_WIDTH - 48 ,   5, 22, 10))

	#define WEEKDAY_FRAME	 				(GRect(2,  1, WATCH_WIDTH - 4, 25))
	#define STATUS_FRAME      				(GRect(2,  2, WATCH_WIDTH - 4, 25))
	#define TIME_FRAME       				(GRect(0, 11, WATCH_WIDTH    , 62))
	#define KW_FRAME      					(GRect(2, 61, WATCH_WIDTH - 4, 25))
	#define DATE_FRAME      				(GRect(2, 57, WATCH_WIDTH - 4, 25))
#endif



// UI elements
static Layer *watchLayer           = NULL;

// data
static BatteryChargeState chargeState;
// flag indicates if bluetooth is connected or not
static bool isBTConnected       = false;
// notification interval in minutes; 0 means no notification
static uint notificationDelay   = 0;
// flag that ensures that user is notified only once a time
static bool notified            = false;
// flag indicates if "progress bar" is shown or not
static bool isProgressShown     = false;
// flag indicates if "progress bar" is drawn invert
static bool isProgressBold      = false;
static uint maxProgress         = 100;
static uint currentProgress     = 1;

static char weekdayText[14]	  = "";

#ifdef PBL_PLATFORM_CHALK
	static int hourAngle		  = 0;
	static int minAngle 		  = 0;
	static GPath *minPath;

	static HDTimer showHandsTimer;
	// flag indicates if hands are hidden
	static bool showHands         = true;
#else
	static char timeText[7]		  = "";
#endif

static char kwText[8]		  = "";
static char dateText[18]	  = "";



// flag indicates that dummy time mode is set
static bool dummyTimeMode     = false;

static char statusText[19]	  = "";



/**
 * Set/Get data methods
 */

void setStatusMessage(const char* value) {
    STRLCPY(statusText, value == NULL ? "" : value);

    // trigger layer update
    markWatchLayerDirty();
}

void showProgress(bool value) {
    isProgressShown = value;

    // trigger layer update
    markWatchLayerDirty();
}

void setMaxProgress(uint value) {
    maxProgress     = value;
    currentProgress = 1;
}

void setProgress(uint value, bool bold) {
#ifndef SAFE_MODE
    if (value >= maxProgress) {
        // nothing remains to do
        return;
    }
#endif

    currentProgress     = value + 1;
    isProgressBold      = bold;

    // trigger layer update
    markWatchLayerDirty();
}

void setBluetoothConnected(bool connected) {
    if (isBTConnected == connected) {
        // nothing remains to do
        return;
    }

    isBTConnected = connected;
    // set connection state in main.c
    setConnectionState(isBTConnected);

    // trigger layer update
    markWatchLayerDirty();
}

bool isBluetoothConnected() {
    return isBTConnected;
}

void setBatteryState(BatteryChargeState charge_state) {
    chargeState = charge_state;

    // trigger layer update
    markWatchLayerDirty();
}

void setDummyTimeMode(bool value) {
#ifndef SAFE_MODE
	if (dummyTimeMode == value) {
		// nothing remains to do
		return;
	}
#endif

	dummyTimeMode = value;

    // trigger layer update
    markWatchLayerDirty();
}

#ifdef PBL_PLATFORM_CHALK
/**
 * HDTimer interface methods
 */

static bool showHandsAgain() {
	showHands = true;

    // trigger layer update
    markWatchLayerDirty();

	return false;
}

void setHandsHidden() {
	if (!showHands) {
		// nothing remains to do
		return;
	}

	showHands = false;

    // trigger layer update
    markWatchLayerDirty();

    // timer ensures that hands are shown again after a defined while
	reinitializeTimer(&showHandsTimer, showHandsTimer.timeout_ms);
}
#endif

static void setInfoPanelTime(struct tm *tick_time, TimeUnits units_changed) {
	// notification service
	if (notificationDelay != 0 && !quiet_time_is_active()) {
		if (tick_time->tm_min % notificationDelay == 0) {
			if (!notified) {
				// Vibrate to notify
				vibes_short_pulse();
				notified = true;
			}
		}
		else {
			notified = false;
		}
	}

	// Get the weekday, KW and date
	if (dummyTimeMode) {
		STRLCPY(weekdayText, "Licence");
		STRLCPY(kwText, "");
		STRLCPY(dateText, "expired!");
	}
	else {
		STRLCPY(weekdayText, getWeekDayName(tick_time->tm_wday));
		xsprintf(kwText, getTokenName(0), getCW(tick_time));
		xsprintf(dateText, getMonthName(tick_time->tm_mon), tick_time->tm_mday);
	}

#ifdef PBL_PLATFORM_CHALK
	// convert time into angles
	hourAngle = TRIG_MAX_ANGLE * (tick_time->tm_hour * 5 + tick_time->tm_min / 12) / 60;
	minAngle  = TRIG_MAX_ANGLE * tick_time->tm_min / 60;
#else
	// Format the time
	strftime(timeText, sizeof(timeText), clock_is_24h_style() ? "%H:%M" : "%I:%M", tick_time);
#endif

	// Redraw display; must be markLayerDirty() to prevent circular call ;)
    markLayerDirty(watchLayer);
}

void setNotificationDelay(uint value) {
	notificationDelay = value;
}

/**
 * Draw InfoPanel helper methods
 */

static void watch_systeminfo_draw(Layer *layer, GContext *ctx) {
    // draw bluetooth icon
    if (isBTConnected) {
        drawGraphic(ctx, RESOURCE_ID_BT_CONNECTED, BLUETOOTH_ICON_COORDINATE, true);
    }

    // draw battery charge_percent value
    char value[5] = "";
    xsprintf(value, "%u", chargeState.charge_percent);
    graphics_draw_text(ctx, value, getFontTiny(false), BATTERY_TEXT_FRAME, GTextOverflowModeFill, GTextAlignmentRight, NULL);

    // draw battery
    drawGraphic(ctx, chargeState.is_charging ? RESOURCE_ID_BATT_CHAR : RESOURCE_ID_BATT_EMPTY, BATTERY_ICON_COORDINATE, true);

    if (!chargeState.is_charging) {
	    // draw battery fill state
#ifdef PBL_COLOR
        graphics_context_set_fill_color(ctx, getBarColor());
#else
        graphics_context_set_fill_color(ctx, getColor());
#endif

        int16_t delta = (int16_t) (100 - chargeState.charge_percent) * 18/100;
        graphics_fill_rect(ctx, GRect(BATTERY_ICON_COORDINATE.x + 5 + delta, BATTERY_ICON_COORDINATE.y + 2, 18 - delta, 6), 0, GCornerNone);
    }
}

#ifdef PBL_PLATFORM_CHALK
static void watch_layer_draw(Layer *layer, GContext *ctx) {
    // draw progress bar
	if (isProgressShown) {
        graphics_context_set_fill_color(ctx, getBarColor());

        int barLength = 360 / maxProgress;

        for(uint i = 0; i < currentProgress; i++) {
            graphics_fill_radial(ctx, GRect( 5, 5, 170, 170), GOvalScaleModeFitCircle, isProgressBold ? 3 : 2, DEG_TO_TRIGANGLE(barLength * i + 2), DEG_TO_TRIGANGLE(barLength * (i+1) - 2));
        }
	}

	// set colors
	setDefaultColors(ctx, false);

	// draw status & date
	if (strlen(statusText)>0) {
		graphics_draw_text(ctx, statusText, getFontTiny(false), STATUS_FRAME, GTextOverflowModeFill, GTextAlignmentCenter, NULL);
	}
	else {
		graphics_draw_text(ctx, weekdayText, getFontMedium(!dummyTimeMode), WEEKDAY_FRAME, GTextOverflowModeFill, GTextAlignmentCenter, NULL);
	}

	// hide KW in case month text is to long
	bool showKW = (strlen(dateText) < 10);

	if (showKW) {
		graphics_draw_text(ctx, kwText, getFontTiny(!dummyTimeMode), KW_FRAME, GTextOverflowModeFill, GTextAlignmentLeft, NULL);
	}

	graphics_draw_text(ctx, dateText, getFontMedium(!dummyTimeMode), DATE_FRAME, GTextOverflowModeFill, showKW ? GTextAlignmentRight : GTextAlignmentCenter, NULL);

	// draw watch battery and bluetooth info
	watch_systeminfo_draw(layer, ctx);

	// draw time
    if (showHands) {
		// draw hour and minute hands
		gpath_rotate_to(hourPath, hourAngle);
		gpath_rotate_to(minPath, minAngle);

		graphics_context_set_fill_color(ctx, getBarColor());
		graphics_context_set_stroke_color(ctx, getColor());

		gpath_draw_filled(ctx, hourPath);
		gpath_draw_outline(ctx, hourPath);

		gpath_draw_filled(ctx, minPath);
		gpath_draw_outline(ctx, minPath);

		graphics_context_set_fill_color(ctx, getColor());
		graphics_fill_circle(ctx, DISPLAY_CENTER, 4);
    }
}
#else
static void watch_layer_draw(Layer *layer, GContext *ctx) {
	// set colors
	setDefaultColors(ctx, false);

    // draw progress bar
	if (isProgressShown) {
        uint barLength = WATCH_WIDTH / maxProgress;
        uint x1        = 2;
        uint x2        = barLength - 2;

        for(uint i = 0; i < currentProgress; i++) {
            if (isProgressBold) {
            	drawHLine(ctx, x1, x2, 1);
            }
            drawHLine(ctx, x1, x2, 2);

        	x1 += barLength;
        	x2 += barLength;
        }
	}

	// draw status & date
	if (strlen(statusText)>0) {
		graphics_draw_text(ctx, statusText, getFontTiny(false), STATUS_FRAME, GTextOverflowModeFill, GTextAlignmentLeft, NULL);
	}
	else {
		graphics_draw_text(ctx, weekdayText, getFontMedium(!dummyTimeMode), WEEKDAY_FRAME, GTextOverflowModeFill, GTextAlignmentLeft, NULL);
	}

	graphics_draw_text(ctx, kwText, getFontTiny(!dummyTimeMode), KW_FRAME, GTextOverflowModeFill, GTextAlignmentLeft, NULL);
	graphics_draw_text(ctx, dateText, getFontMedium(!dummyTimeMode), DATE_FRAME, GTextOverflowModeFill, GTextAlignmentRight, NULL);

	// draw watch battery and bluetooth info
	watch_systeminfo_draw(layer, ctx);

	// draw time
	graphics_draw_text(ctx, timeText, getFontBig(), TIME_FRAME, GTextOverflowModeFill, GTextAlignmentCenter, NULL);
}
#endif

/**
 * Create/Destroy InfoPanel interface methods
 */

void createWatchLayer(Layer *parentLayer) {
#ifdef PBL_PLATFORM_CHALK
	// initialize paths
	hourPath = gpath_create(&HOUR_POINTS);
	minPath  = gpath_create(&MIN_POINTS);

	gpath_move_to(hourPath, DISPLAY_CENTER);
	gpath_move_to(minPath, DISPLAY_CENTER);

	showHandsTimer.timeout_ms = 10 * 1000; // hide hands for 10 secs
    showHandsTimer.callback   = &showHandsAgain;
#endif

	// create layers
	watchLayer = createLayer(parentLayer, WATCH_FRAME, watch_layer_draw);

    // Initialize handlers
    tick_timer_service_subscribe(MINUTE_UNIT, &setInfoPanelTime);
    bluetooth_connection_service_subscribe(&setBluetoothConnected);
    battery_state_service_subscribe(&setBatteryState);

    // Check bluetooth status; internal the setConnectionState() of main.c will be called
    // which in turn starts the reloadTimer (in case bluetooth is connected)
    setBluetoothConnected(bluetooth_connection_service_peek());
    // Check battery status
    setBatteryState(battery_state_service_peek());
}

void markWatchLayerDirty() {
	// A newly setInfoPanelTime() call will trigger redraw
	setInfoPanelTime(getCurrentTime(), MINUTE_UNIT);
}

void destroyWatchLayer() {
    // Unsubscribe handlers
    battery_state_service_unsubscribe();
    bluetooth_connection_service_unsubscribe();
    tick_timer_service_unsubscribe();

#ifdef CLEANUP_APP
	// Destroy layers
	destroyLayer(&watchLayer);
#endif

#ifdef PBL_PLATFORM_CHALK
    // cleanup paths
    gpath_destroy(hourPath);
    gpath_destroy(minPath);
#endif
}
