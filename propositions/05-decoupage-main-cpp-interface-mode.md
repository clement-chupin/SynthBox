# 05 — Découper `main.cpp` en modes autonomes (interface `Mode`)

**Statut** : idée · **Priorité** : moyenne · **Effort** : L (incrémental)

> HANDOFF §6.7 : « ne pas le faire sans accord ». Cette fiche sert à préparer la décision.

## Constat

- `src/main.cpp` ≈ **19 000 lignes** : UI, logique des 46 modes, FX, boutons, potards, écran, MIDI,
  tâches FreeRTOS.
- Chaque mode est éparpillé dans plusieurs grands `switch(currentMode)` : B1 au relâchement, B2-B4 à
  l'appui, dispatch des potards, `ctrlLabelsFor()`, `drawScreen()`, hooks d'entrée/sortie, tick.
  Ajouter un mode demande de toucher une dizaine d'endroits (voir `structure/NEW_MODE_CHECKLIST.md`).
- Plusieurs classes de bugs récurrentes viennent directement de cette forme :
  - tableaux positionnels `kIsSeq[MODE_COUNT]` / `kVizMode[MODE_COUNT]` (zéro-padding silencieux
    ou crash) ;
  - mode absent d'un `switch` : le bouton ne fait rien (`default: break;`) ;
  - état global partagé entre modes (`gModSlots[4]` partagé par AMBIENT/NOOB2/OMNI2) ;
  - nettoyage oublié à la sortie (le son d'OMNI qui continue dans le mode suivant).
- Les temps de compilation et la navigation (IDE, recherche) en souffrent aussi.

## Proposition

### Interface
```cpp
struct Mode {
    const char* name;
    uint8_t     flags;            // IS_SEQ, VIZ, HAS_FX, ...
    void (*enter)();
    void (*exit)();               // coupe ses voix, rend les ressources
    void (*onKey)(uint8_t row, uint8_t col, bool down);
    void (*onButton)(uint8_t btn, ButtonEvent ev);   // press / release / long / double
    void (*onPot)(uint8_t idx, float value, float delta);
    void (*tick10ms)();
    void (*draw)(U8G2&);
    const char* (*ctrlLabel)(uint8_t pot);
    // + serialize/deserialize (proposition 03)
};
extern const Mode* const kModes[MODE_COUNT];
```
- `kIsSeq` / `kVizMode` deviennent des `flags` sur chaque mode, ce qui fait disparaître le bug
  positionnel.
- `static_assert(sizeof(kModes)/sizeof(kModes[0]) == MODE_COUNT)`.
- Un `exit()` par défaut coupe toutes les voix du mode, ce qui supprime la classe de bugs « le son
  continue ».

### Migration incrémentale (sans big-bang)
1. Créer `src/modes/` et l'interface. Dans `main.cpp`, avant chaque `switch`, ajouter :
   `if (kModes[currentMode]) { kModes[currentMode]->onButton(...); return; }`. Les modes non migrés
   gardent leur chemin actuel.
2. Migrer d'abord les modes les plus simples et isolés (BATTERY, SYSINFO, LANIM, LIFE), puis un
   séquenceur (EUCLI) pour valider l'interface.
3. Sortir aussi les sous-systèmes transverses : `ui/overlay_fx.cpp`, `ui/menu.cpp`, `ui/pots.cpp`,
   `fx/mod_slots.cpp`.
4. À chaque étape : build des 4 cibles et scripts de test de la proposition **04**.

## Gains

- Ajouter un mode = un fichier + une ligne dans `kModes[]`.
- Plusieurs classes de bugs de CLAUDE.md deviennent impossibles par construction.
- Compilations incrémentales plus rapides, revues plus lisibles.

## Risques

- Gros diff : faire de petits commits, un mode par commit, et ne déplacer que du code (sans
  changement de comportement dans le même commit).
- Les variables `static` partagées entre modes doivent être explicitées (c'est aussi un gain).
