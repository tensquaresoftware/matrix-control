Lexique. Les termes techniques et acronymes utilisés dans ce manuel sont expliqués en fin de document, dans le [lexique](#section-15). Vous pouvez y revenir à tout moment.

Sommaire

[1. Bienvenue dans le Matrix-Control [6](#bienvenue-dans-le-matrix-control)](#bienvenue-dans-le-matrix-control)

[Matrix-1000, Matrix-6 et Matrix-6R [6](#matrix-1000-matrix-6-et-matrix-6r)](#matrix-1000-matrix-6-et-matrix-6r)

[Principe de base du Matrix-Control [7](#principe-de-base-du-matrix-control)](#principe-de-base-du-matrix-control)

[Formats de fichiers pris en charge [8](#formats-de-fichiers-pris-en-charge)](#formats-de-fichiers-pris-en-charge)

[Crédits et contacts [8](#crédits-et-contacts)](#crédits-et-contacts)

[2. Équipements nécessaires [9](#équipements-nécessaires)](#équipements-nécessaires)

[Matériel [9](#matériel)](#matériel)

[Ordinateur [9](#ordinateur)](#ordinateur)

[Logiciels [9](#logiciels)](#logiciels)

[3. Installer le Matrix-Control [10](#installer-le-matrix-control)](#installer-le-matrix-control)

[Installation en mode manuel [10](#installation-en-mode-manuel)](#installation-en-mode-manuel)

[Contenu de l'archive ZIP [10](#contenu-de-larchive-zip)](#contenu-de-larchive-zip)

[Installer sous macOS [10](#installer-sous-macos)](#installer-sous-macos)

[Lever le drapeau de quarantaine (souvent nécessaire) [11](#lever-le-drapeau-de-quarantaine-souvent-nécessaire)](#lever-le-drapeau-de-quarantaine-souvent-nécessaire)

[Installer sous Windows [11](#installer-sous-windows)](#installer-sous-windows)

[Installer sous Linux [12](#installer-sous-linux)](#installer-sous-linux)

[4. Connecter le synthé, établir la communication MIDI [13](#connecter-le-synthé-établir-la-communication-midi)](#connecter-le-synthé-établir-la-communication-midi)

[Exemple de câblage [13](#exemple-de-câblage)](#exemple-de-câblage)

[Sélection des ports MIDI [14](#sélection-des-ports-midi)](#sélection-des-ports-midi)

[Témoins d'activité MIDI [14](#témoins-dactivité-midi)](#témoins-dactivité-midi)

[Plusieurs instances du Matrix-Control [14](#plusieurs-instances-du-matrix-control)](#plusieurs-instances-du-matrix-control)

[Synthé non détecté [15](#synthé-non-détecté)](#synthé-non-détecté)

[Windows et ports MIDI déjà en service [15](#windows-et-ports-midi-déjà-en-service)](#windows-et-ports-midi-déjà-en-service)

[5. Lancer le Matrix-Control [16](#lancer-le-matrix-control)](#lancer-le-matrix-control)

[Application autonome [16](#application-autonome)](#application-autonome)

[DAW et plugin [16](#daw-et-plugin)](#daw-et-plugin)

[Jouer et éditer le synthé depuis un DAW [16](#jouer-et-éditer-le-synthé-depuis-un-daw)](#jouer-et-éditer-le-synthé-depuis-un-daw)

[Exemple dans Ableton Live [17](#exemple-dans-ableton-live)](#exemple-dans-ableton-live)

[Autres DAW [18](#autres-daw)](#autres-daw)

[Rescanner les plugins dans le DAW [18](#rescanner-les-plugins-dans-le-daw)](#rescanner-les-plugins-dans-le-daw)

[6. Assistant de premier lancement [19](#assistant-de-premier-lancement)](#assistant-de-premier-lancement)

[Une aide à la configuration du Matrix-Control [19](#une-aide-à-la-configuration-du-matrix-control)](#une-aide-à-la-configuration-du-matrix-control)

[Étapes de configuration [19](#étapes-de-configuration)](#étapes-de-configuration)

[Clavier maître MIDI [20](#clavier-maître-midi)](#clavier-maître-midi)

[Monitoring audio [20](#monitoring-audio)](#monitoring-audio)

[Terminer / relancer l'assistant [21](#terminer-relancer-lassistant)](#terminer-relancer-lassistant)

[7. Fenêtre principale du Matrix-Control [21](#_27799d539a9608a2ec745cbef2ad8ce29c96ee3)](#_27799d539a9608a2ec745cbef2ad8ce29c96ee3)

[Vue d'ensemble [21](#vue-densemble)](#vue-densemble)

[Panneau HEADER [22](#panneau-header)](#panneau-header)

[Panneau BODY [22](#panneau-body)](#panneau-body)

[Panneau FOOTER [22](#panneau-footer)](#panneau-footer)

[8. Autoriser l'écriture dans le synthé [23](#_aef09976e579b0da6bdbce90cbd94ab0575ce65)](#_aef09976e579b0da6bdbce90cbd94ab0575ce65)

[Patches et Master : ce qui est concerné [23](#patches-et-master-ce-qui-est-concerné)](#patches-et-master-ce-qui-est-concerné)

[Matrix-1000 [23](#matrix-1000)](#matrix-1000)

[Autoriser dans le Matrix-Control [23](#autoriser-dans-le-matrix-control)](#autoriser-dans-le-matrix-control)

[Autoriser en façade du synthé [23](#autoriser-en-façade-du-synthé)](#autoriser-en-façade-du-synthé)

[Banques d'usine 2--9 [23](#banques-dusine-29)](#banques-dusine-29)

[Matrix-6 / Matrix-6R [24](#matrix-6-matrix-6r)](#matrix-6-matrix-6r)

[9. Gérer les banques, transférer des patches [25](#gérer-les-banques-transférer-des-patches)](#gérer-les-banques-transférer-des-patches)

[Sélectionner une banque [25](#sélectionner-une-banque)](#sélectionner-une-banque)

[Copier / coller une banque [25](#copier-coller-une-banque)](#copier-coller-une-banque)

[Exporter une banque [26](#exporter-une-banque)](#exporter-une-banque)

[Importer une banque [26](#importer-une-banque)](#importer-une-banque)

[10. Gérer les patches dans le synthé [27](#gérer-les-patches-dans-le-synthé)](#gérer-les-patches-dans-le-synthé)

[Naviguer dans les patches [27](#naviguer-dans-les-patches)](#naviguer-dans-les-patches)

[Initialiser le patch courant [27](#initialiser-le-patch-courant)](#initialiser-le-patch-courant)

[Copier / coller un patch [27](#copier-coller-un-patch)](#copier-coller-un-patch)

[Enregistrer un patch en mémoire [27](#enregistrer-un-patch-en-mémoire)](#enregistrer-un-patch-en-mémoire)

[Si l'enregistrement échoue [28](#si-lenregistrement-échoue)](#si-lenregistrement-échoue)

[Cas des banques 2 à 9 (Matrix-1000) [28](#cas-des-banques-2-à-9-matrix-1000)](#cas-des-banques-2-à-9-matrix-1000)

[11. Gérer les patches dans l'ordinateur [29](#gérer-les-patches-dans-lordinateur)](#gérer-les-patches-dans-lordinateur)

[Naviguer dans un dossier de patches [29](#naviguer-dans-un-dossier-de-patches)](#naviguer-dans-un-dossier-de-patches)

[Sauvegarder un patch dans un fichier .syx [29](#sauvegarder-un-patch-dans-un-fichier-.syx)](#sauvegarder-un-patch-dans-un-fichier-.syx)

[Glisser-déposer un fichier de patch [30](#glisser-déposer-un-fichier-de-patch)](#glisser-déposer-un-fichier-de-patch)

[Nom de fichier et nom interne différents [30](#nom-de-fichier-et-nom-interne-différents)](#nom-de-fichier-et-nom-interne-différents)

[12. Basculer entre patches internes et fichiers .syx [31](#basculer-entre-patches-internes-et-fichiers-.syx)](#basculer-entre-patches-internes-et-fichiers-.syx)

[Donner le focus de navigation [31](#donner-le-focus-de-navigation)](#donner-le-focus-de-navigation)

[Naviguer dans la source active [31](#naviguer-dans-la-source-active)](#naviguer-dans-la-source-active)

[Patch non enregistré [31](#patch-non-enregistré)](#patch-non-enregistré)

[13. Éditer un patch [33](#éditer-un-patch)](#éditer-un-patch)

[Modules de synthèse [33](#modules-de-synthèse)](#modules-de-synthèse)

[Ajuster un curseur [33](#ajuster-un-curseur)](#ajuster-un-curseur)

[Ajuster un menu déroulant [34](#ajuster-un-menu-déroulant)](#ajuster-un-menu-déroulant)

[Initialiser, copier, coller un module [34](#initialiser-copier-coller-un-module)](#initialiser-copier-coller-un-module)

[Nom des patches [35](#nom-des-patches)](#nom-des-patches)

[Renommer le patch courant [35](#renommer-le-patch-courant)](#renommer-le-patch-courant)

[Patches d'usine [35](#patches-dusine)](#patches-dusine)

[Patches .syx [35](#patches-.syx)](#patches-.syx)

[Patch initialisé [35](#patch-initialisé)](#patch-initialisé)

[14. Éditer la matrice de modulation [36](#éditer-la-matrice-de-modulation)](#éditer-la-matrice-de-modulation)

[Bus de modulation [36](#bus-de-modulation)](#bus-de-modulation)

[Initialiser / copier / coller [36](#initialiser-copier-coller)](#initialiser-copier-coller)

[Réordonner les bus [36](#réordonner-les-bus)](#réordonner-les-bus)

[15. Créer des variations de patch [37](#créer-des-variations-de-patch)](#créer-des-variations-de-patch)

[Commutateurs de modules [37](#commutateurs-de-modules)](#commutateurs-de-modules)

[Réglages du Patch Mutator [38](#réglages-du-patch-mutator)](#réglages-du-patch-mutator)

[Actions du Patch Mutator [38](#actions-du-patch-mutator)](#actions-du-patch-mutator)

[Mode Compare et verrouillage de l'édition [38](#mode-compare-et-verrouillage-de-lédition)](#mode-compare-et-verrouillage-de-lédition)

[Exporter l'historique de mutations [38](#exporter-lhistorique-de-mutations)](#exporter-lhistorique-de-mutations)

[16. Gérer les paramètres Master du synthé [40](#gérer-les-paramètres-master-du-synthé)](#gérer-les-paramètres-master-du-synthé)

[Modules MIDI, VIBRATO, MISC [40](#modules-midi-vibrato-misc)](#modules-midi-vibrato-misc)

[Rappel concernant la protection mémoire [40](#rappel-concernant-la-protection-mémoire)](#rappel-concernant-la-protection-mémoire)

[Charger un Master [40](#charger-un-master)](#charger-un-master)

[Via la fenêtre SETTINGS... [40](#via-la-fenêtre-settings)](#via-la-fenêtre-settings)

[Par glisser-déposer [40](#par-glisser-déposer)](#par-glisser-déposer)

[Enregistrer ou réinitialiser un Master [41](#enregistrer-ou-réinitialiser-un-master)](#enregistrer-ou-réinitialiser-un-master)

[Groupes (Matrix-1000) [41](#groupes-matrix-1000)](#groupes-matrix-1000)

[Si le synthé ne répond plus [41](#si-le-synthé-ne-répond-plus)](#si-le-synthé-ne-répond-plus)

[17. Annuler / rétablir un réglage [42](#annuler-rétablir-un-réglage)](#annuler-rétablir-un-réglage)

[18. Couper les notes MIDI coincées [43](#couper-les-notes-midi-coincées)](#couper-les-notes-midi-coincées)

[19. Skin et taille de la fenêtre [44](#skin-et-taille-de-la-fenêtre)](#skin-et-taille-de-la-fenêtre)

[Menu du logo MATRIX-CONTROL [44](#menu-du-logo-matrix-control)](#menu-du-logo-matrix-control)

[Raccourcis clavier [44](#raccourcis-clavier)](#raccourcis-clavier)

[20. Préférences du logiciel [46](#préférences-du-logiciel)](#préférences-du-logiciel)

[Onglet GETTING STARTED [46](#onglet-getting-started)](#onglet-getting-started)

[Onglet USER INTERFACE [46](#onglet-user-interface)](#onglet-user-interface)

[Onglet MIDI & DEVICE [46](#onglet-midi-device)](#onglet-midi-device)

[Onglet AUDIO [47](#onglet-audio)](#onglet-audio)

[Onglet PATCH [48](#onglet-patch)](#onglet-patch)

[Onglet MASTER [49](#onglet-master)](#onglet-master)

[Onglet PATCH MUTATOR [49](#onglet-patch-mutator)](#onglet-patch-mutator)

[Onglet SUPPORT [49](#onglet-support)](#onglet-support)

[21. Application autonome vs Plugin [50](#application-autonome-vs-plugin)](#application-autonome-vs-plugin)

[Différences à l'usage [50](#différences-à-lusage)](#différences-à-lusage)

[Mémorisation des réglages [50](#mémorisation-des-réglages)](#mémorisation-des-réglages)

[Dans l'application autonome [50](#dans-lapplication-autonome)](#dans-lapplication-autonome)

[Dans le plugin [51](#dans-le-plugin)](#dans-le-plugin)

[Ce qui n'est pas restauré [51](#ce-qui-nest-pas-restauré)](#ce-qui-nest-pas-restauré)

[22. Guide de dépannage [52](#guide-de-dépannage)](#guide-de-dépannage)

[Lexique [54](#lexique)](#lexique)

# 1. Bienvenue dans le Matrix-Control

Le **Matrix-Control** est un **éditeur MIDI** moderne pour les synthétiseurs Oberheim **Matrix-1000**, **Matrix-6** et **Matrix-6R**. Il s'agit d'une refonte complète de mon périphérique Max for Live *Matrix-1000 Editor* diffusé en décembre 2020 sur [maxforlive.com](https://maxforlive.com/library/device/6806/matrix-1000-editor). Pensé d'abord pour le **Matrix-1000** --- parce qu'il n'est pas programmable en façade --- le Matrix-Control est également très utile aux possesseurs de **Matrix-6** et **Matrix-6R**. Il a été développé avec l'aide de l'intelligence artificielle ([Cursor](https://cursor.com/)) et de la [méthode BMad](https://bmadcode.com/), puis écrit entièrement en C++ --- un langage de référence dans l'audionumérique.

![Fenêtre principale du Matrix-Control avec un synthé Oberheim Matrix-1000 détecté.](media/image1.png){width="6.291666666666667in" height="4.04051946631671in"}

## Matrix-1000, Matrix-6 et Matrix-6R

Les synthétiseurs Oberheim **Matrix-1000**, **Matrix-6** et **Matrix-6R** forment une même famille. Ils partagent en grande partie la même architecture sonore : deux oscillateurs (DCO), un filtre passe-bas résonant (VCF), deux amplificateurs (VCA), trois enveloppes (ENV), deux modulateurs cycliques (LFO) ainsi qu'une matrice de modulation très complète (MATRIX MODULATION) --- le « cœur Matrix » qui a donné son nom à ces machines.

![Synthétiseur Oberheim Matrix-1000 (1987, Black version).](media/image2.jpg){width="6.291666666666667in" height="2.2838746719160103in"}

Principales différences à l'usage :

+----------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------+------------------------------------------------------------------------------+
| Usage                | Matrix-1000                                                                                                                                                | Matrix-6/6R                                                                  |
+:=====================+:===========================================================================================================================================================+:=============================================================================+
| **Façade**           | Non programmable en façade (très peu de boutons) : un éditeur externe devient indispensable pour exploiter tout le potentiel de la machine                 | Programmables en façade --- version clavier (Matrix-6) ou rack (Matrix-6R)   |
+----------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------+------------------------------------------------------------------------------+
| **Mémoire**          | **10 banques** (0--9), **100 patches** par banque                                                                                                          | **100 patches** seulement (pas de banques)                                   |
+----------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------+------------------------------------------------------------------------------+
| **Réglages globaux** | Master incluant notamment les **Groupes** propres au Matrix-1000 (pas encore éditables dans le Matrix-Control --- voir [section 16](#groupes-matrix-1000)) | Master différent sur quelques points ; **pas de Groupes**                    |
|                      |                                                                                                                                                            |                                                                              |
| **(Master)**         |                                                                                                                                                            |                                                                              |
+----------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------+------------------------------------------------------------------------------+
| **Autres écarts**    | Pas de mode Split ; sortie audio mono uniquement                                                                                                           | Mode Split ; sortie audio stéréo ; davantage de commandes directes en façade |
+----------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------+------------------------------------------------------------------------------+

Sur le Matrix-1000, les banques **0** et **1** sont réinscriptibles (mémoire utilisateur). Les banques **2 à 9** sont en lecture seule (mémoire d'usine) : on y consulte les sons d'origine, on ne les écrase pas.

## Principe de base du Matrix-Control

Le Matrix-Control agit comme une télécommande MIDI à l'écran --- boutons, curseurs, menus et afficheurs --- en échangeant des messages MIDI « System Exclusive » (SysEx) avec la machine. Le logiciel ne produit pas de son : celui-ci est toujours généré par votre synthé. Le chemin audio (sortie du synthé vers votre système d'écoute) se règle dans la configuration matérielle ; le détail figure à la [section 4](#_f7c29952bc2d3b95da7ee070c10544a8670ec3f).

Vous pouvez utiliser le Matrix-Control :

- **En tant qu'application autonome** (Standalone), sans DAW

- **En tant que plugin dans un DAW** (Ableton Live, Logic Pro, Reason Studios, Bitwig Studio, Cubase, Reaper, GarageBand, etc.), ouvert comme un instrument virtuel qui pilote le synthé en MIDI

Dès que les connexions MIDI sont opérationnelles, le Matrix-Control demande au synthé de s'identifier. En bas à droite, le badge DEVICE affiche alors le **modèle** détecté (par ex. « Matrix-1000 ») et, quand l'information est disponible, une indication liée à l'**EPROM**. Si la communication n'est pas encore établie, le badge indique NOT CONNECTED.

**À noter.** Interrogés en MIDI, les Matrix-6 et Matrix-6R ne renvoient pas d'informations aussi détaillées qu'un Matrix-1000. En présence de ces modèles, le badge DEVICE affiche donc simplement Matrix-6/6R, sans numéro de version.

## Formats de fichiers pris en charge

Le Matrix-Control s'appuie **nativement** sur le format standard **.syx** (fichiers SysEx) pour les Patches et les Masters, à la sauvegarde comme au chargement de données. Les fichiers **.syx** générés peuvent également être renvoyés au synthé à l'aide d'un utilitaire SysEx classique --- par exemple [SysEx Librarian](https://www.snoize.com/SysExLibrarian/) (macOS) ou [MIDI-OX](https://www.midiox.com/) (Windows) --- sans ouvrir ni installer le Matrix-Control. C'est pratique si vous voulez seulement charger un Patch ou un Master depuis un autre ordinateur (réécoute rapide, restitution d'une sauvegarde, machine de scène non équipée du Matrix-Control, etc.).

Le partage entre possesseurs de Matrix-1000, Matrix-6 ou Matrix-6R est tout aussi simple : vous envoyez par e-mail, ou mettez en ligne, un dossier ou une archive ZIP de Patches et de Masters. Le destinataire n'a **pas** besoin d'installer le Matrix-Control pour transmettre ces .syx au synthé ; un utilitaire SysEx et une interface MIDI suffisent.

Pour la **rétrocompatibilité** avec le *Matrix-1000 Editor*, il lit également les anciens formats **.m1kp** (Patch) et **.m1km** (Master). Ces fichiers restent pris en charge au chargement ; la sauvegarde depuis le Matrix-Control produit en revanche un .syx (le .m1kp ou .m1km d'origine n'est pas réécrit). Le détail d'usage figure aux [sections 11](#_b663761ce7f701972c4c19224afd518375ce258) et [16](#_a88ab1968d4f8834394e8bac5e4dfb4edd9dea3).

## Crédits et contacts

Cliquez sur le logo MATRIX-CONTROL puis le menu ABOUT.... La version du Matrix-Control ainsi que les coordonnées du développeur sont indiquées ici.

![Fenêtre ABOUT du Matrix-Control.](media/image3.png){width="2.4374300087489065in" height="1.4814807524059492in"}

# 2. Équipements nécessaires

## Matériel

- Un synthétiseur Oberheim **Matrix-1000**, **Matrix-6** ou **Matrix-6R**

- Une interface MIDI : boîtier USB-MIDI dédié, ou interface audio équipée de connecteurs MIDI au format DIN 5 broches, selon votre installation

- **Deux câbles MIDI** au format **DIN 5 broches** pour une communication **bidirectionnelle** (ordinateur ⬄ synthé) :

  - De l'ordinateur **vers** le synthé (pour transmettre les patches et les réglages globaux « Master »)

  - Du synthé **vers** l'ordinateur (afin que le Matrix-Control puisse reconnaître la machine, lire le patch courant, etc.)

- Un **chemin audio** : sortie du synthé vers une entrée d'interface audio, une table de mixage ou des enceintes (schéma et réglages à la [section 4](#_f7c29952bc2d3b95da7ee070c10544a8670ec3f))

## Ordinateur

  -----------------------------------------------------------------------------------------
  Système                                    Ce que vous pouvez installer
  ------------------------------------------ ----------------------------------------------
  **macOS** (Apple Silicon ou Intel)         Application autonome, plugin VST3, plugin AU

  **Windows** 10 ou 11                       Application autonome, plugin VST3

  **Linux** (Ubuntu 24.x / 26.x ou proche)   Application autonome, plugin VST3
  -----------------------------------------------------------------------------------------

## Logiciels

- Le Matrix-Control (application autonome et / ou plugins fournis lors du téléchargement)

- **Soit** uniquement l'application autonome --- un DAW n'est alors **pas** nécessaire

- **Soit** un DAW (Ableton Live, Bitwig Studio, Logic Pro, Cubase, Reason, Reaper, GarageBand, etc.) si vous voulez utiliser le plugin VST3 ou AU

L'interface du Matrix-Control est exclusivement en **anglais** : ce manuel traduit et explique chaque section au fil de la lecture.

# 3. Installer le Matrix-Control

Cette section sert uniquement à **copier les fichiers** aux bons emplacements sur votre ordinateur. Ne lancez pas encore le Matrix-Control, branchez d'abord le synthé ([section 4](#_f7c29952bc2d3b95da7ee070c10544a8670ec3f)), et seulement ensuite ouvrez le logiciel ([section 5](#_204cc0dca0eef28358e30b9fea218be46ee8170)).

## Installation en mode manuel

Le Matrix-Control est livré dans une **archive ZIP**, et volontairement sans assistant d'installation du type « Suivant → Suivant → Terminer ». Vous extrayez donc l'archive, puis vous copiez vous-même l'application et/ou les plugins aux emplacements habituels de votre système (détail ci-dessous selon macOS, Windows ou Linux).

**Pourquoi cette installation « à la main » ?** Le Matrix-Control est mis gratuitement à disposition de la communauté. Un programme payant chez Apple (notarisation) ou Microsoft (signature éditeur Windows) permettrait un installeur « officiel », une copie automatique des fichiers aux bons endroits, et une certification reconnue par le système. Ces frais annuels ne font pas partie du projet : ils n'apporteraient rien au fonctionnement du logiciel. En contrepartie, au premier lancement, macOS ou Windows peuvent afficher un avertissement de sécurité (« développeur non identifié », fichier « endommagé », SmartScreen...). Ce comportement est **attendu** : ce n'est en principe ni un virus, ni un défaut du Matrix-Control. Les sous-sections par système indiquent comment lever ces blocages le moment venu.

## Contenu de l'archive ZIP

Selon votre système, l'archive ZIP contient :

- l'**application autonome** (Standalone)

- le **plugin VST3** (macOS, Windows, Linux)

- sur **macOS seulement** : le **plugin AU** (.component)

- un dossier **Documentation/** (contenant ce manuel utilisateur et, pour le Matrix-1000, la liste [Oberheim Matrix-1000 -- Factory Patch Names](Oberheim-Matrix-1000-Factory-Patch-Names.pdf) ; d'autres documents peuvent accompagner l'archive ZIP)

## Installer sous macOS

Voici les emplacements où copier les fichiers (le signe \~ désigne votre dossier personnel, par ex. /Users/VotreNom) :

  --------------------------------------------------------------------------------------------
  Fichier                                Destination
  -------------------------------------- -----------------------------------------------------
  Plugin AU (Matrix-Control.component)   \~/Library/Audio/Plug-Ins/Components/

  Plugin VST3 (Matrix-Control.vst3)      \~/Library/Audio/Plug-Ins/VST3/

  Application (Matrix-Control.app)       /Applications/ (ou à côté du ZIP, si vous préférez)
  --------------------------------------------------------------------------------------------

Dans le Finder, le dossier Library de votre compte est souvent masqué : menu **Aller** → **Aller au dossier...**, puis collez le chemin voulu.

### Lever le drapeau de quarantaine (souvent nécessaire)

Après un téléchargement (navigateur, GitHub...), macOS peut indiquer que l'application ou le plugin est « endommagé » / *damaged*. Dans ce cas, ouvrez l'application **Terminal** du Mac (Spotlight → Terminal, ou Applications → Utilitaires), tapez xattr -cr suivi d'un espace sans valider, puis glissez-déposez depuis le Finder chacun des fichiers que vous avez copiés (Matrix-Control.app, Matrix-Control.vst3, Matrix-Control.component). Séparez-les par un espace, omettez ce que vous n'avez pas installé, puis validez avec Entrée. Si la commande réussit, le Terminal n'affiche en général rien de plus --- c'est normal. Vous n'aurez plus besoin du Terminal pour la suite.

Exemple de ligne (adaptez les chemins si besoin) :

    xattr -cr /Applications/Matrix-Control.app \
      ~/Library/Audio/Plug-Ins/VST3/Matrix-Control.vst3 \
      ~/Library/Audio/Plug-Ins/Components/Matrix-Control.component

Quand vous ouvrirez l'application Matrix-Control pour la première fois ([section 5](#_204cc0dca0eef28358e30b9fea218be46ee8170)), si macOS la bloque (développeur non identifié, ou message du type « Apple n'a pas pu vérifier... »), essayez d'abord de l'ouvrir une fois, puis allez dans **Réglages Système** → **Confidentialité et sécurité**, descendez jusqu'à la section **Sécurité**, et cliquez **Ouvrir quand même**. Ce bouton reste disponible pendant environ une heure après la tentative ; s'il a disparu, rouvrez l'application une fois, puis revenez dans ce panneau. Confirmez avec votre mot de passe ou Touch ID. Depuis **macOS Sequoia**, l'ancien contournement clic droit → **Ouvrir** ne suffit plus.

## Installer sous Windows

+-----------------------------------+-----------------------------------------+
| Fichier                           | Destination                             |
+:==================================+:========================================+
| Plugin VST3 (Matrix-Control.vst3) | C:\\Program Files\\Common Files\\VST3\\ |
|                                   |                                         |
|                                   | (souvent réservé aux administrateurs)   |
+-----------------------------------+-----------------------------------------+
| Application (Matrix-Control.exe)  | L'emplacement de votre choix            |
+-----------------------------------+-----------------------------------------+

Si Windows refuse la copie du VST3 (accès refusé / droits administrateur), ce n'est pas bloquant. Placez alors le fichier dans un dossier que vous contrôlez --- par exemple C:\\Users\\VotreNom\\Documents\\VST3\\ --- ou dans un dossier de plugins déjà utilisé par votre DAW, puis **ajoutez ce dossier** dans les préférences plugins du DAW avant de rescanner ([section 5](#rescanner-les-plugins-dans-le-daw)).

Quand vous lancerez l'application Matrix-Control pour la première fois ([section 5](#_204cc0dca0eef28358e30b9fea218be46ee8170)), **SmartScreen** peut afficher « Windows a protégé votre PC ». Cliquez **Informations complémentaires** (lien souvent discret en bas à gauche), puis **Exécuter quand même**. Acceptez une éventuelle confirmation administrateur.

## Installer sous Linux

  --------------------------------------------------------------------------------------------------------
  Fichier                                Destination
  -------------------------------------- -----------------------------------------------------------------
  Plugin VST3 (Matrix-Control.vst3)      \~/.vst3/ (dossier souvent masqué ; créez-le s'il n'existe pas)

  Application (binaire Matrix-Control)   L'emplacement de votre choix
  --------------------------------------------------------------------------------------------------------

Utilisez le raccourci clavier Ctrl+H pour afficher les fichiers cachés dans le gestionnaire de fichiers (Nautilus sous Ubuntu). Variante en ligne de commande : mkdir -p \~/.vst3 puis copiez le .vst3 dedans.

Si Linux refuse de lancer l'application autonome (« Permission denied »), rendez le fichier exécutable une fois : dans le Terminal, tapez chmod +x suivi d'un espace, glissez-déposez le binaire Matrix-Control, puis Entrée.

Les fichiers sont en place. Passez à la [section 4](#_f7c29952bc2d3b95da7ee070c10544a8670ec3f) pour brancher le synthé, puis à la [section 5](#_204cc0dca0eef28358e30b9fea218be46ee8170) pour ouvrir le Matrix-Control.

# 

# 4. Connecter le synthé, établir la communication MIDI

C'est l'étape la plus importante côté matériel --- à faire **avant** d'ouvrir le Matrix-Control. Tant que le synthé n'est pas reconnu, une grande partie de l'éditeur reste indisponible (fenêtre grisée) ; et sans sortie audio branchée, vous n'entendrez pas vos changements. Vous pourrez encore peaufiner vos ports MIDI pendant l'assistant GETTING STARTED ([section 6](#_267e5587fcd80f458bcadb8a207edc78747cea3)).

## Exemple de câblage

Voici un exemple de branchement courant : le synthé échange le MIDI dans les **deux** sens avec une interface audio/MIDI, et renvoie son audio vers une entrée ligne de cette interface. L'ordinateur (DAW + Matrix-Control) dialogue en USB avec l'interface audio/MIDI et un clavier maître ou contrôleur MIDI (facultatif), également connecté en USB à l'ordinateur.

Les connecteurs et les boîtiers (interface audio/MIDI, interface MIDI dédiée, etc.) dépendent de votre installation ; le schéma ci-dessous indique surtout le **sens** des liaisons à respecter.

![Exemple de câblage MIDI et audio (clavier maître facultatif).](media/image4.png){width="6.291666666666667in" height="2.6555839895013125in"}

Dans l'ordre, côté matériel :

1.  **MIDI OUT** de l'interface / de l'ordinateur → **MIDI IN** du synthé

2.  **MIDI OUT** du synthé → **MIDI IN** de l'interface / de l'ordinateur (les **deux** sens sont obligatoires)

3.  **Sortie audio** du synthé → entrée de votre interface audio, table de mixage ou enceintes

4.  Allumez le synthé et votre interface audio/MIDI

5.  Vérifiez que le canal MIDI du synthé est cohérent avec celui que vous utiliserez pour jouer et éditer (sur un Matrix-1000, vous pourrez également le régler depuis le Matrix-Control dans MASTER EDIT → MIDI → CHANNEL)

Réservez une **paire de ports MIDI dédiée** au synthé (entrée + sortie). Cela évite que d'autres appareils du home studio reçoivent les messages SysEx du synthé, et que celui-ci soit perturbé par le trafic MIDI d'une autre machine.

## Sélection des ports MIDI

Vous réglerez ces ports dans l'assistant GETTING STARTED ([section 6](#_267e5587fcd80f458bcadb8a207edc78747cea3)), puis vous pourrez les revoir dans SETTINGS... → MIDI & DEVICE --- détail dans [section 20](#_029ad9c7fd7b624a0887be6ee71c7a21fc56349).

  -----------------------------------------------------------------------------------------------------------------------------------------
  Libellé         Rôle
  --------------- -------------------------------------------------------------------------------------------------------------------------
  SYNTH FROM      Port MIDI **depuis** le synthé (branché sur son MIDI OUT). Si rien n'est choisi : NO INPUT

  SYNTH TO        Port MIDI **vers** le synthé (branché sur son MIDI IN). Si rien n'est choisi : NO OUTPUT

  KEYBOARD FROM   En **application autonome** : port du clavier maître. Dans la **version plugin** : fixé à HOST (notes et CC via le DAW)
  -----------------------------------------------------------------------------------------------------------------------------------------

## Témoins d'activité MIDI

Dans le bandeau du haut (HEADER), le groupe MIDI comporte des **LEDs** FROM SYNTH, TO SYNTH et FROM KEYBOARD qui clignotent lorsque des messages MIDI circulent. Les mêmes voyants se retrouvent dans SETTINGS... → MIDI & DEVICE : ils aident à sélectionner les bons ports. Quand le Matrix-Control interroge le synthé à intervalle régulier et que celui-ci répond, ou lorsque vous jouez sur le clavier MIDI, le clignotement des LEDs confirme que les ports choisis correspondent au matériel branché.

Dès que les ports sont ouverts, le Matrix-Control demande au synthé de s'identifier : le badge DEVICE (en bas à droite de la fenêtre) affiche alors le modèle --- et, si possible, un indice sur la version de l'EPROM. Les ports choisis sont mémorisés d'une session à l'autre --- voir [section 21](#_dcd88be505f5832bf954ad7ed52119333a39c4d).

## Plusieurs instances du Matrix-Control

Si vous possédez plusieurs machines --- par exemple un **Matrix-1000** et un **Matrix-6R**, ou deux **Matrix-1000** --- vous pouvez ouvrir **plusieurs instances du Matrix-Control, une par synthé**. Chaque instance doit alors gérer sa propre paire de ports SYNTH FROM / SYNTH TO, branchée sur **sa** machine. Deux synthés = deux jeux de ports MIDI distincts.

## Synthé non détecté

Si aucun synthé n'est reconnu, un message s'affiche en bas à gauche de la fenêtre et indique :

*No synth detected - check MIDI cables, Settings \> MIDI & DEVICE, and power-cycle your Matrix.*

Les sections d'édition du Matrix-Control restent alors verrouillées (zone grisée dans la fenêtre principale). C'est voulu : le logiciel n'envoie pas de modifications tant que le synthé n'est pas détecté.

## Windows et ports MIDI déjà en service

Sous Windows, un port MIDI est en principe réservé à une seule application à la fois. Si un autre logiciel l'occupe déjà, fermez-le, ou utilisez un port MIDI virtuel (par exemple [loopMIDI](https://www.tobias-erichsen.de/software/loopmidi.html)) pour partager le flux.

Le câblage est prêt. Vous pouvez maintenant ouvrir le Matrix-Control --- [section 5](#_204cc0dca0eef28358e30b9fea218be46ee8170).

# 

# 5. Lancer le Matrix-Control

Une fois les fichiers installés ([section 3](#_773b2a6eff2dbdf0806942d7979246671f91b65)) et le synthé branché ([section 4](#_f7c29952bc2d3b95da7ee070c10544a8670ec3f)), ouvrez le Matrix-Control --- en **application autonome**, ou en **plugin** dans votre DAW habituel.

## Application autonome

1.  Lancez l'application **Matrix-Control**

2.  Au premier lancement, l'assistant GETTING STARTED s'ouvre automatiquement --- détail à la [section 6](#_267e5587fcd80f458bcadb8a207edc78747cea3)

3.  Vous pourrez ensuite revoir les réglages dans SETTINGS... --- détail à la [section 20](#_029ad9c7fd7b624a0887be6ee71c7a21fc56349)

Sous macOS ou Windows, un avertissement de sécurité peut apparaître : suivez les indications de la [section 3](#installer-sous-macos) ou [section 3 --- Windows](#installer-sous-windows).

## DAW et plugin

1.  Créez une piste **MIDI / instrument**

2.  Chargez le **Matrix-Control** comme instrument virtuel (après le [rescan](#rescanner-les-plugins-dans-le-daw) des plugins, si besoin)

3.  Au premier lancement, l'assistant GETTING STARTED s'ouvre automatiquement --- détail à la [section 6](#_267e5587fcd80f458bcadb8a207edc78747cea3)

4.  Assurez-vous que la piste peut envoyer et recevoir du MIDI vers / depuis votre interface (selon votre DAW)

5.  Pour l'écoute : prévoyez également une **piste audio** séparée pour le retour audio du synthé --- détail ci-dessous

### Jouer et éditer le synthé depuis un DAW

Dans la version plugin, le Matrix-Control se comporte comme un **instrument virtuel** : vous le chargez sur une piste MIDI / instrument, vous jouez depuis le clavier maître quand cette piste est **armée**, et KEYBOARD FROM reste sur HOST. Particularité importante : le plugin **ne sort pas le son** du synthé --- celui-ci arrive sur une **piste audio séparée**, branchée sur la sortie de la machine via votre interface.

Deux flux MIDI coexistent au sein du Matrix-Control :

- **Jouer** --- les notes MIDI (et autres messages de jeu tels que les contrôleurs continus ou « CC ») suivent l'armement de la piste Matrix-Control, comme pour un instrument virtuel classique

- **Éditer** --- la liaison SYNTH FROM / SYNTH TO avec le synthé reste **active en permanence**, que la piste MIDI soit armée ou non. Vous pouvez donc éditer à l'écran sans vous soucier de l'armement, ce qui s'avère très pratique au quotidien

### Exemple dans Ableton Live

1.  Créez une piste **MIDI** (ou Instrument) et chargez le plugin **Matrix-Control**

2.  Armez la piste (ou activez le monitoring MIDI) pour jouer le son du synthé

3.  Choisissez votre clavier maître comme entrée MIDI, ou laissez « All Ins » si c'est votre unique clavier

4.  Créez une piste **audio** branchée sur la sortie du synthé via votre interface, et réglez l'option **Monitor** sur **In**

5.  Jouez quand la piste Matrix-Control est armée ; éditez à tout moment grâce à SYNTH FROM / SYNTH TO actifs en permanence

Par prudence --- et en jeu live devant une audience, c'est indispensable --- baissez le fader de la piste du Matrix-Control à **-inf**. Le plugin est conçu pour être totalement silencieux en sortie ; fermer le fader offre toutefois une double sécurité et évite tout risque de bruit ou de routage malencontreux sur un gros système de sonorisation. Le son en provenance du synthé se gère sur la piste audio dédiée au monitoring : vous en gardez le contrôle comme pour n'importe quelle autre piste du projet.

![Exemple dans Ableton Live : piste MIDI Matrix-Control (fader à **-inf**), piste audio du synthé avec **Monitor : In**.](media/image5.png){width="6.291666666666667in" height="3.9509055118110235in"}

### Autres DAW

Dans Logic Pro, Reason Studios, Bitwig Studio, Cubase, Reaper, etc., le principe est le même : piste MIDI / instrument pour le Matrix-Control (armée pour jouer), piste audio séparée pour le retour du synthé, et édition toujours active via SYNTH FROM / SYNTH TO. Cherchez l'équivalent de **Monitor : In** --- l'écoute permanente de l'entrée (également appelée « input monitoring »). Si votre DAW n'offre pas cette option, maintenez la piste audio armée. Gardez également le fader de la piste Matrix-Control à **-inf**, en particulier lors d'une performance live.

### Rescanner les plugins dans le DAW

Après la copie des fichiers ([section 3](#_773b2a6eff2dbdf0806942d7979246671f91b65)), ouvrez les préférences de votre DAW (Plugins / VST / VST3 / Audio Units) et lancez un **rescan** (ou « Actualiser »). Sans cette étape, les fichiers peuvent être correctement placés sur le disque tout en restant invisibles dans la liste des instruments. Si vous avez choisi un dossier VST3 non standard sous Windows, ajoutez-le d'abord dans ces préférences.

# 

# 6. Assistant de premier lancement

## Une aide à la configuration du Matrix-Control

Au premier lancement, le Matrix-Control ouvre automatiquement l'assistant **GETTING STARTED**. Celui-ci est organisé en plusieurs étapes et vous aide à configurer l'essentiel avant d'éditer votre synthé : taille de la fenêtre (UI SCALE), apparence graphique (SKIN), ports MIDI vers / depuis le synthé, clavier maître éventuel, et --- en application autonome --- chemin d'écoute audio. Rien n'est définitif : vous pourrez tout revoir par la suite dans la fenêtre SETTINGS....

![Fenêtre GETTING STARTED à l'étape d'introduction.](media/image6.png){width="6.291666666666667in" height="4.04051946631671in"}

## Étapes de configuration

L'écran d'accueil de l'assistant propose un bouton CONTINUE pour démarrer les réglages (recommandé), et un bouton CONFIGURE LATER si vous préférez configurer plus tard. Avec CONTINUE, l'assistant enchaîne :

  ----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  Étape   À l'écran             Ce que vous faites
  ------- --------------------- ----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  1       USER INTERFACE        Choisir une taille de fenêtre (UI SCALE) et une apparence graphique (SKIN)

  2       SYNTH COMMUNICATION   Sélectionner les ports MIDI pour une communication bidirectionnelle avec le synthé (SYNTH FROM / SYNTH TO), puis indiquer le type d'EPROM installée dans la machine (EPROM TYPE)

  3       MIDI KEYBOARD         Sélectionner un clavier maître MIDI (facultatif, détail ci-dessous)

  4       AUDIO                 Écoute du synthé (application autonome seulement --- détail ci-dessous)
  ----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

Le type d'EPROM conditionne la fluidité des échanges SysEx et, sur Matrix-1000, l'accès à certains contrôles Master. Vous pourrez le revoir à tout moment dans SETTINGS... → MIDI & DEVICE --- détail à la [section 20](#_77e9fc430751869b4f757e2ff3194eb35f58e71).

Après l'étape d'introduction, naviguez avec PREVIOUS et NEXT, puis FINISH à la dernière étape. Vous pouvez avancer même si le synthé n'est pas encore reconnu : vérifiez le câblage de la [section 4](#_f7c29952bc2d3b95da7ee070c10544a8670ec3f) si besoin, et réglez les ports ici ou dans SETTINGS....

## Clavier maître MIDI

- **Application autonome :** la liste KEYBOARD FROM sert à choisir le port MIDI correspondant à votre clavier maître. Si vous possédez un Matrix-6 et que vous jouez directement sur son clavier, ou si vous ne souhaitez pas utiliser de clavier maître, vous pouvez sauter cette étape en cliquant sur SKIP

- **Version plugin :** les notes MIDI proviennent directement du DAW, il n'y a donc rien à régler ici (KEYBOARD FROM est fixé à HOST). Des exemples de branchement figurent à la [section 5](#jouer-et-éditer-le-synthé-depuis-un-daw)

## Monitoring audio

- **Application autonome :** l'étape AUDIO demande de choisir une interface (DRIVER TYPE / périphérique) et les canaux d'écoute AUDIO FROM pour récupérer le son provenant du synthé. Vous pourrez revoir ces réglages --- et le INPUT GAIN du bandeau --- dans la fenêtre SETTINGS... → AUDIO ([section 20](#onglet-audio)). Le bouton PLAY TEST TONE de cet onglet envoie un court signal de test dans vos enceintes ou votre casque : il sert à vérifier rapidement que la chaîne d'écoute de l'application autonome fonctionne, indépendamment du synthé.

  Vous pouvez **également** écouter le synthé en monitoring direct sur votre interface audio, lorsqu'elle dispose de cette fonction (souvent appelée « Direct Monitoring »). Le son arrive alors à latence nulle, sans passer par le Matrix-Control. Dans ce cas, laissez AUDIO FROM sur NO INPUT, sinon vous entendrez le même signal deux fois --- une fois en direct sans latence, une fois via le logiciel avec une latence non nulle.

- **Version plugin :** l'assistant s'arrête après l'étape Clavier maître ; il n'y a pas d'étape AUDIO. Le DAW gère l'audio de la session : écoutez le synthé sur une piste audio séparée --- exemples à la [section 5](#jouer-et-éditer-le-synthé-depuis-un-daw)

## Terminer / relancer l'assistant

CONFIGURE LATER ferme l'assistant : vous terminez la configuration dans SETTINGS... (ports MIDI, apparence, écoute audio en application autonome --- [section 20](#_029ad9c7fd7b624a0887be6ee71c7a21fc56349)). Le Matrix-Control peut rappeler l'assistant **une fois** au prochain lancement ; ensuite il ne s'ouvre plus automatiquement.

Pour le relancer, ou pour empêcher qu'il s'ouvre tout seul au démarrage, ouvrez SETTINGS..., allez dans l'onglet GETTING STARTED, puis utilisez la ligne SETUP WIZARD (SHOW WHEN INCOMPLETE, NEVER SHOW AT LAUNCH, ou RUN SETUP AGAIN). Les réglages d'apparence se retrouvent également dans le menu du logo MATRIX-CONTROL ([section 19](#_fbb5b1c14560d52821d6e0a93deb69184d02f7a)) ; le détail des onglets SETTINGS... est à la [section 20](#_029ad9c7fd7b624a0887be6ee71c7a21fc56349).

Quand la configuration est en place, prenez un instant pour [vous repérer dans la fenêtre principale](#_dd61af5661646471a7cd42545a951287255cdfd).

[]{#_27799d539a9608a2ec745cbef2ad8ce29c96ee3 .anchor}

# 7. Fenêtre principale du Matrix-Control

## Vue d'ensemble

La fenêtre principale du logiciel s'articule en trois panneaux horizontaux. En haut se trouve le HEADER, au centre, le panneau principal BODY (structuré en trois grandes colonnes d'édition) et en bas, le FOOTER (messages / aide et badge DEVICE). Le schéma simplifié ci-dessous en donne une vue d'ensemble.

Dans ce manuel, **Section** désigne un grand bloc (PATCH EDIT, MATRIX MODULATION...), **Module** un bloc fonctionnel (DCO 1, BANK UTILITY...), et **Afficheur** une zone graphique (enveloppes, Track Generator, PATCH NAME). Le reste du vocabulaire est dans le [lexique](#section-15).

     +--------------------------------------------------------------------------------+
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
     +--------------------------------------------------------------------------------+

## Panneau HEADER

- Logo MATRIX-CONTROL (clic → menu : UI SCALE, SKIN, SETTINGS..., ABOUT...)

- Groupe EDIT avec boutons UNDO / REDO --- détail à la [section 17](#_fc3f54403ac152656219e38f30fa952438fe0f9)

- Groupe MIDI avec LEDs FROM SYNTH / TO SYNTH / FROM KEYBOARD et bouton PANIC --- détail à la [section 18](#_2426ba7e3785b181710afe3561e7bc977efc709)

- En application autonome seulement : groupe AUDIO avec réglage INPUT GAIN et indicateur de niveau crête pour le monitoring audio du synthé (l'interface d'écoute se règle dans SETTINGS... → AUDIO)

## Panneau BODY

Le panneau est structuré en trois grandes colonnes d'édition :

+-----------------------+--------------------------------------------------------------------------------------------------------------------------------+
| Colonne               | Contenu                                                                                                                        |
+:======================+:===============================================================================================================================+
| **Gauche :**          | Modules de synthèse (DCO, VCF, ENV...) et afficheurs interactifs (enveloppes, Track Generator, PATCH NAME)                     |
|                       |                                                                                                                                |
| **PATCH EDIT**        |                                                                                                                                |
+-----------------------+--------------------------------------------------------------------------------------------------------------------------------+
| **Centre :**          | MATRIX MODULATION (dix bus de modulation) puis PATCH MANAGER (INTERNAL PATCHES, COMPUTER PATCHES, BANK UTILITY, PATCH MUTATOR) |
|                       |                                                                                                                                |
| **MATRIX MODULATION** |                                                                                                                                |
|                       |                                                                                                                                |
| **PATCH MANAGER**     |                                                                                                                                |
+-----------------------+--------------------------------------------------------------------------------------------------------------------------------+
| **Droite :**          | Réglages globaux « Master » du Matrix-1000 (colonne grisée sur Matrix-6/6R)                                                    |
|                       |                                                                                                                                |
| **MASTER EDIT**       |                                                                                                                                |
+-----------------------+--------------------------------------------------------------------------------------------------------------------------------+

## Panneau FOOTER

- **À gauche :** messages utilisateur et une aide contextuelle (cette dernière apparaît au survol d'un élément de l'interface)

- **À droite :** badge DEVICE --- en cas de succès, le **modèle** du synthé (par ex. « Matrix-1000 ») et, quand le logiciel l'obtient, une indication sur la version de l'**EPROM** ; sur Matrix-6 et Matrix-6R, le badge affiche Matrix-6/6R sans numéro de version ([section 1](#principe-de-base-du-matrix-control)) ; sinon un état de connexion (NOT CONNECTED, parfois UNKNOWN)

Si une machine de la famille Oberheim « Matrix » est bien branchée mais **n'est pas un modèle pris en charge**, l'édition reste verrouillée et un message en bas de fenêtre l'explique. Changez alors les ports dans SETTINGS... → MIDI & DEVICE, ou branchez un Matrix-1000 / Matrix-6 / Matrix-6R.

[]{#_aef09976e579b0da6bdbce90cbd94ab0575ce65 .anchor}

# 8. Autoriser l'écriture dans le synthé

## Patches et Master : ce qui est concerné

Avant de parcourir les banques, d'enregistrer un patch (STORE) ou de charger un Master, un point important : **écrire dans la machine** n'est possible que si la mémoire du synthé l'autorise. Sinon, l'enregistrement peut sembler « cassé » alors que tout le reste de l'édition fonctionne.

Sont notamment concernés :

- l'enregistrement d'un patch (STORE) et le collage / l'import vers la mémoire

- certaines actions du PATCH MUTATOR qui envoient une variation au synthé

- le chargement d'un fichier Master vers la machine (Matrix-1000 uniquement)

## Matrix-1000

### Autoriser dans le Matrix-Control

Dans MASTER EDIT → MISC :

  -------------------------------------------------------------------------------------------------------------------------
  Réglage           Effet
  ----------------- -------------------------------------------------------------------------------------------------------
  MEMORY PROTECT    Empêche d'écrire des patches. Si STORE ne produit aucun enregistrement apparent, vérifiez ici d'abord

  BANK LOCK         Verrouille le changement de banque côté Matrix-1000
  -------------------------------------------------------------------------------------------------------------------------

Pour enregistrer, travaillez de préférence sur une banque Utilisateur 0 ou 1. Le détail des autres réglages Master figure à la [section 16](#_a88ab1968d4f8834394e8bac5e4dfb4edd9dea3).

### Autoriser en façade du synthé

Vous pouvez également gérer la protection mémoire **sur la façade** du Matrix-1000 : **Select** → **Ext Funct** → bouton **6**, puis Pon (Memory Protect ON) ou Pof (Memory Protect OFF). Le détail de cette procédure figure dans le manuel Oberheim du Matrix-1000.

### Banques d'usine 2--9

Les banques **2--9** (patches d'usine) sont en lecture seule : INIT, PASTE et STORE y restent grisés dans l'éditeur. Vous pouvez les consulter et les copier, mais pas les écraser depuis le Matrix-Control.

## Matrix-6 / Matrix-6R

Mettez l'interrupteur **Memory Protect** à l'arrière de la machine sur **Off** pour pouvoir écrire les patches en mémoire avec STORE. La colonne MASTER EDIT est grisée sur ces modèles : ce réglage se fait uniquement sur la machine.

# 

# 9. Gérer les banques, transférer des patches

Le module BANK UTILITY regroupe deux familles de gestes : **changer de banque** (Matrix-1000) et **transférer des patches en lot** --- copie / collage d'une banque, ou import / export vers un dossier de patches sur l'ordinateur.

Sur **Matrix-6/6R**, il n'y a pas de banques. Les boutons 0--9, ainsi que COPY et PASTE, sont donc grisés --- vous pouvez passer directement aux sous-sections **Exporter** et **Importer**. IMPORT et EXPORT restent utiles : ils permettent d'échanger les 100 patches de la machine avec un dossier sur l'ordinateur (dossier PATCHES).

**Avant d'écrire** dans la machine avec PASTE ou IMPORT, sauvegardez d'abord ce que vous voulez garder car ces opérations peuvent écraser la mémoire du synthé. Utilisez SAVE AS dans COMPUTER PATCHES ([section 11](#_b663761ce7f701972c4c19224afd518375ce258)), ou un EXPORT de banque pour sauvegarder vos patches internes.

Pendant une session, changez de banque **depuis le Matrix-Control**, pas depuis la façade du synthé. Un changement de banque ou de BANK LOCK fait à la main sur la machine peut laisser l'écran de l'éditeur en décalage avec ce qui est réellement sélectionné. BANK LOCK se trouve dans MASTER EDIT → MISC, pas dans BANK UTILITY --- voir [section 8](#_2e30258ed3b9eadb13906f2bd97f9e28bbf8377).

## Sélectionner une banque

Sur Matrix-1000, les boutons 0--9 sélectionnent la banque active. Le Matrix-Control bascule alors sur cette banque, puis **relit** le patch courant --- avec la confirmation Unsaved patch ([section 12](#patch-non-enregistré)) si des modifications n'étaient pas encore enregistrées.

Les banques **0** et **1** acceptent l'écriture. Les banques **2**--**9** sont en lecture seule pour le collage et l'import (et pour INIT / PASTE / STORE dans INTERNAL PATCHES). Vous pouvez quand même les sélectionner, les copier ou les exporter, mais pas les écraser depuis l'éditeur.

## Copier / coller une banque

Sur Matrix-1000, COPY lit la banque sélectionnée depuis le synthé et la place en mémoire temporaire. PASTE l'écrit ensuite dans une autre banque **réinscriptible** (0 ou 1).

PASTE reste grisé s'il n'y a rien de copié, si la destination est une banque ROM, ou si la destination est la même que la source. Avant d'écrire, une confirmation Paste bank? s'affiche ; une barre de progression accompagne ensuite le transfert.

## Exporter une banque

EXPORT enregistre les 100 patches d'une banque Matrix-1000 (ou de la machine entière sur Matrix-6/6R) sur le disque. Vous choisissez d'abord un **dossier parent** ; le Matrix-Control y crée un sous-dossier BANK N (ou PATCHES sur Matrix-6/6R). Si ce sous-dossier existe déjà, la boîte Replace export folder? propose CONTINUE ou CANCEL. Les fichiers créés portent des noms du type P00. NomDuPatch.syx ... P99.....

Une barre de progression accompagne l'export. Si vous annulez en cours de route, les fichiers de ce passage ne sont pas conservés.

## Importer une banque

Sur Matrix-1000, IMPORT remplit la banque RAM sélectionnée (0 ou 1). Sur Matrix-6/6R, il écrit les **100 emplacements** de la machine. Choisissez le dossier **qui contient** les fichiers patch (par exemple BANK 3 ou PATCHES), pas le dossier parent situé au-dessus.

Le dossier peut contenir jusqu'à **100** fichiers valides, pris dans l'ordre alphabétique. S'il y en a moins de 100, seuls ces emplacements sont réécrits ; s'il y en a plus, le surplus est ignoré. Pour charger **un seul** fichier dans l'éditeur (sans remplir toute une banque), utilisez OPEN dans COMPUTER PATCHES.

Avant l'écriture, une confirmation Import bank? s'affiche, puis une barre de progression suit le transfert. Sur les banques ROM 2--9, IMPORT est grisé.

# 

# 10. Gérer les patches dans le synthé

Le module INTERNAL PATCHES porte sur la **mémoire interne** du synthé. Pour les fichiers de patches stockés sur l'ordinateur, voir [section 11](#_b663761ce7f701972c4c19224afd518375ce258). Pour basculer la navigation entre ces deux sources de patches, voir [section 12](#_5b8501acb45274cc3c420eab27585206a006d51).

## Naviguer dans les patches

Quand le focus de navigation est sur INTERNAL PATCHES, les boutons \< et \> font défiler les patches dans la mémoire du synthé. Vous pouvez également double-cliquer le numéro de **patch** (0--99) pour en saisir un directement.

Sur Matrix-1000, le numéro de **banque** est affiché ici pour information. Pour changer de banque, utilisez les boutons 0--9 de BANK UTILITY ([section 9](#_51e5cd71bfadea37482083bc02e111457106bde)). Sur Matrix-6/6R, il n'y a pas de banques.

## Initialiser le patch courant

INIT réinitialise le patch à ses valeurs par défaut (ou au modèle INIT que vous avez enregistré dans SETTINGS... --- [section 20](#_patch)).

Après un INIT, l'afficheur PATCH NAME montre le libellé provisoire \* INIT \*. Remplacez-le par un vrai nom (double-clic dans PATCH NAME) avant d'enregistrer : ni STORE ni SAVE / SAVE AS n'acceptent de se lancer tant que ce libellé est encore affiché --- SAVE AS ne suffit pas à lui seul pour renommer. Le détail est à la [section Nom des patches](#nom-des-patches).

## Copier / coller un patch

COPY copie le patch courant vers le presse-papiers. PASTE colle le patch présent dans le presse-papiers vers le patch courant (édition à l'écran) --- il faut ensuite utiliser STORE pour figer le résultat dans la mémoire du synthé, si vous le souhaitez.

## Enregistrer un patch en mémoire

STORE enregistre le patch dans l'emplacement courant **du synthé**.

## Si l'enregistrement échoue

Si vous cliquez STORE et que rien ne semble s'enregistrer : sur Matrix-1000, vérifiez d'abord MEMORY PROTECT et BANK LOCK dans MASTER EDIT → MISC --- voir [section 8](#_2e30258ed3b9eadb13906f2bd97f9e28bbf8377). Sur Matrix-6/6R, mettez l'interrupteur **Memory Protect** à l'arrière de la machine sur Off.

## Cas des banques 2 à 9 (Matrix-1000)

Sur les banques **2--9** (mémoire d'usine en lecture seule), les boutons INIT, PASTE et STORE sont grisés : vous pouvez consulter et copier ces patches, mais pas les écraser depuis l'éditeur.

# 

# 11. Gérer les patches dans l'ordinateur

Le module COMPUTER PATCHES gère les patches **en tant que fichiers au format .syx** sur le disque --- un patch par fichier. La mémoire du synthé reste du côté INTERNAL PATCHES ([section 10](#_10147e7db09797fb7c3b301075fd021e0aed3bf)). STORE écrit dans la machine ; ici, SAVE et SAVE AS écrivent sur le disque de stockage.

**Conseil.** Avant de manipuler les fonctions qui écrivent dans la machine --- STORE, le PATCH MUTATOR, ou un PASTE / IMPORT de banque --- sauvegardez d'abord sur l'ordinateur les patches que vous souhaitez conserver, avec SAVE AS.

Pour donner le focus à ce module (titre en rouge, boutons \< / \> sur les fichiers du dossier ouvert), cliquez le **titre** COMPUTER PATCHES --- voir [section 12](#_5b8501acb45274cc3c420eab27585206a006d51).

## Naviguer dans un dossier de patches

OPEN choisit le dossier de patches (fichiers .syx et .m1kp). Quand le focus de navigation est sur COMPUTER PATCHES, les boutons \< et \> parcourent les fichiers de patches contenus dans ce dossier.

Pour une **banque entière**, utilisez BANK UTILITY ([section 9](#_51e5cd71bfadea37482083bc02e111457106bde)).

## Sauvegarder un patch dans un fichier .syx

  --------------------------------------------------------------------------------------------
  Bouton      Rôle
  ----------- --------------------------------------------------------------------------------
  SAVE AS     Enregistrer sous un nouveau nom .syx

  SAVE        Enregistrer en .syx (fichier déjà associé, ou même nom de base après un .m1kp)
  --------------------------------------------------------------------------------------------

SAVE / SAVE AS écrivent **toujours** un fichier .syx --- y compris si vous aviez ouvert un .m1kp : dans ce cas, SAVE crée ou met à jour un .syx portant le même nom de base (avec confirmation s'il existe déjà), sans réécrire le .m1kp d'origine. Pour un .m1kp, le nom montré dans PATCH NAME est celui du fichier --- voir [formats de fichiers](#formats-de-fichiers-pris-en-charge).

Si vous renvoyez plus tard un .syx sauvé par le Matrix-Control avec un autre outil SysEx, le son arrive dans le **buffer d'édition** du synthé : pratique pour réécouter sans écraser tout de suite un emplacement mémoire. À l'ouverture, le Matrix-Control lit uniquement les patches .syx et les anciens .m1kp (rétrocompatibilité avec le *Matrix-1000 Editor*) --- y compris les patches d'usine ou déjà partagés sous l'un de ces deux formats.

## Glisser-déposer un fichier de patch

Vous pouvez **glisser-déposer** un .syx ou un .m1kp sur la fenêtre principale pour charger un patch dans l'éditeur. Pendant le survol, l'afficheur PATCH NAME indique immédiatement si le dépôt sera accepté : le titre du module devient LOAD PATCH, la première ligne montre un aperçu du nom du patch, et DROP TO LOAD clignote en dessous. Pour plusieurs fichiers ou un dossier, l'afficheur montre PATCHES\... avec le même DROP TO LOAD.

Pour un fichier invalide (mauvaise extension, contenu illisible ou non reconnu comme patch compatible), l'afficheur montre \*\*\*\*\*\*\*\* avec BAD FILE --- ou BAD FILES lorsque plusieurs éléments sont invalides. Le dépôt est alors refusé, et un message en bas de fenêtre l'explique. OPEN / SAVE portent sur un patch à la fois ; pour une banque entière, restez sur BANK UTILITY.

## Nom de fichier et nom interne différents

Parfois le nom du patch stocké **dans** les données du fichier .syx et le **nom du fichier** sur le disque ne coïncident pas. Au chargement, la boîte Patch name mismatch demande alors lequel utiliser : INTERNAL garde le nom contenu dans le fichier, FILENAME prend le nom du fichier, et CANCEL annule le chargement. Cela ne s'applique pas aux .m1kp. Le choix par défaut se règle dans SETTINGS... --- voir [section 20](#onglet-patch).

# 

# 12. Basculer entre patches internes et fichiers .syx

Dans la section PATCH MANAGER, le Matrix-Control propose **deux sources** pour charger et parcourir des patches :

- **INTERNAL PATCHES** --- la mémoire interne du synthé ([section 10](#_10147e7db09797fb7c3b301075fd021e0aed3bf))

- **COMPUTER PATCHES** --- les fichiers .syx sur l'ordinateur ([section 11](#_b663761ce7f701972c4c19224afd518375ce258))

## Donner le focus de navigation

Une seule source est active à la fois : INTERNAL PATCHES ou COMPUTER PATCHES. Les boutons \< / \> présents dans les deux modules ne pilotent jamais les deux sources en parallèle : une seule a le **focus de navigation**.

Cliquez sur le **titre** INTERNAL PATCHES ou COMPUTER PATCHES selon la source à parcourir. Le titre passe en **rouge** : ce module a le focus. Le Matrix-Control **recharge aussitôt** le patch courant de cette source --- l'emplacement mémoire affiché côté synthé, ou le fichier sélectionné côté ordinateur.

Au survol, le titre change également de couleur pour montrer qu'il est cliquable. Cliquez l'autre titre pour basculer : même logique, avec rechargement du patch courant de la nouvelle source. Si des modifications n'étaient pas encore enregistrées, la boîte Unsaved patch peut apparaître avant ce rechargement --- détail ci-dessous.

## Naviguer dans la source active

Les boutons \< / \> parcourent uniquement la source qui a le focus (titre en rouge).

## Patch non enregistré

Quand vous changez de patch, de banque, de fichier, ou de source (INTERNAL PATCHES / COMPUTER PATCHES) alors que des modifications ne sont pas encore enregistrées, le Matrix-Control peut d'abord afficher la boîte Unsaved patch :

- CANCEL --- vous laisse où vous êtes

- DISCARD --- abandonne les changements

- STORE, SAVE ou SAVE AS --- enregistrent selon le contexte (mémoire du synthé ou fichier sur l'ordinateur)

Ce comportement se règle dans SETTINGS... (UNSAVED STATE --- [section 20](#_patch)). Ensuite seulement, l'éditeur bascule sur le nouvel emplacement et charge le patch correspondant --- il ne l'écrit pas automatiquement juste après cette lecture.

# 

# 13. Éditer un patch

PATCH EDIT est le cœur de la programmation sonore : oscillateurs, filtre, amplificateurs, enveloppes, LFO, etc. Chaque mouvement de bouton, de curseur ou de menu est transmis au synthé via des messages MIDI SysEx. Vous entendez le résultat immédiatement sur le synthé (et via l'écoute audio en application autonome).

Dès que le synthé est détecté, le patch courant de la machine apparaît ici. Pour en charger un autre depuis la mémoire du synthé ou depuis un fichier, utilisez INTERNAL PATCHES et COMPUTER PATCHES --- voir les [sections 10](#_10147e7db09797fb7c3b301075fd021e0aed3bf), [11](#_b663761ce7f701972c4c19224afd518375ce258) et [12](#_5b8501acb45274cc3c420eab27585206a006d51).

## Modules de synthèse

PATCH EDIT regroupe les briques classiques de la synthèse Oberheim. Les libellés à l'écran sont en anglais ; le [lexique](#section-15) précise les sigles.

Les modules **DCO 1** et **DCO 2** sont les oscillateurs : ils produisent les formes d'onde de base du patch. SYNC n'existe que sur DCO 1 ; DETUNE et NOISE sont propres à DCO 2.

**VCF/VCA** réunit le filtre (qui sculpte le timbre) et les amplificateurs (qui gèrent le volume). Le curseur DCO 2 \| DCO 1 MIX dose le mélange entre les deux oscillateurs.

**FM/TRACK** combine la modulation de fréquence du filtre et le Track Generator --- une courbe à cinq points qui remodelle une source de modulation (voir *Track Generator* dans le [lexique](#section-15)). L'afficheur du Track Generator peut se dessiner à la souris.

**RAMP/PORTAMENTO** regroupe les rampes, le glissando de hauteur entre les notes, et le mode de clavier.

Les enveloppes **ENV 1**, **ENV 2** et **ENV 3** sont de type DADSR (Delay, Attack, Decay, Sustain, Release) et façonnent l'évolution du son dans le temps. Leurs courbes multi-segments peuvent également se dessiner à la souris dans les afficheurs.

Enfin, **LFO 1** et **LFO 2** sont des oscillateurs basse fréquence ou « modulateurs cycliques » : ils animent automatiquement la hauteur, le filtre, l'amplitude, et d'autres destinations selon ce que vous branchez.

## Ajuster un curseur

Les curseurs --- dans PATCH EDIT (DCO, filtre, enveloppes numériques, LFO, etc.), ainsi que dans MATRIX MODULATION et MASTER EDIT --- se règlent à la souris ou au clavier informatique. Cliquez d'abord sur un curseur pour lui donner le focus ; les touches fléchées du clavier modifient uniquement le curseur actif.

+-------------------------------+----------------------------------------------------------------------------+
| Geste                         | Effet                                                                      |
+:==============================+:===========================================================================+
| Clic + glisser (vertical)     | Ajuste la valeur en continu                                                |
+-------------------------------+----------------------------------------------------------------------------+
| Flèches ↑ / → ou ↓ / ←        | Incrémente ou décrémente d'**un pas**                                      |
+-------------------------------+----------------------------------------------------------------------------+
| Shift + flèches               | Incrémente ou décrémente de **dix pas**                                    |
+-------------------------------+----------------------------------------------------------------------------+
| Double-clic                   | Ouvre la saisie directe de la valeur ; **Entrée** valide, **Échap** annule |
+-------------------------------+----------------------------------------------------------------------------+
| ⌘ + clic (macOS)              | Rétablit la **valeur par défaut** du paramètre                             |
|                               |                                                                            |
| Ctrl + clic (Windows / Linux) |                                                                            |
+-------------------------------+----------------------------------------------------------------------------+

Pour revenir en arrière après un réglage, utilisez UNDO / REDO ([section 17](#_fc3f54403ac152656219e38f30fa952438fe0f9)).

## Ajuster un menu déroulant

Les menus déroulants (formes d'onde, modes, destinations, etc.) s'ouvrent d'un clic : choisissez l'entrée dans la liste. Vous pouvez également naviguer dans la liste avec les touches fléchées du clavier, y compris lorsque le menu déroulant est refermé.

Pour revenir en arrière après un réglage, utilisez UNDO / REDO ([section 17](#_fc3f54403ac152656219e38f30fa952438fe0f9)).

## Initialiser, copier, coller un module

Dans plusieurs modules, l'en-tête propose les boutons I / C / P :

  -------------------------------------------------------------------------------------
  Bouton    Action
  --------- ---------------------------------------------------------------------------
  I         INIT : Réinitialise le module à ses valeurs par défaut

  C         COPY : Copie les réglages du module vers le presse-papiers

  P         PASTE : Colle les réglages présents dans le presse-papiers vers le module
  -------------------------------------------------------------------------------------

P n'est actif que si le presse-papiers contient des réglages compatibles avec le module sur lequel vous voulez coller (par exemple, un LFO vers un LFO), sinon le bouton reste grisé ; un clic affiche alors un message en bas de fenêtre.

Entre deux modules du même type (DCO 1 ⬄ DCO 2, ENV 1 ⬄ ENV 2 ⬄ ENV 3, LFO 1 ⬄ LFO 2), le collage tient uniquement compte des réglages partagés. Les paramètres qui n'existent que sur l'un des deux modules (par ex. SYNC sur DCO 1, DETUNE / NOISE sur DCO 2, ou certaines modulations locales des LFO) restent inchangés sur la cible --- sans message particulier. Un collage **dans le même module** reprend tous ses paramètres.

Sur les enveloppes (ENV 1, ENV 2, ENV 3), maintenir **Alt** (Option sur macOS) en cliquant sur C copie uniquement les valeurs **DADSR** (Delay, Attack, Decay, Sustain, Release) --- c'est-à-dire la forme de l'enveloppe --- vers le presse-papiers. Un P ensuite colle alors seulement cette forme vers l'enveloppe de destination, sans les autres réglages du module.

## Nom des patches

L'afficheur PATCH NAME montre le nom du patch courant (8 caractères). Un **double-clic** permet de le renommer quand le contexte l'autorise --- par exemple un fichier COMPUTER PATCHES, ou un patch en mémoire réinscriptible. En mode Compare, sur une banque ROM 2--9, ou quand les noms matériels issus du Matrix-1000 sont affichés, le double-clic laisse le nom en lecture seule.

### Renommer le patch courant

Quand vous renommez un patch (double-clic dans PATCH NAME), le nouveau nom s'affiche tout de suite, mais il n'est enregistré durablement qu'avec STORE (dans la mémoire du synthé) ou SAVE / SAVE AS (dans un fichier sur l'ordinateur).

### Patches d'usine

Sur un Matrix-1000, les banques **2 à 9** (patches d'usine) affichent les noms Oberheim d'origine. La liste complète figure dans le document [Oberheim Matrix-1000 -- Factory Patch Names](Oberheim-Matrix-1000-Factory-Patch-Names.pdf), fourni avec ce manuel. Les banques **0** et **1** (utilisateur) n'ont pas de noms mémorisés dans la machine : l'éditeur peut afficher un libellé générique du type BNK0:77 selon le réglage d'affichage des noms.

### Patches .syx

Ce libellé de 8 caractères et le **nom du fichier de patch** .syx sur le disque sont deux choses différentes. Un double-clic dans PATCH NAME ne renomme pas le fichier ; inversement, changer seulement le nom du fichier dans le Finder ne met pas à jour l'afficheur. En revanche, quand vous utilisez SAVE AS, le Matrix-Control écrit dans le .syx un nom de patch calqué sur le nom de fichier choisi (dans la limite des 8 caractères autorisés) --- voir [section 11](#_b663761ce7f701972c4c19224afd518375ce258).

### Patch initialisé

Après un INIT, l'afficheur montre le libellé provisoire \* INIT \*. Ce n'est pas un vrai nom de patch : tant qu'il est affiché, STORE comme SAVE / SAVE AS vous demandent d'abord de le remplacer dans PATCH NAME (double-clic). SAVE AS ne permet pas de contourner cette étape en choisissant seulement un nom de fichier --- le message en bas de fenêtre le rappelle. Une fois un nom valide saisi, vous pouvez enregistrer dans le synthé ou sur le disque. Pour un fichier .m1kp, le nom affiché vient du nom de fichier --- voir [section 11](#_b663761ce7f701972c4c19224afd518375ce258) et [formats de fichiers](#formats-de-fichiers-pris-en-charge).

# 14. Éditer la matrice de modulation

La section MATRIX MODULATION est le **centre nerveux** du synthé : c'est ici que l'on donne vie aux patches en reliant des sources à des destinations --- d'où le nom « Matrix-XXX » de cette famille de synthés Oberheim.

## Bus de modulation

La section MATRIX MODULATION propose **dix bus** de modulation (0 à 9). Chaque bus comprend :

- SOURCE --- ce qui produit la modulation (enveloppe, LFO, clavier, vélocité, pression, etc. ou NONE)

- AMOUNT --- l'intensité de la modulation

- DESTINATION --- le paramètre modulé (hauteur, filtre, volume, etc. ou NONE)

## Initialiser / copier / coller

Vous pouvez :

- réinitialiser **un** bus avec son bouton I, ou **toute** la matrice avec le I de l'en-tête de section

- copier / coller **toute** la matrice (C / P dans l'en-tête de section) : C place les dix bus dans le presse-papiers ; P les applique au patch **courant**. Pour reprendre la matrice de modulation d'un autre patch, chargez d'abord ce patch, copiez sa matrice de modulation, chargez un nouveau patch, puis collez la matrice de modulation --- il n'y a pas de copier / coller bus par bus

## Réordonner les bus

Pour **réordonner** les bus, faites glisser verticalement le numéro \# : le bus de départ se colore en bleu, le bus d'arrivée en rouge. Les numéros 0--9 restent en place ; ce sont les contenus des bus qui s'échangent.

# 

# 15. Créer des variations de patch

Le PATCH MUTATOR crée des variations aléatoires contrôlées du patch courant --- utile pour explorer des timbres sans tout régler à la main. L'idée s'inspire du module **Mutator** du plugin Native Instruments Absynth : partir d'un son, le faire muter, réessayer, comparer, recommencer.

MUTATE envoie la variation au synthé. Dès le premier MUTATE, l'historique de session (menu déroulant HISTORY) conserve **d'abord** le patch de départ sous le libellé INITIAL : vous pouvez le rappeler à tout moment pendant la session, aux côtés des variations M00, M01, etc. et des réessais M00-R01, M00-R02, etc. présents également dans l'historique de session.

## Commutateurs de modules

Les commutateurs du PATCH MUTATOR choisissent **quels modules** entrent dans la mutation. Seuls les modules activés sont touchés ; les autres restent inchangés.

  -----------------------------------
  Commutateur   Module inclus
  ------------- ---------------------
  D1            DCO 1

  D2            DCO 2

  F/A           VCF/VCA

  F/T           FM/TRACK

  R/P           RAMP/PORTAMENTO

  E1            ENV 1

  E2            ENV 2

  E3            ENV 3

  L1            LFO 1

  L2            LFO 2

  MM            MATRIX MODULATION
  -----------------------------------

Au moins **un** commutateur doit être activé pour lancer une variation, sinon le bouton MUTATE est grisé.

## 

## Réglages du Patch Mutator

  --------------------------------------------------------------------------------------------------------------------------------------------------------
  Contrôle                 Rôle
  ------------------------ -------------------------------------------------------------------------------------------------------------------------------
  AMOUNT                   Intensité de la variation (1--100 %)

  RANDOM                   Degré d'aléatoire (1--100 %)

  MODE                     Style de mutation (KINDRED, DRIFT, WARP, WILD) --- du plus subtil au plus audacieux

  PITCH                    Traitement des hauteurs (KEEP, CONSONANT, DISSONANT, FREE) ; sous CONSONANT / DISSONANT, une fenêtre d'octaves peut s'ajouter

  Commutateurs D1 ... MM   Modules inclus dans la mutation --- voir [Commutateurs de modules](#commutateurs-de-modules)
  --------------------------------------------------------------------------------------------------------------------------------------------------------

Dans HISTORY, le patch de départ apparaît en INITIAL ; chaque variation porte ensuite un libellé du type M00 ou M00-R01 (M = MUTATE, R = RETRY).

## Actions du Patch Mutator

  -------------------------------------------------------------------------------------------------------------------
  Bouton              Rôle
  ------------------- -----------------------------------------------------------------------------------------------
  MUTATE              Nouvelle variation, envoyée au synthé

  RETRY               Autre tirage à partir de la même base

  HISTORY + \< / \>   Parcourt l'historique de la session

  C (Compare)         Alterne entre la variation et le patch de départ

  D                   Supprime l'entrée courante de l'historique

  F                   Vide l'historique affiché de la session (les variations et réessais disparaissent de HISTORY)

  E                   Exporte la session en fichiers .syx
  -------------------------------------------------------------------------------------------------------------------

## Mode Compare et verrouillage de l'édition

Tant que Compare est actif (C), le reste de l'édition est **verrouillé** : recliquez C pour reprendre.

## Exporter l'historique de mutations

Le bouton E enregistre **toute la session** du PATCH MUTATOR sur le disque : le patch de départ et chaque variation encore présente dans l'historique, chacun dans un fichier .syx séparé. C'est le moyen de garder ces essais après la fermeture de l'application --- l'historique en mémoire, lui, disparaît à la sortie.

Vous choisissez un **dossier parent**. Le Matrix-Control y crée un **sous-dossier de session**, dont le nom est figé dès le premier MUTATE : le nom du patch, puis @, puis l'origine (emplacement machine du type B0:P42, ou SyxFile si le point de départ était un fichier). Exemple : WARM PAD @ B0:P07.

Dans ce dossier, les fichiers reprennent les libellés de l'historique :

  -----------------------------------------------------------------------
  Fichier                 Contenu
  ----------------------- -----------------------------------------------
  INITIAL.syx             Patch de départ (avant les mutations)

  M00.syx, M01.syx, ...   Résultat d'un MUTATE

  M00-R01.syx, ...        Résultat d'un RETRY rattaché à ce MUTATE
  -----------------------------------------------------------------------

Vous les rouvrez ensuite un par un via COMPUTER PATCHES → OPEN (ou par glisser-déposer).

Si un dossier de session du même nom existe déjà, la boîte Export folder exists propose OVERWRITE (écraser), KEEP BOTH (créer un dossier voisin du type ...-2, ...-3, ...) ou CANCEL.

Une autre boîte peut également apparaître quand l'historique est plein, ou quand vous changez de patch sans avoir exporté.

# 

# 16. Gérer les paramètres Master du synthé

MASTER EDIT regroupe les **réglages globaux** du Matrix-1000 : ils concernent la machine entière et s'appliquent à **tous** les patches. La colonne n'est active que lorsqu'un Matrix-1000 est détecté ; sur Matrix-6/6R, elle est grisée.

## Modules MIDI, VIBRATO, MISC

La section est organisée en trois modules : MIDI, VIBRATO et MISC. Chacun dispose d'un bouton I pour le réinitialiser ; une confirmation RESET MASTER MODULE? précède l'opération. Vous y trouvez notamment le canal MIDI, le vibrato, l'accordage, la transposition, et la protection mémoire.

Curseurs et menus se manipulent comme dans PATCH EDIT --- flèches, Shift + flèches, double-clic, ⌘ / Ctrl + clic : voir [section 13](#ajuster-un-curseur).

L'édition du Master est toutefois un peu particulière : **chaque** modification de curseur ou de menu déroulant renvoie le **Master complet** au synthé, et non un seul paramètre. C'est une limitation imposée par le Matrix-1000.

## Rappel concernant la protection mémoire

Les interrupteurs MEMORY PROTECT et BANK LOCK se trouvent dans MISC. Leur effet sur STORE et le changement de banque --- y compris le cas Matrix-6/6R (interrupteur à l'arrière) et l'équivalent façade du Matrix-1000 --- est décrit en [section 8](#_2e30258ed3b9eadb13906f2bd97f9e28bbf8377).

## Charger un Master

Deux façons de **charger** un fichier Master (.syx ou .m1km) : depuis SETTINGS..., ou en le glissant sur la fenêtre. L'enregistrement sur le disque est un autre geste --- voir [Enregistrer ou réinitialiser un Master](#enregistrer-ou-réinitialiser-un-master).

### Via la fenêtre SETTINGS...

Dans l'onglet **MASTER** de SETTINGS..., la ligne **UTILITY** propose le bouton LOAD : il ouvre un fichier Master et l'applique à la machine. Le rappel des utilitaires figure à la [section 20](#_master).

### Par glisser-déposer

Vous pouvez également **glisser-déposer** un fichier Master (.syx ou .m1km) sur la fenêtre : le Matrix-Control le reconnaît comme Master et propose de le **charger** --- même résultat qu'avec LOAD, pas un enregistrement. Pendant le survol, l'afficheur PATCH NAME confirme le dépôt : le titre du module devient LOAD MASTER, la première ligne montre MASTER, et DROP TO LOAD clignote en dessous. Pour un fichier invalide, l'afficheur montre \*\*\*\*\*\*\*\* avec BAD FILE : le dépôt est refusé, et un message en bas de fenêtre l'explique. Pour un .m1km qui contient aussi des données Groupes / cascade, la même boîte de choix s'applique qu'avec LOAD (voir [Groupes](#groupes-matrix-1000)).

## Enregistrer ou réinitialiser un Master

Toujours dans SETTINGS... → onglet **MASTER** → ligne **UTILITY** :

  -------------------------------------------------------------------------------------------------------------------
  Bouton       Action
  ------------ ------------------------------------------------------------------------------------------------------
  SAVE AS      Enregistre le Master courant dans un fichier

  INIT         Réinitialise **tous** les modules Master à partir du modèle (confirmation RESET ALL MASTER MODULES?)
  -------------------------------------------------------------------------------------------------------------------

Il n'y a pas de glisser-déposer pour enregistrer : seul SAVE AS écrit un fichier Master sur le disque.

## Groupes (Matrix-1000)

Les **Groupes** sont une fonction propre au Matrix-1000 (plusieurs machines / unités liées). Le Matrix-Control **n'édite pas encore** ces matrices à l'écran : vous continuez de les gérer sur la machine, ou via un fichier Master .m1km qui les contient déjà --- voir [formats de fichiers](#formats-de-fichiers-pris-en-charge).

Lorsque vous chargez un .m1km (via SETTINGS... → LOAD, ou par glisser-déposer), une boîte peut proposer trois choix. **MASTER SETTINGS ONLY** recharge les réglages Master affichés ici et **réinitialise** les données Groupes / cascade côté fichier appliqué. **FULL MASTER** conserve également les données Groupes / cascade présentes dans le fichier. **CANCEL** laisse le Master courant inchangé.

## Si le synthé ne répond plus

Après certaines manipulations Master (Groupes ou autres), le Matrix-1000 peut sembler « figé » face à l'éditeur. Commencez par sauvegarder le Master si besoin (SAVE AS dans SETTINGS...), puis utilisez INIT Master --- depuis SETTINGS..., ou avec le bouton I sur les modules concernés. Attention : vous perdrez les réglages Master non sauvés. Si le contrôle ne revient pas, éteignez le synthé, maintenez **ENTER** enfoncé à la mise sous tension (procédure Oberheim ; quelques secondes), puis rouvrez les ports MIDI.

# 

# 17. Annuler / rétablir un réglage

Dans le HEADER, les boutons UNDO / REDO du groupe EDIT, et les raccourcis clavier associés, permettent de revenir sur un **réglage** --- dans PATCH EDIT, MATRIX MODULATION ou MASTER EDIT. Ce n'est pas un historique général de tout ce que fait le Matrix-Control : un chargement de patch, un STORE ou un import de banque ne s'annulent pas ainsi.

  --------------------------------------------------------------------------------
  Action                       Raccourci macOS         Raccourci Windows / Linux
  ---------------------------- ----------------------- ---------------------------
  Annuler le dernier réglage   ⌘Z                      Ctrl+Z

  Rétablir le réglage annulé   ⌘⇧Z                     Ctrl+Shift+Z
  --------------------------------------------------------------------------------

Ces raccourcis ne remplacent ni l'historique du PATCH MUTATOR, ni le bouton C (Compare) --- voir [section 15](#_a607a245403db6197eccd835b35effc21ba0cb5).

En pratique, une **étape** d'annulation correspond à **un geste d'édition**, pas à chaque valeur intermédiaire. Par exemple : faire glisser un curseur du début à la fin, dessiner un segment d'enveloppe ou du Track Generator, cliquer I / P sur un module, ou réordonner un bus de Matrix Modulation --- tout cela compte comme **une** seule étape. Un ⌘Z / Ctrl+Z ramène donc le réglage à l'état d'**avant** ce geste, et non à chaque cran du mouvement.

Ce choix est volontaire. Annuler chaque micro-changement enverrait au synthé une avalanche de messages SysEx : les Matrix supportent mal ce flot dense (latences, saccades, voire blocages). Regrouper par geste limite ce trafic et rend l'annulation plus naturelle --- revenir sur « le réglage que je viens de faire », plutôt que de défaire un curseur cran par cran.

En revanche, si vous chargez un autre patch, importez une banque, collez un patch complet, ou lancez MUTATE / RETRY, l'historique d'annulation repart à zéro : vous ne pourrez plus revenir aux réglages d'avant ce geste.

STORE, SAVE / SAVE AS, l'import / export de banque et le simple changement de patch avec \< / \> ne s'annulent pas non plus avec ⌘Z / Ctrl+Z. Pour conserver un travail important, enregistrez-le (STORE ou SAVE / SAVE AS), ou utilisez Compare dans le PATCH MUTATOR.

# 

# 18. Couper les notes MIDI coincées

Le bouton PANIC du groupe MIDI, dans le HEADER, coupe les notes qui restent parfois coincées sur les Matrix-1000/6/6R. Il ramène également les contrôleurs MIDI à un état neutre (Note Off des notes tenues, *All Notes Off*, *Reset Controllers*).

Utilisez-le si une note reste bloquée, ou si le bas de fenêtre signale une saturation MIDI et invite à cliquer PANIC --- le bouton peut alors passer en rouge pour attirer votre attention. Après un gros échange SysEx, si le synthé semble figé, PANIC peut également aider ; sinon éteignez puis rallumez la machine --- voir également le [guide de dépannage](#_2f59843c9fb529cc014ee72490e7b3b62998e69) et [Si le synthé ne répond plus](#si-le-synthé-ne-répond-plus).

Le bouton reste grisé tant qu'aucun port SYNTH TO n'est choisi : sans sortie MIDI vers le synthé, la commande n'aurait nulle part où partir.

# 19. Skin et taille de la fenêtre

## Menu du logo MATRIX-CONTROL

Un clic sur le logo MATRIX-CONTROL (en haut à gauche de la fenêtre principale) ouvre :

  ---------------------------------------------------------------------------------------------------
  Entrée        Contenu
  ------------- -------------------------------------------------------------------------------------
  UI SCALE      Taille de l'interface (50 %, 75 %, 100 %, 125 %, 150 %, 175 %, 200 %)

  SKIN          Familles BLACK (sombres), CREAM (clairs) et TONES (teintés)

  SETTINGS...   Préférences --- détail à la [section 20](#_029ad9c7fd7b624a0887be6ee71c7a21fc56349)

  ABOUT...      Version du logiciel, crédits, liens
  ---------------------------------------------------------------------------------------------------

Sur le logo, un double-clic ramène UI SCALE à 100 %. Un Shift + clic ouvre SETTINGS.... La touche **Échap** ferme SETTINGS..., ABOUT... et certains dialogues (dont GETTING STARTED).

## Raccourcis clavier

  ----------------------------------------------------------------------------
  Action                           macOS              Windows / Linux
  -------------------------------- ------------------ ------------------------
  Ouvrir / ramener SETTINGS        ⌘ ,                Ctrl+,

  UI SCALE plus grand              ⌘+                 Ctrl+Plus

  UI SCALE plus petit              ⌘-                 Ctrl+-

  UI SCALE 100 %                   ⌘0                 Ctrl+0

  Skins de base BLACK et CREAM     ⌘1 ... ⌘6          Ctrl+1 ... Ctrl+6

  Cycle dans la famille de skins   ⌘ + flèches        Ctrl+flèches

  Cycle dans toutes les skins      ⌘⇧ + flèches       Ctrl+Shift+flèches
  ----------------------------------------------------------------------------

Les raccourcis 1--6 suivent l'ordre de la liste SKIN (menu du logo et SETTINGS... → USER INTERFACE). La famille TONES (quinze variantes) se choisit dans le sous-menu, ou via les cycles de flèches.

![Fenêtre principale du Matrix-Control avec le Skin « CREAM/CHROMA ».](media/image7.png){width="6.3in" height="4.045833333333333in"}

![Fenêtre principale du Matrix-Control avec le Skin « KIGEE » (famille TONES).](media/image8.png){alt="Fenêtre principale du Matrix-Control avec le Skin Kigee (famille TONES)." width="6.291666666666667in" height="4.04051946631671in"}

#  20. Préférences du logiciel

Les préférences sont regroupées par onglets. Ouvrez SETTINGS... depuis le menu du logo MATRIX-CONTROL, par un Shift + clic sur le logo, ou avec le raccourci clavier ⌘, (macOS) / Ctrl+, (Windows / Linux) --- voir [section 19](#_fbb5b1c14560d52821d6e0a93deb69184d02f7a).

## Onglet GETTING STARTED

La ligne SETUP WIZARD contrôle l'assistant de premier lancement (SHOW WHEN INCOMPLETE, NEVER SHOW AT LAUNCH, ou RUN SETUP AGAIN) --- parcours détaillé à la [section 6](#_267e5587fcd80f458bcadb8a207edc78747cea3).

## Onglet USER INTERFACE

Cet onglet regroupe la taille de fenêtre (UI SCALE), l'apparence (SKIN), et deux options qui pilotent l'aide affichée en bas de fenêtre.

**INFO MESSAGE** concerne les messages d'information du FOOTER (par exemple une confirmation après un STORE ou un export). Avec KEEP, le dernier message reste affiché jusqu'à ce qu'un nouveau le remplace. Avec AUTO CLEAR, le message disparaît tout seul après un court délai.

**CONTEXTUAL HELP** concerne le texte d'aide qui apparaît au survol d'un élément de l'interface. SHOW active cette aide ; HIDE la masque si vous préférez un bas de fenêtre plus calme.

## Onglet MIDI & DEVICE

Choisissez ici les ports SYNTH FROM / SYNTH TO et, en application autonome, le clavier maître (KEYBOARD FROM). Leur mémorisation d'une session à l'autre est décrite à la [section 21](#_dcd88be505f5832bf954ad7ed52119333a39c4d).

Le badge **DEVICE** (également présent en bas à droite de la fenêtre principale) montre ce que le Matrix-Control a **détecté** après interrogation MIDI du synthé --- le modèle, et parfois un indice sur l'EPROM.

La liste **EPROM TYPE** indique au Matrix-Control quelle mémoire / firmware équipe votre synthé --- EPROM d'usine (FACTORY) ou alternative (GLIGLI, TAUNTEK, UNTERGEEK...). Dès que le synthé répond à l'interrogation MIDI, le logiciel essaie de **déduire** ce type d'EPROM à partir de la version firmware renvoyée, et préremplit la liste en conséquence. Si vous ouvrez la liste, une étoile \* marque cette suggestion. Quand la version n'est pas reconnue, ou absente (comme souvent sur Matrix-6/6R), la valeur peut rester UNKNOWN : précisez alors le type vous-même. Si vous avez choisi SPECIFY LATER dans une boîte DEVICE SETUP, ou si le type n'est pas encore tranché, revenez ici pour le fixer.

Ce réglage a deux effets concrets. D'une part, il adapte le rythme des échanges SysEx : avec une EPROM alternative, l'édition est plus fluide qu'avec une EPROM d'usine. D'autre part, il conditionne ce qui est disponible dans la fenêtre principale : le curseur **UNISON DETUNE** (MASTER EDIT → MISC) n'est actif que si vous avez choisi GLIGLI, TAUNTEK ou UNTERGEEK. Avec FACTORY ou UNKNOWN, ce contrôle reste grisé.

La liste **PRESENCE CHECK** règle la fréquence à laquelle le Matrix-Control revérifie que le synthé répond encore. ONCE ON CONNECT interroge la machine une fois à la connexion, puis s'arrête. Les autres options (EVERY 5 SECONDS, EVERY 15 SECONDS, EVERY 30 SECONDS) relancent cette vérification à intervalle régulier. Sur un **Matrix-6** ou **Matrix-6R**, chaque contrôle peut provoquer le renvoi d'un Master complet : si l'édition devient moins fluide, passez à ONCE ON CONNECT.

Le curseur **HARDWARE LATENCY** n'apparaît qu'en **version plugin**. Il ne change pas le son du synthé : il **indique au DAW** un délai en millisecondes (0 à 200 ms) pour compenser le trajet réel des échanges --- messages MIDI vers le synthé, puis audio du synthé qui revient dans le DAW via votre interface --- afin d'aligner cette piste audio avec le reste du projet. Ne réglez ce curseur que si vous entendez un décalage entre le MIDI et le retour audio. En pratique : une piste instrument porte le plugin Matrix-Control ; une piste audio reçoit la sortie du synthé ; avec la compensation de latence du DAW activée, jouez ou enregistrez une note nette, puis ajustez HARDWARE LATENCY jusqu'à ce que l'audio tombe sur la grille MIDI. En application autonome, ce curseur est masqué : c'est normal.

## Onglet AUDIO

Cet onglet n'apparaît qu'en **application autonome**. Il permet de choisir l'interface audio et le type de pilote (DRIVER TYPE), les entrées / sorties, les canaux d'écoute du retour audio (AUDIO FROM), la fréquence d'échantillonnage et la taille de la mémoire tampon. Selon votre machine, CoreAudio (macOS) ou JACK (Linux) peuvent apparaître dans la liste des pilotes. Sous Windows, l'application autonome utilise pour l'instant le pilote audio système (souvent appelé WASAPI) : le type ASIO, courant en MAO pour une latence plus faible, sera proposé dans une prochaine version, dès que le développeur aura reçu l'accord écrit de Steinberg pour la licence ASIO. En attendant, l'écoute du synthé fonctionne déjà via le pilote système. Pour être prévenu dès qu'une version avec ASIO est disponible, vous pouvez vous abonner aux publications du projet sur GitHub : [page Releases](https://github.com/tensquaresoftware/matrix-control/releases) (sur la page du dépôt : Watch → Custom → cocher Releases). Ces réglages sont mémorisés au prochain lancement --- voir [Dans l'application autonome](#dans-lapplication-autonome).

Le bouton **PLAY TEST TONE** envoie un court signal de test dans la sortie audio choisie. Utilisez-le pour vérifier que l'application autonome joue bien vers vos enceintes ou votre casque, avant de chercher un problème côté synthé ou câblage MIDI.

Pour AUDIO FROM, adaptez le choix mono / stéréo au synthé branché :

- **Matrix-1000** --- la machine n'a qu'une sortie audio. Choisissez une **entrée mono** : si vous sélectionnez une paire stéréo alors qu'un seul câble arrive sur l'interface, le son n'est plus centré dans les enceintes ou le casque (un côté reste vide).

- **Matrix-6 / Matrix-6R** --- la machine propose les sorties **LEFT / MONO** et **RIGHT**. Si les **deux** sont reliées à l'interface audio, une **entrée stéréo** est recommandée : en mode **SPLIT**, avec le paramètre Master STEREO activé, le patch inférieur sort à gauche et le patch supérieur à droite. Une écoute en **mono** (câble sur LEFT / MONO seulement, ou une seule entrée dans AUDIO FROM) reste possible selon votre usage.

## Onglet PATCH

La liste **MATRIX-1000 PATCHES** choisit comment afficher le nom d'un patch chargé depuis la mémoire du synthé. Elle concerne le **Matrix-1000** uniquement ; sur un Matrix-6/6R, ce réglage ne s'applique pas.

  ---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  Option                   Effet
  ------------------------ --------------------------------------------------------------------------------------------------------------------------------------------------------
  DISPLAY MUSICAL NAMES    (défaut) Privilégie un nom musical / d'usine quand il est disponible --- utile sur les banques ROM 2--9

  DISPLAY HARDWARE NAMES   Affiche dans PATCH NAME le nom renvoyé par le synthé --- souvent un libellé d'emplacement du type BNK0:05 quand la mémoire ne contient pas de vrai nom
  ---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

La liste **COMPUTER PATCHES** concerne les fichiers sur le disque, lorsque le nom stocké dans le fichier (8 premiers octets de données) et le nom du fichier .syx ne correspondent pas :

  ----------------------------------------------------------------------------------------------------
  Option                  Effet
  ----------------------- ----------------------------------------------------------------------------
  DISPLAY SYSEX NAMES     (défaut) Conserve le nom interne du patch (celui décodé depuis le fichier)

  DISPLAY FILE NAMES      Affiche un nom calqué sur le nom du fichier

  ASK ONCE PER LOAD       Demande à chaque chargement concerné lequel des deux noms utiliser
  ----------------------------------------------------------------------------------------------------

Le lien entre nom de patch et nom de fichier est détaillé à la [section Nom des patches](#nom-des-patches).

**UNSAVED STATE** contrôle la boîte de dialogue Unsaved patch qui peut apparaître quand vous quittez le patch en cours alors que des modifications ne sont pas encore enregistrées --- voir également [section 12](#patch-non-enregistré).

  -----------------------------------------------------------------------------------------
  Option          Effet
  --------------- -------------------------------------------------------------------------
  ALWAYS WARN     (défaut) Affiche la boîte de dialogue avant de basculer

  NEVER WARN      Bascule sans demander ; les modifications non enregistrées sont perdues
  -----------------------------------------------------------------------------------------

La ligne **INIT TEMPLATE** propose SAVE AS INIT et DELETE. SAVE AS INIT enregistre le patch courant comme modèle système : un INIT dans INTERNAL PATCHES repart alors de ce modèle plutôt que des valeurs d'usine. Après un INIT, l'afficheur montre le libellé provisoire \* INIT \* --- voir [Patch initialisé](#patch-initialisé). DELETE retire le modèle personnalisé (bouton actif seulement si un modèle existe). Ces fichiers vivent dans un dossier système géré par l'application : utilisez les boutons de SETTINGS... plutôt que d'éditer ces fichiers à la main.

## Onglet MASTER

La ligne **UTILITY** propose LOAD, SAVE AS et INIT --- chargement, glisser-déposer, enregistrement et Groupes sont décrits à la [section 16](#charger-un-master).

La ligne **INIT TEMPLATE** propose SAVE AS INIT et DELETE pour le Master, sur le même principe que dans l'onglet PATCH : le modèle sert ensuite à UTILITY → INIT.

## Onglet PATCH MUTATOR

**DELETE WARNING** contrôle l'avertissement avant de supprimer une entrée de l'historique de mutations avec le bouton D. ALWAYS WARN affiche la confirmation à chaque suppression ; NEVER WARN la désactive. Dans la boîte de confirmation elle-même, la case Don\'t ask again bascule également ce réglage vers NEVER WARN.

La ligne **MUTATION HISTORY** propose le bouton DEFRAG. Quand vous avez supprimé des variations, des « trous » restent dans la numérotation (M00, M02...), et l'historique peut se retrouver plein alors qu'il reste de la place utile. DEFRAG **compacte** la liste : les entrées encore présentes sont renumérotées à la suite, des emplacements se libèrent pour de nouveaux MUTATE / RETRY, et la sélection courante est conservée. Une confirmation Defrag mutation history? précède l'opération.

## Onglet SUPPORT

Donne accès aux journaux de diagnostic (DIAGNOSTIC LOGGING, OPEN LOG FOLDER).

# 

# 21. Application autonome vs Plugin

Le Matrix-Control s'utilise de deux façons : en **application autonome**, ou en **plugin** dans un DAW. L'édition du synthé reste la même ; ce qui change, c'est surtout d'où viennent les notes MIDI et CC, comment on écoute le retour audio du synthé, et quels réglages apparaissent à l'écran. Pour charger le plugin, jouer depuis le DAW et écouter le retour audio (exemple Ableton Live), voir [section 5](#daw-et-plugin).

## Différences à l'usage

  ----------------------------------------------------------------------------------------------------------------------------------------------
  Fonction                    Application autonome                          Version plugin dans le DAW
  --------------------------- --------------------------------------------- --------------------------------------------------------------------
  Assistant GETTING STARTED   Inclut l'étape Audio                          Pas d'étape Audio

  KEYBOARD FROM               Choix d'un port MIDI (ou SKIP)                Fixé à HOST ([exemples](#jouer-et-éditer-le-synthé-depuis-un-daw))

  Notes jouées                Port KEYBOARD FROM                            DAW / clavier vers la piste armée

  Édition MIDI ⬄ synthé       Toujours via SYNTH FROM / SYNTH TO            Idem mais indépendante de l'armement de la piste MIDI du DAW

  Écoute du synthé            SETTINGS... → AUDIO + monitoring dans l'app   Piste audio séparée (ex. Option Monitor : In sous Ableton Live)

  INPUT GAIN                  Visibles                                      Masqués

  HARDWARE LATENCY            Masqué                                        Visible (SETTINGS... → MIDI & DEVICE)
  ----------------------------------------------------------------------------------------------------------------------------------------------

Le Matrix-Control mémorise surtout **comment** vous travaillez --- ports MIDI, préférences, apparence --- et non le patch affiché à l'écran. En application autonome, ces réglages reviennent au prochain lancement ; en plugin, ils sont enregistrés **dans le projet du DAW**.

## Mémorisation des réglages

### Dans l'application autonome

Au prochain démarrage, le Matrix-Control retrouve les ports MIDI (même logique de réouverture et d'identification DEVICE), l'apparence et la taille de fenêtre, et les autres préférences de SETTINGS....

Il mémorise également les **réglages audio** : type de pilote, interface audio, canaux d'écoute (AUDIO FROM), fréquence d'échantillonnage, taille de mémoire tampon et INPUT GAIN. Si l'interface mémorisée est absente (éteinte ou débranchée), aucune entrée / sortie n'est ouverte à sa place ; dès que vous la resélectionnez dans SETTINGS... → AUDIO, les réglages associés sont rétablis.

### Dans le plugin

Quand vous enregistrez le projet de votre DAW (Ableton Live, Logic Pro, Bitwig Studio, Cubase, Reaper...), le Matrix-Control y joint ses réglages de session. À la réouverture de ce projet, vous retrouvez notamment :

- les ports SYNTH FROM / SYNTH TO --- le Matrix-Control tente de les rouvrir, puis demande au synthé de s'identifier (DEVICE en bas à droite)

- l'apparence (Skin, échelle d'interface) et la taille de fenêtre

- les préférences de SETTINGS... utiles en plugin --- dont HARDWARE LATENCY et la politique UNSAVED STATE

- la **recette** du PATCH MUTATOR (intensité, aléatoire, mode, pitch, modules cochés)

Chaque instance de plugin dans un projet a son propre état : deux pistes Matrix-Control peuvent donc garder des ports ou une recette Mutator différents.

L'audio de session, lui, reste du ressort du DAW : pas d'onglet AUDIO ni de mémorisation audio côté Matrix-Control.

## Ce qui n'est pas restauré

Ni le projet DAW ni le prochain lancement de l'application autonome ne restaurent le **patch tel que vous l'aviez sous les yeux**. Dès que les ports MIDI sont de nouveau ouverts, l'éditeur se **resynchronise avec le patch courant du synthé**. L'historique du PATCH MUTATOR et l'état Compare repartent également à zéro à la fermeture.

Ce choix est volontaire. Entre deux sessions, l'état de la machine peut avoir changé --- par exemple si vous avez joué ou édité le synthé sans le Matrix-Control, changé de patch en façade, ou simplement rallumé la machine sur un autre emplacement. Reprendre automatiquement l'ancien écran de l'éditeur risquerait d'afficher un patch qui n'est plus celui du synthé. La resynchronisation évite cet écart.

Pour conserver un travail de patch, utilisez STORE (mémoire du synthé) ou SAVE / SAVE AS (fichier sur l'ordinateur) --- voir les [sections 10](#_10147e7db09797fb7c3b301075fd021e0aed3bf) et [11](#_b663761ce7f701972c4c19224afd518375ce258).

# 

# 22. Guide de dépannage

  -------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  Symptôme                                                                          Que faire
  --------------------------------------------------------------------------------- ---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  NOT CONNECTED / éditeur verrouillé                                                Vérifiez le sens des câbles MIDI, les ports SYNTH FROM / SYNTH TO dans SETTINGS... → MIDI & DEVICE, et que le synthé soit allumé. Si rien ne change, éteignez-le puis rallumez-le. Sous Windows, assurez-vous qu'aucune autre application n'occupe les ports MIDI choisis.

  Badge DEVICE sur UNKNOWN, ou message « Matrix device is not supported »           Si le badge affiche UNKNOWN, la machine répond mal ou de façon incomplète : revérifiez les ports MIDI et rallumez le synthé. Si le message indique que le synthé n'est pas pris en charge, l'édition reste verrouillée --- branchez un Matrix-1000, Matrix-6 ou Matrix-6R, ou changez les ports MIDI.

  Note coincée / message invitant à cliquer PANIC (bouton éventuellement rouge)     Cliquez sur PANIC dans le groupe MIDI et vérifiez que le port SYNTH TO est correct. Si le synthé reste figé après un gros transfert SysEx, éteignez-le puis rallumez-le, puis recliquez sur PANIC si besoin. Voir [section 18](#_2426ba7e3785b181710afe3561e7bc977efc709).

  En application autonome : message sur SYNTH FROM et KEYBOARD FROM                 Choisissez **deux ports MIDI d'entrée distincts**. Le même périphérique ne peut pas servir à la fois pour le synthé et pour le clavier maître.

  Le synthé ne répond plus après un chargement Master ou un gros échange SysEx      Sauvegardez d'abord le Master si vous voulez le garder (SETTINGS...), puis lancez un INIT Master. Si le contrôle ne revient pas, utilisez la réinitialisation préconisée par Oberheim : maintenez **ENTER** à la mise sous tension --- détail dans [Si le synthé ne répond plus](#si-le-synthé-ne-répond-plus). PANIC peut également aider.

  Les contrôles bougent mais le patch ne change pas                                 Vérifiez le port SYNTH TO, le canal MIDI dans MASTER EDIT (Matrix-1000), ainsi que MEMORY PROTECT et BANK LOCK. Voir [section 8](#_2e30258ed3b9eadb13906f2bd97f9e28bbf8377).

  Changement de patch : l'écran ne se met pas à jour                                Vérifiez le port MIDI SYNTH FROM dans SETTINGS... → MIDI & DEVICE. Le synthé doit pouvoir répondre pour que l'éditeur se mette à jour.

  STORE ou PASTE grisés                                                             Sur un Matrix-1000, vous êtes probablement sur une banque 2--9 (mémoires d'usine en lecture seule). Passez en banque 0 ou 1 (mémoires réinscriptibles).

  MASTER EDIT grisé ; banques / COPY / PASTE de BANK UTILITY grisés                 Vous travaillez sur un Matrix-6/6R. Les boutons IMPORT et EXPORT restent utilisables tant qu'un synthé est détecté.

  Tout BANK UTILITY inutilisable, y compris IMPORT / EXPORT                         Aucun synthé n'est détecté, ou un transfert de banque est déjà en cours.

  Compare empêche toute édition                                                     Cliquez à nouveau sur C dans le PATCH MUTATOR pour quitter le mode Compare.

  Plugin invisible dans le DAW                                                      Rescannez les plugins, puis vérifiez le format (AU ou VST3) et le dossier de copie. Voir [section 3](#_773b2a6eff2dbdf0806942d7979246671f91b65) et [rescan](#rescanner-les-plugins-dans-le-daw).

  macOS : app ou plugin « endommagé » / développeur non identifié                   Levez d'abord la quarantaine avec xattr -cr. Sinon ouvrez **Réglages Système** → **Confidentialité et sécurité** et cliquez **Ouvrir quand même**. Voir [section 3](#installer-sous-macos).

  Windows : SmartScreen (« Windows a protégé votre PC »)                            Cliquez **Informations complémentaires**, puis **Exécuter quand même**. Voir [section 3](#installer-sous-windows).

  Pas de notes MIDI dans la version plugin                                          Armez la piste Matrix-Control et routez le clavier maître vers cette dernière ([exemples](#exemple-dans-ableton-live)). KEYBOARD FROM reste sur HOST.

  Assistant GETTING STARTED ne s'ouvre plus                                         Dans SETTINGS... → GETTING STARTED → SETUP WIZARD, choisissez SHOW WHEN INCOMPLETE ou cliquez RUN SETUP AGAIN.

  Pas de son en application autonome                                                Vérifiez SETTINGS... → AUDIO : type de pilote (DRIVER TYPE), interface, entrée, et canaux d'écoute AUDIO FROM. Utilisez PLAY TEST TONE pour tester la chaîne d'écoute de l'application. Contrôlez également le câblage vers l'interface audio.

  Interface VST3 floue dans Ableton Live (Windows)                                  Désactivez l'option **Auto-Scale Plugin Window** (clic droit sur la barre du device **en bas**, dans la vue Device), puis rechargez le device. Le réglage UI SCALE du Matrix-Control est indépendant de ce réglage Ableton Live. Sur la même machine, l'application autonome reste nette.

  Deux instances entrent en conflit (détection / édition instable ou incohérente)   Ne partagez pas les mêmes ports MIDI : attribuez une paire SYNTH FROM / SYNTH TO distincte à chaque instance (et à chaque machine si vous en avez plusieurs). Voir [section 4](#_f7c29952bc2d3b95da7ee070c10544a8670ec3f).

  Audio en retard dans le DAW                                                       En version plugin, ajustez HARDWARE LATENCY dans SETTINGS... → MIDI & DEVICE. Vérifiez également la taille de buffer du DAW et de l'interface audio.
  -------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

# 

# Lexique

  -------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  Terme                             Définition
  --------------------------------- ---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  **Afficheur**                     Région graphique ou panneau d'affichage : enveloppes multi-segments DADSR et Track Generator (courbes éditables à la souris) ; PATCH NAME (renommable par double-clic quand l'édition est autorisée --- voir [section 13](#nom-des-patches)).

  **Application autonome**          Logiciel Matrix-Control utilisé sans DAW (*Standalone*).

  **Standalone**                    Voir *Application autonome*.

  **ASIO**                          Sous Windows, type de pilote audio courant en MAO (basse latence). Pas encore proposé dans SETTINGS... → AUDIO → DRIVER TYPE de l'application autonome : il arrivera dans une prochaine version, après accord écrit de Steinberg pour la licence. En attendant, utilisez le pilote système (WASAPI). Pour être prévenu : [publications GitHub](https://github.com/tensquaresoftware/matrix-control/releases).

  **AU**                            Format de plugin sur macOS (*Audio Unit*).

  **CoreAudio**                     Sous macOS, type de pilote audio système. Peut apparaître dans SETTINGS... → AUDIO → DRIVER TYPE en application autonome.

  **AUDIO FROM**                    Canaux d'écoute du retour audio du synthé dans SETTINGS... → AUDIO (application autonome) et à l'étape Audio de l'assistant.

  **Banque (Bank)**                 Sur le Matrix-1000 : regroupement de 100 patches. Il y a 10 banques (0--9). Les Matrix-6 et Matrix-6R ne possèdent pas de banques.

  **BANK LOCK**                     Dans MASTER EDIT → MISC : verrouille le changement de banque côté Matrix-1000.

  **MEMORY PROTECT**                Dans MASTER EDIT → MISC (Matrix-1000) : empêche d'écrire des patches dans la mémoire du synthé. Sur un Matrix-6/6R, l'équivalent se règle à l'arrière de la machine. Sur un Matrix-1000, un équivalent façade existe également (*Ext Funct* / Pon--Pof). Voir [section 8](#_2e30258ed3b9eadb13906f2bd97f9e28bbf8377).

  **DRIVER TYPE**                   Dans SETTINGS... → AUDIO (application autonome) : liste du type de pilote / interface audio (CoreAudio sous macOS, pilote système / WASAPI sous Windows, JACK sous Linux...). ASIO sous Windows : voir l'entrée *ASIO* de ce lexique.

  **Bus de modulation**             Une des dix voies de la section MATRIX MODULATION (source, intensité, destination).

  **DAW**                           Digital Audio Workstation --- ou STAN en français, pour Station de Travail Audio Numérique : un séquenceur audio & MIDI / studio logiciel (Live, Logic, Reason, Reaper...). On dit *un* DAW.

  **DEVICE**                        Badge en bas à droite : modèle du synthé détecté et, si disponible, indice d'EPROM ; sur un Matrix-6 ou Matrix-6R : Matrix-6/6R sans numéro de version ([section 1](#principe-de-base-du-matrix-control)) ; sinon état de connexion (NOT CONNECTED, parfois UNKNOWN). Voir [section 7](#panneau-footer).

  **DCO**                           Oscillateur : source qui produit la forme d'onde de base du patch.

  **DCO 2 \\\| DCO 1 MIX**          Curseur du module VCF/VCA qui dose le mélange entre les deux oscillateurs (libellé à l'écran).

  **ENV**                           Envelope --- enveloppe DADSR Oberheim (Delay, Attack, Decay, Sustain, Release) qui façonne l'évolution du patch dans le temps.

  **Focus de navigation**           Dans PATCH MANAGER : laquelle des deux sources (INTERNAL PATCHES ou COMPUTER PATCHES) pilote les boutons \< / \> --- une seule à la fois ; titre du module en rouge. Voir [section 12](#_5b8501acb45274cc3c420eab27585206a006d51).

  **FM**                            Modulation de fréquence du filtre par l'oscillateur, pour des timbres plus riches ou métalliques.

  **GETTING STARTED**               Assistant de premier lancement : Skin et taille de fenêtre, ports MIDI vers / depuis le synthé, clavier maître éventuel, et écoute audio en application autonome. S'ouvre au premier lancement ; se relance depuis SETTINGS... → GETTING STARTED → SETUP WIZARD. Voir [section 6](#_267e5587fcd80f458bcadb8a207edc78747cea3).

  **Groupe** (UI)                   Sous-partie d'un module de l'interface (BROWSER, MEMORY, STORAGE, etc.).

  **Groupes** (Master)              Fonction du Matrix-1000 reliant plusieurs unités / patches. Pas encore éditables dans le Matrix-Control ; pris en charge à l'import d'un .m1km (MASTER SETTINGS ONLY / FULL MASTER) --- voir [section 16](#groupes-matrix-1000).

  **JACK**                          Sous Linux, serveur / pilote audio courant en MAO. Peut apparaître dans SETTINGS... → AUDIO → DRIVER TYPE en application autonome, selon votre installation.

  **LFO**                           Oscillateur basse fréquence : utilisé comme modulateur cyclique, il fait vibrer, trembler ou balayer un paramètre.

  **MASTER**                        Réglages globaux de la machine (canal MIDI, vibrato, accordage...), distincts d'un patch.

  **Matrice de modulation**         Centre nerveux du synthé : tableau de « câbles virtuels » reliant sources et destinations.

  **MIDI**                          Protocole qui permet aux instruments et à l'ordinateur de communiquer (notes, commandes, messages détaillés...).

  **Module**                        Bloc fonctionnel de l'interface (DCO 1, BANK UTILITY, PATCH MUTATOR, etc.).

  **Modulation**                    Faire évoluer automatiquement un paramètre (filtre, volume, hauteur...) à partir d'une source.

  **PATCH MUTATOR**                 Fonctionnalité du Matrix-Control permettant de créer des variations aléatoires contrôlées d'un patch.

  **Panneau**                       Grande région de la fenêtre principale : HEADER (bandeau du haut), BODY (trois colonnes du centre), FOOTER (bandeau du bas).

  **PANIC**                         Bouton du groupe MIDI : coupe les notes coincées et ramène les contrôleurs MIDI à un état neutre. Peut passer en rouge si le trafic MIDI vers le synthé sature. Voir [section 18](#_2426ba7e3785b181710afe3561e7bc977efc709).

  **Patch**                         Ensemble des réglages qui définissent un timbre mémorisé (vocabulaire Oberheim).

  **PATCH NAME**                    Afficheur du nom de patch (8 caractères). Renommable par double-clic lorsque le contexte l'autorise (voir [section 13](#nom-des-patches)).

  **Plugin** / **version plugin**   Le Matrix-Control ouvert *dans* un DAW (par opposition à l'application autonome).

  **PLAY TEST TONE**                Bouton de SETTINGS... → AUDIO (application autonome) : envoie un court signal de test pour vérifier la chaîne d'écoute. Voir [section 20](#onglet-audio).

  **Portamento**                    Glissando de hauteur entre deux notes.

  **PRESENCE CHECK**                Dans SETTINGS... → MIDI & DEVICE : fréquence de revérification de la présence du synthé. Sur Matrix-6/6R, ONCE ON CONNECT évite des échanges Master trop fréquents. Voir [section 20](#_77e9fc430751869b4f757e2ff3194eb35f58e71).

  **Presse-papiers**                Mémoire temporaire Copy / Paste *interne* au Matrix-Control (modules ou patches).

  **Ramp**                          Montée progressive utilisable comme source de modulation.

  **RAM**                           Mémoire en lecture/écriture (*Random Access Memory*) dans laquelle on peut stocker ses propres données puis les relire.

  **ROM**                           Mémoire en lecture seule (*Read-Only Memory*), dans laquelle on ne peut pas stocker ses propres données. Sur un Matrix-1000, banques 2--9 : pas de STORE / PASTE / INIT depuis l'éditeur.

  **Section**                       Grand ensemble de l'interface (PATCH EDIT, MATRIX MODULATION, PATCH MANAGER, MASTER EDIT).

  **SKIN**                          Apparence visuelle de l'interface du Matrix-Control (six variantes de base BLACK/... et CREAM/..., plus la famille TONES/... --- menu logo et SETTINGS... → USER INTERFACE).

  **STORE**                         Enregistrer le patch courant dans la mémoire du synthé.

  **SYNTH FROM / SYNTH TO**         Ports MIDI vers / depuis le synthé, dans SETTINGS... → MIDI & DEVICE. Dans le HEADER, FROM SYNTH / TO SYNTH désignent les **voyants** d'activité MIDI.

  **SysEx**                         Messages MIDI détaillés propres à une marque / un modèle (*System Exclusive*), utilisés pour éditer le synthé en profondeur.

  **.m1kp**                         Ancien fichier de patch hérité du *Matrix-1000 Editor*, pris en charge pour rétrocompatibilité. Chargement via COMPUTER PATCHES / glisser-déposer ; la sauvegarde produit un .syx --- voir [formats de fichiers](#formats-de-fichiers-pris-en-charge).

  **.m1km**                         Ancien fichier Master hérité du *Matrix-1000 Editor*, pris en charge pour rétrocompatibilité ; peut inclure des données Groupes / cascade. Chargement via SETTINGS... → utilitaires Master → LOAD, ou glisser-déposer --- voir [formats de fichiers](#formats-de-fichiers-pris-en-charge) et [section 16](#charger-un-master).

  **.syx**                          Format natif SysEx du Matrix-Control pour un Patch ou un Master --- voir [formats de fichiers](#formats-de-fichiers-pris-en-charge).

  **Track Generator**               Remodèle une source de modulation (INPUT) via une courbe de transfert à cinq points (POINT 1--5) pour produire une nouvelle valeur (OUTPUT). On assigne ensuite TRACK comme source dans MATRIX MODULATION, comme n'importe quelle autre source. Afficheur éditable à la souris.

  **VCA**                           Étage de volume du patch (amplificateur commandé).

  **VCF**                           Filtre permettant de sculpter le timbre dans le domaine fréquentiel (grave / aigu, résonance).

  **VST3**                          Format de plugin très répandu (Windows, macOS, Linux...).
  -------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

Vous avez repéré une incohérence entre ce que vous voyez à l'écran et ce manuel utilisateur ? Écrivez-moi à [tensquaresoftware@gmail.com](mailto:tensquaresoftware@gmail.com?subject=Matrix-Control%20%E2%80%94%20%C3%80%20propos%20du%20manuel%20utilisateur) --- vos remarques aident à corriger le document et, si besoin, le logiciel. Merci pour votre contribution ! 😊
