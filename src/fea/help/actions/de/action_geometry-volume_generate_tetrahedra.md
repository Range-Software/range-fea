# Tetraedernetz erzeugen

Erzeugt ein Volumennetz (Tetraedernetz).


Ein **Volumennetz** wird für die meisten **Problemtypen** benötigt.


Der 3D-Netzgenerator kann ein Netz nur erzeugen, wenn:
1. das Modell eine geschlossene (wasserdichte) Fläche enthält,
2. sich die Flächenelemente nicht gegenseitig schneiden.


Um mehrere Volumennetze für ein Verbundwerkstoffmodell zu erzeugen, muss eine Trennfläche enthalten sein.


## Benutzeroberfläche

![Dialog Netz erzeugen](image-Generate_mesh_dialog.png)

- **Flächenintegrität prüfen** – nützlich beim Erzeugen eines 3D-Netzes aus einem Flächenmodell. Erkennt Fehler und mögliche Probleme des Flächennetzes.
- **Netz rekonstruieren (vorhandene Knoten wiederverwenden)** – behält die vorhandenen Knoten und fügt nur bei Bedarf neue hinzu.
- **Berechnete Ergebnisse beibehalten** – alle berechneten Ergebnisse werden auf die neuen Knoten und Elemente abgebildet/interpoliert.
- **Qualitätsnetz** – erzeugt ein 3D-Netz, das Qualitätskriterien erfüllt.
    - **Maximales Elementvolumen** – maximales Volumen jedes erzeugten Elements. Kein Element sollte ein größeres Volumen als angegeben haben.
    - **Netzgrößenfunktion erzeugen** – dient zum Verfeinern des Netzes an Stellen, an denen sich die Ergebnisse stark ändern.

Das folgende Bild zeigt den Unterschied in der Netzauflösung bei adaptiver Vernetzung.

![Beispiel eines adaptiven Netzes](image-Adaptive_mesh-example.png)
