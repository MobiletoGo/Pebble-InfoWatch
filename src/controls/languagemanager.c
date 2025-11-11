/*
 * languagemanager.c
 *
 *  Created on: 10.06.2014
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

#include "main.h"

#include "languagemanager.h"



// news data array
#define BUFFER_LENGTH 280 // longest file is dummynews2.txt (276 bytes)

#define TOKENS 1

#define MAX_TOKENNAME 8
#define MAX_MONTHNAME 16
#define MAX_DAYNAME 13
#ifdef SHORT_DAYNAME
	#define MAX_SHORTDAYNAME 4
#endif



// data
static uint languageID = 4; // currently selected language

static StringBuffer stringBuffer;
static char buffer[BUFFER_LENGTH];

static char tokenNames[TOKENS][MAX_TOKENNAME];
static char monthNames[12][MAX_MONTHNAME];
static char dayNames[7][MAX_DAYNAME];
#ifdef SHORT_DAYNAME
static char shortDayNames[7][MAX_SHORTDAYNAME];
#endif



/**
 * Method to map resource IDs
 */

static uint32_t getResourceID(const int resourceID) {
    switch (resourceID) {
        case 0:     return RESOURCE_ID_LANGUAGE0;
        case 1:     return RESOURCE_ID_LANGUAGE1;
        case 2:     return RESOURCE_ID_LANGUAGE2;
        case 3:     return RESOURCE_ID_LANGUAGE3;
        case 4:     return RESOURCE_ID_LANGUAGE4;
        case 5:     return RESOURCE_ID_LANGUAGE5;
        case 6:     return RESOURCE_ID_LANGUAGE6;
        case 7:     return RESOURCE_ID_LANGUAGE7;
        case 8:     return RESOURCE_ID_LANGUAGE8;
        case 9:     return RESOURCE_ID_LANGUAGE9;
        case 10:    return RESOURCE_ID_LANGUAGE10;
        case 11:    return RESOURCE_ID_LANGUAGE11;
        case 12:    return RESOURCE_ID_LANGUAGE12;
        case 13:    return RESOURCE_ID_LANGUAGE13;
        case 14:    return RESOURCE_ID_LANGUAGE14;
        case 15:    return RESOURCE_ID_LANGUAGE15;
        case 16:    return RESOURCE_ID_LANGUAGE16;
        case 17:    return RESOURCE_ID_LANGUAGE17;
        case 18:    return RESOURCE_ID_LANGUAGE18; // russian

        case 100:   return RESOURCE_ID_DUMMYNEWS1;
        case 101:   return RESOURCE_ID_DUMMYNEWS2;
    }

    return getResourceID(4); // default
}

/**
 * Method to parse resource txt files
 * e.g. files of long strings composed of tokens delimed by |
 */

const char* getNextToken(const int resourceID, const char* defaultValue) {
    if(resourceID > -1) {
        // load resource file
        resource_load(resource_get_handle(getResourceID(resourceID)), (uint8_t*) buffer, BUFFER_LENGTH);
        stringBuffer.buffer = buffer;
    }

    return getNextTokenFromBuffer(&stringBuffer, defaultValue);
}

/**
 * Set/Get data methods
 */

void setLanguage(uint value) {
    if (languageID == value) {
        // nothing remains to do
        return;
    }

    dictinary_init(value);

    // trigger repaint
    repaintAppWindow();
}

bool isRussian() {
	return languageID == 18;
}

const char* getTokenName(uint index) {
    return tokenNames[index%TOKENS];
}

const char* getMonthName(uint index) {
    return monthNames[index%12];
}

const char* getWeekDayName(uint index) {
    return dayNames[index%7];
}

#ifdef SHORT_DAYNAME
const char* getShortWeekDayName(uint index) {
    return shortDayNames[index%7];
}
#endif

/**
 * Initialize dictionary
 */

void dictinary_init(uint value) {
    languageID = value;

    // init token names
    for(uint i = 0; i<TOKENS; i++) {
        STRLCPY(tokenNames[i], getNextToken(i == 0 ? (int) languageID : -1, ""));
    }
    // init month names
    for(uint i = 0; i<12; i++) {
        STRLCPY(monthNames[i], getNextToken(-1, ""));
    }
    // init long day names
    for(uint i = 0; i<7; i++) {
        STRLCPY(dayNames[i], getNextToken(-1, ""));
    }
#ifdef SHORT_DAYNAME
    // init short day names
    for(uint i = 0; i<7; i++) {
        STRLCPY(shortDayNames[i], getNextToken(-1, ""));
    }
#endif
}

