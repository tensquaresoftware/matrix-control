// Typst French body — canonical user-manual source.
#import "theme.typ": callout, shot

= 1. Bienvenue dans le Matrix-Control
<1-bienvenue-dans-le-matrix-control>

Le #strong[Matrix-Control] est un #strong[éditeur MIDI] moderne pour les synthétiseurs Oberheim #strong[Matrix-1000], #strong[Matrix-6] et #strong[Matrix-6R]. Il s’agit d’une refonte complète de mon périphérique Max for Live #emph[Matrix-1000 Editor] diffusé en décembre 2020 sur #link("https://maxforlive.com/library/device/6806/matrix-1000-editor")[maxforlive.com]. Pensé d’abord pour le #strong[Matrix-1000] — parce qu’il n’est pas programmable en façade — le Matrix-Control est également très utile aux possesseurs de #strong[Matrix-6] et #strong[Matrix-6R]. Il a été développé avec l’aide de l’intelligence artificielle (#link("https://cursor.com/")[Cursor]) et de la #link("https://bmadcode.com/")[méthode BMad], puis écrit entièrement en C++ — un langage de référence dans l’audionumérique.

#shot("01-main-window-matrix-1000.png", [Fenêtre principale du Matrix-Control avec un synthé Oberheim Matrix-1000 détecté.])

== Matrix-1000, Matrix-6 et Matrix-6R
<matrix-1000-matrix-6-et-matrix-6r>

Les synthétiseurs Oberheim #strong[Matrix-1000], #strong[Matrix-6] et #strong[Matrix-6R] forment une même famille. Ils partagent en grande partie la même architecture sonore : deux oscillateurs (DCO), un filtre passe-bas résonant (VCF), deux amplificateurs (VCA), trois enveloppes (ENV), deux modulateurs cycliques (LFO) ainsi qu’une matrice de modulation très complète (MATRIX MODULATION) — le « cœur Matrix » qui a donné son nom à ces machines.

#shot("01-oberheim-matrix-1000.jpg", [Synthétiseur Oberheim Matrix-1000 (1987, Black version).])

Principales différences à l’usage :

