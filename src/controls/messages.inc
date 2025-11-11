/*
 * messagehandler.inc
 *
 *  Created on: 12.06.2014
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

// Note: includes of infopanels aren't necessary because they are soon
// included in options.inc ;)

#define APPMESSAGE_INBOUND_SIZE		768
#define APPMESSAGE_OUTBOUND_SIZE	64



// Note: individual message distribution
void distributeMessages() {
    // now all data provider requests are handled
    if (weatherContentTuple) {
        // got weather data
        cleanupWeather(0);

        StringBuffer stringBuffer;
        stringBuffer.buffer = weatherContentTuple->value->cstring;

        // set weather units
        setUnits(getNextTokenFromBuffer(&stringBuffer, ""),  /* temperature unit */
                 getNextTokenFromBuffer(&stringBuffer, "")); /* length unit */

        setWeatherData(atoi(getNextTokenFromBuffer(&stringBuffer, "18")),  /* iconID */
                       getNextTokenFromBuffer(&stringBuffer, ""),          /* temperature */
                       getNextTokenFromBuffer(&stringBuffer, ""),          /* max temperature */
                       getNextTokenFromBuffer(&stringBuffer, ""),          /* min temperature */
                       getNextTokenFromBuffer(&stringBuffer, ""),          /* sunrise */
                       getNextTokenFromBuffer(&stringBuffer, ""),          /* sunset */
                       getNextTokenFromBuffer(&stringBuffer, ""),          /* sunhours */
                       getNextTokenFromBuffer(&stringBuffer, ""));         /* location */

        setGotData();
    }
    else if (forecastContentTuple) {
        // got weather forecast data
        // index 0 calls cleanup (internal)
        StringBuffer stringBuffer;
        stringBuffer.buffer = forecastContentTuple->value->cstring;

        uint count = atoi(getNextTokenFromBuffer(&stringBuffer, "0"));
        for(uint i = 0; i<count; i++) {
            addForecast(i, atoi(getNextTokenFromBuffer(&stringBuffer, "0")),  /* rain value */
                           atoi(getNextTokenFromBuffer(&stringBuffer, "0")),  /* rain probability */
                           atoi(getNextTokenFromBuffer(&stringBuffer, "0")),  /* temperature */
                           atoi(getNextTokenFromBuffer(&stringBuffer, "0"))); /* sun */
        }

        setGotData();
    }
    else if (stockContentTuple) {
        // got stock data
        // index 0 calls cleanup (internal)
        StringBuffer stringBuffer;
        stringBuffer.buffer = stockContentTuple->value->cstring;

        uint count = atoi(getNextTokenFromBuffer(&stringBuffer, "0"));
        for(uint i = 0; i<count; i++) {
            addStock(i, getNextTokenFromBuffer(&stringBuffer, ""),  /* stockName */
                        getNextTokenFromBuffer(&stringBuffer, ""),  /* stockValue */
                        getNextTokenFromBuffer(&stringBuffer, "")); /* stockChangeRate */
        }

        setGotData();
    }
    else if (providerIDTuple &&
             indexTuple &&
             newsContentTuple) {
        // got news data
        // index 0 calls cleanup (internal)
        addInfo(providerIDTuple->value->uint8, indexTuple->value->uint8, newsContentTuple->value->cstring);

        setGotData();
    }
    else if (dateContentTuple) {
        // got public holiday data
        // index 0 calls cleanup (internal)
        StringBuffer stringBuffer;
        stringBuffer.buffer = dateContentTuple->value->cstring;

        uint count = atoi(getNextTokenFromBuffer(&stringBuffer, "0"));
        for(uint i = 0; i<count; i++) {
            addPublicHoliday(i, atoi(getNextTokenFromBuffer(&stringBuffer, "0")),   /* date */
                                getNextTokenFromBuffer(&stringBuffer, ""));         /* name */
        }

        setGotData();
    }
}