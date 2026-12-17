# Plan de mise en place du client Zappy

## 1. Objectif et périmètre

Ce document décrit la conception et les étapes de réalisation du client IA autonome demandé par le sujet `en.subject_zappy.pdf`.

Le client contrôle un joueur, se connecte au serveur Zappy, interprète ses réponses et choisit ses actions sans intervention de l’utilisateur après son lancement. Le périmètre comprend le client en ligne de commande, son protocole réseau, son modèle d’état et sa stratégie de jeu.

**Hors périmètre :** le client graphique (`gfx`), son protocole et ses fonctionnalités de visualisation. Les bonus, dont la gestion du son par le client IA, ne font pas partie du minimum à réaliser ; ils ne pourront être envisagés qu’après validation complète du obligatoire.

## 2. État de départ et conventions du dépôt

- `client/main.cpp` analyse les arguments, établit la connexion et termine le handshake. La boucle de décision et la stratégie du joueur sont isolées dans `client/IA/PlayerAI`; elles demandent l'inventaire, la vision, le nombre de connexions disponibles et les états de survie/équipe.
- `client/Protocol/` contient le transport TCP, le lecteur de lignes, le handshake, le suivi des commandes en attente et les parseurs de l’état initial du joueur.
- Le client est configuré en C++23 dans `client/CMakeLists.txt`. `make -C client` construit le binaire `client`, et le Makefile racine possède aussi une cible `client`.
- Les futurs fichiers doivent rester dans `client/`, à côté des fichiers qui leur correspondent. Ne pas introduire d’arborescence distincte `src/`/`include/`.
- Respecter les conventions de `CODE_STYLE.md` et l’organisation actuelle ; les responsabilités proposées ci-dessous ne préjugent pas de la création de classes ou fichiers superflus.
- Le protocole et les règles de jeu définis par le sujet sont la source de vérité. Les textes exacts de réponses seront également confrontés au serveur une fois son implémentation stabilisée.

## 3. Exigences obligatoires du sujet

### Lancement et autonomie

Usage attendu :

```text
./client -n <team> -p <port> [-h <hostname>]
```

- `-n` désigne l’équipe et `-p` le port du serveur ; `-h` désigne l’hôte et vaut `localhost` par défaut.
- Valider les options, valeurs manquantes et arguments incorrects ; afficher une erreur explicite plutôt que de continuer dans un état invalide.
- Une fois lancé, le client pilote son joueur automatiquement, sans commandes de l’utilisateur.
- Un client contrôle un joueur. Les joueurs d’une même équipe ne peuvent échanger des données que par les mécanismes du jeu, jamais par un canal externe.

### Connexion et limites réseau

- Utiliser TCP sur le port fourni.
- Respecter l’échange initial décrit dans le sujet :
  1. le serveur envoie `BIENVENUE\n` ;
  2. le client envoie `<team-name>\n` ;
  3. le serveur envoie le nombre de connexions encore possibles pour l’équipe ;
  4. le serveur envoie les dimensions sous la forme `<x> <y>\n`.
- Les commandes comme les réponses sont des lignes terminées par `\n`. TCP étant un flux, une lecture peut contenir une ligne partielle ou plusieurs lignes : conserver les octets incomplets et traiter chaque ligne complète une seule fois.
- Le client peut envoyer jusqu’à **10 requêtes sans réponse**. Il ne doit jamais dépasser cette limite. Le serveur exécute ses requêtes dans l’ordre reçu ; maintenir la correspondance entre commandes et réponses ordonnées, tout en traitant séparément les événements spontanés.
- Aucune attente active ou boucle de temporisation ne doit ralentir le jeu. Respecter les contraintes de sockets du sujet, notamment l’avertissement contre `fcntl(..., O_NONBLOCK)`. Ne pas remplacer une réponse serveur par une supposition locale de réussite.
- Traiter proprement les erreurs de résolution/connexion, fermeture distante, envoi/lecture interrompus et données de protocole invalides ; libérer les ressources et éviter tout arrêt anormal.

