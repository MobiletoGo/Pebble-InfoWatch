/*
 * spritelayer.c
 *
 *  Created on: 04.12.2015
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

#include "spritelayer.h"



/**
 * Helper methods
 */

static GPoint getAbsolutePoint(int x_center, int y_center, GSize size, GPathInfo* path, uint index) {
    if (path != NULL && path->num_points < index) {
        return GPointZero; // an error occurred
    }

	GPoint tmpPoint = GPoint( 0, 0 );

    if (path != NULL) {
		tmpPoint = path->points[index];
	}

	return GPoint_add(GPoint( x_center, y_center ), tmpPoint.x - size.w / 2, tmpPoint.y - size.h / 2);
}

/**
 * HDTimer interface method indented to animate SpriteLayer alias apng
 */

static bool nextSpriteFrame(void* data) {
	SpriteAnimation* spriteAnmimation = (SpriteAnimation *) data;

    // Advance to the next APNG frame
    if(gbitmap_sequence_update_bitmap_next_frame(spriteAnmimation->sequence, spriteAnmimation->bitmap, NULL)) {
        layer_mark_dirty(spriteAnmimation->layer);
    }
    else {
    	if (spriteAnmimation->sprite->path || --spriteAnmimation->repetitions > 0) {
			// no further bitmap, start again
			gbitmap_sequence_restart(spriteAnmimation->sequence);
    	}
    	else {
    	    spriteAnmimation->finalized = true;
    	    layer_set_hidden(spriteAnmimation->layer, true);

    	    // finalize timer
    		return false;
    	}
    }

	return true;
}

/**
 * Move SpriteLayer methods
 */

static void nextSpriteMovement(SpriteAnimation* spriteAnmimation);

static void stopSpriteAnimation(SpriteAnimation* spriteAnmimation, bool finalized);

static void anim_stopped_handler(Animation *animation, bool finished, void *context) {
    // APP_LOG(APP_LOG_LEVEL_DEBUG, "In anim_stopped_handler: %d", finished);
	SpriteAnimation* spriteAnmimation = (SpriteAnimation *) context;

#ifdef PBL_SDK_2
    // free the animation only on SDK 2.x
    property_animation_destroy(animation);
#endif

    // schedule the next one, unless the app is exiting
    if (finished) {
        nextSpriteMovement(spriteAnmimation);
    }
    else {
        // the animation was stopped prematurely, because it was unscheduled before finishing.
        stopSpriteAnimation(spriteAnmimation, true);
    }
}

static void nextSpriteMovement(SpriteAnimation* spriteAnmimation) {
    Sprite* sprite = spriteAnmimation->sprite;

    if (spriteAnmimation->currentPoint >= sprite->path->num_points - 1 ) {
        // restart in case a repetition is requested
        if (--spriteAnmimation->repetitions > 0) {
        	startSpriteLayer(spriteAnmimation->layer);
        }
        else {
        	stopSpriteAnimation(spriteAnmimation, true);
        }

        return;
    }

	GSize size   = gbitmap_sequence_get_bitmap_size(spriteAnmimation->sequence);
	GRect start  = (GRect) { .origin = getAbsolutePoint(sprite->x_center, sprite->y_center, size, sprite->path, spriteAnmimation->currentPoint++), .size = size };
	GRect finish = (GRect) { .origin = getAbsolutePoint(sprite->x_center, sprite->y_center, size, sprite->path, spriteAnmimation->currentPoint),   .size = size };

	Animation *animation = (Animation*) property_animation_create_layer_frame(spriteAnmimation->layer, &start, &finish);

	if (animation == NULL) {
	    //APP_LOG(APP_LOG_LEVEL_DEBUG, "Can't allocate animation - stopped!");
        // nothing remains to do
	    return;
    }

    animation_set_duration(animation, sprite->pathStepDuration_ms);
    animation_set_delay(animation, 0);
    animation_set_curve(animation, sprite->curve);

    animation_set_handlers(animation, (AnimationHandlers) {
        .stopped = anim_stopped_handler
    }, spriteAnmimation);

    // start movement animation
    /*bool result = */animation_schedule(animation);
    //APP_LOG(APP_LOG_LEVEL_DEBUG, "Animation scheduled: %d", result);
}

/**
 * Draw SpriteLayer helper methods
 */

static void sprite_layer_draw(Layer *layer, GContext *ctx) {
	SpriteAnimation* spriteAnmimation = (SpriteAnimation *) layer_get_data(layer);

    drawBitmap(ctx, spriteAnmimation->bitmap, GPointZero, true);
}

/**
 * Animate and move SpriteLayer interface method
 */

static void stopSpriteAnimation(SpriteAnimation* spriteAnmimation, bool finalized) {
    // set to first point of movement
    spriteAnmimation->currentPoint = 0;
    // stop apng animation
    finalizeTimer(&(spriteAnmimation->timer));
    // restart animation
    gbitmap_sequence_restart(spriteAnmimation->sequence);
    // mark sprite animation as finalized
    spriteAnmimation->finalized = finalized;

    if (finalized) {
        layer_set_hidden(spriteAnmimation->layer, true);
    }
}


void startSpriteLayer(Layer* spriteLayer) {
    SpriteAnimation* spriteAnmimation = (SpriteAnimation *) layer_get_data(spriteLayer);

    // stop currently running animation
    stopSpriteAnimation(spriteAnmimation, false);

    // start apng animation
    reinitializeTimer(&(spriteAnmimation->timer), spriteAnmimation->timer.timeout_ms);

    if (spriteAnmimation->sprite->path != NULL) {
		// start movement animation
		nextSpriteMovement(spriteAnmimation);
    }
}

/**
 * Create/Destroy SpriteLayer interface methods
 */

Layer* createSpriteLayer(Layer* parentLayer, Sprite *sprite) {
    // allocate sequence
    GBitmapSequence *sequence = gbitmap_sequence_create_with_resource(sprite->resourceID);

	GSize size = gbitmap_sequence_get_bitmap_size(sequence);

    // allocate layer
    Layer *spriteLayer = layer_create_with_data((GRect) { .origin = getAbsolutePoint(sprite->x_center, sprite->y_center, size, sprite->path, 0), .size = size }, sizeof(SpriteAnimation));
    if (parentLayer) {
		layer_add_child(parentLayer, spriteLayer);
	}
	layer_set_update_proc(spriteLayer, sprite_layer_draw);

    // initialize SpriteAnimation
	SpriteAnimation* spriteAnmimation = (SpriteAnimation *) layer_get_data(spriteLayer);

	spriteAnmimation->sprite           = sprite;

    spriteAnmimation->layer            = spriteLayer;

    // general movement information
    spriteAnmimation->repetitions      = sprite->repetitions;

	// apng animation
	spriteAnmimation->sequence         = sequence;
	spriteAnmimation->bitmap           = gbitmap_create_blank(size, GBitmapFormat8Bit);
	spriteAnmimation->timer.timeout_ms = sprite->sequenceDuration_ms;
	spriteAnmimation->timer.data       = spriteAnmimation;
	spriteAnmimation->timer.callback   = &nextSpriteFrame;

	return spriteLayer;
}

void destroySpriteLayer(Layer** spriteLayer) {
    if (*spriteLayer) {
        SpriteAnimation* spriteAnmimation = (SpriteAnimation *) layer_get_data(*spriteLayer);

        // apng animation
        gbitmap_destroy(spriteAnmimation->bitmap);
        gbitmap_sequence_destroy(spriteAnmimation->sequence);

        // movement animation
        // nothing remains to do (is done in anim_stopped_handler())

        // cleanup layer
        destroyLayer(spriteLayer);
    }
}
