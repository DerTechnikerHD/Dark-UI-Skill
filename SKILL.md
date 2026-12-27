---
name: dark-control-ui
description: Use when designing, building or restyling a touch interface that operates real equipment, especially in the dark or at a glance - remote controls, control panels, dashboards with live values, lighting, audio, stage, workshop, machine or smart-home panels, on an ESP32/LVGL display, in an Android/Jetpack Compose app, or on several devices that should look alike. Also when such a UI looks flat, cluttered, too bright, uses colour at random, has tiny buttons, cut-off labels, or gets triggered by accident. German triggers - Bedienoberfläche, Fernbedienung, Pult, Display-Design, App-Design, dunkle Oberfläche.
---

# Dunkle Bedienoberfläche für echte Geräte

Eine Fernbedienung ist ein Pult, keine Webseite. Jemand steht im Dunkeln, schaut auf das Gerät statt auf den Schirm und muss trotzdem richtig treffen. Daraus folgt alles Weitere:

**Das Gehäuse ist neutral grau. Farbe bedeutet immer etwas. Alles Antippbare ist groß.**

Nicht geeignet für Webseiten, Shops, Texte zum Lesen oder Apps für helle Umgebungen.

So sehen die Vorlagen aus: `bilder/display.png` (ESP32, 800×480) und `bilder/app.png` (Android-Bausteine).

## Vorgehen

1. **Klären:** Welche Werte ändern sich laufend? Welche Handlung kommt am häufigsten vor? Welche darf nie aus Versehen passieren? Steht das nicht in Code oder Auftrag, danach fragen.
2. **Rollen verteilen:** Jede Farbe aus der Tabelle bekommt im Projekt genau eine Bedeutung. Die Liste oben in die Theme-Datei schreiben.
3. **Vorlage übernehmen** und Namen anpassen:
   - ESP32 / LVGL 9: `vorlagen/lvgl/`
   - Android / Compose: `vorlagen/compose/ControlTheme.kt`
   - Anderes (Web, Flutter, Qt): Werte aus den Tabellen als Variablen anlegen, Bausteine nachbauen.
4. **Mit Demo-Daten ansehen:** lange Namen, Wert 0 und 100, nichts verbunden, leere Liste, jede Sprache.
5. **Abnehmen** mit der Liste am Ende.

Hat das Projekt schon eigene Farben, bleiben diese. Dann nur Rollen, Größen und Bausteine übernehmen.

## Farben

| Name | Wert | Bedeutung |
|---|---|---|
| Housing | `#15171B` | Hintergrund, das Gehäuse |
| Surface | `#20242A` | Leisten, Karten, leere Kacheln |
| Key | `#2F343C` | Taste |
| Line / LineStrong | `#363C45` / `#4C5460` | Rand / kräftiger Rand, gesperrte Schrift |
| **Accent** | `#FFB21A` | **ausgewählt oder eingeschaltet**, Hauptaktion einer Seite |
| AccentDim | `#43330F` | Fläche hinter Ausgewähltem |
| OnAccent | `#1A1203` | Schrift auf Accent und Alert |
| Go | `#1B6B3A` | Auslösen, Start |
| Ok | `#46CF78` | verbunden, in Ordnung |
| Alert | `#F25546` | Fehler, oder Not-/Dunkeltaste ist aktiv |
| AlertDim | `#5E211C` | Not-/Dunkeltaste in Ruhe |
| Text / TextDim | `#F1F2F4` / `#AAB1BC` | Schrift / Nebeninfo |
| Muted | `#757D89` | nur für Wert 0 und Unwichtiges |

