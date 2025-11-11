/**
 * ToastLayer for Pebble
 *
 * Author: Chris Lewis
 *
 * Instructions:
 * 1. Create with message
 * 2. Show when ready
 * 3. Destroy when parentLayer Window is destroyed
 */

#include "toastlayer.h"



/**
 * Helper methods
 */

static void anim_stopped(struct Animation *animation, bool finished, void *context) {
  property_animation_destroy((PropertyAnimation*)animation);
}

static void animate_layer(Layer *layer, GRect start, GRect finish, int duration) {
  Animation* anim = (Animation*) property_animation_create_layer_frame(layer, &start, &finish);

  animation_set_duration(anim, duration);
  animation_set_curve(anim, AnimationCurveEaseInOut);
  animation_set_handlers(anim, (AnimationHandlers) { .stopped = anim_stopped }, NULL);

  animation_schedule(anim);
}

static void timer_callback(void *context) {
    toast_layer_hide((ToastLayer*) context);
}

/**
 * layer interface methods
 */

void toast_layer_show(ToastLayer *this, uint duration)
{
    if(this == NULL) {
        // nothing remains to do
        return;
    }

    if (!this->isVisible) {
        this->isVisible = true;

        // cleanup
        destroyLayer(&this->contentLayer);

        // allocate content layer
        GRect rect = GRect(TOAST_LAYER_MARGIN, this->isTop ? -DISPLAY_HEIGHT : DISPLAY_HEIGHT, TOAST_LAYER_WIDTH, DISPLAY_HEIGHT);

        this->contentLayer    = createLayer(this->parentLayer, rect, this->drawMethod);

        GRect start  = GRect(TOAST_LAYER_MARGIN, this->isTop ? -this->size.h : DISPLAY_HEIGHT    , TOAST_LAYER_WIDTH, this->size.h);
        GRect finish = GRect(TOAST_LAYER_MARGIN, this->isTop ?  0 : DISPLAY_HEIGHT - this->size.h, TOAST_LAYER_WIDTH, this->size.h);
        animate_layer(this->contentLayer, start, finish, TOAST_LAYER_ANIM_DURATION);

        // Auto hide
        app_timer_register(duration, timer_callback, this);
    }
    else {
        markLayerDirty(this->contentLayer);
    }
}

bool toast_layer_isVisible(ToastLayer *this) {
  return this && this->isVisible;
}

void toast_layer_hide(ToastLayer *this) {
    if(this == NULL || !this->isVisible) {
        // nothing remmains to do
        return;
    }

    GRect start  = layer_get_frame(this->contentLayer);
    GRect finish = GRect(TOAST_LAYER_MARGIN, this->isTop ? -this->size.h : DISPLAY_HEIGHT, TOAST_LAYER_WIDTH, this->size.h);
    animate_layer(this->contentLayer, start, finish, TOAST_LAYER_ANIM_DURATION);

    this->isVisible = false;
}

/**
 * Create/Destroy interface methods
 */

ToastLayer* toast_layer_create(Layer *parentLayer, GSize size, bool isTop, void (*drawMethod)(Layer *, GContext *)) {
  ToastLayer *this = saveMalloc(sizeof(ToastLayer));

  this->parentLayer     = parentLayer;

  this->isTop           = isTop;
  this->size            = size;
  this->drawMethod      = drawMethod;

  this->contentLayer    = NULL;

  return this;
}

void toast_layer_destroy(ToastLayer *this) {
    destroyLayer(&this->contentLayer);

    free(this);
}
