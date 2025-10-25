#include "web_portal.h"
#include <WiFi.h>
#include <WebServer.h>

WebServer server(80);

void WebPortal::setup() {
  // Настройка WiFi в точке доступа (или используем уже подключённый)
  server.on("/", []() {
    server.send(200, "text/html", R"rawliteral(
      <!DOCTYPE html>
      <html>
      <head>
        <title>ESP32 Portal</title>
      </head>
      <body>
        <h1>ESP32 Web Portal</h1>
        <p>Выберите Wi-Fi сеть:</p>
        <form action="/connect" method="get">
          SSID: <input type="text" name="ssid"><br>
          Password: <input type="password" name="pass"><br>
          <input type="submit" value="Connect">
        </form>
        <p>OTA Update:</p>
        <form action="/update" method="post" enctype="multipart/form-data">
          <input type="file" name="update"><br>
          <input type="submit" value="Upload">
        </form>
      </body>
      </html>
    )rawliteral");
  });

  server.on("/connect", []() {
    String ssid = server.arg("ssid");
    String pass = server.arg("pass");
    server.send(200, "text/html", "<p>Попытка подключения к Wi-Fi: " + ssid + "</p>");
    WiFi.begin(ssid.c_str(), pass.c_str());
  });

  // Для OTA нужно будет добавить поддержку ESP32 HTTPUpdate
  // server.on("/update", HTTP_POST, [](){}, [](){}); // обрабатывать POST

  server.begin();
}

void WebPortal::loop() {
  server.handleClient();
}

void WebPortal::handle_client() {
  server.handleClient();
}
