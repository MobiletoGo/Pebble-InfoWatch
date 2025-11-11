/*
 * forecastinfopanel.c
 *
 *  Created on: 28.02.2014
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

#include "libs/routines/diagramroutines.h"

#include "forecastinfopanel.h"



#ifdef PBL_PLATFORM_EMERY
	#define MAX_VALUES 32
#else
	#define MAX_VALUES 24
#endif



// UI elements
static Layer *layer = NULL;
static DoubleTabIcons tabIcons;
static InfoPanelVisibility *visibility;

// Define switch timer
static HDTimer switchTimer;
// flag indicates if rain graph is shown
static bool isRainShown = false;

// forecast data array
static DoubleGraph doubleGraph;



/**
 * Set data methods
 */

void setUnits(const char* temperatureUnit, const char* lengthUnit) {
    // doubleGraph.firstGraph: bar value is sun measured in min/h; line value is temperature measured in °C or °F
    STRLCPY(doubleGraph.firstGraph->lineUnitText, temperatureUnit);
    // doubleGraph.secondGraph: bar value is rain value measured in mm or in; line value is rain probability measured in  %
    STRLCPY(doubleGraph.secondGraph->barUnitText, lengthUnit);
}

void setShownForecastValues(uint value) {
	setShownGraphsValues(&doubleGraph, value);
}

void addForecast(uint index, uint rainValue, uint rainProbability, int temperature, uint sunMinutes) {
	if (index == 0) {
		// new data
		cleanupForecast(0);
	}

    if (doubleGraph.firstGraph->numValues == MAX_VALUES || index >= MAX_VALUES) {
    	// nothing remains to do
        return;
    }

	// doubleGraph.firstGraph: bar value is sun measured in min/h; line value is temperature measured in °C or °F
    setGraphValues(doubleGraph.firstGraph, index, sunMinutes, temperature);
    // doubleGraph.secondGraph: bar value is rain value measured in mm or in; line value is rain probability measured in %
    setGraphValues(doubleGraph.secondGraph, index, rainValue, rainProbability);

    // layer update is triggered in infopanellayer.c (setGotData)
}

void setForecastSwitchDelay(uint value) {
	switchTimer.timeout_ms = value * 1000;
}

/**
 * Standard InfoPanel interface methods
 */

void cleanupForecast(uint mode) {
	// bar value is sun measured in min/h; line value is temperature measured in °C or °F
	resetGraph(doubleGraph.firstGraph);
	doubleGraph.firstGraph->barBounds		= (Bounds) { 60, 0 };
	// bar value is rain value measured in mm or in; line value is rain probability measured in  %
	resetGraph(doubleGraph.secondGraph);
	doubleGraph.secondGraph->barBounds	    = (Bounds) { 2, 0 };
	doubleGraph.secondGraph->lineBounds	    = (Bounds) { 99, 0 };
}

bool hasForecastGraph(uint mode) {
	return doubleGraph.firstGraph->numValues >= doubleGraph.firstGraph->shownValues;
}

/**
 * Helper methods
 */

static void setForecastXAxisLabelText(int index, char* result, int size) {
	if (index%2) {
		// draw time label
		int value = ((index%8) + 1) * 3  /* three hour steps */;
		if (value > 12 && !clock_is_24h_style()) {
			value -= 12;
		}
		snprintf(result, size, "%d", value);
	}
	else {
		strlcpy(result, "", size);
	}
}

static void setRainValueText(char* result, int size, long rainValue, char* unitText) {
	if (0<rainValue && rainValue<10) {
		snprintf(result, size, "0,%ld %s", rainValue, unitText);
	}
	else {
		setYAxisValueText(result, size, rainValue/ 10, unitText);
	}
}

static uint getCurrentForecastIndex() {
	// get corresponding forecast index
	return ((uint) getCurrentTime()->tm_hour / 3 /* three hour steps */) + 1;
}

static void setCurrentValuesText(Graph *graph, char* result, uint size) {
	uint index = getCurrentForecastIndex();

	setGraphValuesText(graph, index, result, size);
}

/**
 * Draw InfoPanel interface methods
 */