#figure(
  table(
    columns: (auto, 1fr, 1fr),
    table.header([Usage], [Matrix-1000], [Matrix-6 / Matrix-6R]),
    [#strong[Façade]], [Non programmable en façade (très peu de boutons) : un éditeur externe devient indispensable pour exploiter tout le potentiel de la machine], [Programmables en façade — version clavier (Matrix-6) ou rack (Matrix-6R)],
    [#strong[Mémoire]], [#strong[10 banques] (0–9), #strong[100 patches] par banque], [#strong[100 patches] seulement (pas de banques)],
    [#strong[Réglages globaux (Master)]], [Master incluant notamment les #strong[Groupes] propres au Matrix-1000 (pas encore éditables dans le Matrix-Control — voir #link(<groupes-matrix-1000>)[section 16])], [Master différent sur quelques points ; #strong[pas de Groupes]],
    [#strong[Autres écarts]], [Pas de mode Split ; sortie audio mono uniquement], [Mode Split ; sortie audio stéréo ; davantage de commandes directes en façade],
  ),
  kind: table,
)

Sur le Matrix-1000, les banques #strong[0] et #strong[1] sont réinscriptibles (mémoire utilisateur). Les banques #strong[2 à 9] sont en lecture seule (mémoire d’usine) : on y consulte les sons d’origine, on ne les écrase pas.

== Principe de base du Matrix-Control
<principe-de-base-du-matrix-control>

Le Matrix-Control agit comme une télécommande MIDI à l’écran — boutons, curseurs, menus et afficheurs — en échangeant des messages MIDI « System Exclusive » (SysEx) avec la machine. Le logiciel ne produit pas de son : celui-ci est toujours généré par votre synthé. Le chemin audio (sortie du synthé vers votre système d’écoute) se règle dans la configuration matérielle ; le détail figure à la #link(<4-connecter-le-synthé-établir-la-communication-midi>)[section 4].

Vous pouvez utiliser le Matrix-Control :

- #strong[En tant qu’application autonome] (Standalone), sans DAW
- #strong[En tant que plugin dans un DAW] (Ableton Live, Logic Pro, Reason Studios, Bitwig Studio, Cubase, Reaper, GarageBand, etc.), ouvert comme un instrument virtuel qui pilote le synthé en MIDI

Dès que les connexions MIDI sont opérationnelles, le Matrix-Control demande au synthé de s’identifier : le badge `DEVICE` (en bas à droite) montre le modèle détecté, ou `NOT CONNECTED` si la liaison n’est pas encore établie — détail au #link(<panneau-footer>)[panneau FOOTER].

== Formats de fichiers pris en charge
<formats-de-fichiers-pris-en-charge>

Le Matrix-Control s’appuie #strong[nativement] sur le format standard `.syx` (fichiers SysEx) pour les Patches et les Masters, à la sauvegarde comme au chargement de données. Les fichiers `.syx` générés peuvent également être renvoyés au synthé à l’aide d’un utilitaire SysEx classique — par exemple #link("https://www.snoize.com/SysExLibrarian/")[SysEx Librarian] (macOS) ou #link("https://www.midiox.com/")[MIDI-OX] (Windows) — sans ouvrir ni installer le Matrix-Control. C’est pratique si vous voulez seulement charger un Patch ou un Master depuis un autre ordinateur (réécoute rapide, restitution d’une sauvegarde, machine de scène non équipée du Matrix-Control, etc.).

Le partage entre possesseurs de Matrix-1000, Matrix-6 ou Matrix-6R est tout aussi simple : vous envoyez par e-mail, ou mettez en ligne, un dossier ou une archive ZIP de Patches et de Masters. Le destinataire n’a #strong[pas] besoin d’installer le Matrix-Control pour transmettre ces `.syx` au synthé ; un utilitaire SysEx et une interface MIDI suffisent.

Pour la #strong[rétrocompatibilité] avec le #emph[Matrix-1000 Editor], il lit également les anciens formats `.m1kp` (Patch) et `.m1km` (Master). Ces fichiers restent pris en charge au chargement ; la sauvegarde depuis le Matrix-Control produit en revanche un `.syx` (le `.m1kp` ou `.m1km` d’origine n’est pas réécrit). Le détail d’usage figure aux #link(<11-gérer-les-patches-dans-lordinateur>)[sections 11] et #link(<16-gérer-les-paramètres-master-du-synthé>)[16].

== Crédits et contacts
<crédits-et-contacts>

Cliquez sur le logo `MATRIX-CONTROL` puis le menu `ABOUT…`. La version du Matrix-Control ainsi que les coordonnées du développeur sont indiquées ici.

#shot("01-about-window.png", [Fenêtre ABOUT du Matrix-Control.], width: 75%)

= 2. Équipements nécessaires
<2-équipements-nécessaires>

== Matériel
<matériel>

- Un synthétiseur Oberheim #strong[Matrix-1000], #strong[Matrix-6] ou #strong[Matrix-6R]
- Une interface MIDI : boîtier USB-MIDI dédié, ou interface audio équipée de connecteurs MIDI au format DIN 5 broches, selon votre installation
- #strong[Deux câbles MIDI] au format #strong[DIN 5 broches] pour une communication #strong[bidirectionnelle] (ordinateur ↔ synthé) :
  - De l’ordinateur #strong[vers] le synthé (pour transmettre les patches et les réglages globaux « Master »)
  - Du synthé #strong[vers] l’ordinateur (afin que le Matrix-Control puisse reconnaître la machine, lire le patch courant, etc.)
- Un #strong[chemin audio] : sortie du synthé vers une entrée d’interface audio, une table de mixage ou des enceintes (schéma et réglages à la #link(<4-connecter-le-synthé-établir-la-communication-midi>)[section 4])

== Ordinateur
<ordinateur>

#figure(
  table(
    columns: (auto, 1fr),
    table.header([Système], [Ce que vous pouvez installer]),
    [#strong[macOS] (Apple Silicon ou Intel)], [Application autonome, plugin VST3, plugin AU],
    [#strong[Windows] 10 ou 11], [Application autonome, plugin VST3],
    [#strong[Linux] (Ubuntu 24.x / 26.x ou proche)], [Application autonome, plugin VST3],
  ),
  kind: table,
)

== Logiciels
<logiciels>

- Le Matrix-Control (application autonome et / ou plugins fournis lors du téléchargement) :
  - #strong[Soit] uniquement l’application autonome — un DAW n’est alors #strong[pas] nécessaire
  - #strong[Soit] un DAW (Ableton Live, Bitwig Studio, Logic Pro, Cubase, Reason, Reaper, GarageBand, etc.) si vous voulez utiliser le plugin VST3 ou AU

L’interface du Matrix-Control est exclusivement en #strong[anglais] : ce manuel traduit et explique chaque section au fil de la lecture.

= 3. Installer le Matrix-Control
<3-installer-le-matrix-control>

Cette section sert uniquement à #strong[copier les fichiers] aux bons emplacements sur votre ordinateur. Ne lancez pas encore le Matrix-Control, branchez d’abord le synthé (#link(<4-connecter-le-synthé-établir-la-communication-midi>)[section 4]), et seulement ensuite ouvrez le logiciel (#link(<5-lancer-le-matrix-control>)[section 5]).

== Installation en mode manuel
<installation-en-mode-manuel>

Le Matrix-Control est livré dans une #strong[archive ZIP], et volontairement sans assistant d’installation du type « Suivant → Suivant → Terminer ». Vous extrayez donc l’archive, puis vous copiez vous-même l’application et/ou les plugins aux emplacements habituels de votre système (détail ci-dessous selon macOS, Windows ou Linux).

#strong[Pourquoi cette installation « à la main » ?] Le Matrix-Control est mis gratuitement à disposition de la communauté. Un programme payant chez Apple (notarisation) ou Microsoft (signature éditeur Windows) permettrait un installeur « officiel », une copie automatique des fichiers aux bons endroits, et une certification reconnue par le système. Ces frais annuels ne font pas partie du projet : ils n’apporteraient rien au fonctionnement du logiciel. En contrepartie, au premier lancement, macOS ou Windows peuvent afficher un avertissement de sécurité (« développeur non identifié », fichier « endommagé », SmartScreen…). Ce comportement est #strong[attendu] : ce n’est en principe ni un virus, ni un défaut du Matrix-Control. Les sous-sections par système indiquent comment lever ces blocages le moment venu.

== Contenu de l’archive ZIP
<contenu-de-larchive-zip>

Selon votre système, l’archive ZIP contient :

- l’#strong[application autonome] (Standalone)
- le #strong[plugin VST3] (macOS, Windows, Linux)
- sur #strong[macOS seulement] : le #strong[plugin AU] (`.component`)
- un dossier #strong[Documentation/] (ce manuel utilisateur et, pour le Matrix-1000, le PDF #emph[Oberheim Matrix-1000 – Factory Patch Names], fourni avec le manuel et les exécutables dans l’archive ZIP ; d’autres documents peuvent aussi l’accompagner)

== Installer sous macOS
<installer-sous-macos>

Voici les emplacements où copier les fichiers (le signe `~` désigne votre dossier personnel, par ex. `/Users/VotreNom`) :

#figure(
  table(
    columns: (auto, 1fr),
    table.header([Fichier], [Destination]),
    [Plugin AU (`Matrix-Control.component`)], [`~/Library/Audio/Plug-Ins/Components/`],
    [Plugin VST3 (`Matrix-Control.vst3`)], [`~/Library/Audio/Plug-Ins/VST3/`],
    [Application (`Matrix-Control.app`)], [`/Applications/` (ou à côté du ZIP, si vous préférez)],
  ),
  kind: table,
)

Dans le Finder, le dossier `Library` de votre compte est souvent masqué : menu #strong[Aller] → #strong[Aller au dossier…], puis collez le chemin voulu.

=== Lever le drapeau de quarantaine
<lever-le-drapeau-de-quarantaine>

Cette étape est #strong[souvent nécessaire] après un téléchargement (navigateur, GitHub…). macOS peut indiquer que l’application ou le plugin est « endommagé » / #emph[damaged]. Dans ce cas, ouvrez l’application #strong[Terminal] du Mac (Spotlight → `Terminal`, ou Applications → Utilitaires), tapez `xattr -cr` suivi d’un espace sans valider, puis glissez-déposez depuis le Finder chacun des fichiers que vous avez copiés (`Matrix-Control.app`, `Matrix-Control.vst3`, `Matrix-Control.component`). Séparez-les par un espace, omettez ce que vous n’avez pas installé, puis validez avec Entrée. Si la commande réussit, le Terminal n’affiche en général rien de plus — c’est normal. Vous n’aurez plus besoin du Terminal pour la suite.

Exemple de ligne (adaptez les chemins si besoin) :

#raw(block: true, lang: "bash", "xattr -cr /Applications/Matrix-Control.app \\\n  ~/Library/Audio/Plug-Ins/VST3/Matrix-Control.vst3 \\\n  ~/Library/Audio/Plug-Ins/Components/Matrix-Control.component")

Quand vous ouvrirez l’application Matrix-Control pour la première fois (#link(<5-lancer-le-matrix-control>)[section 5]), si macOS la bloque (développeur non identifié, ou message du type « Apple n’a pas pu vérifier… »), essayez d’abord de l’ouvrir une fois, puis allez dans #strong[Réglages Système] → #strong[Confidentialité et sécurité], descendez jusqu’à la section #strong[Sécurité], et cliquez #strong[Ouvrir quand même]. Ce bouton reste disponible pendant environ une heure après la tentative ; s’il a disparu, rouvrez l’application une fois, puis revenez dans ce panneau. Confirmez avec votre mot de passe ou Touch ID. Depuis #strong[macOS Sequoia], l’ancien contournement clic droit → #strong[Ouvrir] ne suffit plus.

== Installer sous Windows
<installer-sous-windows>

#figure(
  table(
    columns: (auto, 1fr),
    table.header([Fichier], [Destination]),
    [Plugin VST3 (`Matrix-Control.vst3`)], [`C:\Program Files\Common Files\VST3\` (souvent réservé aux administrateurs)],
    [Application (`Matrix-Control.exe`)], [L’emplacement de votre choix],
  ),
  kind: table,
)

Si Windows refuse la copie du VST3 (accès refusé / droits administrateur), ce n’est pas bloquant. Placez alors le fichier dans un dossier que vous contrôlez — par exemple `C:\Users\VotreNom\Documents\VST3\` — ou dans un dossier de plugins déjà utilisé par votre DAW, puis #strong[ajoutez ce dossier] dans les préférences plugins du DAW avant de rescanner (#link(<rescanner-les-plugins-dans-le-daw>)[section 5]).

Quand vous lancerez l’application Matrix-Control pour la première fois (#link(<5-lancer-le-matrix-control>)[section 5]), #strong[SmartScreen] peut afficher « Windows a protégé votre PC ». Cliquez #strong[Informations complémentaires] (lien souvent discret en bas à gauche), puis #strong[Exécuter quand même]. Acceptez une éventuelle confirmation administrateur.

== Installer sous Linux
<installer-sous-linux>

#figure(
  table(
    columns: (auto, 1fr),
    table.header([Fichier], [Destination]),
    [Plugin VST3 (`Matrix-Control.vst3`)], [`~/.vst3/` (dossier souvent masqué ; créez-le s’il n’existe pas)],
    [Application (binaire `Matrix-Control`)], [L’emplacement de votre choix],
  ),
  kind: table,
)

Utilisez le raccourci clavier Ctrl+H pour afficher les fichiers cachés dans le gestionnaire de fichiers (Nautilus sous Ubuntu). Variante en ligne de commande : `mkdir -p ~/.vst3` puis copiez le `.vst3` dedans.

Si Linux refuse de lancer l’application autonome (« Permission denied »), rendez le fichier exécutable une fois : dans le Terminal, tapez `chmod +x` suivi d’un espace, glissez-déposez le binaire `Matrix-Control`, puis Entrée.

Les fichiers sont en place. Passez à la #link(<4-connecter-le-synthé-établir-la-communication-midi>)[section 4] pour brancher le synthé, puis à la #link(<5-lancer-le-matrix-control>)[section 5] pour ouvrir le Matrix-Control.

= 4. Connecter le synthé, établir la communication MIDI
<4-connecter-le-synthé-établir-la-communication-midi>

C’est l’étape la plus importante côté matériel — à faire #strong[avant] d’ouvrir le Matrix-Control. Tant que le synthé n’est pas reconnu, une grande partie de l’éditeur reste indisponible (fenêtre grisée) ; et sans sortie audio branchée, vous n’entendrez pas vos changements. Vous pourrez encore peaufiner vos ports MIDI pendant l’assistant `GETTING STARTED` (#link(<6-assistant-de-premier-lancement>)[section 6]).

== Exemple de câblage
<exemple-de-câblage>

Voici un exemple de branchement courant : le synthé échange le MIDI dans les #strong[deux] sens avec une interface audio/MIDI, et renvoie son audio vers une entrée ligne de cette interface. L’ordinateur (DAW + Matrix-Control) dialogue en USB avec l’interface audio/MIDI et un clavier maître ou contrôleur MIDI (facultatif), également connecté en USB à l’ordinateur.

Les connecteurs et les boîtiers (interface audio/MIDI, interface MIDI dédiée, etc.) dépendent de votre installation ; le schéma ci-dessous indique surtout le #strong[sens] des liaisons à respecter.

#shot("04-midi-audio-cabling.png", [Exemple de câblage MIDI et audio (clavier maître facultatif).])

Dans l’ordre, côté matériel :

+ #strong[MIDI OUT] de l’interface / de l’ordinateur → #strong[MIDI IN] du synthé
+ #strong[MIDI OUT] du synthé → #strong[MIDI IN] de l’interface / de l’ordinateur (les #strong[deux] sens sont obligatoires)
+ #strong[Sortie audio] du synthé → entrée de votre interface audio, table de mixage ou enceintes
+ Allumez le synthé et votre interface audio/MIDI
+ Vérifiez que le canal MIDI du synthé est cohérent avec celui que vous utiliserez pour jouer et éditer. Sur un #strong[Matrix-1000], vous pourrez aussi le régler dans `MASTER EDIT` → `MIDI` → `CHANNEL`. Sur un #strong[Matrix-6] ou #strong[Matrix-6R], `MASTER EDIT` est grisé : le canal se règle #strong[uniquement en façade] (voir le manuel Oberheim de la machine)

Réservez une #strong[paire de ports MIDI dédiée] au synthé (entrée + sortie). Cela évite que d’autres appareils du home studio reçoivent les messages SysEx du synthé, et que celui-ci soit perturbé par le trafic MIDI d’une autre machine.

== Sélection des ports MIDI
<sélection-des-ports-midi>

Vous réglerez ces ports dans l’assistant `GETTING STARTED` (#link(<6-assistant-de-premier-lancement>)[section 6]), puis vous pourrez les revoir dans `SETTINGS…` → `MIDI & DEVICE` — détail dans #link(<20-préférences-du-logiciel>)[section 20].

#figure(
  table(
    columns: (auto, 1fr),
    table.header([Libellé], [Rôle]),
    [`SYNTH FROM`], [Port MIDI #strong[depuis] le synthé (branché sur son MIDI OUT). Si rien n’est choisi : `NO INPUT`],
    [`SYNTH TO`], [Port MIDI #strong[vers] le synthé (branché sur son MIDI IN). Si rien n’est choisi : `NO OUTPUT`],
    [`KEYBOARD FROM`], [En #strong[application autonome] : port du clavier maître. Dans la #strong[version plugin] : fixé à `HOST` (notes et CC via le DAW)],
  ),
  kind: table,
)

== Témoins d’activité MIDI
<témoins-dactivité-midi>

Dans le bandeau du haut (`HEADER`), le groupe `MIDI` comporte des #strong[LEDs] `FROM SYNTH`, `TO SYNTH` et `FROM KEYBOARD` qui clignotent lorsque des messages MIDI circulent. Les mêmes voyants se retrouvent dans `SETTINGS…` → `MIDI & DEVICE` : ils aident à sélectionner les bons ports. Quand le Matrix-Control interroge le synthé à intervalle régulier et que celui-ci répond, ou lorsque vous jouez sur le clavier MIDI, le clignotement des LEDs confirme que les ports choisis correspondent au matériel branché.

Dès que les ports sont ouverts, le badge `DEVICE` se met à jour (modèle / EPROM ou état de connexion — #link(<panneau-footer>)[section 7]). Les ports choisis sont mémorisés d’une session à l’autre — voir #link(<21-application-autonome-vs-plugin>)[section 21].

== Plusieurs instances du Matrix-Control
<plusieurs-instances-du-matrix-control>

Si vous avez plusieurs machines (par ex. un #strong[Matrix-1000] et un #strong[Matrix-6R], ou deux #strong[Matrix-1000]), ouvrez #strong[une instance du Matrix-Control par synthé], chacune avec sa propre paire `SYNTH FROM` / `SYNTH TO`. Deux synthés = deux jeux de ports MIDI distincts.

== Synthé non détecté
<synthé-non-détecté>

Si aucun synthé n’est reconnu, un message s’affiche en bas à gauche de la fenêtre et indique :

#callout[#raw("No synth detected - check MIDI cables, Settings > MIDI & DEVICE, and power-cycle your Matrix.")]

Les sections d’édition du Matrix-Control restent alors verrouillées (zone grisée dans la fenêtre principale). C’est voulu : le logiciel n’envoie pas de modifications tant que le synthé n’est pas détecté.

== Windows et ports MIDI déjà en service
<windows-et-ports-midi-déjà-en-service>

Sous Windows, un port MIDI est en principe réservé à une seule application à la fois. Si un autre logiciel l’occupe déjà, fermez-le, ou utilisez un port MIDI virtuel (par exemple #link("https://www.tobias-erichsen.de/software/loopmidi.html")[loopMIDI]) pour partager le flux.

#strong[En version plugin], l’« autre logiciel » est souvent #strong[le DAW lui-même] : s’il a déjà ouvert la même paire de ports (entrées / sorties Track, Sync ou Remote activées sur cette interface), le Matrix-Control ne peut pas les reprendre. Dans les préférences MIDI du DAW, désactivez Track / Sync / Remote pour la paire réservée au synthé, afin que seul le plugin Matrix-Control les ouvre. Sur macOS ou Linux, un DAW et le plugin qui partagent les mêmes ports peuvent aussi provoquer des doublons ou des boucles SysEx : la même précaution s’applique.

Le câblage est prêt. Vous pouvez maintenant ouvrir le Matrix-Control — #link(<5-lancer-le-matrix-control>)[section 5].

= 5. Lancer le Matrix-Control
<5-lancer-le-matrix-control>

Une fois les fichiers installés (#link(<3-installer-le-matrix-control>)[section 3]) et le synthé branché (#link(<4-connecter-le-synthé-établir-la-communication-midi>)[section 4]), ouvrez le Matrix-Control — en #strong[application autonome], ou en #strong[plugin] dans votre DAW habituel.

== Application autonome
<application-autonome>

+ Lancez l’application #strong[Matrix-Control]
+ Au premier lancement, l’assistant `GETTING STARTED` s’ouvre automatiquement — détail à la #link(<6-assistant-de-premier-lancement>)[section 6]
+ Vous pourrez ensuite revoir les réglages dans `SETTINGS…` — détail à la #link(<20-préférences-du-logiciel>)[section 20]

Sous macOS ou Windows, un avertissement de sécurité peut apparaître : suivez les indications de la #link(<installer-sous-macos>)[section 3] ou #link(<installer-sous-windows>)[section 3 — Windows].

== DAW et plugin
<daw-et-plugin>

+ Créez une piste #strong[MIDI / instrument]
+ Chargez le #strong[Matrix-Control] comme instrument virtuel (après le #link(<rescanner-les-plugins-dans-le-daw>)[rescan] des plugins, si besoin)
+ Au premier lancement, l’assistant `GETTING STARTED` s’ouvre automatiquement — détail à la #link(<6-assistant-de-premier-lancement>)[section 6]
+ Assurez-vous que la piste peut envoyer et recevoir du MIDI vers / depuis votre interface (selon votre DAW)
+ Pour l’écoute : prévoyez également une #strong[piste audio] séparée pour le retour audio du synthé — détail ci-dessous

=== Jouer et éditer le synthé depuis un DAW
<jouer-et-éditer-le-synthé-depuis-un-daw>

Dans la version plugin, le Matrix-Control se comporte comme un #strong[instrument virtuel] : vous le chargez sur une piste MIDI / instrument, vous jouez depuis le clavier maître quand cette piste est #strong[armée], et `KEYBOARD FROM` reste sur `HOST`. Particularité importante : le plugin #strong[ne sort pas le son] du synthé — celui-ci arrive sur une #strong[piste audio séparée], branchée sur la sortie de la machine via votre interface.

Deux flux MIDI coexistent au sein du Matrix-Control :

- #strong[Jouer] — les notes MIDI (et autres messages de jeu tels que les contrôleurs continus ou « CC ») suivent l’armement de la piste Matrix-Control, comme pour un instrument virtuel classique
- #strong[Éditer] — la liaison `SYNTH FROM` / `SYNTH TO` avec le synthé reste #strong[active en permanence], que la piste MIDI soit armée ou non. Vous pouvez donc éditer à l’écran sans vous soucier de l’armement, ce qui s’avère très pratique au quotidien

=== Exemple dans Ableton Live
<exemple-dans-ableton-live>

+ Créez une piste #strong[MIDI] (ou Instrument) et chargez le plugin #strong[Matrix-Control]
+ Armez la piste (ou activez le monitoring MIDI) pour jouer le son du synthé
+ Choisissez votre clavier maître comme entrée MIDI, ou laissez « All Ins » si c’est votre unique clavier
+ Créez une piste #strong[audio] branchée sur la sortie du synthé via votre interface, et réglez l’option #strong[Monitor] sur #strong[In]
+ Jouez quand la piste Matrix-Control est armée ; éditez à tout moment grâce à `SYNTH FROM` / `SYNTH TO` actifs en permanence

Par prudence — et en jeu live devant une audience, c’est indispensable — baissez le fader de la piste du Matrix-Control à #strong[-inf]. Le plugin est conçu pour être totalement silencieux en sortie ; fermer le fader offre toutefois une double sécurité et évite tout risque de bruit ou de routage malencontreux sur un gros système de sonorisation. Le son en provenance du synthé se gère sur la piste audio dédiée au monitoring : vous en gardez le contrôle comme pour n’importe quelle autre piste du projet.

#shot("05-matrix-control-in-daw.png", [Exemple dans Ableton Live : piste MIDI `Matrix-Control` (fader à #strong[-inf]), piste audio du synthé avec #strong[Monitor : In].])

=== Autres DAW
<autres-daw>

Dans Logic Pro, Reason Studios, Bitwig Studio, Cubase, Reaper, etc., le principe est le même : piste MIDI / instrument pour le Matrix-Control (armée pour jouer), piste audio séparée pour le retour du synthé, et édition toujours active via `SYNTH FROM` / `SYNTH TO`. Cherchez l’équivalent de #strong[Monitor : In] — l’écoute permanente de l’entrée (également appelée « input monitoring »). Si votre DAW n’offre pas cette option, maintenez la piste audio armée. Gardez également le fader de la piste Matrix-Control à #strong[-inf], en particulier lors d’une performance live.

=== Rescanner les plugins dans le DAW
<rescanner-les-plugins-dans-le-daw>

Après la copie des fichiers (#link(<3-installer-le-matrix-control>)[section 3]), ouvrez les préférences de votre DAW (Plugins / VST / VST3 / Audio Units) et lancez un #strong[rescan] (ou « Actualiser »). Sans cette étape, les fichiers peuvent être correctement placés sur le disque tout en restant invisibles dans la liste des instruments. Si vous avez choisi un dossier VST3 non standard sous Windows, ajoutez-le d’abord dans ces préférences.

= 6. Assistant de premier lancement
<6-assistant-de-premier-lancement>

== Une aide à la configuration du Matrix-Control
<une-aide-à-la-configuration-du-matrix-control>

Au premier lancement, le Matrix-Control ouvre automatiquement l’assistant `GETTING STARTED`. Celui-ci est organisé en plusieurs étapes et vous aide à configurer l’essentiel avant d’éditer votre synthé : taille de la fenêtre (`UI SCALE`), apparence graphique (`SKIN`), ports MIDI vers / depuis le synthé, clavier maître éventuel, et — en application autonome — chemin d’écoute audio. Rien n’est définitif : vous pourrez tout revoir par la suite dans la fenêtre `SETTINGS…`.

#shot("06-getting-started-intro.png", [Fenêtre `GETTING STARTED` à l’étape d’introduction.], width: 50%)

== Étapes de configuration
<étapes-de-configuration>

L’écran d’accueil de l’assistant propose un bouton `CONTINUE` pour démarrer les réglages (recommandé), et un bouton `CONFIGURE LATER` si vous préférez configurer plus tard. Avec `CONTINUE`, l’assistant enchaîne :

#figure(
  table(
    columns: (auto, auto, 1fr),
    table.header([Étape], [À l’écran], [Ce que vous faites]),
    [`STEP 1`], [`USER INTERFACE`], [Choisir une taille de fenêtre (`UI SCALE`) et une apparence graphique (`SKIN`)],
    [`STEP 2`], [`SYNTH COMMUNICATION`], [Sélectionner les ports MIDI pour une communication bidirectionnelle avec le synthé (`SYNTH FROM` / `SYNTH TO`), puis indiquer le type d’EPROM installée dans la machine (`EPROM TYPE`)],
    [`STEP 3`], [`MIDI KEYBOARD`], [Sélectionner un clavier maître MIDI (facultatif, détail ci-dessous)],
    [`STEP 4`], [`AUDIO`], [Écoute du synthé (application autonome seulement — détail ci-dessous)],
  ),
  kind: table,
)

Le type d’EPROM conditionne la fluidité des échanges SysEx et, sur Matrix-1000, l’accès à certains contrôles Master. Vous pourrez le revoir à tout moment dans `SETTINGS…` → `MIDI & DEVICE` — détail à la #link(<onglet-midi-device>)[section 20]. Sur un #strong[Matrix-6] ou #strong[Matrix-6R], le badge reste souvent sur `UNKNOWN` : ce n’est pas bloquant ; laissez `EPROM TYPE` sur `UNKNOWN` (ou `FACTORY` si l’assistant l’impose) — les options `GLIGLI` / `TAUNTEK` / `UNTERGEEK` concernent le Matrix-1000.

Après l’étape d’introduction, naviguez avec `PREVIOUS` et `NEXT`, puis `FINISH` à la dernière étape. Vous pouvez avancer même si le synthé n’est pas encore reconnu : vérifiez le câblage de la #link(<4-connecter-le-synthé-établir-la-communication-midi>)[section 4] si besoin, et réglez les ports ici ou dans `SETTINGS…`.

== Clavier maître MIDI
<clavier-maître-midi>

- #strong[Application autonome :] la liste `KEYBOARD FROM` sert à choisir le port MIDI correspondant à votre clavier maître. Si vous possédez un Matrix-6 et que vous jouez directement sur son clavier, ou si vous ne souhaitez pas utiliser de clavier maître, vous pouvez sauter cette étape en cliquant sur `SKIP`
- #strong[Version plugin :] les notes MIDI proviennent directement du DAW, il n’y a donc rien à régler ici (`KEYBOARD FROM` est fixé à `HOST`). Des exemples de branchement figurent à la #link(<jouer-et-éditer-le-synthé-depuis-un-daw>)[section 5]

== Monitoring audio
<monitoring-audio>

=== Application autonome
<monitoring-audio-application-autonome>

L’étape `AUDIO` demande de choisir une interface (`DRIVER TYPE` / périphérique) et les canaux d’écoute `AUDIO FROM` pour récupérer le son provenant du synthé. Vous pourrez revoir ces réglages — et le `INPUT GAIN` du bandeau — dans la fenêtre `SETTINGS…` → `AUDIO` (#link(<onglet-audio>)[section 20]). Le bouton `PLAY TEST TONE` de cet onglet envoie un court signal de test dans vos enceintes ou votre casque : il sert à vérifier rapidement que la chaîne d’écoute de l’application autonome fonctionne, indépendamment du synthé.

Vous pouvez #strong[également] écouter le synthé en monitoring direct sur votre interface audio, lorsqu’elle dispose de cette fonction (souvent appelée « Direct Monitoring »). Le son arrive alors à latence nulle, sans passer par le Matrix-Control. Dans ce cas, laissez `AUDIO FROM` sur `NO INPUT`, sinon vous entendrez le même signal deux fois — une fois en direct sans latence, une fois via le logiciel avec une latence non nulle.

Sous #strong[macOS], autorisez Matrix-Control dans #strong[Réglages Système] → #strong[Confidentialité et sécurité] → #strong[Microphone] si le système le demande : sans cette autorisation, l’entrée audio reste muette alors que `PLAY TEST TONE` (sortie) peut encore fonctionner. Sous #strong[Windows], vérifiez aussi les paramètres de confidentialité du microphone si l’entrée reste silencieuse.

=== Version plugin
<monitoring-audio-version-plugin>

L’assistant s’arrête après l’étape Clavier maître ; il n’y a pas d’étape `AUDIO`. Le DAW gère l’audio de la session : écoutez le synthé sur une piste audio séparée — exemples à la #link(<jouer-et-éditer-le-synthé-depuis-un-daw>)[section 5]

== Terminer / relancer l’assistant
<terminer-relancer-lassistant>

`CONFIGURE LATER` ferme l’assistant : vous terminez la configuration dans `SETTINGS…` (ports MIDI, apparence, écoute audio en application autonome — #link(<20-préférences-du-logiciel>)[section 20]). Le Matrix-Control peut rappeler l’assistant #strong[une fois] au prochain lancement ; ensuite il ne s’ouvre plus automatiquement.

Pour le relancer ou empêcher l’ouverture au démarrage : `SETTINGS…` → `GETTING STARTED` → `SETUP WIZARD` (`SHOW WHEN INCOMPLETE`, `NEVER SHOW AT LAUNCH`, ou `RUN SETUP AGAIN`). L’apparence se règle aussi via le menu du logo (#link(<19-skin-et-taille-de-la-fenêtre>)[section 19]) ; le détail des onglets est à la #link(<20-préférences-du-logiciel>)[section 20].

Quand la configuration est en place, prenez un instant pour #link(<7-fenêtre-principale-du-matrix-control>)[vous repérer dans la fenêtre principale].

= 7. Fenêtre principale du Matrix-Control
<7-fenêtre-principale-du-matrix-control>

== Vue d’ensemble
<vue-densemble>

La fenêtre principale du logiciel s’articule en trois panneaux horizontaux. En haut se trouve le `HEADER`, au centre, le panneau principal `BODY` (structuré en trois grandes colonnes d’édition) et en bas, le `FOOTER` (messages / aide et badge `DEVICE`). Le schéma simplifié ci-dessous en donne une vue d’ensemble.

Dans ce manuel, #strong[Section] désigne un grand bloc (`PATCH EDIT`, `MATRIX MODULATION`…), #strong[Module] un bloc fonctionnel (`DCO 1`, `BANK UTILITY`…), et #strong[Afficheur] une zone graphique (enveloppes, Track Generator, `PATCH NAME`). Le reste du vocabulaire est dans le #link(<lexique>)[lexique].

#raw(block: true, lang: "", " +--------------------------------------------------------------------------------+
 | Logo MATRIX-CONTROL | UNDO/REDO | LEDs MIDI + PANIC | (Standalone: INPUT GAIN) | <- HEADER
 +--------------------------------------------------------------------------------+
 |                          |                              |                      |
 |    PATCH EDIT            |    MATRIX MODULATION         |    MASTER EDIT       |
 |    - 10 modules son :    |    (10 bus de modulation)    |    (Matrix-1000      |
 |      DCO, VCF, ENV…      |------------------------------|     uniquement ;     |
 |    - 5 afficheurs :      |    PATCH MANAGER             |     grisé sur        | <- BODY
 |      - 3 Enveloppes      |    - INTERNAL PATCHES        |     Matrix-6/6R)     |
 |      - Track Generator   |    - COMPUTER PATCHES        |                      |
 |      - 1 PATCH NAME      |    - BANK UTILITY            |                      |
 |                          |    - PATCH MUTATOR           |                      |
 +--------------------------------------------------------------------------------+
 | Messages/aide utilisateur                 Badge DEVICE (modèle + EPROM / état) | <- FOOTER
 +--------------------------------------------------------------------------------+")

== Panneau HEADER
<panneau-header>

- Logo `MATRIX-CONTROL` (clic → menu : `UI SCALE`, `SKIN`, `SETTINGS…`, `ABOUT…`)
- Groupe `EDIT` avec boutons `UNDO` / `REDO` — détail à la #link(<17-annuler-rétablir-un-réglage>)[section 17]
- Groupe `MIDI` avec LEDs `FROM SYNTH` / `TO SYNTH` / `FROM KEYBOARD` et bouton `PANIC` — détail à la #link(<18-couper-les-notes-midi-coincées>)[section 18]
- En application autonome seulement : groupe `AUDIO` avec réglage `INPUT GAIN` et indicateur de niveau crête pour le monitoring audio du synthé (l’interface d’écoute se règle dans `SETTINGS…` → `AUDIO`)

== Panneau BODY
<panneau-body>

Le panneau est structuré en trois grandes colonnes d’édition :

#figure(
  table(
    columns: (auto, 1fr),
    table.header([Colonne], [Contenu]),
    [#strong[Gauche :]#linebreak()`PATCH EDIT`], [Modules de synthèse (DCO, VCF, ENV…) et afficheurs interactifs (enveloppes, Track Generator, `PATCH NAME`)],
    [#strong[Centre :]#linebreak()`MATRIX MODULATION`#linebreak()`PATCH MANAGER`], [`MATRIX MODULATION` (dix bus de modulation) puis `PATCH MANAGER` (`INTERNAL PATCHES`, `COMPUTER PATCHES`, `BANK UTILITY`, `PATCH MUTATOR`)],
    [#strong[Droite :]#linebreak()`MASTER EDIT`], [Réglages globaux « Master » du Matrix-1000 (colonne grisée sur Matrix-6/6R)],
  ),
  kind: table,
)

== Panneau FOOTER
<panneau-footer>

- #strong[À gauche :] messages utilisateur et une aide contextuelle (cette dernière apparaît au survol d’un élément de l’interface)
- #strong[À droite :] badge `DEVICE` — en cas de succès, le #strong[modèle] du synthé (par ex. « Matrix-1000 ») et, quand le logiciel l’obtient, une indication sur la version de l’#strong[EPROM] ; sur Matrix-6 et Matrix-6R, le badge affiche `Matrix-6/6R` sans numéro de version (ces machines renvoient moins d’informations MIDI qu’un Matrix-1000) ; sinon un état de connexion (`NOT CONNECTED`, parfois `UNKNOWN`)

Si une machine de la famille Oberheim « Matrix » est bien branchée mais #strong[n’est pas un modèle pris en charge], l’édition reste verrouillée et un message en bas de fenêtre l’explique. Changez alors les ports dans `SETTINGS…` → `MIDI & DEVICE`, ou branchez un Matrix-1000 / Matrix-6 / Matrix-6R.

= 8. Autoriser l’écriture dans le synthé
<8-autoriser-lécriture-dans-le-synthé>

== Patches et Master : ce qui est concerné
<patches-et-master-ce-qui-est-concerné>

Avant de parcourir les banques, d’enregistrer un patch (`STORE`) ou de charger un Master, un point important : #strong[écrire dans la machine] n’est possible que si la mémoire du synthé l’autorise. Sinon, l’enregistrement peut sembler « cassé » alors que tout le reste de l’édition fonctionne.

Sont notamment concernés :

- l’enregistrement d’un patch (`STORE`) et le collage / l’import vers la mémoire
- certaines actions du `PATCH MUTATOR` qui envoient une variation au synthé
- le chargement d’un fichier Master vers la machine (Matrix-1000 uniquement)

== Matrix-1000
<matrix-1000>

=== Autoriser dans le Matrix-Control
<autoriser-dans-le-matrix-control>

Dans `MASTER EDIT` → `MISC` :

#figure(
  table(
    columns: (auto, 1fr),
    table.header([Réglage], [Effet]),
    [`MEMORY PROTECT`], [Empêche d’écrire des patches. Si `STORE` ne produit aucun enregistrement apparent, vérifiez ici d’abord],
    [`BANK LOCK`], [Garde la saisie de patch en façade du Matrix-1000 dans la banque courante. Le point décimal de l’afficheur s’allume quand il est actif. Il n’empêche pas `STORE`.],
  ),
  kind: table,
)

Pour enregistrer, travaillez de préférence sur une banque Utilisateur `0` ou `1`. Le détail des autres réglages Master figure à la #link(<16-gérer-les-paramètres-master-du-synthé>)[section 16].

=== Autoriser en façade du synthé
<autoriser-en-façade-du-synthé>

Vous pouvez également gérer la protection mémoire #strong[sur la façade] du Matrix-1000 : #strong[Select] → #strong[Ext Funct] → bouton #strong[6], puis `Pon` (Memory Protect ON) ou `Pof` (Memory Protect OFF). Le détail de cette procédure figure dans le manuel Oberheim du Matrix-1000.

=== Banques d’usine 2–9
<banques-dusine-2-9>

Les banques #strong[2–9] (patches d’usine) sont en lecture seule : `INIT`, `PASTE` et `STORE` y restent grisés dans l’éditeur. Vous pouvez les consulter et les copier, mais pas les écraser depuis le Matrix-Control.

== Matrix-6 / Matrix-6R
<matrix-6-matrix-6r>

Mettez l’interrupteur #strong[Memory Protect] à l’arrière sur #strong[Off] pour pouvoir `STORE`. `MASTER EDIT` est grisé : canal MIDI et réglages globaux se font #strong[sur la machine] (manuel Oberheim). En mode #strong[SPLIT] (ou Dual), la machine joue deux patches, mais le Matrix-Control n’édite que le #strong[patch courant] : changez de partie #strong[en façade], puis cliquez le titre `INTERNAL PATCHES` pour resynchroniser.

= 9. Gérer les banques, transférer des patches
<9-gérer-les-banques-transférer-des-patches>

Le module `BANK UTILITY` regroupe deux familles de gestes : #strong[changer de banque] (Matrix-1000) et #strong[transférer des patches en lot] — copie / collage d’une banque, ou import / export vers un dossier de patches sur l’ordinateur.

Sur #strong[Matrix-6/6R], il n’y a pas de banques. Les boutons `0`–`9`, ainsi que `COPY` et `PASTE`, sont donc grisés — vous pouvez passer directement aux sous-sections #strong[Exporter] et #strong[Importer]. `IMPORT` et `EXPORT` restent utiles : ils permettent d’échanger les 100 patches de la machine avec un dossier sur l’ordinateur (dossier `PATCHES`).

#strong[Avant d’écrire] dans la machine avec `PASTE` ou `IMPORT`, sauvegardez d’abord ce que vous voulez garder car ces opérations peuvent écraser la mémoire du synthé. Utilisez `SAVE AS` dans `COMPUTER PATCHES` (#link(<11-gérer-les-patches-dans-lordinateur>)[section 11]), ou un `EXPORT` de banque pour sauvegarder vos patches internes.

Pendant une session, changez de banque #strong[depuis le Matrix-Control], pas depuis la façade du synthé. Un changement de banque, de patch ou de `BANK LOCK` fait à la main sur la machine peut laisser l’écran de l’éditeur en décalage avec ce qui est réellement sélectionné. Pour resynchroniser, cliquez le titre `INTERNAL PATCHES` (recharge le patch courant). `BANK LOCK` se trouve dans `MASTER EDIT` → `MISC`, pas dans `BANK UTILITY` — voir #link(<8-autoriser-lécriture-dans-le-synthé>)[section 8].

== Sélectionner une banque
<sélectionner-une-banque>

Sur Matrix-1000, les boutons `0`–`9` sélectionnent la banque active. Le Matrix-Control bascule alors sur cette banque, puis #strong[relit] le patch courant — avec la confirmation `Unsaved patch` (#link(<patch-non-enregistré>)[section 12]) si des modifications n’étaient pas encore enregistrées.

Les banques #strong[0] et #strong[1] acceptent l’écriture. Les banques #strong[2]–#strong[9] sont en lecture seule pour le collage et l’import (et pour `INIT` / `PASTE` / `STORE` dans `INTERNAL PATCHES`). Vous pouvez quand même les sélectionner, les copier ou les exporter, mais pas les écraser depuis l’éditeur.

== Copier / coller une banque
<copier-coller-une-banque>

Sur Matrix-1000, `COPY` lit la banque sélectionnée depuis le synthé et la place en mémoire temporaire. `PASTE` l’écrit ensuite dans une autre banque #strong[réinscriptible] (`0` ou `1`).

`PASTE` reste grisé s’il n’y a rien de copié, si la destination est une banque ROM, ou si la destination est la même que la source. Avant d’écrire, une confirmation `Paste bank?` s’affiche ; une barre de progression accompagne ensuite le transfert.

== Exporter une banque
<exporter-une-banque>

`EXPORT` enregistre les 100 patches d’une banque Matrix-1000 (ou de la machine entière sur Matrix-6/6R) sur le disque. Vous choisissez d’abord un #strong[dossier parent] ; le Matrix-Control y crée un sous-dossier `BANK N` (ou `PATCHES` sur Matrix-6/6R). Si ce sous-dossier existe déjà, la boîte `Replace export folder?` propose `CONTINUE` ou `CANCEL`. Les fichiers créés portent des noms du type `P00. NomDuPatch.syx` … `P99.…`.

Une barre de progression accompagne l’export. Si vous annulez en cours de route, les fichiers de ce passage ne sont pas conservés.

== Importer une banque
<importer-une-banque>

Sur Matrix-1000, `IMPORT` remplit la banque RAM sélectionnée (`0` ou `1`). Sur Matrix-6/6R, il écrit les #strong[100 emplacements] de la machine. Choisissez le dossier #strong[qui contient] les fichiers patch (par exemple `BANK 3` ou `PATCHES`), pas le dossier parent situé au-dessus.

Le dossier peut contenir jusqu’à #strong[100] fichiers valides, pris dans l’ordre alphabétique. S’il y en a moins de 100, seuls ces emplacements sont réécrits ; s’il y en a plus, le surplus est ignoré. Pour charger #strong[un seul] fichier dans l’éditeur (sans remplir toute une banque), utilisez `OPEN` dans `COMPUTER PATCHES`.

Avant l’écriture, une confirmation `Import bank?` s’affiche, puis une barre de progression suit le transfert. Sur les banques ROM 2–9, `IMPORT` est grisé.

= 10. Gérer les patches dans le synthé
<10-gérer-les-patches-dans-le-synthé>

Le module `INTERNAL PATCHES` porte sur la #strong[mémoire interne] du synthé. Pour les fichiers de patches stockés sur l’ordinateur, voir #link(<11-gérer-les-patches-dans-lordinateur>)[section 11]. Pour basculer la navigation entre ces deux sources de patches, voir #link(<12-basculer-entre-patches-internes-et-fichiers-syx>)[section 12].

== Naviguer dans les patches
<naviguer-dans-les-patches>

Quand le focus de navigation est sur `INTERNAL PATCHES`, les boutons `<` et `>` font défiler les patches dans la mémoire du synthé. Vous pouvez également double-cliquer le numéro de #strong[patch] (0–99) pour en saisir un directement.

Sur Matrix-1000, le numéro de #strong[banque] est affiché ici pour information. Pour changer de banque, utilisez les boutons `0`–`9` de `BANK UTILITY` (#link(<9-gérer-les-banques-transférer-des-patches>)[section 9]). Sur Matrix-6/6R, il n’y a pas de banques.

== Initialiser le patch courant
<initialiser-le-patch-courant>

`INIT` réinitialise le patch à ses valeurs par défaut (ou au modèle `INIT` que vous avez enregistré dans `SETTINGS…` — #link(<onglet-patch>)[section 20]).

Après un `INIT`, l’afficheur `PATCH NAME` montre le libellé provisoire `* INIT *`. Remplacez-le par un vrai nom (double-clic dans `PATCH NAME`) avant d’enregistrer : ni `STORE` ni `SAVE` / `SAVE AS` n’acceptent de se lancer tant que ce libellé est encore affiché — `SAVE AS` ne suffit pas à lui seul pour renommer. Le détail est à la #link(<nom-des-patches>)[section Nom des patches].

== Copier / coller un patch
<copier-coller-un-patch>

`COPY` copie le patch courant vers le presse-papiers. `PASTE` colle le patch présent dans le presse-papiers vers le patch courant (édition à l’écran) — il faut ensuite utiliser `STORE` pour figer le résultat dans la mémoire du synthé, si vous le souhaitez.

== Enregistrer un patch en mémoire
<enregistrer-un-patch-en-mémoire>

`STORE` enregistre le patch dans l’emplacement courant #strong[du synthé].

== Si l’enregistrement échoue
<si-lenregistrement-échoue>

Si `STORE` ne semble rien enregistrer : sur Matrix-1000, vérifiez `MEMORY PROTECT` (#link(<8-autoriser-lécriture-dans-le-synthé>)[section 8]) ; sur Matrix-6/6R, passez #strong[Memory Protect] sur Off à l’arrière. `BANK LOCK` n’empêche pas `STORE`.

Sur les banques #strong[2–9] (Matrix-1000), `INIT`, `PASTE` et `STORE` sont grisés — #link(<banques-dusine-2-9>)[section 8]. Pour garder un patch d’usine retouché : `SAVE AS` vers un `.syx`, passez en banque `0` ou `1`, rouvrez via `COMPUTER PATCHES`, puis `STORE`.
<cas-des-banques-2-à-9-matrix-1000>

= 11. Gérer les patches dans l’ordinateur
<11-gérer-les-patches-dans-lordinateur>

Le module `COMPUTER PATCHES` gère les patches #strong[en tant que fichiers au format .syx] sur le disque — un patch par fichier. La mémoire du synthé reste du côté `INTERNAL PATCHES` (#link(<10-gérer-les-patches-dans-le-synthé>)[section 10]). `STORE` écrit dans la machine ; ici, `SAVE` et `SAVE AS` écrivent sur le disque de stockage.

#strong[Conseil.] Avant de manipuler les fonctions qui écrivent dans la machine — `STORE`, le `PATCH MUTATOR`, ou un `PASTE` / `IMPORT` de banque — sauvegardez d’abord sur l’ordinateur les patches que vous souhaitez conserver, avec `SAVE AS`.

Pour donner le focus à ce module (titre en rouge, boutons `<` / `>` sur les fichiers du dossier ouvert), cliquez le #strong[titre] `COMPUTER PATCHES` — voir #link(<12-basculer-entre-patches-internes-et-fichiers-syx>)[section 12].

== Naviguer dans un dossier de patches
<naviguer-dans-un-dossier-de-patches>

`OPEN` choisit le dossier de patches (fichiers `.syx` et `.m1kp`). Quand le focus de navigation est sur `COMPUTER PATCHES`, les boutons `<` et `>` parcourent les fichiers de patches contenus dans ce dossier.

Pour une #strong[banque entière], utilisez `BANK UTILITY` (#link(<9-gérer-les-banques-transférer-des-patches>)[section 9]).

== Sauvegarder un patch dans un fichier .syx
<sauvegarder-un-patch-dans-un-fichier-syx>

#figure(
  table(
    columns: (auto, 1fr),
    table.header([Bouton], [Rôle]),
    [`SAVE AS`], [Enregistrer sous un nouveau nom `.syx`],
    [`SAVE`], [Enregistrer en `.syx` (fichier déjà associé, ou même nom de base après un `.m1kp`)],
  ),
  kind: table,
)

`SAVE` / `SAVE AS` écrivent #strong[toujours] un fichier `.syx` — y compris si vous aviez ouvert un `.m1kp` : dans ce cas, `SAVE` crée ou met à jour un `.syx` portant le même nom de base (avec confirmation s’il existe déjà), sans réécrire le `.m1kp` d’origine. Pour un `.m1kp`, le nom montré dans `PATCH NAME` est celui du fichier — voir #link(<formats-de-fichiers-pris-en-charge>)[formats de fichiers].

Si vous renvoyez plus tard un `.syx` sauvé par le Matrix-Control avec un autre outil SysEx, le son arrive dans le #strong[buffer d’édition] du synthé : pratique pour réécouter sans écraser tout de suite un emplacement mémoire. À l’ouverture, le Matrix-Control lit uniquement les patches `.syx` et les anciens `.m1kp` (rétrocompatibilité avec le #emph[Matrix-1000 Editor]) — y compris les patches d’usine ou déjà partagés sous l’un de ces deux formats.

== Glisser-déposer un fichier de patch
<glisser-déposer-un-fichier-de-patch>

Vous pouvez #strong[glisser-déposer] un `.syx` ou un `.m1kp` sur la fenêtre principale pour charger un patch dans l’éditeur. Pendant le survol, l’afficheur `PATCH NAME` indique immédiatement si le dépôt sera accepté : le titre du module devient `LOAD PATCH`, la première ligne montre un aperçu du nom du patch, et `DROP TO LOAD` clignote en dessous. Pour plusieurs fichiers ou un dossier, l’afficheur montre `PATCHES…` avec le même `DROP TO LOAD`.

Pour un fichier invalide (mauvaise extension, contenu illisible ou non reconnu comme patch compatible), l’afficheur montre `********` avec `BAD FILE` — ou `BAD FILES` lorsque plusieurs éléments sont invalides. Le dépôt est alors refusé, et un message en bas de fenêtre l’explique. `OPEN` / `SAVE` portent sur un patch à la fois ; pour une banque entière, restez sur `BANK UTILITY`.

== Nom de fichier et nom interne différents
<nom-de-fichier-et-nom-interne-différents>

Parfois le nom du patch stocké #strong[dans] les données du fichier `.syx` et le #strong[nom du fichier] sur le disque ne coïncident pas. Au chargement, la boîte `Patch name mismatch` demande alors lequel utiliser : `INTERNAL` garde le nom contenu dans le fichier, `FILENAME` prend le nom du fichier, et `CANCEL` annule le chargement. Cela ne s’applique pas aux `.m1kp`. Le choix par défaut se règle dans `SETTINGS…` — voir #link(<onglet-patch>)[section 20].

= 12. Basculer entre patches internes et fichiers .syx
<12-basculer-entre-patches-internes-et-fichiers-syx>

Dans la section `PATCH MANAGER`, le Matrix-Control propose #strong[deux sources] pour charger et parcourir des patches :

- `INTERNAL PATCHES` — la mémoire interne du synthé (#link(<10-gérer-les-patches-dans-le-synthé>)[section 10])
- `COMPUTER PATCHES` — les fichiers .syx sur l’ordinateur (#link(<11-gérer-les-patches-dans-lordinateur>)[section 11])

== Donner le focus de navigation
<donner-le-focus-de-navigation>

Une seule source est active à la fois : `INTERNAL PATCHES` ou `COMPUTER PATCHES`. Les boutons `<` / `>` présents dans les deux modules ne pilotent jamais les deux sources en parallèle : une seule a le #strong[focus de navigation].

Cliquez sur le #strong[titre] `INTERNAL PATCHES` ou `COMPUTER PATCHES` selon la source à parcourir. Le titre passe en #strong[rouge] : ce module a le focus. Le Matrix-Control #strong[recharge aussitôt] le patch courant de cette source — l’emplacement mémoire affiché côté synthé, ou le fichier sélectionné côté ordinateur.

Au survol, le titre change également de couleur pour montrer qu’il est cliquable. Cliquez l’autre titre pour basculer : même logique, avec rechargement du patch courant de la nouvelle source. Si des modifications n’étaient pas encore enregistrées, la boîte `Unsaved patch` peut apparaître avant ce rechargement — détail ci-dessous.

== Naviguer dans la source active
<naviguer-dans-la-source-active>

Les boutons `<` / `>` parcourent uniquement la source qui a le focus (titre en rouge).

== Patch non enregistré
<patch-non-enregistré>

Quand vous changez de patch, de banque, de fichier, ou de source (`INTERNAL PATCHES` / `COMPUTER PATCHES`) alors que des modifications ne sont pas encore enregistrées, le Matrix-Control peut d’abord afficher la boîte `Unsaved patch` :

- `CANCEL` — vous laisse où vous êtes
- `DISCARD` — abandonne les changements
- `STORE`, `SAVE` ou `SAVE AS` — enregistrent selon le contexte (mémoire du synthé ou fichier sur l’ordinateur)

Sur une banque #strong[2–9] (Matrix-1000), `STORE` n’est pas disponible : utilisez `SAVE` / `SAVE AS`, ou passez d’abord en banque `0` / `1` après avoir sauvé le travail sur le disque — voir #link(<cas-des-banques-2-à-9-matrix-1000>)[section 10].

Ce comportement se règle dans `SETTINGS…` (`UNSAVED STATE` — #link(<onglet-patch>)[section 20]). La boîte peut aussi apparaître à la #strong[fermeture] de l’application autonome ou de la fenêtre du plugin : si vous quittez sans enregistrer, les modifications ne sont pas restaurées ensuite (#link(<ce-qui-nest-pas-restauré>)[section 21]). Ensuite seulement, l’éditeur bascule sur le nouvel emplacement et charge le patch correspondant — il ne l’écrit pas automatiquement juste après cette lecture.

= 13. Éditer un patch
<13-éditer-un-patch>

`PATCH EDIT` est le cœur de la programmation sonore : oscillateurs, filtre, amplificateurs, enveloppes, LFO, etc. Chaque mouvement de bouton, de curseur ou de menu est transmis au synthé via des messages MIDI SysEx. Vous entendez le résultat immédiatement sur le synthé (et via l’écoute audio en application autonome).

Dès que le synthé est détecté, le patch courant de la machine apparaît ici. Pour en charger un autre depuis la mémoire du synthé ou depuis un fichier, utilisez `INTERNAL PATCHES` et `COMPUTER PATCHES` — voir les #link(<10-gérer-les-patches-dans-le-synthé>)[sections 10], #link(<11-gérer-les-patches-dans-lordinateur>)[11] et #link(<12-basculer-entre-patches-internes-et-fichiers-syx>)[12].

== Modules de synthèse
<modules-de-synthèse>

`PATCH EDIT` regroupe les briques classiques de la synthèse Oberheim. Les libellés à l’écran sont en anglais ; le #link(<lexique>)[lexique] précise les sigles.

Les modules `DCO 1` et `DCO 2` sont les oscillateurs : ils produisent les formes d’onde de base du patch. `SYNC` n’existe que sur `DCO 1` ; `DETUNE` et `NOISE` sont propres à `DCO 2`.

`VCF/VCA` réunit le filtre (qui sculpte le timbre) et les amplificateurs (qui gèrent le volume). Le curseur `DCO 2 | DCO 1 MIX` dose le mélange entre les deux oscillateurs.

`FM/TRACK` combine la modulation de fréquence du filtre et le Track Generator — une courbe à cinq points qui remodelle une source de modulation (voir #emph[Track Generator] dans le #link(<lexique>)[lexique]). L’afficheur du Track Generator peut se dessiner à la souris.

Sur certains Matrix-1000, après un `INIT` puis une édition live, `FM < ENV 3` peut ne pas lancer la FM du filtre tout de suite, même si le chemin `VCF FM AMOUNT` fonctionne et que `ENV 3` est correctement formée. Un cran sur `AMP < VELOCITY` (`ENV 3`) peut « amorcer » l’effet ; après `STORE` puis rappel du patch, la modulation part en général dès la première note. Autre contournement : brancher `ENV 3` vers `VCF FM BY DCO 1` via `MATRIX MODULATION` (#link(<14-éditer-la-matrice-de-modulation>)[section 14]). Voir aussi le #link(<22-guide-de-dépannage>)[guide de dépannage].

`RAMP/PORTAMENTO` regroupe les rampes, le glissando de hauteur entre les notes, et le mode de clavier.

Les enveloppes `ENV 1`, `ENV 2` et `ENV 3` sont de type DADSR (Delay, Attack, Decay, Sustain, Release) et façonnent l’évolution du son dans le temps. Leurs courbes multi-segments peuvent également se dessiner à la souris dans les afficheurs.

Enfin, `LFO 1` et `LFO 2` sont des oscillateurs basse fréquence ou « modulateurs cycliques » : ils animent automatiquement la hauteur, le filtre, l’amplitude, et d’autres destinations selon ce que vous branchez.

Sur certains Matrix-1000, les curseurs hardwired des DCO — par exemple `FREQ < LFO 1` ou `PW < LFO 2` — peuvent ne pas animer le son tout de suite, alors que le message MIDI est bien parti. Dans ce cas, préférez relier le LFO via `MATRIX MODULATION` (#link(<14-éditer-la-matrice-de-modulation>)[section 14]) : l’effet part en général immédiatement. Un cran sur `SPEED < PRESSURE` (`LFO 1`) ou `SPEED < KEYBD` (`LFO 2`) peut également « amorcer » la modulation hardwired. Voir aussi le #link(<22-guide-de-dépannage>)[guide de dépannage].

== Ajuster un curseur
<ajuster-un-curseur>

Les curseurs — dans `PATCH EDIT` (DCO, filtre, enveloppes numériques, LFO, etc.), ainsi que dans `MATRIX MODULATION` et `MASTER EDIT` — se règlent à la souris ou au clavier informatique. Cliquez d’abord sur un curseur pour lui donner le focus ; les touches fléchées du clavier modifient uniquement le curseur actif.

#figure(
  table(
    columns: (auto, 1fr),
    table.header([Geste], [Effet]),
    [Clic + glisser (vertical)], [Ajuste la valeur en continu],
    [`↑` / `→` ou `↓` / `←`], [Incrémente ou décrémente d’#strong[un pas]],
    [`shift` + `←`/`→`/`↑`/`↓`], [Incrémente ou décrémente de #strong[dix pas]],
    [Double-clic], [Ouvre la saisie directe de la valeur ; `Entrée` valide, `Échap` annule],
    [`command` + clic (macOS)], [Rétablit la #strong[valeur par défaut] du paramètre],
    [`Ctrl` + clic (Windows / Linux)], [Rétablit la #strong[valeur par défaut] du paramètre],
  ),
  kind: table,
)

Pour revenir en arrière après un réglage, utilisez `UNDO` / `REDO` (#link(<17-annuler-rétablir-un-réglage>)[section 17]).

== Ajuster un menu déroulant
<ajuster-un-menu-déroulant>

Les menus déroulants (formes d’onde, modes, destinations, etc.) s’ouvrent d’un clic : choisissez l’entrée dans la liste. Vous pouvez également naviguer dans la liste avec les touches fléchées du clavier, y compris lorsque le menu déroulant est refermé.

Pour revenir en arrière après un réglage, utilisez `UNDO` / `REDO` (#link(<17-annuler-rétablir-un-réglage>)[section 17]).

== Initialiser, copier, coller un module
<initialiser-copier-coller-un-module>

Dans plusieurs modules, l’en-tête propose les boutons `I` / `C` / `P` :

#figure(
  table(
    columns: (auto, 1fr),
    table.header([Bouton], [Action]),
    [`I`], [`INIT` : Réinitialise le module à ses valeurs par défaut],
    [`C`], [`COPY` : Copie les réglages du module vers le presse-papiers],
    [`P`], [`PASTE` : Colle les réglages présents dans le presse-papiers vers le module],
  ),
  kind: table,
)

`P` n’est actif que si le presse-papiers contient des réglages compatibles avec le module sur lequel vous voulez coller (par exemple, un LFO vers un LFO), sinon le bouton reste grisé ; un clic affiche alors un message en bas de fenêtre.

Entre deux modules du même type (`DCO 1` ↔ `DCO 2`, `ENV 1` ↔ `ENV 2` ↔ `ENV 3`, `LFO 1` ↔ `LFO 2`), le collage tient uniquement compte des réglages partagés. Les paramètres qui n’existent que sur l’un des deux modules (par ex. `SYNC` sur `DCO 1`, `DETUNE` / `NOISE` sur `DCO 2`, ou certaines modulations locales des LFO) restent inchangés sur la cible — sans message particulier. Un collage #strong[dans le même module] reprend tous ses paramètres.

Sur les enveloppes (`ENV 1`, `ENV 2`, `ENV 3`), maintenir #strong[Alt] (Option sur macOS) en cliquant sur `C` copie uniquement les valeurs #strong[DADSR] (Delay, Attack, Decay, Sustain, Release) — c’est-à-dire la forme de l’enveloppe — vers le presse-papiers. Un `P` ensuite colle alors seulement cette forme vers l’enveloppe de destination, sans les autres réglages du module.

== Nom des patches
<nom-des-patches>

L’afficheur `PATCH NAME` montre le nom du patch courant (8 caractères). Un #strong[double-clic] permet de le renommer quand le contexte l’autorise — par exemple un fichier `COMPUTER PATCHES`, ou un patch en mémoire réinscriptible. En mode Compare, sur une banque ROM 2–9, ou quand les noms matériels issus du Matrix-1000 sont affichés, le double-clic laisse le nom en lecture seule.

=== Renommer le patch courant
<renommer-le-patch-courant>

Quand vous renommez un patch (double-clic dans `PATCH NAME`), le nouveau nom s’affiche tout de suite, mais il n’est enregistré durablement qu’avec `STORE` (dans la mémoire du synthé) ou `SAVE` / `SAVE AS` (dans un fichier sur l’ordinateur).

=== Patches d’usine
<patches-dusine>

Sur un Matrix-1000, les banques #strong[2 à 9] (patches d’usine) affichent les noms Oberheim d’origine. La liste complète figure dans le PDF #emph[Oberheim Matrix-1000 – Factory Patch Names], fourni avec ce manuel utilisateur et les exécutables. Les banques #strong[0] et #strong[1] (utilisateur) n’ont pas de noms mémorisés dans la machine : l’éditeur peut afficher un libellé générique du type `BNK0:77` selon le réglage d’affichage des noms.

=== Patches .syx
<patches-syx>

Ce libellé de 8 caractères et le #strong[nom du fichier de patch] `.syx` sur le disque sont deux choses différentes. Un double-clic dans `PATCH NAME` ne renomme pas le fichier ; inversement, changer seulement le nom du fichier dans le Finder ne met pas à jour l’afficheur. En revanche, quand vous utilisez `SAVE AS`, le Matrix-Control écrit dans le `.syx` un nom de patch calqué sur le nom de fichier choisi (dans la limite des 8 caractères autorisés) — voir #link(<11-gérer-les-patches-dans-lordinateur>)[section 11].

=== Patch initialisé
<patch-initialisé>

Après un `INIT`, l’afficheur montre le libellé provisoire `* INIT *`. Ce n’est pas un vrai nom de patch : tant qu’il est affiché, `STORE` comme `SAVE` / `SAVE AS` vous demandent d’abord de le remplacer dans `PATCH NAME` (double-clic). `SAVE AS` ne permet pas de contourner cette étape en choisissant seulement un nom de fichier — le message en bas de fenêtre le rappelle. Une fois un nom valide saisi, vous pouvez enregistrer dans le synthé ou sur le disque.

Sur un Matrix-1000, si `SETTINGS…` → `PATCH` → `MATRIX-1000 PATCHES` est sur `DISPLAY HARDWARE NAMES`, le double-clic laisse le nom en lecture seule : passez d’abord sur `DISPLAY MUSICAL NAMES` pour pouvoir remplacer `* INIT *`, puis enregistrez. Pour un fichier `.m1kp`, le nom affiché vient du nom de fichier — voir #link(<11-gérer-les-patches-dans-lordinateur>)[section 11] et #link(<formats-de-fichiers-pris-en-charge>)[formats de fichiers].

= 14. Éditer la matrice de modulation
<14-éditer-la-matrice-de-modulation>

La section `MATRIX MODULATION` est le #strong[centre nerveux] du synthé : c’est ici que l’on donne vie aux patches en reliant des sources à des destinations — d’où le nom « Matrix-XXX » de cette famille de synthés Oberheim.

== Bus de modulation
<bus-de-modulation>

La section `MATRIX MODULATION` propose #strong[dix bus] de modulation (`0` à `9`). Chaque bus comprend :

- `SOURCE` — ce qui produit la modulation (enveloppe, LFO, clavier, vélocité, pression, etc. ou `NONE`)
- `AMOUNT` — l’intensité de la modulation
- `DESTINATION` — le paramètre modulé (hauteur, filtre, volume, etc. ou `NONE`)

== Initialiser / copier / coller
<initialiser-copier-coller>

Vous pouvez :

- réinitialiser #strong[un] bus avec son bouton `I`, ou #strong[toute] la matrice avec le `I` de l’en-tête de section
- copier / coller #strong[toute] la matrice (`C` / `P` dans l’en-tête de section) : `C` place les dix bus dans le presse-papiers ; `P` les applique au patch #strong[courant]. Pour reprendre la matrice de modulation d’un autre patch, chargez d’abord ce patch, copiez sa matrice de modulation, chargez un nouveau patch, puis collez la matrice de modulation — il n’y a pas de copier / coller bus par bus

== Réordonner les bus
<réordonner-les-bus>

Pour #strong[réordonner] les bus, faites glisser verticalement le numéro `#` : le bus de départ se colore en bleu, le bus d’arrivée en rouge. Les numéros `0`–`9` restent en place ; ce sont les contenus des bus qui s’échangent.

= 15. Créer des variations de patch
<15-créer-des-variations-de-patch>

Le `PATCH MUTATOR` crée des variations aléatoires contrôlées du patch courant — utile pour explorer des timbres sans tout régler à la main. L’idée s’inspire du module #strong[Mutator] du plugin Native Instruments Absynth : partir d’un son, le faire muter, réessayer, comparer, recommencer.

`MUTATE` envoie la variation au synthé. Dès le premier `MUTATE`, l’historique de session (menu déroulant `HISTORY`) conserve #strong[d’abord] le patch de départ sous le libellé `INITIAL` : vous pouvez le rappeler à tout moment pendant la session, aux côtés des variations `M00`, `M01`, etc. et des réessais `M00-R01`, `M00-R02`, etc. présents également dans l’historique de session.

== Commutateurs de modules
<commutateurs-de-modules>

Les commutateurs du `PATCH MUTATOR` choisissent #strong[quels modules] entrent dans la mutation. Seuls les modules activés sont touchés ; les autres restent inchangés.

#figure(
  table(
    columns: (auto, 1fr),
    table.header([Commutateur], [Module inclus]),
    [`D1`], [`DCO 1`],
    [`D2`], [`DCO 2`],
    [`F/A`], [`VCF/VCA`],
    [`F/T`], [`FM/TRACK`],
    [`R/P`], [`RAMP/PORTAMENTO`],
    [`E1`], [`ENV 1`],
    [`E2`], [`ENV 2`],
    [`E3`], [`ENV 3`],
    [`L1`], [`LFO 1`],
    [`L2`], [`LFO 2`],
    [`MM`], [`MATRIX MODULATION`],
  ),
  kind: table,
)

Au moins #strong[un] commutateur doit être activé pour lancer une variation, sinon le bouton `MUTATE` est grisé.

== Réglages du Patch Mutator
<réglages-du-patch-mutator>

#figure(
  table(
    columns: (auto, 1fr),
    table.header([Contrôle], [Rôle]),
    [`AMOUNT`], [Intensité de la variation (1–100 %)],
    [`RANDOM`], [Degré d’aléatoire (1–100 %)],
    [`MODE`], [Style de mutation (`KINDRED`, `DRIFT`, `WARP`, `WILD`) — du plus subtil au plus audacieux],
    [`PITCH`], [Traitement des hauteurs (`KEEP`, `CONSONANT`, `DISSONANT`, `FREE`) ; sous `CONSONANT` / `DISSONANT`, une fenêtre d’octaves peut s’ajouter],
    [Commutateurs `D1` … `MM`], [Modules inclus dans la mutation — voir #link(<commutateurs-de-modules>)[Commutateurs de modules]],
  ),
  kind: table,
)

Dans `HISTORY`, le patch de départ apparaît en `INITIAL` ; chaque variation porte ensuite un libellé du type `M00` ou `M00-R01` (`M` = `MUTATE`, `R` = `RETRY`).

== Actions du Patch Mutator
<actions-du-patch-mutator>

#figure(
  table(
    columns: (auto, 1fr),
    table.header([Bouton], [Rôle]),
    [`MUTATE`], [Nouvelle variation, envoyée au synthé],
    [`RETRY`], [Autre tirage à partir de la même base],
    [`HISTORY` + `<` / `>`], [Parcourt l’historique de la session],
    [`C` (Compare)], [Alterne entre la variation et le patch de départ],
    [`D`], [Supprime l’entrée courante de l’historique],
    [`F`], [Vide l’historique affiché de la session (les variations et réessais disparaissent de `HISTORY`)],
    [`E`], [Exporte la session en fichiers `.syx`],
  ),
  kind: table,
)

== Mode Compare et verrouillage de l’édition
<mode-compare-et-verrouillage-de-lédition>

Tant que Compare est actif (`C`), l’édition du patch est #strong[verrouillée] (curseurs, menus, matrice…). Recliquez `C` pour reprendre. La navigation et les actions de stockage (`STORE`, `SAVE`, banques, chargement de fichier) restent en principe accessibles : un `STORE` pendant Compare enregistre le patch #strong[affiché] à cet instant (le départ ou la variation selon ce que vous écoutez). En cas de doute, quittez Compare avant d’enregistrer.

== Exporter l’historique de mutations
<exporter-lhistorique-de-mutations>

Le bouton `E` enregistre #strong[toute la session] du `PATCH MUTATOR` sur le disque : le patch de départ et chaque variation encore présente dans l’historique, chacun dans un fichier `.syx` séparé. C’est le moyen de garder ces essais après la fermeture de l’application — l’historique en mémoire, lui, disparaît à la sortie.

Vous choisissez un #strong[dossier parent]. Le Matrix-Control y crée un #strong[sous-dossier de session], dont le nom est figé dès le premier `MUTATE` : le nom du patch, puis `@`, puis l’origine (emplacement machine du type `B0:P42`, ou `SyxFile` si le point de départ était un fichier). Exemple : `WARM PAD @ B0:P07`.

Dans ce dossier, les fichiers reprennent les libellés de l’historique :

#figure(
  table(
    columns: (auto, 1fr),
    table.header([Fichier], [Contenu]),
    [`INITIAL.syx`], [Patch de départ (avant les mutations)],
    [`M00.syx`, `M01.syx`, …], [Résultat d’un `MUTATE`],
    [`M00-R01.syx`, …], [Résultat d’un `RETRY` rattaché à ce `MUTATE`],
  ),
  kind: table,
)

Vous les rouvrez ensuite un par un via `COMPUTER PATCHES` → `OPEN` (ou par glisser-déposer).

Si un dossier de session du même nom existe déjà, la boîte `Export folder exists` propose `OVERWRITE` (écraser), `KEEP BOTH` (créer un dossier voisin du type `…-2`, `…-3`, …) ou `CANCEL`.

Quand l’historique de mutations est plein, une boîte peut apparaître et vous orienter vers l’export (`E`), le compactage avec `DEFRAG` dans `SETTINGS…` → `PATCH MUTATOR`, ou l’annulation. À part, quand vous changez de patch alors que l’historique n’est pas vide, la boîte `Unsaved mutations` propose `EXPORT`, `DISCARD` ou `CANCEL` — pas `DEFRAG`. Les variations non exportées disparaissent si vous abandonnez l’historique ou validez un changement de patch sans les avoir sauvées. Vous pouvez désactiver cette boîte de changement de patch avec `UNSAVED MUTATIONS` dans `SETTINGS…` → `PATCH MUTATOR` (#link(<onglet-patch-mutator>)[section 20]) : avec `NEVER WARN`, le changement de patch se fait sans demander et l’historique est vidé une fois le nouveau patch chargé, comme avec `DISCARD`.

= 16. Gérer les paramètres Master du synthé
<16-gérer-les-paramètres-master-du-synthé>

`MASTER EDIT` regroupe les #strong[réglages globaux] du Matrix-1000 : ils concernent la machine entière et s’appliquent à #strong[tous] les patches. La colonne n’est active que lorsqu’un Matrix-1000 est détecté ; sur Matrix-6/6R, elle est grisée.

== Modules MIDI, VIBRATO, MISC
<modules-midi-vibrato-misc>

La section est organisée en trois modules : `MIDI`, `VIBRATO` et `MISC`. Chacun dispose d’un bouton `I` pour le réinitialiser ; une confirmation `RESET MASTER MODULE?` précède l’opération. Vous y trouvez notamment le canal MIDI, le vibrato, l’accordage, la transposition, et la protection mémoire. `CHANNEL` fixe aussi le canal MIDI utilisé quand le Matrix-Control sélectionne un patch sur le synthé : `1`-`16` utilise ce canal, `MONO G1`-`MONO G9` utilise le canal de base de ce groupe, et `OMNI` utilise le canal 1.

Curseurs et menus se manipulent comme dans `PATCH EDIT` — `←`/`→`/`↑`/`↓`, `shift` + `←`/`→`/`↑`/`↓`, double-clic, `command` / `Ctrl` + clic : voir #link(<ajuster-un-curseur>)[section 13].

L’édition du Master est toutefois un peu particulière : #strong[chaque] modification de curseur ou de menu déroulant renvoie le #strong[Master complet] au synthé, et non un seul paramètre. C’est une limitation imposée par le Matrix-1000.

== Rappel concernant la protection mémoire
<rappel-concernant-la-protection-mémoire>

Les interrupteurs `MEMORY PROTECT` et `BANK LOCK` se trouvent dans `MISC`. `MEMORY PROTECT` bloque `STORE`. `BANK LOCK` garde la saisie de patch en façade dans la banque courante ; le point décimal de l’afficheur du Matrix-1000 s’allume quand il est actif. Le détail, y compris le cas Matrix-6/6R (interrupteur à l’arrière) et l’équivalent façade du Matrix-1000, figure en #link(<8-autoriser-lécriture-dans-le-synthé>)[section 8].

== Charger un Master
<charger-un-master>

Deux façons de #strong[charger] un fichier Master (`.syx` ou `.m1km`) : depuis `SETTINGS…`, ou en le glissant sur la fenêtre. L’enregistrement sur le disque est un autre geste — voir #link(<enregistrer-ou-réinitialiser-un-master>)[Enregistrer ou réinitialiser un Master].

=== Via la fenêtre SETTINGS…
<via-la-fenêtre-settings>

Dans l’onglet `MASTER` de `SETTINGS…`, la ligne `UTILITY` propose le bouton `LOAD` : il ouvre un fichier Master et l’applique à la machine. Si le fichier ne peut pas être chargé, un badge `WARNING` apparaît sous `INIT TEMPLATE`, avec `MASTER load failed` à côté. Cliquez la croix du badge pour fermer cet avertissement. Le rappel des utilitaires figure à la #link(<onglet-master>)[section 20].

=== Par glisser-déposer
<par-glisser-déposer>

Vous pouvez également #strong[glisser-déposer] un fichier Master (`.syx` ou `.m1km`) sur la fenêtre : le Matrix-Control le reconnaît comme Master et propose de le #strong[charger] — même résultat qu’avec `LOAD`, pas un enregistrement. Pendant le survol, l’afficheur `PATCH NAME` confirme le dépôt : le titre du module devient `LOAD MASTER`, la première ligne montre `MASTER`, et `DROP TO LOAD` clignote en dessous. Pour un fichier invalide, l’afficheur montre `********` avec `BAD FILE` : le dépôt est refusé, et un message en bas de fenêtre l’explique. Pour un `.m1km` qui contient aussi des données Groupes / cascade, la même boîte de choix s’applique qu’avec `LOAD` (voir #link(<groupes-matrix-1000>)[Groupes]).

== Enregistrer ou réinitialiser un Master
<enregistrer-ou-réinitialiser-un-master>

Toujours dans `SETTINGS…` → onglet `MASTER` → ligne `UTILITY` :

#figure(
  table(
    columns: (auto, 1fr),
    table.header([Bouton], [Action]),
    [`SAVE AS`], [Enregistre le Master courant dans un fichier],
    [`INIT`], [Réinitialise #strong[tous] les modules Master à partir du modèle (confirmation `INIT ALL MASTER MODULES?`)],
  ),
  kind: table,
)

Il n’y a pas de glisser-déposer pour enregistrer : seul `SAVE AS` écrit un fichier Master sur le disque.

== Groupes (Matrix-1000)
<groupes-matrix-1000>

Les #strong[Groupes] sont une fonction propre au Matrix-1000 (plusieurs machines / unités liées). Le Matrix-Control #strong[n’édite pas encore] ces matrices à l’écran : vous continuez de les gérer sur la machine, ou via un fichier Master `.m1km` qui les contient déjà — voir #link(<formats-de-fichiers-pris-en-charge>)[formats de fichiers].

Lorsque vous chargez un `.m1km` (via `SETTINGS…` → `LOAD`, ou par glisser-déposer), une boîte peut proposer trois choix. `MASTER SETTINGS ONLY` recharge les réglages Master affichés ici et #strong[réinitialise] les données Groupes / cascade côté fichier appliqué. `FULL MASTER` conserve également les données Groupes / cascade présentes dans le fichier. `CANCEL` laisse le Master courant inchangé.

== Si le synthé ne répond plus
<si-le-synthé-ne-répond-plus>

Après certaines manipulations Master (Groupes ou autres), le Matrix-1000 peut sembler « figé » face à l’éditeur. Commencez par sauvegarder le Master si besoin (`SAVE AS` dans `SETTINGS…`), puis utilisez `INIT` Master — depuis `SETTINGS…`, ou avec le bouton `I` sur les modules concernés. Attention : vous perdrez les réglages Master non sauvés. Si le contrôle ne revient pas, éteignez le synthé, maintenez #strong[ENTER] enfoncé à la mise sous tension (procédure Oberheim ; quelques secondes), puis rouvrez les ports MIDI.

= 17. Annuler / rétablir un réglage
<17-annuler-rétablir-un-réglage>

Dans le `HEADER`, les boutons `UNDO` / `REDO` du groupe `EDIT`, et les raccourcis clavier associés, permettent de revenir sur un #strong[réglage] — dans `PATCH EDIT`, `MATRIX MODULATION` ou `MASTER EDIT`. Ce n’est pas un historique général de tout ce que fait le Matrix-Control : un chargement de patch, un `STORE` ou un import de banque ne s’annulent pas ainsi.

#figure(
  {
    // Cols 2–3 share the same width (sized to the longer shortcut header);
    // column 1 takes the remaining space.
    let shortcut-header = [Raccourci clavier Windows / Linux]
    context {
      let shortcut-w = measure(text(size: 9pt, weight: "bold", shortcut-header)).width + 16pt
      table(
        columns: (1fr, shortcut-w, shortcut-w),
        table.header([Action], [Raccourci clavier macOS], shortcut-header),
        [Annuler le dernier réglage], [`command` + `Z`], [`Ctrl` + `Z`],
        [Rétablir le réglage annulé], [`command` + `shift` + `Z`], [`Ctrl` + `Shift` + `Z`],
      )
    }
  },
  kind: table,
)

Ces raccourcis ne remplacent ni l’historique du `PATCH MUTATOR`, ni le bouton `C` (Compare) — voir #link(<15-créer-des-variations-de-patch>)[section 15].

En pratique, une #strong[étape] d’annulation correspond à #strong[un geste d’édition], pas à chaque valeur intermédiaire. Par exemple : faire glisser un curseur du début à la fin, dessiner un segment d’enveloppe ou du Track Generator, cliquer `I` / `P` sur un module, ou réordonner un bus de Matrix Modulation — tout cela compte comme #strong[une] seule étape. Un `command` + `Z` / `Ctrl` + `Z` ramène donc le réglage à l’état d’#strong[avant] ce geste, et non à chaque cran du mouvement.

Ce choix est volontaire. Annuler chaque micro-changement enverrait au synthé une avalanche de messages SysEx : les Matrix supportent mal ce flot dense (latences, saccades, voire blocages). Regrouper par geste limite ce trafic et rend l’annulation plus naturelle — revenir sur « le réglage que je viens de faire », plutôt que de défaire un curseur cran par cran.

En revanche, si vous chargez un autre patch, importez une banque, collez un patch complet, ou lancez `MUTATE` / `RETRY`, l’historique d’annulation repart à zéro : vous ne pourrez plus revenir aux réglages d’avant ce geste.

`STORE`, `SAVE` / `SAVE AS`, l’import / export de banque et le simple changement de patch avec `<` / `>` ne s’annulent pas non plus avec `command` + `Z` / `Ctrl` + `Z`. Pour conserver un travail important, enregistrez-le (`STORE` ou `SAVE` / `SAVE AS`), ou utilisez Compare dans le `PATCH MUTATOR`.

= 18. Couper les notes MIDI coincées
<18-couper-les-notes-midi-coincées>

Le bouton `PANIC` du groupe `MIDI`, dans le `HEADER`, coupe les notes qui restent parfois coincées sur les Matrix-1000/6/6R. Il ramène également les contrôleurs MIDI à un état neutre (Note Off des notes tenues, #emph[All Notes Off], #emph[Reset Controllers]).

Utilisez-le si une note reste bloquée, ou si le bas de fenêtre signale une saturation MIDI et invite à cliquer `PANIC` — le bouton peut alors passer en rouge pour attirer votre attention. Après un gros échange SysEx, si le synthé semble figé, `PANIC` peut également aider ; sinon éteignez puis rallumez la machine — voir également le #link(<22-guide-de-dépannage>)[guide de dépannage] et #link(<si-le-synthé-ne-répond-plus>)[Si le synthé ne répond plus].

Le bouton reste grisé tant qu’aucun port `SYNTH TO` n’est choisi : sans sortie MIDI vers le synthé, la commande n’aurait nulle part où partir.

= 19. Skin et taille de la fenêtre
<19-skin-et-taille-de-la-fenêtre>

== Menu du logo MATRIX-CONTROL
<menu-du-logo-matrix-control>

Un clic sur le logo `MATRIX-CONTROL` (en haut à gauche de la fenêtre principale) ouvre :

#figure(
  table(
    columns: (auto, 1fr),
    table.header([Entrée], [Contenu]),
    [`UI SCALE`], [Taille de l’interface (`50 %`, `75 %`, `100 %`, `125 %`, `150 %`, `175 %`, `200 %`)],
    [`SKIN`], [Familles `BLACK` (sombres), `CREAM` (clairs) et `TONES` (teintés)],
    [`SETTINGS…`], [Préférences — détail à la #link(<20-préférences-du-logiciel>)[section 20]],
    [`ABOUT…`], [Version du logiciel, crédits, liens],
  ),
  kind: table,
)

Sur le logo, un double-clic ramène `UI SCALE` à `100 %`. Un `shift` + clic ouvre `SETTINGS…`. La touche `Échap` ferme `SETTINGS…`, `ABOUT…` et certains dialogues (dont `GETTING STARTED`).

== Raccourcis clavier
<raccourcis-clavier>

#figure(
  table(
    columns: (1fr, auto, auto),
    table.header([Action], [macOS], [Windows / Linux]),
    [Ouvrir / ramener `SETTINGS`], [`command` + `,`], [`Ctrl` + `,`],
    [`UI SCALE` plus grand], [`command` + `+`], [`Ctrl` + `+`],
    [`UI SCALE` plus petit], [`command` + `-`], [`Ctrl` + `-`],
    [`UI SCALE` 100 %], [`command` + `0`], [`Ctrl` + `0`],
    [Skins de base `BLACK` et `CREAM`], [`command` + `1` … `command` + `6`], [`Ctrl` + `1` … `Ctrl` + `6`],
    [Cycle dans la famille de skins], [`command` + `←`/`→`/`↑`/`↓`], [`Ctrl` + `←`/`→`/`↑`/`↓`],
    [Cycle dans toutes les skins], [`command` + `shift` + `←`/`→`/`↑`/`↓`], [`Ctrl` + `Shift` + `←`/`→`/`↑`/`↓`],
  ),
  kind: table,
)

Les raccourcis 1–6 suivent l’ordre de la liste `SKIN` (menu du logo et `SETTINGS…` → `USER INTERFACE`). La famille `TONES` (quinze variantes) se choisit dans le sous-menu, ou via les cycles de flèches.

#shot("19-skin-cream-chroma.png", [Fenêtre principale du Matrix-Control avec le Skin `CREAM/CHROMA`.])

#v(2em)

#shot("19-skin-kigee.png", [Fenêtre principale du Matrix-Control avec le Skin `TONES/KIGEE`.])

= 20. Préférences du logiciel
<20-préférences-du-logiciel>

Les préférences sont regroupées par onglets. Ouvrez `SETTINGS…` depuis le menu du logo `MATRIX-CONTROL`, par un `shift` + clic sur le logo, ou avec le raccourci `command` + `,` (macOS) / `Ctrl` + `,` (Windows / Linux) — voir #link(<19-skin-et-taille-de-la-fenêtre>)[section 19].

== Onglet GETTING STARTED
<onglet-getting-started>

La ligne `SETUP WIZARD` contrôle l’assistant de premier lancement (`SHOW WHEN INCOMPLETE`, `NEVER SHOW AT LAUNCH`, ou `RUN SETUP AGAIN`) — parcours détaillé à la #link(<6-assistant-de-premier-lancement>)[section 6].

== Onglet USER INTERFACE
<onglet-user-interface>

Cet onglet regroupe la taille de fenêtre (`UI SCALE`), l’apparence (`SKIN`), et deux options qui pilotent l’aide affichée en bas de fenêtre.

`INFO MESSAGE` concerne les messages d’information du `FOOTER` (par exemple une confirmation après un `STORE` ou un export). Avec `KEEP`, le dernier message reste affiché jusqu’à ce qu’un nouveau le remplace. Avec `AUTO CLEAR`, le message disparaît tout seul après un court délai.

`CONTEXTUAL HELP` concerne le texte d’aide qui apparaît au survol d’un élément de l’interface. `SHOW` active cette aide ; `HIDE` la masque si vous préférez un bas de fenêtre plus calme. Un message de résultat reste visible dans le bandeau tant que le pointeur reste immobile sur la commande. L’aide revient après un nouveau mouvement du pointeur. Quand vous quittez la commande, le message de résultat redevient visible. Un message `ERROR` reste visible même lorsque l’aide pourrait sinon s’afficher.

== Onglet MIDI & DEVICE
<onglet-midi-device>

Choisissez ici les ports `SYNTH FROM` / `SYNTH TO` et, en application autonome, le clavier maître (`KEYBOARD FROM`). Leur mémorisation d’une session à l’autre est décrite à la #link(<21-application-autonome-vs-plugin>)[section 21].

Le badge `DEVICE` (également présent en bas à droite de la fenêtre principale) montre ce que le Matrix-Control a #strong[détecté] après interrogation MIDI du synthé — le modèle, et parfois un indice sur l’EPROM.

La liste `EPROM TYPE` indique au Matrix-Control quelle mémoire / firmware équipe votre synthé — EPROM d’usine (`FACTORY`) ou alternative (`GLIGLI`, `TAUNTEK`, `UNTERGEEK`…). Dès que le synthé répond à l’interrogation MIDI, le logiciel essaie de #strong[déduire] ce type d’EPROM à partir de la version firmware renvoyée, et préremplit la liste en conséquence. Si vous ouvrez la liste, une étoile ` *` marque cette suggestion. Quand la version n’est pas reconnue, ou absente (comme souvent sur Matrix-6/6R), la valeur peut rester `UNKNOWN` : précisez alors le type vous-même. Si vous avez choisi `SPECIFY LATER` dans une boîte `DEVICE SETUP`, ou si le type n’est pas encore tranché, revenez ici pour le fixer.

Ce réglage a deux effets concrets. D’une part, il adapte le rythme des échanges SysEx : avec une EPROM alternative, l’édition est plus fluide qu’avec une EPROM d’usine. D’autre part, il conditionne ce qui est disponible dans la fenêtre principale : le curseur `UNISON DETUNE` (`MASTER EDIT` → `MISC`) n’est actif que si vous avez choisi `GLIGLI`, `TAUNTEK` ou `UNTERGEEK`. Avec `FACTORY` ou `UNKNOWN`, ce contrôle reste grisé.

La liste `PRESENCE CHECK` règle la fréquence à laquelle le Matrix-Control revérifie que le synthé répond encore. `ONCE ON CONNECT` interroge la machine une fois à la connexion, puis s’arrête. Les autres options (`EVERY 5 SECONDS`, `EVERY 15 SECONDS`, `EVERY 30 SECONDS`) relancent cette vérification à intervalle régulier. Sur un #strong[Matrix-6] ou #strong[Matrix-6R], chaque contrôle peut provoquer le renvoi d’un Master complet : si l’édition devient moins fluide, passez à `ONCE ON CONNECT`. Avec `ONCE ON CONNECT`, une coupure de câble ou un allumage du synthé #strong[après] l’ouverture du Matrix-Control n’est pas redétecté tout seul : resélectionnez les ports `SYNTH FROM` / `SYNTH TO`, ou choisissez une option `EVERY … SECONDS`.

Le curseur `HARDWARE LATENCY` n’apparaît qu’en #strong[version plugin]. Il ne change pas le son du synthé : il #strong[indique au DAW] un délai en millisecondes (0 à 200 ms) pour compenser le trajet réel des échanges — messages MIDI vers le synthé, puis audio du synthé qui revient dans le DAW via votre interface — afin d’aligner cette piste audio avec le reste du projet. Ne réglez ce curseur que si vous entendez un décalage entre le MIDI et le retour audio. En pratique : une piste instrument porte le plugin Matrix-Control ; une piste audio reçoit la sortie du synthé ; avec la compensation de latence du DAW activée, jouez ou enregistrez une note nette, puis ajustez `HARDWARE LATENCY` jusqu’à ce que l’audio tombe sur la grille MIDI. En application autonome, ce curseur est masqué : c’est normal.

== Onglet AUDIO
<onglet-audio>

Cet onglet n’apparaît qu’en #strong[application autonome]. Il permet de choisir l’interface audio et le type de pilote (`DRIVER TYPE`), les entrées / sorties, les canaux d’écoute du retour audio (`AUDIO FROM`), la fréquence d’échantillonnage et la taille de la mémoire tampon. Selon votre machine, CoreAudio (macOS) ou JACK (Linux) peuvent apparaître dans la liste des pilotes. Sous #strong[Linux], si JACK n’est pas lancé, un autre pilote (ALSA / PipeWire selon l’installation) peut apparaître ; l’utilisateur doit aussi appartenir aux groupes système qui donnent accès à l’audio et au MIDI (souvent `audio`), sinon les listes de ports restent vides. Sous Windows, l’application autonome peut utiliser le pilote audio système (souvent appelé WASAPI) ou l’ASIO®, un type de pilote courant en MAO pour une latence plus faible. Si ASIO n’apparaît pas dans `DRIVER TYPE`, installez le pilote ASIO fourni avec votre interface audio. Si un DAW occupe déjà le périphérique ASIO, fermez ce DAW ou choisissez WASAPI. Vous pouvez aussi utiliser le #strong[monitoring direct] de l’interface (#link(<monitoring-audio-application-autonome>)[section 6]) ou la #strong[version plugin] dans un DAW (qui gère ASIO de son côté). ASIO est une marque déposée de Steinberg Media Technologies GmbH. Ces réglages sont mémorisés au prochain lancement — voir #link(<dans-lapplication-autonome>)[Dans l’application autonome].

Le bouton `PLAY TEST TONE` envoie un court signal de test dans la sortie audio choisie. Utilisez-le pour vérifier que l’application autonome joue bien vers vos enceintes ou votre casque, avant de chercher un problème côté synthé ou câblage MIDI.

Pour `AUDIO FROM`, adaptez le choix mono / stéréo au synthé branché :

- #strong[Matrix-1000] — la machine n’a qu’une sortie audio. Choisissez une #strong[entrée mono] : si vous sélectionnez une paire stéréo alors qu’un seul câble arrive sur l’interface, le son n’est plus centré dans les enceintes ou le casque (un côté reste vide).
- #strong[Matrix-6 / Matrix-6R] — la machine propose les sorties #strong[LEFT / MONO] et #strong[RIGHT]. Si les #strong[deux] sont reliées à l’interface audio, une #strong[entrée stéréo] est recommandée : en mode #strong[SPLIT], avec le paramètre Master `STEREO` activé, le patch inférieur sort à gauche et le patch supérieur à droite. Une écoute en #strong[mono] (câble sur LEFT / MONO seulement, ou une seule entrée dans `AUDIO FROM`) reste possible selon votre usage.

== Onglet PATCH
<onglet-patch>

La liste `MATRIX-1000 PATCHES` choisit comment afficher le nom d’un patch chargé depuis la mémoire du synthé. Elle concerne le #strong[Matrix-1000] uniquement ; sur un Matrix-6/6R, ce réglage ne s’applique pas.

// Same Option-column width for all three tables (= first table’s widest chip).
#context {
  let patch-option-w = calc.max(
    measure(text(size: 9pt)[`DISPLAY MUSICAL NAMES`]).width,
    measure(text(size: 9pt)[`DISPLAY HARDWARE NAMES`]).width,
  ) + 16pt

  [#figure(
    table(
      columns: (patch-option-w, 1fr),
      table.header([Option], [Effet]),
      [`DISPLAY MUSICAL NAMES`], [(défaut) Privilégie un nom musical / d’usine quand il est disponible — utile sur les banques ROM 2–9],
      [`DISPLAY HARDWARE NAMES`], [Affiche dans `PATCH NAME` le nom renvoyé par le synthé — souvent un libellé d’emplacement du type `BNK0:05` quand la mémoire ne contient pas de vrai nom],
    ),
    kind: table,
  )

  La liste `COMPUTER PATCHES` concerne les fichiers sur le disque, lorsque le nom stocké dans le fichier (8 premiers octets de données) et le nom du fichier .syx ne correspondent pas :

  #figure(
    table(
      columns: (patch-option-w, 1fr),
      table.header([Option], [Effet]),
      [`DISPLAY SYSEX NAMES`], [(défaut) Conserve le nom interne du patch (celui décodé depuis le fichier)],
      [`DISPLAY FILE NAMES`], [Affiche un nom calqué sur le nom du fichier],
      [`ASK ONCE PER LOAD`], [Demande à chaque chargement concerné lequel des deux noms utiliser],
    ),
    kind: table,
  )

  Le lien entre nom de patch et nom de fichier est détaillé à la #link(<nom-des-patches>)[section Nom des patches].

  `UNSAVED STATE` contrôle la boîte de dialogue `Unsaved patch` qui peut apparaître quand vous quittez le patch en cours alors que des modifications ne sont pas encore enregistrées — voir également #link(<patch-non-enregistré>)[section 12].

  #figure(
    table(
      columns: (patch-option-w, 1fr),
      table.header([Option], [Effet]),
      [`ALWAYS WARN`], [(défaut) Affiche la boîte de dialogue avant de basculer],
      [`NEVER WARN`], [Bascule sans demander ; les modifications non enregistrées sont perdues],
    ),
    kind: table,
  )]
}

