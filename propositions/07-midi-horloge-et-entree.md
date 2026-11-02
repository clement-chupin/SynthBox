# 07 — MIDI complet : horloge in/out, notes entrantes, CC

**Statut** : en grande partie faite (2026-11-01 : notes entrantes et horloge in/out ; restent le MIDI learn, le canal d'entrée réglable et le TRS) · **Priorité** : moyenne · **Effort** : M

## Constat

- `src/midi_usb.*` : envoi de NoteOn/Off, CC, PitchBend et drums sur des canaux fixes (1 synthé,
  2 basse, 10 batterie).
- **Réception** : la seule lecture (`midiReadPacket` dans `loop()`) n'est active qu'en `MODE_MIDI`
  et ne sert qu'à **allumer les LEDs** (protocole LaunchPad). Les notes entrantes ne jouent rien.
- **Pas d'horloge MIDI** (0xF8, Start 0xFA, Stop 0xFC, Continue 0xFB) ni en entrée ni en sortie :
  impossible de synchroniser la groovebox avec un DAW ou une autre machine. C'est le standard
  attendu sur ce type d'instrument.
- Seul l'USB-MIDI existe : pas de MIDI DIN/TRS.

## Fait (2026-11-01)

- **Notes entrantes** (tous canaux) : jouées par le moteur du mode courant avec leur hauteur et leur vélocité
  (`midiInMessage()`, `main.cpp`) ; pitch bend ±2 demi-tons sur SYNTH_CH ; All Notes Off ; relâchées au
  changement de mode. Test `19_midi_in`.
- **Horloge entrante** : tempo mesuré (`bpmF()`), Start / Continue / Stop sur le transport du mode
  (`seqTransportToggle()`, partagé avec B1). Les séquenceurs en doubles croches (DRUM2/SYSEQ/303S/SS2/GEST,
  X0X, DR2, GROOVE, EUCLI, rythmique d'OMNI ; BREAK à la croche) avancent d'un pas tous les 6 tops reçus :
  comptés, pas chronométrés, donc sans dérive. Les autres cadences suivent le tempo mesuré. Test
  `20_midi_clock` (64 noires à 128 BPM : exactement 256 pas).
- **Horloge sortante** : 24 tops par noire quand l'ordinateur n'en envoie pas, depuis une tâche de 1 ms sur
  le cœur 0 (mesuré sur la carte : un top toutes les 62,5 ms ± 1 ms) ; Start / Stop quand B1 lance ou arrête
  un séquenceur.

## Proposition (d'origine)

### Horloge
- **Sortie** : depuis l'horloge maître des séquenceurs (BPM global, P3), émettre 24 PPQN plus
  Start/Stop sur play/stop. L'émettre depuis la tâche qui cadence les séquenceurs, pas depuis
  `loop()`, pour limiter la gigue.
- **Entrée** : mode « horloge externe » (réglage global). Mesurer la période des 0xF8 avec un
  lissage (moyenne glissante sur 24 ticks), en déduire le BPM affiché, et faire avancer les
  séquenceurs sur les ticks reçus (pas sur une estimation). Gérer Start/Stop/Continue et le
  Song Position Pointer.
- Prérequis : une **source d'horloge unique** partagée par tous les séquenceurs (voir **09**).

### Notes et CC entrants
- En dehors de MODE_MIDI, router les NoteOn/Off reçus vers le mode courant comme un appui de touche
  virtuel. Tous les modes synthé deviennent jouables depuis un clavier externe.
- Canal d'entrée configurable (omni par défaut).
- **MIDI learn** : appui long sur un potard puis bouger un CC externe, ce qui associe le CC au
  potard. Stocké avec les réglages (proposition **03**).

### Matériel (optionnel)
- MIDI TRS type A sur une UART libre (optocoupleur 6N138 en entrée), pour fonctionner sans
  ordinateur. À voir dans `structure/HARDWARE.md` selon les broches libres.

## Critère de « fait »

- Synchro avec un DAW (Bitwig/Ableton/Reaper) : pas de dérive sur 5 minutes à 120 BPM.
- Un clavier USB-MIDI branché sur l'hôte (Android/PC) joue MODE_SYNTH dans le simulateur, puis sur
  la carte.

## Risques

- La carte est un **device** USB et ne peut pas recevoir directement un clavier USB (il faudrait
  l'USB host). En USB, l'entrée MIDI vient donc d'un ordinateur. D'où l'intérêt du TRS.
- La gigue de l'horloge envoyée si la tâche est préemptée : priorité élevée nécessaire.