void drawForecastInfoPanel(GContext *ctx, bool unobstructed) {
    // set colors
    setDefaultColors(ctx, false);

    if (visibility->isAdditionalShown) {
        char textValue[20]  = "";
        setCurrentValuesText(doubleGraph.firstGraph, textValue, sizeof(textValue));
#ifdef PBL_PLATFORM_EMERY
        drawTabBox(ctx, true, visibility->isLayerShown && !isRainShown, tabIcons, textValue);
#else
        drawTabBox(ctx, true, unobstructed && visibility->isLayerShown && !isRainShown, tabIcons, textValue);
#endif

        setCurrentValuesText(doubleGraph.secondGraph, textValue, sizeof(textValue));
#ifdef PBL_PLATFORM_EMERY
        drawTabBox(ctx, false, visibility->isLayerShown && isRainShown, tabIcons, textValue);
#else
        drawTabBox(ctx, false, unobstructed && visibility->isLayerShown && isRainShown, tabIcons, textValue);
#endif
    }

#ifdef PBL_PLATFORM_EMERY
	if (visibility->isLayerShown) {
#else
	if (unobstructed && visibility->isLayerShown) {
#endif
		Graph *graph = NULL;

		if (!isRainShown) {
			graph				= doubleGraph.firstGraph;
			graph->iconImage 	= visibility->isAdditionalShown ? NULL : gbitmap_create_with_resource(tabIcons.leftResourceID);
		}
		else {
			graph			 	= doubleGraph.secondGraph;
			graph->iconImage 	= visibility->isAdditionalShown ? NULL : gbitmap_create_with_resource(tabIcons.rightResourceID);
		}

#ifdef PBL_PLATFORM_EMERY
		bool smallGraph 			= unobstructed && (graph->shownValues < 17);

		graph->hight	        	= unobstructed ? DEFAULT_CONTENT_HEIGHT : OBSCURED_CONTENT_HEIGHT;
        graph->showYLineAxisLabels 	= unobstructed || (graph->iconImage != NULL);
#else
		bool smallGraph = (graph->shownValues < 17);
#endif

		graph->changeYAxis 	        = smallGraph && !isRainShown;

        graph->showYBarAxisLabels   = smallGraph;
        graph->showXAxisLabels      = smallGraph;

		graph->currentIndex = visibility->isAdditionalShown ? (int) getCurrentForecastIndex() : -1;

		drawGraph(ctx, graph);

		destroyBitmap(graph->iconImage);
	    graph->iconImage = NULL;
	}
}

/**
 * HDTimer interface methods
 */

static bool switchInfo() {
	// switch state
	isRainShown = !isRainShown;

	markLayerDirty(layer);

	return hasForecastGraph(0) && visibility->isLayerShown;
}

/**
 * Create/Destroy InfoPanel interface methods
 */

static Graph* createGraph(void (*yAxisBarValueText)(char*, int, long, char*), bool isBar, const char* unitText) {
    Graph *graph = (Graph *) saveMalloc(sizeof(Graph) + MAX_VALUES * sizeof(Tupel));
    setGraphDefaultValues(graph);

#ifdef PBL_PLATFORM_EMERY
	graph->yPadding				  = ADDITIONAL_CONTENT_HEIGHT + 3;
#else
	graph->yPadding				  = ADDITIONAL_CONTENT_HEIGHT + 1;
#endif
	graph->hight				  = DEFAULT_CONTENT_HEIGHT;
	graph->delimCount 	          = 8;
    graph->setXAxisLabelText      = &setForecastXAxisLabelText;
    graph->setYAxisBarValueText   = yAxisBarValueText;

    STRLCPY(isBar ? graph->barUnitText : graph->lineUnitText, unitText);

    return graph;
}

void createForecastInfoPanel(Layer *infoPanelLayer, InfoPanelVisibility *infoPanelVisibility) {
	// initialize local data structures
    setForecastSwitchDelay(10);
	switchTimer.callback 	= &switchInfo;

	initializeDoubleTabIcons(&tabIcons,
			RESOURCE_ID_SMALL_SUN,  RESOURCE_ID_I_SMALL_SUN,
			RESOURCE_ID_SMALL_RAIN, RESOURCE_ID_I_SMALL_RAIN );

	doubleGraph.firstGraph  = createGraph(&setYAxisValueText, true, "min");
	doubleGraph.secondGraph = createGraph(&setRainValueText, false, "%");

    setUnits("°C", "mm");
	setShownForecastValues(MAX_VALUES);

	cleanupForecast(0);

    // initialize assigned layer
    layer      = infoPanelLayer;
    visibility = infoPanelVisibility;
}

void prepareShowForecastInfoPanel(uint mode, bool isLayerShown) {
	// do a little preprocessing
    if (getBoundsDistance(&doubleGraph.firstGraph->lineBounds) < 3) {
		// no real temperature difference; set y-axis scale
    	doubleGraph.firstGraph->lineBounds.maxValue += 2;
    	doubleGraph.firstGraph->lineBounds.minValue -= 2;
	}

	if (isLayerShown) {
		// start timer
		reinitializeTimer(&switchTimer, switchTimer.timeout_ms);
	}
}

void destroyForecastInfoPanel() {
	// stop timer
	finalizeTimer(&switchTimer);

	// cleanup local data structures
    free(doubleGraph.secondGraph);
	free(doubleGraph.firstGraph);
}