- Kein Verlauf, kein Schatten, kein Glas als Schmuck. Tiefe entsteht aus drei Graustufen: Gehäuse, Fläche, Taste.
- **Bunte Farben gehören den Daten.** Zeigt die Oberfläche echte Farben (Licht, Temperatur, Kabel), muss das Gehäuse darum grau bleiben.
- Farbe nie allein: Aktiv heißt Farbe **und** dunkle Schrift, ausgewählt heißt Farbe **und** dickerer Rand, Störung heißt Farbe **und** Text.
- Schrift in Alert nur auf Housing oder Surface, auf Key ist sie zu schwach.
- Anderer Akzent erwünscht? Accent, AccentDim und OnAccent gemeinsam tauschen und mit `python3 werkzeuge/kontrast.py FFB21A 43330F 1A1203` prüfen. Er darf nicht mit Grün, Rot oder häufigen Datenfarben verwechselbar sein.

## Schrift und Maße

Eine Schriftfamilie, ein Schnitt. Rang entsteht durch Größe und Helligkeit, nicht durch Fett oder Großbuchstaben. Montserrat passt (frei, SIL OFL). Ziffern gleich breit (`tnum`), wo die Schrift es kann, sonst springen laufende Werte.

| | Display 800×480 (px) | App (dp/sp) |
|---|---|---|
| Nebeninfo | 14 | 12 |
| Standard, Tasten | 16 | 15–16 |
| Überschrift, Werte | 20 | 17–20 |
| Navigation, Hauptaktion | 24 | 26 |
| Taste, Mindesthöhe | 48 | 48 |
| Fader, Höhe | 56 | 56 |
| Kopfleiste / Navigation | 56 / 64 | – / 64 |
| Rundung | 6 | 6 |
| Abstand zwischen Kacheln | 4 | 5 |

Eine Rundung für alles Antippbare. Leisten und Navigation sind eckig, weil sie zum Gehäuse gehören.

## Aufbau

```
┌────────────────────────────────────────────────────┐
│ ● Zustand, Name           [Aus][Pause]   [Not-Aus] │  immer sichtbar
├────────────────────────────────────────────────────┤
│                                                    │
│               Inhalt der Seite                     │  randvoll, keine Deko
│                                                    │
├────────┬────────┬────────┬────────┬────────────────┤
│ Symbol │ Symbol │        │        │                │  höchstens 6 Ziele
└────────┴────────┴────────┴────────┴────────────────┘
```

- **Kopfleiste** beantwortet immer: Bin ich verbunden, womit, und was ist gerade abgeschaltet?
- **Gefährliche Tasten** stehen mit Abstand allein (mindestens 10 px zusätzlich) und sind in Ruhe dunkelrot, aktiv hellrot.
- **Navigation:** Symbol und Wort. Aktiv: Symbol im Akzent, 3 px Leiste an der Außenkante, Fläche Key.
- **Hochformat:** Navigation unten, Regler unter dem Inhalt. **Ab 600 dp Breite:** Navigation links, Regler rechts neben dem Inhalt.
- Zum Regeln verschwindet der Inhalt nicht. Was man verstellt, bleibt sichtbar.

## Bausteine

**Taste.** Ruht in Key, leuchtet im Akzent. Beschriftung sagt, was passiert („Ton aus“, nicht „Mute-Status“). Beide Zustände heißen gleich, nur die Lampe wechselt.

**Wertkachel.** Das Herzstück: Die Kachel *ist* das Gerät. Füllhöhe = Wert, Füllfarbe = echte Farbe oder Akzent. Die Füllung ist gedämpft, damit Schrift lesbar bleibt (43 % Farbe auf Surface, helle Farben 30 %), die Oberkante leuchtet 3 px in voller Farbe. Schrift auf der Füllung immer in Text, nie in TextDim. Nummer oben links groß, Name darunter klein, Wert unten rechts. Bei Wert 0 keine Füllung.

**Fader.** Die ganze Fläche ist der Griff, Antippen springt. Nach dem Loslassen den eigenen Wert rund 900 ms halten, bis das Gerät ihn bestätigt, sonst zuckt er zurück.

