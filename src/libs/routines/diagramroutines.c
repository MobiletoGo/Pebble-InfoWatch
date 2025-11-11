/*
 * diagramroutines.c
 *
 *  Created on: 13.09.2014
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

#include "diagramroutines.h"



#ifdef PBL_PLATFORM_EMERY
	#define GRAPH_WITH				144
	#define X_SCALE_HIGHT			 25
	#define Y_SCALE_WITH		 	 30
	#define Y_ICON_PADDING		 	 14
#else
	#define GRAPH_WITH		    	112
	#define X_SCALE_HIGHT		 	 15
	#define Y_SCALE_WITH		 	 19
	#define Y_ICON_PADDING		  	  8
#endif



/**
 * Diagram methods
 */

static void drawYAxisScale(GContext *ctx, Graph *graph, const char* maxText, const char* minText, GTextAlignment alignment, GBitmap *iconImage) {
#ifdef EXTENDED_DIAGRAM_UI
    int xPadding   = graph->innerYAxisLabels ? 3 : 0;
    GSize size     = GSize(graph->innerYAxisLabels ? 70 : Y_SCALE_WITH, graph->hight + (graph->showXAxisLabels ? (graph->innerYAxisLabels ? -X_SCALE_HIGHT + 1 : -6) : 0));
    GPoint padding = GPoint((alignment == GTextAlignmentLeft ? xPadding : CONTENT_WIDTH - xPadding - size.w), graph->yPadding);

#define DR_OUTER_YAXIS_LABELS	!graph->innerYAxisLabels
#else
    GSize size     = GSize(Y_SCALE_WITH, graph->hight + (graph->showXAxisLabels ? -6 : 0));
    GPoint padding = GPoint((alignment == GTextAlignmentLeft ? 0 : CONTENT_WIDTH - size.w), graph->yPadding);

#define DR_OUTER_YAXIS_LABELS	true
#endif

    // perform adaptive layout corrections
    int iconXPadding = 0;

    if (graph->hight > 40) {

    	iconXPadding +=  DR_OUTER_YAXIS_LABELS && strlen(maxText) > 5 ? Y_ICON_PADDING/2 : 0;
#ifdef PBL_PLATFORM_EMERY
		iconXPadding +=  DR_OUTER_YAXIS_LABELS && strlen(minText) < 3 && strlen(maxText) > 10 ?  Y_ICON_PADDING :
					    (DR_OUTER_YAXIS_LABELS && strlen(minText) > 8 && strlen(maxText) < 3  ? -Y_ICON_PADDING : 0);
#else
		iconXPadding +=  DR_OUTER_YAXIS_LABELS && strlen(minText) < 3 && strlen(maxText) > 7  ?  Y_ICON_PADDING :
					    (DR_OUTER_YAXIS_LABELS && strlen(minText) > 5 && strlen(maxText) < 3  ? -Y_ICON_PADDING : 0);
#endif
    }

    int textXPadding =  DR_OUTER_YAXIS_LABELS && iconXPadding > 7 ? 5 : 0;

    // draw icon if any is passed
    drawBitmap(ctx, iconImage, GPoint_add(padding, 0, (size.h - 18 /* max icon height*/)/2 + iconXPadding), true);

    if (graph->hight > 40) {
        // draw upper value
	    graphics_draw_text(ctx, maxText, graph->yAxisFont, (GRect) { padding, size }, GTextOverflowModeFill, alignment, NULL);
	    // draw down value
		graphics_draw_text(ctx, minText, graph->yAxisFont, (GRect) { GPoint_add(padding, 0, size.h - X_SCALE_HIGHT + textXPadding), size }, GTextOverflowModeWordWrap, alignment, NULL);
	}
}

