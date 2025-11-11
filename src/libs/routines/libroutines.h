/*
 * libroutines.h
 *
 *  Created on: 15.09.2014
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

#pragma once

#include <pebble.h>
#include "features.inc"


#include "controls/fontfactory.h"

#include "libs/routines/stringroutines.h"



#define UNIT_LENGTH	     6

#define Date(vWDay, vMDay, vMonth, vYear) ((Date){ .wday = vWDay, .mday = vMDay, .month = vMonth, .year = vYear})



typedef struct {
    int wday;
    int mday;
    int month;
    int year;
} Date;

typedef struct {
	//uint ID;
	uint32_t timeout_ms;
	AppTimer* timer;
	void* data; // passed data to callback method
	bool (*callback)(void*);
} HDTimer;



/**
 * Set/ get methods to configure calendar
 */

void setCalSundayMode(uint value);

bool isCalSundayMode();

/**
 * Special malloc
 */

void* saveMalloc(size_t size);

/**
 * Timer stuff
 */

void finalizeTimer(HDTimer *timer);

void reinitializeTimer(HDTimer *timer, uint32_t timeout_ms);

/**
 * Calendar methods
 */

struct tm * getCurrentTime();

// How many days are/were in the month
int getDaysInMonth(int month, int year);

int getDaysUntilYearBefore(int year);

int getFirstDayOfMonth(int month, int year);

int getDaysInCalendar(int month, int year);

int getCW(struct tm *tick_time);

/**
 * Unit methods
 */

char* getMeasuringUnitPrefix(const int powerOfTen);

void scaleValue(long *value, int *powerOfTen, uint digits);

void getValueUnitString(char *text, int size, char *template, long value, int powerOfTen, uint digits, char *unit);
