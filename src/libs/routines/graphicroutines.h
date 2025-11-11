/*
 * graphicroutines.h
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

#pragma once

#include "libs/routines/libroutines.h"

#include "layers/layerbounds.inc"



typedef struct {
    GFont font;

    char* text;
    GSize size;
} TextObject;



/**
 * color management
 */

void setColorScheme(uint value);

bool isInvert();

GColor getColor();

GColor getInvertedColor();

GColor getFillColor();

GColor getBarColor();

void setColors(GContext *ctx, GColor color);

void setDefaultColors(GContext *ctx, bool inverted);

/**
 * text (object) management; char plus size of char
 */

void destroyTextObject(TextObject *textValue);

void createTextObject(TextObject *textValue, GFont font, const char* value, int width);

/**
 * simple GPoint and GRect helper routines
 */

GPoint GPoint_add(GPoint a, int x, int y);

GRect GRect_origin_add(GPoint origin, int x, int y, int sizeX, int sizeY);

GRect GRect_move(GRect grect, int x, int y);

/**
 * simple native draw routines
 */

void drawBackground(GContext *ctx, GRect frame, bool selected, bool round);

void drawColoredBackground(GContext *ctx, GRect frame, bool selected, GColor backgroundColor, bool round);

/**
 * GBitmap management
 */

GBitmap* createBitmap(const uint32_t* bitmaps, int bitmapID);

void destroyBitmap(GBitmap* image);

void drawBitmap(GContext *ctx, GBitmap *bitmap, GPoint coordinate, bool considerInvert);

void drawAndDestroyBitmap(GContext *ctx, GBitmap *bitmap, GPoint coordinate, bool considerInvert);

void drawGraphic(GContext *ctx, uint32_t resourceID, GPoint coordinate, bool considerInvert);

void drawSubGraphic(GContext *ctx, uint32_t resourceID, GRect subRect, GPoint coordinate, bool considerInvert);

/**
 * Layer management
 */

Layer* createLayer(Layer* parentLayer, GRect rect, LayerUpdateProc update_proc);

void markLayerDirty(Layer* layer);

void destroyLayer(Layer** layer);

void destroyMenuLayer(MenuLayer** menuLayer);

void destroyScrollLayer(ScrollLayer** scrollLayer);
