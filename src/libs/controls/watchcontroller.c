/*
 * watchcontroller.c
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

#include "libs/routines/libroutines.h"

#include "watchcontroller.h"



#ifdef ACCELERATOR_CONTROL
// record movement of the wrist
#define ACCEL_MAX_SAMPLES     5
#define ACCEL_STEP_MS       225

// evaluate if watch is paused counter
// Note: each call of isWatchPaused() evaluates the movement; in case a paused state is evaluated the counter is increased
// if the counter is more than 12 isWatchPaused() will return a "true", if the counter is equal or below 12 a "false" will be returned.
// due to this isWatchPaused() must be called a couple of times to get a return value "true"!
static uint pausedCounter = 0;

static uint accelSampleCount = 0;
static AccelData accelSamples[ACCEL_MAX_SAMPLES];

// define timers
static HDTimer recorderTimer;
#endif
static HDTimer timer;

static WatchControllerCallbacks *watchCallbacks;

// value indicates what accelerator mode is requested (either 0 == timer, 1 == accelerator control, 2 == tap control)
static uint controllerMode   = 0;
// flag indicates that the twitch accelerator control is additionally requested
static bool isTwitchMode     = true;



/**
 * Set/ get data methods
 */

void setTimerDelay(uint value) {
    timer.timeout_ms  = value * 1000;
}

static void tap_handler(AccelAxisType axis, int32_t direction) {
#ifdef PBL_PLATFORM_CHALK
	watchCallbacks->detectedTap();
#else
    if (controllerMode == 2) {
    	watchCallbacks->detectedTap();
    }
#endif
}

void setWatchControllerMode(uint value) {
	controllerMode = value;
#ifdef PBL_PLATFORM_CHALK
	// tap is used different
    if (controllerMode == 2) {
    	controllerMode = 0;
    }
#endif
}

void setTwitchMode(uint value) {
    isTwitchMode = value;
}

#ifdef ACCELERATOR_CONTROL
bool isWatchVisible() {
    if (accelSampleCount < ACCEL_MAX_SAMPLES) {
    	// can't perform evaluation - due to this ...
    	return true;
    }

    // not visible condition
    for(int i = 0; i<ACCEL_MAX_SAMPLES; i++) {
        if(accelSamples[i].y > 500 ||
           abs(accelSamples[i].x) > 600 ||
           accelSamples[i].y + abs(accelSamples[i].x) > 600 ||
           accelSamples[i].z > 800) {
            //APP_LOG(APP_LOG_LEVEL_DEBUG, "Not visible!");
        	return false;
        }
    }

    return true;
}

static bool evaluateMovement(bool moved, uint treshold) {
    if (accelSampleCount < ACCEL_MAX_SAMPLES) {
    	// can't perform evaluation - due to this ...
    	return false;
    }

    // not visible condition
    for(int i = 1; i<ACCEL_MAX_SAMPLES; i++) {
        if( (moved && (abs(accelSamples[i-1].x - accelSamples[i].x) > treshold ||
                       abs(accelSamples[i-1].y - accelSamples[i].y) > treshold ||
                       abs(accelSamples[i-1].z - accelSamples[i].z) > treshold)) ||
            (!moved && abs(accelSamples[i-1].x - accelSamples[i].x) < treshold &&
                       abs(accelSamples[i-1].y - accelSamples[i].y) < treshold &&
                       abs(accelSamples[i-1].z - accelSamples[i].z) < treshold)) {
            //APP_LOG(APP_LOG_LEVEL_DEBUG, moved ? "Moved!" : "Paused!");
        	return true;
        }
    }

    return false;
}

bool isWatchHeavilyMoved() {
	return evaluateMovement(true, 500);
}

bool isWatchPaused() {
	if (!isWatchVisible()) {
		pausedCounter = 0;
	}

	if(evaluateMovement(false, 30)) {
		if (pausedCounter<14) {
			pausedCounter++;
		}
	}
	else if (pausedCounter>0) {
		pausedCounter--;
	}
    //APP_LOG(APP_LOG_LEVEL_DEBUG, "Paused counter: %d", pausedCounter);

	return (pausedCounter>12);
}

/**
 * gesture recognition
 */

