/*
 * messagecontroller.c
 *
 *  Created on: 29.01.2014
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


#include "controls/options.inc"
#include "generated/appmessage.h"
#include "controls/messages.inc"

#include "messagecontroller.h"


#define CONFIGURATION_KEY           0

static char persistProperties[PERSISTPROPERTIES_LENGTH] = "";



// data
// flag indicates if initialization is in progress
static bool isInitialization = false;
// flag indicates if app resources are cleaned up
static bool isFinalized      = false;



/**
 * Persistent properties management
 */

static void setPropertyValue(const char* value) {
	char tmpProperties[PERSISTPROPERTIES_LENGTH] = "";
    STRLCPY(tmpProperties, persistProperties);

    snprintf(persistProperties, PERSISTPROPERTIES_LENGTH, strlen(persistProperties) > 0 ? "%s|%s" : "%s%s", tmpProperties, value);
}

static void setBasicConfiguration() {
    StringBuffer stringBuffer;
    stringBuffer.buffer = persistProperties;

    for (uint i = 0; i < getPropertyCount(); i++) {
    	properties[i].setValue(atoi(getNextTokenFromBuffer(&stringBuffer, properties[i].defaultValue)));
    }
}

void initPersistentProperties() {
    if (persist_exists(CONFIGURATION_KEY)) {
        persist_read_string(CONFIGURATION_KEY, persistProperties, PERSISTPROPERTIES_LENGTH);
        setBasicConfiguration();
    }
}

/*
 * translate error code to error message
 */

static char *translateError(AppMessageResult result) {
	switch (result) {
		case APP_MSG_SEND_TIMEOUT:
#ifdef SHORT_MESSAGES
			return "timeout";
#else
			return "got timeout";
#endif
		case APP_MSG_SEND_REJECTED:
#ifdef SHORT_MESSAGES
			return "rejected";
#else
			return "pebble rejected";
#endif
		case APP_MSG_NOT_CONNECTED:
#ifdef SHORT_MESSAGES
			return "connect";
#else
			return "not connected";
#endif
		case APP_MSG_BUSY:
#ifdef SHORT_MESSAGES
			return "busy";
#else
			return "pebble busy";
#endif
		case APP_MSG_BUFFER_OVERFLOW:
#ifdef SHORT_MESSAGES
			return "buffer";
#else
			return "low buffer";
#endif
		case APP_MSG_OUT_OF_MEMORY:
#ifdef SHORT_MESSAGES
			return "memory";
#else
			return "low memory";
#endif
#ifdef EXTENDED_APPMESSAGES
		case APP_MSG_OK:
			return "got an ok";
		case APP_MSG_APP_NOT_RUNNING:
			return "no app up";
		case APP_MSG_INVALID_ARGS:
			return "invalid args";
		case APP_MSG_ALREADY_RELEASED:
			return "message released";
		case APP_MSG_CALLBACK_ALREADY_REGISTERED:
			return "wrong callback";
		case APP_MSG_CALLBACK_NOT_REGISTERED:
			return "no callback";
		case APP_MSG_CLOSED:
			return "connection closed";
		case APP_MSG_INTERNAL_ERROR:
			return "internal error";
#endif
#ifdef SHORT_MESSAGES
		default: return "error";
#else
		default: return "error occurred";
#endif
	}
}

/**
 * request data
 */

bool sendRequestID(uint requestID) {
    DictionaryIterator *iterator;
    AppMessageResult result = app_message_outbox_begin(&iterator);

    if (iterator == NULL) {
        setRequestError(translateError(result));
        return false;
    }

    Tuplet requestIDTuplet = TupletInteger(APP_KEY_SELECTIONID, requestID);
    dict_write_tuplet(iterator, &requestIDTuplet);
    dict_write_end(iterator);

    app_message_outbox_send();

    return true;
}

bool isInitializationRunning() {
    return isInitialization;
}

/**
 * Callbacks of the appmessage system
 */

static void in_received_handler(DictionaryIterator *iterator, void *context) {
    if (isFinalized) {
        // nothing remains to do
        return;
    }

    setTuples(iterator);

    if (errorTuple) {
        // got server error
        setServerError(errorTuple->value->cstring);
    }
    else if (processingTuple) {
        // server is still processing request
        setStillProcessing(processingTuple->value->cstring);
    }
    else if (nodataTuple) {
        // server won't send data
        setNoDataWillBeSend(nodataTuple->value->cstring);
    }

    else if (!isInitialization && settingsContentTuple) {
        // got configuration
        isInitialization = true;
        stopInfoPanelProcessing();

        StringBuffer stringBuffer;
        stringBuffer.buffer = settingsContentTuple->value->cstring;

        // persistent properties handling
        STRLCPY(persistProperties, "");
        for (uint i = 0; i < getPropertyCount(); i++) {
        	setPropertyValue(getNextTokenFromBuffer(&stringBuffer, properties[i].defaultValue));
        }
        setPropertyValue("e"); // terminate string

        persist_write_string(CONFIGURATION_KEY, persistProperties);
        setBasicConfiguration();

        // transient properties handling
        setReloadDelay(atoi(getNextTokenFromBuffer(&stringBuffer, RELOAD)));
        setEndtime(atol(getNextTokenFromBuffer(&stringBuffer, ENDTIME)));

        startInfoPanelProcessing();
        isInitialization = false;
    }

    distributeMessages();
}

static void in_dropped_handler(AppMessageResult reason, void *context) {
    //APP_LOG(APP_LOG_LEVEL_DEBUG, "Incoming AppMessage from Pebble dropped, %d", reason);
    setRequestError(translateError(reason));
}

static void out_failed_handler(DictionaryIterator *failed, AppMessageResult reason, void *context) {
    //APP_LOG(APP_LOG_LEVEL_DEBUG, "Failed to send AppMessage to Phone, %d", reason);
    setRequestError(translateError(reason));
}

/**
 * Initialize/ finalize message system
 */

void initializeMessageController(void) {
    app_message_open(APPMESSAGE_INBOUND_SIZE, APPMESSAGE_OUTBOUND_SIZE);

    app_message_register_inbox_received(in_received_handler);
    app_message_register_inbox_dropped(in_dropped_handler);
    app_message_register_outbox_failed(out_failed_handler);

    // reduce sniff interval to prevent timeouts; maybe costs us a little to much battery lifetime? :|
    //app_comm_set_sniff_interval(SNIFF_INTERVAL_REDUCED);
}

void finalizedMessageController() {
    isFinalized = true;
}

