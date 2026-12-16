#ifndef SECRETS_H
#define SECRETS_H

// ==========================================
// 1. WLAN ZUGANGSDATEN
// ==========================================
const char* SECRET_WIFI_SSID = "DEIN_WLAN_NAME";
const char* SECRET_WIFI_PASS = "DEIN_WLAN_PASSWORT";

// ==========================================
// 2. INITIALER STANDORT (Default beim ersten Start)
// ==========================================
const char* SECRET_DEFAULT_CITY = "Usingen";
const char* SECRET_DEFAULT_LAT  = "50.3350";
const char* SECRET_DEFAULT_LON  = "8.5360";

// ==========================================
// 3. TANKERKÖNIG API-KEY (kostenlos untercreativecommons.tankerkoenig.de)
// ==========================================
const char* SECRET_TANKERKOENIG_KEY = "DEIN_TANKERKOENIG_API_KEY";

const char* SECRET_OTA_PASS = "DEIN_OTA_PSW"; // Eigenes OTA-Passwort

#endif // SECRETS_H
