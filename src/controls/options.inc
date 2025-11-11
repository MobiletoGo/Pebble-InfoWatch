/*
 * options.inc
 *
 *  Created on: 12.06.2014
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

#include "controls/languagemanager.h"

#include "layers/watchlayer.h"
#include "layers/infopanellayer.h"

#include "layers/infopanels/weatherinfopanel.h"
#include "layers/infopanels/stockinfopanel.h"
#include "layers/infopanels/forecastinfopanel.h"
#include "layers/infopanels/newsinfopanel.h"
#include "layers/infopanels/calendarinfopanel.h"
#include "layers/infopanels/dailystepsinfopanel.h"



typedef struct {
    char* defaultValue;

    void (*setValue)(uint value);
} PropertyHandler;



/**
 * Special set property methods
 */

static void setSwitchDelay(uint value) {
    setNewsSwitchDelay(value);
    setForecastSwitchDelay(value / 2);
}

/**
 * App properties management
 */

// default values
// Note: sync this values with PERSISTPROPERTIES_LENGTH!

// Basic Configuration
#define COLOR 				  "0"
#define LANGUAGE 			  "4"   // 4 chars
#define RELOAD 			      "20"  // not persistent

// Service Configuration
#define NOTIFICATIONDELAY 	  "60"
#define VIBRATION 			  "0"
#define FORECASTGRAPH 		  "1"
#define CALENDAR 		      "1"  // 13 chars
#ifndef PBL_PLATFORM_APLITE
	#define DAILYSTEPS 		  "1"  // +2 chars
#endif

// InfoPanel Configuration
#define FIX 		          "2"
#define ACCELERATOR 	      "0"
#define INFOPANELSWITCHDELAY  "60"
#define TWITCH 				  "1"  // 22 chars

// Weather Configuration
#define FORECASTGRAPHCOUNT    "16" // 25 chars

// News Configuration
#define SWITCHDELAY           "20"
#define NEWSPROVIDERCOUNT     "3"  // 30 chars

// Calendar Configuration
#define CALSUNDAYMODE 		  "0"
#define DATESWITCHDELAY       "20" // 35 chars

#ifndef PBL_PLATFORM_APLITE
	// Daily steps Configuration
	#define ACTIVITYMODE      "0"
	#define FEET              "0"
	#define WALKEDDISTANCE    "1"   // +6 chars
#endif

#define ENDTIME               "0"  // not persistent

// presistent properties
#ifndef PBL_PLATFORM_APLITE
	#define PERSISTPROPERTIES_LENGTH    48
#else
	#define PERSISTPROPERTIES_LENGTH    40
#endif

static PropertyHandler properties[] =
	{
			{ VIBRATION, 			&setVibration },
			{ NOTIFICATIONDELAY, 	&setNotificationDelay },
			{ INFOPANELSWITCHDELAY, &setTimerDelay },        // the order of setTimerDelay and setAccelerator is important!
			{ ACCELERATOR, 			&setWatchControllerMode },
			{ CALSUNDAYMODE, 		&setCalSundayMode },
			{ FIX, 					&setFixLayer },
			{ COLOR, 				&setColorScheme },
			{ LANGUAGE, 			&setLanguage },
			{ TWITCH, 				&setTwitchMode },
			{ NEWSPROVIDERCOUNT, 	&setNewsProviderCount }, // must be called before setEndtime()
			{ SWITCHDELAY, 			&setSwitchDelay },
			{ FORECASTGRAPH, 		&setForecastGraph },
			{ FORECASTGRAPHCOUNT, 	&setShownForecastValues },
			{ CALENDAR, 			&setCalendar },
			{ DATESWITCHDELAY, 		&setDateSwitchDelay },
#ifndef PBL_PLATFORM_APLITE
			{ DAILYSTEPS, 			&setDailySteps },
			{ ACTIVITYMODE, 		&setDailyStepActiveMode },
			{ FEET, 				&setWalkedDistanceUnit },
			{ WALKEDDISTANCE,	 	&setWalkedDistance },
#endif
	};

/**
 * Properties helper methods
 */

static uint getPropertyCount() {
	return sizeof(properties)/sizeof(PropertyHandler);
}
