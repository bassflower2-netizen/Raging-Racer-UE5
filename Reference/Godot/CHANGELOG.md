# Changelog

## 0.0.1 — 2026-12-14
- Erste Projektstruktur, Greybox-Szene und Entwicklungsregeln.
- Projektname Raging Racer festgelegt.

## 0.0.2 — 2026-12-14
- Eigenständige Spielvision, IP-Regeln, Skill v0.1.0, Asset-Register und technische Architektur.
- Gerichtete Checkpoints, drei Runden, Rennende, Timer, Neustart inklusive Platzhaltergegner.
- Regressionstest und GitHub-Actions-Smoke-Test vorbereitet.
- Erster Import in das öffentliche Repository; Godot-Laufzeitnachweis ausstehend.

## 0.0.3 — 2026-12-14
- CI-Lauf 49411064647 für 0.0.2 erfolgreich (Import, Rundenregression, Headless-Start).
- Windows-x64-Exportpreset und automatischer Export nach erfolgreichen Tests; Artefakt mit EXE, PCK, Herkunft, Lizenzhinweisen und SHA256-Prüfsummen.
- Skill v0.1.1: Export- und Testnachweise trennen, Engine/Template pinnen, Paketinhalt prüfen.
- Neuer CI-Lauf und tatsächlicher Windows-Start noch offen; keine Änderung des Fahrverhaltens.

## 0.0.4 — 2026-12-14
- CI-Lauf 49411549406 erfolgreich: Windows-x64-Export und Artefakt-Upload bestätigt; echter Windows-Start offen.
- Eigenständiges separates planares Fahrmodell mit Trägheit, Quergrip, geschwindigkeitsabhängiger Lenkung, Bremspriorität, Rückwärtsfahrt, Handbremsdrift und reduziertem Offroad-Tempo.
- Neue deterministische Fahrdynamiktests in CI. Skill v0.1.2 ergänzt.
- Kollisionen, Controller und praktisches Fahrgefühl bleiben offen; neuer Lauf ausstehend.

## 0.0.5 — 2026-12-14
- CI-Lauf 49411779149 für 0.0.4 erfolgreich: Fahrdynamik, Rundenlogik, Szenenstart, Windows-Export.
- Physische Leitplanken innen/außen, Fahrzeugkollisionshüllen, kollisionsgeprüfte Bewegung und gedämpfte Aufprallreaktion des Spielers.
- Platzhalterrivalen bewegen sich kollisionsgeprüft, kein gegenseitiger Impuls; Reset setzt alle Fahrzeuge zurück. HUD zählt eingehende Stöße.
- Szenenbasierte Kollisionsregression und Skill v0.1.3. CI für 0.0.5 ausstehend; Controller und Fahrgefühltests offen.

## 0.0.6 — 2026-12-14
- CI-Lauf 49412119152 für 0.0.5 erfolgreich: Kollisionsregression und Windows-Export bestätigt.
- Geräteunabhängige Fahranweisung, analoger linker Stick, Trigger, D-pad, A-Handbremse und Start-Neustart für gemappte Xbox-kompatible Controller; Tastatur bleibt nutzbar.
- Skalierte Totzonen (Stick 18 %, Trigger 8 %), stabile Geräteauswahl und automatischer Fallback nach Abziehen. Synthetische Eingabe- und Fahrmodelltests, Skill v0.1.4.
- Neue CI-Ausführung sowie echte Windows-/Controller-Hardwaretests offen. Keine Änderung an KI oder Kollisionsreaktion.

## 0.0.7 — 2026-12-14
- CI-Lauf 49412425677 für 0.0.6 erfolgreich: Eingaberegression und Windows-Export.
- Gestaffelte Startpositionen hinter dem Spieler, sichtbare Startlinie, 3-Sekunden-Countdown, Rennuhr erst ab Start.
- Unabhängige Tor-/Rundenfortschritte für alle vier Fahrzeuge, sektorbasierte Live-Platzierung, stabile Zielreihenfolge und Spielergebnis; Rennen friert bei Spielerfinish ein.
- Neuer RaceDirector, Szenen- und Zustandsregression, Skill v0.1.5. CI ausstehend.
- Platzierung zwischen Toren näherungsweise; Gleichstand innerhalb desselben Physikschritts nach Verarbeitungsreihenfolge. Rivalen weiterhin Platzhalter, keine vollständige Ergebnisliste nach Spielerfinish.

## 0.0.8 — 2026-12-14
- CI-Lauf 49413047610 für 0.0.7 erfolgreich. Nutzer meldet Xbox-Controller in 0.0.6 ohne Funktion; Ursache noch nicht bestätigt.
- Controller-Auswahl reagiert auf tatsächliche Aktivität statt ausschließlich auf erste Geräte-ID. Xbox-/XInput-Namensfallback für unbekannte Zuordnung (Standardindices, best effort).
- Live-Diagnose für alle erkannten Geräte, Rohwerte, letztes Joypad-Event, normalisierte Eingaben; F2 blendet Details aus/ein. RB/LB als digitale Gas-/Bremsalternative.
- Synthetische Regression ergänzt; Skill v0.1.6. CI und Hardwarebestätigung ausstehend.

### Abnahme 0.0.8 (2026-12-14)
- CI-Lauf 49413501926 erfolgreich; Windows-Export und Regression bestanden.
- Xbox-Steuerung nach Hotfix im praktischen Windows-Test als funktionsfähig bestätigt. Einzelne Belegungen, Hotplug und weitere Controller nicht separat abgenommen; genaue ursprüngliche Ursache nicht isoliert.
- Skill v0.1.7 und Teststatus korrigiert. Nur Dokumentation geändert, keine neue Spielversion.

## 0.0.9 — 2026-12-14
- Dokumentationsstand 26df1843: CI Run 49413977094 erfolgreich, bestätigte Xbox-Steuerung unverändert.
- Wegpunktbewegung ersetzt durch drei eigene ArcadeDrive-Instanzen und RivalBrain: Segmentprojektion, metrische Vorschau, Kurvenbremsung, unterschiedliche Tempo-/Spurprofile, Ausweichentscheidung und Rückwärts-Recovery.
- Gegner bewegen sich ausschließlich kollisionsgeprüft; Reset setzt Motor und KI-Zustand zurück. Kein gegenseitiger Impuls; kein Nachweis zuverlässiger Überholmanöver.
- KI-Regression mit isolierter Rundensimulation und realer Szenenbewegung hinzugefügt. Skill v0.1.8; neuer CI-Lauf ausstehend.

