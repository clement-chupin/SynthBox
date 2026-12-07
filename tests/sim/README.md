# Tests automatiques du simulateur

`grvep_sim --test script.txt` exécute le **vrai code du firmware** (`setup()`/`loop()`) sans
fenêtre ni carte son, avec une **horloge virtuelle** : `wait 500` rend 500 ms d'audio, et tous
les ticks basés sur `millis()` (séquenceurs, modulations 10 ms, écran) tombent de façon
déterministe, bien plus vite qu'en temps réel (la suite complète prend quelques secondes).

Le son est rendu par `audioEngineRenderBlock()`, **la fonction même que la sortie audio appelle
pour chaque bloc** (`src/audio_out_esp32.cpp` sur la carte, `simulator/audio_out_miniaudio.c`
ailleurs). Les tests vérifient donc le résultat sonore réel ; ils ont accompagné tout le retrait
d'AMY (propositions 02/04) et serviront de filet pour le DSP maison.

## Lancer

```bash
tests/run_sim_tests.sh              # compile le simulateur puis lance tous les scripts
tests/run_sim_tests.sh --no-build   # sans recompiler
tests/run_sim_tests.sh 03           # seulement les scripts dont le nom contient « 03 »
./simulator/build/grvep_sim --test tests/sim/03_fx_ordre.txt   # un script, sortie complète
```

**Le nouveau synthé (HWV2, 20 touches, depuis le 29/11/2026)** : `tests/run_sim_tests.sh --hwv2` compile le simulateur HWV2
(`simulator/build_hwv2/`) et lance `tests/sim/*.txt`, puis `tests/sim_hwv2/*.txt`, avec les verbes propres à cette carte :
`hwpad R C`, `hwfn N`, `hwbtn`, `knob VOL|K1..K4|R1..R3 POS`, `enc A|B N`, `encpush`, `gridkey`, `chainled`, `screen save|check|ppm`.
Ses mesures : `page`, `caught1..7` (un potard a rattrapé sa valeur), `filtcut` / `filttyp` (R1), `revlvl` (R2), `dlylvl` (R3), `gvol`,
`octave`. Un écran qui diffère sur le HWV2 par construction (le menu en couleur, la batterie) a sa référence dans `golden/hwv2/NOM`,
lue en premier par le runner HWV2. `sim_hwv2/01` couvre F1-F4 = B1-B4 et les accès rapides, `04` l'écran et le mode INPUT, `05` les notes en quartes.

Code de sortie : 0 si tout passe, 1 si au moins un `expect` échoue, 2 en cas d'erreur de
script. La CI (`.github/workflows/ci.yml`) lance la même chose à chaque push. Chaque lancement
utilise une carte SD temporaire, qui contient les fichiers de `tests/sim/assets/` (`GRVEP_SD_ROOT`) : ton `~/Music` n'est jamais touché.

## Écrire un script

Une commande par ligne, `#` pour les commentaires.