static void drawDiagramValues(GContext *ctx, Graph *graph, GPoint origin, int xAxisValueWidth, bool drawDelime, const char *xAxisLabelText, int barValue, int leftValue, int rightValue) {
    int graphHeight = graph->hight - (graph->showXAxisLabels ? X_SCALE_HIGHT : 2) - 3;

    // grid: draw x-axis
    graphics_draw_line(ctx, GPoint_add(origin, 0,               graphHeight),
    		                GPoint_add(origin, xAxisValueWidth, graphHeight));

    // draw y-axis line
    graphics_draw_line(ctx, GPoint_add(origin, xAxisValueWidth, drawDelime ? 0 : graphHeight - 3),
    		                GPoint_add(origin, xAxisValueWidth, graphHeight + 4));

    // draw bar value
    if (barValue > 0) {
        int barPadding = xAxisValueWidth < 8 ? 1 : 2;
        GRect barRect  = GRect_origin_add(origin, barPadding, graphHeight - barValue, xAxisValueWidth - 2 * barPadding, barValue + 1);
#ifdef PBL_COLOR
        graphics_context_set_fill_color(ctx, getBarColor());
        graphics_fill_rect(ctx, barRect, barPadding, GCornersAll);
#else
    	graphics_draw_round_rect(ctx, barRect, barPadding);
#endif
    }

    // draw line value
    if (leftValue > -1 && rightValue > -1) {
#ifdef EXTENDED_DIAGRAM_UI
        if (graph->drawInvert) {
            // change values
            int tmp    = leftValue;
            leftValue  = rightValue;
            rightValue = tmp;
        }
#endif
#ifdef PBL_COLOR
    	graphics_context_set_stroke_color(ctx, getFillColor());
#endif
        graphics_draw_line(ctx, GPoint_add(origin, - (int) xAxisValueWidth/2, graphHeight - leftValue),
                                GPoint_add(origin, + (int) xAxisValueWidth/2, graphHeight - rightValue));
#ifdef PBL_COLOR
        graphics_context_set_stroke_color(ctx, getColor());
#endif
    }

    // draw x-label
    if (graph->showXAxisLabels && xAxisLabelText) {
		graphics_draw_text(ctx, xAxisLabelText, getFontTiny(true), GRect_origin_add(origin, 0, graphHeight + 4, X_SCALE_HIGHT + 1, 18), GTextOverflowModeWordWrap, GTextAlignmentLeft, NULL);
    }
}

static void setInnerYAxisValueText(bool bar, Graph *graph, char *maxText, char *minText, int size) {
#ifdef EXTENDED_DIAGRAM_UI
	char unitText[UNIT_LENGTH + 2];
	long value;
	int powerOfTen;
#endif

    if (bar) {
#ifdef EXTENDED_DIAGRAM_UI
    	// scale and set measurement unit of max bar value adequate
    	value      = graph->barBounds.maxValue;
    	powerOfTen = graph->barUnitPowerOfTen;

    	scaleValue(&value, &powerOfTen, 3 /*show max 3 digits*/);

    	xsprintf(unitText, "%s%s", getMeasuringUnitPrefix(powerOfTen), graph->barUnitText);

        graph->setYAxisBarValueText(maxText, size, value, unitText);
#else
        graph->setYAxisBarValueText(maxText, size, graph->barBounds.maxValue, graph->barUnitText);
#endif
        graph->setYAxisBarValueText(minText, size, graph->barBounds.minValue, "");
    }
    else {
#ifdef EXTENDED_DIAGRAM_UI
    	// scale and set measurement unit of max line value adequate
    	value      = graph->lineBounds.maxValue;
    	powerOfTen = graph->lineUnitPowerOfTen;

    	scaleValue(&value, &powerOfTen, 3 /*show max 3 digits*/);

    	xsprintf(unitText, "%s%s", getMeasuringUnitPrefix(powerOfTen), graph->lineUnitText);

        graph->setYAxisLineValueText(maxText, size, value, unitText);
#else
        graph->setYAxisLineValueText(maxText, size, graph->lineBounds.maxValue, graph->lineUnitText);
#endif
        graph->setYAxisLineValueText(minText, size, graph->lineBounds.minValue, "");
    }
}

