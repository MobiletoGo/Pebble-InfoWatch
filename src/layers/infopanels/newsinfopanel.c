/*
 * newsinfopanel.c
 *
 *  Created on: 08.02.2014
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

#include "controls/languagemanager.h"

#include "layers/infopanellayer.h"

#include "newsinfopanel.h"



#define MAX_PROVIDERS 3

#ifdef PBL_PLATFORM_EMERY
	#define MAX_NEWS_LENGTH 220
#else
	#define MAX_NEWS_LENGTH 160
#endif

#ifndef PBL_PLATFORM_APLITE
	#define MAX_NEWS 24
#else
	#define MAX_NEWS 8
#endif



// UI elements
static Layer *layer = NULL;
static InfoPanelVisibility *visibility;

// Define switch timer
static HDTimer switchTimer;

// news data array
typedef struct {
	char content[MAX_NEWS_LENGTH];
} Info;

static Info infoList[MAX_NEWS];
static uint numInfos[MAX_PROVIDERS];
static uint currentShownInfo[MAX_PROVIDERS];

static uint newsProviderCount = MAX_PROVIDERS; // allowed are 0 ... MAX_PROVIDERS providers

static uint currentAdditionalProviderIndex = 0;
static uint currentProviderIndex = 0;

static char newsText[MAX_NEWS_LENGTH] =	"";



/**
 * Do switch news stuff
 */

static Info* getNews(uint providerIndex, uint index);

static void initializeNewsText(uint providerIndex) {
	STRLCPY(newsText, getNews(providerIndex, currentShownInfo[providerIndex])->content);
	//APP_LOG(APP_LOG_LEVEL_DEBUG, "init >%s<", newsText);
}

static void switchToNextInfo(uint providerIndex) {
	currentShownInfo[providerIndex] = (currentShownInfo[providerIndex] + 1) % numInfos[providerIndex];
}

/**
 * Internal methods for processing multi provider handling
 */

static uint getNewsCount() {
    return newsProviderCount > 0 ? MAX_NEWS / newsProviderCount : 0;
}

static Info* getNews(uint providerIndex, uint index) {
	//APP_LOG(APP_LOG_LEVEL_DEBUG, "infoList[%d], providerIndex: %d, getNewsCount: %d, index: %d", providerIndex*getNewsCount() + index, providerIndex, getNewsCount(), index);
	return &infoList[providerIndex >= newsProviderCount ? 0 : providerIndex*getNewsCount() + index];
}

void cleanupAllNews() {
	for (uint i=0; i < newsProviderCount; i++) {
		cleanupNews(i);
	}
}

/**
 * Set data methods
 */

void setNewsProviderCount(uint value) {
	if (value > MAX_PROVIDERS || newsProviderCount == value) {
		// nothing remains to do
		return;
	}

	cleanupAllNews();

	newsProviderCount = value;
}

void addInfo(uint providerIndex, uint index, const char* content) {
	if (providerIndex>=newsProviderCount || index >= getNewsCount() || strlen(content) == 0) {
		// nothing remains to do
		return;
	}

	if (index == 0) {
		// new data
		cleanupNews(providerIndex);
	}
    // add new News
	STRLCPY(getNews(providerIndex, numInfos[providerIndex])->content, content);
	numInfos[providerIndex]++;
}

void setNewsSwitchDelay(uint value) {
	switchTimer.timeout_ms = value * 1000;
}

bool setDummyNewsData(uint providerIndex) {
	if (providerIndex >= newsProviderCount) {
		// nothing remains to do
		return false;
	}

	// load tokens out of resource file
	for(uint i = 0; i<3; i++) {
		addInfo(providerIndex, i, getNextToken(i == 0 ? (int) providerIndex + 100 : -1, ""));
	}
    setGotData();

    return false;
}

/**
 * Standard InfoPanel interface methods
 */

