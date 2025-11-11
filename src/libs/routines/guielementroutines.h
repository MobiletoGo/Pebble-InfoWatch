/*
 * guielementroutines.h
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

#pragma once

#include "libs/routines/graphicroutines.h"



#define TABLE_MAX_COLUMNS 3 // currently max 3 columns are supported

#define SMALL_CELLTEXT_LENGTH    8
#define MIDDLE_CELLTEXT_LENGTH  12

#ifndef PBL_PLATFORM_APLITE
	#define LONG_CELLTEXT_LENGTH    40
#else
	#define LONG_CELLTEXT_LENGTH    20
#endif

typedef struct {
	int xPosition;
	int yLength;
} TableCellSize;

typedef struct {
	GFont font;
	GTextAlignment alignment;
	TableCellSize size;
} TableCellFormat;

enum CellType {
	SMALL_CELL,
	MIDDLE_CELL,
	LONG_CELL
};

typedef struct {
    TableCellFormat format;
	char cell[][SMALL_CELLTEXT_LENGTH];
} SmallColumn;

typedef struct {
    TableCellFormat format;
	char cell[][MIDDLE_CELLTEXT_LENGTH];
} MiddleColumn;

typedef struct {
    TableCellFormat format;
	char cell[][LONG_CELLTEXT_LENGTH];
} LongColumn;

typedef struct {
    uint numColumns;
    uint numValues;
    int cellType[TABLE_MAX_COLUMNS];
	void *column[];
} HDTable;

typedef struct {
	uint32_t leftResourceID;
	uint32_t leftInvertedResourceID;
	uint32_t rightResourceID;
	uint32_t rightInvertedResourceID;
} DoubleTabIcons;

typedef struct {
    bool isAdditionalShown;
    bool isLayerShown;
} InfoPanelVisibility;



/**
 * Helper methods
 */

void initializeDoubleTabIcons(DoubleTabIcons *tabIcons, uint32_t leftResourceID, uint32_t leftInvertedResourceID, uint32_t rightResourceID, uint32_t rightInvertedResourceID);

void initializeInfoPanelVisibility(InfoPanelVisibility *visibility);

/**
 * create/ destroy and setValue of (middle) table methods
 */

HDTable* createTable(uint columnCount, uint rowCount, TableCellSize labelCellSize, TableCellSize valueCellSize);

void setTableValue(HDTable *table, uint index, const char* name, const char* value);

void destroyTable(HDTable *table);

/**
 * draw "widgets" methods
 */

void drawTableRow(GContext *ctx, uint index, int yPadding, int yFontPadding, int yHight, HDTable *table);

void drawInfoBox(GContext *ctx, bool selected, bool border, GRect frame, bool round);

// in case you use this method it's up to you to call a setColors() before
void drawColoredInfoBox(GContext *ctx, bool selected, GColor backgroundColor, bool border, GRect frame, bool round);

void drawInfoTextbox(GContext *ctx, bool selected, bool border, bool round, GRect frame, GBitmap *iconImage, GFont font, GTextAlignment alignment, const char* textValue, int yPadding);

void drawBigInfoTextBox(GContext *ctx, bool border, bool round, GRect fullFrame, GBitmap *iconImage, GFont font, GRect leftFrame, const char* leftTextValue, GRect rightFrame, const char* rightTextValue);

void drawTabBox(GContext *ctx, bool showLeft, bool invert, DoubleTabIcons tabIcons, const char *textValue);

void drawHLine(GContext *ctx, uint x1, uint x2, uint y);

void drawVLine(GContext *ctx, uint x, uint y1, uint y2);

void drawTriangle(GContext *ctx, GPoint center, uint radius);

#ifdef CALENDAR_UI
uint drawCalendar(GContext *ctx, Date date, bool border, GFont font, const int yPadding, const uint rowHight, const int markerYPadding, const uint showRows, bool (*publicHoliday)(int));
#endif
