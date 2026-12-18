# 16 — Releases automatisées et démo web publique

**Statut** : en cours (workflow de release écrit, pas encore lancé, 2026-12-17) · **Priorité** : basse · **Effort** : S (après **04** et **15**)

## Constat

- `releases/` contient des binaires **commités dans git** (`GrvEP.apk`, `GrvEP-linux`,
  `GrvEP-windows.exe`, ~62 Mo), qui viennent de GrvEP d'origine et pas du fork (README).
- `docs/` contient un build Web (`grvep.wasm`, `grvep.js`, `index.html`, service worker COI),
  vraisemblablement servi par GitHub Pages, mais rien n'indique de quel commit il provient.
- Il n'y a pas de binaire ESP32 prêt à flasher pour un utilisateur sans PlatformIO.

## Proposition

1. **GitHub Actions** sur tag `v*` : construire les 4 cibles (job de la proposition **04**) et
   publier une **GitHub Release** avec :
   - `grvep-esp32s3-<ver>.bin` fusionné (bootloader + partitions + app, via `esptool merge_bin`),
     flashable à l'offset 0 ;
   - Linux (AppImage ou binaire statique), Windows `.exe`, APK signé ;
   - le zip du build Web.
2. Retirer `releases/` du dépôt (voir **17**) et pointer le README vers la page Releases.
3. **Flash depuis le navigateur** : ESP Web Tools (`esp-web-tools`, Web Serial) sur la page de
   démo, avec un bouton « Installer sur ma carte » sans rien installer.
4. Publier le build Web depuis la CI vers GitHub Pages (branche `gh-pages`) plutôt que de commiter
   `docs/*.wasm` à la main. Afficher la version (hash git) dans le simulateur.
5. Numéro de version dans le firmware (`-DGRVEP_VERSION=...`), affiché dans SYSINFO.

## Préalable

- **15 (licences)** doit être réglée avant toute release publique.

## Ajout (2026-11-01, venu de la proposition 04)

Ajouter à la CI (`.github/workflows/ci.yml`) les builds **Web** (emsdk), **Windows** (cross-compile
MinGW, `simulator/build_windows.sh`) et **APK**, en job manuel ou nocturne pour l'APK (lent). Les
releases de cette fiche s'appuieront dessus.

## Avancement (2026-12-17)

- Fait : `.github/workflows/release.yml`. Un tag `v*` construit `GRV-mini-firmware.bin` (image HWV2 fusionnée, le
  `firmware.factory.bin` de PlatformIO : bootloader + partitions + appli, à flasher en 0), `GRV-mini.exe` et `GRV-mini.apk`
  (signé debug), puis les joint à une GitHub Release. Ce sont les noms que visent les boutons du site et le README. Lancé à la
  main (workflow_dispatch), il garde ces fichiers comme artefacts du run, sans release.
- **Pas encore exécuté** : le premier tag `v*` à pousser (décision du propriétaire) le testera. Le job APK suppose que le SDK du
  runner contient les cmdline-tools (lien `~/android-sdk`) ; c'est le point le plus fragile.
- Fait (17) : `releases/` sort du dépôt (FAIT-17).
- La démo web reste servie depuis `docs/` (GitHub Pages, construite à la main avec `web/grvmini/build.sh`).
- Pas faits, jugés secondaires : ESP Web Tools (flash depuis le navigateur), numéro de version dans le firmware.
