# Roadmap
## M0 — Repository und Referenz
- Öffentliches Repository und Starter importieren.
- Eigenständige Designziele und Rechteprüfung dokumentieren; keine ROM erforderlich.
- [x] Erster Godot-Smoke-Test (0.0.2, Run 49411064647).
- [x] Windows-x64-Exportpipeline eingerichtet (0.0.3).
- [x] Exportlauf und Artefakt-Upload bestätigt (0.0.3, Run 49411549406).
- [x] Manueller Windows-Start durch praktischen Test von 0.0.8 bestätigt.
## M1 — Fahrgefühl
- [x] Separates Arcade-Fahrmodell, Tastatur, Beschleunigung, Bremsen, Traktion und Handbremse implementiert (0.0.4; CI bestanden).
- [x] Physische Leitplanken und Fahrzeugkontakte mit Spieler-Aufprallreaktion implementiert (0.0.5; CI bestanden).
- [x] Analoge Controller-Steuerung und geräteunabhängige Eingabe implementiert (0.0.6; CI bestanden).
- [x] Controller-Hotfix 0.0.8: CI bestanden und Xbox-Steuerung im Windows-Praxistest bestätigt.
- [x] Gegenseitige Fahrzeugimpulse implementiert (0.0.12; CI bestanden).
- [ ] Einzelne Controller-Belegungen, Hotplug, weitere Modelle und Fahrgefühltests.
- [x] Countdown, gestaffeltes Startfeld, individueller Torfortschritt, Rennzeit und Spielerplatzierung implementiert (0.0.7; CI bestanden).
- [ ] Vollständige Ergebnisliste, robuste Streckenfortschrittsmessung und Abkürzungsprüfung.
- Akzeptanz: drei gültige Runden möglich, keine Abkürzungen, stabiler Neustart.
## M2 — Combat-Racing Vertical Slice
- [x] Drei fahrphysikgesteuerte Gegner, Kurvenvorschau, Ausweichentscheidung und Rückwärts-Recovery implementiert (0.0.9; physischer KI-Test zunächst fehlgeschlagen, 0.0.11 bestätigt Korrektur).
- [ ] KI-Hotfix 0.0.10: größere Ausweichabstände, Startabstände und 15-s-Szenentest; KI-Test wegen Parserfehler nicht ausgeführt.
- [x] 0.0.11: Testtypisierung, CI-Preflight und 15-s-KI-Regression bestanden (Run 49415817621).
- [x] 0.0.12: 60-s-Szenentest, je drei gültige Runden, keine Recovery (Run 49416204456).
- [ ] Vollständige Mehrfahrzeugrennen, zuverlässiges Überholen, Deadlock-Recovery und Balancing.
- [x] Eigenständigen Arc-Pulse-Prototyp und Testkriterien spezifiziert (docs/COMBAT_DESIGN.md; noch kein Gameplay-Code).
- [x] Arc-Pulse-Projektil, Feuersteuerung, Schildtreffer und HUD implementiert (0.0.13; Regression und Export bestanden).
- [ ] Praktischer Test von F/X und sichtbaren Treffern.
- [x] Vorläufiger Fahrzeug-Lifecycle mit stationärem Systemausfall und automatischem Neustart (0.0.14; CI bestanden).
- [ ] Zerstörungseffekte, KI-Kampf und Rage separat entwickeln; KI und Kampfschnittstellen für individuelle Fahrzeugausrüstung auslegen.
- [x] Nutzerkanon: zwölf Fahrzeugidentitäten und zwölf Heimatwelten verbindlich dokumentiert.
- [x] Datengesteuerter Katalog mit zwölf Fahrzeugen und zwölf Welten, qualitative 144-Paar-Matrix (0.0.15; Katalogregression bestanden).
- [x] Fahrzeug-/Planetenauswahl und Übergabe an neutralen Testlauf (0.0.16; Regression und Export bestanden).
- [x] Erste sechs experimentelle Radfahrzeug-/Sand-/Schotterprofile mit Masse und Motorparametern (0.0.17; CI bestanden).
- [x] Zwölf Fahrer, 72 exakte Prozentwerte und unabhängige Kombinationen als Nutzerkanon dokumentiert (docs/DRIVERS.md, data/drivers.json).
- [x] Fahrerkatalog-Laufzeitprüfung, unabhängige Fahrerauswahl, 1.728 theoretische Tripel und Übergabe an Rennen (0.0.18; CI ausstehend).
- [x] Fahrer-/Fahrzeug-/Umwelt-Komposition für Spieler und KI, alle sechs Werte aktiv (0.0.19; CI bestanden); neutrale Referenz erhalten.
- [x] Autonome KI-Feuerentscheidung mit gemeinsamen Arc-Pulse-Regeln (0.0.20; CI bestanden).
- [ ] Vollständige Rennen unter Beschuss, praktische Fahrer-/Kampf-Balance, individuelle Loadouts.
- [x] Sechs planare Chassis auf fünf Oberflächen (30 Paare), Eis/Schlamm/Asche (0.0.21; durch 0.0.22 CI bestätigt).
- [ ] Fahrgefühl und Rennbalance praktisch abnehmen; weitere Chassis, Oberflächen, Spezialantriebe, Lava-/Temperaturgefahren und individuelle Ausstattung entwickeln.
- HUD und Countdown vorhanden; vollständige Ergebnisse und einfache Effekte offen.
- Akzeptanz: vollständiges Rennen einschließlich Kampf und Neustart.
## M3 — Moderner Grafikstil
- Zwölf kanongetreue Fahrzeugmodelle, modulare Streckenarchitektur für zwölf Welten, Beleuchtung, Partikel, Sound. Referenzabgleich je Fahrzeug.
- Grafische Qualität und Spielgefühl anhand des Vertical Slice freigeben lassen.
## M4 — Grundspiel
- Fahrzeugauswahl, Upgrades, Kampagne, zwölf Welten, 12×12×12-Fahrer-/Fahrzeug-/Welten-Kompatibilitäts- und Balancing-Prüfung, Speichern.
- Windows-Export, Performance-Test, Regressionstests und dokumentierte Asset-Rechte.

