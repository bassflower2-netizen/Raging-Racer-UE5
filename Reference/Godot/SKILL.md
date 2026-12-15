# GameBlamer Game Developer Skill v0.1.75

1. Lade AGENTS.md, rules/intellectual_property.md, docs/GAME_DESIGN.md, docs/TECHNICAL_DESIGN.md und die Roadmap.
2. Wähle eine kleine, messbare Entwicklungsaufgabe mit Akzeptanzkriterien. Priorisiere Fahrgefühl, Lesbarkeit und stabile Rennregeln vor Grafikdetails.
3. Implementiere eigenständig und trenne Daten, Spiellogik, Darstellung und Eingabe schrittweise. Nutze feste Physikschritte und explizite Zustände.
4. Führe eine getrennte Codeprüfung durch. Prüfe Grenzfälle (Rückwärtsfahrt, Neustart, Überspringen von Checkpoints), Regressionen und Rechte.
5. Führe Godot-Import, Headless-Tests und bei Bedarf lokale visuelle/Controller-Tests aus. Ein erstellter Test ist kein bestandener Test. Dokumentiere tatsächlich ausgeführte Befehle und Ergebnisse.
6. Aktualisiere Changelog, Roadmap und bei wiederverwendbaren Erkenntnissen dieses Regelwerk. Keine angeblich verifizierten Aussagen ohne Nachweis.
7. Publiziere nur zulässige Projektdateien im öffentlichen Repository; keine fremden Originalinhalte. Kein kommerzielles Release ohne ausdrückliche Freigabe und Rechteprüfung.

## Build- und Testdisziplin
- Engine und Exportvorlage auf exakt dieselbe Version pinnen. Export erst nach Import, Regression und Szenen-Smoke-Test.
- Build-Artefakt auf Existenz, Zielformat, notwendige Datendateien, Herkunftshinweise und Prüfsummen prüfen. Quellcommit und Engine-Version mitliefern.
- Headless-Start, erfolgreicher Export und tatsächlicher Zielplattformtest sind getrennte Nachweise. Keine Windows-Lauffähigkeit allein aus Linux-Export ableiten.
- Entwicklungsartefakte von kommerziellen Releases trennen; keine Signaturschlüssel im Repository. Originale Engine- und Drittanbieterhinweise aus dem gepinnten Tag beilegen.

## Arcade-Fahrdynamik
- Bewegungsmodell separat von Szene, Eingabe und Darstellung halten. Weltgeschwindigkeit in Längs- und Queranteil zerlegen; Traktion und Drift getrennt steuern.
- Feste Physikschritte; Beschleunigung, Bremsen, Rückwärtsfahrt, Stillstand, Traktionswechsel und Reset deterministisch testen. Bremse darf nicht in einem Schritt von Vorwärts- zu Rückwärtsfahrt wechseln.
- Parameter sind zunächst eigene Designhypothesen. Automatisierte Grenzwerttests ersetzen keinen praktischen Fahrgefühltest.

## Physische Kollisionsintegration
- Statische Hindernisse und bewegliche Fahrzeuge in getrennten Kollisionslayern; sichtbare Begrenzungen und physische Körper aus denselben Geometriedaten erzeugen.
- Für Arcade-Fahrzeuge zunächst rotationsinvariante vereinfachte Kollisionshüllen; Bewegungen mit kontinuierlichem Bewegungstest statt Positionssprung ausführen. Abweichung zur sichtbaren Karosserie dokumentieren.
- Aufprallreaktion in Normal- und Tangentialgeschwindigkeit zerlegen, Energie dämpfen und trennende Kontakte nicht erneut reflektieren. Nur echte eingehende Stöße zählen.
- Physiktests müssen neben reinen Mathematiktests die tatsächlich instanziierte Spielszene und Kontaktpartner prüfen. Reset muss freie Startpositionen wiederherstellen.

## Geräteunabhängige Eingabe
- Physische Geräte in eine gemeinsame typisierte Fahranweisung übersetzen; Fahrphysik kennt weder Tastencodes noch Controller-IDs.
- Analoge Achsen und Trigger begrenzen, Totzonen kontinuierlich auf den verbleibenden Wertebereich umskalieren. Gemappte Standardcontroller verwenden, nicht gerätespezifische Rohachsen voraussetzen.
- Aktives Gerät bei tatsächlicher Aktivität behalten; ein inaktives Gerät darf durch ein benutztes Gerät abgelöst werden. Ersatz deterministisch auswählen; ohne Controller neutrale Werte. Digitale Lenkung hat bei einem eindeutigen Tastendruck Vorrang, Bremspriorität bleibt in der Fahrphysik.
- Normalisierung, Geräteauswahl, Eingabemischung und Integration mit dem Fahrmodell getrennt testen. Synthetische Tests ersetzen keinen physischen Controller- und Hotplug-Test.

## Rennorganisation
- Explizite Zustände für Countdown, laufendes Rennen und Spielerfinish; Bewegung und Rennzeit während des Countdowns sperren. Überlauf eines Zeitschritts an der Startgrenze korrekt aufteilen.
- Checkpoint- und Rundenfortschritt getrennt pro Fahrer aus tatsächlich zurückgelegter Bewegung erfassen, niemals allein aus KI-Zielwegpunkten ableiten.
- Platzierung auf bestätigten Toren plus begrenzter Sektorinterpolation aufbauen; abgeschlossene Fahrer nach unveränderlicher Zielreihenfolge sortieren. Gleichstandregel und Näherungen dokumentieren.
- Reset setzt alle Teilnehmer, Countdown, Zeit und Ergebnis zurück. Tests müssen Zustand, Reihenfolge, ungültige Tore und Integration der Szene umfassen.

## Controller-Hardwarefehler
- Synthetische Eingabetests als solche benennen; physische Windows-Controller separat abnehmen.
- Bei Geräteproblemen alle von der Engine erkannten IDs, Zuordnungsstatus, rohe Achsen und letztes Joypad-Event lokal anzeigen. Keine GUIDs oder personenbezogenen Daten veröffentlichen.
- Nicht stillschweigend unbekannte Geräte verwerfen: Diagnose für alle, Standardindex-Fallback nur ausdrücklich begrenzt (hier Xbox-/XInput-Name); unbekannte Belegung nicht als sicher darstellen. Aktivität kann ein bisher unbenutztes Gerät ablösen.
- Alternative digitale Fahrbelegung bereitstellen. Fehlerursache erst bei eindeutiger Diagnose oder isoliertem Nachweis als bestätigt markieren; Erfolg des gesamten Hotfixes beweist nicht, welche Einzeländerung ursächlich war.

- Erfahrungsnachweis 0.0.8: Xbox-Steuerung nach kombinierter Verbesserung auf einem realen Windows-System als funktionsfähig bestätigt. Funktionsumfang und ungetestete Hardwarevarianten ausdrücklich getrennt dokumentieren; bewährte Eingabeschicht bei KI- und Waffenentwicklung erhalten.

