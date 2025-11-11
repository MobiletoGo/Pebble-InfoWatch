/*
 * stockinfopanel.c
 *
 *  Created on: 01.01.2014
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

#include "stockinfopanel.h"



#ifdef PBL_PLATFORM_EMERY
	#define OBSCURED_ADDITIONAL_CONTENT_ROWCOUNT     5
	#define STOCKTABLE_ROWCOUNT                      9
	#define OBSCURED_STOCKTABLE_ROWCOUNT             3
#else
	#define OBSCURED_ADDITIONAL_CONTENT_ROWCOUNT     3
	#define STOCKTABLE_ROWCOUNT                      8
	#define OBSCURED_STOCKTABLE_ROWCOUNT             1
#endif

#define ADDITIONAL_CONTENT_ROWCOUNT              	 2

#define STOCKTABLE_COLUMNCOUNT  3

// define panel layout/ widget positions
#define OUTER_TABLE_CELL_WIDTH           (CONTENT_WIDTH * 10 / 32)                          // for example 144 * 10 / 32 = 45
#define MIDDLE_TABLE_CELL_WIDTH          (CONTENT_WIDTH - (2 * OUTER_TABLE_CELL_WIDTH - 1)) // for example 144 - (2 * 45 - 1) = 55

#define STOCK_LABEL_CELL                 ((TableCellSize) {0                                               , OUTER_TABLE_CELL_WIDTH})
#define STOCK_VALUE_CELL                 ((TableCellSize) {OUTER_TABLE_CELL_WIDTH                          , MIDDLE_TABLE_CELL_WIDTH})
#define STOCK_CHANGERATE_CELL            ((TableCellSize) {OUTER_TABLE_CELL_WIDTH + MIDDLE_TABLE_CELL_WIDTH, OUTER_TABLE_CELL_WIDTH - 1})



// UI elements
static Layer *layer = NULL;
static InfoPanelVisibility *visibility;

// stock data
static HDTable *table;



/**
 * Set data methods
 */

static void setStockValue(uint index, const char* name, const char* value, const char* changeRate) {
    for (uint i=0; i<table->numColumns; i++) {
        STRLCPY(((MiddleColumn*) table->column[i])->cell[index], i == 0 ? name : i == 1 ? value : changeRate);
    }
}

static void initialStockValues() {
    for(uint i=0; i<STOCKTABLE_ROWCOUNT; i++) {
        setStockValue(i , "", "", "");
    }

    table->numValues = 0;
}

void addStock(uint index, const char* name, const char* value, const char* changeRate) {
    if (index == 0) {
        // new data
        cleanupStocks(0);
    }

	if (table->numValues == STOCKTABLE_ROWCOUNT || index >= STOCKTABLE_ROWCOUNT ||
	    strlen(name) == 0 || strlen(value) == 0 || strlen(changeRate) == 0) {
    	// nothing remains to do
        return;
    }

    // add new Stock
    setStockValue(index, name, value, changeRate);
    table->numValues++;

    // layer update is triggered in infopanellayer.c (setGotData)
}

bool setDummyStockData() {
    addStock(0, "No", "valid", "key");
    addStock(1, "Open", "pebble", "settings");

    return false;
}

/**
 * Standard InfoPanel interface methods
 */

void cleanupStocks(uint mode) {
    initialStockValues();

    markLayerDirty(layer);
}

bool hasStocks(uint mode) {
    return table->numValues > (visibility->isAdditionalShown ?  2 : 0);
}

/**
 * Draw InfoPanel interface methods
 */

void drawStocksInfoPanel(GContext *ctx, bool unobstructed) {
    // set colors
    setDefaultColors(ctx, false);

    // Create the stock text entries
    uint yPadding = visibility->isAdditionalShown ? 2 : ADDITIONAL_CONTENT_HEIGHT - 1;
    uint count    = unobstructed ? (visibility->isAdditionalShown ? (visibility->isLayerShown ? STOCKTABLE_ROWCOUNT : ADDITIONAL_CONTENT_ROWCOUNT)
    		                                                      : (visibility->isLayerShown ? STOCKTABLE_ROWCOUNT - ADDITIONAL_CONTENT_ROWCOUNT : 0))
    		                     : (visibility->isAdditionalShown ? OBSCURED_ADDITIONAL_CONTENT_ROWCOUNT : OBSCURED_STOCKTABLE_ROWCOUNT);

    for(uint i=0; i<count; i++) {
#ifdef PBL_PLATFORM_EMERY
        drawTableRow(ctx, i, yPadding, -2, 13, table);
#else
        drawTableRow(ctx, i, yPadding,  0, 11, table);
#endif
    }
}

/**
 * Create/Destroy InfoPanel interface methods
 */

void createStockInfoPanel(Layer *infoPanelLayer, InfoPanelVisibility *infoPanelVisibility) {
    // initialize local data structures
    table = (HDTable *) saveMalloc(sizeof(HDTable) + sizeof(void *) * STOCKTABLE_COLUMNCOUNT);
    table->numColumns   = STOCKTABLE_COLUMNCOUNT;

    for (uint i=0; i<table->numColumns; i++) {
        MiddleColumn *column = (MiddleColumn *) saveMalloc(sizeof(MiddleColumn) + sizeof(char[STOCKTABLE_ROWCOUNT][MIDDLE_CELLTEXT_LENGTH]));
        table->cellType[i]   = MIDDLE_CELL;
        table->column[i]     = column;

        column->format.font      = getFontTiny(false);
        column->format.alignment = i == 0 ? GTextAlignmentLeft : GTextAlignmentRight;
        column->format.size      = i == 0 ? STOCK_LABEL_CELL : i == 1 ? STOCK_VALUE_CELL : STOCK_CHANGERATE_CELL;
    }

    initialStockValues();

    // initialize assigned layer
    layer      = infoPanelLayer;
    visibility = infoPanelVisibility;
}

void destroyStockInfoPanel() {
    // cleanup local data structures
	destroyTable(table);
}