### Temps, vie et objectif du jeu

- Une unité de temps dure `1/t` seconde ; `t` est choisi par le serveur. Les délais ci-dessous sont imposés par le serveur et non des durées à reproduire par des `sleep` côté client.
- Chaque joueur commence avec 10 unités de nourriture. Une unité de nourriture permet de survivre 126 unités de temps, soit 1260 unités au départ.
- L’objectif collectif est qu’une équipe amène **six joueurs au niveau maximum (niveau 8)**.
- Le monde est torique : sortir d’un bord fait réapparaître sur le bord opposé. Le serveur reste l’autorité pour les positions, les ressources, les délais et le résultat des actions.

## 4. Commandes à prendre en charge

Toutes les commandes sont envoyées sous forme d’une ligne terminée par `\n`. La stratégie doit connaître les réponses et délais du sujet, sans attendre la fin d’un délai pour continuer à communiquer dans la limite des 10 requêtes en attente.

| Action | Commande | Délai serveur | Réponse/documentation du sujet |
|---|---|---:|---|
| Avancer d’une case | `avance` | 7/t | `ok` |
| Tourner à droite de 90° | `droite` | 7/t | `ok` |
| Tourner à gauche de 90° | `gauche` | 7/t | `ok` |
| Observer | `voir` | 7/t | contenu des cases visibles |
| Lire l’inventaire | `inventaire` | 1/t | ressources et quantité |
| Prendre un objet | `prend <objet>` | 7/t | `ok` ou `ko` |
| Poser un objet | `pose <objet>` | 7/t | `ok` ou `ko` |
| Expulser les joueurs de la case | `expulse` | 7/t | `ok` ou `ko` |
| Diffuser un message | `broadcast <texte>` | 7/t | `ok` |
| Commencer une incantation | `incantation` | 300/t | `élévation en cours`, puis niveau atteint |
| Créer un œuf | `fork` | 42/t | `ok` |
| Connaître les connexions disponibles | `connect_nbr` | 0/t | nombre |

### Extensions privées utilisées par l'IA et son serveur

Ces commandes ne font pas partie du protocole standard du sujet ; elles sont implémentées conjointement dans ce dépôt pour éviter des décisions fondées sur des estimations incomplètes :

- `team_status` renvoie joueurs, œufs, forks réservés et connexions libres, dans cet ordre. Le serveur réserve atomiquement un seul fork par équipe et le statut permet à l'IA de plafonner la population visée à six joueurs.
- `survival_status` renvoie les unités de vie restantes du joueur. L'IA actualise cette valeur au démarrage, après les actions longues ou la prise de nourriture, et périodiquement pendant l'exploration.

Réponses et événements à reconnaître, au minimum :

- `ok`, `ko` et `mort` ;
- les structures de réponse de `voir` et `inventaire` ;
- la valeur de `connect_nbr` ;
- la confirmation et le résultat d’une incantation, notamment `élévation en cours` et `niveau actuel : K` selon le sujet ;
- `message <K>,<texte>` pour un broadcast reçu ;
- `deplacement <K>` après une expulsion.

Le serveur peut notifier une mort sans commande correspondante. Dès réception de `mort`, cesser les décisions de jeu, terminer proprement la session et libérer la connexion.

## 5. Architecture client proposée

Découper le client par responsabilités, sans faire dépendre la stratégie des détails des sockets :

1. **Arguments et configuration** : analyser `-n`, `-p`, `-h`, appliquer `localhost` par défaut et signaler les erreurs.
2. **Connexion et transport TCP** : établir/fermer la socket, envoyer les lignes, accumuler les octets reçus et exposer des messages complets.
3. **Protocole** : effectuer le handshake, construire les commandes, reconnaître réponses, événements spontanés et erreurs de protocole.
4. **Parseurs et modèle de jeu** : représenter l’inventaire, la vision, l’orientation, le niveau, la carte torique et l’état des requêtes en attente.
5. **Stratégie IA** : produire les décisions à partir des informations observées, des réponses et des objectifs d’équipe.
6. **Point d’entrée** : valider la configuration, initialiser les composants et orchestrer le cycle de vie.

