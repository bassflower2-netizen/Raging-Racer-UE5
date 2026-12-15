# Raging Racer — Karrieremodus und Fortschritt
Stand 2026-12-15. Verbindliche Nutzeranforderungen und vorläufige eigene Designvorschläge sind getrennt. Noch nicht implementiert.

## Verbindliche Nutzeranforderungen
- Hauptspiel ist eine fortlaufende Einzelspielerkarriere. Keine freie Wahl aller zwölf Fahrzeuge und Planeten zu Karrierebeginn.
- Karrierepunkte ausschließlich über Platzierungen 1–3 in absteigender Höhe; ausreichend gesammelte Punkte auf der jeweiligen Welt ermöglichen den weiteren Aufstieg. Nutzerbeispiel: fünf Siege, bei niedrigeren Platzierungen mehr Rennen.
- Credits ausschließlich aus gegnerischen Fahrzeugzerstörungen und/oder Wertgegenständen auf der Strecke; kein reguläres Platzierungs-Preisgeld. Zufällig platzierte Reparatur- und Waffenaufladegegenstände. Gegner-Respawn nach exakt 1 Sekunde am Zerstörungsort. Siehe docs/RACE_REWARDS_AND_PICKUPS.md.
- Mit fortschreitender Karriere werden neue Fahrzeuge, Waffen und Aufrüstoptionen verfügbar. Offensive, Defensive, Motor und Reifen sind ausdrückliche Upgrade-Kategorien.
- Bestehendes freies Auswahlmenü bleibt während der Entwicklung vollständig verfügbar. Später dieselbe freie Auswahl als Grundlage für Netzwerk-Multiplayer-Matches, getrennt vom Karrieremodus.
- Alle zwölf Fahrzeug- und Weltidentitäten sowie alle 72 Fahrerwerte aus dem Nutzerkanon bleiben unverändert. Signaturfahrzeug/Heimatwelt sind keine Fahrerbindung.
- Rock 'n' Roll Racing ist lediglich Genre-/Fortschrittsinspiration; keine Übernahme seiner konkreten Wertetabellen, Rennreihenfolge, Namen, Strecken, UI, Assets oder Code. Eigene Regeln und Progression entwickeln.

## Vorgeschlagene eigenständige Ausgestaltung (noch nicht freigegebene Balance)
- Titelmenü: Karriere fortsetzen, neue Karriere, Multiplayer, Optionen, Mitwirkende, Beenden. Freies Entwicklungsmenü als separater Testmodus, im späteren Release nicht als Umgehung der Karriere.
- Eine Karriere beginnt mit Fahrerwahl und kleinem, auf dem Startplaneten fahrbarem Startangebot. Fahrerwechselregeln, Starterzahl, Anfangsplanet, Planetensequenz und Schwellen nicht aus numerischen IDs ableiten; später bewusst festlegen.
- Karrierepunkte als nicht ausgebbare Qualifikation, Credits als getrenntes Kaufbudget. Nur Platzierungen 1–3 geben Punkte; Credits nur aus Abschüssen und/oder Wert-Pickups. Verbindlich 10/9/8/0 Punkte; vorläufig 50 je Welt, entspricht fünf Siegen. Keine Kampfboni auf Karrierepunkte. Vorläufige Verbuchung beider getrennten Erträge nach gültigem Abschluss, Abbruchregel noch offen. Siehe docs/RACE_REWARDS_AND_PICKUPS.md.
- Planetare Freischaltung über konfigurierbare Qualifikationsregeln und explizite Vorgänger; freigeschaltet bleibt freigeschaltet. Rückkehr zu früheren Welten für zusätzliche Rennen als Vorschlag, mit noch zu prüfender Ökonomie. Kein Freischalten durch Besuch im Test-/Netzwerkmodus.
- Planetare Händlerangebote sind von Besitz getrennt: neues Fahrzeug verfügbar bedeutet nicht automatisch gekauft. Bevorzugte Heimatfahrzeuge können dort erscheinen, jedoch keine verbindliche 1:1-Freischaltfolge. Mindestens ein bezahlbarer oder bereits vorhandener geeigneter Weg zur nächsten Welt; keine Sackgasse durch Ausgaben.
- Garage verwaltet eigene Fahrzeuge und individuelle Ausrüstung je Fahrzeug. Starterausrüstung, Kauf, Einbau, Wechsel und Upgrade-Kompatibilität sind verschiedene Zustände. Preise, Stufen, Verkauf und Rückerstattung sind offen.
- Upgrade-Kategorien: Motor/Antrieb (Beschleunigung/Tempo), Reifen bzw. Ketten/Kufen/Strahltriebwerk/Antigrav-Äquivalent (Traktion), Fahrwerk (Stabilität), offensive Ausrüstung (Schaden/Kadenz/Spielwirkung), defensive Ausrüstung (Schild/Panzerung/Schutz), Heckausrüstung (fahrzeugspezifische Effekte). Kompatibilitätsregeln nach Chassis; keine universellen Gummireifen für Gleiter. Signaturmechaniken erhalten. Tuningwerte nicht frei erfinden als finale Nutzerwerte.
- Ein optionaler Motor-/Waffenupgrade darf nie vorhandene Fahrerboni doppelt anwenden. Basis-Chassis, Ausrüstung, Fahrer, Weltprofil und situative Effekte als getrennte Schichten, endgültige Reihenfolge und Grenzen vor Implementation spezifizieren und testen. Keine stillen Änderungen an den 144 bestehenden Fahrpaaren.
- Gegnerstärke und Anforderungen sollen mit dem Karrierefortschritt steigen, ohne Pflichtkäufe zu erzwingen. Anzahl Rennen je Welt, Schwierigkeit, Belohnungen, Abschluss und Meisterschaftsstruktur sind offene Designparameter.

