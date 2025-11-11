/*
 * graphroutines.c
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

#include "graphroutines.h"



/**
 * Graph helper methods
 */

void setGraphDefaultValues(Graph *graph) {
#ifdef EXTENDED_DIAGRAM_UI
	graph->drawInvert 			 = false;
	graph->innerYAxisLabels		 = false;
#endif
	graph->changeYAxis           = true;

#ifdef EXTENDED_DIAGRAM_UI
	graph->showLastValues        = false;

    graph->showBar               = true;
#endif
	graph->showYBarAxisLabels	 = true;
    graph->setYAxisBarValueText  = &setYAxisValueText;
#ifdef EXTENDED_DIAGRAM_UI
    graph->barUnitPowerOfTen     = 0; // no power of ten unit prefix
#endif
    STRLCPY(graph->barUnitText, "");

#ifdef EXTENDED_DIAGRAM_UI
    graph->showLine              = true;
	graph->showYLineAxisLabels	 = true;
    graph->lineUnitPowerOfTen    = 0; // no power of ten unit prefix
#endif
    graph->setYAxisLineValueText = &setYAxisValueText;
    graph->yAxisFont             = getFontTiny(false);
    STRLCPY(graph->lineUnitText, "");

	graph->showXAxisLabels		 = true;

#ifdef EXTENDED_DIAGRAM_UI
	graph->delimPadding			 = 0;
#endif
	graph->lastDelim			 = false;            //disable

	graph->currentIndex 		 = -1;               //disable

	graph->iconImage             = NULL;
}

void resetBounds(Bounds *bounds) {
	bounds->maxValue = -2147483647;
	bounds->minValue = 2147483647;
}

void resetGraph(Graph *graph) {
	resetBounds(&graph->barBounds);
	resetBounds(&graph->lineBounds);

	graph->numValues = 0;
}

void setXAxisLabelText(int index, char* result, int size) {
    snprintf(result, size, "%d", index + 1);
}

void setYAxisValueText(char* result, int size, long value, char* unitText) {
    snprintf(result, size, "%ld %s", value, unitText);
}

void setMaxAndMin(Bounds *bounds, long value) {
    if (bounds->maxValue < value) {
        bounds->maxValue = value;
    }
    if (bounds->minValue > value) {
        bounds->minValue = value;
    }
}

long getBoundsDistance(Bounds *bounds) {
	return bounds->maxValue - bounds->minValue;
}

void adaptBounds(Bounds *bounds, uint percent) {
    long delta = getBoundsDistance(bounds) * percent / 100;
    delta = delta > 10 ? delta : 10;

    bounds->maxValue += delta;
    bounds->minValue -= delta;
}

// Note: reset bounds to default values before calling the function!
void pushGraph(Graph *graph, uint size) {
	if (size < 2) {
		// nothing remains to do
		return;
	}

	for (uint index=1; index < size; index++) {
		long barValue  = graph->values[index].barValue;
		long lineValue = graph->values[index].lineValue;

	    setMaxAndMin(&graph->barBounds, barValue);
	    setMaxAndMin(&graph->lineBounds, lineValue);

		graph->values[index-1].barValue  = barValue;
		graph->values[index-1].lineValue = lineValue;
	}

	graph->numValues--;
}

void setGraphValues(Graph *graph, uint index, long barValue, long lineValue) {
    Tupel *tupel = &graph->values[index];

    tupel->barValue  = barValue;
    tupel->lineValue = lineValue;

    graph->numValues++;

    setMaxAndMin(&graph->barBounds, barValue);
    setMaxAndMin(&graph->lineBounds, lineValue);
}

/**
 * (Double-)Graph helper methods
 */

void setShownGraphsValues(DoubleGraph *graphs, uint value) {
	// ensures that both graphs have same shown value size
	graphs->firstGraph->shownValues  = value;
	graphs->secondGraph->shownValues = value;
}

void resetGraphsBounds(DoubleGraph *graphs) {
	// Note: maxValue is set to 3 and minValue to 0 to ensure at least
	// an interval length of 3 whatever values are later on assigned
	graphs->firstGraph->barBounds	= (Bounds) { 3, 0 };
	graphs->firstGraph->lineBounds	= (Bounds) { 3, 0 };

	graphs->secondGraph->barBounds	= (Bounds) { 3, 0 };
	graphs->secondGraph->lineBounds	= (Bounds) { 3, 0 };
}

void cleanupGraphs(DoubleGraph *graphs) {
	resetGraph(graphs->firstGraph);
	resetGraph(graphs->secondGraph);

	resetGraphsBounds(graphs);
}

/**
 * Get textual content of passed graph index (incl. unit)
 */

void setGraphValuesText(Graph *graph, uint index, char* result, uint size) {
	if (graph->numValues > index) { // ensure that index is filled
		Tupel *values = &graph->values[index];
		char barText[12];

#ifdef EXTENDED_DIAGRAM_UI
		char unitText[UNIT_LENGTH + 2];
		long value;
		int powerOfTen;

		if (graph->showBar) {
	    	// scale and set measurement unit of current bar value adequate
	    	value      = values->barValue;
	    	powerOfTen = graph->barUnitPowerOfTen;

	    	scaleValue(&value, &powerOfTen, 4 /*show max 4 digits*/);

	    	xsprintf(unitText, "%s%s", getMeasuringUnitPrefix(powerOfTen), graph->barUnitText);
			graph->setYAxisBarValueText(barText, sizeof(barText), value, unitText);
		}
		else {
			STRLCPY(barText, "");
		}
#else
		graph->setYAxisBarValueText(barText, sizeof(barText), values->barValue, graph->barUnitText);
#endif

		char lineText[12];

#ifdef EXTENDED_DIAGRAM_UI
		if (graph->showLine) {
	    	// scale and set measurement unit of current line value adequate
	    	value      = values->lineValue;
	    	powerOfTen = graph->lineUnitPowerOfTen;

	    	scaleValue(&value, &powerOfTen, 4 /*show max 4 digits*/);

	    	xsprintf(unitText, "%s%s", getMeasuringUnitPrefix(powerOfTen), graph->lineUnitText);
			graph->setYAxisLineValueText(lineText, sizeof(lineText), value, unitText);
		}
		else {
			STRLCPY(lineText, "");
		}
#else
		graph->setYAxisLineValueText(lineText, sizeof(lineText), values->lineValue, graph->lineUnitText);
#endif

		snprintf(result, size, "%s\n%s", barText, lineText);
	}
	else {
		strlcpy(result, "N/A", size);
	}
}
