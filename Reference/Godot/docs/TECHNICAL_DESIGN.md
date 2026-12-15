# Technical Design v0.1
Godot 4.5.1 Standard (gepinnt, nicht als aktuellste Version behauptet), GDScript, Windows x64 als erstes Ziel. Compatibility-Renderer für frühe Tests; Zielrenderer nach Messung.
- scenes/main.tscn: Einstieg.
- scripts/main.gd: prozedurale Szene, Eingabe, Kamera, fahrphysikgesteuerte Gegner; später aufteilen in Track, Vehicle, RaceDirector und HUD.
- scripts/rival_brain.gd: Segmentprojektion und metrische Vorschau, drei Tempo-/Spurprofile, einfache Hindernis- und Recovery-Regeln, Ausweichspuren +/-3.4 m mit Freiraumbewertung gegen erkannte Fahrzeuge; gestaffelte Startpositionen bei -4/-8/-12 Streckensegmenten. Drei unabhängige ArcadeDrive-Instanzen; keine Teleports während des Rennens.
- tests/test_rival_brain.gd: isolierte Rundensimulation, Hindernis-/Recovery-Entscheidungen, 3-s-Regression und 15-s-Szenentest plus Fortsetzung bis 60 s mit Spieler ohne Eingabe und allen drei Gegnern; explizite Szenenskript-/Werttypen und zeitlich begrenzte KI-Zustandslogs.
- scripts/race_input.gd: typisierte Fahranweisung, Tastatur-/Standardgamepad-Mischung, kontinuierliche Totzonen, aktivitätsbasierte Auswahl eines Controllers, begrenzter Xbox-/XInput-Namensfallback für unbekannte Zuordnung, lokaler Diagnose-HUD mit Rohwerten und letztem Event. Keine Garantie für unbekannte Rohbelegungen.
- tests/test_race_input.gd: synthetische Normalisierungs-, Auswahl-, Mischungs- und Fahrmodellintegrationstests; kein Hardwaretest.
- scripts/arcade_drive.gd: eigenständiges planares Geschwindigkeitsmodell mit longitudinaler Beschleunigung, lateraler Dämpfung und geschwindigkeitsabhängiger Lenkung; Integration über CharacterBody3D.move_and_collide; gedämpfte planare Wandreaktion und gleichermaßen auf beide Fahrzeuge angewandter relativer Normalimpuls (gleiche Masse, Restitution 0.18). Statische Leitplanken Layer 1, Fahrzeuge Layer 2, rotationsinvariante Zylinderhüllen.
- tests/test_arcade_drive.gd: deterministische Grenzfalltests.
- tests/test_collisions.gd: mathematische Wand-/Paarimpulstests und echte Szenenkontakte gegen innere/äußere Begrenzung sowie Rivalen.
- scripts/race_progress.gd: unabhängige zustandsbasierte Rundenlogik, sequenzielle gerichtete Tore und begrenzte Sektor-Schätzung für Ranking.
- scripts/race_director.gd: Countdown, Rennuhr, separate Fortschrittsinstanzen, Zielreihenfolge, Live-Platzierung und Spielerfinish.
- tests/test_race_director.gd: Zustands-, Reihenfolge- und Szenenintegrationstests.
- tests/test_race_progress.gd: Headless-Selbsttest.
- .github/workflows/ci.yml: Import, Testskript-Parse-Preflight, Regression und Start auf Standard-Linux-Runner. Nach bestandenem Smoke-Test Export mit gepinnter 4.5.1-Standardvorlage, getrennte EXE/PCK, CI-Artefakt mit Lizenzdateien und Prüfsummen. Kein Signieren oder Installer; kein nativer ARM64-Build.
Grenzen: vereinfachte Kollisionshüllen, sequenzielle, approximative Fahrzeugkontakte ohne Winkelimpuls, Platzierung zwischen Toren approximiert per Sehnenprojektion, keine vollständige Ergebnisliste nach Spielerfinish; Torlogik erkennt kein Verlassen der Strecke zwischen zwei gültigen Toren.

scripts/arc_pulse.gd: getrennte Kampfzustände, typisierte Feueranweisung, PhysicsDirectSpaceState3D-Ray-Sweep mit Besitzer-RID-Ausschluss, Schildwerte und Reset, eigene primitive Energieeffekte. tests/test_arc_pulse.gd: physische Treffer-, Barriere-, Reichweiten- und Zustandsregression. Zerstörung und KI-Kampf fehlen.

