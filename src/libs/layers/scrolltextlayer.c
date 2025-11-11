/*
 * scrolltextlayer.c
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

#include "scrolltextlayer.h"



typedef struct {
  TextObject* textObject;
} TextObjectWrapper;



/**
 * Set data methods
 */

static void resizeTextLayer(ScrollTextLayer *this, GSize size);

void setScrollTextData(ScrollTextLayer *this, GFont font, const char* value) {
    destroyTextObject(&this->textObject);

    createTextObject(&this->textObject, font, value, DISPLAY_WIDTH);

    // repaint
    resizeTextLayer(this, this->textObject.size);
    markLayerDirty(scroll_layer_get_layer(this->scrollLayer));
}

/**
 * Scroll Interface
 */

void scrolltext_layer_scroll_up_click_handler(ScrollTextLayer *this, ClickRecognizerRef recognizer) {
    if (!scrolltext_layer_is_visible(this)) {
        // nothing remains to do
        return;
    }

    scroll_layer_scroll_up_click_handler(recognizer, this->scrollLayer);
}

void scrolltext_layer_scroll_down_click_handler(ScrollTextLayer *this, ClickRecognizerRef recognizer) {
    if (!scrolltext_layer_is_visible(this)) {
        // nothing remains to do
        return;
    }

    scroll_layer_scroll_down_click_handler(recognizer, this->scrollLayer);
}

/**
 * Show/ hide the ScrollTextLayer
 */

void scrolltext_layer_show(ScrollTextLayer *this, bool visible) {
    layer_set_hidden(scroll_layer_get_layer(this->scrollLayer), !visible);
}

/**
 * Determine if the ScrollTextLayer is still visible
 */
bool scrolltext_layer_is_visible(ScrollTextLayer *this) {
    return !layer_get_hidden(scroll_layer_get_layer(this->scrollLayer));
}

/**
 * Helper methods
 */

static void scrolltext_layer_draw(Layer *layer, GContext *ctx) {
    TextObject *textObject = ((TextObjectWrapper*) layer_get_data(layer))->textObject;
    drawInfoTextbox(ctx, false, false, true, (GRect){ .origin = GPoint(0,0), .size = textObject->size }, NULL, textObject->font, GTextAlignmentLeft, textObject->text, 0);
}

static void resizeTextLayer(ScrollTextLayer *this, GSize size) {
    // cleanup
    destroyLayer(&this->textLayer);

    // reallocate new inner "text" layer
    Layer* textLayer = layer_create_with_data((GRect) {.origin = GPoint(0,0), .size = size}, sizeof(TextObjectWrapper));
    ((TextObjectWrapper*) layer_get_data(textLayer))->textObject = &this->textObject;
    layer_set_update_proc(textLayer, scrolltext_layer_draw);
    this->textLayer = textLayer;

    scroll_layer_add_child(this->scrollLayer, this->textLayer);
    scroll_layer_set_content_size(this->scrollLayer, size);
}

/**
 * Create/Destroy interface methods
 */

ScrollTextLayer* scrolltext_layer_create(Layer *parentLayer, GRect rect, GSize dummyTextSize) {
    ScrollTextLayer *this = saveMalloc(sizeof(ScrollTextLayer));
    this->textObject.text = NULL;
    this->textLayer       = NULL;

    this->scrollLayer     = scroll_layer_create(rect);
    layer_add_child(parentLayer, scroll_layer_get_layer(this->scrollLayer));
    resizeTextLayer(this, dummyTextSize);

    return this;
}

void scrolltext_layer_destroy(ScrollTextLayer *this) {
    destroyLayer(&this->textLayer);
    destroyScrollLayer(&this->scrollLayer);

    // cleanup local data structures
    destroyTextObject(&this->textObject);

    free(this);
}
