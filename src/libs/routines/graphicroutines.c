/*
 * graphicroutines.c
 *
 *  Created on: 09.06.2014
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

#include "main.h"

#include "graphicroutines.h"



// property of current color scheme
static uint colorScheme = 0;



/**
 * color management
 */

void setColorScheme(uint value) {
	if (colorScheme == value) {
		// nothing remains to do
		return;
	}

	colorScheme = value;

	// call repaint in main.c
	repaintAppWindow();
}

bool isInvert() {
    return colorScheme;
}

// normally text color
GColor getColor() {
	switch (colorScheme) {
		case 0:
			return GColorWhite;
#ifdef PBL_COLOR
		case 2:
			return GColorYellow;
		case 3:
			return GColorWhite;
		case 4:
			return GColorBlack;
		case 5:
			return GColorPastelYellow;
		case 6:
		case 7:
		case 8:
		case 9:
			return GColorBlack;
#endif
		default:
			return GColorBlack;
	}
}

// normally background color
GColor getInvertedColor() {
	switch (colorScheme) {
		case 0:
			return GColorBlack;
#ifdef PBL_COLOR
		case 2:
			return GColorDarkGray;
		case 3:
			return GColorOxfordBlue;
		case 4:
			return GColorOrange;
		case 5:
			return GColorBlue;
		case 6:
			return GColorMalachite;
		case 7:
			return GColorBabyBlueEyes;
		case 8:
			return GColorRichBrilliantLavender;
		case 9:
			return GColorCeleste;
#endif
		default:
			return GColorWhite;
	}
}

GColor getFillColor() {
	switch (colorScheme) {
#ifdef PBL_COLOR
		case 2:
		case 5:
			return GColorWhite;
		case 3:
			return GColorPastelYellow;
		case 4:
		case 6:
		case 7:
			return GColorBlack;
		case 8:
		case 9:
			return GColorRed;
#endif
		default:
			return getColor();
	}
}

GColor getBarColor() {
	switch (colorScheme) {
#ifdef PBL_COLOR
		case 0:
		case 2:
			return GColorRed;
		case 4:
			return GColorBlue;
		case 1:
		case 3:
		case 5:
		case 6:
		case 7:
		case 8:
		case 9:
			return GColorDarkGray;
#endif
		default:
			return getColor();
	}
}

void setColors(GContext *ctx, GColor color) {
	graphics_context_set_stroke_color(ctx, color);
	graphics_context_set_text_color(ctx, color);
}

void setDefaultColors(GContext *ctx, bool inverted) {
	setColors(ctx, inverted ? getInvertedColor() : getColor());
}

/**
 * text size management
 */

void destroyTextObject(TextObject *textValue) {
    if (textValue->text) {
        free(textValue->text);
        textValue->text = NULL;
    }
}

static void determineTextSize(TextObject *textValue, int width) {
    TextLayer *dummy = text_layer_create(GRect(0, 0, width, 3000));
    text_layer_set_font(dummy, textValue->font);

    text_layer_set_text(dummy, textValue->text);
    textValue->size    = text_layer_get_content_size(dummy);
    // width is always "width"; height gets sometimes to short
    textValue->size.w  = width;
    textValue->size.h += strlen(textValue->text) < 100 ? strlen(textValue->text)/4 : 20;

    // cleanup
    text_layer_destroy(dummy);
}

void createTextObject(TextObject *textValue, GFont font, const char* value, int width) {
    textValue->font = font;
    textValue->text = strduplicate(value);

    determineTextSize(textValue, width);
}

/**
 * simple GPoint and GRect helper routines
 */

GPoint GPoint_add(GPoint a, int x, int y) {
	return (GPoint) { .x = a.x + x, .y = a.y + y };
}

GRect GRect_origin_add(GPoint origin, int x, int y, int sizeX, int sizeY) {
	return (GRect) { .origin = GPoint_add(origin, x, y), .size = GSize(sizeX, sizeY) };
}

GRect GRect_move(GRect grect, int x, int y) {
	return (GRect) { .origin = GPoint_add(grect.origin, x, y), .size = grect.size };
}