0.0.14: ArcPulse verwaltet zusätzlich Ausfall-/Schutzzeiten und Ausfallzähler pro Fahrzeug. Main überspringt Offline-Motor/Checkpoint-Updates und behandelt Offline-Kontakt als Wandreaktion. Neustart ohne Positionsänderung; einfacher Warnmarker aus eigener Geometrie. tests/test_vehicle_lifecycle.gd prüft Zustandsmathematik und Szene. Keine KI-Waffen oder physische Zerstörung.

## Zielarchitektur gemäß Nutzerkanon
Fahrzeugdefinitionen und Planeten-/Oberflächenprofile getrennt mit stabilen IDs V01–V12/P01–P12; gemeinsame Fahr- und Waffen-Schnittstellen, pro Fahrzeug austauschbare Antriebs-, Schutz- und Ausstattungsprofile. Später Gravitation, Wind, Wasser, Temperatur, Korrosion, Sicht und Höhenbewegung implementieren. Bestehende planare Regressionen als neutrale Testfixture erhalten. Keine bereits implementierten Profile behaupten. Maßgeblich: docs/VEHICLES_AND_WORLDS.md.

0.0.15: scripts/content_catalog.gd enthält kompilierbare GDScript-Datenprofile, Lookup mit tiefen Kopien und qualitative Paarbewertung. tests/test_content_catalog.gd prüft 12+12 IDs, Ausstattung, Referenzen, Mutation und 144 Paarungen. Keine Anwendung auf Fahrphysik oder KI; aktuelle Greybox unverändert.

0.0.16: scenes/game_shell.tscn / scripts/game_shell.gd verwalten Auswahlmenü und neutrale Rennszene. scripts/selection_menu.gd zeigt Katalogdetails und qualitative Eignung. Main akzeptiert vor Szenenstart valide Fahrzeug-/Welt-IDs als Metadaten, keine Physikmodifier. tests/test_selection_menu.gd testet Signalübergabe, Reset, Rückkehr und zweiten Start. Separater Main-Smoketest bleibt erhalten.

0.0.17: scripts/drive_profiles.gd definiert V01/V10/V12 und explizite Oberflächenmodifier P01/P10. ArcadeDrive nutzt instanzbasierte Werte; Masseneinfluss im Paarstoß, Gleichmassenzweig bleibt. RivalBrain nutzt tatsächlichen Tempodeckel. Nur unterstützte Auswahl aktiviert Profile für Spieler und drei KI-Fahrzeuge; sonst neutral. tests/test_drive_profiles.gd prüft Unterschiede, Impuls, Reset und Szenenintegration. Keine neue Geometrie.

## Geplante dritte Profilebene: Fahrer
Kanonische unabhängige Definitionen in data/drivers.json, docs/DRIVERS.md; stabile D01–D12, V-/P-Referenzen nur für Herkunft. Vorläufige Komposition aus Basis, Oberfläche, Fahrerfaktor; sechs Werte exakt speichern. Separate Laufzeitintegration, keine Änderung an bestehender Physik durch diesen Dokumentationscommit. Keine Zusage für vollständige 1.728 Fahrkombinationen. Identische Komposition für Spieler und KI; Reset idempotent.

0.0.18: driver_catalog.gd lädt und validiert data/drivers.json (expliziter Exportfilter), liefert tiefe Kopien und enumeriert 1.728 Tripel. Menu/GameShell/Main transportieren eine unabhängige Fahrer-ID; direkter Szenenstart ohne Fahrer bleibt erhalten. Fahrerboni noch nicht aktiv. tests/test_driver_catalog.gd prüft kanonische Werte und Tripel, Menüregression prüft Übergabe und Reset. Keine Änderung des Motors.

0.0.19: driver_profiles.gd komponiert unveränderte Basisdaten mit Fahrerfaktoren. ArcadeDrive erhält Werte pro Instanz; ArcPulse speichert individuelle Kapazitäten, Cooldowns und Schaden je Teilnehmer, Projektil trägt Schaden. Main weist drei andere Fahrer deterministisch zu; kein KI-Autofeuer. tests/test_driver_profiles.gd prüft 1728 Tripel und reale Szene. Direkter Start ohne Fahrer bleibt neutral. Menu/HUD zeigen wirksame Werte. Keine neuen Spezialantriebe.