## Renngegner
- KI erzeugt dieselben typisierten Befehle wie der Spieler und benutzt dasselbe Fahrmodell; keine Positionsanimation als Renn-KI ausgeben.
- Nächsten Streckensektor per Segmentprojektion bestimmen, Vorschau in Metern statt willkürlicher Wegpunktzeit. Geschwindigkeit vor Kurven reduzieren; unterschiedliche Profile als eigene Designhypothesen dokumentieren.
- Hindernisse vor dem Fahrzeug erkennen, Ausweichspur mit Haltezeit stabilisieren, bei Blockade Tempo reduzieren. Recovery aus tatsächlichem Bewegungsmangel ableiten; Rückwärtsmanöver statt Teleport.
- KI separat auf Kursverfolgung, gültige Runde, Hindernisentscheidung, Reset und Szenenbewegung testen. Unbehinderte Runde ersetzt kein Mehrfahrzeugrennen; tatsächliche Überholquote und Deadlocks separat prüfen.

## KI-Regression und Verkehrsfreiraum
- Fehlgeschlagene physische Szenentests blockieren neue Mechaniken und Windows-Export. Fehlerlog auswerten, ursprüngliche Akzeptanzschwelle nicht entfernen, reproduzierbare Diagnose ergänzen.
- Ausweichabstand anhand der Summe der Kollisionsradien plus Reserve auslegen. Nicht nur Zielspur, sondern auch belegte Nachbarspuren und tatsächliche Querposition berücksichtigen.
- Test mit stehendem Spieler als Blocker beibehalten, mehrere Gegner und bestätigte Checkpoints prüfen. Eine Wegstrecke allein beweist keinen Rennfortschritt.
- 0.0.9: isolierte KI-Runde bestand, physische Szene nicht. Unzureichende seitliche Freigängigkeit ist eine Codehypothese, nicht isoliert bewiesene Ursache. Änderungen erst nach erneutem CI als bestanden markieren.

## GDScript-Typisierung und Test-Preflight
- Bei PackedScene.instantiate() die bekannte konkrete Szenenskriptklasse per preload und as typisieren, wenn Tests eigene Szenenfelder verwenden. Typinferenz mit := nicht über untypisierte Node-/Variant-Zugriffe erzwingen; Ergebnis- und Elementtypen explizit deklarieren.
- Alle Testskripte separat per Godot --headless --check-only --script prüfen. Erst anschließend die Laufzeitregressionen ausführen. Import allein reicht nicht aus, um alle ungenutzten Testskripte zu prüfen.
- Parserfehler und fehlgeschlagene Laufzeitanforderungen getrennt behandeln. Bei Parserfehler zuerst Testinfrastruktur korrigieren, Gameplay nicht auf Basis nicht ausgeführter Tests ändern.
- Bei wiederholten KI-Blockaden zeitlich begrenzte Zustandsprotokolle (Position, Heading, Geschwindigkeit, Spurziel, Recovery) zur Ursachenanalyse erfassen. Akzeptanzschwellen nicht abschwächen.

## Fahrzeugkontakte und Mehrfahrzeugregression
- Fahrzeug-Fahrzeug-Stoß aus relativer Normalgeschwindigkeit beider Motoren berechnen; bei trennenden Kontakten keine erneute Impulsübertragung. Gleiche Masse und gedämpfte Restitution sind vorläufige Arcade-Parameter; Wandreaktion getrennt lassen.
- Paarimpulse auf beide Geschwindigkeiten anwenden, keine Teleports. Tangentialanteil, Impulserhaltung des isolierten Kontakts, Energiedämpfung, Gegenverkehr, trennende Kontakte und tatsächlichen Szenenkontakt prüfen. Die Fahrphysik begrenzt Geschwindigkeit im nächsten Schritt; die sequenzielle Szenenintegration ist keine vollständige Rigid-Body-Simulation.
- 0.0.11: CI bestätigt 15-s-Szenentest (73.127/203.575/229.508 m), alle drei mit gültigen Toren; erster Rivale mit zwei Recoveries. Keine Gleichsetzung mit vollständigem Rennen. Alten Test behalten und zusätzlich jede KI auf mindestens eine echte Runde innerhalb 60 s prüfen, ohne Spielerfahrbefehle und ohne Fortschrittsmanipulation.

## Eigenständige Kampfsysteme
- Kampfmechanik separat spezifizieren, dann vertikalen Schnitt implementieren. Eingabe nur additiv erweitern, bewährte Gerätebelegung nicht austauschen. Keine echten Waffenparameter oder fremde Spielwerte übernehmen; Prototypwerte sind eigene Spielregeln.
- Bewegte Energieeffekte per begrenztem Sweep prüfen, Eigentümer ausschließen, ersten Kontakt abschließend verarbeiten. Effektzustand und Grafik synchron entfernen; Countdown, Finish und Reset ausdrücklich berücksichtigen.
- Schaden begrenzen und Schildtreffer, Abklingzeit, Barriere, Fehlschuss, Selbsttrefferausschluss, Reset und tatsächliche Szene prüfen. Separate Zerstörungs-/Respawn-Regeln erst nach bestandener Regression ergänzen.
- 0.0.12: 60-s-Regression bestanden, drei gültige Runden pro Gegner und keine Recoveries in dieser Fixture. Keine allgemeine Garantie für alle Strecken oder Verkehrssituationen.

## Fahrzeug-Lifecycle
- Ausfall, Wiederanlauf und Trefferschutz explizit pro Teilnehmer verwalten. Zeit ausschließlich während aktiver Rennphase fortschreiben; Überlauf zwischen Zuständen berücksichtigen.
- Im ersten Prototyp an gleicher Position wieder aktivieren, keine Teleport-/Checkpoint-Gutschrift. Offline-Fahrzeug bleibt physisches Hindernis, bekommt keine Fahrbefehle und keine Impulse. Wiederholte Treffer verlängern den Ausfall nicht. Motor, KI-Recovery, Marker und Reset synchron halten.
- Zustandswechsel, Mehrfachtreffer, Zeitgrenze, Schutz, Stillstand, fehlenden Torfortschritt und Reset sowohl isoliert als auch in der realen Szene prüfen. Optische Lesbarkeit und Balance separat praktisch testen. Kein automatischer Beweis vollständiger Rennen mit Kampf.