## 0.0.10 — 2026-12-15
- CI 49414671431 fehlgeschlagen: isolierte KI-Runde und bisherige Regressionen bestanden, physischer Test "rival advances in physical scene" nicht bestanden. Kein Windows-Export für 0.0.9.
- Mögliche Ursache: Ausweichziel +/-2.35 m bietet gegen mittig stehendes Fahrzeug weniger Abstand als 2.70 m kombinierter Kollisionsradius. Größere Startabstände, verkehrsabhängige Spurauswahl bis +/-3.4 m, kürzere Vorschau beim Ausweichen und frühere Temporeduktion.
- Ursprüngliche 3-m/3-s-Prüfung beibehalten, 15-s-Szenentest für alle drei Rivalen mit realen Gatefortschritten und Diagnose ergänzt. Skill v0.1.9.
- Neue CI-Ausführung ausstehend. Impulsübertragung und Waffen bewusst zurückgestellt, bis KI-Basis stabil ist. Controller unverändert.

## 0.0.11 — 2026-12-15
- CI 49415582110 fehlgeschlagen: Parserfehler "Cannot infer the type of distance variable" in test_rival_brain.gd. Fünf vorherige Regressionen bestanden; erweiterte KI-Szenenprüfung nicht ausgeführt, Export blockiert.
- Szeneninstanz auf konkretes Szenenskript typisiert, Distanz und Fortschritt explizit typisiert. Alle bisherigen KI-Akzeptanzschwellen unverändert. Zustandsdiagnose zu fünf Zeitpunkten für alle drei Rivalen.
- CI-Preflight prüft jedes Testskript explizit vor den Laufzeittests. Skill v0.1.10 ergänzt. Keine Änderung der KI-Algorithmen, Fahrphysik oder Controller-Steuerung; neuer Lauf ausstehend.

## 0.0.12 — 2026-12-15
- CI 49415817621 erfolgreich: alle Tests, Parse-Preflight, KI-Szenentest und Windows-Export. Nach 15 s: 73.127/203.575/229.508 m, nächste Tore 3/0/0, je 0 Runden; Recoveries 2/0/0.
- Gegenseitiger planarer Normalimpuls für Fahrzeugkontakte mit gleicher Masse, Restitution 0.18; keine Reaktion auf trennende Kontakte. Wandkontakt bleibt unverändert. Spieler-Kollisionszähler zählt auch eingehende KI-Stöße.
- Paarimpuls-Regression plus physischer Szenenkontakt und Resetprüfung; bisherige KI-Schwellen unverändert, zusätzlich echter Rundennachweis jedes Rivalen innerhalb 60 s. Spieler ohne Fahrinput kann jetzt durch Kontakt bewegt werden. Skill v0.1.11.
- CI für 0.0.12 ausstehend. Kein Nachweis zuverlässiger vollständiger Drei-Runden-Rennen; keine Waffen und keine Änderung der Controller-Belegung.

### Vorbereitung Kampfsystem (2026-12-15)
- Arc-Pulse-Entwurf mit eigener Mechanik, Schnittstellen, vorläufigen Parametern und szenenbasierten Abnahmekriterien dokumentiert. Keine Änderung an Spielcode, Version, Eingabebelegung oder Tests. Neuer Gameplay-Commit erst nach Auswertung von CI 49416204456.

## 0.0.13 — 2026-12-15
- CI 49416204456 erfolgreich: sämtliche bisherigen Tests, 60-s-KI-Regressionslauf mit je drei Runden ohne Recovery und Windows-Export bestanden.
- Eigener Arc-Pulse-Prototyp: sichtbares Energiepaket, F/X, 0.6 s Cooldown, kontinuierliche Szenen-Trefferprüfung mit Eigentümerausschluss und Wandblockade, Schildwerte aller Fahrer und Treffer-HUD. Keine Zerstörung oder KI-Waffen.
- Neue Eingabe- und physische Arc-Pulse-Regression; bestehende Fahrsteuerung unverändert, neues X-Mapping noch nicht praktisch geprüft. Skill v0.1.12, CI ausstehend.

## 0.0.14 — 2026-12-15
- 0.0.13 CI 49416748850: alle Regressionen und Windows-Export bestanden; Artefakt-Upload bei erster Prüfung noch aktiv.
- Bei null Schild 2.5 s stationärer Systemausfall, sichtbarer Warnmarker, kein Fahren/Feuern/Torfortschritt, weiterhin fester Kollisionskörper. Automatischer Neustart am selben Ort, 100 Schild und 1 s Trefferschutz. Kein physisches Zerstörungsmodell, keine KI-Waffen. Werte vorläufig.
- Lifecycle-Regression für Zustände, Timer, Schutz, Reset und Szenenintegration. Skill v0.1.13. Neuer CI-Lauf ausstehend; keine Eingabeänderung.

### Verbindlicher Fahrzeug-/Weltenkanon (2026-12-15)
- Zwölf Nutzerfahrzeuge, zwölf Heimatwelten, individuelle Antriebe, Optik, offensive und defensive Ausstattung in docs/VEHICLES_AND_WORLDS.md festgeschrieben; P01 neutraler öffentlicher Arbeitscode wegen Namensrisiko. Bildreferenz verbleibt im Chat.
- AGENTS, Skill v0.1.14, Game Design, Technik, Combat-Spezifikation und Roadmap auf Nutzerkanon ausgerichtet. Konkrete 12×12-Balance, Sondertraversierung und Asset-Freigaben offen. Nur Dokumentation; keine Gameplay-/Versionsänderung, kein neuer Testlauf erforderlich.

## 0.0.15 — 2026-12-15
- CI 49417155987 erfolgreich: acht Testgruppen einschließlich Lifecycle, Windows-Export und Upload bestanden.
- Nutzerkanon als GDScript-Datenkatalog mit zwölf Fahrzeugen, zwölf Welten, Antrieb, Optik, separaten Ausstattungs-IDs und vollständigen Beschreibungen übertragen. Baryon-Gravitation 3× als Kanonwert, übrige konkrete Gravitation nicht festgelegt.
- 144 Paarungen qualitativ erfasst: 19 vorgeschlagene Vorteile, 29 vorgeschlagene Nachteile, 96 unbewertet. Keine Physikmodifier oder Befahrbarkeitszusage. Katalogregression hinzugefügt, Skill v0.1.15; CI ausstehend. Gameplay außer Versionsanzeige unverändert.

## 0.0.16 — 2026-12-15
- 0.0.15: neun Testgruppen und Windows-Export/Upload bestanden (Run 49419081091).
- Kataloggestütztes Startmenü, Auswahl aller 12+12 Einträge, Originalbeschreibungen, Heimatwelt und qualitative Eignung; stabile IDs an neutralen Testlauf übergeben und im HUD anzeigen. Rückkehr via Esc/View, Auswahl bleibt in Sitzung erhalten. Keine individuelle Physik oder Modelle aktiv.
- GameShell verwaltet Szenenwechsel, Menüregression ergänzt, separaten Starttest der neutralen Rennszene erhalten. Skill v0.1.16; CI ausstehend. Controller-Fahrbelegung unverändert; Menü-Hardwaretest offen.