0.0.20: RivalCombat.target_for prüft ersten tatsächlichen Kontakt entlang der Chassisrichtung mit derselben ArcPulse.trace-Funktion wie das Projektil. Main aktiviert KI-Kampf für Fahrer-Menürennen; neutrale direkte Testszene bleibt ausgenommen. Kein Steuereingriff; pro Teilnehmer Schusszähler. tests/test_rival_combat.gd prüft autonome Schussentscheidung und reale Treffer, keine vollständigen Kampfrunden. Fahrer-/Fahrzeug-/Weltkatalog unverändert.

0.0.21: DriveProfiles erweitert auf V01/V02/V03/V04/V10/V12 × P01/P02/P03/P04/P10; explizite Modifier und sichere fehlende-Paar-Abfrage. Neue Welten nutzen V02/V03/V04 als KI-Chassis, bestehende Welten V01/V10/V12. Fahrerkomposition unverändert. tests/test_expanded_surfaces.gd prüft 30 Paare, Tempodeckel, Seitengleiten und drei Szenen. Weiterhin planare Greybox, keine Spezialantriebe oder Lava-/Temperaturmechanik.

0.0.22: Main leert rival_vehicle_ids explizit und übernimmt nur bei aktivem Profil validierte IDs per assign(); vermeidet untypisierte Array-Fallbacks. Erweiterte Szenentests prüfen neutrale und nicht unterstützte Auswahl inklusive Motor- und Schildwerten. Keine Änderung der Fahrparameter.

0.0.23: CHASSIS/SURFACES um V07/V08/V09 und P07/P08/P09 erweitert, vorherige 30 Paare unverändert. 72 explizite Kombinationen, KI-Chassis per Welt, Fahrerkomposition unverändert. Corrosia/Baryon/Mycelia nur planare Motorparameter; keine tatsächliche Gravitation, Säureschäden oder Bewuchsinteraktion. Testmatrix und Szenenregression erweitert.

0.0.24: CHASSIS und SURFACES vollständiges kartesisches 12×12-Produkt, alle bisherigen 72 Paare numerisch unverändert. Neue planare Labels und KI-Chassis, kein Spezialantrieb oder neue Geometrie. Fahrerkomposition unverändert; alle 1728 gültigen Tripel haben spezifische Basiswerte. Direkter Neutralstart und unbekannte IDs bleiben geprüft. Testmatrix und vier zusätzliche Szenen; CI ausstehend.

0.0.25: WorldHazards verwaltet Zonen, fahrzeugspezifische Raten, Bruchteile, Exposition und Schadenszähler. Main erzeugt sichtbare primitive Markierungen und wertet Positionen während step_combat nach combat.advance aus. ArcPulse.apply_damage teilt Lifecycle für Waffen-/Umweltschaden; nur apply_hit erhöht Waffen-Hits. Neutrale Fixture bleibt ohne Zonen. Endpunktprüfung, keine Flüssigkeits-/Temperatursimulation. Neue Regression.

0.0.26: WorldWind definiert lokale Exposition und deterministische Querbeschleunigung auf P06. Main integriert nach ArcadeDrive.step vor move_and_collide, Geschwindigkeit begrenzt, gleiche Regel für Rivalen. Keine zusätzliche Wirkung außerhalb der Zone oder bei Offline-Fahrzeugen. Markierungen und HUD, neue Modell-/Szenenregression. Keine vertikale Dynamik.

0.0.27: WorldGravity verwaltet je Racer Höhe, Vertikalgeschwindigkeit, Eintrittslatch, Sprünge und Landungen. Main aktualisiert Körper-Y nach horizontalem Kollisionssweep, Höhe maximal 0,65m über Grund-Y 0,12. Bestehende 0,9m Hulls und 1m Barrieren überlappen über den Höhenbereich; keine neue freie 3D-Kollisionssimulation. Torprüfung bleibt planar, KI-Recovery misst X/Z. Kein Sprung bei Stillstand, Offline-/Countdown-/Finish-Freeze, Reset. Neue Regression.