Le cycle de décision doit rester réactif : lire les messages disponibles, mettre à jour l’état, traiter les confirmations et événements, puis émettre les actions prioritaires si la fenêtre de requêtes le permet. L’état interne décrit les informations connues ou estimées ; il ne remplace jamais l’état autoritaire du serveur.

## 6. Modèle des informations du jeu

### Ressources et vision

Les sept types de ressources sont `nourriture`, `linemate`, `deraumere`, `sibur`, `mendiane`, `phiras` et `thystame`. Les objets sont identifiés par leur classe : deux objets d’une même classe n’ont pas d’identité distincte.

- Lire l’inventaire sous la forme `{objet quantité, ...}` et conserver les quantités disponibles.
- Lire la vision sous la forme `{contenu-case-0, contenu-case-1, ...}` ; les objets d’une même case sont séparés par des espaces.
- Le joueur ne figure pas dans le contenu de sa propre case de vision.
- La portée et le nombre de cases dépendent du niveau. À chaque élévation, le champ s’étend d’une nouvelle rangée, d’une case vers l’avant et d’une case de chaque côté.
- N’utiliser que les observations réellement reçues. Une carte locale éventuelle reste une estimation et doit pouvoir être corrigée par une nouvelle observation.

### Orientation, déplacement et son

- Représenter la position modulo la largeur et la hauteur reçues au handshake ; prendre en compte le rebouclage dans les deux axes.
- Les broadcasts reçus contiennent une direction `K` : la case devant le joueur vaut 1, la numérotation progresse dans le sens trigonométrique autour de lui, la trajectoire sonore utilise le chemin le plus court sur le monde torique et un émetteur sur la même case donne 0.
- Le serveur ne nomme pas l’émetteur du broadcast. Le protocole de coordination doit donc inclure dans le texte un identifiant/logique d’équipe et le type de message nécessaire à son interprétation.
- Après `deplacement <K>`, mettre à jour ou invalider l’estimation de position/orientation et demander une nouvelle vision avant de prendre une décision qui dépend de la case courante.

## 7. Stratégie autonome recommandée

La stratégie est un choix de conception pour remplir l’obligation d’autonomie ; le sujet fixe les règles, mais ne prescrit pas l’algorithme de l’IA.

### Priorités et cycle de vie

Organiser les décisions autour des états/priorités suivants :

1. **Connexion et synchronisation** : terminer le handshake avant toute commande de jeu et établir l’état initial.
2. **Survie** : vérifier régulièrement nourriture et risque de famine ; rechercher/prendre de la nourriture avant les objectifs de progression si la réserve ne permet pas de les atteindre avec une marge de sécurité.
3. **Exploration** : observer, choisir une direction, explorer les cases inconnues ou périmées, en tenant compte des bords toriques.
4. **Collecte** : déterminer les pierres manquantes pour le prochain rituel et ne ramasser que les ressources utiles, sans compromettre la survie.
5. **Rassemblement et élévation** : communiquer les besoins et le rendez-vous par `broadcast`, rassembler les joueurs et les ressources requis, puis initier une incantation seulement lorsque ses préconditions sont confirmées.
6. **Renfort de l’équipe** : consulter `connect_nbr` et envisager `fork` selon la politique de recrutement ; la création d’un œuf prend 42/t et son éclosion 600/t. Ne pas présumer qu’un œuf constitue immédiatement un joueur connecté.
7. **Événement imprévu / terminaison** : après un `ko`, une expulsion ou une observation contradictoire, réévaluer l’état ; après `mort`, terminer.

### Rituels d’élévation

Le rituel exige sur **la même case** le nombre de joueurs du niveau attendu et la combinaison de pierres correspondante. Les joueurs participants peuvent être de différentes équipes ; tous les participants valides au rituel passent au niveau supérieur. Les quantités sont celles requises sur la case, pas des objectifs d’inventaire propres à un joueur.