- [x] 0.0.22: typisierte Szeneninitialisierung korrigiert; vollständige Regression bestanden.

- [x] 0.0.23: neun Chassis auf acht Oberflächen (72 Paare), Corrosia/Baryon/Mycelia als planare Testwerte; Regression bestanden.
- [x] 0.0.24: vollständige 144-Paar-Matrix planarer Profile und 1728 Fahrertripel, CI bestanden.
- [ ] Echte Weltmechaniken und Spezialtraversierung, vollständiges Kampf-Rennen sowie praktische Balance separat entwickeln.

- [x] 0.0.25: lokale Hitze-/Korrosionszonen und Fahrzeugresistenz, gemeinsame Schadenslogik (Regression bestanden).
- [ ] Umweltzonen praktisch abnehmen, KI-Ausweichverhalten und weitere Weltmechaniken; vollständige Kampfrennen.

- [x] 0.0.26: lokale Windzonen Aeolus und Fahrzeugstabilität (Regression bestanden).
- [ ] Höhen-/Schwerkraftphysik und weitere Weltmechaniken; Titelbildschirm und Musik nach Rechteprüfung und Medienlieferung integrieren.

- [x] 0.0.27: begrenzte Sprung- und Schwerkraftmechanik Baryon/Selene-V (CI bestanden).
- [ ] Echte Spezialtraversierung, Rampen, vertikale Kollisionssweeps und weitere Umweltmechaniken separat entwickeln.

- [x] 0.0.28: Flachwasserpassagen Pelagia und Hydro-Dart-Wasserstrahlmodus (CI bestanden).
- [ ] Tiefwasser/Auftrieb, echte Antigravitation, übrige dynamische Welteffekte, individuelle Bewaffnung und komplette Kampfrunden.

- [x] 0.0.29: chassisgebundener Antigrav-Höhenregler V06, begrenzte vertikale Bewegung (CI bestanden).
- [ ] Weitere dynamische Welteffekte: Eis, Sand, Schlamm, Dschungel, Canyon und Stadt. Vollständige Spezialtraversierung und individuelle Waffen separat.

- [x] 0.0.30: lokale Eis-/Tiefsandpassagen mit chassisabhängiger Traktion und Bremsung (CI bestanden).
- [ ] Schlamm, Dschungel, Canyon und Stadt sowie individuelle Bewaffnung und komplette Kampfrunden.

