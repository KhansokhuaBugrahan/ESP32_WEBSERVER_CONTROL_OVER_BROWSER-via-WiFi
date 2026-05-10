set(requires esp-tls nvs_flash esp_netif esp_http_server)
idf_build_get_property(target IDF_TARGET)

if(${target} STREQUAL "linux")
    list(APPEND requires esp_stubs protocol_examples_common)
else()
    list(APPEND requires esp_wifi esp_eth)
endif()

idf_component_register(SRCS "main.c"
					        "Src/web_server.c"
					        "Src/web_handlers.c"
					        "Src/heart_beat_task.c"
					        "Src/mDNS_service.c"
                    INCLUDE_DIRS "."
                    			 "Inc"	
                    PRIV_REQUIRES ${requires} driver mdns
                    EMBED_FILES "index.html" "favicon.png"
                    )
                    