void drawGraph(GContext *ctx, Graph *graph) {
    // a little bit preprocessing
	GPoint origin    = GPoint(Y_SCALE_WITH - 1, 2 + graph->yPadding);
	GSize  graphSize = GSize(GRAPH_WITH, graph->hight - (graph->showXAxisLabels ? X_SCALE_HIGHT : 2));

    int shownValues = graph->shownValues < graph->numValues ? graph->shownValues : graph->numValues;

	if (shownValues == 0) {
#ifndef SHORT_MESSAGES
		drawInfoTextbox(ctx, false, true, false, (GRect) {.origin = origin, .size = {graphSize.w, graph->hight}}, NULL, graph->yAxisFont, GTextAlignmentLeft, "No value to draw. :(", 0);
#endif
        // nothing remains to do
		return;
    }

#ifdef EXTENDED_DIAGRAM_UI
	bool showLeftYAxisScale  = graph->changeYAxis ? graph->showBar && graph->showYBarAxisLabels
			                                      : graph->showLine && graph->showYLineAxisLabels;

	bool showRightYAxisScale = graph->changeYAxis ? graph->showLine && graph->showYLineAxisLabels
			                                      : graph->showBar && graph->showYBarAxisLabels;
#else
	bool showLeftYAxisScale  = !graph->changeYAxis || graph->showYBarAxisLabels;

	bool showRightYAxisScale =  graph->changeYAxis || graph->showYBarAxisLabels;
#endif

#ifdef EXTENDED_DIAGRAM_UI
	if (!showLeftYAxisScale || graph->innerYAxisLabels) {
#else
	if (!showLeftYAxisScale) {
#endif
		origin.x 	 = 0;
		graphSize.w += Y_SCALE_WITH - 2;
	}

#ifdef EXTENDED_DIAGRAM_UI
	if (!showRightYAxisScale || graph->innerYAxisLabels) {
#else
	if (!showRightYAxisScale) {
#endif
		origin.x 	+= 4;
		graphSize.w += Y_SCALE_WITH - 7;
	}

    // draw y-axis
    graphics_draw_line(ctx, origin, GPoint_add(origin, 0, graphSize.h));

    // draw values
    int xAxisValueWidth     = graphSize.w / shownValues;
    int sizeScale           = graphSize.h - 5;
    long barValueScale       = getBoundsDistance(&graph->barBounds);
    long lineValueScale      = getBoundsDistance(&graph->lineBounds);
    char labelText[5]       = "";

#ifdef EXTENDED_DIAGRAM_UI
    int firstIndex          = graph->showLastValues ? graph->numValues - shownValues : 0;
#endif

    for(int index = 0; index<shownValues; index++) {
#ifdef EXTENDED_DIAGRAM_UI
		#define DR_INVERTEDINDEX 	invertedIndex
		#define DR_DATAINDEX 		dataIndex

        int DR_INVERTEDINDEX = graph->drawInvert ? shownValues - 1 - index : index;
        int DR_DATAINDEX     = firstIndex + invertedIndex;
#else
		#define DR_INVERTEDINDEX 	index
		#define DR_DATAINDEX 		index
#endif

        if (graph->setXAxisLabelText) {
            graph->setXAxisLabelText(DR_INVERTEDINDEX, labelText, sizeof(labelText));
        }

#ifdef EXTENDED_DIAGRAM_UI
        int barValue    = graph->showBar ? (int) graph->values[DR_DATAINDEX].barValue * sizeScale/ barValueScale : 0;
#else
        int barValue    = (int) graph->values[DR_DATAINDEX].barValue * sizeScale/ barValueScale;
#endif
        int lineLeft    = -1;
        int lineRight   = -1;

#ifdef EXTENDED_DIAGRAM_UI
        bool drawDelim  = graph->delimCount > 0 && (graph->delimPadding + DR_DATAINDEX + 1) % graph->delimCount == 0;
#else
        bool drawDelim  = graph->delimCount > 0 && (DR_DATAINDEX + 1) % graph->delimCount == 0;
#endif
        drawDelim       = drawDelim && (index + 1 == shownValues) ? graph->lastDelim : drawDelim;

        if (index > 0) {
#ifdef EXTENDED_DIAGRAM_UI
            lineLeft    = graph->showLine ? (int) (graph->values[DR_DATAINDEX-1].lineValue - graph->lineBounds.minValue) * sizeScale/ lineValueScale : 0;
            lineRight   = graph->showLine ? (int) (graph->values[DR_DATAINDEX].lineValue   - graph->lineBounds.minValue) * sizeScale/ lineValueScale : 0;
#else
            lineLeft    = (int) (graph->values[DR_DATAINDEX-1].lineValue - graph->lineBounds.minValue) * sizeScale/ lineValueScale;
            lineRight   = (int) (graph->values[DR_DATAINDEX].lineValue   - graph->lineBounds.minValue) * sizeScale/ lineValueScale;
#endif
        }

        drawDiagramValues(ctx, graph, GPoint_add(origin, DR_INVERTEDINDEX * xAxisValueWidth, 0), xAxisValueWidth, drawDelim, labelText, barValue, lineLeft, lineRight);

        // draw current marker
        if (graph->currentIndex == DR_DATAINDEX) {
            drawTriangle(ctx, GPoint_add(origin, DR_INVERTEDINDEX * xAxisValueWidth + (int) xAxisValueWidth / 2, 0), 2);
        }
    }

    // if necessary draw x-axis
    if (graph->lineBounds.maxValue > 0 && graph->lineBounds.minValue < 0) {
        // yValue is (0 - graph->lineBounds.minValue) * sizeScale/ lineValueScale
        GPoint leftPoint  = GPoint_add(origin, 0, graphSize.h + 3 + (int) (graph->lineBounds.minValue) * sizeScale/ lineValueScale);

        graphics_draw_line(ctx, leftPoint, GPoint_add(leftPoint, shownValues * xAxisValueWidth, 0));
    }

	// draw y-axis labels
	char maxText[LABEL_LENGTH] = "";
	char minText[LABEL_LENGTH] = "";

	if (showLeftYAxisScale) {
		setInnerYAxisValueText(graph->changeYAxis, graph, maxText, minText, sizeof(maxText));
		drawYAxisScale(ctx, graph, maxText, minText, GTextAlignmentLeft, graph->iconImage);
	}

	if (showRightYAxisScale) {
		setInnerYAxisValueText(!graph->changeYAxis, graph, maxText, minText, sizeof(maxText));
		drawYAxisScale(ctx, graph, maxText, minText, GTextAlignmentRight, NULL);
	}
}