## 0.0.17 — 2026-12-15
- 0.0.16: zehn Testgruppen, Windows-Export und Upload bestanden (Run 49419502446).
- Erste sechs experimentelle Fahrprofile V01/V10/V12 × P01/P10. Basisdaten und Sand-/Schottermodifikatoren getrennt, individuell skalierte Motorwerte und massengewichteter Paarstoß. KI verwendet drei definierte Testprofile und tatsächlichen Tempodeckel; übrige Paare bleiben neutral.
- Menü/HUD kennzeichnen aktive Profile, Reset behält Auswahl und Werte. Neue Fahrprofil- und Menüregression, Skill v0.1.17. CI ausstehend. Keine neuen Modelle, Geometrie, Spezialantriebe, Waffen oder Panzerungsparameter.

### Fahrerkanon — 2026-12-15
- 0.0.17: CI 49419929387 vollständig erfolgreich (elf Testgruppen, Windows-Export/Upload).
- Zwölf unabhängige Fahrerprofile, Lebensläufe, Stärken/Schwächen, 72 exakte Prozentwerte und visuelle Referenzzuordnungen als verbindlicher Kanon aufgenommen. P01-Arbeitsname beibehalten, D09 Text/Bild-Abweichung notiert. Daten und Dokumentation, keine öffentlichen Bilddateien.
- Skill v0.1.18; drei Auswahldimensionen, 1.728 theoretische Kombinationen. Vorgeschlagene multiplikative Komposition, keine aktive Fahrerphysik, keine neue Spielversion. Laufzeitintegration folgt separat.

### Fahrer-Namenskorrektur — 2026-12-15
- Auf Nutzeranweisung D04: GameBlamer „Schlacke“ Roth; D05: Dennis „Flutwelle“ Voss. Nur Vornamen/Anzeigenamenbestandteil geändert; Beiname, Nachname, IDs, Referenzen, Biografien und sämtliche Bonuswerte unverändert. Kein Gameplay- oder Versionswechsel.

## 0.0.18 — 2026-12-15
- 0.0.17 CI 49419929387 bestätigt. Laufzeit-Fahrerkatalog aus data/drivers.json mit explizitem Exportfilter, 12 unabhängige Fahrer im Menü, Biografien, Stärken/Schwächen, sechs unveränderte Bonuswerte und Fahrer-ID im Renn-HUD (Boni nicht aktiv).
- Auswahl über Fahrzeug-/Weltwechsel, Reset und Rückweg erhalten. D04 GameBlamer, D05 Dennis. Regression prüft 72 kanonische Werte, 1.728 eindeutige Tripel, ungültige IDs und Szenenübergänge. Skill v0.1.19. CI ausstehend; keine neue Fahrphysik, KI oder Assets.

## 0.0.19 — 2026-12-15
- 0.0.18: CI 49422203936 vollständig erfolgreich.
- Fahrerkomposition: Tempo, Beschleunigung, Grip, Feuerrate, gerundeter Schaden und Schildkapazität aus unveränderten 72 Prozentwerten. Alle ausgewählten Fahrer aktiv auch auf neutraler Testbasis. Drei KI-Fahrer unabhängig zugewiesen, pro Teilnehmer eigene Kampfparameter und Abklingzeit; KI feuert noch nicht autonom.
- Neue Regression für alle 1728 Tripel, 72 mit konkretem Fahrzeug-/Oberflächenprofil und 1656 neutraler Basis, realen Projektiltreffer in beide Richtungen, individuellen Wiederanlauf und idempotenten Reset. Skill v0.1.20. CI ausstehend, keine neuen Modelle/Strecken oder Eingabebelegungen.

## 0.0.20 — 2026-12-15
- CI 49422637094 erfolgreich: 13 Testgruppen, Windows-Export und Upload.
- Autonome KI-Schussentscheidung in Fahrer-Menürennen. Freie Vorwärtslinie im vorläufigen 20-m-Spielbereich; Spieler oder nächster Rivale, keine Schüsse auf geschützte/ausgefallene oder fertig gefahrene Ziele, keine Schüsse während Recovery. Identische Arc-Pulse-Sweep-Funktion, eigene Cooldowns, eigener Schaden und Schusszähler. Fahrbefehle unverändert.
- Neue Szenenregression für autonome Spieler-/Rivalentreffer, Sichtbarrieren, Countdown, Schutz, Cooldown, Finish und Reset. Neutraler direkter Szenenstart bleibt ohne KI-Feuer. Skill v0.1.21; CI ausstehend. Kein Nachweis vollständiger Kampfrunden oder endgültiger KI-Balance; alle kanonischen Daten unverändert.

## 0.0.21 — 2026-12-15
- CI 49423158583 erfolgreich: 14 Testgruppen, Windows-Export und Upload.
- Cryo-Fang, Mire-Crusher und Magma-Breaker als neue planare Chassis-Profile; Glacies, Bog-Prime und Vulcanis als Eis-/Schlamm-/Aschemodifier. Sechs Chassis auf fünf Oberflächen (30 Paare), vorherige sechs Werte unverändert, 360 spezifische Fahrertripel/1368 neutrale Basis. Eigene vorläufige Zahlen, keine Änderung der 72 Fahrerwerte oder kanonischer Fahrzeugidentitäten.
- Neue Welten erhalten drei passende KI-Testchassis, alte Welten behalten bisherige KI-Chassis. HUD zeigt Chassis. Erweiterte Oberflächenregression; Skill v0.1.22. CI ausstehend. Keine Spezialantriebe, Hitze/Lava, neuen Modelle/Strecken oder vollständige Kampf-Rennabnahme.

## 0.0.22 — 2026-12-15
- CI 49423702841 fehlgeschlagen: SCRIPT ERROR in main.gd:174, untypisiertes leeres Array an Array[String] zugewiesen. Runden- und Motorregression bestanden; Kollisionstest meldete PASS trotz Initialisierungsfehler, CI blockierte korrekt. Neue Oberflächenregression noch nicht ausgeführt, kein Windows-Export.
- Typisierte Rivalen-ID-Liste explizit clear()/assign() statt ternärem []-Fallback. Zusätzliche Szenentests für direkten Neutralstart und nicht unterstützte Auswahl mit aktiven Fahrerboni; bisherige 30-Paar-/360-Tripel-Anforderungen und alle Werte unverändert. Skill v0.1.23. CI ausstehend; keine neue Gameplay-Mechanik.

