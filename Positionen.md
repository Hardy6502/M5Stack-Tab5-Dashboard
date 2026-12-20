# Manuelle Layoutwerte

Die zentralen Werte stehen in `Src/UI.cpp`:

- `STATUS_BAR_Y` (Zeile 148): Y-Position aller Statusleistenobjekte.
- `STATUS_BAR_HEIGHT` (Zeile 149): gemeinsame Höhe der Statusleistencontainer.
- `SETUP_HEADER_Y` (Zeile 152): Y-Position der Setup-Kopfzeile.
- `SETUP_HEADER_HEIGHT` (Zeile 153): gemeinsame Höhe der Setup-Kopfzeile.
- `styleStatusLabel()` (ab Zeile 155): gemeinsame Statusleisten-Schrift und vertikale Polsterung.

Alle Statuszeilentexte (Ort, Uhr, Batterie und Status) sowie die
Button-Beschriftungen der Statuszeile verwenden Montserrat 20.
Die Stadt verwendet Montserrat 28 als die groesste Schriftart, die in die
gemeinsame 36-Pixel-Statusleistenhoehe passt. Bei voraussichtlichem
Textueberlauf in die naechste Statusspalte wird fuer die Stadt die
kreisfoermige Laufschrift aktiviert.
Gleich hohe 36-Pixel-Container und gleiche vertikale Polsterung stellen die
gemeinsame Glyphen-Zeile bereit.

## Statuszeilenobjekt-Zeilen in Src/UI.cpp

### Hauptansicht Normal und Gross

- Ort: Erzeugung/Styling 1941-1945; Grossmodus-Anpassung 1187-1189.
- Uhr: Erzeugung/Styling 1949-1953; Normalmodus-Anpassung 1158-1160, Grossmodus 1192-1195.
- Batterie: Erzeugung/Styling 1957-1964; Gross-/Normalmodus-Styling 1163-1164 und 1201-1202.
- Status: Erzeugung/Styling 1965-1972; Gross-/Normalmodus-Styling 1165-1166 und 1203-1204.
- Nacht-Button: 1974-1975.
- Aktualisieren-Button: 1984-1985.
- Setup-Button: 1993-1994.
- Screenshot-Umschaltung positioniert Batterie/Status bei Bedarf in 643-650.

Normal- und Grossansicht nutzen dieselben Objektboxen und Statusleistenwerte; Grossmodus ändert nur Font-/Breitenwerte und Y bleibt konstant.
In der Grossansicht bleiben die Beschriftungen von Nacht, Aktualisieren und Einstellungen auf Montserrat 20, wie in der kompakten Ansicht. Der rekursive Grosstextmodus wird fuer diese drei Statusleisten-Labels gezielt ueberschrieben.

### Kompakte Übersicht

- Die Statuszeile ist in Normalansicht, Grossansicht und kompakter
  Ansicht identisch positioniert:
- Ort: x=30, Breite 250.
- Uhr: x=250, Breite 360 (Werte der zuvor besten Großansicht).
- Batterie: x=565, Breite 110.
- Status: x=665, Breite 200.
- Nacht-Button: rechte Ausrichtung -295.
- Aktualisieren-Button: rechte Ausrichtung -165.
- Setup-Button: rechte Ausrichtung -30 und Breite 115.
- Kompakte Statusobjekte: Src/UI.cpp, Zeilen 1992-2047.

### Kompakte 24h-Vorschau

- Wetterkarte: 520 x 296 Pixel, Position x=30, y=76.
- 24h-Vorschau: 520 x 296 Pixel, Position x=30, y=384.
- Abstand zwischen Wetterkarte und 24h-Vorschau: 12 Pixel.
- Wettertextblock: ENV.III y=125, Wetterbeschreibung y=160,
  Details y=195.
- Forecast-Zeitmarken: Montserrat 14, 60 px breite zentrierte Labels
  auf y=279 innerhalb der 296 px hohen Karte.
- Wetterkarte und 24h-Forecast in Src/UI.cpp, Zeilen 2055-2181.
- Kompakte Wetterobjekte beginnen in Zeile 2055.
- Kompakte 24h-Forecast-Objekte beginnen in Zeile 2095.
- Chart und rote Jetzt-Linie liegen in Src/UI.cpp, Zeilen 2123-2141.
- Regen-Skala und Zeitmarken liegen in Src/UI.cpp, Zeilen 2158-2181.
- Chart: 430 x 226 Pixel, Position innerhalb der Vorschau x=45, y=38.
- Die rechte Spalte bleibt bei DWD-, Müll- und Tankstellenkarten unverändert.

### Setup-Kopfzeile

- Titel: 1427-1431.
- Zurück/Abbrechen-Button: 1434-1436.
- Speichern-Button: 1443-1445.

Die Setup-Kopfzeile verwendet eigene Konstanten und darf daher unabhängig von der Statusleiste angepasst werden.