## Nutzerverbindlicher Fahrzeug-/Weltenkanon
- Vor jeder einschlägigen Entwicklungsiteration docs/VEHICLES_AND_WORLDS.md laden und gegen die geplante Änderung prüfen. Die zwölf definierten Fahrzeugidentitäten, zwölf Heimatwelten, Antriebe, Optik, offensive sowie defensive/Heckausrüstung sind verbindlicher Zielumfang.
- Fahrzeug- und Umweltprofile datengesteuert und getrennt entwickeln; jede Kombination mit Vor-/Nachteilen betrachten. Balancing und Sondertraversierung als Vorschläge markieren und testen, nicht als Nutzerfestlegung ausgeben.
- Gemeinsame Arc-Pulse- und Fahrphysiktests erhalten, aber nicht mit finaler Ausstattung gleichsetzen. Neue Kampf-KI muss auf fahrzeugspezifische Fähigkeiten ausgerichtet sein. Physik muss künftig Rad-, Ketten-, Kufen-, amphibische und Antigrav-Antriebe unterstützen.
- Nutzertext ist maßgeblich bei Bildabweichungen; Originalkonzept nicht durch generierte Alternativen ersetzen. Arbeitsnamen und Asset-Rechte vor externer Vermarktung prüfen. Kein Upload ungeklärter Bildreferenzen ins öffentliche Repo.

## Datengesteuerte Inhalte
- Nutzerkanon mechanisch in stabile Fahrzeug-/Welt-IDs übertragen; vollständige Originalbeschreibungen im Datenprofil erhalten. Fähigkeiten getrennt nach Antrieb, Offensive, Defensive und Heckausrüstung modellieren. Kein Ersatz durch einheitliche Ausrüstung.
- Qualitative Eignung von gemessenen Physikparametern trennen. Nicht bewertete Kombinationen als unassessed kennzeichnen; keine automatische Neutralität, Fahrbarkeit oder finale Balance ableiten.
- Katalog auf Eindeutigkeit, Referenzen, vollständige Ausstattung, Heimatwelt-Eignung, nicht widersprüchliche Tags und sämtliche 144 Paarungen prüfen. Kopien gegen Mutation schützen. Neutrale Gameplay-Regression unverändert erhalten.

## Auswahl und Szenenlebenszyklus
- Auswahlmenüs unmittelbar aus dem verbindlichen Katalog erzeugen, IDs statt Listenpositionen als Übergabe verwenden. Unbekannte IDs ablehnen, Auswahl beim Rückweg erhalten. Keine unbewertete Eignung als neutral darstellen.
- Auswahl und aktive Spielmechanik ausdrücklich unterscheiden. Neutrale Testszene bleibt separat startbar; Metadaten dürfen keine impliziten Physikänderungen verursachen.
- Szenenübergang verzögert aus Eingabesignal durchführen, Mehrfachstart sperren, alte Szene freigeben. UI-Signale, Übergabe, Rückkehr, erneuten Start und Reset automatisiert testen; reale Controller-Menünavigation und Layout separat praktisch abnehmen.

## Inkrementelle Fahrprofile
- Chassis-Basiswerte und Oberflächenmodifier getrennt halten. Qualitative Eignung nicht automatisch in Physik übersetzen; nur explizit implementierte Paare aktivieren. Unbekannte Kombinationen als neutralen Testmodus markieren, nicht als reale Planeteneignung.
- Motorparameter pro Teilnehmer instanzbasiert halten; KI auf den tatsächlichen Geschwindigkeitsdeckel abstimmen. Paarstoß mit Massen gewichten, neutralen Gleichmassenzweig beibehalten. Reset erhält das Profil, setzt Bewegung zurück.
- Erst sechs Radfahrzeug-Sand/Schotter-Paare testen, danach Spezialantriebe. Menü, HUD, Daten, Szene und Messwerte müssen übereinstimmen. Teststrecken- und Hardwaregrenzen offen nennen.

## Verbindliche unabhängige Fahrerprofile
- Zwölf Fahrer D01–D12 mit Lebensläufen, Stärken/Schwächen, visuellen Referenzen und exakt sechs Nutzerprozentwerten je Fahrer gemäß docs/DRIVERS.md und data/drivers.json. Signaturfahrzeuge nicht als Auswahlzwang interpretieren. Fahrer, Fahrzeug und Welt separat auswählen; theoretisch 1.728 Tripel.
- Dauerhafte Fahrerboni auch bei fremdem Fahrzeug und auf fremder Welt erhalten. Qualitative Hinweise nicht eigenmächtig in weitere Zahlen umwandeln; negative und Nullwerte nicht entfernen. Berechnung aus Basiswerten ohne kumulatives Stapeln; Spieler/KI gleich behandeln. Kompositionsformel und Zuordnung der Kampfwerte vorläufig, getrennt von kanonischen Prozenten dokumentieren. Keine fehlenden Antriebe durch Prozentbonus freischalten.
- Bildreferenzen nicht ungeprüft öffentlich hochladen. Textkanon hat Vorrang, Abweichungen bei D09 vor Porträtproduktion klären. Neutralen Testmodus erhalten. Daten-, Auswahl-, Kompositions- und Szenenregression schrittweise ergänzen.

## Fahrerwahl und Laufzeitdaten
- Eine kanonische JSON-Quelle für Fahrerwerte; nicht unabhängig in UI und Motor kopieren. Daten beim Laden prüfen und tiefe Kopien ausgeben. Nicht importierte Datendateien ausdrücklich in Exportfilter aufnehmen.
- Stabile Fahrer-ID unabhängig von Fahrzeug-/Welt-ID durch Menü, Szenenwechsel, Reset und Rückweg transportieren. Ungültige IDs atomar ablehnen. Neutralen direkten Szenenstart ohne Fahrer erhalten. 72 exakte Prozentwerte und 1.728 eindeutige Tripel testen; reine Auswahl nicht mit aktiver Komposition verwechseln.

## Aktive Fahrerkomposition
- Fahrbasis (explizites Chassis/Oberfläche oder eindeutig markierte neutrale Testbasis) unverändert lassen, Tempo/Beschleunigung/Grip je einmal mit Fahrerfaktor multiplizieren. Kein Massen-, Brems- oder zusätzlicher Lenkbonus. Kein Bonus beim direkten neutralen Start ohne Fahrer.
- Offensivwert als Feuerrate: Basisintervall durch Faktor teilen; Waffenstärke und Schildkapazität auf ganze Spielpunkte runden. Pro Teilnehmer eigene Abklingzeit, Schildkapazität und Schaden; Projektil speichert Schaden beim Abfeuern. Besitzer-/Wandprüfung bleibt. Reset und Wiederanlauf stellen individuellen Schild wieder her, keine Stapelung. KI gleiche API, autonome Feuerentscheidung separat.
- 1728 Tripel mathematisch prüfen, 72 spezifische und 1656 neutrale Testbasis ausdrücklich unterscheiden; Szenentreffer für Spieler und explizite KI-Schussfixture, Reset und Malus testen. Keine neuen Fahrzeugmodelle/Antriebe als umgesetzt ausgeben.