0.0.28: WorldWater.step umschließt den vorhandenen ArcadeDrive.step für Spieler und KI. Temporäre situative Faktoren, reduzierte Throttle-Zielgeschwindigkeit und begrenzte Drag-Verzögerung; Basiswerte sofort wiederherstellen, keine Änderung des globalen Motors. Zwei lokale sichtbare Zonen, Modus/Eintrittszähler, Reset. Keine echte Flüssigkeit oder Tiefwasserphysik. Neue Regression.

0.0.29: HoverDrive identifiziert V06 pro Racer, regelt Y aus tatsächlicher Körperposition mit move_toward und vertikalem move_and_collide in Main.apply_height. Exklusiv zu WorldGravity-Sprung, unveränderter planarer Motor. Baryon-Ziel 0,16m, sonst 0,32m; 0,5 bzw. 0,8m/s. Countdown/Finish/Offline unverändert, Reset erdet. Keine freie Flugphysik oder Geländeabtastung. Neue Regression.

0.0.30: WorldTerrain definiert P01/P02-Zonen mit temporären Faktoren für Tempoziel, Beschleunigung, Bremse, Grip und Lenkung. Main.step_motor wählt exklusiv WorldTerrain oder vorhandenen WorldWater-Pfad, danach unveränderte Kollisionssweeps. ArcadeDrive.step optionaler Drift-Grip-Faktor default 1.0; alte Aufrufe unverändert. Eis kein zusätzlicher Drag, Sand begrenzter Drag über Tempoziel. HUD/Eintrittszähler, Reset und neue Regression.

0.0.31: WorldTerrain um P03/P09 ergänzt. Per-Zone regrow-Timer und per-Racer cuts, räumt bei V09 ab 2m/s eine Zone für fünf Rennsekunden; normale Motorlogik im geräumten Feld für alle. Main.advance vor Bewegung, Marker nach Bewegung aktualisieren, Reset stellt alle Marker und Zähler wieder her. Keine massive Pflanzenkollision, keine Einsinkphysik. Neue Regression.

0.0.32: P10/P12 WorldTerrain; P12 Faktoren per lerp von neutral zu vollem Malus abhängig vom planaren Tempo vor Motorschritt. P10 WorldGravity-Faktor 1g mit eigenen Absprungwerten und einmaliger Motor-Geschwindigkeitsretention bei Landungszählerwechsel in Main.apply_height. V06 exklusiv Hover. Andere Welten Retention 1.0; bestehende Kollision und Torregeln. Neue Regression, keine tatsächlichen Rampen oder Flüssigkeitssimulation.

0.0.33: WeaponProfiles liefert tiefe Kopien für V02/V05; DriverProfiles.combat(driver, vehicle) komponiert Waffenbasis und Fahrerwerte. ArcPulse verwaltet individuelle Shot-Snapshots (speed, remaining, damage), eigenes Material und BoxMesh für Energieimpulse; alter SphereMesh-/Defaultpfad bleibt. KI-Reichweite min(20, aktive Spielreichweite). HUD/Menü zeigen tatsächliche Profilnamen. Neue Regression; keine finalen Waffenmontagepunkte oder zusätzlichen Effektfamilien.

0.0.34: WeaponProfiles enthält zusätzlich drei Plasma-Profile. ArcPulse liest optional orb_radius für das SphereMesh, Standardradius bleibt 0,22. Kollisionsstrahl unverändert; Radius beeinflusst nur Darstellung. Identischer Spiel-/KI-Pfad, unveränderte Komposition und bisherige Profile. Neue Regression.

0.0.35: SelectionMenu full-rect, Startbutton vor RichTextLabel; verkürzte Hinweise und Fokusreihenfolge. _input verarbeitet rohe D-Pad/A/Start/Stick-Ereignisse und F5 vor GUI, Hysterese pro Gerät/Achse, ändert OptionButton-Wert mit item_selected-Emission; Maus-Dropdown bleibt. GameShell meldet abgelehnte Konfiguration im Menü. Viewport.push_input-Regression für Gamepad, Maus, F5, Layout und Rückweg. Keine Hardwarebestätigung durch Headless-Test.

0.0.36: sichtbare vorher/nachher-Buttons pro OptionButton, gemeinsame cycle_picker-Funktion, FOCUS_NONE für Hilfsbuttons, Fokus-Rückfall auf last_field. F2 zeigt lokale Geräte und letzte Rohereignisse, Auswahl-IDs und Startstatus; Startanforderung per print. Vorhandener Viewport-Test um echte Maus-Pfeilklicks, Fokusverlust und Retry nach ungültigem Shell-Request erweitert. Keine Änderungen der Spielmechanik.

