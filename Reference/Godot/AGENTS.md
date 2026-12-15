# GameBlamer Entwicklungsregeln 0.1
- Vor jeder Änderung README, docs/ROADMAP.md, CHANGELOG.md, SKILL.md und rules/intellectual_property.md lesen.
- Originalbeobachtung, Hypothesen und Designentscheidungen getrennt dokumentieren. Keine nicht beobachteten Originalmechaniken als Fakten ausgeben.
- Spielgefühl und isometrische Lesbarkeit haben Vorrang vor Effekten; zuerst einen Vertical Slice bauen.
- Jede Aufgabe mit messbaren Akzeptanzkriterien bearbeiten. Keine großen ungetesteten Sammeländerungen.
- Nach Änderungen Import-/Starttest sowie relevante Regressionstests ausführen; visuelle Tests und Fahrgefühl separat prüfen. Nicht ausgeführte Tests ausdrücklich kennzeichnen.
- Git: kleine nachvollziehbare Commits; keine ROMs, Geheimnisse oder geschützte Originalassets einchecken. Keine fremden Projekte überschreiben.
- Öffentliche Entwicklungscommits sind erlaubt. Keine kommerziellen Releases ohne Nutzerfreigabe und Rechteprüfung.
- Vor jedem Commit öffentliche Weitergaberechte prüfen; keine Projektlizenz ohne ausdrückliche Entscheidung.

- Verbindlichen Nutzerkatalog docs/VEHICLES_AND_WORLDS.md vor Fahrzeug-, Strecken-, Waffen-, KI- und Grafikänderungen lesen. Keine Identitäts- oder Ausstattungsänderung ohne Nutzerentscheidung; Prototypen ausdrücklich vom Zielumfang trennen.

- Vor Änderungen an Auswahl, Motor, Kampf, KI, Balancing und Fahrerassets zusätzlich docs/DRIVERS.md und data/drivers.json lesen. Fahrerwerte sind unabhängig vom Fahrzeug; die sechs Nutzerwerte nicht ohne Freigabe ändern.

- Bei Karriere-, Ergebnis-, Menü-, Save-, Wirtschafts-, Upgrade- und Netzwerkänderungen docs/CAREER_DESIGN.md lesen. Freies Entwicklungsmenü und späteres Netzwerk-Match strikt von Karrierefreischaltungen/Belohnungen trennen. Keine konkreten Progressionswerte als Nutzerentscheidung ausgeben, solange sie offen sind.

- Bei Kampf-Lifecycle, Pickup-, Munitions-, Punkte- und Credit-Änderungen docs/RACE_REWARDS_AND_PICKUPS.md lesen. Credits und Karrierepunkte nie vermischen; neuer Nutzerkanon hat Vorrang vor früherem 2,5s-Shutdown und Preisgeldentwurf.
