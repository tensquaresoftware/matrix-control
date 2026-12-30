# Matrix-Control — inventaire des fonctionnalités

Inventaire établi à partir du code, du manuel utilisateur et de la documentation du dépôt **Matrix-Control** (état `main` au 30 décembre 2026, version produit **1.0.0**, plus quelques commits post-tag sans changement produit documenté dans le changelog).

Objectif : lister de façon quasi exhaustive ce que le logiciel **fait réellement**, y compris les comportements qui ne se voient pas à l’écran. Les noms de produit restent en anglais (`PATCH MUTATOR`, `TRACK GENERATOR`, etc.).

---

## Résumé

Listes par thèmes. Une ligne courte par fonctionnalité. Le détail est dans les sections numérotées qui suivent.

### Rôle du logiciel

- **Éditeur MIDI** — télécommande pour Oberheim Matrix-1000, Matrix-6 et Matrix-6R.
- **Instrument virtuel** — envoie notes, CC et pitch bend vers le synthé, en live ou depuis un DAW.
- **Pas de synthèse interne** — le timbre vient toujours de la machine.
- **Standalone et plugin** — application autonome, ou instrument AU / VST3 dans un DAW.
- **Plusieurs instances** — une instance par synthé, chacune avec sa paire de ports MIDI.

### Interface

- **Trois bandeaux** — HEADER, BODY (édition + modulation + manager + Master), FOOTER.
- **Verrouillage d’édition** — corps grisé tant qu’aucun Matrix compatible n’est détecté.
- **Menu logo** — `UI SCALE`, `SKIN`, `SETTINGS…`, `ABOUT…`.
- **Undo / Redo** — jusqu’à 100 gestes d’édition, depuis le HEADER.
- **LEDs MIDI** — `FROM SYNTH`, `TO SYNTH`, `FROM KEYBOARD`.
- **PANIC** — coupe les notes coincées ; passe en rouge si la file MIDI sature.
- **INPUT GAIN** — gain d’écoute Standalone, de −∞ / −70 dB à +12 dB, avec indicateur de crête.
- **Messages footer** — `INFO`, `WARNING`, `ERROR`, avec croix et effacement auto des INFO.
- **Aide HELP** — texte contextuel au survol ou au focus clavier.
- **Badge DEVICE** — modèle détecté, `SEARCHING…`, `NOT CONNECTED` ou `UNKNOWN`.
- **UI Scale** — 50 % à 200 %, interface recalculée, sans zoom flou.
- **21 skins** — 6 skins de base + 15 teintes `TONES`.
- **Raccourcis clavier** — SETTINGS, échelle, skins, Undo / Redo, Échap.
- **Gestes des contrôles** — glisser, flèches, saisie, valeur par défaut, focus clavier.

### Connexion MIDI

- **Trois ports** — `SYNTH FROM`, `SYNTH TO`, `KEYBOARD FROM` (ou `HOST` en plugin).
- **Ports mémorisés** — un port absent revient visuellement à « aucun », sans oublier le choix.
- **Device Inquiry** — demande d’identité dès que les deux ports synthé sont ouverts.
- **Repli Matrix-6/6R** — si l’Inquiry est ignorée, identité par dump Master.
- **Badge Matrix-6** — Matrix-6 et Matrix-6R ne sont pas distingués à l’écran.
- **Machine non prise en charge** — édition verrouillée, message d’explication.
- **Perte de présence** — reverrouillage si la machine détectée ne répond plus.
- **PRESENCE CHECK** — une fois, ou toutes les 5 / 15 / 30 secondes.
- **Reconnexion USB** — fermeture / réouverture des ports, jusqu’à 4 tentatives.
- **Ports distincts** — en Standalone, `SYNTH FROM` et `KEYBOARD FROM` ne peuvent pas être le même port.
- **EPROM TYPE** — `FACTORY`, `GLIGLI`, `TAUNTEK`, `UNTERGEEK`, `UNKNOWN` ; suggestion après Inquiry.
- **Différences 1000 / 6-6R** — banques et Master sur Matrix-1000 ; 100 patches et Master grisé sur 6/6R.

### Jeu live

- **Filtre instrument** — seules notes, CC et pitch bend sont transmises au synthé.
- **Plugin** — le MIDI du DAW part vers `SYNTH TO`, sans écho vers le DAW.
- **Standalone** — notes depuis `KEYBOARD FROM` ; chemin coupé si aucun clavier n’est choisi.
- **Édition sans armer** — en plugin, les ports synthé restent ouverts même piste non armée.
- **Notes tenues** — registre interne pour n’envoyer que les Note Off utiles au Panic.

### Édition de patch

- **Remote Parameter Edit** — chaque curseur ou menu envoie le paramètre tout de suite.
- **Dump de patch** — chargement, Mutate, collage et INIT envoient un patch complet.
- **STORE** — écrit le patch courant dans l’emplacement mémoire sélectionné.
- **Buffer d’édition Matrix-1000** — écoute d’un fichier, collage, INIT ou variation sans écraser la RAM.
- **Écriture directe Matrix-6/6R** — le même geste écrit tout de suite l’emplacement courant.
- **Modules PATCH EDIT** — DCO 1/2, VCF/VCA, FM/TRACK, Ramp/Portamento, ENV 1–3, LFO 1–2.
- **I / C / P** — initialiser, copier, coller un module (ou la matrice).
- **Afficheurs d’enveloppe** — trois courbes DADSR dessinables à la souris.
- **Track Generator** — courbe à cinq points, redessinable à la souris.
- **PATCH NAME** — nom de 8 caractères, avec règles INIT, ROM et noms matériels.
- **Garde-fous Unison** — `STRIG` et `LEGATO PORTA` limités au mode Unison.
- **Badge M** — le Master Unison prime sur le mode clavier du patch.
- **Listes maison** — menus de patch en colonnes, parcourables aux flèches.

### Matrice de modulation

- **10 bus** — source, intensité, destination, plus `I` par bus.
- **I / C / P matrice** — init de toute la matrice ; copier / coller les 10 bus.
- **Réordonner** — glisser le numéro `#` ; les contenus bougent, les numéros restent.
- **Envoi regroupé** — pendant un glissement, les mises à jour d’un bus sont groupées (~40 ms).

### Patches et banques

- **Deux sources** — `INTERNAL PATCHES` (synthé) et `COMPUTER PATCHES` (disque), un seul focus.
- **Navigation** — `<` / `>`, double-clic sur le numéro, rechargement par clic sur le titre.
- **INIT / COPY / PASTE / STORE** — gestion du patch mémoire ; ROM 2–9 en lecture seule.
- **OPEN / SAVE / SAVE AS** — lecture `.syx` et `.m1kp` ; écriture toujours en `.syx`.
- **Noms de fichiers** — garder le nom SysEx, prendre le nom de fichier, ou demander.
- **BANK UTILITY** — banques 0–9, copie / collage de banque, IMPORT / EXPORT des 100 patches.
- **Progression** — barre et `CANCEL` pendant un transfert de banque ; autres transferts refusés.
- **Glisser-déposer** — dépôt d’un patch ou d’un Master sur la fenêtre pour le charger.
- **Set Bank** — changement de banque Matrix-1000 avant le Program Change.

### File MIDI et priorités

- **File unique** — jeu et édition partagent une file, vidée par un fil MIDI dédié.
- **Priorité live** — notes, CC et pitch bend partent avant tout SysEx.
- **Jeu pendant un délai** — les notes continuent de partir même si un SysEx attend son tour.
- **PANIC en tête** — le Panic passe avant le reste de la file temps réel.
- **Délai SysEx** — silence après chaque SysEx, selon machine et EPROM (5 à 20 ms).
- **Anti-rafale** — menus ~150 ms, navigation ~300 ms, Master regroupé ~150 ms.
- **Trois fils** — audio, MIDI et interface, pour que le jeu ne bloque pas.
- **Anti-flood Panic** — pas de 16 × 128 Note Off ; un Panic de trop est ignoré si la file est pleine.
- **Alerte de saturation** — message footer et `PANIC` rouge si la file temps réel s’engorge.
- **Dumps asynchrones** — lectures de patch / Master sans figer la fenêtre ; échec propre à 2 s.
- **Dumps validés** — enveloppe, fabricant, longueur et somme de contrôle ; un dump invalide est rejeté.
- **Dumps non demandés** — un SysEx arrivé tout seul ne met pas l’écran à jour.
- **Portes d’envoi** — pas d’édition SysEx tant que la machine n’est pas reconnue ; Inquiry autorisée.
- **Master auto** — sur Matrix-1000, le Master est relu à la détection, pas à chaque présence.
- **Resynchro muette** — après un chargement, l’écran évite de renvoyer ce qui vient d’être lu.

### Audio

- **Plugin silencieux** — pas d’entrée audio ; le son du synthé arrive sur une piste séparée.
- **HARDWARE LATENCY** — 0 à 200 ms, annoncée au DAW pour aligner le retour audio.
- **AUDIO FROM** — écoute Standalone du retour synthé, mono ou stéréo.
- **NO INPUT** — coupe l’écoute logicielle si le monitoring de l’interface est déjà actif.
- **Pilotes** — CoreAudio, WASAPI / ASIO, JACK / ALSA / PipeWire.
- **PLAY TEST TONE** — court signal de test vers les enceintes.
- **Sécurité de scène** — premier lancement sans entrée audio, pour éviter un larsen.
- **Interface absente** — aucune autre interface n’est ouverte à la place ; le choix revient si elle revient.
- **Profils audio** — jusqu’à 20 profils mémorisés par interface.
- **Réalignement canal** — mono Matrix-1000 / stéréo Matrix-6/6R si `AUDIO FROM` est déjà choisi.

