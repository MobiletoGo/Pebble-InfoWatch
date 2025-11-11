/*
 * guielementroutines.c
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

#include "guielementroutines.h"

#include "controls/languagemanager.h"


#ifdef PBL_PLATFORM_EMERY
	#define LEFT_TAB_FRAME   		(GRect(0,                     0, CONTENT_WIDTH / 2 - 1, ADDITIONAL_CONTENT_HEIGHT - 1))
	#define RIGHT_TAB_FRAME   		(GRect(CONTENT_WIDTH / 2 + 1, 0, CONTENT_WIDTH / 2 - 1, ADDITIONAL_CONTENT_HEIGHT - 1))
#else
	#define LEFT_TAB_FRAME   		(GRect(0,                     0, CONTENT_WIDTH / 2 - 1, ADDITIONAL_CONTENT_HEIGHT - 3))
	#define RIGHT_TAB_FRAME   		(GRect(CONTENT_WIDTH / 2 + 1, 0, CONTENT_WIDTH / 2 - 1, ADDITIONAL_CONTENT_HEIGHT - 3))
#endif


/**
 * Helper methods
 */

void initializeDoubleTabIcons(DoubleTabIcons *tabIcons, uint32_t leftResourceID, uint32_t leftInvertedResourceID, uint32_t rightResourceID, uint32_t rightInvertedResourceID) {
	tabIcons->leftResourceID          = leftResourceID;
	tabIcons->leftInvertedResourceID  = leftInvertedResourceID;
	tabIcons->rightResourceID         = rightResourceID;
	tabIcons->rightInvertedResourceID = rightInvertedResourceID;
}

void initializeInfoPanelVisibility(InfoPanelVisibility *visibility) {
    visibility->isAdditionalShown = false;
    visibility->isLayerShown      = false;
}

/**
 * create/ destroy and setValue of (middle) table methods
 */

HDTable* createTable(uint columnCount, uint rowCount, TableCellSize labelCellSize, TableCellSize valueCellSize) {
    HDTable *table = (HDTable *) saveMalloc(sizeof(HDTable) + sizeof(void *) * columnCount);
    table->numColumns   = columnCount;

    for (uint i=0; i<table->numColumns; i++) {
        MiddleColumn *column = (MiddleColumn *) saveMalloc(sizeof(MiddleColumn) + sizeof(char[rowCount][MIDDLE_CELLTEXT_LENGTH]));
        table->cellType[i]   = MIDDLE_CELL;
        table->column[i]     = column;

        column->format.font      = getFontTiny(false);
        column->format.alignment = i == 0 ? GTextAlignmentLeft : GTextAlignmentRight;
        column->format.size      = i == 0 ? labelCellSize : valueCellSize;
    }

    return table;
}

void setTableValue(HDTable *table, uint index, const char* name, const char* value) {
    for (uint i=0; i<table->numColumns; i++) {
        STRLCPY(((MiddleColumn*) table->column[i])->cell[index], i == 0 ? name : value);
    }
}

void destroyTable(HDTable *table) {
	for (uint i=0; i<table->numColumns; i++) {
		free(table->column[i]);
	}
    free(table);
}

/**
 * draw "widgets" methods
 */

