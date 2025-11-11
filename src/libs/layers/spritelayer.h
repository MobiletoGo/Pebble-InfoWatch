/*
 * spritelayer.h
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

#pragma once

#include "libs/routines/guielementroutines.h"



// sprite data structure
typedef struct {
    uint32_t resourceID;

    uint32_t sequenceDuration_ms; // sequence duration of apng

    // movement
    GPathInfo* path;
    int x_center;
    int y_center;

    AnimationCurve curve;
    uint32_t pathStepDuration_ms;

    uint repetitions;
} Sprite;

// sprite animation/ movement structure
typedef struct {
	// selected sprite picked out of sprite array
    Sprite* sprite;

    // new created layer where sprite is drawn into
    Layer* layer;

    // general movement information
    uint repetitions;
    bool finalized;

    // apng animation information
    GBitmapSequence *sequence;
    GBitmap *bitmap;
    HDTimer timer;

    // movement animation information
    uint currentPoint;
} SpriteAnimation;



/**
 * Animate and move SpriteLayer interface method
 */

void startSpriteLayer(Layer* spriteLayer);

/**
 * Create/Destroy SpriteLayer interface methods
 */

Layer* createSpriteLayer(Layer* parentLayer, Sprite *sprite);

void destroySpriteLayer(Layer** spriteLayer);
