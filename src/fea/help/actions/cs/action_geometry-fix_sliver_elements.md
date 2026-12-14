# Opravit degenerované prvky

Najde a automaticky opraví degenerované prvky.

Prvek je považován za degenerovaný, pokud je jeho nejmenší úhel menší než **Úhel degenerovaného prvku**, nebo pokud se některé jeho rohové uzly shodují.

* **Trojúhelníky a čtyřúhelníky** - nejmenší úhel ve vrcholu.
* **Čtyřstěny** - nejmenší z úhlů ve vrcholech jejich stěn a z úhlů mezi jejich stěnami. Plochý čtyřstěn je nalezen, i když mají všechny jeho hrany podobnou délku.

Degenerovaný prvek se opraví sloučením obou uzlů jeho nejkratší hrany. Sloučení posouvá uzly, takže se tvar může mírně změnit.

Výchozí úhel je hodnota, se kterou jsou degenerované prvky zvýrazněny v modelu, nastavená v *Nastavení aplikace* jako *Zvýraznit degenerované prvky pod úhlem* (výchozí 5°). Při změně úhlu dialog ukazuje, kolik prvků je degenerovaných, a nejmenší a mediánový úhel prvků v modelu.

```
  |\
  | \
  |  \
  |   \
  | α  \
  |_____\
  kde: α = nejmenší úhel
```
