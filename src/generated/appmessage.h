/**
 * appmessage.h
 * 
 * Created on: 27.02.2024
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
 **/

#pragma once

#include "appinfo.h"


// message tuples (outside of any method to prevent buffer overruns)
static Tuple *dateContentTuple = NULL;
static Tuple *indexTuple = NULL;
static Tuple *nodataTuple = NULL;
static Tuple *stockContentTuple = NULL;
static Tuple *selectionIDTuple = NULL;
static Tuple *processingTuple = NULL;
static Tuple *weatherContentTuple = NULL;
static Tuple *settingsContentTuple = NULL;
static Tuple *providerIDTuple = NULL;
static Tuple *errorTuple = NULL;
static Tuple *forecastContentTuple = NULL;
static Tuple *newsContentTuple = NULL;



// method to initialize all message tuples

static void setTuples(DictionaryIterator *iter) {
	dateContentTuple = dict_find(iter, APP_KEY_DATECONTENT);
	indexTuple = dict_find(iter, APP_KEY_INDEX);
	nodataTuple = dict_find(iter, APP_KEY_NODATA);
	stockContentTuple = dict_find(iter, APP_KEY_STOCKCONTENT);
	selectionIDTuple = dict_find(iter, APP_KEY_SELECTIONID);
	processingTuple = dict_find(iter, APP_KEY_PROCESSING);
	weatherContentTuple = dict_find(iter, APP_KEY_WEATHERCONTENT);
	settingsContentTuple = dict_find(iter, APP_KEY_SETTINGSCONTENT);
	providerIDTuple = dict_find(iter, APP_KEY_PROVIDERID);
	errorTuple = dict_find(iter, APP_KEY_ERROR);
	forecastContentTuple = dict_find(iter, APP_KEY_FORECASTCONTENT);
	newsContentTuple = dict_find(iter, APP_KEY_NEWSCONTENT);
}