| Commande | Effet |
|---|---|
| `mode NOM` | Ouvre un mode, par son nom à l'écran (`SYNTH`, `NOOB`, `GRV`, `SERUM`...) ou `X0X`, `303S2`. Ferme le menu. |
| `shape NOM` | Forme de SYNTH (`SAW`, `J:PNO`, `WHT`...) |
| `bpm N` | Tempo |
| `key L C down\|up` | Touche ligne `L` (0-3), colonne `C` (0-7), comme sur le clavier : jouée, et donnée au menu ouvert (FX...) comme le fait `loop()` |
| `tap L C [ms]` | Appui, attente (200 ms par défaut), relâchement |
| `pot N V` | Potard 1-7 à la valeur `V` (0-1), injecté comme une vraie rotation d'encodeur |
| `turn N D [MS]` | Potard 1-7 tourné de `D` tours (relatif, ±, sans butée : un encodeur sans fin), d'un coup ou réparti sur `MS` ms (une rotation lente : P6 de STONE/GRANU accélère avec la vitesse) |
| `arenahold KB` | occupe `KB` Ko de la mémoire partagée des moteurs (`g_arena`), comme d'autres instruments chargés ; `0` les rend |
| `sdcd /CHEMIN/` | Ouvre ce dossier dans le navigateur SD partagé (SAMPL, SAMPS...) |
| `fm1inst N` | FM1 : l'instrument `N` (1-based, comme l'écran les numérote ; après 128, les kits) |
| `rackpreset N` | RACK : charge le rack d'usine `N` (1-12, numéroté comme dans la famille PRESET du menu B3) |
| `racktype modular\|fm\|strings` | RACK : le type de synthé (FM = DX7 6 opérateurs, ses 128 patchs ; STRINGS), comme les deux premiers articles de la famille PRESET du menu B3 |
| `rackvoices N` | RACK : le nombre de voix du type courant (Strings : `str_voices`), sans les plafonds de l'interface (mesures) |
| `rackwave N` | RACK : tous les OSC sur l'onde `N` (15 et plus : les modèles MI, Braids puis Plaits ; `OC_FIRST_MI`) |
| `drumstep P S` | Un coup du pad `P` (0-6) de DRUMS au pas `S` (0-15) de son motif |
| `sdgen NOM S [SIL [HZ]]` | Écrit sur la carte de test (`NOM` peut contenir des dossiers, créés au besoin) un WAV mono de `S` secondes : 200 Hz, +50 Hz toutes les 5 s (pour savoir où lit une fenêtre), le volume montant sur chaque tranche de 5 s ; puis `SIL` secondes de silence ; `HZ` sa fréquence d'échantillonnage (44100 par défaut) |
| `sdmp3 NOM S [xing]` | Écrit un MP3 muet (MPEG-1 couche III derrière un tag ID3) de `S` secondes : trames à 128 kb/s, ou (`xing`) à 32 kb/s dont seule la trame Xing donne la durée |
| `sdprobe NOM` | La durée d'un fichier de la carte telle qu'ALEA la lit dans son en-tête (mesure `probesec`) |
| `btn N press\|down\|up` | Bouton B1-B4 |
| `click` | Clic du joystick (appui de 80 ms) |
| `joy X Y` | Position du joystick, -1..1 (Y : -1 = bas) ; reste en place jusqu'au prochain `joy` |
| `fx NOM on\|off` | Active ou désactive un FX comme dans la grille (FILT, DELAY, REVERB...) |
| `fxparam NOM I V` | Paramètre `I` (0-3) d'un FX |
| `menu open\|close` / `menu tab N` | Menu principal (ouvert sur l'onglet `N`, 0 = RECNT) |
| `wait MS` | Rend `MS` ms d'audio en faisant tourner `loop()` |
| `sleep MS` | Laisse passer `MS` ms de temps réel sans rendre d'audio (conversion d'un sample par la tâche de chargement) |
| `realtime on\|off` | Cale le rendu sur le temps réel : nécessaire dès qu'un sample est lu en streaming depuis la SD |
| `sdlatency US` | Chaque lecture de 4 Ko sur la carte simulée attend US µs (+ un quart), comme la carte SD du board (0 : aucune attente) |
| `keynote L C` | Affiche la note MIDI (et sa fréquence) que joue une touche |
| `measure` | Démarre une nouvelle fenêtre de mesure |
| `expect rms\|peak\|clip\|bright\|hz\|jump\|underruns OP V` | Vérifie la fenêtre de mesure (canal gauche). `OP` : `> >= < <= == !=` |
| `expect mode == NOM` | Mode actif |
| `expect fxorder == A>B` | Ordre de la chaîne FX (`-` = vide) |
| `expect overlay == N` | Overlay affiché (0 = aucun) |
| `expect menu == 0\|1` | Menu principal fermé / ouvert |
| `expect keysloaded OP N` | Touches de SAMPL prêtes à jouer (liste chaque touche chargée et ses erreurs) |
| `expect winstart\|winlen OP S` | Fenêtre éditée d'un long sample, en secondes : celle de STONE, ou la tranche active de GRANU |
| `show [texte]` | Affiche les mesures de la fenêtre, sans verdict (pour calibrer un seuil) |
| `print texte` | Affiche un texte |
| `midi S D1 D2` | Un message MIDI reçu de l'ordinateur (décimal ou `0x..`), ex. `midi 0x90 69 100` |
| `midiclock BPM N` | L'horloge MIDI de l'ordinateur : N noires de 24 tops, en temps virtuel |
| `expect bpm\|playing\|steps\|clkout ...` | Tempo suivi, transport du mode (1/0, -1 : aucun), pas accordés par `seqStepDue()`, tops d'horloge envoyés depuis `measure` |
| `wav start f.wav` / `wav stop` | Enregistre la sortie pour l'écouter |
| `oled save f.pbm` | Capture l'écran OLED (chemin relatif au script) |
| `oled check f.pbm` | Compare l'écran à une image de référence, créée au premier passage (en cas d'écart : `f.pbm.actual.pbm`) |
| `forshape` ... `endfor` | Répète le bloc pour chacune des 35 formes de SYNTH (`$shape` = son nom) |