## Autonome Arcade-Kampf-KI
- Schussentscheidung von Fahrbefehlen trennen; dieselbe Projektilrichtung, Kollisionsabfrage, Reichweite, individuellen Cooldown und Schaden wie beim Spieler verwenden. Keine automatische Zielkorrektur. Ersten Kontakt prüfen, kein Durchschießen von Wänden oder geschützten/ausgefallenen Gegnern. Spieler und Rivalen gleichwertige Ziele.
- Countdown, Finish, Offline-Zustand und Recovery respektieren. Testschuss-Counter pro Fahrer; Reset räumt alles auf. Direkte neutrale Fahrfixture ohne KI-Kampf behalten, bisherige isolierte Schusstests explizit isolieren. Autonome Entscheidung mit echten Szenenkörpern separat prüfen. Vollständige Rennen unter Beschuss, Balance und fahrzeugspezifische Loadouts bleiben gesonderte Abnahme.

## Erweiterte Oberflächenprofile
- Explizite kartesische Profile schrittweise erweitern, alte Werte als Regression erhalten. Basis und Modifier nicht vermischen; nicht vorhandene Paare sicher als neutral zurückgeben. Gleiche Komposition für Fahrer und KI. KI-Chassis je Testwelt explizit wählen und im HUD nennen.
- 0.0.21: sechs Chassis × fünf Oberflächen, 30 Paare / 360 Fahrertripel; übrige 1368 Tripel neutrale Basis. Eistraktion, Sumpf und Asche zunächst nur als planare Motorparameter, keine Behauptung über implementierte Kufen-/Ketten-/Lava-/Temperaturmechanik. Alle 30 Tempodeckel, qualitative Heimatspezialisierung, Seitengleitverhalten, reale Szene und Reset prüfen. Vollständiges Rennbalancing separat.

## Typisierte Arrays bei Szeneninitialisierung
- Leere Fallbacks nicht per untypisiertem [] aus einem ternären Ausdruck an Array[String] zuweisen. Typisierte Liste mit clear() leeren und mit assign() aus validierten IDs füllen. Beide Initialisierungspfade (direkte neutrale Szene und nicht unterstützte Menüauswahl) explizit testen, einschließlich nachfolgender Kampfkonfiguration. Ein PASS-Text allein genügt nicht, wenn das Log SCRIPT ERROR enthält.

## Erweiterung Corrosia, Baryon, Mycelia
- 0.0.23: neun Chassis × acht Oberflächen vollständig kartesisch, 72 Paare und 864 Fahrertripel; 864 neutrale Basis. Alte 30 Paare unverändert. Explizite Testprofile für V07/V08/V09 und P07/P08/P09. Drei neue KI-Chassis auf diesen Welten. Vorhandene typisierte Initialisierung erhalten.
- Kanonische 3× Gravitation auf Baryon nicht mit tatsächlicher Höhenphysik verwechseln; nur vorläufige planare Antriebs-/Grip-Nachteile. Korrosionsschäden und Bewuchsinteraktion nicht als implementiert ausgeben. Alle Paare auf erreichbare Tempodeckel, Heimatspezialisierung, Fahrerkomposition, KI-Massen und Reset prüfen. Keine Originaldaten oder neue Assets.

## Vollständige planare Profilmatrix
- 0.0.24: 12 Chassis × 12 Weltprofile = 144 Paare, 1728 Fahrertripel. Keine gültige Auswahl verwendet noch neutrale Ersatzwerte; direkten Neutralstart und unbekannte IDs weiterhin testen. Alle 72 bisherigen Paare unverändert. Neue Welten erhalten explizite KI-Chassis. Alte Tests für fehlende Profile nur dort aktualisieren, wo die Lücke nachweislich geschlossen wurde; direkte Neutralfixture, Validierung und bisherige Fahr-/Kampfregression erhalten.
- Pelagia/Aeolus/Selene-V zunächst ausdrücklich planare Profile; keine Wasser-, Flug-, Windkraft-, Höhen- oder Schwerkraftsimulation behaupten. Nasser Stadtasphalt nur Motorparameter. Vollständige Zahlenmatrix bedeutet keine vollständig spielbaren Planeten oder finale Balance. Alle 144 Tempodeckel, alle 1728 Formeln, neue Szenen, KI-Zuordnung und Reset prüfen. Originale Fahrer- und Fahrzeugidentitäten nicht verändern.

## Dynamische Umweltgefahren
- Umweltparameter getrennt von Motor- und Waffenwerten; klar sichtbare lokale Zonen, identische Regeln für Spieler/KI. Fahrzeugresistenzen aus Kanon als vorläufige Spielwerte, Fahrerboni nicht doppelt anwenden. Gemeinsamer Schadens-/Shutdown-Pfad, separate Umweltzähler, Schutz und Reset respektieren.
- Exposition nur während laufendem Rennen, Bruchteile bei zusammenhängendem Aufenthalt sammeln, beim Verlassen/Schutz/Offline löschen. Keine Stapelung überlappender Zonen. Endpunktabfrage bei regulärem Physiktick als Prototypgrenze dokumentieren. Tests für Zeit, Resistenz, Außenzone, Schutz, Shutdown, HUD, Reset und Szenenintegration. Kein Anspruch auf echte Flüssigkeit, Hitzephysik oder KI-Ausweichmanöver.

## Dynamischer Seitenwind und Medienreferenzen
- Lokalen Wind als begrenzte planare Querbeschleunigung nach Motorintegration, vor bestehendem Kollisionssweep anwenden. Keine Vorwärtsbeschleunigung, kein Teleport, keine Stapelung überlappender Zonen, gleiche Funktion für Spieler/KI. Deterministische Rennzeit, keine Wirkung im Countdown, nach Finish oder bei Shutdown. Fahrzeugstabilität getrennt von kanonischen Fahrerwerten. Test von Zone, Böenphase, Richtung, Resistenz, Tempoobergrenze, Szene und Reset.
- Vom Nutzer geliefertes Titelbild unverändert als Referenz dokumentieren, keine öffentliche Datei ohne geklärte Weitergaberechte. Musik des Nutzers erst bei Lieferung und dokumentierten Rechten integrieren. Siehe docs/TITLE_AND_AUDIO.md. Keine Bild-/Audiointegration als abgeschlossen ausgeben, wenn nur Register aktualisiert wurde.

## Begrenzte Höhenphysik
- Neue Vertikaldynamik zunächst getrennt vom planaren Motor, auf P08/P11 begrenzen. Baryon 3g kanonisch, Selene-V Faktor vorläufig. Sprung bei Zoneneintritt und Mindesttempo, erst nach Austritt neu auslösen. Analytischer Höhenschritt, Boden und Maximalhöhe begrenzen. Chassis-Stabilisierung getrennt von Fahrerboni.
- Höhenbereich unter der Überlappungsgrenze von Hull/Leitplanke halten. Horizontale Kollisionssweeps und geordnete Tore erhalten, KI-Stuck-Messung nur planar. Keine freie Luftbewegung, Rampenmesh, echte Federung oder vertikale Kollisionssweeps behaupten. Countdown/Finish/Offline frieren Zustand, Reset erdet alle. Tests für Flugzeit, Höhe, Spezialisten, Sperren, Barrieren, Szenenintegration und Reset.

