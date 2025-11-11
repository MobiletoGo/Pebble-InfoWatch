/*
 * simplebitmaplayer.c
 *
 *  Created on: 05.12.2015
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

#include "libs/routines/graphicroutines.h"

#include "simplebitmaplayer.h"



/**
 * Set data methods
 */

void setBackgroundColor(Layer *layer, GColor color) {
	Bitmap* bitmap = (Bitmap *) layer_get_data(layer);

	bitmap->backgroundColor = color;

    markLayerDirty(layer);
}

/**
 * Draw layer method
 */

static void bitmap_layer_draw(Layer *layer, GContext *ctx) {
	Bitmap* bitmap = (Bitmap *) layer_get_data(layer);

	drawColoredBackground(ctx, bitmap->bitmapFrame, true, bitmap->backgroundColor, false);
	drawGraphic(ctx, bitmap->bitmapResourceID, GPointZero, true);
}

/**
 * Create/Destroy interface methods
 */

Layer* createBitmapLayer(Layer* parentLayer, GRect frame, uint32_t resourceID) {
	// create layer
    Layer *bitmapLayer = layer_create_with_data(frame, sizeof(Bitmap));
    if (parentLayer) {
		layer_add_child(parentLayer, bitmapLayer);
	}
	layer_set_update_proc(bitmapLayer, bitmap_layer_draw);

    // initialize Bitmap
	Bitmap* bitmap = (Bitmap *) layer_get_data(bitmapLayer);

	bitmap->backgroundColor = GColorWhite;

	bitmap->bitmapFrame      = (GRect) { .origin = GPointZero, .size = frame.size };
	bitmap->bitmapResourceID = resourceID;

	return bitmapLayer;
}

void destroyBitmapLayer(Layer** bitmapLayer) {
    // cleanup layer
	destroyLayer(bitmapLayer);
}
