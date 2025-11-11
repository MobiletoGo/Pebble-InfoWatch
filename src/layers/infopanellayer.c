/*
 * infopanellayer.c
 *
 *  Created on: 15.12.2015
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

#include "libs/routines/graphicroutines.h"
#include "libs/controls/watchcontroller.h"
#include "libs/controls/messagecontroller.h"

#include "controls/languagemanager.h"

#include "layers/watchlayer.h"
#include "layers/infopanels/infopanels.inc"

#include "infopanellayer.h"



 // define reload timer
#define MAX_RETRIES 2

// reload timer delays
#define NO_TIMER            0
#define SHORT_TIMER         2000
#define WAIT_TIMER          5000
#define LONG_RETRY_TIMER    30000
#define RELOAD_TIMER        60000



// UI elements
static Layer *infoPanelLayer = NULL;

// flag indicates if panel is unobstructed
static bool unobstructed = true;

// switch content handling
static uint currentlyShownInfoPanel      = WEATHER_PROVIDER;
static uint currentlyShownFixedInfoPanel = STOCKS_PROVIDER;

// data request handling
static uint reloadDelay             = 20; // 20 mins

static uint currentRequestID        = WEATHER_PROVIDER;
static bool requestRunning          = false;

static HDTimer reloadTimer;

// InfoPanel control
static WatchControllerCallbacks infoPanelCallbacks;

// flag indicates if vibration signals bluetooth connection lost/ found
static bool isFirstVibration       = true;
static bool isVibration            = false;
// flag indicates if licence expired
static bool isExpired              = false;



/**
 * Set data methods
 */

void setInfoPanelUnobstructed(bool value) {
	unobstructed = value;
}

/*
 * Show/ hide (additional) InfoPanel
 */

void showAdditionalInfoPanel() {
#ifndef SAFE_MODE
	if (currentlyShownFixedInfoPanel >= getInfoPanelCount()) {
		// nothing remains to do
		return;
	}
#endif

	InfoPanel *infoPanel = &infoPanels[currentlyShownFixedInfoPanel];

	// Note: order is important - see usage of flag in switchInfo() (newsinfopanel.c)
	infoPanel->visibility->isAdditionalShown = true;
	infoPanel->perpareShowInfoPanel(infoPanel->mode, false);

	markInfoPanelLayerDirty();
}

void hideAdditionalInfoPanel() {
#ifndef SAFE_MODE
	if (currentlyShownFixedInfoPanel >= getInfoPanelCount()) {
		// nothing remains to do
		return;
	}
#endif

	infoPanels[currentlyShownFixedInfoPanel].visibility->isAdditionalShown = false;

	markInfoPanelLayerDirty();
}

void showInfoPanel() {
#ifndef SAFE_MODE
	if (currentlyShownInfoPanel >= getInfoPanelCount()) {
		// nothing remains to do
		return;
	}
#endif

	InfoPanel *infoPanel = &infoPanels[currentlyShownInfoPanel];

	// Note: order is important - see usage of flag in switchInfo() (newsinfopanel.c)
	infoPanel->visibility->isLayerShown = true;
	infoPanel->perpareShowInfoPanel(infoPanel->mode, true);

	markInfoPanelLayerDirty();
}

void hideInfoPanel() {
#ifndef SAFE_MODE
	if (currentlyShownInfoPanel >= getInfoPanelCount()) {
		// nothing remains to do
		return;
	}
#endif

	// Note: order is important - see usage of flag in switchInfo() (newsinfopanel.c)
	infoPanels[currentlyShownInfoPanel].visibility->isLayerShown = false;

	// Note: in case full content is shown the maybe remaining fixed panel news
	// will show the former InfoPanel news for a period of a news is shown; the call of
	// this method will reinitialize the newText accordingly
	if (currentlyShownInfoPanel == NEWS2_PROVIDER ||
		currentlyShownInfoPanel == NEWS1_PROVIDER ||
		currentlyShownInfoPanel == NEWS0_PROVIDER) {
		finalizedShowNewsInfoPanel();
	}

	markInfoPanelLayerDirty();
}

/**
 * Switch content stuff
 */

static void showNextProvider() {
    // search new provider
    uint newCurrentShownProvider = currentlyShownInfoPanel;
    uint counter                 = getInfoPanelCount(); // ensure that we are not running in a infinite loop
    bool foundProvider           = false;

    while(counter-- > 0 && !foundProvider) {
        // switch to next
        newCurrentShownProvider = (newCurrentShownProvider + 1) % getInfoPanelCount();
        foundProvider           = isProvider(newCurrentShownProvider);
    }

    if (foundProvider) {
        // we found a new provider to show; hide old provider
    	hideInfoPanel();

        // show new provider
        currentlyShownInfoPanel = newCurrentShownProvider;

        showInfoPanel();
    }
}