/**
 * simple native draw routines
 */

void drawBackground(GContext *ctx, GRect frame, bool selected, bool round) {
	drawColoredBackground(ctx, frame, selected, getFillColor(), round);
}

void drawColoredBackground(GContext *ctx, GRect frame, bool selected, GColor backgroundColor, bool round) {
    int radius  = frame.size.h/ 10;

    graphics_context_set_fill_color(ctx, selected ? backgroundColor : getInvertedColor());
    graphics_fill_rect(ctx, frame, round ? radius : 0, GCornersAll);
}

/**
 * GBitmap management
 */

GBitmap* createBitmap(const uint32_t* bitmaps, int bitmapID) {
    if (bitmapID >= 0) {
        return gbitmap_create_with_resource(bitmaps[bitmapID]);
    }

    return NULL;
}

void destroyBitmap(GBitmap* bitmap) {
    if (bitmap) {
        gbitmap_destroy(bitmap);
    }
}

void drawBitmap(GContext *ctx, GBitmap *bitmap, GPoint coordinate, bool considerInvert) {
    if (bitmap) {
		GSize size = gbitmap_get_bounds(bitmap).size;
#ifdef PBL_COLOR
        graphics_context_set_compositing_mode(ctx, GCompOpSet);
#else
        if (considerInvert) {
            graphics_context_set_compositing_mode(ctx, colorScheme ? GCompOpAssign : GCompOpAssignInverted);
        }
#endif
        graphics_draw_bitmap_in_rect(ctx, bitmap, (GRect) { .origin = coordinate, .size = size });
#ifndef PBL_COLOR
        if (considerInvert) {
            graphics_context_set_compositing_mode(ctx, colorScheme ? GCompOpAssignInverted : GCompOpAssign);
        }
#endif
    }
}

void drawAndDestroyBitmap(GContext *ctx, GBitmap *bitmap, GPoint coordinate, bool considerInvert) {
    if (bitmap) {
        drawBitmap(ctx, bitmap, coordinate, considerInvert);
        gbitmap_destroy(bitmap);
    }
}

void drawGraphic(GContext *ctx, uint32_t resourceID, GPoint coordinate, bool considerInvert) {
    drawAndDestroyBitmap(ctx, gbitmap_create_with_resource(resourceID), coordinate, considerInvert);
}

void drawSubGraphic(GContext *ctx, uint32_t resourceID, GRect subRect, GPoint coordinate, bool considerInvert) {
    GBitmap *bitmap = gbitmap_create_with_resource(resourceID);
    if (bitmap) {
        drawAndDestroyBitmap(ctx, gbitmap_create_as_sub_bitmap(bitmap, subRect), coordinate, considerInvert);
        gbitmap_destroy(bitmap);
    }
}

/**
 * Layer management
 */

Layer* createLayer(Layer* parentLayer, GRect rect, LayerUpdateProc update_proc) {
	Layer* layer = layer_create(rect);
	if (parentLayer) {
		layer_add_child(parentLayer, layer);
	}
	if (update_proc)
	{
		layer_set_update_proc(layer, update_proc);
	}

	return layer;
}

void markLayerDirty(Layer* layer) {
    if (layer) {
        layer_mark_dirty(layer);
    }
}

void destroyLayer(Layer** layer) {
    if (*layer) {
        layer_remove_from_parent(*layer);
        layer_destroy(*layer);
        *layer = NULL;
    }
}

void destroyMenuLayer(MenuLayer** menuLayer) {
    if (*menuLayer) {
        layer_remove_from_parent(menu_layer_get_layer(*menuLayer));
        menu_layer_destroy(*menuLayer);
        *menuLayer = NULL;
    }
}

void destroyScrollLayer(ScrollLayer** scrollLayer) {
    if (*scrollLayer) {
        layer_remove_from_parent(scroll_layer_get_layer(*scrollLayer));
        scroll_layer_destroy(*scrollLayer);
        *scrollLayer = NULL;
    }
}