La ligne `INIT TEMPLATE` propose `SAVE AS INIT` et `DELETE`. `SAVE AS INIT` enregistre le patch courant comme modèle système : un `INIT` dans `INTERNAL PATCHES` repart alors de ce modèle plutôt que des valeurs d’usine. Après un `INIT`, l’afficheur montre le libellé provisoire `* INIT *` — voir #link(<patch-initialisé>)[Patch initialisé]. `DELETE` retire le modèle personnalisé (bouton actif seulement si un modèle existe). Ces fichiers vivent dans un dossier système géré par l’application : utilisez les boutons de `SETTINGS…` plutôt que d’éditer ces fichiers à la main.

== Onglet MASTER
<onglet-master>

La ligne `UTILITY` propose `LOAD`, `SAVE AS` et `INIT` — chargement, glisser-déposer, enregistrement et Groupes sont décrits à la #link(<charger-un-master>)[section 16].

La ligne `INIT TEMPLATE` propose `SAVE AS INIT` et `DELETE` pour le Master, sur le même principe que dans l’onglet `PATCH` : le modèle sert ensuite à `UTILITY` → `INIT`. Après une action Master, le même résultat apparaît sous `INIT TEMPLATE` : un badge `INFO` si l’action réussit, ou un badge `WARNING` tel que `MASTER load failed` si elle échoue. Si ce résultat est trop long pour une seule ligne, `SETTINGS` le passe sur les lignes suivantes. Le bandeau du bas garde le même texte sur une seule ligne. Cliquez la croix du badge pour fermer ce résultat dans `SETTINGS` et dans le bandeau du bas.

