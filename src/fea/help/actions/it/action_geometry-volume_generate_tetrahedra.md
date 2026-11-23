# Genera mesh tetraedrica

Genera una mesh di volume (tetraedrica).


Una **mesh di volume** è necessaria per la maggior parte dei **tipi di problema**.


Il generatore di mesh 3D può generare una mesh solo se:
1. il modello contiene una superficie chiusa (a tenuta stagna),
2. gli elementi di superficie non si intersecano tra loro.


Per generare più mesh di volume che rappresentino un modello di materiale composito, deve essere inclusa una superficie di separazione.


## Interfaccia utente

![Finestra Genera mesh](image-Generate_mesh_dialog.png)

- **Verifica integrità della superficie** – utile quando si genera una mesh 3D da un modello di superficie. Rileva errori e potenziali problemi della mesh di superficie.
- **Ricostruisci mesh (riusa i nodi attuali)** – conserva i nodi attuali e ne aggiunge di nuovi solo se necessario.
- **Mantieni i risultati calcolati** – tutti i risultati calcolati vengono mappati/interpolati sui nuovi nodi ed elementi.
- **Mesh di qualità** – genera una mesh 3D conforme ai criteri di qualità.
    - **Volume massimo dell'elemento** – volume massimo di ogni elemento generato. Nessun elemento dovrebbe avere un volume superiore a quello specificato.
    - **Genera funzione di dimensione della mesh** – da usare per raffinare la mesh nei punti in cui i risultati variano fortemente.

L'immagine seguente mostra la differenza nella risoluzione della mesh quando si usa la generazione adattiva.

![Esempio di mesh adattiva](image-Adaptive_mesh-example.png)