## Vorgeschlagene technische Architektur
- Modus: CAREER, DEVELOPMENT, NETWORK_MATCH; separate Startvalidierung und Belohnungsberechtigung. Netzwerkmodus ist Zielumfang, keine vorhandene Netzwerkfunktion behaupten. Später Lobby-/Host-Regeln bestimmen erlaubte Auswahl und Upgrade-Regeln; Karrierebesitz darf nicht ungeprüft kompetitive Vorteile erzwingen. Keine Netzwerk- oder Testbelohnungen in lokaler Karriere.
- Datengetriebenes ProgressionCatalog: stabile Welt-, Fahrzeug- und Upgrade-IDs, Vorgänger/Qualifikationsbedingungen, Händlerangebote, Preise, Kompatibilitäten. Vorläufige Daten explizit markieren; kein hartcodierter Schwellenwert in UI oder Rennmotor.
- CareerState: schema_version, Fahrer-ID, aktive Welt, freigeschaltete Welten, Punkte je Welt und Gesamtpunkte, Credits, Fahrzeugbesitz, Ausrüstungs-/Upgradestufen je Fahrzeug, gewähltes Fahrzeug und abgeschlossene Ergebnis-IDs. Keine reale Währung oder Onlinekäufe vorgesehen.
- RaceContext ist bei Start fixiert: Modus, eindeutige Renn-ID, Fahrer, Chassis, Planet, Strecke, Ausrüstung. Startprüfungen in einer gemeinsamen Domänenlogik und nicht nur ausgegrauten Buttons; Karriere erlaubt nur freigeschaltete Welten, besessene geeignete Fahrzeuge und kompatible Ausrüstung.
- RaceResult liefert Rang und gültigen Abschluss aus RaceDirector plus eindeutige Credit-Ereignisse aus RaceLedger (Abschüsse/Wert-Pickups). Nur berechtigtes, noch nicht verbuchtes Karriere-Ergebnis darf atomar Platzierungspunkte und gesondert erspielte Credits verbuchen und Freischaltungen prüfen. Wiederholte UI-Aufrufe, Reset und Abbruch liefern keine doppelte Belohnung. Rennen auf früheren Welten nach späterer Wirtschaftsregel.
- Lokaler versionierter Save unter user://, mit validierten IDs, nichtnegativen Beständen, temporärer Datei und Sicherung vor Ersetzen. Fehlender/defekter Spielstand löscht nicht unbemerkt Fortschritt. Migration und Fehleranzeige testen. Kein Cloud-Save oder manipulationssicherer Online-Service zugesagt.
- Entwicklungsmenü bleibt unabhängig von Save, Wirtschaft und Karriere. Bestehende Controller-/Maus-/Tastaturregression beibehalten, dieselben zwölf Katalogeinträge bleiben zum Testen erreichbar.
- Keine öffentlichen Nutzer-Audio-/Bilddateien oder neue fremde Assets; Titel- und Soundtrack-Rechte weiterhin separat.

