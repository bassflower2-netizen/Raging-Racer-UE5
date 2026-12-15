# Raging Racer – Game Design v0.1 (Entwurf)
## Festgelegt
Eigenständiges 3D-Arcade-Combat-Racing, Windows zuerst, isometrisch orientierte Kamera, eigener Code und eigene Inhalte. Öffentliches Entwicklungsrepository. Arbeitstitel vor Markenfreigabe.

## Vorgeschlagene kreative Richtung
Eine futuristische Motorsportliga auf zwölf extremen Welten gemäß verbindlichem Nutzerkatalog. Industrie- und Bergbaukomplexe sind mögliche Teilumgebungen, nicht alleinige Weltvorgabe. Lesbare, kantige Kampfwagen; markante Warnlackierungen und eigenständige Streckenarchitektur. Kein fremdes Franchise, keine übernommenen Namen oder Handlung.

## Kernschleife
Rennen vorbereiten → Fahrzeuge konfigurieren → fahren und taktisch kämpfen → Resultat → Belohnungen und neue Konfigurationen. Fokus auf Geschwindigkeit, kurze Entscheidungen und Überholmanöver. Vorgeschlagene Differenzierung: kontrollierbare Risikoenergie (Rage), die bei riskanten Manövern steigt und für offensive oder defensive Fähigkeiten genutzt werden kann. Die konkreten Regeln und Balancewerte werden unabhängig erprobt.

## Erster Vertical Slice
Eine eigene Industrie-Teststrecke, ein steuerbares Fahrzeug, drei Gegner, drei Runden, klarer Start/Ende/Neustart. Danach Kollisionsmodell, KI, Kampfmechanik, HUD und Audio. Erst dann hochwertige Fahrzeuge und Umgebung. Netzwerk-Multiplayer ist späterer Zielumfang gemäß Nutzerentscheidung; noch nicht implementiert. Streckeneditor bleibt offen.

## Eigenständigkeitsprüfung
Alle Strecken, Fahrzeuge, Namen, UI, Musik, Effekte und Regeln in ihrer konkreten Ausgestaltung neu entwickeln. Keine fremden Assets oder Originaldaten als Implementierungsgrundlage. Neue Designs sind Vorschläge bis zum Nutzertest; kein Titel oder Design ist rechtlich freigegeben.

## Combat-Entwurf
Erste eigenständige Mechanik: Arc Pulse, ein fiktiver vorwärts gerichteter Energieimpuls mit sichtbarem Projektil und Abklingzeit. Erst Schildtreffer und Rückmeldung, danach Zerstörung, Wiedereinstieg, KI-Kampf und Rage. Vorläufige Regeln und Abnahmekriterien in docs/COMBAT_DESIGN.md; Umsetzung erst nach erfolgreicher KI-/Kollisionsregression.

## Verbindlicher Nutzerkanon (2026-12-15)
Die zwölf Fahrzeuge und zwölf Welten in docs/VEHICLES_AND_WORLDS.md ersetzen den offenen Fahrzeug-/Weltentwurf. Die Heimatwelt-Eignung und die individuelle Ausstattung sind zentral für Fahrzeugwahl und Rennstrategie. Alle übrigen konkreten Balancing- und Kampagnenregeln bleiben Vorschläge.

## Fahrerkanon (verbindlich)
Die zwölf Fahrer nach docs/DRIVERS.md bilden neben Fahrzeug und Planet eine eigenständige dritte Dimension der Rennstrategie. Alle sechs dauerhaften Bonus-/Maluswerte pro Fahrer gelten unabhängig vom Fahrzeug. Signaturfahrzeuge und Heimatwelten sind Hintergrund, keine Bindung. Fahrerwerte können fahrzeug-/umweltbedingte Nachteile ausgleichen oder verstärken. 1.728 theoretische Kombinationen; konkrete Komposition und Balancing getrennt entwickeln.

## Verbindlicher Karrieremodus (Nutzerentscheidung 2026-12-15)
Die Einzelspielerkarriere ist das Hauptspiel: Punkte durch Rennen, schrittweise Qualifikation für neue Planeten, neue Fahrzeuge und offensive/defensive Ausrüstung sowie Motor-/Reifenupgrades. Keine freie Vollauswahl am Karrierebeginn. Aktuelles freies Menü bleibt Entwicklungswerkzeug und spätere Grundlage für Netzwerk-Matches. Details, eigene Designvorschläge und offene Entscheidungen: docs/CAREER_DESIGN.md. Kein bestehender Fahrzeug- oder Fahrerwert wird geändert.

## Verbindliche Rennbelohnungen (2026-12-15)
Credits aus zerstörten gegnerischen Fahrzeugen und/oder Wertgegenständen auf der Strecke, keine regulären Platzierungs-Credits. Karrierepunkte nur Plätze 1–3 absteigend; fünf Siege als Richtwert zur nächsten Welt. Zufällig neu angeordnete Wert-, Reparatur- und Waffenladegegenstände je Rennen. Gegner nach 1 Sekunde am Zerstörungsort zurück. Siehe docs/RACE_REWARDS_AND_PICKUPS.md. Noch nicht implementiert.

Nutzerentscheidung: Plätze 1–3 ergeben verbindlich 10/9/8 Punkte, übrige 0. Schwelle 50 pro Welt vorläufig. Keine Platzierungs-Credits.
