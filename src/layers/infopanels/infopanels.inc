/*
 * infopanels.inc
 *
 *  Created on: 21.09.2014 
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

#include "layers/infopanels/calendarinfopanel.h"
#include "layers/infopanels/weatherinfopanel.h"
#include "layers/infopanels/stockinfopanel.h"
#include "layers/infopanels/forecastinfopanel.h"
#include "layers/infopanels/newsinfopanel.h"
#include "layers/infopanels/dailystepsinfopanel.h"



// Helper methods
static bool isAlwaysTrue(uint mode) {
	return true;
}

static bool isAlwaysFalse(uint mode) {
	return false;
}

static void doNothing() {
	// nothing to do
}

static void dontPrepareShowInfoPanel(uint mode, bool isLayerShown) {
	// nothing to do
}

static void dontCreateInfoPanel(Layer *parentLayer, InfoPanelVisibility *infoPanelVisibility) {
	// nothing to do
}

// InfoPanel management structure in particular providing standarized callback functions
typedef struct {
    bool isEnabled;
    bool (*isProvider)(uint mode);
} InfoPanelEnabled;

typedef struct {
	uint mode; // use it if you have same InfoPanel but different data option(s)

	// reload data
	uint numTries;
	uint delay;

	// manage InfoPanel visibilities
	InfoPanelVisibility *visibility; // pointer is used to set one InfoPanelVisibility for multi InfoPanels ;)

	// manage InfoPanel usage
	InfoPanelEnabled isInfoPanelEnabled;

	// data interface methods
	void (*cleanup)(uint mode);
	bool (*requestsData)(uint mode);
#ifndef PBL_PLATFORM_APLITE
	bool (*requestsWatchData)(/*no mode for the sake of convenience*/);
#endif
	bool (*hasData)(uint mode);
	bool (*isProvider)(uint mode);

	// draw interface method
	void (*drawInfoPanel)(GContext *ctx, bool unobstructed);

	// lifecycle interface methods
	void (*createInfoPanel)(Layer *parentLayer, InfoPanelVisibility *infoPanelVisibility);
	void (*perpareShowInfoPanel)(uint mode, bool isLayerShown);
	void (*destroyInfoPanel)();
} InfoPanel;



// ********* main configuration

// Available InfoPanels
#define WEATHER_PROVIDER            0
#define NEWS2_PROVIDER              1
#define STOCKS_PROVIDER             2
#define NEWS1_PROVIDER              3
#define FORECAST_PROVIDER           4
#define NEWS0_PROVIDER              5
#define CALENDAR_PROVIDER           6
#ifndef PBL_PLATFORM_APLITE
	#define DAILY_STEPS_PROVIDER    7
#endif


static InfoPanelVisibility weatherVisibility	= { false, false };
static InfoPanelVisibility newsVisibility		= { false, false };
static InfoPanelVisibility stocksVisibility		= { false, false };
static InfoPanelVisibility forecastVisibility	= { false, false };
static InfoPanelVisibility calendarVisibility	= { false, false };
#ifndef PBL_PLATFORM_APLITE
static InfoPanelVisibility dailyStepsVisibility	= { false, false };
#endif

