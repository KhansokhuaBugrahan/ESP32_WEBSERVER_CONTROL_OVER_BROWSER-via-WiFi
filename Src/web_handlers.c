/*
 * web_handlers.c
 *
 *  Created on: 9 May 2026
 *      Author: khans
 */
 

#include "web_handlers.h"
#include "driver/gpio.h"
#include "esp_log.h"
#include "heart_beat_task.h"
#include "mDNS_service.h"
#include "web_server.h"

uint8_t led_status = 0;

static esp_err_t led_off_handler(httpd_req_t *req)
{
    gpio_set_level(GPIO_NUM_2, 0);   // LED OFF
	led_status = 0;
	httpd_resp_set_type(req, "text/plain"); // 
		
	httpd_resp_send(req, "LED OFF", HTTPD_RESP_USE_STRLEN); 
	
		
    return ESP_OK;
}
const httpd_uri_t led_off = {
    .uri = "/led/off",
    .method = HTTP_GET,
    .handler = led_off_handler
};

static esp_err_t led_on_handler(httpd_req_t *req)
{
    gpio_set_level(GPIO_NUM_2, 1);   // LED ON
	led_status = 1;
	httpd_resp_set_type(req, "text/plain"); // 
	httpd_resp_send(req, "LED ON", HTTPD_RESP_USE_STRLEN); 
				 
    return ESP_OK;
}
const httpd_uri_t led_on = {
    .uri = "/led/on",
    .method = HTTP_GET,
    .handler = led_on_handler
};

static esp_err_t led_state_handler(httpd_req_t *req)
{       
    const char* resp_str = (led_status == 1) ? "LED ON" : "LED OFF";

    httpd_resp_send(req, resp_str, HTTPD_RESP_USE_STRLEN);
    return ESP_OK;
}
const httpd_uri_t led_state = {
    .uri = "/led/state",
    .method = HTTP_GET,
    .handler = led_state_handler
};


static esp_err_t sse_handler(httpd_req_t *req) {
    // 1. Gerekli başlıkları (headers) ayarla
    httpd_resp_set_type(req, "text/event-stream");
    httpd_resp_set_hdr(req, "Cache-Control", "no-cache");
    httpd_resp_set_hdr(req, "Connection", "keep-alive");
    // CORS hatası almamak için (gerekliyse):
    httpd_resp_set_hdr(req, "Access-Control-Allow-Origin", "*");

    // 2. İlk onay mesajını (handshake) gönder
//    const char* start_msg = "data: connected\n\n";
//    httpd_resp_send_chunk(req, start_msg, strlen(start_msg));

    // 3. Bu isteğin soket numarasını kaydet (İleride veri basmak için)
      sse_client_fd = httpd_req_to_sockfd(req); 
	  const char* start_msg = "data: connected\n\n";
  	  httpd_resp_send_chunk(req, start_msg, strlen(start_msg));
    // DİKKAT: return ESP_OK diyoruz ama 'keep-alive' sayesinde kütüphane hattı kapatmıyor.
    return ESP_OK;
}
const httpd_uri_t events = {
	
	.uri = "/events",
    .method = HTTP_GET,
    .handler = sse_handler
};


static esp_err_t main_url(httpd_req_t *req)
{
     const size_t index_html_size = (index_html_end - index_html_start);

    httpd_resp_set_type(req, "text/html");
   
   return httpd_resp_send(req, (const char *)index_html_start, index_html_size);

};
 const httpd_uri_t root = {
    .uri       = "/",
    .method    = HTTP_ANY,
    .handler   = main_url,                            
    /* Let's pass response string in user
     * context to demonstrate it's usage */  
};

 void disconnect_handler(void* arg, esp_event_base_t event_base,
                               int32_t event_id, void* event_data)
{
    httpd_handle_t* server = (httpd_handle_t*) arg;
    if (*server) {
        ESP_LOGI(TAG, "Stopping webserver");
        if (stop_webserver(*server) == ESP_OK) {
            *server = NULL;
        } else {
            ESP_LOGE(TAG, "Failed to stop http server");
        }
    }
}

 void connect_handler(void* arg, esp_event_base_t event_base,
                            int32_t event_id, void* event_data)
{
    httpd_handle_t* server = (httpd_handle_t*) arg;
    if (*server == NULL) {
        ESP_LOGI(TAG, "Starting webserver");
        *server = start_webserver();
    }
}

esp_err_t favicon_get_handler(httpd_req_t *req) {
    const size_t favicon_size = (favicon_end - favicon_start);
    
    // Tarayıcıya bunun bir görsel olduğunu söylemelisin
    httpd_resp_set_type(req, "image/png"); 
    
    // Binary veriyi gönder
    httpd_resp_send(req, (const char *)favicon_start, favicon_size);
    return ESP_OK;
}

// Handler'ı kaydetme (Server başlatma kısmına ekle)
const httpd_uri_t favicon_uri = {
    .uri       = "/favicon.png", // HTML'deki href ile aynı olmalı
    .method    = HTTP_GET,
    .handler   = favicon_get_handler,
    .user_ctx  = NULL
};