void drawTableRow(GContext *ctx, uint index, int yPadding, int yFontPadding, int yHight, HDTable *table) {
#ifdef PBL_COLOR
	setDefaultColors(ctx, (bool) (index%2));
#endif
	int yValue = yPadding + index*yHight;

    for (uint i=0; i<table->numColumns; i++) {
    	char text[LONG_CELLTEXT_LENGTH] = "";
    	TableCellFormat *format         = NULL;

        if (table->cellType[i] == SMALL_CELL) {
            SmallColumn *column = (SmallColumn*) table->column[i];

            format = &column->format;
            STRLCPY(text, column->cell[index]);
    	}
        else if (table->cellType[i] == MIDDLE_CELL) {
            MiddleColumn *column = (MiddleColumn*) table->column[i];

            format = &column->format;
            STRLCPY(text, column->cell[index]);
    	}
        else if (table->cellType[i] == LONG_CELL) {
            LongColumn *column = (LongColumn*) table->column[i];

            format = &column->format;
            STRLCPY(text, column->cell[index]);
    	}

        if (strlen(text)== 0) {
        	// nothing remains to do
        	continue;
        }

        GRect rect = GRect(format->size.xPosition, yValue, format->size.yLength, yHight);
#ifdef PBL_COLOR
		drawBackground(ctx, rect, (bool) (index%2), false);
#endif
		graphics_draw_text(ctx, text, format->font, GRect_move(rect, 0, yFontPadding), GTextOverflowModeFill, format->alignment, NULL);
    }
}

void drawInfoBox(GContext *ctx, bool selected, bool border, GRect frame, bool round) {
	// set colors
	setDefaultColors(ctx, selected);

	drawColoredInfoBox(ctx, selected, getFillColor(), border, frame, round);
}

// in case you use this method it's up to you to call a setColors() before
void drawColoredInfoBox(GContext *ctx, bool selected, GColor backgroundColor, bool border, GRect frame, bool round) {
	// fill background
	drawColoredBackground(ctx, frame, selected, backgroundColor, round);

	int padding = selected ? 1 : 0;
    int radius  = (frame.size.h > 40 ? 40 : frame.size.h) / 8;

	// draw boxes with round edges
	if (border) {
		frame = GRect_origin_add(frame.origin, padding, padding, frame.size.w - 2 * padding, frame.size.h - 2 * padding);
		graphics_draw_round_rect(ctx, frame, round ? (selected ? radius - 1 : radius) : 0);
	}
}

void drawInfoTextbox(GContext *ctx, bool selected, bool border, bool round, GRect frame, GBitmap *iconImage, GFont font, GTextAlignment alignment, const char* textValue, int yPadding) {
    drawInfoBox(ctx, selected, border, frame, round);

    int padding = selected ? 1 : 0;

    // draw mini icons
    if (iconImage) {
        drawBitmap(ctx, iconImage, GPoint_add(frame.origin, 3 - padding, 3 - padding), true);

        GSize size = gbitmap_get_bounds(iconImage).size;

        frame.origin.x  += size.w + 3;
        frame.size.w    -= size.w + 3;
    }

    // draw text
    if (textValue) {
		graphics_draw_text(ctx, textValue, font, GRect_origin_add(frame.origin, 2, yPadding, frame.size.w - 3, frame.size.h), GTextOverflowModeTrailingEllipsis, alignment, NULL);
    }

    setDefaultColors(ctx, false);
}

void drawBigInfoTextBox(GContext *ctx, bool border, bool round, GRect fullFrame, GBitmap *iconImage, GFont font, GRect leftFrame, const char* leftTextValue, GRect rightFrame, const char* rightTextValue) {
    drawInfoBox(ctx, false, border, fullFrame, round);

    drawInfoTextbox(ctx, false, false, false, leftFrame, iconImage, font, GTextAlignmentLeft, leftTextValue, 0);

    graphics_draw_text(ctx, rightTextValue, font, rightFrame, GTextOverflowModeFill, GTextAlignmentLeft, NULL);
}

void drawTabBox(GContext *ctx, bool left, bool invert, DoubleTabIcons tabIcons, const char *textValue) {
	GBitmap *image = invert? gbitmap_create_with_resource(left ? tabIcons.leftInvertedResourceID : tabIcons.rightInvertedResourceID) :
    		                 gbitmap_create_with_resource(left ? tabIcons.leftResourceID : tabIcons.rightResourceID);
    drawInfoTextbox(ctx, invert, !invert, true, left ? LEFT_TAB_FRAME : RIGHT_TAB_FRAME, image, getFontTiny(false), GTextAlignmentCenter, textValue, 0);
    destroyBitmap(image);
}