## Umsetzungsetappen und Akzeptanz
1. Bestehende Menü-/Audio-CI und echte Hardwareabnahme; Fehler vor neuen Laufzeitfeatures beheben.
2. Datenmodell und isolierte Tests: Startangebot, Punkte/Credits, Schwellen unter/an/über Grenze, keine negativen Konten, Besitz/Kompatibilität, freie Entwicklung getrennt.
3. Abschussattribution, 1s-Respawn, zufällige Pickups, Waffenladungen und RaceLedger; RaceResult-Anbindung mit eindeutiger Ergebnisverbuchung, Abbruch/Reset/Mehrfachauslösung prüfen.
4. Save/Load, Fehlerfälle, Schema-Migration, Wiederaufnahme.
5. Karriere-Garage, Händler, Upgrade-Installation und planetare Auswahl, realer Controller-/Mauspfad. Erst dann Titelmenü mit Karriere als Standardmodus.
6. Inhalte und Balancing: vollständige Ausstattung, eigene Strecken, Wirtschaft/Schwierigkeit, mindestens ein kompletter Aufstieg im realen Spiel.
7. Netzwerkmodus getrennt implementieren und testen; Lobby-Auswahl ist nicht der Karrierestart.

Offen: konkrete Reihenfolge der zwölf Planeten, Starterangebot, Qualifikationsschwellen, Preise und Upgradestufen, Strecken/Rennen je Planet, Schwierigkeitskurve, Fahrerwechsel, endgültige Multiplayer-Regeln. Dies sind keine freigegebenen Zahlen/Regeln. Keine Laufzeitänderung in diesem Design-Commit.

0.0.38: isolierte Punkte-, Ledger- und In-Memory-Fortschrittslogik implementiert; noch keine Anbindung an echte Rennergebnisse, Karriere-UI, Weltfreischaltung, Fahrzeugbesitz oder Save.

0.0.39: tatsächliche Zerstörungen speisen das DEVELOPMENT-Rennledger, HUD zeigt vorläufige Testcredits und Platzierungspunkte-Vorschau. Kein CareerState-Settlement oder Spielstand. Modustrennung bleibt gewahrt.

0.0.43: interne Szenenanbindung an In-Memory-Fortschritt, bestätigter Zielrang und einmalige Verbuchung; Session-ID vom internen Aufrufer. Keine öffentlich erreichbare Karriere, Besitz-/Weltprüfung oder Speicherung. CI offen.

0.0.44: Session-Präfixe werden monoton durch CareerProgress vergeben. Zähler muss im künftigen Save erhalten bleiben. Noch keine Besitz-/Weltvalidierung.

0.0.45: versionierter Variant-Snapshot für Punkte, Credits, verbuchte Rennen und Session-Zähler. Atomare In-Memory-Validierung; Dateispeicherung und Besitz-/Weltvalidierung weiterhin offen.

0.0.46: separater lokaler Save-/Load-Baustein, temporäre validierte Datei und Sicherung; defekte Hauptdatei blockiert Überschreiben. Keine automatische Anbindung oder UI. Windows-Praxistest offen.

0.0.47: optionaler interner Autosave nach Finish, Fehlerstatus im HUD, blockierter Rennreset bis Retry. Öffentlicher Einstieg, Lade-/Recovery-UI und vollständiger Ausstiegsschutz noch offen.

0.0.48: freiwillige Renn-/Menü-/Fensterausstiege prüfen ausstehenden Autosave und Retry. Kein Schutz vor erzwungenem Prozessabbruch; Recovery-UI und öffentliche Karriere weiterhin offen.

0.0.49: explizite Recovery-Funktion stellt Hauptdatei aus validiertem Backup wieder her, archiviert beschädigte Datei und schützt gültige Hauptdateien. UI-Anbindung weiterhin offen.

0.0.50: CareerAccess klassifiziert Save-Zustände und bietet explizites Neu/Fortsetzen/Recovery ohne Rennstart. Leerer Fortschritt ist noch kein vollständiges Fahrer-/Garage-Profil; UI und Besitzregeln offen.

0.0.51: bewusst vorläufiger Zwei-Welten-Testpfad P01 → P02, V01 als Starterfahrzeug, gültige Fahrer frei. 50 Punkte auf P01 schalten P02 frei. Kein endgültiger Kampagnenplan und noch kein persistenter Fahrzeugbesitz. Interner Start validiert Regeln.

0.0.52: F8 öffnet separates Testkarrieremenü mit Neu/Fortsetzen/Recovery und eingeschränkter Weltwahl, Fahrerwahl und persistentem Rennstart. Entwicklungsmenü bleibt Standard während Entwicklung; finale Garage, Fahrerbindung und Hardwareabnahme offen.

