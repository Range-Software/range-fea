# Rozdeliť pretínajúce sa prvky

Detekuje a rozdelí (opraví) pretínajúce sa povrchové prvky.

Prvky, ktoré sa navzájom križujú, sa rozdelia pozdĺž prieniku, takže povrchy tam majú spoločné uzly a hrany. Na povrchu s pretínajúcimi sa prvkami nemožno správne vytvoriť objemovú sieť.

**Počet iterácií** obmedzuje, koľkokrát sa hľadanie zopakuje, pretože rozdelením sa môžu objaviť ďalšie prieniky. Predvolená hodnota je 3. Ak niektoré prieniky zostanú, spustite akciu znovu s vyššou hodnotou. Výsledok skontrolujte akciou **Nájsť pretínajúce sa prvky**.

Rozdelením môžu vzniknúť malé alebo úzke prvky. Na ich zlepšenie použite **Presieťovať povrch**. Zmenu možno vrátiť akciou **Naspäť**.
