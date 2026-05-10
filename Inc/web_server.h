/*
 * web_server.h
 *
 *  Created on: 9 May 2026
 *      Author: khans
 */

#ifndef MAIN_WEB_SERVER_H_
#define MAIN_WEB_SERVER_H_

#include "esp_http_server.h"

extern const uint8_t favicon_start[] asm("_binary_favicon_png_start");
extern const uint8_t favicon_end[]   asm("_binary_favicon_png_end");

httpd_handle_t start_webserver(void);

#endif /* MAIN_WEB_SERVER_H_ */