## 0.0.23 — 2026-12-15
- CI 49423974907 erfolgreich: 15 Testgruppen inklusive erweiterter Oberflächen und neutraler Initialisierung, Windows-Export/Upload bestanden.
- V07 Acid-Runner, V08 Gravity-Titan, V09 Spore-Stalker und P07 Corrosia, P08 Baryon, P09 Mycelia als planare Profile ergänzt. 72 Paare, 864 spezifische Fahrertripel und 864 neutrale Basis. Alle bisherigen 30 Paare und Fahrerwerte unverändert. Neue Welten erhalten drei passende KI-Chassis. Neue vorläufige Balanceparameter, keine realen Schadens-, Höhen- oder Bewuchsmechaniken.
- Erweiterte Regression mit allen 72 Tempodeckeln und sechs neuen Heimatwelt-Szenen insgesamt; Skill v0.1.24. CI ausstehend. Keine neuen Modelle, Strecken oder Waffen.

## 0.0.24 — 2026-12-15
- 0.0.23: alle 15 Testgruppen, Windows-Export und Upload bestanden (Run 49424362294).
- V05 Hydro-Dart, V06 Gale-Phantom, V11 Zero-G Striker sowie P05/P06/P11/P12 ergänzt. Alle 144 kanonischen Paare haben planare Fahrwerte; 1728 Fahrertripel, keine neutrale Basis für gültige Auswahl. Alle vorherigen 72 Paare und 72 Fahrerwerte unverändert. Neue KI-Chassis je Welt.
- Erweiterte Tests prüfen alle Tempodeckel und vier neue Heimatwelt-Szenen; bisherige Fallback-Tests auf direkten neutralen Start und unbekannte IDs umgestellt, da alle kanonischen Paare vorhanden sind. Menütest erwartet Wind-Planarprofil. Skill v0.1.25. CI ausstehend. Keine tatsächliche Wasserfahrt, Schweben, Windkräfte, Gravitation, neuen Modelle oder Strecken.

## 0.0.25 — 2026-12-15
- CI 49424749824 erfolgreich: 15 Testgruppen, Windows-Export/Upload.
- Dynamische Hitze-/Korrosionszonen auf P04/P07 mit sichtbaren kreisförmigen Markierungen, zeitabhängigem Schildschaden und vorläufigen Fahrzeugresistenzen. Gemeinsamer Lifecycle, eigene Umweltzähler, kein Waffentreffer. Alle Fahrer- und Fahrprofilwerte unverändert.
- Neue Modell-/Szenenregression, docs/WORLD_HAZARDS.md, Skill v0.1.26. CI ausstehend. KI nutzt dieselben Schäden, aber keine Ausweichlogik; keine Flüssigkeit, tatsächliche Temperatur- oder neue Streckengeometrie.

## 0.0.26 — 2026-12-15
- 0.0.25: alle 16 Testgruppen, Windows-Export und Upload bestanden (Run 49425274435).
- Aeolus: zwei lokale Windzonen, deterministische 4-s-Böen, fahrzeugspezifische Querbeschleunigung, sichtbare Markierungen und HUD. Kein Vorwärtsschub, keine Höhenphysik; bestehende Kollision und Shutdown bleiben. Neue Regression, Skill v0.1.27.
- Nutzer-Titelbild 2048×1152 und laufende Musikproduktion dokumentiert, Bild-/Audiodateien nicht veröffentlicht. CI ausstehend. Alle kanonischen Werte und bisherigen Fahrprofile unverändert.

## 0.0.27 — 2026-12-15
- 0.0.26: alle 17 Testgruppen, Windows-Export und Upload bestanden (Run 49425757667).
- Baryon/Selene-V: zwei markierte Sprungzonen je Welt, echte begrenzte Körperhöhen, 3g/0,4g, Gravity-Titan geringere Absprunggeschwindigkeit und Zero-G Striker zusätzliche Abwärtsbeschleunigung. Gemeinsamer Zustand für Spieler/KI; horizontale Sweep-Kollisionen und geordnete Tore erhalten. KI-Stuck-Messung planar.
- Neue Modell-/Szenenregression inkl. Barriere bei Maximalhöhe, Skill v0.1.28. CI ausstehend. Werte außer Baryon-Gravitation vorläufig, keine freie Flugphysik, echten Rampen oder neue Strecken. Alle Fahrer- und Fahrprofilwerte unverändert.

## 0.0.28 — 2026-12-15
- 0.0.27: alle 18 Testgruppen, Windows-Export und Upload bestanden (Run 49426223360).
- Pelagia: zwei sichtbare Flachwasserzonen, automatischer Wasserstrahlmodus für Hydro-Dart, situative Tempo-/Beschleunigungs-/Brems-/Grip-/Lenkfaktoren für alle Chassis. Baseline bleibt erhalten, begrenzter Tempoübergang, gemeinsamer Spieler-/KI-Motorpfad, HUD und Reset. Fahrerwerte und 144 Basisprofile unverändert.
- Neue Modell-/Szenenregression, Skill v0.1.29. CI ausstehend. Kein Tiefwasser, Auftrieb, Flüssigkeitssimulation, Radmechanik oder neue Streckengeometrie. Eigene vorläufige Spielwerte.

## 0.0.29 — 2026-12-15
- 0.0.28: alle 19 Testgruppen, Windows-Export und Upload bestanden (Run 49426777046).
- V06: begrenzter Höhenregler auf allen zwölf Welten, 0,32m über Grund, Baryon 0,16m; vertikaler Kollisionssweep, kein Stapeln mit Sprungimpuls. Dieselbe Regel für Spieler/KI, Wasser-Modusname, HUD, Reset. Keine Änderung der 144 Basisprofile oder 72 Fahrerwerte.
- Neue Modell-/Szenenregression, Skill v0.1.30. CI ausstehend. Vorläufige Werte, kein freier Flug, keine Abgründe, Geländeabtastung oder Fahrzeugmodelle.

## 0.0.30 — 2026-12-15
- 0.0.29: alle 20 Testgruppen, Windows-Export und Upload bestanden (Run 49427448374).
- P01/P02: zwei sichtbare Tiefsand-/Eispassagen je Welt mit chassisabhängigen temporären Motorfaktoren; Cryo-Fang Eistraktion und Dune-Viper Sandtraktion. Eis senkt Bremswirkung und Grip einschließlich Drift; Sand senkt Tempoziel mit begrenzter Verzögerung. Spieler/KI gemeinsamer Motorpfad, Basiswerte unverändert, HUD und Reset.
- Neue Modell-/Szenenregression, Skill v0.1.31. CI ausstehend. Vorläufige eigene Spielwerte; keine tatsächlichen Dünen, Blizzard-/Sichtmechanik oder neuen Strecken.

