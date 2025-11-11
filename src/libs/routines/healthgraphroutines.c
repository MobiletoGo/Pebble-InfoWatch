/*
 * healthgraphroutines.c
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

#include "libs/routines/healthgraphroutines.h"



#ifdef HEALTH_UI


#define NO_HEALTH_METRIC		100 // selected high number (currently) not used as enum value by pebble



/**
 * Helper method
 */

static void initializeHealthGraph(HealthGraph *healthGraph) {
	healthGraph->barHealthMetric       = NO_HEALTH_METRIC;
	healthGraph->barValueDenominator   = 1;
	healthGraph->lineHealthMetric      = NO_HEALTH_METRIC;
	healthGraph->lineValueDenominator  = 1;
}

void initializeHealthGraphs(DoubleHealthGraph *healthGraphs, uint maxValues, bool isDaily) {
	healthGraphs->currentTimeframe = 1;

	healthGraphs->maxValues        = maxValues;
	healthGraphs->isDaily          = isDaily;

	initializeHealthGraph(&(healthGraphs->firstHealthGraph));
	initializeHealthGraph(&(healthGraphs->secondHealthGraph));
}

/**
 * HealthBoundedValue management methods
 */

void getHealthValueOfDay(HealthBoundedValue *healthValue) {
    // get value of current day
    time_t start = time_start_of_today();
    time_t end   = time(NULL);

    HealthServiceAccessibilityMask mask = health_service_metric_accessible(healthValue->healthMetric, start, end);
    healthValue->value = (mask & HealthServiceAccessibilityMaskAvailable) ? health_service_sum_today(healthValue->healthMetric) : 0;

    // unit converstation
    healthValue->value /= healthValue->valueDenominator;

    //APP_LOG(APP_LOG_LEVEL_DEBUG, "today value %ld", healthValue->value);

    // get max and min of last X days
    healthValue->bounds = (Bounds) { healthValue->value, healthValue->value };

    for (uint index = 0; index < healthValue->evaluationDuration; index++) {
        end    = start;
        start -= SECONDS_PER_DAY;

        mask = health_service_metric_accessible(healthValue->healthMetric, start, end);
        long value = (mask & HealthServiceAccessibilityMaskAvailable) ? health_service_sum(healthValue->healthMetric, start, end) : 0;

        // unit converstation
        value /= healthValue->valueDenominator;

        //APP_LOG(APP_LOG_LEVEL_DEBUG, "%d.) daily value %ld", index, value);

        setMaxAndMin(&(healthValue->bounds), value);
    }
}

/**
 * DoubleGraph HealthMinuteData management methods
 */

void fillActivityGraphValues(DoubleGraph *doubleGraph, uint maxValues, int count, time_t start, time_t end) {
	// fill data hour by hour backward
	const uint32_t records       = 180; // 3 * 60 minutes = 3 hours
    HealthMinuteData *minuteData = (HealthMinuteData*) malloc(records * sizeof(HealthMinuteData));

	for (int index = 0;  index < count; index++) {
		time_t currentTime = end; // step back minute for minute to sync returned values with graph arrays

		// we need additional time values because requested timeframe must not equal provided timeframe
		// only available values are returned - what you request maybe isn't what you get ;)
		time_t gotStart = start;
		time_t gotEnd   = end;

	    health_service_get_minute_history(minuteData, records, &gotStart, &gotEnd);

		int roughStepCount  = 0;
		int roughVMCCount   = 0;

		for(uint i = 0; i < 18; i++) {
			// summarize 3 hours a 6 "10 minute" intervals = 18 "10 minute" intervals
			int detailStepCount = 0;
			int detailVMCCount  = 0;

			for(uint j = 0; j < 10; j++) {
				// summarize 10 minutes
				uint position = i*10 + j;

				if (gotStart < currentTime && currentTime <= gotEnd && // current time is part of result set
				    !minuteData[position].is_invalid) {
					detailStepCount += minuteData[position].steps;       // value of minute
					detailVMCCount  += minuteData[position].vmc / 10000; // value of minute
				}
			}

			//APP_LOG(APP_LOG_LEVEL_DEBUG, "%d.) 10 minutes detail steps: %d, vmc: %d", maxValues - index, detailStepCount, detailVMCCount);

			if (index == 0 /*fill detailed graph*/) {
				// bar value is step count measured in steps; line value is vmc (Vector Magnitude Counts)
				setGraphValues(doubleGraph->secondGraph, i, detailStepCount, detailVMCCount);
			}

			roughStepCount += detailStepCount; // value of the 10 minute interval
			roughVMCCount  += detailVMCCount;  // value of the 10 minute interval

			currentTime -= SECONDS_PER_MINUTE; // minute per minute
		}

    	// bar value is step count measured in steps; line value is vmc (Vector Magnitude Counts)
        //APP_LOG(APP_LOG_LEVEL_DEBUG, "%d.) 3 hour rough steps: %d, vmc: %d", maxValues - index, roughStepCount, roughVMCCount );
        setGraphValues(doubleGraph->firstGraph, maxValues - 1 - index, roughStepCount, roughVMCCount);

	    end    = start;
	    start -= 3 * SECONDS_PER_HOUR;
	}

	free(minuteData);
}

/**
 * Set (Double-)HealthGraph data methods
 */

void setShownHealthGraphsValues(DoubleHealthGraph *healthGraphs, uint value) {
	// ensures that both graphs have same shown value size
	healthGraphs->firstHealthGraph.graph->shownValues  = value;
	healthGraphs->secondHealthGraph.graph->shownValues = value;
}