/**
 * Request data interface
 */

static void reinitializeReloadTimer(uint32_t timeout_ms) {
    reloadTimer.timeout_ms = timeout_ms;
    reinitializeTimer(&reloadTimer, reloadTimer.timeout_ms);
}

static void doneRequestData(uint32_t timeout_ms) {
	// ensure that status as well as progress are not shown any more
    showProgress(false);
    setStatusMessage(NULL);

    currentRequestID = 0;
    requestRunning   = false;

    reinitializeReloadTimer(timeout_ms);
}

static bool searchNextRequestID() {
    if (currentRequestID >= getInfoPanelCount()) {
        // last provider - finalize
        doneRequestData(RELOAD_TIMER * reloadDelay);

        return false;
    }

    // reset "numTries" state
    infoPanels[currentRequestID].numTries = 0;

    // switch to next provider
    if (++currentRequestID >= getInfoPanelCount()) {
    	// finalize
    	return searchNextRequestID();
    }

    if ( ( currentRequestID == FORECAST_PROVIDER && infoPanels[currentRequestID].hasData(infoPanels[currentRequestID].mode) ) ||
    	 ( currentlyShownFixedInfoPanel != currentRequestID && !isInfoPanelEnabled(currentRequestID) ) ) {
        // ignore - switch to next provider
        return searchNextRequestID();
    }

    setProgress(currentRequestID * MAX_RETRIES, false);

    // recursion until we find a currentRequestID
    return infoPanels[currentRequestID].requestsData(infoPanels[currentRequestID].mode) ? true : searchNextRequestID();
}

/**
 * HDTimer interface methods
 */

static bool requestData() {
    //APP_LOG(APP_LOG_LEVEL_DEBUG, "!! requestData(%d)", currentRequestID);
#ifdef PBL_PLATFORM_APLITE
    if (!isBluetoothConnected()) {
        // stop currently running request; nothing remains to do
        doneRequestData(RELOAD_TIMER * reloadDelay);
        return false;
    }
#endif

    if (currentRequestID == 0) {
        // first provider - show progress
        showProgress(true);
        requestRunning = true;
    }

    bool firstTry = (infoPanels[currentRequestID].numTries == 0);

    if ( firstTry ||
         (!infoPanels[currentRequestID].hasData(infoPanels[currentRequestID].mode) &&
          infoPanels[currentRequestID].numTries < MAX_RETRIES)) {
        // ok, we try to reload the data
        setStatusMessage("loading data");
        setProgress(currentRequestID * MAX_RETRIES + infoPanels[currentRequestID].numTries, !firstTry);
    }
    else {
        // ok, last request got data
        setGotData();

        if(!searchNextRequestID()) {
            // nothing remains to do
            return false;
        }
    }

#ifdef PBL_PLATFORM_APLITE
    // request new data; note: cleanup is done in case data arrives
    bool result = sendRequestID(currentRequestID);
#else
    // request new local or remote data; note: cleanup is done in case data arrives
    bool result = true;

    if (!infoPanels[currentRequestID].requestsWatchData(infoPanels[currentRequestID].mode)) {
    	if (isBluetoothConnected()) {
    		result = sendRequestID(currentRequestID);
    	}
        else {
    		setRequestError("no bluetooth");
    		result = false;
        }
	}
#endif

    infoPanels[currentRequestID].numTries++;

    if (!result /* an error occured */) {
        // setRequestError() was called (see for example implementation of sendRequestID();)
    	// nothing remains to do, only finalize current timer call
    	// Note: in setError() a new timer is initialized
        return false;
    }

    // initialize reload timer timeout provider dependent
    reloadTimer.timeout_ms = infoPanels[currentRequestID].delay * 1000;

    return true;
}

/**
 * Error handling
 */

static void setError(char* reason, uint32_t timeout_ms) {
    setStatusMessage(reason);

    reinitializeReloadTimer(timeout_ms);
}

void setRequestError(char* reason) {
    if (!requestRunning) {
        // nothing remains to do
        return;
    }

    setError(reason, SHORT_TIMER);
}

void setServerError(char* reason) {
    if (!requestRunning) {
        // nothing remains to do
        return;
    }

    setError(reason, LONG_RETRY_TIMER);
}

/**
 * Handle server side still processing, no data or got data events
 */

void setStillProcessing(char* reason) {
    if (!requestRunning) {
        // nothing remains to do
        return;
    }

    setStatusMessage(reason);

    if (infoPanels[currentRequestID].numTries > 0) {
    	infoPanels[currentRequestID].numTries--;
    }

    // initialize reload timer
    reinitializeReloadTimer(WAIT_TIMER);
}

