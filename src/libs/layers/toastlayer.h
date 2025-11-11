/**
 * ToastLayer for Pebble
 *
 * Author: Chris Lewis
 *
 * Instructions:
 * 1. Create with message
 * 2. Show when ready
 * 3. Destroy when parent Window is destroyed
 */

#pragma once

#include "libs/routines/graphicroutines.h"



#define TOAST_LAYER_MARGIN        0
#define TOAST_LAYER_WIDTH         (DISPLAY_WIDTH - (2 * TOAST_LAYER_MARGIN))
#define TOAST_LAYER_ANIM_DURATION 400

typedef struct {
  bool isVisible;
  bool isTop;

  GSize size;

  void (*drawMethod)(Layer *, GContext *);

  Layer *parentLayer;
  Layer *contentLayer;
} ToastLayer;



/**
 * Pop up the ToastLayer
 */
void toast_layer_show(ToastLayer *this, uint duration);

/**
 * Determine if the ToastLayer is still visible
 */
bool toast_layer_is_visible(ToastLayer *this);

/**
 * Hide the ToastLayer
 */
void toast_layer_hide(ToastLayer *this);

/**
 * Create/Destroy interface methods
 */

ToastLayer* toast_layer_create(Layer *parentLayer, GSize size, bool isTop, void (*drawMethod)(Layer *, GContext *));

void toast_layer_destroy(ToastLayer *this);
