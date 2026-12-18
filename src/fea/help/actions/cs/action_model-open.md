# Otevřít model
Otevře dříve uložený model.

Kromě souborů modelu Range lze otevřít také geometrii ve formátech RAW, STL a STEP (*.step, *.stp). Tělesa a skořepiny ze souboru STEP jsou převedena na trojúhelníkové sítě, každé těleso se stane samostatným povrchem a souřadnice jsou převedeny na metry.

Otevřený model se přidá do aktuální relace, již otevřené modely zůstanou otevřené. Pokud soubor vytvořila novější verze programu, je nutné potvrzení, protože některé údaje se nemusí načíst správně.

Po otevření importované geometrie se doporučuje zkontrolovat ji akcemi **Najít protínající se prvky** a **Najít degenerované prvky**. Soubory RAW a STL neobsahují jednotky a jejich souřadnice se považují za metry; k převodu použijte **Škálovat, posunout, otočit**.
