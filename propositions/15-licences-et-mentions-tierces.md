# 15 — Licences et mentions tierces

**Statut** : idée · **Priorité** : haute avant toute diffusion publique (release, démo web, APK) · **Effort** : S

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