### MASTER EDIT

- **Matrix-1000 seulement** — colonne active ; contenu masqué sur Matrix-6/6R déverrouillé.
- **MIDI / VIBRATO / MISC** — canal, écho, contrôleurs, vibrato, accord, unison, protect, lock.
- **Master complet** — chaque changement renvoie tout le dump Master.
- **UNISON DETUNE** — CC 94, seulement avec EPROM optimisée.
- **LOAD / SAVE AS / INIT** — utilitaires Master dans SETTINGS.
- **Groupes** — non éditables à l’écran ; chargement `.m1km` en Master seul ou Master + Groupes.

### PATCH MUTATOR

- **MODE et PITCH** — `KINDRED` / `DRIFT` / `WARP` / `WILD` et politique de hauteur.
- **Modules ciblés** — interrupteurs `D1`…`MM` ; `MUTATE` grisé si aucun n’est allumé.
- **MUTATE / RETRY** — variation depuis le patch entendu, puis autre tirage sur la même base.
- **HISTORY** — navigation `M00`, `M00-R01`, etc. ; limites 100 mutations et 100 retries.
- **Compare C** — aller-retour variation / départ ; édition verrouillée pendant Compare.
- **D / F / E** — supprimer, vider l’historique, exporter la session en `.syx`.
- **DEFRAG** — compacte la numérotation après des suppressions.
- **Avertissements** — historique plein, mutations non exportées, confirmation de suppression.
- **Garde-fous sonores** — le tirage évite les patches injouables (volume, filtre, mix, etc.).
- **Recette mémorisée** — mode, pitch et modules survivent d’une session à l’autre ; l’historique non.

### Undo, presse-papiers, modifications

- **Annulation par geste** — un glisser, un dessin, un I / P ; pas chaque cran intermédiaire.
- **Patch complet après Undo** — l’écran et le synthé sont resynchronisés, puis silence ~500 ms.
- **Presse-papiers modules** — collage seulement si le type est compatible ; communs seulement entre cousins.
- **Copie de forme** — Alt / Option + `C` sur une enveloppe ne copie que la courbe DADSR.
- **Clignotement C / P** — retour visuel ; Échap vide le presse-papiers.
- **Patch non enregistré** — confirmation STORE / SAVE / DISCARD / CANCEL avant de quitter.

### Fichiers et modèles INIT

- **`.syx`** — format natif Patch et Master, lecture et écriture.
- **`.m1kp` / `.m1km`** — anciens formats Matrix-1000 Editor, lecture seulement.
- **SAVE AS INIT / DELETE** — modèles d’initialisation patch et Master, gérés depuis SETTINGS.
- **Repli d’usine** — valeurs Basic Patch Oberheim si le fichier INIT est absent ou illisible.

### Assistant et SETTINGS

- **GETTING STARTED** — assistant au premier lancement : interface, synthé, clavier, audio.
- **CONFIGURE LATER** — un rappel unique, puis plus d’ouverture automatique.
- **PAGES SETTINGS** — getting started, interface, MIDI, audio, patch, Master, Mutator, support.
- **INFO MESSAGE** — conserver les INFO, ou les effacer après 5 secondes.
- **CONTEXTUAL HELP** — afficher ou masquer l’aide au survol.
- **Politiques d’avertissement** — patch non enregistré, mutations, suppression Mutator.
- **Dernier onglet** — SETTINGS rouvre la page quittée.

### Mémorisation

- **Préférences persistantes** — ports, skin, échelle, SETTINGS, recette Mutator, dossier, audio Standalone.
- **État plugin** — chaque instance DAW garde son propre état dans le projet.
- **Patch non restauré** — à la reconnexion, l’éditeur relit le patch courant du synthé.
- **Historique Mutator volatile** — disparaît à la fermeture, sauf export.

### Aide, diagnostic, DAW

- **ABOUT** — version, date de build, crédits, liens.
- **Journaux** — MIDI et paramètres, seulement si le diagnostic SUPPORT est activé.
- **OPEN LOG FOLDER** — ouvre le dossier à zipper pour un signalement.
- **Paramètres DAW** — patch, matrice et Master publiés pour affichage, automation ou mapping.
- **Compensation de délai** — `HARDWARE LATENCY` convertie en échantillons et annoncée à l’hôte.

### Distribution

- **Archives** — Linux, Windows, macOS Apple Silicon et Intel.
- **Manuels** — PDF utilisateur français et anglais, plus PDF des noms d’usine Matrix-1000.
- **Test-Data** — patches et Masters d’exemple, y compris fichiers volontairement invalides.
- **Interface en anglais** — libellés du logiciel en anglais ; manuels FR et EN.
- **Licence** — binaires d’usage libre ; code source PolyForm Noncommercial.

### Outil compagnon

- **Skin Designer** — application interne de conception de skins, hors produit livré aux musiciens.

### Limites actuelles

- **Groupes** — non éditables à l’écran.
- **Split Matrix-6/6R** — n’édite que le patch courant.
- **Master** — Matrix-1000 seulement.
- **Écriture 6/6R** — charger, coller, INIT ou muter écrit l’emplacement courant.
- **Mutator** — plus de curseurs `AMOUNT` / `RANDOM` ; l’intensité suit `MODE`.
- **Undo incomplet** — ne couvre pas le chargement, le STORE, les banques, ni le Mutator.
- **Unlock Bank** — la commande existe dans le code, aucun geste actuel ne l’envoie.
- **Façade** — les éditions faites sur la machine ne sont pas suivies en continu.

---

## 1. Rôle du logiciel

- Matrix-Control est un **éditeur MIDI** pour les synthétiseurs Oberheim **Matrix-1000**, **Matrix-6** et **Matrix-6R**.
- Le logiciel **ne synthétise pas** le son : le timbre vient toujours de la machine. Les mouvements à l’écran partent en MIDI (surtout des messages SysEx) vers le synthé.
- Il sert à la fois de **télécommande d’édition** (lecture / écriture de patches et, sur Matrix-1000, du Master) et d’**instrument virtuel** (notes, contrôleurs continus et pitch bend vers le synthé, pour jouer en live ou depuis un DAW).
- On peut l’utiliser :
  - en **application autonome** (Standalone), sans DAW ;
  - en **plugin** dans un DAW (instrument, pas un simple effet MIDI).
- Formats livrés :
  - **macOS** : AU, VST3, Standalone (Apple Silicon et Intel en téléchargements séparés ; binaires officiels à partir de macOS 11) ;
  - **Windows** : VST3, Standalone ;
  - **Linux** : VST3, Standalone.
- Plusieurs instances peuvent tourner en parallèle : une instance par synthé, chacune avec sa propre paire de ports MIDI.

---

## 2. Ce que l’on voit à l’écran

### 2.1 Fenêtre principale

Trois bandeaux :

- **HEADER** : logo, Undo/Redo, LEDs MIDI, Panic, et en Standalone le gain d’écoute.
- **BODY** : trois colonnes — `PATCH EDIT`, `MATRIX MODULATION` + `PATCH MANAGER`, `MASTER EDIT`.
- **FOOTER** : messages / aide à gauche, badge `DEVICE` à droite.

Tant qu’aucun Matrix compatible n’est détecté, la zone d’édition est **grisée** (voile sur le corps de la fenêtre). C’est volontaire : le logiciel n’envoie pas d’édition tant que la machine n’est pas reconnue. Selon le cas, un bandeau indique `SYNTH NOT CONNECTED` ou `SYNTH NOT RESPONDING`. Une machine Matrix non prise en charge reste verrouillée, sans ce bandeau.

### 2.2 HEADER

- Clic sur le logo `MATRIX-CONTROL` : menu `UI SCALE`, `SKIN`, `SETTINGS…`, `ABOUT…`.
- Double-clic sur le logo : retour de l’échelle à **100 %**.
- Shift + clic sur le logo : ouverture de `SETTINGS…`.
- Boutons `UNDO` / `REDO`.
- LEDs d’activité : `FROM SYNTH`, `TO SYNTH`, `FROM KEYBOARD`. Les mêmes voyants existent dans `SETTINGS…` → `MIDI & DEVICE`.
- Bouton `PANIC` : coupe les notes coincées. Il reste grisé tant qu’aucun port `SYNTH TO` n’est choisi. Il peut passer **en rouge** si la file d’envoi MIDI sature.
- En Standalone seulement : `INPUT GAIN` (silence −∞, puis −70 dB jusqu’à +12 dB, par pas de 1 dB) et indicateur de **crête**. Double-clic pour saisir une valeur ; Cmd/Ctrl + clic remet à 0 dB.

### 2.3 FOOTER

- Messages collants avec gravité : `INFO`, `WARNING`, `ERROR`. Croix pour les retirer.
- Avec `INFO MESSAGE` = `AUTO CLEAR`, un message `INFO` s’efface tout seul au bout de **5 secondes**. L’aide contextuelle met ce compte à rebours en pause. Un `ERROR` ne s’efface pas ainsi.
- Aide contextuelle `HELP` au survol (ou au focus clavier) d’un contrôle ou d’un titre de section.
- Après un message d’action, l’aide reste masquée tant que le pointeur n’a pas vraiment bougé (environ 4 pixels). Un `ERROR` reste visible.
- Au centre : alerte de saturation de file MIDI, avec le texte invitant à cliquer `PANIC`.
- Badge `DEVICE` : modèle détecté (et indice d’EPROM quand la machine le fournit), sinon `NOT CONNECTED` ou `UNKNOWN`. Pendant la recherche : `SEARCHING…`.
- Si une machine de la famille Matrix répond mais n’est **pas** prise en charge, l’édition reste verrouillée et un message l’explique.