| Passage | Joueurs | Linemate | Deraumere | Sibur | Mendiane | Phiras | Thystame |
|---|---:|---:|---:|---:|---:|---:|---:|
| 1 → 2 | 1 | 1 | 0 | 0 | 0 | 0 | 0 |
| 2 → 3 | 2 | 1 | 1 | 1 | 0 | 0 | 0 |
| 3 → 4 | 2 | 2 | 0 | 1 | 0 | 2 | 0 |
| 4 → 5 | 4 | 1 | 1 | 2 | 0 | 1 | 0 |
| 5 → 6 | 4 | 1 | 2 | 1 | 3 | 0 | 0 |
| 6 → 7 | 6 | 1 | 2 | 3 | 0 | 1 | 0 |
| 7 → 8 | 6 | 2 | 2 | 2 | 2 | 2 | 1 |

Lorsqu’il n’est pas encore possible de rassembler le groupe ou les pierres, poursuivre la survie, l’exploration et la collecte au lieu de lancer un rituel voué à échouer. La priorité finale est la progression collective vers six joueurs de l’équipe au niveau 8 ; un client seul ne peut garantir cette victoire.

### Coordination et commandes à effet collectif

- Toute coordination entre clients doit passer par `broadcast`. Définir des messages interprétables et compacts pour annoncer au minimum les besoins en ressources, le lieu/rendez-vous et l’état d’un rituel ; ne jamais utiliser de fichiers, sockets secondaires, mémoire partagée ou autre canal entre joueurs.
- `fork` crée un œuf qui pourra autoriser une nouvelle connexion ; `connect_nbr` indique le nombre de connexions autorisées et non autorisées pour l’équipe. Le lancement effectif du nouveau client reste un événement distinct de l’action du joueur.
- `expulse` déplace les joueurs présents sur la case dans la direction du joueur qui expulse. Cette commande n’est pas une action de combat : le monde est pacifique. Ne pas l’utiliser comme mécanisme normal de collecte ou de déplacement ; après un événement `deplacement`, resynchroniser l’état.

## 8. Étapes de réalisation ultérieures

L’ordre ci-dessous permet de vérifier chaque couche avant d’ajouter la stratégie complète :

1. **Options et démarrage** : arguments, valeurs par défaut, erreurs d’usage et sortie propre.
2. **Connexion et handshake** : socket TCP, nom d’équipe, nombre de connexions et dimensions ; vérifier l’ordre exact des messages.
3. **Framing et protocole** : lignes TCP fragmentées/regroupées, parsers, réponses asynchrones, événements spontanés et file de commandes limitée à 10.
4. **État du joueur** : inventaire, vision, niveaux, orientation, carte torique et traitement de `ko`, `deplacement` et `mort`.
5. **Actions autonomes minimales** : observer, se déplacer, prendre/poser et maintenir la survie sans attente active.
6. **Progression d’équipe** : collecte ciblée, messages de coordination, validation des préconditions et rituels du niveau 1 au niveau 8.
7. **Reproduction et robustesse** : politique `fork`/`connect_nbr`, déconnexions, erreurs et événements limites.
8. **Intégration** : compilation du binaire `client`, tests contre le serveur et vérification de la conformité au sujet.

### Avancement

