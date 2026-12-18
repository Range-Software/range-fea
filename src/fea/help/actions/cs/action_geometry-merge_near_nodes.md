# Sloučit blízké uzly

Sloučí do jednoho uzly, jejichž vzájemná vzdálenost je menší než zadaná tolerance.

Nastavte **Tolerance** v metrech. Dialog nabídne nejmenší vzdálenost mezi uzly nalezenou v modelu. Akce se použije na všechny vybrané modely.

Sloučením se spojí povrchy, které se pouze dotýkají, a uzavřou se úzké mezery, což je často potřeba u geometrie importované ze souborů STL. **Je-li tolerance příliš velká**, drobné detaily modelu se ztratí. Začněte malou hodnotou a postupně ji zvyšujte.

Počet sloučených uzlů se zapíše do výstupu aplikace. Změnu lze vrátit akcí **Zpět**.
