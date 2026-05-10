/*
 * heart_beat_task.h
 *
 *  Created on: 9 May 2026
 *      Author: khans
 */

#include "esp_http_server.h"

extern int sse_client_fd;
extern httpd_handle_t server;

void heartbeat_task(void *pvParameters);