## Flachwasser und Antriebswechsel
- Lokale Wasserzonen auf P05; alle Chassis können flache Abschnitte passieren. Hydro-Dart erhält expliziten Wasserstrahlmodus, nicht alle Fahrzeuge fiktiv schwimmfähig machen. Vorläufige situative Faktoren auf bereits komponierte Basiswerte anwenden; nach Motorschritt sofort wiederherstellen, kein Stapeln oder Reset-Leak. Tempoübergänge mit begrenzter Verzögerung statt sofortigem Snap; bestehende Sweep-Kollisionen und Tore erhalten.
- Eintritt, Austritt, erneuten Eintritt, KI, Countdown/Finish/Offline, Reset, unveränderte Basis und nicht betroffene Welten testen. Keine echte Flüssigkeit, Auftrieb, einziehbare Radmodelle, Tiefwassertraversierung oder fertige Antigravitation behaupten. KI nutzt denselben Motorpfad, noch keine spezielle Wasserroutenplanung.

## Chassisgebundene Antigravitation
- V06-Schweberegler an Fahrzeug-ID binden, nicht Fahrer oder Heimatwelt. Begrenztes Y-Ziel und Änderungsrate, vertikaler Sweep, tatsächliche Körperposition als Zustand. Exklusiver Vertikalmodus statt zusätzlicher Sprungimpulse; horizontale Motorwerte, Sweeps und Tore unverändert. Kein Überqueren von Abgründen oder Leitplanken, keine freie Flugphysik oder Geländeabtastung behaupten.
- Countdown, Finish und Offline frieren Bewegung; Reset erdet, Wiederanlauf setzt Regler fort. Spieler/KI gleiche Regeln. Alle zwölf Weltprofile mathematisch und ausgewählte Szenen mit fremden Fahrern, Wasser, Baryon, Selene-V, Barriere, Neutralstart und Reset prüfen. Vorläufige Höhenwerte dokumentieren; tatsächliche Schwebestrecken und 3D-Modell separat.

## Lokale Eis- und Tiefsandprofile
- Wiederverwendbare WorldTerrain-Zonen getrennt von unveränderten Basisprofilen. Eis erhält vor allem reduzierte Bremswirkung und Seitendämpfung (auch Drift-Grip), kein künstlicher Sandwiderstand. Tiefsand erhält reduziertes Tempoziel und begrenzte Drag-Verzögerung; kein Geschwindigkeitssnap. Temporäre Faktoren auf komponierte Werte einmal anwenden und sofort zurücksetzen. Spezialisten anhand Chassis-ID, nicht Fahrer-ID.
- Lokale Effekte pro Welt exklusiv, bestehender Wasserpfad bleibt unverändert. Default-Motorparameter erhalten exakt bisheriges Verhalten. Modelltests für Tempo, Bremse, Seitenschlupf, Handbremse, Ein-/Austritt, Reset und Szenentests für beide Welten/KI. Keine tatsächliche Dünengeometrie, Reifenverformung, Schneestürme oder endgültige Balance behaupten.

## Schlamm und gemeinsam veränderbare Rankenfelder
- P03/P09 ergänzen bestehende WorldTerrain-Profile ohne Änderung alter Faktoren. Chassisresistenz und situative Faktoren getrennt von Fahrerboni. Auf Mycelia nur V09 bei Mindesttempo zum Räumen befähigen; keine Fahrerbindung. Pro Zone gemeinsamer Zustand, fünf Sekunden Rennzeit, kein Stapeln oder erneuter Schnitt im geräumten Zustand. Alle Teilnehmer profitieren; Regrowth vor Motorschritt, Reihenfolge Spieler dann Rivalen dokumentieren. Marker synchronisieren, Reset stellt Ranken wieder her. Keine massiven Hindernisse, Sporenblindheit, Einsinken oder tatsächliche Pflanzengeometrie behaupten.
- Modell- und Szenentests für Spezialist, Standard, Einzelfeld, Stillstand, geteilte Öffnung, Nachwachsen, erneutes Räumen, Reset und Baseline. Bestehende 21 Testgruppen erhalten, neue Regression nicht als bestanden ausgeben, bevor CI bestätigt.

## Geröll, Bodenwellen und nasser Asphalt
- P10/P12 in WorldTerrain ergänzen, alte Faktoren unverändert. Aquaplaning als stetige tempobasierte Interpolation von neutral bei <=8m/s zu vollem lokalen Malus ab 18m/s; kein zusätzlicher harter Tempodeckel. HUD zeigt Faktoren bei aktuellem Tempo. Spezialisten anhand Chassis-ID, unveränderte Fahrerbasis.
- P10 begrenzte Sprünge über bestehendes WorldGravity-Modell mit vorläufig 1g, einmalige Landedämpfung nur bei Zählerwechsel, V10 geringerer Verlust. V06 bleibt exklusiv im Schwebemodus. Andere Schwerkraftwelten unverändert. Modell-/Szenenregression für Schwellen, Schotter, einmalige Landung, KI, Countdown, Offline, Finish und Reset. Vollständige lokale Umweltmatrix nicht mit fertigen Rennstrecken, physikalischer Reifen-/Flüssigkeitssimulation oder Balanceabnahme verwechseln.

## Individuelle Offensivprofile
- Chassis-ID wählt eigenes Profil unabhängig von Fahrer/Welt; unveränderliche Basisdaten. Offensivbonus teilt Basisintervall, Waffenstärke multipliziert Basisschaden genau einmal, Defensive bleibt Schildkapazität. Projektil trägt eigene Geschwindigkeit, Reichweite, Schaden und sichtbare Darstellung; gemeinsame Sweep-Kollision, Besitzerprüfung, Schutz, Shutdown und Reset. KI verwendet dieselben Profile und begrenzt die Sichtlinie auf ihre eigene Spielreichweite. Neutrales Arc-Pulse-Verhalten und noch nicht umgesetzte Fahrzeuge explizit als Platzhalter erhalten.
- 0.0.33: V02/V05 als schnelle einzelne Energieimpulse (keine echten Strahlen, Doppelläufe oder finalen Montagepunkte). Tests für 144 Fahrer-/Chassis-Paare, zwei echte Szenentreffer, KI, Wand, Cooldown, Reset und Baseline. Eigene vorläufige Spielwerte, keine realen Waffendaten. Weitere Waffenfamilien und Defensive/Heck separat entwickeln.

