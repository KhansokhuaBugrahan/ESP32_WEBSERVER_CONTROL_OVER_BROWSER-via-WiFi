/*
 * heart_beat_task.c
 *
 *  Created on: 9 May 2026
 *      Author: khans
 */


#include "esp_err.h"
#include "esp_http_server.h"
#include "esp_log.h"

#include "heart_beat_task.h"

int sse_client_fd = -1;
httpd_handle_t server = NULL;

void heartbeat_task(void *pvParameters) {
    while (1) {
        if (sse_client_fd != -1 && server != NULL) {
            const char* ping_msg = "data: ping\n\n";
           esp_err_t socketState =  httpd_socket_send(server, sse_client_fd, ping_msg, strlen(ping_msg), 0);
           
            if (socketState != ESP_OK) {
                // İŞTE BURASI KRİTİK:
                // 104 hatası veya başka bir hata aldığında fd'yi temizle
                ESP_LOGW("SSE", "Bağlantı koptu (Hata: %d), fd temizleniyor...", socketState);
                sse_client_fd = -1; 
            }
        }
        vTaskDelay(pdMS_TO_TICKS(2000));
    }
}

