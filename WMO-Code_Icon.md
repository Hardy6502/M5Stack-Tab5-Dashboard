# WMO-Wettercodes und Icons

Das Programm ordnet die von Open-Meteo verwendeten WMO-Wettercodes den Dateien unter `data/` zu.
Wenn eine bevorzugte Datei fehlt, verwendet die Firmware das in der letzten Spalte angegebene vorhandene
Fallback-Icon. Ist auch dieses nicht vorhanden, wird die bestehende LVGL-Zeichnung als Fallback verwendet.

## Zuordnung

| WMO-Code | Bedeutung | Bevorzugte Icon-Datei | Fallback |
|---:|---|---|---|
| 0 | Wolkenlos | `clear.png` | `clear.png` |
| 1 | Überwiegend klar | `partly-cloudy.png` | `cloudy.png` |
| 2 | Teilweise bewölkt | `partly-cloudy.png` | `cloudy.png` |
| 3 | Bedeckt | `cloudy.png` | `cloudy.png` |
| 45 | Nebel | `fog.png` | `cloudy.png` |
| 48 | Reifnebel | `fog.png` | `cloudy.png` |
| 51 | Leichter Nieselregen | `drizzle.png` | `rain.png` |
| 53 | Mäßiger Nieselregen | `drizzle.png` | `rain.png` |
| 55 | Starker Nieselregen | `drizzle.png` | `rain.png` |
| 56 | Leichter gefrierender Nieselregen | `freezing-drizzle.png` | `rain.png` |
| 57 | Starker gefrierender Nieselregen | `freezing-drizzle.png` | `rain.png` |
| 61 | Leichter Regen | `rain.png` | `rain.png` |
| 63 | Mäßiger Regen | `rain.png` | `rain.png` |
| 65 | Starker Regen | `rain.png` | `rain.png` |
| 66 | Leichter gefrierender Regen | `freezing-rain.png` | `rain.png` |
| 67 | Starker gefrierender Regen | `freezing-rain.png` | `rain.png` |
| 71 | Leichter Schneefall | `snow.png` | `snow.png` |
| 73 | Mäßiger Schneefall | `snow.png` | `snow.png` |
| 75 | Starker Schneefall | `snow.png` | `snow.png` |
| 77 | Schneekörner | `snow-grains.png` | `snow.png` |
| 80 | Leichter Regenschauer | `rain-showers.png` | `rain.png` |
| 81 | Mäßiger Regenschauer | `rain-showers.png` | `rain.png` |
| 82 | Starker Regenschauer | `rain-showers.png` | `rain.png` |
| 85 | Leichter Schneeschauer | `snow-showers.png` | `snow.png` |
| 86 | Starker Schneeschauer | `snow-showers.png` | `snow.png` |
| 95 | Gewitter | `thunderstorm.png` | `thunderstorm.png` |
| 96 | Gewitter mit leichtem Hagel | `thunderstorm-hail.png` | `thunderstorm.png` |
| 99 | Gewitter mit starkem Hagel | `thunderstorm-hail.png` | `thunderstorm.png` |

Nicht standardmäßig von der Open-Meteo-Wettercode-Ausgabe verwendete oder nicht dokumentierte Codes werden
auf `cloudy.png` abgebildet.

## Bereits vorhandene Dateien

Diese Dateien liegen bereits in `data/`:

- `clear.png`
- `partly-cloudy.png`
- `cloudy.png`
- `fog.png`
- `rain.png`
- `snow.png`
- `thunderstorm.png`

## Zusätzlich empfohlene Dateien für eine vollständige, eindeutige Zuordnung

Für die bevorzugte Darstellung zusätzlicher Wetterzustände sollten diese Dateien in `data/` vorhanden sein:

- `drizzle.png`
- `freezing-drizzle.png`
- `freezing-rain.png`
- `snow-grains.png`
- `rain-showers.png`
- `snow-showers.png`
- `thunderstorm-hail.png`

Mit diesen insgesamt 14 bevorzugten Dateien ist für jeden von Open-Meteo ausgegebenen WMO-Code eine
zustandsspezifische Darstellung möglich. Die bestehenden sieben Dateien reichen für die allgemeine
Gruppierung aus; sie müssen nicht umbenannt werden.

## Dateinamen und Upload

Dateinamen sind kleingeschrieben und müssen exakt übereinstimmen. Die Dateien müssen als LittleFS-Dateien
unter `/` liegen, also beispielsweise `/rain-showers.png`. Nach Hinzufügen oder Umbenennen von Dateien
müssen das LittleFS-Dateisystem hochgeladen und die Firmware neu gestartet werden.
