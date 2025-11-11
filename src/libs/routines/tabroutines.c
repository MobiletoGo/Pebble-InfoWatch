/*
 * tabroutines.c
 *
 *  Created on: 04.10.2014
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

#include "tabroutines.h"



/**
 * draw tab layout
 */

void drawTabContent(GContext *ctx, TabContent *tabContent) {
    setDefaultColors(ctx, false);

    // draw tabs with round edges
    int currentIndex = tabContent->currentIndex >= tabContent->numTabs ? 0 : tabContent->currentIndex;
    int tabWidth     = tabContent->contentWidth/ tabContent->numTabs;
    GRect tabRect    = GRect(0, 0, tabWidth, tabContent->tabHight);

    for (int i = 0; i<tabContent->numTabs; i++) {
		GRect rect    = tabRect;
		bool selected = (currentIndex == i);

		tabContent->drawTab(ctx, i , rect, selected);

		if (selected) {
			rect.size.h += 5;
		}
		else {
			drawHLine(ctx, rect.origin.x, rect.origin.x + rect.size.w, rect.size.h + 1);
		}
		graphics_draw_round_rect(ctx, rect, 5);

		tabRect.origin.x += tabWidth;
    }

    int yPadding     = tabContent->tabHight + 2;
    GRect borderRect = GRect(0, yPadding, tabContent->contentWidth, tabContent->hight - yPadding);
    // draw box
    drawInfoBox(ctx, false, true, borderRect, false);
    // remove line on top
    graphics_context_set_stroke_color(ctx, getInvertedColor());
    graphics_draw_line(ctx, GPoint(1, yPadding), GPoint(tabWidth*tabContent->numTabs - 2, yPadding));
    graphics_context_set_stroke_color(ctx, getColor());

	tabContent->drawContent(ctx, currentIndex , borderRect);
}

