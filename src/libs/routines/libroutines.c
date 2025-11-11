/*
 * libroutines.c
 *
 *  Created on: 14.09.2014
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

#include "libroutines.h"



// flag indicates if sunday is first day of calendar
static bool isSundayMode = false;



/**
 * Set/ get methods to configure calendar
 */

void setCalSundayMode(uint value) {
	isSundayMode = value;
}

bool isCalSundayMode() {
	return isSundayMode;
}

/**
 * Special malloc
 */

void* saveMalloc(size_t size) {
    return malloc(size);
}

/**
 * Timer stuff
 */

void finalizeTimer(HDTimer *timer) {
	if (timer->timer) {
		//APP_LOG(APP_LOG_LEVEL_DEBUG, "%d: Before cancel", timer->ID);
		app_timer_cancel(timer->timer);
		//APP_LOG(APP_LOG_LEVEL_DEBUG, "%d: Behind cancel", timer->ID);
		timer->timer = NULL;
	}
}

static void timerCallback(void* data) {
	HDTimer *timer = (HDTimer*) data;

	timer->timer = NULL;
	if (timer->callback(timer->data)) {
		reinitializeTimer(timer, timer->timeout_ms);
	}
}

void reinitializeTimer(HDTimer *timer, uint32_t timeout_ms) {
	finalizeTimer(timer);

	if (timeout_ms > 0) {
		timer->timer = app_timer_register(timeout_ms, timerCallback, timer);
	}
}

/**
 * Calendar methods
 */

struct tm * getCurrentTime() {
	time_t now = time(NULL);
	return localtime(&now);
}

// How many days are/were in the month
int getDaysInMonth(int month, int year) {
    month++; // passed month are in range 0..11

    // April, June, September and November have 30 Days
    if(month == 4 || month == 6 || month == 9 || month == 11) {
		return 30;
    }
    // Deal with Feburary & Leap years
    else if(month == 2){
        if(year%400==0)
            return 29;
        else if(year%100==0)
            return 28;
        else if(year%4==0)
            return 29;
        else
            return 28;
    }

    // Most months have 31 days
    return 31;
}

int getDaysUntilYearBefore(int year) {
    year--; // take year before
	return year * 365 +     // days until year 0
	       (int) year/4 -   // add leap year days
	       (int) year/100 + // subtract wrong leap days
	       (int) year/400;  // add special leap year days
}

int getFirstDayOfMonth(int month, int year) {
	int firstDay = getDaysUntilYearBefore(year);

	for(int i = 0; i < month; i++) {
		firstDay += getDaysInMonth(i, year);
	}

	if (isSundayMode) {
	    firstDay++;
	}

	return firstDay % 7;
}

int getDaysInCalendar(int month, int year) {
	int days = getDaysUntilYearBefore(year) % 7;

	for(int i = 0; i < month; i++) {
		days += getDaysInMonth(i, year);
	}

	if (isSundayMode) {
		days++;
	}

	return days;
}

int getCW(struct tm *tick_time) {
	int CW 	= (getDaysInCalendar(tick_time->tm_mon, 1900 + tick_time->tm_year) + tick_time->tm_mday - 1) / 7;

	// see ISO 8601 respectively EN28601
	int remainingDecemberDays = getDaysInCalendar(0, 1900 + tick_time->tm_year);
	if (remainingDecemberDays < 4 /* Thursday is part of first week */) {
		CW++;
	}
	else if (CW == 0) {
		// first week in case Thursday isn't part of first week
		CW 	= (getDaysInCalendar(11, 1899 + tick_time->tm_year) + 30) / 7;
		CW++; // get CW of year before
	}

	return CW;
}

/**
 * Unit methods
 */

static int getNumberOfDigits(uint value) {
   if ( value < 10 ) {
      return 1;
   }
   else if ( value < 100 ) {
      return 2;
   }
   else if ( value < 1000 ) {
      return 3;
   }
   else if ( value < 10000 ) {
      return 4;
   }
   else if ( value < 10000 ) {
      return 4;
   }
   else if ( value < 100000 ) {
      return 5;
   }
   else if ( value < 1000000 ) {
      return 6;
   }
   else if ( value < 10000000 ) {
      return 7;
   }

   return -1;
}

char* getMeasuringUnitPrefix(const int powerOfTen) {
    switch (powerOfTen) {
    	case -3:    return "m";
    	case -2:    return "c";
    	case -1:    return "d";

    	case 0:     return "";

        case 1:     return "da";
        case 2:     return "h";
        case 3:     return "k";

        case 6:     return "M";
        case 9:     return "G";
        case 12:    return "T";
    }

    return "E";
}

// Note: parameter digits must be greater than 2 otherwise nothing will happen
void scaleValue(long *value, int *powerOfTen, uint digits) {
	int count = 0;

	while (getNumberOfDigits(*value) > (int) digits && (int) digits > (count = (*powerOfTen < 3 ? 1 : 3)) ) {
		// Note: to understand (*powerOfTen < 3 ? 1 : 3); see getMeasuringUnitPrefix()
		for(int i=0; i<count; i++) {
			*value = ( *value + 5 /*round value*/) / 10;
			(*powerOfTen)++;
		}
	}
}

// Note: parameter digits must be greater than 2 otherwise nothing will happen
void getValueUnitString(char *text, int size, char *template, long value, int powerOfTen, uint digits, char *unit) {
	char unitText[UNIT_LENGTH + 2];

    scaleValue(&value, &powerOfTen, digits);

	xsprintf(unitText, "%s%s", getMeasuringUnitPrefix(powerOfTen), unit);

	snprintf(text, size, template, value, unitText);
}