- [x] 0.0.31: Tiefschlamm Bog-Prime und nachwachsende Rankenfelder Mycelia, gemeinsame Öffnung durch V09 (Regression bestanden).
- [x] 0.0.32: Rubicon und Aethelgard, erste lokale dynamische Mechanik auf allen zwölf Welten (Regression bestanden).
- [ ] Fahrzeugspezifische Offensive, Defensive und Heckausrüstung schrittweise nach Nutzerkanon entwickeln; vollständige Kampfrunden, Streckendesign und praktische Balance.

- [x] 0.0.33: erste zwei individuelle Impulslaser-Profile für V02/V05 (Regression bestanden).
- [ ] Weitere Energie-, Plasma-, Raketen- und Spezialeffekte nach Nutzerkanon; individuelle Defensive und Heckausrüstung; vollständige Kampfrunden.

- [x] 0.0.34: drei individuelle Plasma-Offensivprofile V03/V06/V11 (CI bestanden).
- [ ] V09/V12 Energieprofile, V07 Säure-Plasma-Statuswirkung, V01/V04/V08/V10 fiktive Raketenfamilien; anschließend Defensive und Heckausrüstung.

- [x] 0.0.35: Menü-Hotfix nach Nutzerbericht, sichtbarer Rennstart und explizite Controller-Direktauswahl; CI bestanden.
- [ ] Nutzer-Hardwareabnahme von Rennstart und Controller, vor Fortsetzung der Waffenentwicklung.

- [x] 0.0.36: Auswahlpfeile, Fokus-Fallback, lokale Menüdiagnose und erweiterte Eingaberegression (CI bestanden).

- [x] 0.0.37: erweiterbare lokale Musikbibliothek, erste sechs GameBlamer-Songs separat bereitgestellt (CI bestanden nach Testfixture-Korrektur).
- [ ] Titelbildschirm, getrennte Musikgruppen, Shuffle und Lautstärkemenü; öffentliche Medienrechte und tatsächliche Audioabnahme.

## Karriere und Netzwerk (verbindlicher Zielumfang, 15.12.2026)
- [x] Nutzeranforderungen und vorgeschlagene technische Architektur in docs/CAREER_DESIGN.md festhalten.
- [ ] Nach Menü-/Audio-Regressions- und Hardwareprüfung: Karriere-Datenmodell, Qualifikation, Besitz, Upgrade-Kompatibilität, Modustrennung.
- [ ] Einmalige Rennresultate, Punkte und Credits, Save/Load und Migration.
- [ ] Garage, Fahrzeug-/Teilehändler, Aufrüstung, Planetenqualifikation und Titelmenü; freie Testauswahl erhalten.
- [ ] Vollständige planetare Karriere mit eigenen Strecken, Ausrüstung und Balance; keine feste Zahlen-/Reihenfolgezusage.
- [ ] Netzwerk-Multiplayer mit eigener Lobby-/Auswahl-/Balancinglogik, ohne Karrierebelohnungen.

- [x] Verbindliche Rennbelohnungen, zufällige Pickups und 1s-Gegner-Respawn als Design festgelegt.
- [x] 0.0.38: isolierte Platzierungspunkte 10/9/8/0, Credit-Ledger und In-Memory-Fortschritt (CI bestanden).
- [x] 0.0.39: Abschussattribution, tatsächliches Test-Rennledger, 1s-Gegner-Respawn am Ort und Rangpunkte-Vorschau (CI bestanden).
- [ ] Pickups und Waffenladungen, Karriere-Kontext und echte Ergebnisverbuchung.
- [ ] Zufällige Wert-/Reparatur-/Waffenlade-Pickups auf geprüften Spawnslots, begrenzte Waffenladungen, HUD und gemeinsame KI-Regeln.
- [ ] Ergebnisverbuchung/Save und praktische Wirtschaftsbalance, keine Vermischung von Credits und Karrierepunkten.

- [x] 0.0.40: zufällige Wert-/Reparatur-Pickups und gemeinsamer Bewegungspfad (CI bestanden).
- [x] 0.0.41: offensive Waffenladungen und dritte Pickup-Kategorie (CI bestanden).
- [x] 0.0.42: gezielte KI-Pickup-Strategie (CI bestanden).
- [ ] Karriere-Kontext und echte Ergebnisverbuchung, anschließend Save/Load.

