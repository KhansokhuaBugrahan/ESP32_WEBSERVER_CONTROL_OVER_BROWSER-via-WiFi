/*
 * mDNS_service.h
 *
 *  Created on: 10 May 2026
 *      Author: khans
 */

#ifndef MAIN_MDNS_SERVICE_H_
#define MAIN_MDNS_SERVICE_H_

#include "esp_err.h"
#include "esp_http_server.h"

extern const char *TAG;

void start_mdns_service();
esp_err_t stop_webserver(httpd_handle_t server);
void disconnect_handler(void* arg, esp_event_base_t event_base,
                               int32_t event_id, void* event_data);
 void connect_handler(void* arg, esp_event_base_t event_base,
                            int32_t event_id, void* event_data);




#endif /* MAIN_MDNS_SERVICE_H_ */
