/*
 * languagemanager.h
 *
 *  Created on: 27.01.2014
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

#include "libs/routines/libroutines.h"



/**
 * Method to parse resource txt files
 * e.g. files of long strings composed of tokens delimed by |
 */

const char* getNextToken(const int internalResourceID, const char* defaultValue);

/**
 * Set/Get data methods
 */

void setLanguage(uint value);

bool isRussian();

const char* getTokenName(uint index);

const char* getMonthName(uint index);

const char* getWeekDayName(uint index);

#ifdef SHORT_DAYNAME
const char* getShortWeekDayName(uint index);
#endif

/**
 * Initialize dictionary
 */

void dictinary_init(uint value);