### 2.4 Apparence et taille

- **UI Scale** : 50 %, 75 %, 100 %, 125 %, 150 %, 175 %, 200 %. L’interface est **recalculée**, sans agrandissement flou de toute la fenêtre.
- Skins de base (raccourcis 1 à 6) :
  - `BLACK/GREEN`, `BLACK/CHROMA`, `BLACK/MINIMAL`
  - `CREAM/GREEN`, `CREAM/CHROMA`, `CREAM/MINIMAL`
- Famille `TONES` (15 teintes) : Cherry, Coral, Saffron, Ochre, Gold, Olive, Lime, Emerald, Kigee, Petrol, Azur, Marine, Purple, Indigo, Fuchsia. Au total **21** skins. Les `TONES` se choisissent dans le menu (pas via les raccourcis 1–6).
- Skin par défaut : `BLACK/GREEN`.
- Cycle dans la famille : Cmd/Ctrl + flèches. Cycle dans toutes les skins : Cmd/Ctrl + Shift + flèches.
- En Standalone, la fenêtre a une **taille fixe** égale à la taille de dessin × l’échelle. En plugin, la fenêtre du DAW suit cette taille.
- `GETTING STARTED` suit la skin courante.

### 2.5 Raccourcis clavier

| Action | macOS | Windows / Linux |
|---|---|---|
| Ouvrir / ramener SETTINGS | Cmd + , | Ctrl + , |
| UI Scale plus grand / plus petit / 100 % | Cmd + + / − / 0 | Ctrl + + / − / 0 |
| Skins de base | Cmd + 1 … 6 | Ctrl + 1 … 6 |
| Cycle famille / toutes les skins | Cmd + flèches / Cmd + Shift + flèches | équivalent Ctrl |
| Undo / Redo | Cmd + Z / Cmd + Shift + Z | Ctrl + Z / Ctrl + Shift + Z |
| Quitter (Standalone) | Cmd + Q | Alt + F4 (Windows) |
| Fermer SETTINGS, ABOUT, certains dialogues | Échap | Échap |
| Arrêter le clignotement Copy / Paste | Échap (si aucune fenêtre superposée) | Échap |

`UNDO` / `REDO` sont inactifs pendant le mode Compare, pendant la saisie d’un nom ou d’un champ texte, et tant qu’une boîte (About, assistant, confirmation, progression) est ouverte.

Les raccourcis 1–6 acceptent aussi le pavé numérique, et les glyphes AZERTY (`&`, `é`, `"`, `'`, `(`, `§`, `à`) pour que le clavier français fonctionne comme prévu.

### 2.6 Gestes communs sur les contrôles

- Curseur : glisser verticalement ; flèches = 1 pas ; Shift + flèches = 10 pas ; double-clic = saisie directe ; Cmd/Ctrl + clic = valeur par défaut.
- Un clic garde le **focus clavier** sur un curseur ou un menu, pour pouvoir régler ensuite au clavier de l’ordinateur.
- Menu déroulant : ouverture au clic ; flèches même menu fermé.
- Anneau de focus visible, y compris sur les skins crème.

---

## 3. Connexion MIDI, détection, verrouillage

### 3.1 Ports

Trois rôles de ports, réglés dans l’assistant et dans `SETTINGS…` → `MIDI & DEVICE` :

- `SYNTH FROM` : depuis le MIDI OUT du synthé.
- `SYNTH TO` : vers le MIDI IN du synthé.
- `KEYBOARD FROM` : clavier maître en Standalone ; figé à `HOST` en plugin (notes / CC via le DAW).

Les ports choisis sont **mémorisés**. Si un port disparaît (interface éteinte, nom différent), les listes reviennent visuellement à `NO INPUT` / `NO OUTPUT`, sans effacer le souvenir du choix tant que l’utilisateur n’a pas volontairement choisi « aucun port ».

### 3.2 Interrogation et identité

- Dès que les deux ports synthé sont ouverts, Matrix-Control envoie une **Device Inquiry** universelle (demande d’identité MIDI).
- Le badge `DEVICE` se met à jour (modèle, éventuellement version d’EPROM).
- Sur **Matrix-6 / 6R**, l’interrogation universelle est souvent ignorée. Le logiciel bascule alors sur une **preuve par dump Master** : s’il reçoit un Master cohérent, il considère la machine comme Matrix-6/6R.
- À la détection actuelle, Matrix-6 et Matrix-6R ne sont **pas distingués** : le badge affiche en pratique `MATRIX-6`. Le comportement (pas de banques, Master masqué) est le même pour les deux.
- Une machine Matrix non reconnue comme 1000 / 6 / 6R reste **verrouillée**.
- Si la machine était détectée puis ne répond plus, l’interface se reverrouille (`deviceMidiUnresponsive`).

### 3.3 Contrôle de présence

`PRESENCE CHECK` :

- `ONCE ON CONNECT` : une interrogation à la connexion, puis plus rien.
- `EVERY 5 SECONDS` / `EVERY 15 SECONDS` (défaut) / `EVERY 30 SECONDS`.

Comportements cachés :

- Tant que rien n’est détecté, nouvelle tentative **toutes les secondes**.
- Sur Matrix-6/6R déjà détecté, les contrôles périodiques se font par **demande Master**, sans relancer l’Inquiry universelle.
- Si la machine est devenue muette, le rythme de récupération passe à 15 s, même si l’utilisateur avait choisi `ONCE ON CONNECT`.
- Sur Matrix-6/6R, un contrôle périodique peut renvoyer un Master complet : `ONCE ON CONNECT` évite de ralentir l’édition.
- Un contrôle de présence **attend** si une lecture de dump est déjà en cours, pour ne pas mélanger les réponses.

### 3.4 Reconnexion et ports « morts »

- Après un débranchement / rebranchement USB, un cycle d’alimentation, ou un changement de liste MIDI du système, Matrix-Control **ferme puis rouvre** les ports encore désirés. Un simple « le port est déjà ouvert » ne suffit pas : le système peut garder un ancien tuyau mort. Si besoin, il **réessaie jusqu’à 4 fois**, avec des pauses croissantes (quelques dixièmes de seconde, puis plusieurs secondes).
- Sur macOS, les identifiants CoreMIDI (y compris IAC) peuvent changer de préfixe tout en gardant le même point d’arrivée : le logiciel reconnaît encore le même port.
- Les câbles AMS / MIDI réseau macOS restent listés.
- Si l’ouverture échoue par identifiant, le logiciel tente un **libellé unique** (même nom affiché). En cas de doublon de noms, il refuse de choisir « le premier venu ».
- En Standalone, `SYNTH FROM` et `KEYBOARD FROM` **ne peuvent pas** pointer vers le même port d’entrée : un message l’explique.
- Sous Windows, un port MIDI est en pratique **à un seul programme**. Si le DAW a déjà ouvert la même interface, Matrix-Control ne peut pas la reprendre. Il faut libérer Track / Sync / Remote dans le DAW, ou passer par un port virtuel (loopMIDI, etc.).

### 3.5 Type d’EPROM

Liste `EPROM TYPE` : `FACTORY`, `GLIGLI`, `TAUNTEK`, `UNTERGEEK`, `UNKNOWN`. Sur Matrix-6/6R, `GLIGLI` n’est pas proposé.

Effets concrets :

- rythme des échanges SysEx (voir section 8) ;
- disponibilité de `UNISON DETUNE` (seulement `GLIGLI` / `TAUNTEK` / `UNTERGEEK`) ;
- suggestion automatique après Inquiry, marquée d’une étoile dans le menu ; une boîte `DEVICE SETUP` peut demander de confirmer ou de reporter (`SPECIFY LATER`).

### 3.6 Type de machine et différences

| Point | Matrix-1000 | Matrix-6 / 6R |
|---|---|---|
| Mémoire | 10 banques × 100 patches | 100 patches, pas de banques |
| Banques 2–9 | lecture seule (ROM usine) | sans objet |
| MASTER EDIT | actif | grisé |
| Canal MIDI / Master | éditable dans Matrix-Control | à régler sur la machine |
| Sortie audio | mono | stéréo possible (SPLIT) |
| Mode Split | non | la machine joue deux patches ; Matrix-Control n’édite que le **patch courant** (changer de partie en façade, puis resynchroniser via le titre `INTERNAL PATCHES`) |

---

## 4. Jouer le synthé (chemin « instrument »)

C’est le chemin du jeu live. Il est volontairement **prioritaire** sur l’édition (voir section 8).

### 4.1 Messages acceptés

Seuls ces messages sont transmis au synthé :

- Note On / Note Off ;
- Control Change (CC) ;
- Pitch Bend.

Sont **filtrés** (non envoyés au synthé par ce chemin) :

- Program Change ;
- SysEx ;
- aftertouch / pression de canal ;
- horloge MIDI, MTC, et les autres messages hors liste.

### 4.2 D’où viennent les notes

