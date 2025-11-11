/*
 * main.c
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

#include "libs/routines/graphicroutines.h"

#include "controls/languagemanager.h"
#include "libs/controls/messagecontroller.h"

#include "layers/watchlayer.h"
#include "layers/infopanellayer.h"



// UI elements
static Window *myWindow             = NULL;



/**
 * Doing a full application repaint
 */

void repaintAppWindow() {
    window_set_background_color(myWindow, getInvertedColor());

    markInfoPanelLayerDirty();
    markWatchLayerDirty();
}

/**
 * Initialize/ deinitialize the application
 */

static void window_load(Window *window) {
    // Initialize dictionary
    dictinary_init(4 /* english is default */);
    // Initialize global fonts
    font_init();

    // Create layers
    Layer *windowLayer = window_get_root_layer(window);

    createInfoPanelLayer(windowLayer);
    createWatchLayer(windowLayer);

    GRect fullscreenBounds   = layer_get_bounds(windowLayer);
    GRect unobstructedBounds = layer_get_unobstructed_bounds(windowLayer);

    // Determine if the screen is obstructed when the app starts
    setInfoPanelUnobstructed( grect_equal(&fullscreenBounds, &unobstructedBounds) );

    // Start processing
    initPersistentProperties();
    startInfoPanelProcessing();
}

static void window_unload(Window *window) {
    // Stop processing
    stopInfoPanelProcessing();

    // Destroy layers
    destroyWatchLayer();
    destroyInfoPanelLayer();

#ifdef CLEANUP_APP
    // cleanup fonts
    font_unload();
#endif
}

static void handle_init(void) {
    // Create the main window
    myWindow = window_create();

    window_set_background_color(myWindow, getInvertedColor());
    window_set_window_handlers(myWindow,
      (WindowHandlers) {
        .load   = window_load,
        .unload = window_unload,
      });

    window_stack_push(myWindow, true /* Animated */);
}

static void handle_deinit(void) {
    // Destroy the main window
    window_destroy(myWindow);
}

/**
 * App entry point
 */

int main(void) {
    handle_init();

    app_event_loop();

    handle_deinit();
}
