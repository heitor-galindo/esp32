#include "Time/TimeManager.h"
#include "Config/Config.h"

void TimeManager::begin()
{
    configTime(GMT_OFFSET_SEC, DAYLIGHT_OFFSET_SEC, NTP_SERVER);
    Serial.println("Sincronizando horário via NTP...");

    struct tm timeinfo;
    int retries = 0;
    const int maxRetries = 10;

    while (!getLocalTime(&timeinfo) && retries < maxRetries) {
        retries++;
        Serial.printf("Tentando sincronizar... (%d/%d)\n", retries, maxRetries);
        delay(1000); // 1s entre tentativas
    }

    if (retries == maxRetries) {
        Serial.println("Falha ao sincronizar horário via NTP.");
    } else {
        Serial.println("Horário sincronizado com sucesso!");
    }
}

void TimeManager::getFormattedDateTime(String &dateStr, String &timeStr)
{
    struct tm timeinfo;
    if (!getLocalTime(&timeinfo))
    {
        dateStr = "Erro:Sem data";
        timeStr = "Erro:Sem hora";
        return;
    }

    char buffer[16];

    // Data: AAAA-MM-DD
    strftime(buffer, sizeof(buffer), "%Y-%m-%d", &timeinfo);
    dateStr = String(buffer);

    // Hora: HH:MM:SS
    strftime(buffer, sizeof(buffer), "%H:%M:%S", &timeinfo);
    timeStr = String(buffer);
}
