#include <WiFi.h>
#include <HTTPClient.h>
#include "SPIFFS.h"
#include <WebServer.h>

const char* ssid = "MyOptimum 347c7nb";
const char* password = "copper-747-635";

// === EDIT THESE ===
// Replace with your PC IP and file paths
const char* base_url = "http://192.168.1.100:8000/";
const char* file_list[] = {
  "home-page.html",
  "home-page.css"
};
const int file_count = sizeof(file_list) / sizeof(file_list[0]);

WebServer server(80);

// Downloads a file from base_url + filename and saves it to SPIFFS
void downloadFile(const char* filename) {
  String full_url = String(base_url) + filename;
  HTTPClient http;
  http.begin(full_url);
  int httpCode = http.GET();

  if (httpCode == 200) {
    File file = SPIFFS.open(String("/") + filename, FILE_WRITE);
    if (file) {
      file.print(http.getString());
      file.close();
      Serial.printf("Saved %s to SPIFFS\n", filename);
    } else {
      Serial.printf("Failed to open %s for writing\n", filename);
    }
  } else {
    Serial.printf("Failed to download %s: %d\n", filename, httpCode);
  }
  http.end();
}

// Serve files from SPIFFS
void handleFileRequest(String path) {
  if (path == "/") path = "/index.html";

  String contentType = "text/plain";
  if (path.endsWith(".html")) contentType = "text/html";
  else if (path.endsWith(".css")) contentType = "text/css";
  else if (path.endsWith(".js")) contentType = "application/javascript";

  File file = SPIFFS.open(path, FILE_READ);
  if (!file) {
    server.send(404, "text/plain", "File not found");
    return;
  }
  server.streamFile(file, contentType);
  file.close();
}

void setup() {
  Serial.begin(115200);
  WiFi.begin(ssid, password);
  Serial.print("Connecting to WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500); Serial.print(".");
  }
  Serial.println("\nConnected. IP: " + WiFi.localIP().toString());

  if (!SPIFFS.begin(true)) {
    Serial.println("SPIFFS Mount Failed");
    return;
  }

  // Download all files once
  for (int i = 0; i < file_count; i++) {
    downloadFile(file_list[i]);
  }

  // Route all requests to file handler
  server.onNotFound([]() {
    handleFileRequest(server.uri());
  });

  server.begin();
  Serial.println("Web server started.");
}

void loop() {
  server.handleClient();
}
