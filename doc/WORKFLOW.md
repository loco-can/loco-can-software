# Von der Planung zum Pull Request

1. In [Issues](https://github.com/loco-can/loco-can-software/issues/new/choose) „Entwicklungsauftrag“ wählen. Ziel, vereinbarte Entscheidungen und messbare Abnahmekriterien eintragen. Das Repository ist öffentlich. Private Chatverläufe und Zugangsdaten weglassen.
2. In VS Code den Projektordner öffnen. Für den Zugriff auf Issues eine angemeldete GitHub CLI oder eine verfügbare GitHub-Integration verwenden. Mit `gh issue view 20 --repo loco-can/loco-can-software` lässt sich der Lesezugriff prüfen.
3. Codex mit „Setze Issue #N um und prüfe die Abnahmekriterien“ beauftragen. N durch die tatsächliche Nummer ersetzen. Ein Issue allein startet keine lokale Ausführung.
4. Änderungen und Testergebnisse prüfen. Für die Veröffentlichung den Arbeitsbranch pushen und einen Pull Request gegen main erstellen. Bei vollständiger Umsetzung `Closes #N` in die Beschreibung aufnehmen. Bei Teilarbeiten `Refs #N` verwenden.
5. In ChatGPT „Prüfe Pull Request #P gegen Issue #N“ mit den jeweiligen Nummern anfordern. Offene Punkte vor dem Merge klären. Dauerhafte technische Entscheidungen in [DECISIONS.md](DECISIONS.md) ergänzen.

GitHub verbindet beide Arbeitsumgebungen über veröffentlichte Inhalte. Lokale Änderungen und Chatverläufe werden dabei nicht automatisch übertragen.
