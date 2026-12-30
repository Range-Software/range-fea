# Material

Ein **Material** ist eine Sammlung von Materialeigenschaften, die für den jeweiligen **Problemtyp** relevant sind. Die Werte jeder Materialeigenschaft können temperaturabhängig sein.

## Material zuweisen

1. Wählen Sie eine oder mehrere Entitäten im **Modellbaum** aus.
2. Öffnen Sie die Registerkarte **Material** auf der rechten Seite des Hauptfensters.
3. Aktivieren Sie das Kontrollkästchen vor dem Materialnamen, um das Material den ausgewählten Entitäten zuzuweisen.

![Material](image-Material.png)

Materialien, die alle von den ausgewählten **Problemtypen** benötigten Eigenschaften enthalten, werden **fett** dargestellt, alle anderen Materialien _kursiv_.

_Hinweis: Allen Modellentitäten muss ein Material zugewiesen sein._

## Materialeigenschaften

Die Eigenschaften des ausgewählten Materials sind im unteren Teil der Registerkarte **Material** aufgeführt. Ein Wert kann direkt in der Spalte **Wert** bearbeitet werden. Mit den Schaltflächen **Hinzufügen** und **Entfernen** fügen Sie eine Eigenschaft hinzu oder entfernen sie.

Um eine Eigenschaft temperaturabhängig zu machen, klappen Sie sie auf und klicken Sie auf **Temperaturabhängige Werte bearbeiten**, um eine Tabelle von Werten für gegebene Temperaturen einzugeben. Eine Eigenschaft mit temperaturabhängigen Werten ist in der Spalte **Wert** ausgegraut und kann nur in dieser Tabelle geändert werden.

## Materialdatenbank

Die Liste der Materialien ist eine Datenbank, die von allen Modellen gemeinsam genutzt wird. Jedes Material ist in einer eigenen Datei gespeichert, die in der Spalte **Datei** angezeigt wird. Mit der Schaltfläche **Neu** erstellen Sie ein neues Material, mit **Löschen** löschen Sie das ausgewählte. Änderungen der Materialeigenschaften werden in der Datenbank gespeichert. Das Dateiformat ist beschrieben in [Spezifikation der Material-JSON-Datei](general_Material_JSON_specification.md).