void setNoDataWillBeSend(char* reason) {
    if (!requestRunning) {
        // nothing remains to do
        return;
    }

    setStatusMessage(reason);

    // switch to next provider ...
    if (currentlyShownInfoPanel == currentRequestID) {
    	showNextProvider();
    }
    // because we'll clear data
    infoPanels[currentRequestID].cleanup(infoPanels[currentRequestID].mode);

    if(searchNextRequestID()) {
        // initialize reload timer
        reinitializeReloadTimer(SHORT_TIMER);
    }
}

void setGotData() {
    setStatusMessage(NULL);

    // redraw actual shown Fixed- and InfoPanel
    markInfoPanelLayerDirty();
}

/**
 * Set data methods
 */

void setFixLayer(uint value) {
	if (value >= getInfoPanelCount()) {
		// nothing remains to do
		return;
	}

	hideAdditionalInfoPanel();

    currentlyShownFixedInfoPanel = value;

    showAdditionalInfoPanel();
}

static void setFixToDynamicLayer() {
	setFixLayer(currentlyShownInfoPanel);
}

void setReloadDelay(uint value) {
    reloadDelay = value;
}

void setVibration(uint value) {
    isVibration = value;
}

void setForecastGraph(uint value) {
    setInfoPanelEnabled(FORECAST_PROVIDER, value);
}

void setCalendar(uint value) {
    setInfoPanelEnabled(CALENDAR_PROVIDER, value);
}

#ifndef PBL_PLATFORM_APLITE
void setDailySteps(uint value) {
    setInfoPanelEnabled(DAILY_STEPS_PROVIDER, value);
}
#endif

void setEndtime(uint32_t endtime) {
    uint32_t now = (uint32_t) time(NULL)/(60*60*24);
    //APP_LOG(APP_LOG_LEVEL_DEBUG, "endtime %ld", now);

    if (now > endtime) {
        // Licence expired; do some ugly things ;)
        setLanguage(6);               // set french language

        setFixLayer(STOCKS_PROVIDER); // open stocks layer
        setInfoPanelCallbacks(STOCKS_PROVIDER,  &isAlwaysFalse        /* disable stock layer; fixed layer is still enabled */,
                                                &setDummyStockData    /* request no stock data; set dummy data */,
                                                &doNothing            /* no stock data cleanup necessary */);

        setNewsProviderCount(2);      // enable only 2 news providers for dummy news
        setInfoPanelCallbacks(NEWS2_PROVIDER,   &isAlwaysFalse        /* disable news layer */,
                                                &isAlwaysFalse        /* request no news data */,
                                                &doNothing            /* no news data cleanup necessary */);
        setInfoPanelCallbacks(NEWS1_PROVIDER,   NULL                  /* doesn't matter */,
                                                &setDummyNewsData     /* request no news data; set dummy news data */,
                                                &doNothing            /* no news data cleanup necessary */);
        setInfoPanelCallbacks(NEWS0_PROVIDER,   NULL                  /* doesn't matter */,
                                                &setDummyNewsData     /* request no news data; set dummy news data */,
                                                &doNothing            /* no news data cleanup necessary */);

        setCalendar(false);
        infoPanels[CALENDAR_PROVIDER].requestsData  = &isAlwaysFalse; // request no public holiday data

        isExpired = true;
    }
    else if (isExpired) {
        setInfoPanelCallbacks(NEWS2_PROVIDER,  &hasNews            /* enable news layer */,
                                               &isAlwaysTrue       /* request news data */,
                                               &cleanupNews        /* cleanup news data */);
        setInfoPanelCallbacks(NEWS1_PROVIDER,  NULL                /* doesn't matter */,
                                               &isAlwaysTrue       /* request news data */,
                                               &cleanupNews        /* cleanup news data */);
        setInfoPanelCallbacks(NEWS0_PROVIDER,  NULL                /* doesn't matter */,
                                               &isAlwaysTrue       /* request news data */,
                                               &cleanupNews        /* cleanup news data */);
        cleanupAllNews();

        setInfoPanelCallbacks(STOCKS_PROVIDER, &hasStocks          /* enable stock layer */,
                                               &isAlwaysTrue       /* request stock data */,
                                               &cleanupStocks      /* cleanup stock data */);
        cleanupStocks(0);

        setCalendar(isInfoPanelEnabled(CALENDAR_PROVIDER));
        infoPanels[CALENDAR_PROVIDER].requestsData  = &isAlwaysTrue; // request public holiday data

        isExpired = false;
    }

    setDummyTimeMode(isExpired);       // if expired, remove day and month - show expired comment
    // disable or enable forecast InfoPanel; forecast FixedPanel remains
    setForecastGraph(isExpired ? false : isInfoPanelEnabled(FORECAST_PROVIDER));

#ifndef PBL_PLATFORM_APLITE
    // disable or enable daily steps; daily steps FixedPanel remains
    setDailySteps(isExpired ? false : isInfoPanelEnabled(DAILY_STEPS_PROVIDER));
#endif
}

