/*
 * web_handlers.h
 *
 *  Created on: 9 May 2026
 *      Author: khans
 */

#ifndef MAIN_WEB_HANDLERS_H_
#define MAIN_WEB_HANDLERS_H_

#include <stdint.h>
#include <esp_http_server.h>

extern uint8_t led_status;
extern const uint8_t index_html_start[] asm("_binary_index_html_start");
extern const uint8_t index_html_end[]   asm("_binary_index_html_end");

/* URI descriptors visible to main.c */
extern const httpd_uri_t favicon_uri;
extern const httpd_uri_t root;
extern const httpd_uri_t led_off;
extern const httpd_uri_t led_on;
extern const httpd_uri_t led_state;
extern const httpd_uri_t events;

#endif
