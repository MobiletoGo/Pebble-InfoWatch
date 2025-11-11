/*
 * fontfactory.h
 *
 *  Created on: 06.03.2014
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

#include <pebble.h>
#include "features.inc"



/**
 * Get fonts
 */

GFont getFontTiny(bool multilanguage);

GFont getFontSmall();

GFont getFontMedium(bool multilanguage);

GFont getFontTall();

GFont getFontBig();

/**
 * Initialize message system
 */

void font_init(void);

void font_unload(void);