0.0.37: Soundtrack-Node unter GameShell, DirAccess scan externer Music-Ordner, AudioStreamMP3.load_from_file nur je aktuellem Track. Alphabetische Schleife, fehlende/leer Dateien überspringen, höchstens ein Durchlauf bei Fehlern. AudioStreamPlayer.finished -> play_next; F6/F7 unabhängig vom Rennen, Menüstatus. Keine öffentliche Audiofile, keine Änderung der Fahrphysik. Neue Regression mit generierter Stille.

## Geplante Modus- und Progressionsarchitektur
Siehe docs/CAREER_DESIGN.md. CAREER/DEVELOPMENT/NETWORK_MATCH getrennt, Karrierezustand und ProgressionCatalog mit stabilen IDs, konfigurierbare Freischaltungen, Besitz und Upgrades, einmalige RaceResult-Verbuchen, versionierter lokaler Save. Noch kein Code. Bestehende Rennphysik, freie Entwicklung und Fahrerwerte bleiben unverändert.

## Geplante RaceLedger-, Pickup- und Respawn-Schicht
RaceContext mit Race-ID/Seed; bestätigte Zerstörungsereignisse mit Verursacher/ID; atomarer Pickup-Verbrauch an geprüften zufällig gewählten Slots; einmalige Credits getrennt von Rangpunkten. Gegner-Respawn exakt 1s am gespeicherten Zerstörungsort ohne Torfortschritt, Ladungskapazitäten pro Waffe. Technische Abnahmekriterien in docs/RACE_REWARDS_AND_PICKUPS.md. Keine Laufzeitänderung.

0.0.38: CareerPoints (10/9/8/0, Schwelle 50), RaceLedger pro Versuch (Status, Modus, Welt, Ereignis-/Leben-/Pickup-Deduplizierung, getrennte Racer-Credits), CareerProgress in-memory (Race-ID-Settlement, Punkte je Welt, Budget). Bestätigungsparameter sind Verträge für spätere Simulationsanbindung, keine aktuelle Verifikation von realen Treffern. Keine neue Start-/Save-/Garage-/Freischaltlogik.

0.0.39: Shot.attacker mit RID-Abgleich, ArcPulse.vehicle_destroyed(attacker,target,life_id,cause) bei Schild-Null-Übergang. Main on_vehicle_destroyed speichert Position und verbucht nur RUNNING/nicht bereits fertige Ziele im DEVELOPMENT-Ledger. Reset versiegelt alten Versuch, neue ID instance_id:attempt_number (nur Prozess-Testkontext); Finish schließt Ledger, HUD zeigt Credits und Punkte-Vorschau. Ausgewählte Rennen: rapid_opponent_respawn 1s, Marker als fester Wrackplatzhalter, Mesh aus/ein, exakt gespeicherte Position bei Recovery; vorhandener Collider und Schutz 1s. Spieler und neutrale Fixture 2,5s. Keine realen Pickups, persistente Wirtschaft oder vollständige CombatEvent-Zeitstempelprotokollierung. Neue Regression.

0.0.40: vier Wert-Pickups (je 15 Testcredits) und vier Reparatur-Pickups (bis 35 Schildpunkte, individuelle Obergrenze) pro ausgewähltem Entwicklungsrennen. Zufällige eindeutige Slots 5–65 in Fünferschritten auf dem 80-Punkt-Oval, zufällige Spur -2/0/+2, neuer RNG-Wert je Reset, reproduzierbar per Seed. Planarer Bewegungssweep mit 1,6 Spielmeter Radius, Spieler zuerst dann KI in Indexreihenfolge, einmaliger Verbrauch; volle Schilde lassen Reparatur liegen. Keine Aufnahme bei Countdown, Finish, deaktiviertem oder bereits fertig gefahrenem Teilnehmer. Marker ohne Kollisionskörper, Credits nur Testledger. Keine Aufladungen, Munitionsbegrenzung, Item-Nachspawn, gezielte KI-Pickup-Suche, endgültige Strecken-/Assetmodelle oder Karriere-Save. Zahlen vorläufig. TrackPickups RefCounted, ArcPulse.repair, Main collect_pickups vor Gate-Fortschritt. Kein neues externes API oder Asset.