## Plasma-Profile
- V03/V06/V11 als schwere, schnelle bzw. reichweitenbetonte fiktive Energieimpulse, jeweils eigener visueller Kugelradius. Nur Darstellung, kein vergrößerter Trefferbereich. Gemeinsamer Sweep und unveränderte Fahrerkomposition; vorhandene Laser und neutrale Arc Pulse unverändert. Keine neuen Status- oder Flächeneffekte, keine echten Montagepunkte oder Rotation behaupten.
- Alle 144 Chassis-/Fahrer-Paare prüfen, neue Plasma-Szenen mit gleicher KI-Chassis-ID und unabhängigem Fahrer, Cooldown, Schutz, Wand, Eigentümer, Ablauf, Finish und Reset. Vorläufige eigene Spielwerte; separate praktische Balanceabnahme.

## UI-Hardware-Hotfix und Abnahme
- Nutzer meldet 0.0.33: Rennen nicht startbar und Xbox-Controller fokussiert nur Auswahlfelder. Hardwarebericht hat Vorrang vor grüner CI. Ursache nicht ohne Reproduktion als bewiesen ausgeben. Menü-Root an Viewport ankern, Startaktion vor scrollbaren Details halten, lange technische Hinweise kürzen. Controller-Rohereignisse explizit verarbeiten, nicht allein auf GUI-Popups verlassen; D-Pad/Stick links/rechts Feld, hoch/runter Wert, A weiter/bestätigen, Start direkt, F5 direkt. Ein Schritt pro Stick-Auslenkung mit Hysterese; kein doppeltes GUI-Ereignis. Maus-Dropdowns und native Tastaturbedienung erhalten. Fehler beim Übergang sichtbar machen, erneuten Versuch ermöglichen.
- Neue Regression muss echte synthetische Eingabeereignisse über den Viewport schicken, Layoutgrenzen prüfen, die drei Auswahlwerte im gestarteten Rennen prüfen, Rückkehr und erneuten Start testen; direkte Signal-/Methodentests allein reichen nicht. Windows-Controller und Darstellung erst nach Nutzer-Hardwaretest als bestätigt bezeichnen. Keine weiteren Features vor Behebung einer gemeldeten Startblockade.

## Bedienungsdiagnose und Fallback
- Native Auswahl um sichtbare direkte Vor-/Zurück-Schaltflächen ergänzen; dieselbe ID-/Signal-Logik wie Controller verwenden, kein zweiter Auswahlzustand. Hilfsschaltflächen nicht in Tab-Reihenfolge aufnehmen, letzten gültigen Feldfokus bei Fokusverlust erhalten. F2-Diagnose lokal, zeigt erkannte Geräte und letzte Eingabe sowie Auswahl-IDs; keine Übertragung personenbezogener Daten. Startanforderung lokal protokollieren. Tests für tatsächliche Pfeilklicks, Diagnose, Fokusverlust und Fehler-/Retry-Pfad. Keine neue Gameplay-Funktion vor Hardwareabnahme.

## Erweiterbarer Soundtrack
- Nutzertracks unverändert als lokale Dateien mit GameBlamer-Credits, Herkunft und Prüfsumme dokumentieren. Keine öffentliche Medienweitergabe bis Rechteklärung. Music-Ordner ignorieren, Runtime-Dateien neben EXE statt feste Trackanzahl oder Importzwang. Fehlender Ordner sicher still, nur aktueller Track geladen, Playlist am Ende wiederholen. Shell besitzt einen Player, kein Neustart bei Menü-/Rennwechsel. F6 nächster Titel, F7 unabhängige Musikstummschaltung, provisorische Lautstärke. Tests mit selbst erzeugter Stille, keine Nutzertracks in CI. Physische Menü- und Audioabnahme offen, keine Waffenfortsetzung.

## Karriere als Hauptspiel (verbindlich)
- docs/CAREER_DESIGN.md ist bindende Grundlage für Karriere und Modustrennung. Keine Vollauswahl bei Karrierebeginn; Rennpunkte öffnen nach und nach Welten und Ausrüstungsangebote. Neue Fahrzeuge und offensive/defensive, Motor-/Reifenupgrades berücksichtigen. Freie Auswahl ausschließlich im Entwicklungsmodus und späteren Netzwerk-Match.
- Qualifikation und Kaufbudget trennen (Designvorschlag), Besitz von Freischaltung unterscheiden, stabile IDs und konfigurierbare Progression. Keine implizite Planetenreihenfolge aus IDs. Ergebnis einmal verbuchen, nie für Reset/Abbruch/Test-/Netzwerkrennen; Karrierevalidierung nicht allein UI. Versionierte Saves, Fehlerfälle, kompatible Upgrades, unveränderte Fahrerwerte und Chassisidentitäten. Vorläufige Werte kennzeichnen, keine fremden Originalspielwerte übernehmen.
- Umsetzung erst nach Basisregression und Klärung gemeldeter Startprobleme; Datenmodell vor UI, RaceResult und Save vor Wirtschaft/Shop. Kein Netzwerk als implementiert ausgeben. Design-Commit ohne Laufzeitänderung.

- Audio-Testdaten vor Commit auf exakte Bytezahl und Dekodierbarkeit prüfen; kein kopierter unvollständiger Base64-String. Testdatenfehler von Laufzeitfehlern unterscheiden und Regression erneut laufen lassen.

## Verbindliche Rennbelohnungen und Respawn
- Credits ausschließlich gegnerische Zerstörung/Wert-Pickups, Karrierepunkte nur Plätze 1–3 absteigend. Fünf Siege als Qualifikationsrichtwert; Verbindlich 10/9/8/0 nach Nutzerentscheidung, vorläufig 50 pro Welt. Kein Platzierungs-Preisgeld, keine Kampf-Karrierepunkte. Zufällige Wert-/Reparatur-/Waffenlade-Pickups je Rennen, gültige Spawnslots, Seed und Einmalverbrauch. Gegner exakt nach 1s Rennzeit am Zerstörungsort zurück, ohne Gate-Fortschritt. Spieler-Respawn, Schutz, Mengen und Ladungsbalance noch Vorschläge/offen. Historischer 2,5s-Prototyp noch nicht geändert. RaceLedger mit eindeutigen Events, Verursacher, getrennte Ergebnisverbuchung und Modustrennung. Siehe docs/RACE_REWARDS_AND_PICKUPS.md. Design-Commit, keine Laufzeitänderung.

## Karrieregrundlage 0.0.38
- CareerPoints: verbindlich 10/9/8/0, vorläufige Schwelle 50. RaceLedger genau eine Attempt-ID, bestätigte gegnerische Zerstörung je Ziel/Leben oder Wert-Pickup-ID einmalig; Credits je Racer, keine Rang-Credits. CareerProgress akzeptiert nur abgeschlossene Karriere-Ledger und verbucht Race-ID einmalig; je Welt separates Punktekonto, Credits getrennt, kein negatives Budget. Abbruchregel vorläufig keine Auszahlung. Isoliert, keine tatsächliche Renn-/UI-/Save-Anbindung, keine behauptete fertige Karriere. Neue Regression.