## 0.0.31 — 2026-12-15
- 0.0.30: alle 21 Testgruppen, Windows-Export und Upload bestanden (Run 49428008762).
- P03/P09: wiederverwendbare Tiefschlamm- und Rankenpassagen, chassisabhängige situative Faktoren. V09 räumt bewegungsabhängig ein Feld für alle Teilnehmer für fünf Rennsekunden; sichtbare Marker verschwinden/kehren zurück. Keine Änderungen der bisherigen Basis-/Fahrer-/Zonenwerte.
- Neue Modell-/Szenenregression, Skill v0.1.32. CI ausstehend. Vorläufige Spielwerte, keine massive Pflanzengeometrie, Sporen-/Sichtmechanik, Einsinken oder neue Strecken.

## 0.0.32 — 2026-12-15
- 0.0.31: alle 22 Testgruppen, Windows-Export und Upload bestanden (Run 49428487256).
- P10: Schotterzonen, begrenzte Bodenwellen-Sprünge und einmalige Landedämpfung, V10 spezialisiert. P12: kontinuierlich tempoabhängige lokale Grip-/Brems-/Lenkfaktoren, V12 behält mehr Kontrolle. Alle bisherigen Basis-, Fahrer- und Zonenwerte unverändert. Alle zwölf Welten verfügen nun über mindestens eine dynamische lokale Mechanik.
- Neue Modell-/Szenenregression, Skill v0.1.33. CI ausstehend. Vorläufige eigene Spielwerte, kein echtes Geröllobjekt, Rampenmesh, Regen-/Flüssigkeitssimulation oder neue Streckengeometrie.

## 0.0.33 — 2026-12-15
- 0.0.32: alle 23 Testgruppen, Windows-Export und Upload bestanden (Run 49428956235).
- V02/V05 erhalten eigene Impulsenergie-Profile (Cryo Twin Pulse/Hydro Bow Pulse), individuelle Geschwindigkeit, Reichweite, Schaden, Intervall und Farbe/Längsform. Fahrerbonus einmal auf Waffenbasis, KI verwendet gleiches Profil, übrige zehn Chassis behalten Arc Pulse als Platzhalter. Menü/HUD zeigen tatsächlich aktive Waffen. Alle Fahrer- und Fahrprofilwerte unverändert.
- Neue Modell-/Szenenregression, Skill v0.1.34. CI ausstehend. Einzelne schnelle Bolzen statt finaler Zwillingswaffenmontage; keine Strahlphysik, Abkühl-/Wettereffekte, neue Defensiv-/Heckwaffen oder reale Waffensimulation.

## 0.0.34 — 2026-12-15
- 0.0.33: alle 24 Testgruppen, Windows-Export und Upload bestanden (Run 49429381808).
- V03 Mire Heavy Plasma, V06 Gale Rotary Plasma und V11 Vacuum Twin Plasma erhalten eigene Offensivprototypen, Kugelvisualisierung, Schaden, Kadenz und Reichweite. Fünf individuelle Profile, sieben Arc-Pulse-Platzhalter. Keine Änderungen der bisherigen Waffen-, Fahr- oder Fahrerwerte.
- Bestehende Waffentests auf fünf Profile erweitert, neue Plasma-Szenenregression für Spieler/KI, Schutz und Reset. Skill v0.1.35. CI ausstehend. Kein Flächenschaden, reale Waffenphysik, rotierendes Modell, Zwillingsläufe oder finale Ausrüstung.

## 0.0.35 — 2026-12-15 — Menü-Hotfix
- 0.0.34: alle 25 Testgruppen, Windows-Export und Upload bestanden (Run 49429790860).
- Nutzer meldet auf 0.0.33: keine Rennstartmöglichkeit, Gamepad nur Feldfokus. Startbutton direkt unter Auswahl, expliziter Viewport-Anker, kurze Hinweise, scrollbare Details, Controller-Direktauswahl via D-Pad/Stick, A/Start, F5. Fehlermeldung und erneuter Startversuch.
- Neue Viewport-Ereignisregression statt ausschließlich programmatischer Signalaufrufe; Skill v0.1.36. CI ausstehend; reale Hardwareursache und Abnahme noch offen. Keine Gameplay-Änderung.

## 0.0.36 — 2026-12-15 — Menü-Fallback und Diagnose
- 0.0.35: alle 26 Testgruppen, Export und Upload erfolgreich (Run 49430334083). Physische Hardwareabnahme fehlt weiterhin.
- Direkte Maus-Pfeile an allen drei Feldern, letzter Feldfokus als Rückfall, F2-Menüdiagnose für Geräte/Ereignisse/IDs/Startstatus. Lokale Startprotokollierung. Erweiterte bestehende Eingaberegression für Pfeilklicks, Diagnose, Fokusverlust und ungültigen Start mit Retry. Skill v0.1.37, CI offen. Keine Fahr-/Waffen-/Fahreränderung.

## 0.0.37 — 2026-12-15
- 0.0.36: alle 26 Testgruppen, Export und Upload erfolgreich (Run 49431055285).
- Erweiterbare lokale MP3-Playlist mit GameBlamer-Soundtrack als privatem Paket, ein persistenter Player, F6/F7, Menüstatus und neue Regression. Sechs Originaldateien mit Prüfsummen erfasst; keine Audiofiles im öffentlichen Repo. Keine Änderung von Fahrerwerten, Waffen oder Fahrphysik. Skill v0.1.38, CI und Hardware-/Hörabnahme offen.

## Designentscheidung nach 0.0.37 — 2026-12-15
- Karriere als Hauptspiel verbindlich, Planetenaufstieg über Rennpunkte und progressive Fahrzeug-/Waffen-/Upgrade-Angebote. Freie Auswahl bleibt Entwicklung und spätere Netzwerk-Matches. docs/CAREER_DESIGN.md mit offenen Designwerten, Architektur und Abnahmekriterien. Skill v0.1.39. Nur Dokumentation; keine Runtime-/Versionsänderung, keine Behauptung vorhandener Karriere oder Netzwerkfunktion.

### 0.0.37 — Audio-Testkorrektur
CI 49431812965 scheiterte ausschließlich in der neuen Soundtrack-Suite: ungültig kopierte Base64-Stille ergab leere Testdateien. Ersetzt durch vollständige 504 Bytes (sieben MP3-Frames), lokal aus ffmpeg-generierter Stille rekonstruiert, Hex-Dekodierung mit Längenprüfung. Laufzeitcode, Songs und Spielwerte unverändert. Neue CI ausstehend.

## Designergänzung — Rennbelohnungen und Respawn
- 0.0.37 Audio-Testkorrektur: CI 49432481651 erfolgreich.
- Nutzerkanon: Credits aus Abschüssen/Wert-Pickups, Karrierepunkte nur Platz 1–3, fünf Siege als Aufstiegsbeispiel; zufällige Wert-/Reparatur-/Waffenlade-Pickups je Rennen und Gegner-Respawn nach 1s am Zerstörungsort. Vorschlag 10/6/4/0 und 50 Punkte, getrennt von verbindlichen Regeln. docs/RACE_REWARDS_AND_PICKUPS.md und Skill v0.1.40, nur Design; bisherige Spielwerte/Runtime unverändert.

