/*
 * calendarinfopanel.c
 *
 *  Created on: 23.07.2014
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

#include "calendarinfopanel.h"



#define PUBLICHOLIDAYSTABLE_ROWCOUNT     3

// define panel layout/ widget positions
#define PUBLICHOLIDAYS_DATE_CELL   			((TableCellSize) { 0                  ,     WATCH_WIDTH / 5 + 5})
#define PUBLICHOLIDAYS_NAME_CELL   			((TableCellSize) { WATCH_WIDTH / 5 + 2, 4 * WATCH_WIDTH / 5 - 2})



// UI elements
static Layer *layer = NULL;
static InfoPanelVisibility *visibility;

// Define switch timer
static HDTimer switchTimer;

// public holiday array
static HDTable *table;
// flag indicates if public holiday names are shown
static bool isPublicHolidayNameShown = false;

static int publicHolidayDateInCurrentMonth[PUBLICHOLIDAYSTABLE_ROWCOUNT];



/**
 * Set data methods
 */

void addPublicHoliday(uint index, int day, const char* name) {
	if (index == 0) {
		// new data
		cleanupCalendar(0);
	}

    if (table->numValues == PUBLICHOLIDAYSTABLE_ROWCOUNT ||
        index >= PUBLICHOLIDAYSTABLE_ROWCOUNT ||
        day <= 0 || strlen(name) == 0) {
    	// nothing remains to do
        return;
    }

    publicHolidayDateInCurrentMonth[index] = day;

	xsprintf(((SmallColumn*) table->column[0])->cell[index], "%d.%d.", day, getCurrentTime()->tm_mon + 1);
	STRLCPY(((LongColumn*) table->column[1])->cell[index], name);
	table->numValues++;

    // layer update is triggered in infopanellayer.c (setGotData)
}

void setDateSwitchDelay(uint value) {
	switchTimer.timeout_ms = value * 1000;
}

/**
 * Standard InfoPanel interface methods
 */

void cleanupCalendar(uint mode) {
	table->numValues = 0;
}

/**
 * Draw InfoPanel interface methods
 */

static bool isPublicHoliday(int value) {
	for (uint i=0;i < table->numValues; i++) {
		if(publicHolidayDateInCurrentMonth[i] == value) {
			return true;
		}
	}

	return false;
}

static void innerDrawCalendar(GContext *ctx, Date date, GFont font, const int yPadding, const int rowHight, int yHight) {
	int calendarHight = drawCalendar(ctx, date, true, font, yPadding, rowHight, 0, isPublicHolidayNameShown ? 4 - table->numValues : 4, &isPublicHoliday);

	if (isPublicHolidayNameShown) {
		for(uint i=0; i<table->numValues; i++) {
			drawTableRow(ctx, i, calendarHight + yHight + yPadding - 10, 0, yHight, table);
		}
	}
}

void drawCalendarInfoPanel(GContext *ctx, bool unobstructed) {
    struct tm *currentTime = getCurrentTime();
    Date date = Date(currentTime->tm_wday, currentTime->tm_mday, currentTime->tm_mon, 1900 + currentTime->tm_year);

	if (unobstructed && visibility->isAdditionalShown && visibility->isLayerShown) {
#ifdef PBL_PLATFORM_EMERY
		innerDrawCalendar(ctx, date, getFontMedium(true), 5, 23, 17);
#else
		innerDrawCalendar(ctx, date, getFontMedium(true), 0, 17, 13);
#endif
	}
	else if (unobstructed && visibility->isLayerShown) {
#ifdef PBL_PLATFORM_EMERY
		innerDrawCalendar(ctx, date, getFontTiny(true), ADDITIONAL_CONTENT_HEIGHT + 2, 18, 16);
	}
	else if (!unobstructed && visibility->isLayerShown) {
		drawCalendar(ctx, date, false, getFontTiny(true), ADDITIONAL_CONTENT_HEIGHT + 2, 16, 0, 1, &isPublicHoliday);
#else
		innerDrawCalendar(ctx, date, getFontTiny(true), ADDITIONAL_CONTENT_HEIGHT + 2, 12, 11);
#endif
	}
	else if (visibility->isAdditionalShown) {
#ifdef PBL_PLATFORM_EMERY
		drawCalendar(ctx, date, false, getFontTiny(true), -2, 16, 0, unobstructed ? 1 : 3, &isPublicHoliday);
#else
		drawCalendar(ctx, date, false, getFontTiny(true), -1, 12, 0, unobstructed ? 1 : 2, &isPublicHoliday);
#endif
	}
}

/**
 * HDTimer interface methods
 */

static bool switchInfo() {
	if (table->numValues > 0 && visibility->isLayerShown) {
		// switch state
		isPublicHolidayNameShown = !isPublicHolidayNameShown;

		markLayerDirty(layer);
	}

	return true;
}

/**
 * Create/Destroy InfoPanel interface methods
 */

void createCalendarInfoPanel(Layer *infoPanelLayer, InfoPanelVisibility *infoPanelVisibility) {
	// initialize local data structures
    setDateSwitchDelay(20);
	switchTimer.callback 	= &switchInfo;

	table = (HDTable *) saveMalloc(sizeof(HDTable) + sizeof(void *) * 2);
	table->numColumns	= 2;
	table->numValues	= 0;

	SmallColumn *dateColumn = (SmallColumn *) saveMalloc(sizeof(SmallColumn) + sizeof(char[PUBLICHOLIDAYSTABLE_ROWCOUNT][SMALL_CELLTEXT_LENGTH]));
	table->cellType[0]      = SMALL_CELL;
	table->column[0]        = dateColumn;

	dateColumn->format.font      = getFontTiny(false);
	dateColumn->format.alignment = GTextAlignmentLeft;
	dateColumn->format.size      = PUBLICHOLIDAYS_DATE_CELL;

	LongColumn *nameColumn = (LongColumn *) saveMalloc(sizeof(LongColumn) + sizeof(char[PUBLICHOLIDAYSTABLE_ROWCOUNT][LONG_CELLTEXT_LENGTH]));
	table->cellType[1]     = LONG_CELL;
	table->column[1]       = nameColumn;

	nameColumn->format.font      = getFontTiny(false);
	nameColumn->format.alignment = GTextAlignmentLeft;
	nameColumn->format.size      = PUBLICHOLIDAYS_NAME_CELL;

    // initialize assigned layer
    layer      = infoPanelLayer;
    visibility = infoPanelVisibility;
}

void prepareShowCalendarInfoPanel(uint mode, bool isLayerShown) {
	if (isLayerShown) {
		// start timer
		reinitializeTimer(&switchTimer, switchTimer.timeout_ms);
	}
}

void destroyCalendarInfoPanel() {
	// stop timer
	finalizeTimer(&switchTimer);

	// cleanup local data structures
	destroyTable(table);
}