- GDScript: bei Zugriff auf untypisierte Array-/Dictionary-Literale keine :=-Typinferenz verwenden. Zieltyp explizit deklarieren bzw. konvertieren. Parserfehler vor Feature-Erweiterung korrigieren.

## Abschussattribution und Respawn 0.0.39
- Nur aktiver->zerstörter Zustand emit vehicle_destroyed; Projektil speichert Besitzer-RID und Index, bei Kontakt überprüfen. Ledger dedupliziert Ziel/Leben und Events, keine Umwelt-/Selbst-/unbestätigte Zerstörungscredits. Vorläufig 20 pro Zerstörung im Entwicklungsledger, kein Karrierezugriff. Reset tauscht Ledger aus und versiegelt vorherigen Versuch. Ende friert ab, Punkte nur Vorschau 10/9/8/0.
- Gewählte Rennen: Gegner 1s Offline-Zeit, gespeicherte genaue Position, Mesh verborgen, orange Wrackmarkierung und fester Collider reservieren Spawn; keine Bewegung/Torfortschritt, vorhandener 1s-Schutz. Spieler 2,5s bis Nutzerentscheidung, neutraler Direktfixture unverändert. Rundungsgrenze 1e-8 bei Recovery, Test 60*1/60. Kein finaler Zerstörungseffekt oder freies Ghosting. Tests für tatsächliche Sweeps Spieler/KI, Umwelt, Offline, Schutz, neue Leben, genaue Position/Timing, Countdown/Finish/Reset und Modustrennung. Hardwareabnahme weiter offen.

## Strecken-Pickups 0.0.40
- 0.0.40: vier Wert-Pickups (je 15 Testcredits) und vier Reparatur-Pickups (bis 35 Schildpunkte, individuelle Obergrenze) pro ausgewähltem Entwicklungsrennen. Zufällige eindeutige Slots 5–65 in Fünferschritten auf dem 80-Punkt-Oval, zufällige Spur -2/0/+2, neuer RNG-Wert je Reset, reproduzierbar per Seed. Planarer Bewegungssweep mit 1,6 Spielmeter Radius, Spieler zuerst dann KI in Indexreihenfolge, einmaliger Verbrauch; volle Schilde lassen Reparatur liegen. Keine Aufnahme bei Countdown, Finish, deaktiviertem oder bereits fertig gefahrenem Teilnehmer. Marker ohne Kollisionskörper, Credits nur Testledger. Keine Aufladungen, Munitionsbegrenzung, Item-Nachspawn, gezielte KI-Pickup-Suche, endgültige Strecken-/Assetmodelle oder Karriere-Save. Zahlen vorläufig.
- Tests: deterministischer Seed, andere Seeds, gültige Slots, echter Spieler-/KI-Bewegungspfad, Doppelkonsum, individuelle Schildgrenze, volle Schilde, Offline/Countdown/Finish, Reset und Modustrennung. Neutraler Fixture ohne Pickups. Keine fremden Assets.

## Waffenladungen 0.0.41
- 0.0.41: begrenzte offensive Waffenladungen in ausgewählten Entwicklungsrennen, je erfolgreichem Impuls eine Ladung. Vorläufige Kapazitäten V02 24, V03 8, V05 16, V06 32, V11 14, übrige sieben Arc-Pulse-Platzhalter 12. Fahrerwerte unverändert; Kapazität kein Fahrerbonus. Vier zusätzliche blaue Auflade-Pickups pro Rennen (12 Gesamt), halbe individuelle Kapazität aufgerundet bis Maximum, volle Vorräte lassen Item liegen. Spieler und KI gleicher Verbrauch, kein Aufladen beim Respawn, voller Vorrat beim Rennreset. Keine Ladung bei Fehlversuch, KI ohne Ladung schießt nicht. Neutraler Direktfixture unbegrenzt. HUD zeigt Vorrat/EMPTY und tatsächlich aufgeladene Menge. Keine Heckmunition, gezielte KI-Pickup-Suche, finalen Modelle oder Karriere-Save. Zahlen und Respawn-Ladungsregel vorläufig.
- Tests: alle 12 Fahrer unabhängig, 5 spezifische Kapazitäten und Platzhalter, tatsächliches Feuern, Fehlversuch, leer, Wiederaufladung, Deckel, Offline/Countdown/Finish/Reset, KI-Bewegung und neutraler Fixture. Keine stillen Änderungen von Fahr- oder Schadenswerten.

## KI-Pickup-Strategie
- 0.0.42: KI-Pickup-Prioritäten im Vorwärtskorridor 1–18 Spielmeter entlang der Strecke. Reparatur bei Schild <=70%, Ladung <=50%, Werte nur bei kleinem seitlichem Umweg; Score mit Distanz-/Spurkosten. Spur innerhalb +/-2, keine Kehrtwende, offroad/Recovery/Offline/Finish ausgeschlossen, Verkehr und Überhol-Haltezeit haben Vorrang. Bestehende Fahrphysik und regulärer Sammelpfad unverändert; keine Teleportation, keine garantierte Aufnahme bei Konkurrenz. HUD KI-Sammelzähler. Schwellen vorläufig; keine finale KI-Balance, Karriere-Save oder neue Waffen.
- Modelltests für Prioritäten, hintere/ferne Items, falsche Richtung, Recovery/Verkehr; physischer Szenentest für gezielte Reparaturaufnahme. Neutraler Fixture unverändert.

## Karriere-Ergebnisanbindung
- Bestätigte Zielreihenfolge aus RaceDirector statt Live-Rang zur Verbuchung verwenden. Ledger genau einmal schließen; offene Versuche bei Reset verwerfen, verbuchte Ergebnisse erhalten. Interner Karriere-Kontext ist kein freigegebenes Startmenü: Besitz, Weltfreischaltung und eindeutige Session-ID-Vergabe vor öffentlicher Anbindung prüfen. Injizierter Finish-Zustand ersetzt kein gefahrenes Rennen.

- Modusabhängige HUD-Beschriftung erhalten und bestehende UI-Regression bei Änderungen prüfen: Testcredits müssen explizit als Test ausgewiesen bleiben.

- Karriere-Session-IDs zentral im Fortschrittsobjekt vergeben, nicht durch UI/Aufrufer. Bei Save/Load auch den monotonen Session-Zähler validieren und erhalten; getrennte Renninstanzen mit demselben Fortschritt testen.

- Karriere-Snapshots vor jeder Übernahme vollständig validieren, Schema-Version, ID-Referenzen, nichtnegative ganzzahlige Bestände und Session-Zähler prüfen. Ungültige Snapshots dürfen den laufenden Zustand nicht verändern. Dateipersistenz separat testen.

- Lokale Saves ohne Objektdekodierung lesen, Größe begrenzen, temporäre Datei vor Ersetzung validieren, vorherige gültige Hauptdatei sichern und defekte Hauptdatei nicht automatisch überschreiben. Backup-Wiederherstellung explizit anbieten. Zielplattform-Dateiersetzung separat abnehmen.