== Onglet PATCH MUTATOR
<onglet-patch-mutator>

`DELETE WARNING` contrôle l’avertissement avant de supprimer une entrée de l’historique de mutations avec le bouton `D`. `ALWAYS WARN` affiche la confirmation à chaque suppression ; `NEVER WARN` la désactive. Dans la boîte de confirmation elle-même, la case #raw("Don't ask again") bascule également ce réglage vers `NEVER WARN`.

`UNSAVED MUTATIONS` contrôle la boîte `Unsaved mutations` qui apparaît quand vous changez de patch alors que l’historique de mutations n’est pas vide. `ALWAYS WARN` (par défaut) affiche la boîte, avec ses choix `EXPORT`, `DISCARD` et `CANCEL`. `NEVER WARN` ne l’affiche pas : le changement de patch se fait comme si vous aviez choisi `DISCARD`, et l’historique est vidé une fois le nouveau patch chargé. Avec un historique vide, la boîte n’apparaît jamais. Ce réglage est indépendant de `UNSAVED STATE` et de `DELETE WARNING`.

La ligne `MUTATION HISTORY` propose le bouton `DEFRAG`. Quand vous avez supprimé des variations, des « trous » restent dans la numérotation (`M00`, `M02`…), et l’historique peut se retrouver plein alors qu’il reste de la place utile. `DEFRAG` #strong[compacte] la liste : les entrées encore présentes sont renumérotées à la suite, des emplacements se libèrent pour de nouveaux `MUTATE` / `RETRY`, et la sélection courante est conservée. Une confirmation `Defrag mutation history?` précède l’opération.