- **Plugin** : notes / CC / pitch du DAW, dès qu’il y a des événements MIDI dans le bloc audio (piste armée, comme un instrument virtuel classique). Ces messages partent vers `SYNTH TO` ; ils ne sont pas renvoyés dans le flux MIDI du DAW.
- **Standalone** : port `KEYBOARD FROM`. Si aucun clavier n’est choisi, le chemin instrument est coupé.

### 4.3 Indépendance jeu / édition (plugin)

En plugin, `SYNTH FROM` / `SYNTH TO` restent **ouverts en permanence**, que la piste MIDI soit armée ou non. On peut donc éditer à l’écran sans armer la piste. Le jeu, lui, suit l’armement de la piste.

### 4.4 Suivi des notes tenues

Un registre interne retient les notes actuellement enfoncées (par canal et par hauteur). `PANIC` s’en sert pour n’envoyer que les Note Off utiles, au lieu d’inonder le câble MIDI.

---

## 5. Édition de patch (`PATCH EDIT`)

### 5.1 Principe

Chaque curseur ou menu de patch envoie au synthé un **Remote Parameter Edit** (édition d’un seul paramètre), pour entendre le changement tout de suite. Un chargement de patch complet, un Mutate, un collage, etc. envoient plutôt un **dump de patch**.

`STORE` écrit le patch courant dans **l’emplacement mémoire** sélectionné (banque + numéro sur Matrix-1000 ; numéro seul sur Matrix-6/6R).

Différence importante selon la machine, pour **écouter** un fichier, un collage, un `INIT` ou une variation :

- **Matrix-1000** : le patch part dans le **buffer d’édition**. La mémoire RAM n’est pas écrasée tant que l’on n’a pas fait `STORE`.
- **Matrix-6 / 6R** : la machine n’a pas ce buffer d’édition côté Matrix-Control. Le même geste **écrit tout de suite l’emplacement courant**.

Les curseurs et menus, eux, envoient toujours un Remote Parameter Edit, pour entendre le changement tout de suite. Les valeurs **négatives** sont envoyées d’une façon que le synthé sait relire (sinon un −1 pourrait être pris pour un Reset système MIDI).

### 5.2 Modules et paramètres éditables

**DCO 1** : `FREQUENCY`, `FREQ < LFO 1`, `PULSE WIDTH`, `PW < LFO 2`, `WAVE SHAPE`, `SYNC`, `WAVE SELECT`, `LEVERS`, `KEYBD/PORTA`, `KEY CLICK`. Boutons `I` / `C` / `P`.

**DCO 2** : mêmes contrôles de base, plus `DETUNE` ; pas de `SYNC`. `WAVE SELECT` inclut le bruit (`NOISE`). Boutons `I` / `C` / `P`.

**VCF/VCA** : `DCO 2 | DCO 1 MIX`, `FREQUENCY`, `FREQ < ENV 1`, `FREQ < PRESSURE`, `RESONANCE`, `VCA 1 VOLUME`, `VCA 1 < VELOCITY`, `VCA 2 < ENV 2`, `LEVERS`, `KEYBD/PORTA`. Bouton `I`.

**FM/TRACK** : `VCF FM AMOUNT`, `FM < ENV 3`, `FM < PRESSURE`, `TRACK POINT 1` à `5`, `TRACK INPUT`. Bouton `I`.

**RAMP/PORTAMENTO** : `RAMP 1 RATE`, `RAMP 2 RATE`, `PORTAMENTO RATE`, `PORTA < VELOCITY`, `RAMP 1 TRIGGER`, `RAMP 2 TRIGGER`, `PORTA MODE`, `LEGATO PORTA`, `KEYBOARD MODE`. Bouton `I`.

**ENV 1 / ENV 2 / ENV 3** : `DELAY`, `ATTACK`, `DECAY`, `SUSTAIN`, `RELEASE`, `AMPLITUDE`, `AMP < VELOCITY`, `TRIGGER MODE`, `ENVELOPE MODE`, `LFO 1 TRIGGER`. Boutons `I` / `C` / `P`. Les afficheurs d’enveloppe se **dessinent à la souris**.

**LFO 1** : `SPEED`, `SPEED < PRESSURE`, `RETRIGGER POINT`, `AMPLITUDE`, `AMP < RAMP 1`, `WAVEFORM`, `TRIGGER MODE`, `LAG`, `SAMPLE INPUT`. Boutons `I` / `C` / `P`.

**LFO 2** : `SPEED`, `SPEED < KEYBD`, `RETRIGGER POINT`, `AMPLITUDE`, `AMP < RAMP 2`, `WAVEFORM`, `TRIGGER MODE`, `LAG`, `SAMPLE INPUT`. Boutons `I` / `C` / `P`.

L’ordre des rangées VCF/VCA, FM/TRACK et LFO suit la sérigraphie Matrix-6/6R.

`I` sur un module de patch **ne demande pas** de confirmation (contrairement au Master).

Plages typiques : 0–63 pour la plupart des curseurs ; −63…+63 pour les intensités bipolaires.

Choix des menus (libellés écran) :

- `SYNC` : `OFF`, `SOFT`, `MEDIUM`, `HARD`
- `WAVE SELECT` : `OFF`, `PULSE`, `WAVE`, `BOTH` (et `NOISE` sur DCO 2)
- `LEVERS` : `OFF`, `L1/BEND`, `L2/VIB`, `BOTH`
- `KEYBD/PORTA` : `OFF`, `KEYBD`, `PORTA`
- Déclenchement d’enveloppe : `STRIG`, `MTRIG`, `SRESET`, `MRESET`, `XTRIG`, `XMTRIG`, `XRESET`, `XMRST`
- `ENVELOPE MODE` : `NORMAL`, `DADR`, `FREE`, `BOTH`
- `LFO 1 TRIGGER` (enveloppes) : `NORMAL`, `LFO 1`, `G-LFO 1`
- Déclenchement LFO : `OFF`, `STRIG`, `MTRIG`, `XTRIG`
- Forme LFO : `TRIANGLE`, `UPSAW`, `DNSAW`, `SQUARE`, `RANDOM`, `NOISE`, `SAMPLED`
- Déclenchement Ramp : `STRIG`, `MTRIG`, `EXTRIG`, `GATEDX`
- `PORTA MODE` : `LINEAR`, `CONST`, `EXPO`
- `KEYBOARD MODE` : `ROTATE`, `REASGN`, `UNISON`, `REAROB`

Les menus déroulants de patch sont des listes maison (plusieurs colonnes), pas les menus natifs du système. On peut les parcourir aux flèches même fermés ; dans le menu ouvert : flèches, Entrée, Échap.

### 5.3 Afficheurs graphiques

- Trois enveloppes DADSR interactives (Delay, Attack, Decay, Sustain, Release), y compris le segment de Sustain.
- **Track Generator** : courbe à cinq points, redessinable à la souris (`TRACK INPUT` + points 1–5).
- `PATCH NAME` : nom de 8 caractères (lettres, chiffres, espace, `-`, `_`). Double-clic pour renommer quand le contexte le permet.

### 5.4 Règles de nom de patch

- Après `INIT`, le libellé provisoire est `* INIT *`. `STORE` et `SAVE` / `SAVE AS` refusent de partir tant que ce nom n’a pas été remplacé. Un `STORE` dans ce cas affiche `NAME REQUIRED` sur `PATCH NAME` et attend le nouveau nom.
- Sur Matrix-1000, `DISPLAY HARDWARE NAMES` affiche le nom renvoyé par la machine (souvent `BNK0:05`) et bloque le renommage. Il faut passer par `DISPLAY MUSICAL NAMES` pour éditer le nom.
- Banques ROM 2–9 : noms d’usine Oberheim (liste fournie en PDF). Les banques 0–1 n’ont pas de vrais noms en mémoire.
- En mode Compare, ou sur une banque ROM, ou avec les noms matériels, le nom reste en lecture seule.
- Un double-clic dans `PATCH NAME` ne renomme **pas** le fichier disque. `SAVE AS` écrit dans le `.syx` un nom calqué sur le nom de fichier (limité à 8 caractères).
- Pour un `.m1kp`, le nom affiché vient du **nom de fichier**.

### 5.5 Garde-fous de clavier Unison

- `STRIG` n’est proposé que si `KEYBOARD MODE` est Unison. Hors Unison, le choix est grisé dans le menu ; s’il était déjà stocké, il peut rester affiché, grisé, **sans être réécrit** au chargement.
- `LEGATO PORTA` n’est disponible qu’en Unison.
- Si le Master `UNISON` est actif, un **badge `M`** apparaît sur `RAMP/PORTAMENTO`. Un clic affiche que le Master **prime** sur le mode clavier du patch.

### 5.6 Particularités matérielles documentées (pas des bugs de l’éditeur)

Sur certains Matrix-1000 :

- après un `INIT` puis une édition live, `FM < ENV 3` peut ne pas lancer tout de suite la FM du filtre ; un cran sur `AMP < VELOCITY` (ENV 3) peut « amorcer » l’effet ;
- les chemins câblés LFO → DCO (`FREQ < LFO 1`, `PW < LFO 2`) peuvent ne pas animer tout de suite ; relier le LFO via `MATRIX MODULATION` fonctionne en général immédiatement ; un cran sur `SPEED < PRESSURE` / `SPEED < KEYBD` peut aussi amorcer.

---

## 6. Matrice de modulation

