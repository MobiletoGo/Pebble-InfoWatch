/*
 * fontfactory.c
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

#include "languagemanager.h"

#include "fontfactory.h"



// data
static GFont fontTiny;
static GFont fontRussianTiny;
static GFont fontSmall;
static GFont fontMedium;
static GFont fontRussianMedium;
static GFont fontTall;
static GFont fontBig;



/**
 * Get fonts
 */

GFont getFontTiny(bool multilanguage) {
    return multilanguage && isRussian() ? fontRussianTiny : fontTiny;
}

GFont getFontSmall() {
    return fontSmall;
}

GFont getFontMedium(bool multilanguage) {
    return multilanguage && isRussian() ? fontRussianMedium : fontMedium;
}

GFont getFontTall() {
    return fontTall;
}

GFont getFontBig() {
    return fontBig;
}

/**
 * Initialize/ Deinitialize font system
 * the method ensures that fonts are only loaded once
 */

void font_init(void) {
    // Load the custom/ system fonts
#ifdef PBL_PLATFORM_EMERY
    fontTiny           = fonts_load_custom_font(resource_get_handle(RESOURCE_ID_TINY_13));
    fontRussianTiny    = fonts_load_custom_font(resource_get_handle(RESOURCE_ID_RUSSIAN_13));
    fontSmall          = fonts_get_system_font(FONT_KEY_GOTHIC_18);
    fontMedium         = fonts_load_custom_font(resource_get_handle(RESOURCE_ID_MEDIUM_18));
    fontRussianMedium  = fonts_load_custom_font(resource_get_handle(RESOURCE_ID_RUSSIAN_18));
    fontTall           = fonts_load_custom_font(resource_get_handle(RESOURCE_ID_TALL_45));
    fontBig            = fonts_load_custom_font(resource_get_handle(RESOURCE_ID_BIG_58));
#else
    fontTiny           = fonts_load_custom_font(resource_get_handle(RESOURCE_ID_TINY_10));
    fontRussianTiny    = fonts_load_custom_font(resource_get_handle(RESOURCE_ID_RUSSIAN_10));
    fontSmall          = fonts_get_system_font(FONT_KEY_GOTHIC_14);
    fontMedium         = fonts_load_custom_font(resource_get_handle(RESOURCE_ID_MEDIUM_15));
    fontRussianMedium  = fonts_load_custom_font(resource_get_handle(RESOURCE_ID_RUSSIAN_14));
    fontTall           = fonts_load_custom_font(resource_get_handle(RESOURCE_ID_TALL_35));
    fontBig            = fonts_load_custom_font(resource_get_handle(RESOURCE_ID_BIG_45));
#endif
}

void font_unload(void) {
    fonts_unload_custom_font(fontBig);
    fonts_unload_custom_font(fontTall);
    fonts_unload_custom_font(fontRussianMedium);
    fonts_unload_custom_font(fontMedium);
    fonts_unload_custom_font(fontRussianTiny);
    fonts_unload_custom_font(fontTiny);
}