void drawHLine(GContext *ctx, uint x1, uint x2, uint y) {
    graphics_draw_line(ctx, GPoint(x1, y),
                            GPoint(x2, y));
}

void drawVLine(GContext *ctx, uint x, uint y1, uint y2) {
    graphics_draw_line(ctx, GPoint(x, y1),
                            GPoint(x, y2));
}

void drawTriangle(GContext *ctx, GPoint center, uint radius) {
	graphics_draw_line(ctx, GPoint(center.x - radius, center.y),
							GPoint(center.x, center.y + 2 * radius));
	graphics_draw_line(ctx, GPoint(center.x + radius, center.y),
							GPoint(center.x, center.y + 2 * radius));
	graphics_draw_line(ctx, GPoint(center.x - radius, center.y),
							GPoint(center.x + radius, center.y));
}

#ifdef CALENDAR_UI
uint drawCalendar(GContext *ctx, Date date, bool border, GFont font, const int yPadding, const uint rowHight, const int markerYPadding, const uint showRows, bool (*publicHoliday)(int)) {
    // set colors
    setDefaultColors(ctx, false);
    graphics_context_set_fill_color(ctx, getColor());

    uint resultingHight = (showRows + 1) * rowHight + 3;

    // draw calendar border
    drawInfoBox(ctx, false, border, GRect(0, yPadding, CONTENT_WIDTH, resultingHight), true);
#ifdef PBL_COLOR
    setColors(ctx, getFillColor());
#endif

    int cellWidth = CONTENT_WIDTH / 7;

    // draw day names in header
    GRect dayTextRect = GRect(1, yPadding, cellWidth + 5, rowHight);
    for (int i = 0; i < 7; i++) {
        graphics_draw_text(ctx, getShortWeekDayName(isCalSundayMode() ? (6 + i)%7 : i), font, dayTextRect, GTextOverflowModeFill, GTextAlignmentCenter, NULL);
        dayTextRect.origin.x += cellWidth;
    }

    // determine month characteristic
    int firstDay    = getFirstDayOfMonth(date.month, date.year);
    int daysInMonth = getDaysInMonth(date.month, date.year);
    int today       = date.mday > 0 ? date.mday : 1;

    // determine which rows of calendar to show
    int dayRow    = (firstDay + today - 1)/7 + 1;
    int monthRows = (firstDay + daysInMonth - 1)/7 + 1;
    int untilRow  = dayRow + showRows - 1;
    int startRow  = dayRow + monthRows - untilRow;
    startRow      = ( untilRow <= monthRows ) ? dayRow : ( startRow > 0 ) ? startRow : 1;

    int startDay  = ( startRow == 1 ) ? 1 : 7*(startRow - 1) - firstDay + 1;

    int x         = ( startRow == 1 ) ? 1 + firstDay*cellWidth : 1;
    int y         = yPadding + rowHight;

    GPoint origin = GPoint(x + 2, y + markerYPadding);
    GRect dayRect = (GRect) { .origin = origin, .size = { cellWidth - 1, rowHight }};

    uint counter = 0;
    char dayNo[3] = "";

    // draw rows
    for (int i = startDay; i <= daysInMonth; i++) {
        // draw date field in month view
        xsprintf(dayNo, "%d", i);
        drawInfoTextbox(ctx, publicHoliday(i), (today == i), true, dayRect, NULL, font, GTextAlignmentCenter, dayNo, 0);

        if ((firstDay + i)%7 == 0) {
            if (++counter >= showRows) {
                // nothing remains to do
                return resultingHight;
            }
            // next row
            dayRect.origin.x = 1;
            dayRect.origin.y += rowHight;
        }
        else {
            // step to the right
            dayRect.origin.x += cellWidth;
        }
    }

    return resultingHight;
}
#endif

