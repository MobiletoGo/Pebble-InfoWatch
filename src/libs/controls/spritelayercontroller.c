/*
 * spritelayercontroller.c
 *
 *  Created on: 22.01.2016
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

#include "libs/controls/watchcontroller.h"

#include "spritelayercontroller.h"



#define SPRITE_COUNT            3



// UI elements
static SpriteLayer spriteLayer[SPRITE_COUNT];

// define activity timer
static HDTimer activityTimer;

// callback to determine next sprite
static Layer* (*determineSprite)(Sprite *sprite, bool dummyMode, uint allocatedSpriteLayerCount);

// attributes
static uint probability                 = 0; // unit percent
// Note: real activity probability - maybe depends on battery charging level (in case probability == 0)
static uint activityProbability         = 30; // unit percent
// flag indicates that activity during night is requested
static bool nightActivity               = false;

// flag indicates that dummy mode is set
static bool dummyMode                   = false;



/**
 * Set/ get data methods
 */

void setDummySpriteMode(bool value) {
	dummyMode = value;
}

void setNightActivity(uint value) {
	nightActivity = value;
}

void setChargePercent(uint value) {
	activityProbability = (probability == 0 ? value : probability);
}

void setProbability(uint value) {
	probability = value;

    // ensure that correct activityProbability is set
	BatteryChargeState chargeState = battery_state_service_peek();
	setChargePercent(chargeState.charge_percent);
}

bool isLowBatteryMode(uint value) {
	return probability == 0 && activityProbability <= value;
}

/**
 * SpriteLayer management
 */

static void destroyAllocatedSpriteLayers(bool onlyFinalized) {
    for (uint i = 0; i < SPRITE_COUNT; i++) {
        if(spriteLayer[i].layer) {
            SpriteAnimation* spriteAnmimation = (SpriteAnimation *) layer_get_data(spriteLayer[i].layer);

    	    if (!onlyFinalized || spriteAnmimation->finalized) {
        	    destroySpriteLayer(&(spriteLayer[i].layer));
        	}
        }
    }
}

static int getAvailableSpriteLayerIndex() {
    destroyAllocatedSpriteLayers(true);

    for (uint i = 0; i < SPRITE_COUNT; i++) {
        if (!spriteLayer[i].layer) return i;
    }

    return -1;
}

SpriteLayer* getAvailableSpriteLayer() {
    int spriteLayerIndex = getAvailableSpriteLayerIndex();

    return (spriteLayerIndex == -1 ? NULL : &spriteLayer[spriteLayerIndex]);
}

static uint getAllocatedSpriteLayerCount() {
    destroyAllocatedSpriteLayers(true);

    uint counter = 0;

    for (uint i = 0; i < SPRITE_COUNT; i++) {
        if (spriteLayer[i].layer) {
            counter++;
        }
    }

    return counter;
}

static bool isSpriteStillinUsage(Sprite *sprite) {
    destroyAllocatedSpriteLayers(true);

    for (uint i = 0; i < SPRITE_COUNT; i++) {
        if (spriteLayer[i].layer &&
        	spriteLayer[i].sprite.resourceID == sprite->resourceID) {
        	return true;
        }
    }

    return false;
}

void stopAllSpriteLayers() {
    // stops all currently running animations
    animation_unschedule_all();
    // note: the registered anim_stopped_handler() of each animation ensures that
    // spriteAnmimation->finalized is set to true which in turn ensures that the spriteLayers
    // get cleaned up by the call of
    destroyAllocatedSpriteLayers(true);
}

/**
 * HDTimer interface methods
 */

static bool startActivity() {
	BatteryChargeState chargeState = battery_state_service_peek();
    struct tm *time                = getCurrentTime();

    if (quiet_time_is_active()) {
    	// nothing remains to do
        //APP_LOG(APP_LOG_LEVEL_DEBUG, "Quit time - action suppressed.");
    	return true;
    }

    // in case watch is not charged, isn't visible, paused or heavily moved,
    // we have a low activity properbility,
    // we are in dummy mode or during the night reduce activity
    if (chargeState.is_charging) {
    	if (rand() % 2) {
        	// nothing remains to do
            //APP_LOG(APP_LOG_LEVEL_DEBUG, "Charging but action suppressed.");
        	return true;
    	}
    }
    else {
        // Note: order is important (see isWatchPaused() reset implementation)
    	if (isWatchPaused() || !isWatchVisible() || isWatchHeavilyMoved()) {
			// nothing remains to do
			//APP_LOG(APP_LOG_LEVEL_DEBUG, "No consumer - action suppressed.");
			return true;
    	}
    	else if (rand() % 140 >= (int) activityProbability) {
			// nothing remains to do
			//APP_LOG(APP_LOG_LEVEL_DEBUG, "Decided to suppress action.");
			return true;
    	}
    	else if ((dummyMode || (!nightActivity && (time->tm_hour > 21 || time->tm_hour < 7))) &&
    		     rand() % 3 == 0) {
			// nothing remains to do
			//APP_LOG(APP_LOG_LEVEL_DEBUG, "Dummy or night activity - action suppressed.");
			return true;
    	}
    }

	// get free sprite layer
	SpriteLayer *spriteLayer = getAvailableSpriteLayer();

    if (spriteLayer == NULL) {
        // sprites are blocked or no remaining layer for a sprite - nothing remains to do
        return true;
    }

    Sprite *sprite     = &(spriteLayer->sprite);
    Layer *parentLayer = determineSprite(sprite, dummyMode, getAllocatedSpriteLayerCount());

    if (parentLayer && !isSpriteStillinUsage(sprite)) {
        // initialize/ start new sprite
        spriteLayer->layer = createSpriteLayer(parentLayer, sprite);

        //APP_LOG(APP_LOG_LEVEL_DEBUG, "Start Sprite with Resource-ID %d", sprite->resourceID);
        startSpriteLayer(spriteLayer->layer);
    }
    else {
        //APP_LOG(APP_LOG_LEVEL_DEBUG, "No sprite selected or sprite still in usage.");
    }

    return true;
}

/**
 * Initialize/ finalize spritelayercontroller
 */

void initializeSpriteLayerController(Layer* (*determineSpriteCallback)(Sprite *sprite, bool dummyMode, uint allocatedSpriteLayerCount)) {
	// initialize local data structures
	determineSprite = determineSpriteCallback;

    // initialize sprite layers
    for (uint i = 0; i < SPRITE_COUNT; i++) {
        spriteLayer[i].layer = NULL;
    }

    // initialize and start timers
    activityTimer.timeout_ms        = 5 * 1000; // ever 5 secs
    activityTimer.callback          = &startActivity;
    reinitializeTimer(&activityTimer, activityTimer.timeout_ms);
}

void finalizedSpriteLayerController() {
    // finalize timers
    finalizeTimer(&activityTimer);

    // Destroy layers
    stopAllSpriteLayers();
}