0.0.53: View/F8 öffnet Karriere; Controller-Navigation mit D-Pad/Stick, A, Start und View-Rückweg. Hardwareabnahme ausstehend.

0.0.54: Schema 2 speichert Fahrzeugbesitz, Schema 1 migriert auf V01. Kauf-Domänenbaustein validiert ID, Nichtbesitz und Budget; Händlerangebot und Preisvalidierung müssen vor UI-Anbindung ergänzt werden. Keine endgültigen Preise.

0.0.55: vorläufiges Testangebot V02 für 100 Credits nach P01-Qualifikation. Persistenter Kauf über CareerAccess, Zustandskopie bei Schreibfehler unveröffentlicht. Keine finale Preisentscheidung; UI offen.

0.0.56: Garage und Testhändler sichtbar, Kauf über persistente Transaktion, Rennstart mit ausgewähltem eigenen Fahrzeug. Keine endgültige Preisgestaltung oder Hardwareabnahme.

0.0.57: Schema 3 mit fahrzeuggebundenen Upgrade-Stufen für Motor, Traktion, Offensive und Defensive, vorläufig Stufe 1. Keine endgültigen Preise oder Effekte; Händler- und Rennanbindung ausstehend.

0.0.58: Testwerkstatt für V01/V02 mit vier zentralen Angeboten (40/30/50/45 Credits), persistenter Kauf über CareerAccess. Keine finale Balance, UI oder Rennwirkung.

0.0.59: vorläufig +10% je Upgrade-Kategorie auf Tempo/Beschleunigung, Grip, Schaden oder Schild, nach Fahrerboni einmalig und nur auf das eigene Karrierekauto. Keine Änderung der kanonischen Fahrerwerte. Fahrtest und Werkstatt-UI offen.

0.0.60: Werkstatt im Karrieremenü, fahrzeugbezogene Kategorien, installierte Stufen, Testpreise und persistenter Kauf. Controller-Auswahl aktualisiert Angebote; visuelle Hardwareabnahme und endgültige Balance offen.

0.0.61: Szenenbasierte Regression für tatsächliche Upgrade-Werte, Reset und getrennte Gegner-/Entwicklungsprofile ergänzt. Praktische Fahrabnahme weiterhin offen.

0.0.62: nach Rennrückkehr direkt in die geladene Garage; letzte gültige Auswahl innerhalb der Sitzung erhalten, kein erneuter Fortsetzen-Klick. Dauerhafte Auswahl über Neustart und Hardwareabnahme offen.

0.0.63: Schema 4 speichert bestätigte Rennwahl vor Start; bei Fortsetzen nach Neustart aus gültigen Auswahllisten restaurieren. Ältere Saves erhalten Starterauswahl und behalten Besitz, Upgrades und Fortschritt. Keine dauerhafte Bindung an einen Fahrer.

0.0.64: normaler Start öffnet das Testkarrieremenü, freie Entwicklung bleibt über separaten Menüpunkt erreichbar. Finales Titelmenü und Hardwareabnahme offen.

0.0.65: Fortschrittsanzeige folgt gewählter Welt, zeigt Restpunkte und Freischaltung; P02 kennzeichnet fehlende weitere Prototypwelten. Schwelle weiterhin vorläufig 50 Punkte.

0.0.66: Menütransaktionen prüfen aktuelle Hauptdatei gegen normalisierten Fortschritt, auch bei unveränderter Rennwahl. Explizite Recovery statt stiller Neuanlage. Kein Mehrprozess-Locking.

0.0.67: bei Save-Konflikt explizites Neuladen im Menü, Käufe und Rennstart bis zur Klärung gesperrt.

0.0.68: planetenbezogener Fortschrittsbalken mit zentraler Schwelle, separate Kauf-/Konfliktmeldungen bleiben bei Auswahlwechsel sichtbar.

0.0.70: explizite Testkette P01/P02 statt fest verdrahteter Einzelfreischaltung; zusammenhängende Vorgängerqualifikation, benannter Nachfolger. Keine endgültige Reihenfolge der zwölf Welten.

0.0.71: vorläufige Testkette P01/P02/P03, V03 für 150 Testcredits nach P02-Qualifikation. Händlerlistenauswahl und Werkstatt für V03; Starter bleibt auch auf P03 zugelassen. Kein finaler Preis oder Fahrbalance.