## 0.0.38 — 2026-12-15
- 0.0.37: 27 Testgruppen und Export bestanden (Run 49433024387).
- Nutzer korrigiert Platzierungspunkte verbindlich auf 10/9/8/0; 50 Punkte vorläufige Qualifikation (5/6/7 Rennen bei gleicher Platzierung).
- Isolierte CareerPoints, RaceLedger und CareerProgress mit getrennten Weltpunkten/Credits, Event-/Leben-/Pickup-/Race-ID-Deduplizierung, Modustrennung und vorläufiger Abbruchregel. Neue Regression. Skill v0.1.41. Keine Renn-/Save-/Shop-Anbindung und noch keine Pickups oder 1s-Respawn. CI offen.

### 0.0.38 — Testkorrektur
Run 49433559113 scheiterte beim GDScript-Parser der neuen Karriere-Testgruppe: Typinferenz bei Zugriff auf untypisiertes Array-Literal. Expliziter int-Typ; keine Änderung an Punkte-, Credit- oder Rennlogik. Erneute CI ausstehend.

## 0.0.39 — 2026-12-15
- 0.0.38: 28 Testgruppen und Windows-Export/Upload bestanden (Run 49434775598).
- Projektilbesitzer per Index/RID, bestätigte Fahrzeugzerstörung als Event; 20 vorläufige Testcredits je gegnerischem Leben, gemeinsame Spieler-/KI-Logik, Umwelt nicht gutgeschrieben. Neues Ledger je Versuch, kein Karrierezugriff; HUD Credit- und Rangpunkte-Vorschau.
- Gewählte Rennen: Gegner nach 1s an identischer Position, Fahrzeugmesh verborgen und orange Markierung sichtbar; Kollision reserviert Platz. Spieler 2,5s, Schutz 1s, neutraler Testfixture unverändert. Keine Torfortschrittsgutschrift; Rundungsschutz. Neue Regression, Skill v0.1.42. CI offen, keine Pickups, Ladungen, Karriere-UI, Save oder fertigen Explosionseffekte.

## 0.0.40 — 2026-12-15
- 0.0.39: alle 29 Gruppen und Windows-Export/Upload bestanden (Run 49435291211).
- 0.0.40: vier Wert-Pickups (je 15 Testcredits) und vier Reparatur-Pickups (bis 35 Schildpunkte, individuelle Obergrenze) pro ausgewähltem Entwicklungsrennen. Zufällige eindeutige Slots 5–65 in Fünferschritten auf dem 80-Punkt-Oval, zufällige Spur -2/0/+2, neuer RNG-Wert je Reset, reproduzierbar per Seed. Planarer Bewegungssweep mit 1,6 Spielmeter Radius, Spieler zuerst dann KI in Indexreihenfolge, einmaliger Verbrauch; volle Schilde lassen Reparatur liegen. Keine Aufnahme bei Countdown, Finish, deaktiviertem oder bereits fertig gefahrenem Teilnehmer. Marker ohne Kollisionskörper, Credits nur Testledger. Keine Aufladungen, Munitionsbegrenzung, Item-Nachspawn, gezielte KI-Pickup-Suche, endgültige Strecken-/Assetmodelle oder Karriere-Save. Zahlen vorläufig.
- Neue Regression, Skill v0.1.43. CI ausstehend.

## 0.0.41 — 2026-12-15
- 0.0.40: 30 Testgruppen und Windows-Export/Upload bestanden (Run 49435854834).
- 0.0.41: begrenzte offensive Waffenladungen in ausgewählten Entwicklungsrennen, je erfolgreichem Impuls eine Ladung. Vorläufige Kapazitäten V02 24, V03 8, V05 16, V06 32, V11 14, übrige sieben Arc-Pulse-Platzhalter 12. Fahrerwerte unverändert; Kapazität kein Fahrerbonus. Vier zusätzliche blaue Auflade-Pickups pro Rennen (12 Gesamt), halbe individuelle Kapazität aufgerundet bis Maximum, volle Vorräte lassen Item liegen. Spieler und KI gleicher Verbrauch, kein Aufladen beim Respawn, voller Vorrat beim Rennreset. Keine Ladung bei Fehlversuch, KI ohne Ladung schießt nicht. Neutraler Direktfixture unbegrenzt. HUD zeigt Vorrat/EMPTY und tatsächlich aufgeladene Menge. Keine Heckmunition, gezielte KI-Pickup-Suche, finalen Modelle oder Karriere-Save. Zahlen und Respawn-Ladungsregel vorläufig.
- Neue Regression, Skill v0.1.44, CI ausstehend.

## 0.0.42 — 2026-12-15
- 0.0.41: 31 Testgruppen und Windows-Export/Upload bestanden (Run 49436597570).
- 0.0.42: KI-Pickup-Prioritäten im Vorwärtskorridor 1–18 Spielmeter entlang der Strecke. Reparatur bei Schild <=70%, Ladung <=50%, Werte nur bei kleinem seitlichem Umweg; Score mit Distanz-/Spurkosten. Spur innerhalb +/-2, keine Kehrtwende, offroad/Recovery/Offline/Finish ausgeschlossen, Verkehr und Überhol-Haltezeit haben Vorrang. Bestehende Fahrphysik und regulärer Sammelpfad unverändert; keine Teleportation, keine garantierte Aufnahme bei Konkurrenz. HUD KI-Sammelzähler. Schwellen vorläufig; keine finale KI-Balance, Karriere-Save oder neue Waffen.
- Skill v0.1.45, neue Regression, CI offen.

## 0.0.43 — 2026-12-15
- 0.0.42: CI 49437180857 erfolgreich.
- Interner Karriere-Rennkontext mit expliziter Session-ID und gemeinsamem In-Memory-Fortschritt; bestätigte Zielreihenfolge schließt Ledger und verbucht Credits/Punkte einmalig. Reset verwirft offene Versuche, behält verbuchte Ergebnisse. Entwicklungsmenü bleibt isoliert; keine öffentliche Karriereauswahl, Besitzprüfung, Save oder Weltfreischaltung. Szenenregression mit injiziertem Zielzustand, kein gefahrenes Komplettrennen. CI offen.

### 0.0.43 — HUD regression hotfix
- CI 49442964867 failed on development-only credit label. Restore explicit test label in development mode, retain career label for internal career context. No economy change; new CI pending.

