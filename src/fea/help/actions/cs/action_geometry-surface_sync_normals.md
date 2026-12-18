# Synchronizovat normály

Tato akce projde všechny sousední (propojené) prvky povrchu a sjednotí jejich normály tak, aby směřovaly „podobným“ směrem.

Zpracují se všechny povrchy vybraných modelů, entity není třeba vybírat. Na uzavřených tělesech se normály otočí směrem ven.

Nejednotné normály jsou běžné u importované geometrie a lze je poznat podle stříbrných skvrn na povrchu, protože zadní strana prvků se zobrazuje stříbrnou barvou. Mohou vést například k nesprávnému směru tlaku. Změnu lze vrátit akcí **Zpět**.