void setHealthGraphsDailyMode(DoubleHealthGraph *healthGraphs, bool value) {
	if (healthGraphs->isDaily != value) {
		cleanupHealthGraphs(healthGraphs);
	}

	healthGraphs->isDaily = value;
}

/**
 * (Double-)HealthGraph management methods
 */

static void resetHealthGraphsBounds(DoubleHealthGraph *healthGraphs) {
	// Note: maxValue is set to 3 (in case health metric is in usage) and minValue to 0 to ensure at least
	// an interval length of 3 whatever values are later on assigned
	healthGraphs->firstHealthGraph.graph->barBounds	  = (Bounds) { ( healthGraphs->firstHealthGraph.barHealthMetric   != NO_HEALTH_METRIC ? 3 : 0 ), 0 };
	healthGraphs->firstHealthGraph.graph->lineBounds  = (Bounds) { ( healthGraphs->firstHealthGraph.lineHealthMetric  != NO_HEALTH_METRIC ? 3 : 0 ), 0 };

	healthGraphs->secondHealthGraph.graph->barBounds  = (Bounds) { ( healthGraphs->secondHealthGraph.barHealthMetric  != NO_HEALTH_METRIC ? 3 : 0 ), 0 };
	healthGraphs->secondHealthGraph.graph->lineBounds = (Bounds) { ( healthGraphs->secondHealthGraph.lineHealthMetric != NO_HEALTH_METRIC ? 3 : 0 ), 0 };
}

void cleanupHealthGraphs(DoubleHealthGraph *healthGraphs) {
	resetGraph(healthGraphs->firstHealthGraph.graph);
	resetGraph(healthGraphs->secondHealthGraph.graph);

	resetHealthGraphsBounds(healthGraphs);
}

static void getHealthGraphValues(HealthGraph *healthGraph, uint index, time_t start, time_t end) {
	int barValue  = 0;
	int lineValue = 0;

	if ( healthGraph->barHealthMetric != NO_HEALTH_METRIC ) {
		HealthServiceAccessibilityMask mask1 = health_service_metric_accessible(healthGraph->barHealthMetric, start, end);
		barValue = (mask1 & HealthServiceAccessibilityMaskAvailable) ? health_service_sum(healthGraph->barHealthMetric, start, end) : 0;
	}

	if ( healthGraph->lineHealthMetric != NO_HEALTH_METRIC ) {
		HealthServiceAccessibilityMask mask2 = health_service_metric_accessible( healthGraph->lineHealthMetric, start, end);
		lineValue = (mask2 & HealthServiceAccessibilityMaskAvailable) ? health_service_sum( healthGraph->lineHealthMetric, start, end) : 0;
	}

    //APP_LOG(APP_LOG_LEVEL_DEBUG, "%d.) value %d and %d", index, barValue, lineValue);

    setGraphValues(healthGraph->graph, index, barValue  / healthGraph->barValueDenominator,
    		                                  lineValue / healthGraph->lineValueDenominator );
}

static void fillHealthGraphsValues(DoubleHealthGraph *healthGraphs, int count, time_t start, time_t end) {
	// fill data day by day/ hour by hour backward
	for (int index = healthGraphs->maxValues - 1;  ((int) healthGraphs->maxValues) - 1 - count <= index; index--) {
		getHealthGraphValues(&(healthGraphs->firstHealthGraph), index, start, end);
		getHealthGraphValues(&(healthGraphs->secondHealthGraph), index, start, end);

		end    = start;
		start -= (healthGraphs->isDaily ? SECONDS_PER_DAY : 3 * SECONDS_PER_HOUR);
	}
}

void getHealthGraphsData(DoubleHealthGraph *healthGraphs) {
    // get new data
	struct tm * time = getCurrentTime();

    uint newCurrentTimeframe = healthGraphs->isDaily ?  time->tm_wday :
    		                                           (time->tm_hour / 3 /* three hour steps */) + 1;

    bool newTimeFrame = (newCurrentTimeframe != healthGraphs->currentTimeframe);

    healthGraphs->currentTimeframe = newCurrentTimeframe;

	time_t end   = time_start_of_today() + (healthGraphs->isDaily ? SECONDS_PER_DAY : 3 * healthGraphs->currentTimeframe * SECONDS_PER_HOUR);
	time_t start = end                   - (healthGraphs->isDaily ? SECONDS_PER_DAY : 3 * SECONDS_PER_HOUR);

    if (hasHealthGraphs(healthGraphs)) {
    	// get last (two) new data record(s)
    	if (newTimeFrame) {
			// push array so that last index is available for new data record
    		resetHealthGraphsBounds(healthGraphs);
			pushGraph(healthGraphs->firstHealthGraph.graph, healthGraphs->maxValues);
			pushGraph(healthGraphs->secondHealthGraph.graph, healthGraphs->maxValues);
    	}

    	healthGraphs->firstHealthGraph.graph->numValues--; // necessary because reset of last value undesired increments numValues count ;)
    	healthGraphs->secondHealthGraph.graph->numValues--; // necessary because reset of last value undesired increments numValues count ;)

		fillHealthGraphsValues(healthGraphs, newTimeFrame ? 1 : 0, start, end);
    }
    else {
		// cleanup old data
    	cleanupHealthGraphs(healthGraphs);

		// get all data records
		fillHealthGraphsValues(healthGraphs, healthGraphs->maxValues - 1, start, end);
    }
}

bool hasHealthGraphs(DoubleHealthGraph *healthGraphs) {
	// test if at least one graph is fully filled
	return healthGraphs->firstHealthGraph.graph->numValues == healthGraphs->maxValues;
}

#endif
