# ESP32 Webserver Control Over Browser
based on Simple HTTP Server Example  in ESP-IDF              
                                              
**Board:** ESP32-CAM  
**IDE:** Espressif-IDE

This project demonstrates fundamental IoT concepts using an ESP32 web server to control an LED through a browser over Wi-Fi, with mDNS support and real-time connection monitoring.

> **Note:** You need to configure your own Wi-Fi SSID and password in `sdkconfig`.

This entire communication process takes place within a **Local Area Network (LAN)**.

---

# Process

### 1. Connect the client device to Wi-Fi
Our client device (browser) connects to a Wi-Fi network and receives an IP address via **DHCP**.

### 2. Connect ESP32 to Wi-Fi
The ESP32 also connects to the same Wi-Fi network using the `esp_wifi` library.

### 3. mDNS provides a stable address
**mDNS** is used to create a stable local domain name (`ledpanel.local`).

Even if the ESP32 receives a different IP address from DHCP, we can still access the web server using this domain name. This also provides a more user-friendly interface.

### 4. Browser sends HTTP request
We enter the domain name into the browser, which sends an HTTP request using **fetch**.

### 5. Server responds with the main page
If conditions are met, the web server responds and sends the **root page** (`index.html`).

### 6. Main page appears in browser

<img width="543" height="268" alt="Main page" src="https://github.com/user-attachments/assets/670e1dfa-02ff-4785-b5c5-5f6a38ee5ef7" />

---

### 7. Button sends LED control requests
The button is designed to send HTTP requests via **fetch**.

These requests are routed to the appropriate handler using **URI endpoints**.

### 8. URI handlers
Each function has its own URI:

- `/led/on`
- `/led/off`
- `/led/state`

### 9. SSE heartbeat monitoring
**Server-Sent Events (SSE)** (one-way communication) are used to implement a **heartbeat** mechanism to monitor whether communication between the client and server is still active.

### 10. Ping mechanism
The server periodically sends dummy data (**ping**) to confirm that the connection is still alive.

If communication is lost:

<img width="578" height="249" alt="Reconnect status" src="https://github.com/user-attachments/assets/bf5ac232-7cd8-41d4-9c89-664415b7918a" />

---

### 11. Self-healing reconnection
The browser automatically attempts to reconnect by sending HTTP requests at regular intervals.

This behavior can be considered a **self-healing** mechanism.

### 12. LED ON state

<img width="479" height="238" alt="LED on state" src="https://github.com/user-attachments/assets/2d2277fe-5e2f-434d-9872-e27f0a5756e3" />

---

# Technologies Used

- ESP32
- ESP-IDF
- Embedded HTTP Server
- Wi-Fi
- mDNS
- Server-Sent Events (SSE)
- HTML
- FreeRTOS
- LwIP TCP/IP Stack
- HTML
- JavaScript, 
- CSS