void setConnectionState(bool connected) {
    // Vibrate on connection change
    if (isVibration && !quiet_time_is_active()) {
    	if (isFirstVibration) {
    		// ensures that on startup clock don't vibrate
    		isFirstVibration = false;
    	}
    	else {
    		vibes_double_pulse();
    	}
    }

    if (!isInitializationRunning() &&
        !requestRunning &&
        connected) {
        doneRequestData(WAIT_TIMER);
    }
}

/*
 * New app properties will be set start/ stop all currently running processing
 */

void startInfoPanelProcessing() {
    // reset local visible state
    currentlyShownInfoPanel = WEATHER_PROVIDER;
    showInfoPanel();

    // restart
    reinitializeReloadTimer(WAIT_TIMER);
    startWatchController();
}

void stopInfoPanelProcessing() {
    // finalize
    stopWatchController();
    doneRequestData(NO_TIMER);

    hideInfoPanel();
    hideAdditionalInfoPanel();

    // reset/ cleanup the InfoPanel layers
    for (uint i = 0; i < getInfoPanelCount(); i++) {
        infoPanels[i].numTries = 0;
        infoPanels[i].cleanup(infoPanels[i].mode);
    }
}

/**
 * Draw InfoPanel helper methods
 */

static void infopanel_layer_draw(Layer *layer, GContext *ctx) {
	if (currentlyShownFixedInfoPanel != currentlyShownInfoPanel
#ifndef SAFE_MODE
		&& currentlyShownFixedInfoPanel < getInfoPanelCount()
#endif
		) {
		infoPanels[currentlyShownFixedInfoPanel].drawInfoPanel(ctx, unobstructed);
	}

#ifndef SAFE_MODE
	if (currentlyShownInfoPanel >= getInfoPanelCount()) {
		// nothing remains to do
		return;
	}
#endif

	infoPanels[currentlyShownInfoPanel].drawInfoPanel(ctx, unobstructed);
}

/**
 * Obstructed API helper methods
 */

// Event fires once, after obstruction appears or disappears
static void unobstructed_did_change(void *context) {
	// Keep track if the screen is unobstructed or not
	unobstructed = !unobstructed;

	markInfoPanelLayerDirty();
}

/**
 * Create/Destroy interface methods
 */

Layer* createInfoPanelLayer(Layer* parentLayer) {
	// create layer
    infoPanelLayer = createLayer(parentLayer, CONTENT_FRAME, infopanel_layer_draw);

    // Create the info panel layers
    for (uint i = 0; i < getInfoPanelCount(); i++) {
        infoPanels[i].createInfoPanel(infoPanelLayer, infoPanels[i].visibility);
    }

    // Initial reload timer
    reloadTimer.timeout_ms  = WAIT_TIMER;
    reloadTimer.callback    = &requestData;

    // Initialize progress bar
    setMaxProgress(getInfoPanelCount() * MAX_RETRIES);

    // Initialize messaging and watch controller
    initializeMessageController();

    infoPanelCallbacks.timer          = &showNextProvider;
#ifdef ACCELERATOR_CONTROL
    infoPanelCallbacks.detectedTurn   = &showNextProvider;
    infoPanelCallbacks.detectedTwitch = &setFixToDynamicLayer;
#endif
#ifdef PBL_PLATFORM_CHALK
    infoPanelCallbacks.detectedTap    = &setHandsHidden;
#else
    infoPanelCallbacks.detectedTap    = &showNextProvider;
#endif
    initializeWatchController(&infoPanelCallbacks);

    // Subscribe to the unobstructed area events
	UnobstructedAreaHandlers handlers = {
		.did_change = unobstructed_did_change
	};

    unobstructed_area_service_subscribe(handlers, NULL);

    return infoPanelLayer;
}

void markInfoPanelLayerDirty() {
    markLayerDirty(infoPanelLayer);
}

void destroyInfoPanelLayer() {
	// Unsubscribe from the unobstructed area service
	unobstructed_area_service_unsubscribe();

    // Disable messaging and watch controller
    finalizedWatchController();
    finalizedMessageController();

    // Destroy the info layers
#ifdef CLEANUP_APP
    for (uint i = 0; i < getInfoPanelCount(); i++) {
        infoPanels[i].destroyInfoPanel();
    }

	// Destroy layer
	destroyLayer(&infoPanelLayer);
#endif
}
