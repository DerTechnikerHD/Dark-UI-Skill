# dark-control-ui

Ein Skill für Claude Code: Gestaltung für dunkle Bedienoberflächen, mit denen man echte Geräte steuert. Er enthält Regeln, Farben, Maße und fertige Bausteine für ESP32-Displays (LVGL 9) und Android-Apps (Jetpack Compose).

*A Claude Code skill (in German) for dark touch interfaces that control real equipment, with templates for LVGL 9 and Jetpack Compose.*

![Display](bilder/display.png)

## Installieren

```
git clone https://github.com/DerTechnikerHD/Dark-UI-Skill.git ~/.claude/skills/dark-control-ui
```

Oder oben über „Code“ als ZIP laden, entpacken, den Ordner in `dark-control-ui` umbenennen und nach `~/.claude/skills/` kopieren (Windows: `%USERPROFILE%\.claude\skills\`). Danach Claude Code neu starten und zum Beispiel schreiben:

> Gestalte die Oberfläche für meine Werkstattsteuerung mit /dark-control-ui

## Stand

Die Vorlagen sind übersetzt, mit simulierten Tipps bedient und als Bild geprüft: LVGL 9.5.0 am PC, Compose BOM 2025.12.00 im Robolectric-Test. Auf einem echten Gerät liefen diese Vorlagen selbst noch nicht, sie stammen aus einer Fernbedienung und einer App mit derselben Gestaltung.

Lizenz: MIT