- **10 bus** (0 à 9). Chaque bus : `SOURCE`, `AMOUNT`, `DESTINATION`, plus un `I` par bus.
- En-tête de section : `I` (toute la matrice), `C` / `P` (copier / coller les 10 bus). Pas de copier-coller bus par bus.
- **Réordonner** : glisser le numéro `#` ; le départ se colore en bleu, l’arrivée en rouge. Les numéros restent en place ; ce sont les contenus qui bougent.

Sources proposées : `NONE`, `ENV 1`–`ENV 3`, `LFO 1`–`LFO 2`, `VIBRATO`, `RAMP 1`–`RAMP 2`, `KEYBD`, `PORTA`, `TRACK`, `KB GATE`, `VELOCITY`, `REL VEL`, `PRESSURE`, `PEDAL 1`–`PEDAL 2`, `LEVER 1`–`LEVER 3`.

Destinations proposées : `NONE`, fréquences / largeurs d’impulsion / formes d’onde des DCO, mix DCO, FM du filtre, fréquence et résonance du VCF, volumes VCA 1–2, Delay / Attack / Decay / Release / Amplitude des trois enveloppes, Speed et Amplitude des deux LFO, `PORTAMENTO RATE`.

Chaque bus est envoyé au synthé par un message Matrix dédié (source, intensité, destination). Pendant un glissement, les envois d’un même bus sont **regroupés** (environ 40 ms) pour ne pas saturer le câble.

---

## 7. Gestion des patches et des banques (`PATCH MANAGER`)

### 7.1 Deux sources, un seul focus de navigation

- `INTERNAL PATCHES` : mémoire du synthé.
- `COMPUTER PATCHES` : fichiers sur le disque.
- Une seule source a le focus (titre en **rouge**). Les boutons `<` / `>` ne pilotent que cette source.
- Cliquer le titre recharge aussitôt le patch courant de cette source (avec confirmation si besoin).
- Double-clic sur le numéro de patch : saisie directe (0–99).
- Coordonnées encore inconnues : affichage `-` / `--`.
- Sur Matrix-6/6R, la case banque reste visible, **grisée et vide** (ces machines n’ont pas de banques).

### 7.2 INTERNAL PATCHES

- Navigation mémoire, INIT, COPY, PASTE, STORE.
- `COPY` copie le patch courant. Sur Matrix-1000, `PASTE` le colle **dans le buffer d’édition** ; il faut ensuite `STORE` pour l’écrire dans la mémoire. Sur Matrix-6/6R, ce même collage **écrit tout de suite** l’emplacement courant.
- Sur Matrix-1000, le numéro de banque est affiché ici ; le changement de banque se fait dans `BANK UTILITY`.
- Banques ROM 2–9 : `INIT`, `PASTE` et `STORE` grisés. On peut consulter, copier, exporter, sauver en fichier.
- `STORE` échoue en silence apparent si `MEMORY PROTECT` est actif. `BANK LOCK` n’empêche pas `STORE`.
- Après un changement de banque / patch / Bank Lock **sur la façade**, cliquer le titre `INTERNAL PATCHES` resynchronise l’écran.

### 7.3 COMPUTER PATCHES

- `OPEN` : dossier contenant des `.syx` et / ou `.m1kp`.
- Liste : `SELECT A PATCH`. Dossier vide : `<EMPTY!>`. Rien de choisi : `<SELECT>`. Le texte passe en rouge quand `COMPUTER PATCHES` a le focus de navigation.
- `<` / `>` : parcours alphabétique des fichiers valides.
- `SAVE` / `SAVE AS` : écriture **toujours** en `.syx`. Un `.m1kp` ouvert n’est pas réécrit ; `SAVE` crée ou met à jour un `.syx` de même nom de base (confirmation si le fichier existe).
- Sur Matrix-1000, un `.syx` sauvé par Matrix-Control, renvoyé plus tard avec un autre utilitaire SysEx, arrive dans le **buffer d’édition** du synthé : on peut réécouter sans écraser tout de suite un emplacement. Sur Matrix-6/6R, Matrix-Control écrit l’emplacement courant dès le chargement dans l’éditeur.
- Si le nom interne du `.syx` et le nom de fichier diffèrent, la politique `COMPUTER PATCHES` s’applique : garder le nom SysEx, prendre le nom de fichier, ou demander à chaque chargement (`INTERNAL` / `FILENAME` / `CANCEL`). Cela ne s’applique pas aux `.m1kp`.
- `SAVE AS` n’accepte qu’un nom de 1 à 8 caractères autorisés par la machine. Accents, ponctuation exotique ou nom trop long : **refus**, sans réécriture silencieuse.

### 7.4 BANK UTILITY

Matrix-1000 :

- boutons de banque `0`–`9` (la banque courante est marquée en rouge tant que `INTERNAL PATCHES` a le focus) ;
- `COPY` lit la banque sélectionnée ; `PASTE` l’écrit dans une autre banque **réinscriptible** (0 ou 1), avec confirmation `Paste bank?` et barre de progression. `PASTE` est grisé s’il n’y a rien de copié, si la destination est ROM, ou si c’est la même banque.
- Sur ROM 2–9 : `COPY` et `EXPORT` restent possibles ; `PASTE` et `IMPORT` sont bloqués.

Matrix-6/6R :

- boutons `0`–`9`, `COPY` et `PASTE` **grisés** (pas de banques) ;
- `IMPORT` et `EXPORT` **restent disponibles** pour échanger les 100 patches de la machine avec un dossier `PATCHES`.

Les deux familles :

- `EXPORT` : 100 patches vers un sous-dossier `BANK N` ou `PATCHES`. Noms du type `P00. NomDuPatch.syx`. Si le dossier existe : `Replace export folder?`. Annuler en cours de route : les fichiers de ce passage ne sont pas conservés. En interne, l’export **demande les patches un par un** ; la commande « toute la banque d’un coup » du protocole Matrix-1000 n’est **pas** utilisée.
- `IMPORT` : jusqu’à 100 fichiers valides, ordre alphabétique. Moins de 100 : seuls ces emplacements sont réécrits. Plus de 100 : le surplus est ignoré. Confirmation `Import bank?` puis progression. Sur ROM, `IMPORT` est grisé.
- Entre deux écritures d’emplacements, le logiciel **attend** un peu plus que le délai SysEx habituel, pour laisser le synthé digérer chaque patch (au moins environ 120 ms, davantage si le profil EPROM est lent).
- Transferts : fenêtre de progression avec `CANCEL`. Pendant un transfert, un autre import / export / collage de banque, ou un changement de banque, est **refusé** (message d’occupation).
- Après un `IMPORT`, le logiciel attend encore un peu (au moins 250 ms) avant de relire le patch courant.
- Choisir le dossier **qui contient** les fichiers, pas le dossier parent.

En interne, un changement de banque envoie **Set Bank** puis le Program Change. La commande Unlock Bank du protocole existe dans le code, mais **aucun geste actuel ne l’envoie**.

### 7.5 Glisser-déposer

- Dépôt d’un patch `.syx` / `.m1kp` sur la fenêtre : chargement dans l’éditeur. Pendant le survol, `PATCH NAME` devient `LOAD PATCH`, aperçu du nom, `DROP TO LOAD` clignote.
- Plusieurs fichiers ou un dossier : `PATCHES…` + `DROP TO LOAD`.
- Dépôt d’un Master `.syx` / `.m1km` : `LOAD MASTER`. Plusieurs Masters à la fois : refus, un fichier Master à la fois.
- Fichier invalide : `********` + `BAD FILE` / `BAD FILES`, dépôt refusé, message en bas.
- Sous Linux Wayland, le gestionnaire de fichiers ne livre souvent pas le dépôt natif. Si le système envoie un chemin texte ou `file://`, Matrix-Control peut quand même charger. `OPEN` et `LOAD` restent les chemins garantis.

---

## 8. File MIDI, priorités, délais (invisible, crucial pour le live)

### 8.1 Deux familles de messages

Les envois d’édition et de jeu vers `SYNTH TO` passent par **une seule file**, vidée par un **fil de MIDI dédié** (jamais par le fil audio). Certaines demandes de lecture (Inquiry, repli Master Matrix-6, dumps asynchrones) partent **hors file**, mais respectent le même délai entre SysEx.

| Famille | Contenu | File |
|---|---|---|
| Temps réel | notes, CC, pitch bend, Program Change, Panic, Unison Detune | file « realtime » |
| Édition | SysEx de paramètres, dumps de patch / Master, écritures de banque | file SysEx |

**Règle de priorité :** à chaque tour, la file temps réel est vidée **avant** tout SysEx. Le jeu live (notes + CC) passe donc devant l’édition.

Si un SysEx est **en attente** parce que le délai entre deux SysEx n’est pas écoulé, le logiciel continue d’envoyer les notes / CC déjà arrivés, puis n’endort le fil que jusqu’au prochain instant autorisé. Le jeu ne reste pas coincé derrière un dump.

`PANIC` est inséré **en tête** de la file temps réel, pour passer avant le reste.

### 8.2 Délai entre SysEx

Après chaque SysEx, un silence minimum est imposé. Les notes / CC ne sont **pas** soumis à ce délai.

| Machine | EPROM d’usine / inconnue | EPROM optimisée (Gligli, Tauntek, Untergeek) |
|---|---|---|
| Matrix-1000 | 10 ms | 5 ms |
| Matrix-6 / 6R | 20 ms | 10 ms |

Le type d’EPROM **réglé dans SETTINGS** fait foi pour ce délai. La version renvoyée par l’Inquiry sert à **suggérer**, pas à changer le délai toute seule.

