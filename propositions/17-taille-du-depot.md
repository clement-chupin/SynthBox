# 17 — Taille du dépôt : `old_project/`, binaires, `lib/`

**Statut** : idée · **Priorité** : basse · **Effort** : S

## Constat (mesuré par `du -sh` le 2026-10-29)

| Chemin | Taille | Remarque |
|---|---|---|
| `old_project/` | ~187 Mo | Ancien GrvEP entier, déplacé là par le commit `70da6a0`. Reste accessible dans l'historique git. |
| `lib/` | ~100 Mo | AMY (avec ses tables PCM), U8g2, etc. |
| `releases/` | ~62 Mo | Binaires anciens, commités. |
| `docs/` | ~1,7 Mo | Build WASM commité. |

Chaque clone télécharge tout cela, et le sous-dossier `old_project/` pollue aussi les recherches
(`grep`, IDE) avec des doublons de symboles (deux `main.cpp`, deux `audio_engine.cpp`).

## Proposition

1. **`old_project/`** : le supprimer de l'arbre courant. Il reste consultable via
   `git show 70da6a0^:<chemin>` ou un tag `grvep-original` posé avant suppression. Si une copie de
   travail reste utile, en faire une branche dédiée.
2. **`releases/`** : supprimer de l'arbre, publier via GitHub Releases (proposition **16**).
3. **Binaires futurs** : `.gitignore` pour `*.apk`, `*.exe`, `*.wasm` hors chemins autorisés, ou
   Git LFS si certains doivent rester versionnés (samples de démo, par ex.).
4. **Historique** : la purge de l'historique (`git filter-repo`) réduirait vraiment la taille du
   clone, mais **réécrit l'historique** (force-push, clones existants à refaire). C'est à décider
   explicitement avec le propriétaire et l'ami, et ce n'est pas indispensable.
5. **`lib/`** : après la proposition **02** (retrait d'AMY), la majeure partie disparaît d'elle-même.
6. Exclure `old_project/` de la recherche de l'IDE (`.vscode/settings.json`
   `search.exclude`) en attendant.

## Risques

- Supprimer `old_project/` alors qu'un outil ou un script y fait référence : faire un
  `grep -rn old_project` avant.
