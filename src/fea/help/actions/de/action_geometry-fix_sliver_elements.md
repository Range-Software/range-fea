# Degenerierte Elemente reparieren

Findet degenerierte Elemente und repariert sie automatisch.

Ein Element gilt als degeneriert, wenn sein kleinster Winkel unter dem **Degenerationswinkel** liegt oder wenn einige seiner Eckknoten zusammenfallen.

* **Dreiecke und Vierecke** - der kleinste Eckwinkel.
* **Tetraeder** - der kleinste der Eckwinkel ihrer Flächen und der Flächenwinkel zwischen ihren Flächen. Ein flacher Tetraeder wird auch dann gefunden, wenn alle seine Kanten ähnlich lang sind.

Ein degeneriertes Element wird durch Umklappen oder Entfernen seiner Kanten korrigiert, jedoch nur, wenn die Form der Fläche erhalten bleibt. Elemente, die sich so nicht korrigieren lassen, bleiben erhalten und ihre Anzahl wird in der Anwendungsausgabe angegeben; sie können mit **Fläche neu vernetzen** entfernt werden.

Der Winkel beginnt mit dem Wert, mit dem degenerierte Elemente im Modell hervorgehoben werden, eingestellt in den *Anwendungseinstellungen* als *Degenerierte Elemente unter Winkel hervorheben* (Standard 5°). Während der Winkel geändert wird, zeigt der Dialog, wie viele Elemente degeneriert sind, sowie den kleinsten und den Median-Elementwinkel im Modell.

```
  |\
  | \
  |  \
  |   \
  | α  \
  |_____\
  wobei: α = kleinster Winkel
```