Les mesures : `hz` est la fréquence fondamentale (passages par zéro, pour un son à une seule note) ; `jump` le plus grand saut de la dérivée (|différence seconde|, un claquement : une sinusoïde de 200 Hz à 3000 en fait ~2, une cassure de la boucle des centaines) ; `underruns` le nombre de fois où une tête de lecture du sampler n'a pas trouvé ses données (un trou) ; `rms` et `peak` en unités 16 bits (pleine échelle 32767) ; `clip` compte les
échantillons à ±32767 ; `bright` vaut RMS(dérivée)/RMS, un indicateur simple des aigus (plus
c'est haut, plus c'est brillant). En fin de script, le banc affiche aussi le **coût
rendu + `loop()` en % du temps réel** sur PC : un indicateur relatif pour suivre l'effet d'une
optimisation DSP, pas une mesure ESP32.

## Scripts actuels

| Script | Vérifie |
|---|---|
| `01_modes_entree` | Chaque mode du menu s'ouvre sans planter ; silence au repos |
| `02_synth_formes` | Les 35 formes sonnent, un accord ne sature pas, le relâchement ramène au silence |
| `03_fx_ordre` | La chaîne FX suit l'ordre d'activation (DELAY>FILT contre FILT>DELAY) |
| `04_fx_stabilite` | Chaque FX laisse passer le son sans saturer ni exploser |
| `05_modes_fusionnes` | Bascules NOOB/OMNI ↔ ambient et kit X0X 808/909 sans couper le son |
| `06_silence_changement_mode` | Quitter un mode coupe ce qu'il jouait (dont la reverb cachée de NOOB/GEN) |
| `08_choke_hihat` | Un hi-hat fermé coupe l'ouvert (X0X, DRUMS) |
| `09_omni_strum` | Strum d'OMNI au joystick (voix de la façade, ex-AMY) : présent, coupé au changement de mode |
| `10_omni_beat` | Les 4 kits de la boîte à rythme d'OMNI jouent de vrais hi-hats (régression des tables AMY) |
| `11_filtre_live` | Les macros de filtre (MOD2...) agissent, et la sortie du mode rend le filtre de la forme |
| `12_stone` | STONE : justesse (note 69 = hauteur du fichier), relâchement, boucle (fichier `assets/sine440.wav`) |
| `13_granu` | GRANU : hauteur de chaque tranche, sens de lecture, boucle LOP (fichier `assets/asteps.wav`) |
| `14_break` | BREAK : choix du fichier au joystick, le générateur joue puis s'arrête |
| `07_menu_onglets` | Barre d'onglets : 3 visibles, sélection centrée, calée aux bouts (images `golden/`) |
| `25_menu_boutons` | Menu principal : B2-B4 n'agissent pas sur le mode du dessous, B1 ne le ferme pas, navigation B2/B3/B4, onglets bloqués aux bords ; le 1er élément de SEQNC, DRUMS, ouvre TRIBE (2026-11-25) |
| `26_menu_croix_potards` | Menu principal : la croix allumée sur les touches et les potards P2/P3 |
| `27_long_sample_nav` | Un sample de 60 s (`sdgen`) dans STONE et GRANU : fenêtre réglée en temps (P4-P7), voyage au joystick X, vue zoomée (images `golden/`), une note tenue qui suit la fenêtre, P6 qui accélère |
| `28_volume_303` | Le volume P1 d'un mode 303 ne baisse que la 303, pas les drums qui jouent avec elle |
| `30_fm1` | FM1 : les 128 instruments (Felucca, Baud Girl, GrvEP) sonnent (note, accord) sans saturer et se taisent ; les 4 motifs de 16 pas (B3 enregistre, B2 joue / arrête, B2 + B3 ou JY bas tenu efface, JX en change) ; les écrans (`golden/`) |
| `31_patterns` | DRUMS / 303S / SYNS : les 4 motifs d'usine harmonisés jouent, B4 court = le suivant, B4 tenu = effacé, un effacement / une modification gardés d'un motif à l'autre |
| `32_fm1_kits` | FM1 : les kits (DRUM / FX générés, un dossier de la carte SD), une touche = un son, le motif les enregistre ; l'écran (`golden/`) |
| `36_drums_joy_octave` | DRUMS : un pad au-dessus de 0 dB (+8 dB), le joystick (pattern, effacer avec « OK / ANNULER ») ; FM1 : l'octave transpose une séquence enregistrée ; la fenêtre (`golden/`) |
| `35_samples_dossier` | SAMPL : un dossier de 32 samples assigné d'un coup (automap) se charge en entier et chaque touche joue, avec le tas des pads de la carte (768 KB) |
| `34_fm1_bank` | FM1 : sur un kit, B4 ouvre les dossiers de la carte SD (JY, clic, B4 choisit, B3 annule) ; le dossier pris joue ses fichiers, un sous-dossier aussi ; l'écran (`golden/`) |
| `33_groove_eucli` | EUCLI (seul au menu, sur le séquenceur de GROOVE) : les anneaux par défaut sonnent dès Play, P4 change la densité, B1 arrête, rentrer depuis un autre mode repart à l'arrêt ; l'écran (`golden/`) |
| `29_rack_presets` | Les 12 racks d'usine de RACK se chargent, sonnent (note, accord) sans saturer et se taisent ; les gros racks enchaînés, aussi quand la mémoire partagée est occupée ailleurs (`arenahold`) ; l'écran de la famille PRESET (`golden/`) |
| `39_master` | MASTER (le mixeur) : P3 baisse DRUMS de 12 dB (un quart) sans toucher au tempo, une colonne de touches le coupe, B4 le remet à 0 dB, B1 lance les séquenceurs ; P6 baisse FM1, aussi une fois revenu dans FM1 ; le clic ouvre le mode de la piste choisie (FM1, DRUMS) et y revient ; la piste DRUMS est TRIBE (son motif 8 → 1 → 8, à la fin de la mesure) ; l'écran (`golden/`) |
| `40_rack_delay_queue` | RACK : un delay à long retour (ACID, ~700 ms, 90 %) sonne au-delà de 4 s après la note et finit par s'éteindre (le moteur du rack est rendu tant que sa sortie n'est pas silencieuse) |
| `41_303s_p2_entree` | 303S : à l'entrée du mode, le son suit P2 (la valeur que l'écran dessine), plus de retour forcé à P2 = 0 |
| `42_drive_attaque` | DRIVE allumé pendant un accord : pas de bouffée à l'activation (son compensateur de niveau part du bon rapport) |
| `43_fm1_slide_paire` | FM1, son à glisse (ACID 303) : une glissade ne vaut que pour une note (A glisse sur B, C est une nouvelle attaque, D glisse depuis C) |
| `44_sample_boucle` | Une portion bouclée loin dans un long fichier (STONE LOOP, GRANU LOP à l'endroit et à l'envers) : démarre tout de suite (repères en mémoire) et tourne sans claquement (fondu de 10 ms, `jump`) |
| `45_boutons_homogenes` | Le schéma de boutons commun (B1 play, B2 rec, B3 FX, B4 pattern ; B1 tenu = menu) : dans FM1, B3 tenu montre le punch sans ouvrir le menu, le joystick seul fait un pitch bend, B4 tenu + joystick change de pattern sans l'action de B4 ; la vue PAD de SAMPS se parcourt au joystick seul |
| `46_samps_flux` | SAMPS : un fichier posé sur un pad (vue FICHIERS), puis dans la vue des PAS la rangée du bas choisit ce pad sans l'écraser, les touches du haut le posent sur 4 pas, B1 les joue ; un pad vide posé sur les pas reste muet |
| `47_stone_portion_live` | STONE : une note tenue pendant que la portion bouge (petits et grands déplacements, carte lente `sdlatency`) : ni trou (`underruns`) ni claquement (`jump`), la note relancée sonne tout de suite |
| `48_samps_simultanes` | SAMPS : SAMPL garde 32 samples, puis les 8 pads de SAMPS sur les mêmes pas, carte lente : aucun départ sans ses données (`underruns`), le début d'un sample sans tête en mémoire attend sa lecture au lieu d'être perdu |
| `49_volume_modes` | P1 règle la piste du mode (DRUMS, FM1...) : la batterie baissée dans DRUMS garde son niveau dans FM1, P1 dans FM1 ne la touche pas, de retour dans DRUMS toujours -12 dB |
| `50_samps_pads` | SAMPS comme DRUMS : P4 l'octave, P6 -12 dB, P5 court ; la 2e rangée fait entendre l'altération ; REV commence fort (le fichier en rampe), et part de la fin du son d'un fichier qui finit en silence ; RND change la hauteur à chaque coup, 50% en joue une partie (comparé aux mêmes pas en NRM) ; P1 = le volume de la piste dans son bandeau ; les écrans (`golden/samps_rev.pbm`, `samps_p1.pbm`) |
| `51_drums_alter_chaine` | DRUMS : la 2e rangée affiche l'altération en grand et la fait entendre (RND, DBL) ; la rangée du bas revient à NRM ; B4 tenu + JY haut = la lecture en CHAINE (1 vide sauté, 2 -> 5 puis 2), le même geste la coupe ; les écrans (`golden/drums_alt_dbl.pbm`, `drums_alt_nrm.pbm`, `drums_chaine.pbm`) ; la mesure `drumpat` (le motif de DRUMS) |
| `52_alea` | ALEA : la durée lue dans l'en-tête (WAV, MP3 constant, MP3 VBR avec Xing, derrière un tag ID3 : `sdmp3`, `sdprobe` / `probesec`) ; à l'entrée les 8 pads se remplissent sans jouer, jamais un son de plus de 5 s (ni le fichier de 7 s, ni celui de 20 s) ; la 2e rangée tire un son court au hasard au relâchement (joué dès qu'il est prêt) ; tenue + JX gauche / droite, elle parcourt les sons d'avant du pad sans rien tirer (l'historique) ; les 8 pads tirés sans jamais le fichier de 20 s, les 16 pas sur les rangées 3-4, le motif 2 vide (B4 tenu + JX) ; l'écran `golden/alea_kit.pbm` ; les mesures `alealoaded`, `aleamaxms`, `aleahist` |
| `53_tribe` | TRIBE : le motif 1 d'usine joue ; B4 tenu + partie = le motif (tout de suite à l'arrêt, à la fin de la mesure en lecture) ; mute ; dernier pas d'une partie ; effacement en direct (B2 tenu + partie tenue, les pas au-delà du dernier gardés) ; roll (partie tenue), écrit avec REC ; motion sequence (P6 enregistré par pas avec REC) et son effacement (B4 + JY haut) ; l'écran `golden/tribe.pbm` ; les mesures `tribepat`, `tribelast`, `tribesteps`, `tribemot` |
| `54_alea_deux_pads` | ALEA après les 32 touches de SAMPL chargées : ses 8 pads gardent leur début en mémoire (`aleaheads`, la réserve `kAleaHeadSpare`), deux pads ensemble puis décalés jouent sans underrun ni saturation, la carte aussi lente que la vraie ; SAMPL garde ses 32 touches ; ses fichiers à 96 kHz sont convertis à 48 kHz et jouent à la bonne hauteur (200 Hz) |
| `55_alea_remplissage` | ALEA sur une carte de longs morceaux avec un seul petit dossier de sons courts : les 8 pads ont un son à l'entrée (l'ancien tirage, 16 essais, en laissait 6 vides) |
| `58_alea_variete` | ALEA sur une carte de plusieurs dossiers de sons courts : les 8 pads ont des sons tous différents (`aleadup` 0) venus d'au moins 5 dossiers (`aleadirs`) ; avant, un essai sur deux repartait du dossier du premier son trouvé |
| `59_alea_flux` | ALEA, 8 pads aux sons de 3 s tous séquencés sur une carte aussi lente que la vraie : au plus 3 sons lus depuis la carte sonnent ensemble (`aleastreams`), sans clic (`jump`) |
| `60_pas_reglages` | Les réglages d'un pas : ALEA (pas tenu + P4-P6 : `alealockpitch`, `alealockvol` ; muet sans toucher au pad) et DRUMS (pas tenu + P4-P6 : `drumpit1`, `drumdec1`, `drumvel1` ; + 2e rangée : `drummod1`) ; un pas allumé pressé / relâché sans réglage s'éteint ; DRUMS : un pas réglé est blanc (`keyled 3 7 white`) |
| `61_flux_relance` | ALEA, 8 sons de 4 s relancés un pas sur deux (`aleaset`) : une voix relancée sur le même son garde les blocs de son anneau, `smpreads` < 1000 en 10 s (1517 avant), aucun manque |
| `62_modes_fichiers` | Les modes sortis de `main.cpp` dans `src/modes/` (proposition 05) : LIFE (joue, pause B1, une cellule semée, la règle P5, reprise), LANIM (animation suivante, touche), DIAG, BATT dessinent comme avant (images faites avec le code d'avant le déplacement) |
| `63_rack_fm_strings` | RACK, types de synthé (proposition 08) : FM (DX7, patch 1 puis P4 = patch 39) et STRINGS (accord de 4) au niveau du rack modulaire, sans saturation, silence au relâchement ; retour au MODULAR à l'identique (`racktype`) |
| `64_rack_joystick_seul` | RACK : le joystick seul déplace le curseur (lignes, puis le long de la ligne 1) ; B4 tenu + joystick aussi, sans ouvrir le menu au relâchement |
| `65_punch_combine` | FX Punch : plusieurs cases à la fois. LOOP 1/8 + REVERSE + HALFSPD (vitesse -0,5), un STUTTER par-dessus raccourcit la boucle et la rend ; sans boucle, la lecture en direct ; TAPESTOP sur une boucle ; deux filtres (HP par-dessus LP, puis LP revient) ; LOOP 1/8 + BITCRUSH : la boucle sort écrasée à 8 bits (2026-11-26). Mesures `punchmode`, `punchrate`, `punchloopms`, `filttype`, `fine` (la part d'échantillons dont les 8 bits bas ne sont pas nuls) |
| `69_drums_fx_joystick` | DRUMS / TRIBE : KK1 SN1 CHH OHH puis les 4 drums FX (ZAP SWP BLP RIS) sonnent sans saturer ; le joystick seul joue la drum choisie en rafale (JX la hauteur, JY la cadence : 1/4 ... 1/32), pas avec un bouton tenu. Mesures `drumjoyhits`, `drumjoysemi`, `drumjoydiv` |
| `70_motifs_longs` | Motifs longs : FM1 x2 jusqu'à 64 (copie), /2 puis x2 (la suite cachée revient), la position au-delà de 16 et la page qui suit, les pages à la main, le changement en lecture à la fin de la mesure depuis le pas 1, REC pas à pas en page 2 (la note sonne à la 2e mesure), le joystick seul de FM1 (JX le curseur pas à pas, répété, qui boucle ; JY les motifs ; REC à l'arrêt : une note au curseur, la même note l'enlève ; une note tenue : le son ; mesure `fm1cursor`) ; DRUMS x2 (32), annulé / rétabli, /2, le dernier pas 17 sur la page 2 ; l'écran (`golden/`) |
| `71_fm2` | FM2 : le mode FM1 sur une 2e piste (son instrument, ses motifs : le 2 une mélodie), joué avec FM1 sur l'horloge commune ; FM2 derrière FM1 ; les deux ensemble ; dans MASTER, FM2 muet puis FM1 muet ; le clic sur la ligne FM2 ouvre FM2 |
| `74_drums_alterations` | DRUMS : la 2e rangée arme 50% / RND / DBL (golden), les pas posés la portent, la lecture (DBL, sans saturer), un pas tenu + la 2e rangée change la sienne, la 1re rangée revient aux pas normaux, le muet (B4 tenu + 2e rangée). Mesures `tribealts`, `tribearm`, `tribemute` |
| `73_parametres` | PARAMETRES : le BPM au joystick (un pas, tenu) et à P4, B4 l'usine, le volume (B2 l'applique), la qualité, l'interface ; l'enregistrement après 0,8 s et la relecture comme au démarrage (`settings reload`) ; l'interface JEU : la carte (golden), les déplacements vers les îles, le village (golden), ses maisons, le retour à la carte, un mode ouvert ; `ui classic`. Mesures `parsel`, `parbpm`, `parvol`, `parqual`, `parui`, `parsave`, `pargvol`, `menutab`, `menuitem`. Simulateur seulement (sur la carte, il écrirait les réglages du propriétaire) |
| `72_siren` | SIREN : un pad tenu (niveau), les échos après le relâchement puis le silence, deux pads à la fois, le joystick (la hauteur monte), le motif 2 en lecture, un pas posé, la page DUB (golden), le feedback au maximum sans saturer. Mesures `sirenvoices`, `sirenpat`, `sirensteps`, `sirenpage`, `sirenpad`, `sirenrec` |
| `68_potards_relatifs` | Les potards sont relatifs : le pitch / volume / decay d'une pad de DRUMS bougent depuis ses valeurs à elle (kick à -5 puis le clap : le clap part de 85, pas de -5). Mesures `drumpadpitch`, `drumpaddecay`, `drumpadvol`, `drumpad` |
| `67_tribe_xy` | TRIBE : B3 tenu + le joystick pilote le dernier FX allumé (FILT : Cut en X, Res en Y, retour au centre, butée 8 kHz / 2,0), le clic fige (HOLD) et relâche, un bouton tenu garde la navigation, sans FX le clic ouvre le menu ; pas de saturation aux butées (FILT, DELAY). Mesures `tribexya`, `tribexyb`, `tribexyhold` |
| `66_tribe_live` | TRIBE : un pas tenu + P4 / P6 (son réglage à lui), un pas allumé relâché sans tourner s'éteint ; annuler / rétablir (B2 + joystick gauche) sans armer REC ; les effets de séquence (REV, X2, /2, IMPR, OFF) ; l'aide à l'écran (rien, un pas, B2, B4 tenus). Mesures `tribedelta`, `tribesubrate`, `tribeheld`, `triberec` |
| `56_lfo_dejavu` | La forme « Déjà vu » des LFO des effets : la plupart des 56 valeurs répètent celle d'un tour plus tôt, pas toutes (la boucle dérive) ; la mesure `djvurepeat` |
| `57_trig` | TRIG : le motif 1 d'usine joue ; B4 tenu + partie = le motif 5 vide ; un pas tenu + P7 = la condition 1:2 (2 frappes en 4 mesures) ; P2 = le groove SW66 (le 16e impair 42 ms plus tard) ; un pas allumé pressé / relâché s'éteint ; un lock de niveau à 0 rend le pas muet, pas la partie ; l'écran `golden/trig.pbm` ; les mesures `trighits`, `trigcond`, `trigoff`, `trigsteps`, `trigpat` |

Pour calibrer un nouveau test : écrire le scénario avec `show`, lancer le script seul, puis
remplacer les `show` par des `expect` avec une marge raisonnable par rapport aux valeurs vues.

## Limites

- Tout tourne sur PC : la vitesse, la RAM et le comportement du DSP en virgule fixe sur ESP32
  ne sont pas couverts. Le budget RAM est vérifié à part (`tools/check_ram_budget.py`), et le
  test sur carte reste nécessaire.
- Pas de carte SD réelle : les modes à samples (SAMPL, STONE, DJ...) ne sont testés qu'à
  l'ouverture.
- Les tâches annexes (affichage, LEDs, chargement de samples) tournent dans de vrais threads :
  ce qui en dépend n'est pas strictement déterministe.

## Sur la carte

`~/.platformio/penv/bin/python tools/hw_test.py tests/sim/X.txt` joue le même script sur la vraie carte par le port
série, **sortie coupée** dès la première commande (`src/hw_test.cpp`, `-DGRVEP_HW_TEST`). `wait` y est du temps réel ;
`sdgen`, `wav`, `realtime`... sont ignorés (la carte SD du propriétaire n'est jamais écrite). En plus : `ls CHEMIN`,
`sdbench CHEMIN` (le coût d'une lecture de 4 Ko sur la carte), et les mesures `heap`, `heapblk`, `heapmin`, `psram`,
`psramblk`, `psrammin`, `load`. Des deux côtés : `aleaset PAD CHEMIN` (un fichier donné sur un pad d'ALEA, un kit
reproductible au lieu d'un tirage), la mesure `smpreads` (les lectures de la carte depuis `measure`), et `keyled L C white`
/ `color` (la LED blanche, ou d'une couleur).