## 0.0.44 — 2026-12-15
- 0.0.43 hotfix CI 49443986085 bestanden.
- Karriereverwaltung vergibt eindeutige Session-Präfixe selbst statt durch Aufrufer; neuer Szenentest für zwei getrennte Renninstanzen mit gemeinsamem Fortschritt. Noch kein Save: Zähler muss künftig persistiert werden. Keine Änderung an Spielwerten oder öffentlicher Menüführung. CI offen.

## 0.0.45 — 2026-12-15
- 0.0.44 CI 49444382676 bestanden.
- Versionierter Karriere-Snapshot mit Punkten, Credits, verbuchten Renn-IDs und Session-Zähler; vollständige Validierung vor Zustandsübernahme, keine veränderlichen Referenzen. Regression für Wiederherstellung, Duplikate, ungültige Daten und Zähler. Noch keine Dateispeicherung oder öffentliche Karriere. CI offen.

## 0.0.46 — 2026-12-15
- 0.0.45 CI 49444809823 bestanden.
- Lokale Karriere-Dateispeicherung mit validiertem Variant-Format ohne Objektdekodierung, temporärer Datei, vorheriger Sicherung, explizitem Backup-Laden und Fehlerstatus. Defekte Hauptdatei wird nicht still überschrieben. Regression für Dateirundlauf, Sicherung und Korruption. Noch keine automatische Speicherung, UI oder Besitz-/Weltfreischaltung; Windows-Dateiersetzung praktisch nicht geprüft. CI offen.

## 0.0.47 — 2026-12-15
- 0.0.46 CI 49445239420 bestanden.
- Optionaler persistenter interner Karriere-Rennkontext speichert nach Ergebnisverbuchung automatisch. Bei Schreibfehler bleibt Ergebnis im Speicher, HUD meldet Fehler, Reset blockiert bis erfolgreichem Retry ohne Doppelbuchung. Tests für automatisches Speichern und Retry. Noch kein öffentliches Karrieremenü, automatisches Laden oder Wiederherstellungsdialog; Windows-Praxistest offen. CI offen.

## 0.0.48 — 2026-12-15
- 0.0.47 CI 49445670879 bestanden.
- Ausstiegsschutz bei ausstehendem Karriere-Autosave: Escape/Controller-Back, Menüwechsel und reguläres Fensterschließen prüfen Retry. Keine Doppelbuchung. Szenenregression für blockierten und erlaubten Rückweg. Erzwungener Prozessabbruch bleibt ungeschützt; Windows-Fensterschließen nicht praktisch geprüft. Projektmetadaten an Versionsstand angepasst. CI offen.

## 0.0.49 — 2026-12-15
- 0.0.48 CI 49446071880 bestanden.
- Explizite Wiederherstellung der Hauptdatei aus validiertem Backup, beschädigte Datei separat archiviert, gültige Hauptdatei und bestehendes Schadensarchiv nicht überschrieben. Regression für Wiederherstellung und erneutes Speichern. Dialog noch offen; Windows-Praxistest offen. CI ausstehend.

## 0.0.50 — 2026-12-15
- 0.0.49 CI 49446494231 bestanden.
- Separater Karriere-Einstiegscontroller für Neu/Fortsetzen/Wiederherstellen mit Dateizustandsprüfung. Vorhandene oder verwaiste Save-Dateien verhindern stilles Überschreiben. Regression für alle Einstiegszustände. Noch kein sichtbares Menü, Fahrer-/Fahrzeugbesitz oder Weltfreischaltung. CI offen.

## 0.0.51 — 2026-12-15
- 0.0.50 CI 49446916477 bestanden.
- Vorläufige Karriere-Startregeln für einen Zwei-Welten-Vertical-Slice: V01 als einziges Starterfahrzeug, P01 als Start, P02 nach 50 Punkten; Fahrer frei aus gültigem Katalog. Interner Rennstart prüft Regeln; Freischaltung gewährt kein Fahrzeug. Kein endgültiger Kampagnenplan, keine Garage oder UI. CI offen.

## 0.0.52 — 2026-12-15
- 0.0.51 CI 49447325438 bestanden.
- Separates sichtbares Testkarrieremenü (F8 aus Entwicklungsmenü), Neu/Fortsetzen/Recovery, Fahrer- und freigeschaltete Weltwahl, V01 fest, Start mit Autosave und Rückkehr zur Karriere. Freie Entwicklung bleibt Standardstart während Entwicklung. Menüregression für Start und beschränkte Auswahl; Hardware-/Controller-Abnahme offen. Keine persistente Fahrerwahl, Garage oder finale Kampagne. CI offen.

## 0.0.53 — 2026-12-15
- 0.0.52 CI 49447797583 bestanden.
- Karriere-Menü mit direkter Controller-Navigation, Stick-Hysterese, A-Bestätigung, Start und View-Rückweg. View öffnet Karriere aus Entwicklungsmenü; doppelte Menüwechsel blockiert. Fokus- und Auswahlregression ergänzt. Physischer Controller-Test weiterhin offen. CI ausstehend.

## 0.0.54 — 2026-12-15
- 0.0.53 CI 49448213714 bestanden.
- Persistenter Fahrzeugbesitz und atomarer Kaufbaustein; Startvalidierung prüft Besitz. Save-Schema 2 mit Migration von Schema 1 auf bisheriges Starterfahrzeug V01. Tests für Besitz, Kauf, Budget, Migration und ungültige Daten. Kaufpreise im Test sind keine Balanceentscheidung. Händlerfreigabe und Fahrzeugwahl im Menü noch nicht angebunden. CI offen.

## 0.0.55 — 2026-12-15
- 0.0.54 CI 49448627300 bestanden.
- Zentraler Testhändler: V02 erst nach P01-Qualifikation, vorläufig 100 Credits. Kauf auf Zustandskopie, Veröffentlichung erst nach erfolgreichem Save; Fehler und Doppelkäufe ohne Abbuchung. Regression für Angebot, Kauf und Persistenz. Preis nicht final, sichtbares Händlermenü und Fahrzeugwahl offen. CI ausstehend.

## 0.0.56 — 2026-12-15
- 0.0.55 CI 49449030414 bestanden.
- Sichtbare Garage und Testhändler im Karrieremenü, Kauf mit Save und Fehleranzeige, Auswahl ausschließlich eigener Fahrzeuge; gewähltes Fahrzeug an Rennstart übergeben. Controller-Fokus und Regression für Besitzwahl ergänzt. Testangebot und Preise vorläufig; Hardwareabnahme offen. CI ausstehend.

## 0.0.57 — 2026-12-15
- 0.0.56 CI 49449464942 bestanden.
- Fahrzeuggebundene Upgrade-Daten für Motor, Traktion, Offensive und Defensive; vorläufig eine Stufe je Kategorie, Kauf-Domänenbaustein mit Besitz- und Budgetprüfung. Save-Schema 3, Migration von 1/2 ohne erfundene Upgrades. Regression für Kauf, Migration und ungültige Daten. Noch keine Händlerangebote, UI oder Fahr-/Kampfwerteffekte; Preise und Stufen nicht final. CI offen.

