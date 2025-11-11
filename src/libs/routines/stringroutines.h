/*
 * stringroutines.h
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

#pragma once

#include "libroutines.h"



#define STRLCPY(dst, src) (strlcpy(dst, src, sizeof(dst)))
#define xsprintf(dst, fmt, ...) (snprintf(dst, sizeof(dst), fmt, __VA_ARGS__))



typedef struct {
    char* buffer;
} StringBuffer;

/**
 * String helper methods
 */

size_t strlcpy(char* dst, const char* src, size_t bufsize);

char *strduplicate(const char *value);

void insertCharAtPosition(char *dst, const char *src, u_int rightPosition, char letter);

/**
 * Method to parse long strings of tokens delimed by |
 */

const char* getNextTokenFromBuffer(StringBuffer *stringBuffer, const char* defaultValue);
