# 15 — Licences et mentions tierces

**Statut** : en cours (tout fait sauf l'accord écrit de sevenist, 2026-12-17) · **Priorité** : haute avant toute diffusion publique (release, démo web, APK) · **Effort** : S

## Constat

- **Pas de fichier `LICENSE` à la racine du dépôt.** Sans licence explicite, le code n'est
  légalement pas réutilisable par d'autres, alors que le README le présente comme un projet ouvert.
- Licences présentes dans le code vendorisé (trouvées par `find -iname LICENSE*`) :
  - `engine/mi/LICENSE` (Mutable Instruments : MIT pour Plaits/Braids, à confirmer en le lisant) ;
  - `lib/AMY Synthesizer/LICENSE` (AMY : MIT, à confirmer) ;
  - `lib/U8g2/LICENSE` (BSD 2-clause).
- **Le moteur de l'ami (`engine/` hors `mi/`) n'a pas de licence visible.** Il faut son accord écrit
  sur une licence avant toute diffusion du fork.
- Autres contenus tiers à vérifier :
  - les 5 échantillons MothOS intégrés (MODE_CRUNCH) : licence du dépôt MothOS ;
  - les sprites Pokémon (`tools/gen_pokemon_sprites.py`, MODE_POKEMON) : **contenu sous droits
    Nintendo / The Pokémon Company**, problématique dans une release publique ;
  - les samples livrés (kits de batterie, wavetables PPG/Braids d'AMY) : provenance à documenter ;
  - Helix MP3 decoder (RealNetworks RPSL/RCSL) : clauses particulières, vérifier la compatibilité
    avec la licence choisie ;
  - FastLED (MIT), Adafruit TCA8418 (BSD), SDL2 (zlib), miniaudio (domaine public/MIT-0),
    stb_image (domaine public/MIT).

## Proposition

1. Choisir la licence du projet avec le propriétaire **et l'ami** (MIT par cohérence avec AMY et
   Mutable, ou GPLv3 si l'on veut imposer la réciprocité) et ajouter `LICENSE` à la racine.
2. Créer `THIRD_PARTY_NOTICES.md` : composant, version, licence, chemin dans le dépôt.
3. Ajouter un `LICENSE` ou un en-tête dans `engine/` reprenant la licence de l'ami.
4. MODE_POKEMON : le garder hors des builds publiés (drapeau de compilation), ou remplacer les
   sprites par des créatures originales.
5. Afficher les mentions dans le build Web (page « À propos ») et l'APK.

## Critère de « fait »

- Chaque répertoire tiers a une licence identifiée dans `THIRD_PARTY_NOTICES.md`, et la racine a un
  `LICENSE` approuvé par les deux auteurs.

## Avancement (2026-12-17)

- Fait : `LICENSE` (CC BY-NC-SA 4.0 + deux permissions, choisie le 2026-12-07) et `THIRD_PARTY_NOTICES.md` à la racine.
- Fait : les sprites et les données Pokémon ne sont plus dans aucun build. `pokemon_sprites.h`, `kPokemon[]` et `pkmnApply()` sont
  derrière `#if defined(GRVEP_PKMN)`, qu'aucun build ne définit. Ce code est mort depuis le retrait du mode PKMN et listé dans
  `structure/CLEANUP.md` 3a14.
- Fait : les mentions sont en pied de page du site. Le simulateur web a un bouton « Licences » (PC) et un lien dans le menu ☰
  (téléphone) ; les deux mènent à THIRD_PARTY_NOTICES.md.
- **Reste, hors de notre main : l'accord écrit de sevenist** sur la licence de `engine/` et `ritual/` (son code, sans fichier
  LICENSE). Une fois l'accord obtenu : un `LICENSE` dans `engine/` et dans `ritual/`, puis clore.
- Reste, mineur : une ligne « À propos » dans l'APK (son menu n'a pas d'écran d'information).