static InfoPanel infoPanels[] =
	{
		{ 	0, //0 weather layer must be first, because app version is shown in the location field

			0,
			13, // default GPS timeout is 10 secs

			&weatherVisibility,
			{ true, &hasWeather },

			&cleanupWeather,
			&isAlwaysTrue,
#ifndef PBL_PLATFORM_APLITE
			&isAlwaysFalse,
#endif
			&hasWeather,
			&hasWeather,

			&drawWeatherInfoPanel,

			&createWeatherInfoPanel,
			&dontPrepareShowInfoPanel,
			&doNothing
		},
		{ 	2, //1

			0,
			8,

			&newsVisibility,
			{ true, &hasNews },

			&cleanupNews,
			&isAlwaysTrue,
#ifndef PBL_PLATFORM_APLITE
			&isAlwaysFalse,
#endif
			&hasNews,
			&hasNews,

			&drawNewsInfoPanel,

			&createNewsInfoPanel,
			&prepareShowNewsInfoPanel,
			&doNothing
		},
		{ 	0, //2

			0,
			6,

			&stocksVisibility,
			{ true, &hasStocks },

			&cleanupStocks,
			&isAlwaysTrue,
#ifndef PBL_PLATFORM_APLITE
			&isAlwaysFalse,
#endif
			&hasStocks,
			&hasStocks,

			&drawStocksInfoPanel,

			&createStockInfoPanel,
			&dontPrepareShowInfoPanel,
			&destroyStockInfoPanel
		},
		{ 	1, //3

			0,
			8,

			&newsVisibility,
			{ true, &hasNews },

			&cleanupNews,
			&isAlwaysTrue,
#ifndef PBL_PLATFORM_APLITE
			&isAlwaysFalse,
#endif
			&hasNews,
			&hasNews,

			&drawNewsInfoPanel,

			&dontCreateInfoPanel,
			&prepareShowNewsInfoPanel,
			&doNothing
		},
		{ 	0, //4

			0,
			13, // default GPS timeout is 10 secs

			&forecastVisibility,
			{ true, &hasForecastGraph },

			&cleanupForecast,
			&isAlwaysTrue,
#ifndef PBL_PLATFORM_APLITE
			&isAlwaysFalse,
#endif
			&hasForecastGraph,
			&hasForecastGraph,

			&drawForecastInfoPanel,

			&createForecastInfoPanel,
			&prepareShowForecastInfoPanel,
			&destroyForecastInfoPanel
		},
		{ 	0, //5

			0,
			8,

			&newsVisibility,
			{ true, &hasNews },

			&cleanupNews,
			&isAlwaysTrue,
#ifndef PBL_PLATFORM_APLITE
			&isAlwaysFalse,
#endif
			&hasNews,
			&hasNews,

			&drawNewsInfoPanel,

			&dontCreateInfoPanel,
			&prepareShowNewsInfoPanel,
			&destroyNewsInfoPanel
		},
		{ 	0, //6

			0,
			4,

			&calendarVisibility,
			{ true, &isAlwaysTrue },

			&cleanupCalendar,
			&isAlwaysTrue,
#ifndef PBL_PLATFORM_APLITE
			&isAlwaysFalse,
#endif
			&isAlwaysTrue,
			&isAlwaysTrue,

			&drawCalendarInfoPanel,

			&createCalendarInfoPanel,
			&prepareShowCalendarInfoPanel,
			&destroyCalendarInfoPanel
		},
#ifndef PBL_PLATFORM_APLITE
		{ 	0, //7

		 	0,
			3,

			&dailyStepsVisibility,
			{ true, &hasDailySteps },

			&cleanupDailySteps,
			&isAlwaysTrue,
			&requestDailySteps,
			&hasDailySteps,
			&isAlwaysFalse, // per default false; gets enabled in setEndtime()
			                // because without bluetooth (provided app configuration) the InfoPanel would be available otherwise

			&drawDailyStepsInfoPanel,

			&createDailyStepsInfoPanel,
			&prepareDailyStepsInfoPanel,
			&destroyDailyStepsInfoPanel
		},
#endif
	};



/**
 * InfoPanel helper methods
 */

static uint getInfoPanelCount() {
	return sizeof(infoPanels)/sizeof(InfoPanel);
}

static bool isProvider(uint index) {
	return infoPanels[index].isProvider(infoPanels[index].mode);
}

static void setInfoPanelEnabled(uint index, bool value) {
    infoPanels[index].isInfoPanelEnabled.isEnabled = value;

    if (value) {
        infoPanels[index].isProvider  = infoPanels[index].isInfoPanelEnabled.isProvider; // enable layer
    }
    else {
        infoPanels[index].isProvider  = &isAlwaysFalse; // disable layer; fixed layer remains enabled
    }
}

static bool isInfoPanelEnabled(uint index) {
	return infoPanels[index].isInfoPanelEnabled.isEnabled;
}

static void setInfoPanelCallbacks(uint index, bool (*isProvider)(uint), bool (*requestsData)(uint), void (*cleanup)(uint)) {
	if (isProvider) {
		infoPanels[index].isProvider   = isProvider;
	}
	if (requestsData) {
		infoPanels[index].requestsData = requestsData;
	}
	if (cleanup) {
		infoPanels[index].cleanup 	   = cleanup;
	}
}
