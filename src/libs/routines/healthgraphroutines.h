/*
 * healthgraphroutines.h
 *
 *  Created on: 24.05.2016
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

#include "libs/routines/diagramroutines.h"



#ifdef HEALTH_UI

typedef struct {
	HealthMetric healthMetric;  // in case it's not used set it to NO_HEALTH_METRIC
	float valueDenominator;     // useful to e.g. convert provided secs values into minutes
	uint evaluationDuration;    // duration where extreme values are evaluated

	Bounds bounds;
	long value;
} HealthBoundedValue;

typedef struct {
	HealthMetric barHealthMetric;  // in case it's not used set it to NO_HEALTH_METRIC
	float barValueDenominator;      // useful to e.g. convert provided secs values into minutes

	HealthMetric lineHealthMetric; // in case it's not used set it to NO_HEALTH_METRIC
	float lineValueDenominator;     // useful to e.g. convert provided secs values into minutes

	Graph *graph;
} HealthGraph;

typedef struct {
	uint currentTimeframe;

	uint maxValues;
	bool isDaily;

	HealthGraph firstHealthGraph;
	HealthGraph secondHealthGraph;
} DoubleHealthGraph;



/**
 * Helper method
 */

void initializeHealthGraphs(DoubleHealthGraph *healthGraphs, uint maxValues, bool isDaily);

/**
 * HealthBoundedValue management methods
 */

void getHealthValueOfDay(HealthBoundedValue *healthValue);

/**
 * DoubleGraph HealthMinuteData management methods
 */

void fillActivityGraphValues(DoubleGraph *doubleGraph, uint maxValues, int count, time_t start, time_t end);

/**
 * Set (Double-)HealthGraph data methods
 */

void setShownHealthGraphsValues(DoubleHealthGraph *healthGraphs, uint value);

void setHealthGraphsDailyMode(DoubleHealthGraph *healthGraphs, bool value);

/**
 * (Double-)HealthGraph management methods
 */

void cleanupHealthGraphs(DoubleHealthGraph *healthGraphs);

void getHealthGraphsData(DoubleHealthGraph *healthGraphs);

bool hasHealthGraphs(DoubleHealthGraph *healthGraphs);

#endif
