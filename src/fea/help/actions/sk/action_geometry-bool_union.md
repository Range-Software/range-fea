# Zjednotenie

Zjednotenie je booleovská operácia medzi dvoma pretínajúcimi sa plochami, ktorej výsledkom je jedna plocha.


Všetky prvky nachádzajúce sa vo vnútri uzavretej plochy budú odstránené.

Naraz možno spojiť ľubovoľný počet povrchov, v strome modelu však musia byť vybrané aspoň dva. Výsledok uzatvára priestor všetkých z nich a vnútorné steny sa odstránia. Povrchové entity zostanú zachované, takže im možno naďalej priradiť rôzne okrajové podmienky.

Všetky vybrané povrchy musia patriť jednému modelu a každý z nich musí byť uzavretý, bez dier. Ak povrch nie je uzavretý, použite najprv **Uzavrieť dieru** alebo **Zlúčiť blízke uzly**.

Pretínajúce sa prvky sa najprv rozdelia pozdĺž prieniku a potom sa odstránia nepotrebné. Zmenu možno vrátiť akciou **Naspäť**.