## 0.0.58 — 2026-12-15
- 0.0.57 CI 49449872774 bestanden.
- Zentrale vorläufige Werkstattangebote für V01/V02 (Motor 40, Traktion 30, Offensive 50, Defensive 45 Credits). Persistenter Kauf auf Zustandskopie mit Fehler-Rollback, Besitz-/Stufenprüfung und Regression. Noch keine Wirkung im Rennen oder sichtbare Werkstatt; Preise vorläufig. CI offen.

## 0.0.59 — 2026-12-15
- 0.0.58 CI 49450285493 bestanden.
- Upgrade-Wirkung im Karriere-Rennprofil: Motor +10% Tempo/Beschleunigung, Traktion +10% Grip, Offensive +10% Schaden, Defensive +10% Schild. Nach Fahrerboni einmalig auf Kopien, nur Spielerfahrzeug; freie Entwicklung und Gegner unverändert. Vorläufige Balance, Profilregression ergänzt, tatsächlicher Fahrtest und sichtbare Werkstatt offen. CI ausstehend.

## 0.0.60 — 2026-12-15
- 0.0.59 CI 49450700843 bestanden.
- Sichtbare Werkstatt im Karrieremenü: vier Kategorien, fahrzeugbezogene Angebote, installierte Stufe, Preis/Budget, persistenter Kauf und Fehleranzeige. Maus-/Controller-Auswahl aktualisiert Angebote; Einstiegsbuttons im aktiven Profil ausgeblendet. Tests für UI-Kauf, Fokus und Save. Preise/Effekte vorläufig; visuelle und Hardwareabnahme offen. CI ausstehend.

## 0.0.61 — 2026-12-15
- 0.0.60 CI 49451108281 bestanden.
- Szenenbasierte Upgrade-Regression: tatsächliche Renninstanz prüft Tempo, Beschleunigung, Grip, Schaden und Schild, unveränderte Gegner und Entwicklungsmodus sowie erneute Profilanwendung/Reset ohne Stapelung. Kein gefahrener Hardwaretest; CI offen.

## 0.0.62 — 2026-12-15
- 0.0.61 CI 49451518048 bestanden.
- Nach Karriererennen direkt zur geladenen Garage zurück, letzte Fahrer-/Fahrzeug-/Weltwahl innerhalb der Spielsitzung wiederherstellen, sofern weiterhin erlaubt. Gespeichertes Ergebnis erneut laden; ungültige Auswahl ignorieren. Szenenregression mit injiziertem Finish ergänzt. Auswahl noch nicht über Programmneustart persistent; Hardwaretest offen. CI ausstehend.

## 0.0.63 — 2026-12-15
- 0.0.62 CI 49451949141 bestanden.
- Save-Schema 4 speichert letzte gültige Rennwahl vor Start; Fortsetzen stellt sie auch nach Neustart wieder her. Migration 1–3 mit Starterauswahl ohne Verlust von Fortschritt. Nicht freigeschaltete Rennwahl blockiert, Schreibfehler verhindert Start. Tests mit neuer Shell und Migration; CI offen. Ungestartete Menüauswahl wird nicht gespeichert, Hardwaretest offen.

## 0.0.64 — 2026-12-15
- 0.0.63 CI 49452373516 bestanden.
- Normaler Spielstart öffnet die Karriere statt der freien Auswahl. Entwicklungsmodus bleibt separat erreichbar; bestehender Eingabetest nutzt expliziten Entwicklungsstart. Karriere-Startregression aktualisiert. Prototyp, kein fertiges Titelmenü; CI und Hardwaretest offen.

## 0.0.65 — 2026-12-15
- 0.0.64 CI noch nicht abgeschlossen.
- Karrieremenü zeigt Fortschritt des ausgewählten Planeten, verbleibende Punkte und Freischaltstatus. Controller-/Mauswahl und Wiederherstellung aktualisieren die Anzeige. Weitere Welten ausdrücklich noch nicht im Prototyp. Regression ergänzt; CI und Hardwaretest offen.

## 0.0.66 — 2026-12-15
- Menütransaktionen prüfen validierten aktuellen Hauptspielstand vor Fahrzeug-/Upgradekauf und Rennstart; veraltete, fehlende oder beschädigte Hauptdatei blockiert statt Überschreiben. Tests für explizite Recovery und konkurrierende Leser. Kein prozessübergreifender Dateilock; CI und Hardwaretest offen.

## 0.0.67 — 2026-12-15
- Explizites Neuladen bei veraltetem, fehlendem oder beschädigtem Spielstand im Karrieremenü. Käufe und Rennstart bis zur Klärung blockiert, Recovery bleibt explizit. Regression ergänzt; CI 0.0.64–0.0.67 noch nicht bestätigt, Hardwaretest offen.

## 0.0.68 — 2026-12-15
- Fortschrittsbalken mit zentraler Qualifikationsschwelle, getrennte Transaktionsmeldungen bleiben bei Auswahlwechsel sichtbar. Regressionen ergänzt. CI 0.0.64–0.0.68 noch nicht bestätigt; Hardwaretest offen.

## 0.0.69 — 2026-12-15
- CI-Stabilisierung: zwei weitere Entwicklungsmenü-Tests nach Umstellung des Standardstarts auf Karriere explizit auf Entwicklungsmodus gesetzt; fehlendes Menü beendet Test mit Fehler. Einzelaufrufe der Godot-Tests auf 120 s, Export auf 180 s begrenzt; Aufruf wird protokolliert. Seit 0.0.64 hängende Tests: plausible Ursache gefunden, genaue Laufzeitlogs noch nicht verfügbar. Bestätigung durch CI ausstehend.

## 0.0.70 — 2026-12-15
- 0.0.69 CI 49454842158 bestanden; komplette aktuelle Regression und Windows-Export erfolgreich. Ältere hängende Einzelstände nicht rückwirkend als bestanden gewertet.
- Explizite erweiterbare Test-Planetenkette mit zusammenhängender Vorgängerqualifikation und namentlicher Anzeige des nächsten Planeten. P01/P02 bleiben vorläufig; keine neue endgültige Reihenfolge. Regression ergänzt, CI offen.

## 0.0.71 — 2026-12-15
- 0.0.70 CI 49455203385 bestanden.
- Dritter Testplanet Bog-Prime nach Qualifikation auf P01/P02; Mire-Crusher als zusätzliches Händlerangebot für vorläufig 150 Credits. Händler unterstützt mehrere Angebote und fahrzeugbezogene Werkstatt. Kein endgültiger Kampagnenplan; CI und Hardwaretest offen.