### 8.3 Anti-rafale à l’écran

- Menus de patch : envoi différé d’environ **150 ms** (on peut faire défiler sans inonder le synthé).
- Boutons `<` / `>` du Patch Manager : stabilisation d’environ **300 ms**.
- Master : chaque changement de curseur / menu renvoie le **Master complet** (limite du Matrix-1000), avec un regroupement d’environ **150 ms**.
- Historique Mutator : même idée de stabilisation à la sélection.
- Avant un Mutate / Retry, un envoi encore en attente est **forcé** tout de suite, pour partir du patch réellement entendu.

### 8.4 Fils d’exécution (pour que le jeu ne bloque pas)

- Fil audio : lecture du MIDI du DAW, mise en file, monitoring Standalone. Pas d’envoi SysEx bloquant.
- Fil MIDI dédié : envoi vers le synthé, réception SysEx / Inquiry.
- Fil d’interface : curseurs, dialogues, application des dumps reçus.

### 8.5 PANIC et saturation

`PANIC` :

- Note Off des notes suivies comme tenues ;
- All Notes Off (CC 123) et Reset All Controllers (CC 121) ;
- **pas** d’All Sound Off (CC 120), absent du résumé MIDI Matrix-1000 ;
- canal unique si `CHANNEL` est 1–16 ; **tous les canaux** si Omni ou groupes Mono.

Si aucune note n’était suivie, un balayage Note Off 0–127 est envoyé **sur un seul canal**, jamais 16 × 128 (ce flood avait déjà coincé l’Inquiry et verrouillé l’interface).

Si la file temps réel est déjà chargée (profondeur ≥ 32), un nouveau `PANIC` est **ignoré** pour ne pas empiler les floods.

Alerte de saturation (hystérésis) :

- déclenchement si la file temps réel reste ≥ 32 messages pendant deux cycles d’affichage ;
- disparition seulement quand elle redescend à ≤ 4 pendant 250 ms ;
- `PANIC` passe en rouge + message au centre du footer : `Send queue backed up - click PANIC to clear stuck notes.`

### 8.6 Program Change

Le Program Change de sélection de patch suit `MASTER EDIT` → `CHANNEL` :

- canal 1–16 → ce canal ;
- `MONO Gx` → canal de base du groupe ;
- `OMNI` → canal 1.

Sur Matrix-1000, un changement de banque envoie **Set Bank** avant le Program Change.

### 8.7 Filtrage du port « depuis le synthé »

`SYNTH FROM` n’accepte pour l’édition que les **SysEx** (dumps, Inquiry). Les notes / CC / Program Change venant du synthé allument la LED et peuvent être journalisés, mais ne sont **pas** réinjectés dans l’éditeur comme un clavier.

Les dumps reçus sont validés : enveloppe F0…F7, fabricant Oberheim, longueur, **somme de contrôle**. Un message invalide est rejeté, jamais appliqué à moitié.

Un dump qui arrive **sans** que Matrix-Control l’ait demandé **ne met pas** l’écran à jour. Seules les lectures lancées par l’éditeur (connexion, navigation, banques, présence) sont appliquées.

### 8.8 Portes d’envoi d’édition

- Pas d’envoi d’édition (SysEx / Program Change) tant qu’un Matrix **pris en charge** n’est pas détecté.
- Exception : la Device Inquiry elle-même, qui est le chemin de déverrouillage.
- Si la machine devient muette, les envois d’édition s’arrêtent aussi.
- `PANIC` et les notes / CC restent autorisés même si l’édition est gelée.
- Pendant Compare, l’édition du patch est verrouillée, mais la navigation et le stockage restent en principe possibles.

### 8.9 Demandes de dump asynchrones

Les lectures de patch / Master **n’attendent pas** en bloquant l’interface. Le logiciel attend que la file d’envoi soit vide, laisse un temps de pose, envoie la demande, puis applique le résultat. Un délai d’attente trop long (**2 secondes**) = échec propre, sans figer la fenêtre. Une demande plus récente annule la précédente. Pendant cette attente, un SysEx qui ne correspond pas à la lecture en cours est **ignoré**, pour qu’un bruit MIDI ne fasse pas échouer le dump.

Temps de pose minimum : 50 ms, ou 5 × le délai SysEx du profil. Délai d’inactivité de file : au moins 500 ms, ou 50 × le délai du profil.

### 8.10 Master lu à la connexion

Sur Matrix-1000, après une Inquiry réussie, le Master est **tiré tout seul** si :

- la machine vient d’être détectée (y compris après une perte) ;
- la paire de ports a changé ;
- le type vient d’être promu vers Matrix-1000.

Un simple battement de présence alors que la machine était déjà un Matrix-1000 **ne** relit **pas** le Master (pour ne pas perturber l’édition).

L’application d’un Master reçu se fait **en silence** : l’écran se met à jour sans renvoyer aussitôt un Master vers la machine.

### 8.11 Resynchronisation éditoriale

Après un chargement ou une resynchro, les changements de paramètres à l’écran peuvent rester **muets** un court instant, pour ne pas renvoyer au synthé ce qui vient justement d’en être lu.

### 8.12 Messages SysEx réellement utilisés

Le logiciel parle au synthé surtout avec :

- édition d’un paramètre de patch (Remote Parameter Edit) ;
- édition d’un bus de matrice (source, intensité, destination) ;
- dump de patch vers un emplacement (`STORE`, import, écoute Matrix-6/6R), ou vers le buffer d’édition Matrix-1000 ;
- demande de patch, demande du buffer d’édition, demande Master ;
- dump Master complet (Matrix-1000) ;
- Set Bank (Matrix-1000) ;
- Device Inquiry universelle.

Non utilisés en 1.0.0, même si le protocole les prévoit : demande de **toute une banque d’un coup**, dump de **patch Split** Matrix-6, **Unlock Bank**, et **Store Edit Buffer**. `STORE` écrit le patch courant dans l’emplacement (opcode de dump vers un numéro de patch).

Les dumps reçus : enveloppe `F0`…`F7`, fabricant Oberheim, longueur attendue, somme de contrôle. Un dump Master Matrix-6/6R est accepté sur 478 **ou** 479 octets (matériel confirmé à 479). Un message invalide est rejeté, jamais appliqué à moitié.

---

## 9. Audio : écoute, latence, plugin

### 9.1 Plugin dans un DAW

- Le plugin est un **instrument** : entrée MIDI, sortie audio.
- En plugin, **pas d’entrée audio** : la sortie du plugin est volontairement **silencieuse**. Le son du synthé arrive sur une **piste audio séparée**.
- Le plugin **accepte le MIDI** et **déclare une sortie MIDI** (ce n’est pas un effet MIDI). Les notes / CC du DAW partent vers le synthé par `SYNTH TO` ; elles ne sont **pas renvoyées** dans la sortie MIDI du plugin vers le DAW.
- Conseil live : fader de la piste Matrix-Control à −∞.
- `HARDWARE LATENCY` (plugin seulement) : 0,0 à 200,0 ms, pas de 0,1 ms. Indique au DAW le trajet aller-retour MIDI → synthé → audio, pour aligner la piste de retour. Ce n’est pas la latence interne du plugin.

### 9.2 Standalone

- Entrée audio `AUDIO FROM` + sortie, pour écouter le retour du synthé dans l’application.
- Choix mono gauche, mono droite, ou stéréo. Un canal mono est recopié sur les deux sorties (son centré).
- Recommandé : entrée **mono** pour un Matrix-1000 ; **stéréo** pour un Matrix-6/6R câblé en LEFT / RIGHT.
- `NO INPUT` coupe l’écoute logicielle (utile si le monitoring direct de l’interface est déjà actif, pour ne pas entendre deux fois).
- Pilotes : CoreAudio (macOS), WASAPI et **ASIO** (Windows), JACK / ALSA / PipeWire (Linux).
- `PLAY TEST TONE` : court signal de test vers les enceintes, indépendant du synthé.
- Permission micro macOS (et confidentialité micro Windows) nécessaire pour l’entrée.
- Premier lancement : sécurité de scène — entrée à None et `AUDIO FROM` vide, pour éviter un larsen ou un monitoring surprise.
- Si l’interface mémorisée est absente, **aucune** autre interface n’est ouverte à sa place. Le choix `AUDIO FROM` est mis de côté et **rétabli** quand la même interface revient. Les canaux ne sont jamais réassignés en silence d’une interface à une autre.
- Branchement à chaud d’une interface préférée : restauration du profil audio associé (jusqu’à **20** profils mémorisés).
- Si `AUDIO FROM` est déjà choisi, la détection du synthé peut **réaligner** le canal : mono pour un Matrix-1000, stéréo pour un Matrix-6/6R. Un `AUDIO FROM` volontairement vide n’est **pas** réarmé tout seul.

---

## 10. MASTER EDIT (Matrix-1000)

Colonne active seulement si un Matrix-1000 est détecté. Sur Matrix-6/6R déjà reconnue et interface déverrouillée, le **contenu** MIDI / VIBRATO / MISC est **masqué** (la colonne reste, vide). Sous verrouillage machine ou Compare, le contenu n’est pas masqué : le voile de verrouillage le recouvre.

Chaque modification renvoie le **Master complet**.

