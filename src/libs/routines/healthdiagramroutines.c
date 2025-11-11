/*
 * healthdiagrammroutines.c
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

#include "healthdiagramroutines.h"

#include "controls/languagemanager.h"



#ifdef HEALTH_UI

// howto get weekday:
// + + + + + + + + + + + + + + + +
// + +
// 3 4 5 6 0 1 2 3 4 5 6 0 1 2 3 4
// we need positive time shift resulting out of data sample count:
// 7 - shownValues % 7, e.g. 5 in case shownValues is 16
// add this to current week day stored in healthGraphs.currentTimeframe
// whereas weekday starts with index 0 (is sunday):
// 5 + 4 = 9
// determine resulting week day calculating module 7:
// 9 % 7 = 2
// take next index because index starts with 0:
// 2 + 1 = 3
// but subtract 1 again because short week days
// start with mo and not with so ;)

void setHealthGraphsXAxisDayLabelText(bool isDaily, uint shownValues, uint currentTimeframe, int index, char* result, int size) {
    if ((index + currentTimeframe)%2) {
        if (isDaily) {
            snprintf(result, size, "%s", getShortWeekDayName((7 - shownValues % 7 + currentTimeframe) % 7 + index));
        }
        else {
            // draw time label
        	int value = (((index + currentTimeframe)%8) + 1) * 3  /* three hour steps */;
            if (value > 12 && !clock_is_24h_style()) {
                value -= 12;
            }
            snprintf(result, size, "%d", value);
        }
    }
    else {
        strlcpy(result, "", size);
    }
}

static uint getHealthGraphsIndex(DoubleHealthGraph *healthGraphs) {
	// get corresponding health graph index - it's always the last ;)
	return healthGraphs->maxValues - 1;
}

static void setCurrentHealthGraphsValuesText(DoubleHealthGraph *healthGraphs, Graph *graph, char* result, uint size) {
	uint index = getHealthGraphsIndex(healthGraphs);

	setGraphValuesText(graph, index, result, size);
}

/**
 * Draw DoubleHealthGraph InfoPanel interface methods
 */

void drawHealthGraphsInfoPanel(GContext *ctx, bool unobstructed, DoubleHealthGraph *healthGraphs, InfoPanelVisibility *visibility, bool showFirst, DoubleTabIcons tabIcons) {
    // set colors
    setDefaultColors(ctx, false);

    if (visibility->isAdditionalShown) {
        char textValue[25]  = "";
        setCurrentHealthGraphsValuesText(healthGraphs, healthGraphs->firstHealthGraph.graph, textValue, sizeof(textValue));
#ifdef PBL_PLATFORM_EMERY
        drawTabBox(ctx, true, visibility->isLayerShown && showFirst, tabIcons, textValue);
#else
        drawTabBox(ctx, true, unobstructed && visibility->isLayerShown && showFirst, tabIcons, textValue);
#endif

        setCurrentHealthGraphsValuesText(healthGraphs, healthGraphs->secondHealthGraph.graph, textValue, sizeof(textValue));
#ifdef PBL_PLATFORM_EMERY
        drawTabBox(ctx, false, visibility->isLayerShown && !showFirst, tabIcons, textValue);
#else
        drawTabBox(ctx, false, unobstructed && visibility->isLayerShown && !showFirst, tabIcons, textValue);
#endif
    }

#ifdef PBL_PLATFORM_EMERY
	if (visibility->isLayerShown) {
#else
	if (unobstructed && visibility->isLayerShown) {
#endif
		Graph *graph = NULL;

		if (showFirst) {
			graph			 = healthGraphs->firstHealthGraph.graph;
			graph->iconImage = visibility->isAdditionalShown ? NULL : gbitmap_create_with_resource(tabIcons.leftResourceID);
		}
		else {
			graph			 = healthGraphs->secondHealthGraph.graph;
			graph->iconImage = visibility->isAdditionalShown ? NULL : gbitmap_create_with_resource(tabIcons.rightResourceID);
		}

#ifdef PBL_PLATFORM_EMERY
		graph->hight	        	= unobstructed ? DEFAULT_CONTENT_HEIGHT : OBSCURED_CONTENT_HEIGHT;
        graph->showYLineAxisLabels 	= unobstructed || (!graph->changeYAxis && graph->iconImage != NULL);
        graph->showYBarAxisLabels   = unobstructed || ( graph->changeYAxis && graph->iconImage != NULL);
        graph->showXAxisLabels      = unobstructed;
#endif

    	graph->delimCount 	 = healthGraphs->isDaily ? 7 : 8;
        graph->delimPadding  = healthGraphs->isDaily ? (7 - healthGraphs->maxValues % 7 + healthGraphs->currentTimeframe) % 7 + (isCalSundayMode() ? 1 : 0)
        		                                    :  healthGraphs->currentTimeframe;
		graph->currentIndex  = visibility->isAdditionalShown ? (int) getHealthGraphsIndex(healthGraphs) : -1;

		drawGraph(ctx, graph);

		destroyBitmap(graph->iconImage);
	    graph->iconImage = NULL;
	}
}

#endif
