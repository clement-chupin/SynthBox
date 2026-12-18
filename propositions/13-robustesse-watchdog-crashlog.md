# 13 — Robustesse : watchdog, codes retour, journal de crash

**Statut** : en cours (tout est codé, reste l'essai sur la carte, 2026-12-17) · **Priorité** : moyenne · **Effort** : S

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

## Avancement (2026-12-17)

- **Journal de crash** (`src/crash_log.inc`, appelé au boot). Le framework garde déjà un core dump en flash (ELF, partition
  `coredump` de 64 Ko dans `GrvEP_16MB.csv`). Après un reset PANIC, INT_WDT, TASK_WDT, WDT ou BROWNOUT, le boot :
  - lit le résumé du dump (tâche, PC, cause, adresse, backtrace) ;
  - l'imprime en lignes `[CRASH]` ;
  - l'écrit dans `/CRASH/CRASHnnn.txt` (sous `SdWriteGuard`) ;
  - efface le dump et affiche « CRASH PRECEDENT ».
  DIAG montre la dernière ligne et le compteur de commandes perdues.
- **Watchdog** : la tâche audio est inscrite au task watchdog (`esp_task_wdt_add()`, remis à zéro à chaque bloc, 5 s, panique).
  Un blocage donne donc un reboot et un journal. IDLE0 était déjà surveillée. La tâche d'affichage ne l'est pas : elle attend
  légitimement le bus du TFT.
- **Commandes perdues** : `audioCmdDrops()` compte les échecs de `padsSetBlob()` / `padsSetParam()` et les files FM pleines.
  On le lit dans DIAG (DROP) et avec la métrique `cmddrops` du pont.
- Les échecs d'allocation et de tâche au boot avaient déjà leur message (`[BOOT] FAILED`, popup, DIAG).
- Le chemin du fichier est `/CRASH/` (pas `/grvep/crash/`).
- **Reste : l'essai sur la carte.** Le verbe `crashtest` du pont provoque un `abort()`. Au boot suivant, on doit voir les lignes
  `[CRASH]`. Le fichier n'est **pas** écrit dans ce cas, pour ne pas toucher la carte SD du propriétaire. Un vrai crash, lui,
  l'écrit.
- Point 5 (stubs « sûrs ») : sans objet depuis le retrait d'AMY, il n'y a plus de stubs générés.