**MIDI** : `CHANNEL` (`OMNI`, `1`–`16`, `MONO G1`–`MONO G9`), `MIDI ECHO`, `CONTROLLERS`, `PATCH CHANGES`, `PEDAL 1 SELECT`, `PEDAL 2 SELECT`, `LEVER 2 SELECT`, `LEVER 3 SELECT`. Les sélecteurs pédale / levier sont des **nombres 0–121**, pas des listes de noms de CC. Bouton `I` (confirmation `RESET MASTER MODULE?`).

**VIBRATO** : `SPEED`, `SPEED MOD SOURCE`, `SPEED MOD AMOUNT`, `WAVEFORM`, `AMPLITUDE`, `AMP MOD SOURCE`, `AMP MOD AMOUNT`. Sources de modulation : `OFF`, `LEVER 2`, `PEDAL 1`. Forme d’onde : même liste que les LFO. Bouton `I`.

**MISC** : `MASTER TUNE`, `MASTER TRANSPOSE`, `BEND RANGE (+/-)`, `UNISON`, `UNISON DETUNE`, `VOLUME INVERT`, `BANK LOCK`, `MEMORY PROTECT`. Bouton `I`.

`UNISON DETUNE` :

- actif seulement avec EPROM optimisée ;
- envoyé en **CC 94** (pas dans le dump Master) ;
- canal unique ou tous les canaux, comme Panic ;
- grisé avec `FACTORY` / `UNKNOWN`.

`BANK LOCK` allume le point décimal de l’afficheur du Matrix-1000.

Utilitaires dans `SETTINGS…` → `MASTER` : `LOAD`, `SAVE AS`, `INIT` (confirmation `INIT ALL MASTER MODULES?`). Résultat d’action affiché sous `INIT TEMPLATE` (`INFO` ou `WARNING`), retirable par la croix, y compris les messages trop longs qui passent à la ligne dans SETTINGS.

### Groupes Matrix-1000

Les matrices de Groupes / cascade **ne s’éditent pas encore** à l’écran. Au chargement d’un `.m1km` qui les contient :

- `MASTER SETTINGS ONLY` : réglages Master, Groupes réinitialisés côté fichier appliqué ;
- `FULL MASTER` : conserve Groupes / cascade ;
- `CANCEL` : rien ne change.

---

## 11. PATCH MUTATOR

Inspiré du Mutator d’Absynth : partir du patch entendu, le faire varier, réessayer, comparer, exporter.

### 11.1 Recette

À l’écran, la recette visible est :

- `MODE` : `KINDRED`, `DRIFT`, `WARP`, `WILD` (du plus subtil au plus audacieux). Défaut : `DRIFT`.
- `PITCH` : `KEEP`, `CONSONANT`, `DISSONANT`, `FREE`. Défaut : `KEEP`. Sous Consonant / Dissonant, une fenêtre d’octaves 1 à 5 s’ajoute (défaut 2). Menu hiérarchique ; face fermée du type `CONS` / `DIS` / `±n`.
- Interrupteurs de modules : `D1`, `D2`, `F/A`, `F/T`, `R/P`, `E1`, `E2`, `E3`, `L1`, `L2`, `MM`. Au premier lancement, ils sont **tous éteints** : il faut en allumer au moins un, sinon `MUTATE` reste grisé.

Il n’y a **pas** de curseurs `AMOUNT` / `RANDOM` sur le panneau actuel. Le mode les calibre tout seul :

| Mode | Intensité | Hasard | Paramètres touchés | Écart max des choix discrets |
|---|---|---|---|---|
| `KINDRED` | 20 % | 15 % | environ 40 % | 1 cran |
| `DRIFT` | 45 % | 30 % | environ 75 % | 2 crans |
| `WARP` | 70 % | 55 % | tous | illimité |
| `WILD` | 95 % | 85 % | tous | illimité |

Le manuel utilisateur 1.0.0 mentionne encore `AMOUNT` et `RANDOM` comme réglages visibles : ce n’est plus le panneau livré.

- Les modules **désactivés** restent figés aux réglages live, y compris sur Retry.
- La recette (mode, pitch, modules) est **mémorisée** d’une session à l’autre.

### 11.2 Actions

- `MUTATE` : nouvelle variation, envoyée au synthé. Le patch de départ est d’abord rangé sous `INITIAL`.
- `RETRY` : autre tirage à partir de la **même base**. Jusqu’à 4 essais pour éviter une variation trop proche de la précédente (au moins 3 octets de patch différents, hors nom). Si rien d’assez différent : message d’avertissement.
- `HISTORY` + `<` / `>` : navigation hiérarchique `M00`, `M00-R01`, etc.
- `C` : Compare, aller-retour variation / départ. Pendant Compare, curseurs, menus et matrice sont verrouillés ; `UNDO` / `REDO` aussi. Le voile de verrouillage laisse un trou sur `C`. `PATCH NAME` affiche `INITIAL` pour le départ. `STORE` enregistre le **patch actuellement affiché** (variation ou départ).
- `D` : supprimer l’entrée courante (confirmation selon réglage). Supprimer une mutation `Mxx` enlève aussi ses retries `Mxx-Ryy`.
- `F` : vider l’historique affiché.
- `E` : exporter toute la session.

Sur Matrix-1000, Mutate / Retry envoient la variation dans le **buffer d’édition**. Sur Matrix-6/6R, ils **écrivent l’emplacement courant**.

Limites : jusqu’à **100** mutations et **100** retries par mutation. Historique de session seulement : il disparaît à la fermeture, sauf export.

### 11.3 Export

Dossier parent choisi par l’utilisateur. Sous-dossier figé dès le premier Mutate : `NomDuPatch @ B0:P07` ou `NomDuPatch @ SyxFile`.

Fichiers : `INITIAL.syx`, `M00.syx`, `M00-R01.syx`, etc.

Si le dossier existe : `OVERWRITE`, `KEEP BOTH` (`…-2`, `…-3`), ou `CANCEL`.

### 11.4 Historique plein, Defrag, avertissements

- Historique plein : boîte orientant vers l’export, `DEFRAG`, ou l’annulation.
- `DEFRAG` (SETTINGS → PATCH MUTATOR) compacte la numérotation après des suppressions, conserve la sélection, confirmation `Defrag mutation history?`.
- Changement de patch avec historique non vide : `Unsaved mutations` → `EXPORT` / `DISCARD` / `CANCEL`. `NEVER WARN` se comporte comme `DISCARD`.
- `DELETE WARNING` : `ALWAYS WARN` / `NEVER WARN` ; la case « Don't ask again » bascule aussi ce réglage.

### 11.5 Garde-fous sonores (invisibles)

Le tirage n’est pas un hasard brut. Des planchers et sauvetages cherchent à garder un patch **jouable** : volume VCA, ouverture d’ENV 2, filtre trop fermé, mix extrême, FM trop faible, bus de matrice qui éteindraient le son, vélocité qui tuerait le volume, etc. Certains paramètres d’amplitude bougent très peu même en mode Wild. Le mode Kindred touche moins de paramètres, pour que chaque geste reste lisible.

---

## 12. Undo / Redo, presse-papiers, modifications non enregistrées

### 12.1 Undo / Redo

- Jusqu’à **100** étapes d’édition (patch, matrice, Master).
- Une étape = **un geste** : glisser un curseur, dessiner une enveloppe ou le Track Generator, `I` / `P` d’un module, réordonner un bus. Pas chaque cran intermédiaire (sinon avalanche de SysEx).
- Après Undo / Redo, l’écran est remis à jour puis le synthé reçoit le **patch complet** (buffer d’édition sur Matrix-1000, emplacement courant sur Matrix-6/6R). Pendant environ **500 ms**, les envois paramètre par paramètre restent muets, pour ne pas renvoyer une rafale.
- **Non annulables** ainsi : chargement de patch, STORE, SAVE, import / export de banque, MUTATE / RETRY, simple `<` / `>`.
- Charger un autre patch, importer, coller un patch entier, ou Mutate / Retry **vide** l’historique d’annulation.

### 12.2 Presse-papiers interne

- Modules : collage seulement si le type est compatible (LFO vers LFO, etc.). Sinon `P` grisé + message.
- Entre modules du même type (DCO 1 ↔ DCO 2, ENV, LFO) : seuls les réglages **communs** sont collés ; les spécifiques restent. Coller dans le **même** module reprend tout.
- Enveloppes : Alt / Option + `C` copie seulement la forme DADSR ; le collage suivant n’applique que cette forme.
- Retour visuel : les boutons Copy / Paste **clignotent**. Échap **vide** le presse-papiers et arrête le clignotement (si aucune fenêtre superposée n’est ouverte).

### 12.3 Patch non enregistré

Suivi interne : le patch live est comparé à la dernière photo prise après chargement / STORE / SAVE (y compris les 8 octets de nom). Un patch pas encore rangé en RAM compte aussi comme « à risque ».

Quand on quitte le patch (autre patch, banque, fichier, source, ou fermeture) :

- `CANCEL` : on reste ;
- `DISCARD` : on abandonne ;
- `STORE`, `SAVE` ou `SAVE AS` selon le contexte.

`UNSAVED STATE` : `ALWAYS WARN` (défaut) ou `NEVER WARN`.

La fermeture de l’application autonome ou de la fenêtre du plugin passe par la même confirmation.

---

## 13. Fichiers et modèles INIT

### 13.1 Formats

| Format | Rôle |
|---|---|
| `.syx` | Format natif Patch et Master, lecture et écriture. Un patch `.syx` sauvé par Matrix-Control porte l’en-tête du **buffer d’édition** Matrix-1000 |
| `.m1kp` | Ancien patch du Matrix-1000 Editor, lecture seulement |
| `.m1km` | Ancien Master, lecture seulement ; peut contenir Groupes / cascade |