- L’orchestration IA est séparée du point d’entrée dans `client/IA/PlayerAI`. L’étape 5 gère la prise de nourriture présente sur la case, l’exploration, la ré-observation après les actions et l’invalidation de la vision après un événement `deplacement`.
- La survie passe avant la progression : l'IA priorise la nourriture visible et, lorsqu'il lui reste l'équivalent de quatre unités de nourriture ou moins, suspend collecte de pierres, rassemblement et forks pour explorer à la recherche de nourriture. La vie est lue depuis l'extension serveur `survival_status`, car `inventaire` ne représente que les objets ramassés.
- L’étape 6 est commencée : l’IA vise les ressources nécessaires au prochain rituel jusque dans son champ de vision, planifie les rotations et déplacements vers la case observée, puis les ramasse. À partir du niveau 2, elle annonce périodiquement son équipe, son niveau et un identifiant temporaire. Les joueurs prêts choisissent un meneur déterministe; les autres suivent ses directions sonores, avec rafraîchissement après chaque déplacement. Les identifiants READY ne comptent que lorsqu’ils sont récents et que le joueur est sur la même case. Le rituel solo de niveau 1 reste pris en charge.
- Les délais de réception sont adaptés aux commandes longues : l’incantation peut durer jusqu’à 300 secondes lorsque `t=1`, et `fork` jusqu’à 42 secondes.
- L’annonce READY ne contient pas de coordonnées, mais les clients utilisent maintenant la direction sonore du broadcast pour converger vers un joueur prêt choisi comme point de ralliement. La direction est rafraîchie par de nouveaux signaux et les annonces de présence expirent; la convergence reste opportuniste et peut reprendre l’exploration si le signal s’interrompt.
- La reproduction automatique est activée lorsque les connexions initiales sont épuisées et que joueurs, œufs et forks réservés restent sous l'objectif de six. Un seul œuf ou fork peut être en cours par équipe ; après un fork, l'IA rafraîchit l'état et attend qu'un joueur éclos se connecte avant d'en demander un autre.
- Les œufs sont enregistrés auprès de leur équipe dès leur création, retirés à l'éclosion ou à la destruction, et peuvent effectivement fournir une place de connexion à leur éclosion. Un test d'intégration couvre le fork, l'éclosion et le handshake du nouveau joueur.
- Le calcul de direction des broadcasts côté serveur tient maintenant compte de l’orientation du destinataire et du plus court chemin torique, conformément au sujet; le test réel vérifie les huit secteurs, plusieurs orientations et le rebouclage.
- Le calcul de vision du serveur a été corrigé dans `server/game/Trantorian.cpp` : les cases sont maintenant centrées sur la position du joueur plutôt que sur l’origine de la carte. Cette modification hors de `client/` est nécessaire pour que la collecte vise la vraie case courante.

## 9. Plan de tests et critères d’acceptation

### Tests ciblés

Lancer les tests d’intégration client avec `make -C client test` et les tests TCP contre le serveur réel avec `make -C server test`.

- Arguments : paramètres requis absents, port invalide, équipe/hôte, hôte par défaut et aide/usage si elle est implémentée.
- Handshake : ordre correct, refus d’équipe ou absence de place, fermeture pendant la négociation, dimensions invalides.
- TCP et protocole : une réponse découpée sur plusieurs lectures, plusieurs lignes reçues ensemble, lignes mal formées, événements intercalés, réponses dans l’ordre serveur et limite exacte de 10 commandes en attente.
- Parseurs : inventaire avec toutes les ressources, cases vides/multiples de `voir`, niveau, valeur `connect_nbr`, broadcast et déplacement.
- Stratégie : priorité de survie à faible réserve, collecte selon le rituel courant, `ko` sans faux succès, changement de niveau, expulsion, famine/mort, progression des rituels et coordination via le jeu seulement.
- Intégration : lancement de plusieurs clients d’une équipe, réservation concurrente de fork, éclosion/connexion d’un nouveau joueur, statuts de population et de vie, comportements à différents niveaux et gestion propre de l’arrêt/déconnexion.

### Acceptation

- `make -C client` construit le binaire `client` (dans l’emplacement de sortie configuré par le projet) sans modifier les cibles GFX ou serveur.
- Le client suit l’usage demandé, termine le handshake et ne dépasse jamais 10 commandes non répondues.
- Toutes les commandes du tableau et réponses/événements pertinents sont traités sans bloquer la progression sur une réponse présumée.
- La stratégie reste autonome, protège la survie, respecte les conditions d’élévation et coordonne les joueurs uniquement avec les mécanismes du jeu.
- Les cas d’erreur et de mort ne provoquent ni crash ni état de réussite falsifié.
- Aucun GFX ni bonus non obligatoire n’est nécessaire pour valider ce plan ou le client IA obligatoire.