- [x] 0.0.43: interne Karriere-Ergebnisanbindung (CI bestanden nach HUD-Hotfix).
- [ ] Besitz-/Weltvalidierung, eindeutige Session-ID-Vergabe durch Karriereverwaltung und Save/Load vor öffentlichem Karrieremenü.

- [x] 0.0.44: eindeutige Session-ID-Vergabe innerhalb einer Karriere (CI bestanden; Persistenz ausstehend).

- [x] 0.0.45: validierter versionierter Karriere-Snapshot (CI bestanden).
- [ ] Snapshot-Dateispeicherung mit sicherer Wiederherstellung.

- [x] 0.0.46: lokaler Save-/Load-Baustein mit Backup (CI bestanden).
- [ ] Automatische Speicherung, Fehleranzeige und expliziter Wiederherstellungsdialog.

- [x] 0.0.47: optionaler interner Autosave nach Finish und Fehler-Retry (CI bestanden).
- [ ] Öffentliche Karriereverwaltung mit Start-/Lade-/Wiederherstellungsdialog und Schutz aller Ausstiegspfade.

- [x] 0.0.48: freiwillige Ausstiegspfade gegen ausstehende Saves abgesichert (CI bestanden).

- [x] 0.0.49: explizite Backup-Wiederherstellung mit Schadensarchiv (CI bestanden).

- [x] 0.0.50: isolierter Karriere-Einstiegscontroller (CI bestanden).
- [ ] Besitz-/Weltregeln und sichtbares Karrieremenü anbinden.

- [x] 0.0.51: vorläufige zentrale Startregeln für zwei Welten (CI bestanden).

- [x] 0.0.52: sichtbares separates Testkarrieremenü mit Rennstart (CI bestanden).

- [x] 0.0.53: Controller-Navigation im Testkarrieremenü (CI bestanden).

- [x] 0.0.54: persistenter Fahrzeugbesitz und Kauf-Domänenbaustein (CI bestanden).
- [ ] Händlerangebot und Kauf-/Fahrzeugwahl im Karrieremenü.

- [x] 0.0.55: qualifikationsgebundenes Händlerangebot und persistenter Kauf (CI bestanden).

- [x] 0.0.56: sichtbare Garage, Händler und Fahrzeugwahl (CI bestanden).

- [x] 0.0.57: persistente fahrzeuggebundene Upgrade-Daten (CI bestanden).
- [ ] Upgrade-Angebote, Kompatibilität, persistente Kaufabwicklung und Spielwerteffekte.

- [x] 0.0.58: zentrale Upgrade-Angebote und persistenter Kauf (CI bestanden).

- [x] 0.0.59: Upgrade-Wirkung in Karriere-Rennprofilen (CI bestanden).

- [x] 0.0.60: sichtbare Werkstatt mit Upgrade-Kauf (CI bestanden).

- [x] 0.0.61: Szenenregression für Upgrade-Wirkung und Modustrennung (CI bestanden).

- [x] 0.0.62: direkte Rückkehr zur Garage und Sitzungs-Auswahl (CI bestanden).

- [x] 0.0.63: persistente letzte Rennwahl und Schema-Migration (CI bestanden).

- [x] 0.0.64: Karriere als Standardstart, Entwicklung separat erreichbar (CI offen).

- [x] 0.0.65: planetenbezogene Fortschritts- und Freischaltanzeige (CI offen).

- [x] 0.0.66: Schutz vor veralteten Menütransaktionen und fehlender Hauptdatei (CI offen).

- [x] 0.0.67: Menü-Konfliktbehandlung und explizites Neuladen (CI offen).

- [x] 0.0.68: Fortschrittsbalken und getrennte Transaktionsmeldungen (CI offen).

- [x] 0.0.69: Entwicklungsfixtures und CI-Zeitlimits korrigiert (CI bestanden).

- [x] 0.0.70: explizite erweiterbare Testkampagnenfolge (CI bestanden).

- [x] 0.0.71: dritte Testwelt und Mehrfachangebote im Händler (CI offen).
