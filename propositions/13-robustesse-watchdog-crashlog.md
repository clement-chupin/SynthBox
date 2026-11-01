# 13 — Robustesse : watchdog, codes retour, journal de crash

**Statut** : idée · **Priorité** : moyenne · **Effort** : S

## Constat

- Plusieurs échecs passés étaient **silencieux** : `xTaskCreatePinnedToCore` qui échoue et fige
  l'OLED, `Engine::load()` en `NoMem`, file de commandes pleine qui perd des commandes, FX
  « activé » mais absent de `fxOrderList[]`, stubs qui renvoient `nullptr` et font planter un
  `printf("%s")`.
- Diagnostiquer sur carte demande un moniteur série branché (avec la gymnastique `pyserial` + RTS
  décrite dans CLAUDE.md). Après un crash en usage normal, on n'a aucune trace.

## Proposition

1. **Macro `GRV_CHECK(cond, "msg")`** : en cas d'échec, log série, puis bandeau d'erreur à l'écran
   (une ligne en bas de l'OLED pendant 3 s), puis compteur dans SYSINFO. À utiliser sur
   `xTaskCreate*`, `Engine::load`, `SD.begin`, `fopen` des sauvegardes, allocations PSRAM.
2. **File de commandes moteur** : compter les commandes perdues (`padsSetBlob()`/`padsSetParam()`
   connaissent le résultat du push) et l'afficher dans SYSINFO. Si le compteur bouge en usage
   normal, il faut agrandir `ENGINE_CMD_RING` (proposition **06**).
3. **Journal de crash** : activer la core dump en flash (partition `coredump` dans
   `GrvEP_16MB.csv`, à vérifier). Au boot suivant, si un dump est présent, l'écrire en résumé
   (raison du reset `esp_reset_reason()`, PC, backtrace) dans `/grvep/crash/<n>.txt` sur la SD,
   puis afficher « crash précédent enregistré » à l'écran.
4. **Task watchdog** sur la tâche audio et la tâche d'affichage : un blocage donne un redémarrage
   propre et un journal, au lieu d'un gel.
5. **Stubs « sûrs »** : le générateur de stubs (proposition **01**) produit pour les fonctions
   renvoyant `const char*` une chaîne `"?"` au lieu de `nullptr`. Ce piège est déjà rencontré une
   fois (`audio_engine.cpp`, commentaire près de la ligne 2141).

## Critère de « fait »

- Provoquer volontairement un échec d'allocation donne un message lisible à l'écran.
- Provoquer un `abort()` donne, au reboot suivant, un fichier dans `/grvep/crash/`.