void cleanupNews(uint providerIndex) {
    if (providerIndex >= newsProviderCount) {
        // nothing remains to do
        return;
    }

	for (uint i=0; i < getNewsCount(); i++) {
		STRLCPY(getNews(providerIndex, i)->content, "Until now no News to show - yet.");
	}

	numInfos[providerIndex]		    = 0;
	currentShownInfo[providerIndex]	= 0;
}

bool hasNews(uint providerIndex) {
	return (providerIndex>=newsProviderCount) ? false : numInfos[providerIndex] > 0;
}

/**
 * Draw InfoPanel interface methods
 */

void drawNewsInfoPanel(GContext *ctx, bool unobstructed) {
	if (visibility->isAdditionalShown && visibility->isLayerShown) {
#if PBL_PLATFORM_EMERY
		drawInfoTextbox(ctx, false, unobstructed, unobstructed, unobstructed ? FULL_CONTENT_FRAME : OBSCURED_ADDITIONAL_CONTENT_FRAME, NULL, getFontSmall(), GTextAlignmentLeft, newsText, -2);
#else
		drawInfoTextbox(ctx, false, unobstructed, unobstructed, unobstructed ? FULL_CONTENT_FRAME : OBSCURED_ADDITIONAL_CONTENT_FRAME, NULL, getFontSmall(), GTextAlignmentLeft, newsText, 1);
#endif
	}
	else if (visibility->isLayerShown) {
#if PBL_PLATFORM_EMERY
		drawInfoTextbox(ctx, false, true, true, unobstructed ? DEFAULT_CONTENT_FRAME : OBSCURED_CONTENT_FRAME, NULL, unobstructed ? getFontSmall() : getFontTiny(false), GTextAlignmentLeft, newsText, unobstructed ? -1 : 2);
#else
		drawInfoTextbox(ctx, false, unobstructed, true, unobstructed ? DEFAULT_CONTENT_FRAME : OBSCURED_CONTENT_FRAME, NULL, unobstructed ? getFontSmall() : getFontTiny(false), GTextAlignmentLeft, newsText, 1);
#endif
	}
	else if (visibility->isAdditionalShown) {
		drawInfoTextbox(ctx, false, false, false, ADDITIONAL_CONTENT_FRAME, NULL, getFontTiny(false), GTextAlignmentLeft, newsText, 0);
	}
}

/**
 * HDTimer interface methods
 */

static bool switchInfo() {
	if (visibility->isLayerShown) {
		initializeNewsText(currentProviderIndex);
		markLayerDirty(layer);
		switchToNextInfo(currentProviderIndex);
	}
	else if (visibility->isAdditionalShown) {
		initializeNewsText(currentAdditionalProviderIndex);
		markLayerDirty(layer);
		switchToNextInfo(currentAdditionalProviderIndex);
	}

	return visibility->isLayerShown || visibility->isAdditionalShown;
}

/**
 * Create/Destroy InfoPanel interface methods
 */

void createNewsInfoPanel(Layer *infoPanelLayer, InfoPanelVisibility *infoPanelVisibility) {
	// initialize local data structures
    setNewsSwitchDelay(20);
	switchTimer.callback 	= &switchInfo;

	cleanupAllNews();

    // initialize assigned layer
    layer      = infoPanelLayer;
    visibility = infoPanelVisibility;
}

void prepareShowNewsInfoPanel(uint providerIndex, bool isLayerShown) {
    if (providerIndex >= newsProviderCount) {
        // nothing remains to do
        return;
    }

	if (isLayerShown) {
		currentProviderIndex           = providerIndex;
	}
	else {
		currentAdditionalProviderIndex = providerIndex;
	}

    // start timer
	reinitializeTimer(&switchTimer, 1);
}

void finalizedShowNewsInfoPanel() {
    // start timer maybe one time
	reinitializeTimer(&switchTimer, 1);
}

void destroyNewsInfoPanel() {
	// stop timer
	finalizeTimer(&switchTimer);
}