**Endlosrad.** Für feine Werte ohne Anschlag. Der Finger kreist, Uhrzeigersinn ist plus. Jedes Rad folgt nur seinem Finger, damit zwei Daumen gleichzeitig drehen können. Raste alle 15° mit leichter Vibration, Tempo umschaltbar (schnell / normal / fein). Im Querformat ein Rad an jeden Rand.

**Liste.** Zeilen mit 1 px Linie, keine Karten. Aktive Zeile: AccentDim mit Schrift im Akzent.

**Leer und Fehler.** Sagen, was los ist und was zu tun ist: „Keine Antwort von 192.0.2.10“ plus Taste „Gerät suchen“. Keine Entschuldigung, kein Fachwort.

## Verhalten

- **Der Schirm zeigt, was das Gerät meldet**, nicht was man gern hätte. Ausnahme ist der Fader während der Bewegung.
- Ist die Verbindung weg, werden Tasten gesperrt oder der Zustand steht rot in der Kopfleiste. Alte Werte nie als aktuell ausgeben.
- Umschalttasten 250 ms gegen Doppeltippen sperren, sonst heben sie sich selbst auf.
- Nichts bewegt sich von allein. Bewegung kommt nur vom Finger oder von echten Werten.
- Nur neu zeichnen, was sich geändert hat. Auf kleinen Displays ist das der Unterschied zwischen flüssig und zäh.
- Sprache sofort umschaltbar, der Menüpunkt dafür heißt in allen Sprachen gleich („Sprache / Language“). Daten vom Gerät nie übersetzen.

## Je Plattform

**LVGL 9:** `ct_theme_init()` nach `lv_init()` und Anlegen des Displays aufrufen. Objekte nur aus dem UI-Task anfassen. Eingebaute Schriften können keine Umlaute: mit `werkzeuge/umlaut_schriften.py` Ergänzungen erzeugen und als `fallback` anhängen (steht in `ControlTheme.cpp`). Flackert oder zittert das Bild, ist das kein Gestaltungsproblem, sondern die Display-Ansteuerung.

**Compose:** Inhalt in `ControlTheme { … }` setzen, Texte an die Bausteine übergeben. Tasten ohne feste Breite in Reihen mit `weight(1f)`. Beschriftung schrumpft bei großer Systemschrift bis 9 sp, erst danach wird sie gekürzt. Deshalb im Hochformat höchstens vier Tasten je Reihe. Bei Rädern am Rand `systemGestureExclusion()`, sonst löst der Daumen „Zurück“ aus.

## Häufige Fehler

| Fehler | Stattdessen |
|---|---|
| Jede Seite oder Kategorie bekommt eine eigene Farbe | Eine Akzentfarbe, Rest grau |
| Akzent als Schmuck in Überschriften oder Symbolen | Nur für ausgewählt und eingeschaltet |
| Volle Datenfarbe hinter Schrift | Dämpfen (43 %, helle Farben 30 %), Kante in voller Farbe |
| Reines Schwarz und reines Weiß | Housing und Text, das blendet weniger |
| Alles in Karten mit Schatten | Drei Graustufen, Linien nur in Listen |
| Not-Aus neben einer oft genutzten Taste | Abstand, Rand der Leiste |
| Wert nur als Balken | Immer auch als Zahl |

## Abnahme

- [ ] Jede Farbe hat genau eine Bedeutung
- [ ] Alles Antippbare ist mindestens 48 hoch
- [ ] Zustand ist auch ohne Farbe erkennbar
- [ ] Aus Armlänge ablesbar: verbunden? was ist aktiv? welcher Wert?
- [ ] Längste Beschriftung in jeder Sprache passt, auch bei 130 % Systemschrift
- [ ] „Nicht verbunden“ und „leer“ sagen, was zu tun ist
- [ ] Am echten Gerät im Dunkeln angesehen, Bildschirmfotos zeigen Blendung und Trefferquote nicht
