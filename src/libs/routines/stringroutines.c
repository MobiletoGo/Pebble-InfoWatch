/*
 * stringroutines.c
 *
 *  Created on: 02.05.2014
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

#include "stringroutines.h"



size_t strlcpy(char* dst, const char* src, size_t bufsize) {
	size_t length = strlen(src);
	size_t result = length; /* Result is always the length of the src string */

	if(bufsize>0) {
	    if(length>=bufsize) {
	        length=bufsize-1;
	    }
	    if(length>0) {
	        memcpy(dst,src,length);
	    }
	    dst[length]='\0';
	}
	return result;
}

char *strduplicate(const char *value) {
    char *result;

    if (value == NULL || (result = (char *)saveMalloc(strlen(value)+1)) == NULL) {
        return NULL;
    }

    strlcpy(result, value, strlen(value)+1);

    return result;
}

void insertCharAtPosition(char *dst, const char *src, u_int rightPosition, char letter) {
	size_t length = strlen(src);
	u_int index   = 0;

	while(index < length) {
		if (length - rightPosition == index) {
			*dst++ = letter;
		}
		*dst++ = *src++;
		index++;
	}
	*dst = '\0';
}

/**
 * Method to parse long strings of tokens delimed by "|" character
 * in case no further token could be found the defaultValue is returned
 */

const char* getNextTokenFromBuffer(StringBuffer *stringBuffer, const char* defaultValue) {
    char* currentChar = stringBuffer->buffer;

    if (currentChar == NULL || strlen(currentChar) == 0) {
        stringBuffer->buffer = NULL;
        return defaultValue;
    }

    // search string
    while(*currentChar != '|' && *currentChar != '\0') {
        currentChar++;
    }

    // got token string
    char* token  = stringBuffer->buffer;
    *currentChar = '\0'; // finalize string

    // prepare next call
    stringBuffer->buffer = currentChar + 1;

    return token;
}