== Onglet SUPPORT
<onglet-support>

Donne accès aux journaux de diagnostic (`DIAGNOSTIC LOGGING`, `OPEN LOG FOLDER`). Activez le journal si un support vous le demande, puis `OPEN LOG FOLDER` pour ouvrir le dossier à joindre (zippé) à un message — voir aussi #link(<signaler-une-erreur>)[Signaler une erreur].

= 21. Application autonome vs Plugin
<21-application-autonome-vs-plugin>

Le Matrix-Control s’utilise de deux façons : en #strong[application autonome], ou en #strong[plugin] dans un DAW. L’édition du synthé reste la même ; ce qui change, c’est surtout d’où viennent les notes MIDI et CC, comment on écoute le retour audio du synthé, et quels réglages apparaissent à l’écran. Pour charger le plugin, jouer depuis le DAW et écouter le retour audio (exemple Ableton Live), voir #link(<daw-et-plugin>)[section 5].

== Différences à l’usage
<différences-à-lusage>

#figure(
  table(
    columns: (auto, 1fr, 1fr),
    table.header([Fonction], [Application autonome], [Version plugin dans le DAW]),
    [Assistant `GETTING STARTED`], [Inclut l’étape Audio], [Pas d’étape Audio],
    [`KEYBOARD FROM`], [Choix d’un port MIDI (ou `SKIP`)], [Fixé à `HOST` (#link(<jouer-et-éditer-le-synthé-depuis-un-daw>)[exemples])],
    [Notes jouées], [Port `KEYBOARD FROM`], [DAW / clavier vers la piste armée],
    [Édition MIDI ↔ synthé], [Toujours via `SYNTH FROM` / `SYNTH TO`], [Idem mais indépendante de l’armement de la piste MIDI du DAW],
    [Écoute du synthé], [`SETTINGS…` → `AUDIO` + monitoring dans l’app], [Piste audio séparée (ex. Option Monitor : In sous Ableton Live)],
    [`INPUT GAIN`], [Visibles], [Masqués],
    [`HARDWARE LATENCY`], [Masqué], [Visible (`SETTINGS…` → `MIDI & DEVICE`)],
  ),
  kind: table,
)

Le Matrix-Control mémorise surtout #strong[comment] vous travaillez — ports MIDI, préférences, apparence — et non le patch affiché à l’écran. En application autonome, ces réglages reviennent au prochain lancement ; en plugin, ils sont enregistrés #strong[dans le projet du DAW].

== Mémorisation des réglages
<mémorisation-des-réglages>

=== Dans l’application autonome
<dans-lapplication-autonome>

Au prochain démarrage, le Matrix-Control retrouve les ports MIDI (même logique de réouverture et d’identification `DEVICE`), l’apparence et la taille de fenêtre, et les autres préférences de `SETTINGS…`. Si un port MIDI mémorisé a disparu (interface éteinte, autre machine, nom de port différent), `SYNTH FROM` / `SYNTH TO` repassent en pratique sur `NO INPUT` / `NO OUTPUT` et le badge indique `NOT CONNECTED` : resélectionnez les ports dans `SETTINGS…` → `MIDI & DEVICE`.

Il mémorise également les #strong[réglages audio] : type de pilote, interface audio, canaux d’écoute (`AUDIO FROM`), fréquence d’échantillonnage, taille de mémoire tampon et `INPUT GAIN`. Si l’interface mémorisée est absente (éteinte ou débranchée), aucune entrée / sortie n’est ouverte à sa place ; dès que vous la resélectionnez dans `SETTINGS…` → `AUDIO`, les réglages associés sont rétablis.

=== Dans le plugin
<dans-le-plugin>

Quand vous enregistrez le projet de votre DAW (Ableton Live, Logic Pro, Bitwig Studio, Cubase, Reaper…), le Matrix-Control y joint ses réglages de session. À la réouverture de ce projet, vous retrouvez notamment :

- les ports `SYNTH FROM` / `SYNTH TO` — le Matrix-Control tente de les rouvrir, puis demande au synthé de s’identifier (`DEVICE` en bas à droite) ; si le port n’existe plus sur cette machine, il faudra le resélectionner
- l’apparence (Skin, échelle d’interface) et la taille de fenêtre
- les préférences de `SETTINGS…` utiles en plugin — dont `HARDWARE LATENCY`, la politique `UNSAVED STATE` et la politique `UNSAVED MUTATIONS`
- la #strong[recette] du `PATCH MUTATOR` (intensité, aléatoire, mode, pitch, modules cochés)

Chaque instance de plugin dans un projet a son propre état : deux pistes Matrix-Control peuvent donc garder des ports ou une recette Mutator différents. Une #strong[nouvelle] instance (nouvelle piste ou nouveau projet sans état sauvé) repart en général avec des ports vides et peut rouvrir l’assistant `GETTING STARTED`.

L’audio de session, lui, reste du ressort du DAW : pas d’onglet `AUDIO` ni de mémorisation audio côté Matrix-Control.

== Ce qui n’est pas restauré
<ce-qui-nest-pas-restauré>

Ni le projet DAW ni le prochain lancement de l’application autonome ne restaurent le #strong[patch tel que vous l’aviez sous les yeux]. Dès que les ports MIDI sont de nouveau ouverts, l’éditeur se #strong[resynchronise avec le patch courant du synthé]. L’historique du `PATCH MUTATOR` et l’état Compare repartent également à zéro à la fermeture.

Ce choix est volontaire. Entre deux sessions, l’état de la machine peut avoir changé — par exemple si vous avez joué ou édité le synthé sans le Matrix-Control, changé de patch en façade, ou simplement rallumé la machine sur un autre emplacement. Reprendre automatiquement l’ancien écran de l’éditeur risquerait d’afficher un patch qui n’est plus celui du synthé. La resynchronisation évite cet écart.

Pour conserver un travail de patch, utilisez `STORE` (mémoire du synthé) ou `SAVE` / `SAVE AS` (fichier sur l’ordinateur) — voir les #link(<10-gérer-les-patches-dans-le-synthé>)[sections 10] et #link(<11-gérer-les-patches-dans-lordinateur>)[11].

= 22. Guide de dépannage
<22-guide-de-dépannage>

#figure(
  table(
    columns: (0.85fr, 1.15fr),
    table.header(repeat: true, [Symptôme], [Que faire]),
    [`NOT CONNECTED` / éditeur verrouillé], [Vérifiez le sens des câbles MIDI, les ports `SYNTH FROM` / `SYNTH TO` dans `SETTINGS…` → `MIDI & DEVICE`, et que le synthé soit allumé. Si rien ne change, éteignez-le puis rallumez-le. Sous Windows (et en plugin), assurez-vous qu’aucune autre application — y compris le DAW — n’occupe déjà ces ports : voir #link(<windows-et-ports-midi-déjà-en-service>)[section 4].],
    [Badge `DEVICE` sur `UNKNOWN`, ou message « Matrix device is not supported »], [Si le badge affiche `UNKNOWN`, la machine répond mal ou de façon incomplète : revérifiez les ports MIDI et rallumez le synthé. Sur Matrix-6/6R, `UNKNOWN` pour l’EPROM est fréquent et n’empêche pas l’édition. Si le message indique que le synthé n’est pas pris en charge, l’édition reste verrouillée — branchez un Matrix-1000, Matrix-6 ou Matrix-6R, ou changez les ports MIDI.],
    [Note coincée / message invitant à cliquer `PANIC` (bouton éventuellement rouge)], [Cliquez sur `PANIC` dans le groupe `MIDI` et vérifiez que le port `SYNTH TO` est correct. Si le synthé reste figé après un gros transfert SysEx, éteignez-le puis rallumez-le, puis recliquez sur `PANIC` si besoin. Voir #link(<18-couper-les-notes-midi-coincées>)[section 18].],
    [En application autonome : message sur `SYNTH FROM` et `KEYBOARD FROM`], [Choisissez #strong[deux ports MIDI d’entrée distincts]. Le même périphérique ne peut pas servir à la fois pour le synthé et pour le clavier maître.],
    [Le synthé ne répond plus après un chargement Master ou un gros échange SysEx], [Suivez la procédure de la #link(<si-le-synthé-ne-répond-plus>)[section 16] (`INIT` Master, puis ENTER à l’allumage si besoin). `PANIC` peut également aider.],
    [Les contrôles bougent mais le patch ne change pas], [Vérifiez le port `SYNTH TO` et le canal MIDI (Matrix-1000 : `MASTER EDIT` → `MIDI` → `CHANNEL` ; Matrix-6/6R : en façade). Si `STORE` semble ne rien enregistrer, vérifiez `MEMORY PROTECT` / Memory Protect. Voir #link(<8-autoriser-lécriture-dans-le-synthé>)[section 8].],
    [`FREQ < LFO 1` / `PW < LFO 2` : le timbre bouge peu ou pas, sans modulation cyclique], [Sur certains Matrix-1000, ces mods hardwired peuvent rester inertes jusqu’à un cran sur `SPEED < PRESSURE` (`LFO 1`) ou `SPEED < KEYBD` (`LFO 2`). Contournement fiable : brancher le LFO via `MATRIX MODULATION` (#link(<14-éditer-la-matrice-de-modulation>)[section 14]). Ce n’est en général pas un défaut d’envoi du Matrix-Control.],
    [`FM < ENV 3` : pas de FM enveloppe après INIT / édition live], [Sur certains Matrix-1000, la mod hardwired peut rester inerte jusqu’à un cran sur `AMP < VELOCITY` (`ENV 3`). Après `STORE` puis rappel du patch, l’effet part en général dès la première note. Contournement : `MATRIX MODULATION` (`ENV 3` → `VCF FM BY DCO 1`). Même famille de symptôme que `FREQ < LFO 1` / `PW < LFO 2`.],
    [Changement de patch : l’écran ne se met pas à jour], [Vérifiez le port MIDI `SYNTH FROM` dans `SETTINGS…` → `MIDI & DEVICE`. Si vous avez changé de patch en façade, cliquez le titre `INTERNAL PATCHES` pour resynchroniser.],
    [`STORE` ou `PASTE` grisés], [Sur un Matrix-1000, vous êtes probablement sur une banque 2–9 (mémoires d’usine en lecture seule). Passez en banque 0 ou 1, ou utilisez `SAVE AS` puis `STORE` — #link(<cas-des-banques-2-à-9-matrix-1000>)[section 10].],
    [`MASTER EDIT` grisé ; banques / `COPY` / `PASTE` de `BANK UTILITY` grisés], [Vous travaillez sur un Matrix-6/6R. Les boutons `IMPORT` et `EXPORT` restent utilisables tant qu’un synthé est détecté.],
    [Tout `BANK UTILITY` inutilisable, y compris `IMPORT` / `EXPORT`], [Aucun synthé n’est détecté, ou un transfert de banque est déjà en cours.],
    [Compare empêche toute édition], [Cliquez à nouveau sur `C` dans le `PATCH MUTATOR` pour quitter le mode Compare.],
    [Plugin invisible dans le DAW], [Rescannez les plugins, puis vérifiez le format (AU ou VST3) et le dossier de copie. Voir #link(<3-installer-le-matrix-control>)[section 3] et #link(<rescanner-les-plugins-dans-le-daw>)[rescan].],
    [macOS : app ou plugin « endommagé » / développeur non identifié], [Levez d’abord la quarantaine avec `xattr -cr`. Sinon ouvrez #strong[Réglages Système] → #strong[Confidentialité et sécurité] et cliquez #strong[Ouvrir quand même]. Voir #link(<installer-sous-macos>)[section 3].],
    [Windows : SmartScreen (« Windows a protégé votre PC »)], [Cliquez #strong[Informations complémentaires], puis #strong[Exécuter quand même]. Voir #link(<installer-sous-windows>)[section 3].],
    [Pas de notes MIDI dans la version plugin], [Armez la piste Matrix-Control et routez le clavier maître vers cette dernière (#link(<exemple-dans-ableton-live>)[exemples]). `KEYBOARD FROM` reste sur `HOST`.],
    [Assistant `GETTING STARTED` ne s’ouvre plus], [Dans `SETTINGS…` → `GETTING STARTED` → `SETUP WIZARD`, choisissez `SHOW WHEN INCOMPLETE` ou cliquez `RUN SETUP AGAIN`.],
    [Pas de son en application autonome], [Vérifiez `SETTINGS…` → `AUDIO` : type de pilote (`DRIVER TYPE`), interface, entrée, et canaux d’écoute `AUDIO FROM`. Utilisez `PLAY TEST TONE` pour tester la #strong[sortie]. Si le test fonctionne mais le synthé reste muet, vérifiez le câblage d’entrée et, sous macOS / Windows, l’autorisation #strong[Microphone] pour Matrix-Control.],
    [Listes MIDI / audio vides sous Linux], [Vérifiez les droits (groupe `audio` souvent requis), le pilote choisi (`DRIVER TYPE` : JACK lancé, ou ALSA / PipeWire), puis relancez l’application autonome.],
    [Interface VST3 floue dans Ableton Live (Windows)], [Désactivez l’option #strong[Auto-Scale Plugin Window] (clic droit sur la barre du device #strong[en bas], dans la vue Device), puis rechargez le device. Le réglage `UI SCALE` du Matrix-Control est indépendant de ce réglage Ableton Live. Sur la même machine, l’application autonome reste nette.],
    [Deux instances entrent en conflit (détection / édition instable ou incohérente)], [Ne partagez pas les mêmes ports MIDI : attribuez une paire `SYNTH FROM` / `SYNTH TO` distincte à chaque instance (et à chaque machine si vous en avez plusieurs). Voir #link(<4-connecter-le-synthé-établir-la-communication-midi>)[section 4].],
    [Audio en retard dans le DAW], [En version plugin, ajustez `HARDWARE LATENCY` dans `SETTINGS…` → `MIDI & DEVICE`. Vérifiez également la taille de buffer du DAW et de l’interface audio.],
  ),
  kind: table,
)

= 23. Lexique
<lexique>

#figure(
  table(
    columns: (auto, 1fr),
    table.header([Terme], [Définition]),
    [#strong[Afficheur]], [Région graphique ou panneau d’affichage : enveloppes multi-segments DADSR et Track Generator (courbes éditables à la souris) ; `PATCH NAME` (renommable par double-clic quand l’édition est autorisée — voir #link(<nom-des-patches>)[section 13]).],
    [#strong[Application autonome]], [Logiciel Matrix-Control utilisé sans DAW (#emph[Standalone]).],
    [#strong[Standalone]], [Voir #emph[Application autonome].],
    [#strong[ASIO]], [Sous Windows, type de pilote audio courant en MAO (basse latence). Proposé dans l’application autonome aux côtés de WASAPI — voir #link(<onglet-audio>)[section 20]. ASIO est une marque déposée de Steinberg Media Technologies GmbH.],
    [#strong[AU]], [Format de plugin sur macOS (#emph[Audio Unit]).],
    [#strong[CoreAudio]], [Sous macOS, type de pilote audio système. Peut apparaître dans `SETTINGS…` → `AUDIO` → `DRIVER TYPE` en application autonome.],
    [`AUDIO FROM`], [Canaux d’écoute du retour audio du synthé dans `SETTINGS…` → `AUDIO` (application autonome) et à l’étape Audio de l’assistant.],
    [#strong[Banque (Bank)]], [Sur le Matrix-1000 : regroupement de 100 patches. Il y a 10 banques (0–9). Les Matrix-6 et Matrix-6R ne possèdent pas de banques.],
    [#strong[BANK LOCK]], [Dans `MASTER EDIT` → `MISC` : garde la saisie de patch en façade du Matrix-1000 dans la banque courante. Le point décimal de l’afficheur s’allume quand il est actif.],
    [#strong[Bus de modulation]], [Une des dix voies de la section `MATRIX MODULATION` (source, intensité, destination).],
    [#strong[DAW]], [Digital Audio Workstation — ou STAN en français, pour Station de Travail Audio Numérique : un séquenceur audio & MIDI / studio logiciel (Live, Logic, Reason, Reaper…). On dit #emph[un] DAW.],
    [`DEVICE`], [Badge en bas à droite : modèle du synthé détecté et, si disponible, indice d’EPROM ; sur un Matrix-6 ou Matrix-6R : `Matrix-6/6R` sans numéro de version (#link(<principe-de-base-du-matrix-control>)[section 1]) ; sinon état de connexion (`NOT CONNECTED`, parfois `UNKNOWN`). Voir #link(<panneau-footer>)[section 7].],
    [#strong[DCO]], [Oscillateur : source qui produit la forme d’onde de base du patch.],
    [`DCO 2 | DCO 1 MIX`], [Curseur du module `VCF/VCA` qui dose le mélange entre les deux oscillateurs (libellé à l’écran).],
    [`DRIVER TYPE`], [Dans `SETTINGS…` → `AUDIO` (application autonome) : liste du type de pilote / interface audio (CoreAudio sous macOS, pilote système / WASAPI sous Windows, JACK sous Linux…). ASIO sous Windows : voir l’entrée #emph[ASIO] de ce lexique.],
    [#strong[ENV]], [Envelope — enveloppe DADSR Oberheim (Delay, Attack, Decay, Sustain, Release) qui façonne l’évolution du patch dans le temps.],
    [#strong[EPROM]], [Mémoire du firmware du synthé. Sur un Matrix-1000, le type (`FACTORY`, `GLIGLI`, `TAUNTEK`, `UNTERGEEK`…) se choisit dans l’assistant et dans `SETTINGS…` → `MIDI & DEVICE` → `EPROM TYPE` : il conditionne la fluidité SysEx et l’accès à certains contrôles Master. Sur Matrix-6/6R, le badge reste souvent `UNKNOWN` — voir #link(<onglet-midi-device>)[section 20].],
    [#strong[Focus de navigation]], [Dans `PATCH MANAGER` : laquelle des deux sources (`INTERNAL PATCHES` ou `COMPUTER PATCHES`) pilote les boutons `<` / `>` — une seule à la fois ; titre du module en rouge. Voir #link(<12-basculer-entre-patches-internes-et-fichiers-syx>)[section 12].],
    [#strong[FM]], [Modulation de fréquence du filtre par l’oscillateur, pour des timbres plus riches ou métalliques.],
    [`GETTING STARTED`], [Assistant de premier lancement : Skin et taille de fenêtre, ports MIDI depuis / vers le synthé, clavier maître éventuel, et écoute audio en application autonome. S’ouvre au premier lancement ; se relance depuis `SETTINGS…` → `GETTING STARTED` → `SETUP WIZARD`. Voir #link(<6-assistant-de-premier-lancement>)[section 6].],
    [#strong[Groupe] (UI)], [Sous-partie d’un module de l’interface — par ex. `BROWSER` / `MEMORY` dans `INTERNAL PATCHES`, ou `BROWSER` / `STORAGE` dans `COMPUTER PATCHES`.],
    [#strong[Groupes] (Master)], [Fonction du Matrix-1000 reliant plusieurs unités / patches. Pas encore éditables dans le Matrix-Control ; pris en charge à l’import d’un `.m1km` (`MASTER SETTINGS ONLY` / `FULL MASTER`) — voir #link(<groupes-matrix-1000>)[section 16].],
    [#strong[JACK]], [Sous Linux, serveur / pilote audio courant en MAO. Peut apparaître dans `SETTINGS…` → `AUDIO` → `DRIVER TYPE` en application autonome, selon votre installation.],
    [#strong[LFO]], [Oscillateur basse fréquence : utilisé comme modulateur cyclique, il fait vibrer, trembler ou balayer un paramètre.],
    [#strong[MASTER]], [Réglages globaux de la machine (canal MIDI, vibrato, accordage…), distincts d’un patch.],
    [#strong[Matrice de modulation]], [Centre nerveux du synthé : tableau de « câbles virtuels » reliant sources et destinations.],
    [`MEMORY PROTECT`], [Dans `MASTER EDIT` → `MISC` (Matrix-1000) : empêche d’écrire des patches dans la mémoire du synthé. Sur un Matrix-6/6R, l’équivalent se règle à l’arrière de la machine. Sur un Matrix-1000, un équivalent façade existe également (#emph[Ext Funct] / `Pon`–`Pof`). Voir #link(<8-autoriser-lécriture-dans-le-synthé>)[section 8].],
    [#strong[MIDI]], [Protocole qui permet aux instruments et à l’ordinateur de communiquer (notes, commandes, messages détaillés…).],
    [#strong[Module]], [Bloc fonctionnel de l’interface (`DCO 1`, `BANK UTILITY`, `PATCH MUTATOR`, etc.).],
    [#strong[Modulation]], [Faire évoluer automatiquement un paramètre (filtre, volume, hauteur…) à partir d’une source.],
    [`PATCH MUTATOR`], [Fonctionnalité du Matrix-Control permettant de créer des variations aléatoires contrôlées d’un patch.],
    [#strong[Panneau]], [Grande région de la fenêtre principale : `HEADER` (bandeau du haut), `BODY` (trois colonnes du centre), `FOOTER` (bandeau du bas).],
    [`PANIC`], [Bouton du groupe `MIDI` : coupe les notes coincées et ramène les contrôleurs MIDI à un état neutre. Peut passer en rouge si le trafic MIDI vers le synthé sature. Voir #link(<18-couper-les-notes-midi-coincées>)[section 18].],
    [#strong[Patch]], [Ensemble des réglages qui définissent un timbre mémorisé (vocabulaire Oberheim).],
    [`PATCH NAME`], [Afficheur du nom de patch (8 caractères). Renommable par double-clic lorsque le contexte l’autorise (voir #link(<nom-des-patches>)[section 13]).],
    [#strong[Plugin] / #strong[version plugin]], [Le Matrix-Control ouvert #emph[dans] un DAW (par opposition à l’application autonome).],
    [`PLAY TEST TONE`], [Bouton de `SETTINGS…` → `AUDIO` (application autonome) : envoie un court signal de test pour vérifier la chaîne d’écoute. Voir #link(<onglet-audio>)[section 20].],
    [#strong[Portamento]], [Glissando de hauteur entre deux notes.],
    [`PRESENCE CHECK`], [Dans `SETTINGS…` → `MIDI & DEVICE` : fréquence de revérification de la présence du synthé. Sur Matrix-6/6R, `ONCE ON CONNECT` évite des échanges Master trop fréquents. Voir #link(<onglet-midi-device>)[section 20].],
    [#strong[Presse-papiers]], [Mémoire temporaire Copy / Paste #emph[interne] au Matrix-Control (modules ou patches).],
    [#strong[Ramp]], [Montée progressive utilisable comme source de modulation.],
    [#strong[RAM]], [Mémoire en lecture/écriture (#emph[Random Access Memory]) dans laquelle on peut stocker ses propres données puis les relire.],
    [#strong[ROM]], [Mémoire en lecture seule (#emph[Read-Only Memory]), dans laquelle on ne peut pas stocker ses propres données. Sur un Matrix-1000, banques 2–9 : pas de `STORE` / `PASTE` / `INIT` depuis l’éditeur.],
    [#strong[Section]], [Grand ensemble de l’interface (`PATCH EDIT`, `MATRIX MODULATION`, `PATCH MANAGER`, `MASTER EDIT`).],
    [`SKIN`], [Apparence visuelle de l’interface du Matrix-Control (six variantes de base `BLACK/…` et `CREAM/…`, plus la famille `TONES/…` — menu logo et `SETTINGS…` → `USER INTERFACE`).],
    [#strong[STORE]], [Enregistrer le patch courant dans la mémoire du synthé.],
    [`SYNTH FROM` / `SYNTH TO`], [Ports MIDI #strong[depuis] / #strong[vers] le synthé, dans `SETTINGS…` → `MIDI & DEVICE` (`SYNTH FROM` = depuis le MIDI OUT du synthé ; `SYNTH TO` = vers son MIDI IN). Dans le `HEADER`, `FROM SYNTH` / `TO SYNTH` désignent les #strong[voyants] d’activité MIDI.],
    [#strong[SysEx]], [Messages MIDI détaillés propres à une marque / un modèle (#emph[System Exclusive]), utilisés pour éditer le synthé en profondeur.],
    [`.m1kp`], [Ancien fichier de patch hérité du #emph[Matrix-1000 Editor], pris en charge pour rétrocompatibilité. Chargement via `COMPUTER PATCHES` / glisser-déposer ; la sauvegarde produit un `.syx` — voir #link(<formats-de-fichiers-pris-en-charge>)[formats de fichiers].],
    [`.m1km`], [Ancien fichier Master hérité du #emph[Matrix-1000 Editor], pris en charge pour rétrocompatibilité ; peut inclure des données Groupes / cascade. Chargement via `SETTINGS…` → utilitaires Master → `LOAD`, ou glisser-déposer — voir #link(<formats-de-fichiers-pris-en-charge>)[formats de fichiers] et #link(<charger-un-master>)[section 16].],
    [`.syx`], [Format natif SysEx du Matrix-Control pour un Patch ou un Master — voir #link(<formats-de-fichiers-pris-en-charge>)[formats de fichiers].],
    [#strong[Track Generator]], [Remodèle une source de modulation (`INPUT`) via une courbe de transfert à cinq points (`POINT` 1–5) pour produire une nouvelle valeur (`OUTPUT`). On assigne ensuite `TRACK` comme source dans `MATRIX MODULATION`, comme n’importe quelle autre source. Afficheur éditable à la souris.],
    [#strong[VCA]], [Étage de volume du patch (amplificateur commandé).],
    [#strong[VCF]], [Filtre permettant de sculpter le timbre dans le domaine fréquentiel (grave / aigu, résonance).],
    [#strong[VST3]], [Format de plugin très répandu (Windows, macOS, Linux…).],
  ),
  kind: table,
)

= 24. Signaler une erreur
<signaler-une-erreur>

Vous avez repéré une incohérence entre ce que vous voyez à l’écran et ce manuel utilisateur ? Écrivez-moi à #link("mailto:tensquaresoftware@gmail.com?subject=Matrix-Control%20%E2%80%94%20%C3%80%20propos%20du%20manuel%20utilisateur")[tensquaresoftware\@gmail.com] — vos remarques aident à corriger le document et, si besoin, le logiciel.

Dans le message, indiquez si possible : la version du logiciel (couverture de ce manuel ou fenêtre `ABOUT…`), votre système (et le DAW en version plugin), le modèle du synthé (et le type d’EPROM s’il est connu), et — pour un bug — un ZIP du dossier ouvert par `SETTINGS…` → `SUPPORT` → `OPEN LOG FOLDER`, plus une capture d’écran si elle clarifie le problème.

Merci pour votre contribution ! :-)
