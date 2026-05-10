/*
 * mDNS_service.c
 *
 *  Created on: 10 May 2026
 *      Author: khans
 */

#ifndef MAIN_MDNS_SERVICE_C_
#define MAIN_MDNS_SERVICE_C_


#include "esp_err.h"
#include "esp_http_server.h"
#include "esp_log.h"
#include "mdns.h"
#include "web_server.h"
#include "mDNS_service.h"

const char *TAG = "MDNS_SERVICE";

void start_mdns_service() {
    // 1. mDNS servisini başlat
    esp_err_t err = mdns_init();
    if (err != ESP_OK) {
        ESP_LOGE(TAG, "mDNS başlatılamadı: %d", err);
        return;
    }

    // 2. Cihazın adını belirle (Örn: ledpanel.local)
    mdns_hostname_set("ledpanel");
    ESP_LOGI(TAG, "mDNS Hostname: ledpanel.local");

    // 3. (İsteğe Bağlı) Cihazın ağdaki tam adını belirle
    mdns_instance_name_set("ESP32 Web Server");

    // 4. (İsteğe Bağlı) Bir HTTP servisi verdiğimizi ağa duyur
    mdns_service_add(NULL, "_http", "_tcp", 80, NULL, 0);
}


 esp_err_t stop_webserver(httpd_handle_t server)
{
    // Stop the httpd server
    return httpd_stop(server);
}

 

#endif /* MAIN_MDNS_SERVICE_C_ */