- Autosave erst nach einmaliger Ergebnisverbuchung; Schreibfehler sichtbar halten, Retry schreibt denselben Zustand ohne erneute Belohnung. Solange ungespeicherte Resultate vorliegen, keine stillen Zustandswechsel erlauben. Tests für Fehler und Retry vor UI-Freigabe.

- Freiwillige Ausstiegspfade (Eingabe, Szenenwechsel, reguläres Fensterschließen) zentral gegen ungespeicherte Resultate absichern. Erzwungenes Prozessende separat als Restrisiko benennen. Versionsmetadaten synchron halten.

- Backup-Recovery nur explizit auslösen, validierte Sicherung unverändert lassen, defekte Hauptdatei archivieren, gültige Hauptdatei nicht durch ältere Sicherung überschreiben. Wiederaufnahme normaler Saves testen.

- Karriere-Einstieg als separate Zustandslogik behandeln: fehlend, gültig, wiederherstellbar, blockiert. Neue Karriere nur bei eindeutig freiem Slot; verwaiste temporäre Dateien nicht still ignorieren. UI darf keine Startprüfung umgehen.

- Karriere-Startregeln zentral vor Renninstanziierung prüfen. Vorläufige Starter-/Weltfolge ausdrücklich als Vertical-Slice-Entscheidung kennzeichnen; Weltfreischaltung nicht mit Fahrzeugbesitz vermischen.

- Karriere-UI und freie Entwicklung getrennt halten; sichtbare Optionen aus zentralen Startregeln ableiten und beim Rennstart erneut prüfen. Vorläufige Karriere ausdrücklich kennzeichnen, Hardwarebedienung separat abnehmen.

- Controller-Menüs müssen deaktivierte/unsichtbare Elemente beim Fokuswechsel überspringen, Stick-Hysterese verwenden und wiederholte Szenenwechsel blockieren. Synthetische Fokusregression ersetzt keine Hardwareabnahme.

- Fahrzeugbesitz getrennt von Händlerangebot und Weltfreischaltung speichern. Käufe nur einmal und bei ausreichendem Guthaben verbuchen. Schema-Migration muss bisherigen legitimen Besitz erhalten; fehlende historische Besitzdaten auf den tatsächlich bisherigen Starter begrenzen. Händlerpreis und Verfügbarkeit vor öffentlichem Kauf prüfen.

- Händlerpreise und Verfügbarkeit aus zentraler Regel ableiten, niemals vom UI übergeben lassen. Persistente Käufe auf Zustandskopie ausführen und erst nach erfolgreichem Save veröffentlichen. Schreibfehler und Doppelkäufe testen.

- Garage zeigt nur eigenen Fahrzeugbestand; Händlerangebot separat mit Preis und Kaufberechtigung. Gewählte Fahrzeug-ID bis zum zentral validierten Rennstart weitergeben. Fokus überspringt nicht verfügbare Angebote.

- Upgrades pro Fahrzeug und Kategorie speichern, nur vorhandene Fahrzeuge und unterstützte Stufen zulassen; Migration ohne erfundene Ausrüstung. Kauf, Händlerfreigabe und tatsächliche Spielwerteffekte getrennt implementieren und prüfen.

- Upgrade-Angebote zentral je Chassis und Kategorie validieren; UI darf keine Preise setzen. Kauf erst nach erfolgreichem Save veröffentlichen. Testpreise und tatsächliche Spielwerteffekte getrennt halten.

- Karriere-Upgrades einmalig auf Kopien der fahreradjustierten Basisprofile anwenden; niemals Basisdaten mutieren oder bei Reset multiplizieren. Fahrzeugbindung, Modustrennung und unveränderte Gegnerprofile prüfen.

- Werkstatt-UI muss Angebote nach Fahrzeug-/Kategorieauswahl auch bei programmatischer Controller-Auswahl aktualisieren. Installierte und unbezahlbare Upgrades deaktivieren, Kaufzustand nur nach erfolgreichem Save anzeigen und Auswahl bewahren.

- Reine Profiltests durch instanziierte Rennszenen ergänzen: tatsächliche Drive-/Combat-Werte, Gegnerisolation, Modustrennung und erneute Profilanwendung plus Reset prüfen. Szenentest nicht als Hardware-Fahrtest ausgeben.

- Karriererückkehr direkt in geladenen Fortschritt führen, zuvor gewählte IDs nur aus weiterhin gültigen Besitz-/Freischaltlisten übernehmen. Ergebnisverbuchung und Rückkehr in einer Szenenregression prüfen; Sitzungswahl nicht mit dauerhafter Speicherung verwechseln.

- Letzte bestätigte Rennwahl vor Start persistent speichern, mit zentraler Zugangsprüfung und transaktionaler Zustandskopie. Schema-Migration erhält Fortschritt, Auswahl darf keine Freischaltung umgehen. Neustart mit neuer Shell testen.

- Normaler Spielstart führt in die Karriere; freie Auswahl bleibt expliziter Entwicklungsmodus. Testfixtures müssen den gewünschten Modus bewusst wählen.

- Karrierefortschritt immer für den tatsächlich ausgewählten Planeten anzeigen; Status bei Maus, Controller, Save-Wiederherstellung und Kauf aktualisieren. Nicht implementierte Folgewelten als solche kennzeichnen.

- Vor Menütransaktionen aktuellen validierten Hauptspielstand mit normalisiertem Live-Snapshot vergleichen. Fehlende/defekte/veraltete Zustände blockieren; Recovery explizit. Vergleich ist kein prozessübergreifender Lock.

- Bei Save-Konflikt Menütransaktionen sperren und explizites Neuladen anbieten; bei defekter Datei nur regulären Recovery-Pfad freigeben. Kein stiller Rollback.

- Fortschrittsanzeigen aus zentralen Schwellen ableiten. Transaktions- und Fehlermeldungen getrennt vom dynamischen Auswahlstatus anzeigen, damit Navigation Konflikthinweise nicht löscht.

- Bei Änderung des Standard-Startmodus alle Shell-Testfixtures prüfen, erwarteten Modus explizit setzen und fehlende Szenenknoten vor Zugriff mit quit(1) behandeln. CI-Aufrufe einzeln begrenzen und protokollieren; unbestätigte Hängerursache als Hypothese kennzeichnen.

- Kampagnenfolge explizit konfigurieren, keine numerische ID-Reihenfolge als endgültige Kampagne ausgeben. Freischaltungen nur entlang zusammenhängender Vorgängerqualifikation; Nachfolgeranzeige aus derselben Regel ableiten.

- Händlerliste aus zentralen freigeschalteten Angeboten erzeugen, Kauf per ausgewählter ID statt festem Fahrzeug. Weitere Testwelten mit vorhandener Fahrphysik und ohne zwingenden Fahrzeugkauf zugänglich halten; Balance separat prüfen.
