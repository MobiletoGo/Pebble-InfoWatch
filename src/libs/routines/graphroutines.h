/*
 * graphroutines.h
 *
 *  Created on: 26.05.2016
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

#include "libs/routines/guielementroutines.h"



#define LABEL_LENGTH	18

typedef struct {
	long barValue;
	long lineValue;
} Tupel;

typedef struct {
	long maxValue;
	long minValue;
} Bounds;

typedef struct {
	int yPadding;
	int hight;

#ifdef EXTENDED_DIAGRAM_UI
	bool drawInvert;
	bool innerYAxisLabels;
#endif
	bool changeYAxis;

	uint shownValues;
#ifdef EXTENDED_DIAGRAM_UI
	bool showLastValues;

    bool showBar;
#endif
	bool showYBarAxisLabels;
	void (*setYAxisBarValueText)(char*, int, long, char*);
#ifdef EXTENDED_DIAGRAM_UI
	int barUnitPowerOfTen;
#endif
	char barUnitText[UNIT_LENGTH];
	Bounds barBounds;

#ifdef EXTENDED_DIAGRAM_UI
    bool showLine;
	bool showYLineAxisLabels;
	int lineUnitPowerOfTen;
#endif
	void (*setYAxisLineValueText)(char*, int, long, char*);
	GFont yAxisFont;
	char lineUnitText[UNIT_LENGTH];
	Bounds lineBounds;

	bool showXAxisLabels;
	void (*setXAxisLabelText)(int, char*, int);

#ifdef EXTENDED_DIAGRAM_UI
	int delimPadding;
#endif
	int delimCount;
	bool lastDelim;

	int currentIndex;
	GBitmap *iconImage;

	uint numValues;

	Tupel values[];
} Graph;

typedef struct {
	Graph *firstGraph;
	Graph *secondGraph;
} DoubleGraph;



/**
 * Graph helper methods
 */

void setGraphDefaultValues(Graph *graph);

void resetBounds(Bounds *bounds);

void resetGraph(Graph *graph);

void setXAxisLabelText(int index, char* result, int size);

void setYAxisValueText(char* result, int size, long value, char* unitText);

void setMaxAndMin(Bounds *bounds, long value);

long getBoundsDistance(Bounds *bounds);

void adaptBounds(Bounds *bounds, uint percent);

// Note: reset bounds to default values before calling the function!
void pushGraph(Graph *graph, uint size);

void setGraphValues(Graph *graph, uint index, long barValue, long lineValue);

/**
 * (Double-)Graph helper methods
 */

void setShownGraphsValues(DoubleGraph *graphs, uint value);

void resetGraphsBounds(DoubleGraph *graphs);

void cleanupGraphs(DoubleGraph *graphs);

/**
 * Get textual content of passed graph index (incl. unit)
 */

void setGraphValuesText(Graph *graph, uint index, char* result, uint size);