static void prepareAccelSamples() {
	if (accelSampleCount == 0) {
		// reset array
		memset(accelSamples, 0x0, sizeof(accelSamples));
	}
	else if (accelSampleCount == ACCEL_MAX_SAMPLES) {
		// scroll samples
		for(int i = 1; i < ACCEL_MAX_SAMPLES; i++) {
			accelSamples[i-1] = accelSamples[i];
		}
	}

	if (accelSampleCount < ACCEL_MAX_SAMPLES) {
		// fill array
		accelSampleCount++;
	}
}

static void analyseGesture() {
    if (controllerMode != 1 ||
    	accelSampleCount < ACCEL_MAX_SAMPLES) {
        // nothing remains to do
        return;
    }

    // determine y- and z-deltas (for later rotate wrist condition)
    int yDelta[ACCEL_MAX_SAMPLES-1];
    for(int i = 1; i<ACCEL_MAX_SAMPLES; i++) {
        yDelta[i-1] = accelSamples[i].y - accelSamples[0].y;
    }

    int zDelta[ACCEL_MAX_SAMPLES-1];
    for(int i = 1; i<ACCEL_MAX_SAMPLES; i++) {
        zDelta[i-1] = accelSamples[i].z - accelSamples[0].z;
    }

    if (abs(accelSamples[0].x) < 250 && abs(accelSamples[1].x) < 250 && abs(accelSamples[0].z + 900) < 300) {
        // y-axis twitch condition
        if (isTwitchMode &&
        	// twitch condition
        	abs(accelSamples[4].x) < 250 &&
            abs(yDelta[0]) < 300 && abs(yDelta[1]) + abs(yDelta[2]) > 700 && abs(yDelta[3]) < 300 &&
            abs(accelSamples[1].z + 900) < 300 && abs(accelSamples[4].z + 900) < 400) {
            // reset array
            accelSampleCount = 0;

            watchCallbacks->detectedTwitch();
        }
        // rotate wrist condition
        else if (accelSamples[0].y < 400 && (yDelta[0] > 600 || yDelta[1] > 600) && ((yDelta[2] > 600 && accelSamples[4].y < 400) || accelSamples[3].y < 400) &&
                                            (zDelta[0] > 400 || zDelta[1] > 400) && ((zDelta[2] > 400 && accelSamples[4].z < -400) || accelSamples[3].z < -400)) {
            // reset array
            accelSampleCount = 0;

            watchCallbacks->detectedTurn();
        }
    }
}

/**
 * HDTimer interface methods
 */

static bool recorderCallback() {
	prepareAccelSamples();

	// record acceleration values
	AccelData *accel = &accelSamples[accelSampleCount - 1];
	accel_service_peek(accel);
	//APP_LOG(APP_LOG_LEVEL_DEBUG, "%d: accel : %d, %d, %d ts: %lu", accelSampleCount, accel->x, accel->y, accel->z, (uint32_t) accel->timestamp);

	// workaround: accelerator stopped working :(
	if (accelSampleCount > 1 && accel->timestamp == accelSamples[accelSampleCount - 2].timestamp) {
		accel_data_service_unsubscribe();
		accel_data_service_subscribe(0, NULL);
	}

	analyseGesture();

    return true;
}
#endif

static bool timerCallback() {
	if (controllerMode == 0) {
		watchCallbacks->timer();
    }

    return true;
}

/**
 * start/ stop watchcontroller
 */

void startWatchController() {
#ifdef ACCELERATOR_CONTROL
    reinitializeTimer(&recorderTimer, recorderTimer.timeout_ms);
#endif
    reinitializeTimer(&timer, timer.timeout_ms);
}

void stopWatchController() {
    finalizeTimer(&timer);
#ifdef ACCELERATOR_CONTROL
    finalizeTimer(&recorderTimer);
#endif
}

/**
 * Initialize/ finalize watchcontroller
 */

void initializeWatchController(WatchControllerCallbacks *callbacks) {
    watchCallbacks = callbacks;

    // Initial timers
#ifdef ACCELERATOR_CONTROL
    recorderTimer.timeout_ms = ACCEL_STEP_MS;
    recorderTimer.callback   = &recorderCallback;
#endif

    setTimerDelay(60); // 60 secs
    timer.callback    = &timerCallback;

    // Subscribe handlers
	accel_data_service_subscribe(0, NULL);
	accel_tap_service_subscribe(tap_handler);
}

void finalizedWatchController() {
    // Unsubscribe handlers
	accel_tap_service_unsubscribe();
	accel_data_service_unsubscribe();
}
