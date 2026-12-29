#include "NetworkManager.h"

#include <DNSServer.h>
#include <WiFi.h>
#include "SettingsStore.h"

namespace {
DNSServer dnsServer;
const IPAddress kPortalIp(192, 168, 4, 1);
const IPAddress kSubnet(255, 255, 255, 0);
bool dnsStarted = false;
bool stationReported = false;
}

namespace NetworkManager {
void begin() {
  WiFi.persistent(false);
  WiFi.setSleep(false);
  WiFi.mode(SettingsStore::settings.homeSsid.isEmpty() ? WIFI_AP : WIFI_AP_STA);
  WiFi.softAPConfig(kPortalIp, kPortalIp, kSubnet);
  if (!WiFi.softAP(SettingsStore::settings.apSsid.c_str(),
                   SettingsStore::settings.apPassword.c_str(), 1, false, 4)) {
    Serial.println("ERROR: rover access point could not be started.");
    return;
  }
  dnsStarted = dnsServer.start(53, "*", kPortalIp);
  if (!dnsStarted) {
    Serial.println("ERROR: captive DNS responder could not be started.");
  }
  if (!SettingsStore::settings.homeSsid.isEmpty()) {
    WiFi.begin(SettingsStore::settings.homeSsid.c_str(),
               SettingsStore::settings.homePassword.c_str());
    Serial.printf("Starting optional home Wi-Fi connection for SSID: %s\n",
                  SettingsStore::settings.homeSsid.c_str());
  }
  Serial.printf("AP ready: %s at http://192.168.4.1/\n",
                SettingsStore::settings.apSsid.c_str());
}

void tick() {
  if (dnsStarted) {
    dnsServer.processNextRequest();
  }
  if (!stationReported && WiFi.status() == WL_CONNECTED) {
    stationReported = true;
    Serial.printf("Home Wi-Fi connected; portal also available at http://%s/\n",
                  WiFi.localIP().toString().c_str());
  }
}
}