Les `.syx` sont réinjectables avec SysEx Librarian, MIDI-OX, etc., sans Matrix-Control.

### 13.2 Modèles d’initialisation

- `SAVE AS INIT` / `DELETE` pour le patch et pour le Master.
- Fichiers système `PatchInit.syx` et `MasterInit.syx`, dans le dossier de données de l’application. À gérer depuis SETTINGS, pas à la main.
- Si le fichier est absent ou illisible : repli sur les valeurs d’usine intégrées (Basic Patch Oberheim, dont Keyboard Mode REASGN et ENV 3 Sustain 20).

---

## 14. Assistant GETTING STARTED

Au premier lancement, ouverture automatique.

- `CONTINUE` : enchaîne les étapes.
- `CONFIGURE LATER` : ferme ; un rappel unique au prochain lancement, puis plus d’ouverture auto.

Étapes :

1. `USER INTERFACE` : UI Scale et Skin.
2. `SYNTH COMMUNICATION` : `SYNTH FROM` / `SYNTH TO` + `EPROM TYPE`. (La boîte `DEVICE SETUP` de confirmation d’EPROM, elle, parle de `MIDI FROM` / `MIDI TO`.)
3. `MIDI KEYBOARD` : clavier (Standalone) ou `SKIP` (utile aussi si l’on joue le clavier intégré d’un Matrix-6). En plugin, rien à régler (`HOST`).
4. `AUDIO` : Standalone seulement (pilote, `AUDIO FROM`).

On peut avancer même si le synthé n’est pas encore reconnu.

`SETTINGS…` → `GETTING STARTED` → `SETUP WIZARD` : `SHOW WHEN INCOMPLETE`, `NEVER SHOW AT LAUNCH`, `RUN SETUP AGAIN`.

---

## 15. SETTINGS — toutes les pages

Fenêtre superposée à l’éditeur. Échap la ferme. Le **dernier onglet ouvert** est mémorisé. En plugin, l’onglet AUDIO est absent.

- **GETTING STARTED** : politique de l’assistant.
- **USER INTERFACE** : UI Scale, Skin (les 21 skins en une liste), `INFO MESSAGE` (`KEEP` / `AUTO CLEAR` — l’effacement auto ne concerne que les `INFO`, au bout de 5 s), `CONTEXTUAL HELP` (`SHOW` / `HIDE`).
- **MIDI & DEVICE** : ports, badge DEVICE, `EPROM TYPE`, `PRESENCE CHECK`, `HARDWARE LATENCY` (plugin). Un port mémorisé mais absent peut rester listé comme « fantôme ».
- **AUDIO** : Standalone seulement — pilote, périphérique d’entrée / sortie, canaux, `AUDIO FROM`, fréquence, tampon, `PLAY TEST TONE`.
- **PATCH** : noms Matrix-1000, politique des noms de fichiers, `UNSAVED STATE`, modèle INIT patch.
- **MASTER** : LOAD / SAVE AS / INIT, modèle INIT Master, badge de résultat. `DELETE` du modèle est grisé si le fichier n’existe pas.
- **PATCH MUTATOR** : `DELETE WARNING`, `UNSAVED MUTATIONS`, `DEFRAG` (grisé si l’historique est vide).
- **SUPPORT** : `DIAGNOSTIC LOGGING`, `OPEN LOG FOLDER`.

---

## 16. Mémorisation d’une session à l’autre

**Mémorisé** (Standalone au prochain lancement ; plugin dans le projet DAW) :

- ports MIDI ;
- skin, échelle, taille de fenêtre ;
- préférences SETTINGS (dont latence, politiques d’avertissement, EPROM, présence, aide) ;
- recette du Mutator ;
- dossier Computer Patches ;
- en Standalone : pilote, interface, canaux, `AUDIO FROM`, fréquence, tampon, INPUT GAIN.

**Non restauré** (choix volontaire) :

- le patch tel qu’affiché à l’écran ;
- l’historique Mutator et Compare ;
- le nom de patch de la session précédente.

À la reconnexion, l’éditeur **relit le patch courant du synthé**. Entre deux sessions, la machine a pu changer (façade, autre logiciel, rallumage).

Si les deux ports synthé étaient mémorisés, les valeurs de patch / Master / matrice **ne** sont **pas** rechargées depuis le projet : on fait confiance à la resynchro matérielle.

Chaque instance de plugin a son propre état. Une nouvelle instance repart souvent avec des ports vides et peut rouvrir l’assistant.

Les drapeaux internes « machine muette » et « demander le type d’EPROM » ne sont jamais restaurés depuis un projet (pour ne pas rouvrir une session déjà coincée).

---

## 17. Aide, About, diagnostic

- Aide contextuelle très large : titres de sections, modules, curseurs, menus, Patch Manager, Mutator, Master, HEADER, FOOTER.
- `ABOUT…` : version, date de build, Ten Square Software, crédits (dont ASIO), liens. Échap ferme la fenêtre.
- Journaux MIDI et paramètres, écrits sous Application Support (`…/Matrix-Control/Logs/MIDI/` et `…/APVTS/`) seulement si le journal de diagnostic SUPPORT est activé. En Debug, le labo peut aussi écrire sur la console.
- `OPEN LOG FOLDER` ouvre le dossier à zipper pour un signalement.

---

## 18. Paramètres exposés au DAW

Les paramètres de patch, de matrice et de Master sont publiés comme paramètres de plugin (noms d’hôte uniques). Un DAW peut donc les afficher, les automatiser ou les mapper. Toute variation arrive quand même au synthé par le même chemin d’édition (file SysEx, derrière les notes). Le Patch Manager, lui, n’est pas une liste de paramètres automatisables : ce sont des actions.

Le plugin accepte le MIDI, déclare une sortie MIDI, et n’est pas un simple effet MIDI. `HARDWARE LATENCY` est convertie en échantillons et **annoncée au DAW** (compensation de délai), sans modifier le son du synthé.

---

## 19. Distribution et documentation livrée

- Archives GitHub Releases : Linux, Windows, macOS-arm64, macOS-x86_64.
- Manuels utilisateur français et anglais (PDF).
- PDF des noms de patches d’usine Matrix-1000.
- Dossier `Test-Data/` (patches et Masters d’exemple, y compris fichiers volontairement invalides).
- Interface du logiciel en **anglais** ; manuels FR et EN.
- Licence des binaires officiels : usage libre, y compris production musicale commerciale. Code source sous PolyForm Noncommercial.

---

## 20. Outil compagnon (hors produit utilisateur)

Le dépôt contient aussi **Matrix-Control Skin Designer**, une application de conception de skins (palette, mappings, zones, historique, surveillance de fichier JSON). Ce n’est pas une fonction de l’éditeur livré aux musiciens ; c’est un outil de développement d’apparence.

---

## 21. Limites actuelles (pour éviter les malentendus)

- Les **Groupes** Matrix-1000 ne s’éditent pas à l’écran.
- Le mode **Split** Matrix-6/6R n’édite que le patch courant.
- MASTER EDIT est **Matrix-1000 seulement**.
- Sur Matrix-6/6R, charger un fichier, coller, initialiser ou muter **écrit l’emplacement courant** (pas de buffer d’édition comme sur Matrix-1000).
- Le panneau Mutator n’offre plus de curseurs `AMOUNT` / `RANDOM` : c’est `MODE` qui calibre l’intensité.
- L’historique Mutator ne survit pas à la fermeture sans export.
- Pas d’enregistrement d’un Master par glisser-déposer : seulement `SETTINGS…` → `SAVE AS`.
- `ONCE ON CONNECT` ne redécouvre pas un synthé branché **après** le lancement.
- Linux : listes MIDI vides souvent liées aux droits (groupe `audio`, JACK / ALSA / PipeWire).
- Ableton Live sous Windows (VST3 flou) : désactiver Auto-Scale Plugin Window.
- Undo ne couvre pas le chargement, le STORE, les banques, ni le Mutator.
- Windows : ports MIDI souvent exclusifs.
- Linux Wayland : glisser-déposer natif souvent indisponible.
- macOS : binaires officiels non notarisés (quarantaine à lever après téléchargement).
- Matrix-Control n’écoute pas en continu les éditions faites **sur la façade** : pour resynchroniser, recharger via le titre `INTERNAL PATCHES`.

---

## 22. Carte rapide « visible / invisible »

| Visible | Invisible mais réel |
|---|---|
| Curseurs, menus, afficheurs | File unique, notes/CC avant SysEx |
| LEDs, badge DEVICE | Délai entre SysEx selon EPROM et machine |
| PANIC | Panic en tête de file, anti-flood, registre de notes |
| STORE / banques | Set Bank, écriture d’emplacement, pas d’Unlock Bank envoyé |
| SETTINGS, assistant | Présence, Inquiry, repli Master Matrix-6 |
| Mutator, banques, fichiers | Garde-fous de mutation, dumps asynchrones, écriture d’emplacement sur Matrix-6/6R |
| Undo, Unsaved, Compare | Photo du patch, portes d’envoi, resynchro silencieuse |
| Skins, échelle, HELP | Recalcul de layout, pas de zoom flou |
| INPUT GAIN, PLAY TEST TONE | Sécurité de scène audio, restauration d’interface |

---

*Document généré pour consultation personnelle. Ce n’est pas le manuel utilisateur officiel.*
