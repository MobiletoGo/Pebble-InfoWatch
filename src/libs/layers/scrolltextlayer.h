/*
 * scrolltextlayer.h
 *
 *  Created on: 07.01.2015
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

#include "libs/routines/guielementroutines.h"



typedef struct {
  TextObject textObject;

  Layer *textLayer;
  ScrollLayer *scrollLayer;
} ScrollTextLayer;



/**
 * Set data methods
 */

void setScrollTextData(ScrollTextLayer *this, GFont font, const char* value);

/**
 * Scroll Interface
 */

void scrolltext_layer_scroll_up_click_handler(ScrollTextLayer *this, ClickRecognizerRef recognizer);

void scrolltext_layer_scroll_down_click_handler(ScrollTextLayer *this, ClickRecognizerRef recognizer);

/**
 * Show the ScrollTextLayer
 */
void scrolltext_layer_show(ScrollTextLayer *this, bool visible);

/**
 * Determine if the ScrollTextLayer is still visible
 */
bool scrolltext_layer_is_visible(ScrollTextLayer *this);

/**
 * Create/Destroy interface methods
 */

ScrollTextLayer* scrolltext_layer_create(Layer *parentLayer, GRect rect, GSize dummyTextSize);

void scrolltext_layer_destroy(ScrollTextLayer *this);

