# Genera mesh tetraedrica

Genera una mesh di volume (tetraedrica).


Una **mesh di volume** è necessaria per la maggior parte dei **tipi di problema**.


Il generatore di mesh 3D può generare una mesh solo se:
1. il modello contiene una superficie chiusa (a tenuta stagna),
2. gli elementi di superficie non si intersecano tra loro.

Una superficie con molti elementi degeneri a scheggia produce molti elementi di volume piccoli e di forma scadente, e la generazione può richiedere molto tempo o fallire. Se più dell'1 % degli elementi sono schegge, prima della generazione della mesh viene mostrato un avviso con la possibilità di aprire prima **Rigenera mesh superficie**. Al termine della rigenerazione della superficie, generare di nuovo la mesh di volume.


Per generare più mesh di volume che rappresentino un modello di materiale composito, deve essere inclusa una superficie di separazione.


La mesh viene generata dal generatore di mesh **Range**, sviluppato come parte di Range FEA. Richiede che gli elementi di superficie condividano spigoli interi dove si toccano.

Per gli algoritmi del generatore Range, i criteri di qualità, le limitazioni e un esempio svolto, vedere [Generatore di mesh Range - Manuale teorico e guida utente](../../theory/it/theory_range_mesh.md).

## Interfaccia utente

![Finestra Genera mesh](image-Generate_mesh_dialog.png)

- **Ordine degli elementi** - ordine degli elementi generati.
    - **Lineare (primo ordine)** - elementi con nodi solo nei vertici.
    - **Quadratico (secondo ordine)** - elementi con un nodo aggiuntivo al centro di ogni spigolo: tetraedri a 10 nodi, triangoli a 6 nodi e linee a 3 nodi. Gli spigoli restano rettilinei, quindi la forma del modello non cambia. Se il modello ha già una mesh di volume, viene preselezionato l'ordine dei suoi elementi.
- **Verifica integrità della superficie** - utile quando si genera una mesh 3D da un modello di superficie. Rileva errori e potenziali problemi della mesh di superficie.
- **Ricostruisci mesh (riusa i nodi attuali)** - conserva i nodi attuali e ne aggiunge di nuovi solo se necessario.
- **Mantieni i risultati calcolati** - tutti i risultati calcolati vengono mappati/interpolati sui nuovi nodi ed elementi.
- **Mesh di qualità** - genera una mesh 3D conforme ai criteri di qualità.
    - **Volume massimo dell'elemento** - volume massimo di ogni elemento generato. Nessun elemento dovrebbe avere un volume superiore a quello specificato. Sotto il campo la finestra mostra la lunghezza dello spigolo di un tetraedro regolare con questo volume e un intervallo stimato del numero di elementi generati (in genere circa il doppio del volume racchiuso diviso per il volume massimo dell'elemento). Parti sottili, piccoli dettagli e una triangolazione fine della superficie danno più elementi di quelli stimati.
    - **Genera funzione di dimensione della mesh** - raffina dove il risultato selezionato varia rapidamente per unità di distanza, comprese le variazioni di direzione di un vettore. Le regioni a valore costante o con gradiente trascurabile usano la dimensione massima richiesta. Il volume massimo dell'elemento e i criteri di qualità restano validi; usare un limite di volume ampio o `0` per lasciare che sia il campo di dimensione a controllare la risoluzione.

L'immagine seguente mostra la differenza nella risoluzione della mesh quando si usa la generazione adattiva.

![Esempio di mesh adattiva](image-Adaptive_mesh-example.png)
