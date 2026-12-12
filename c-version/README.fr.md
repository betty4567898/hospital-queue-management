# Projet : Gestion des Files d'Attente Hospitalières avec IA (Simple)

## 1. Description

Ce projet implémente un système de gestion de files d'attente pour un environnement hospitalier simplifié, en utilisant une file de priorité dynamique en langage C. Une logique simple, basée sur des règles (simulant une IA basique), est utilisée pour ajuster les priorités des patients en fonction de l'urgence initiale et du temps d'attente.

Le système fournit une interface en ligne de commande (CLI) pour interagir avec la file d'attente, permettant d'ajouter des patients, d'appeler le patient suivant (le plus prioritaire), d'afficher l'état de la file, et de déclencher des mises à jour de priorité.

## 2. Architecture

Le projet est structuré en plusieurs modules C :

*   `patient.c / patient.h` : Gère la structure de données et les opérations relatives aux patients.
*   `priority_queue.c / priority_queue.h` : Implémente la file de priorité (basée sur un tas binaire max).
*   `queue_logic.c / queue_logic.h` : Contient la logique métier pour l'assignation de priorité initiale et les ajustements dynamiques ("IA" basée sur règles).
*   `cli_interface.c / cli_interface.h` : Gère l'interface utilisateur en ligne de commande.
*   `main.c` : Point d'entrée principal, orchestration des modules et boucle d'événements.
*   `Makefile` : Pour la compilation du projet.

Les documents `requirements.md` et `architecture.md` fournissent plus de détails sur les exigences et la conception.

## 3. Compilation

Pour compiler le projet, assurez-vous d'avoir un compilateur C (comme GCC) et l'outil `make` installés (le paquet `build-essential` sur les systèmes Debian/Ubuntu est recommandé).

Ouvrez un terminal dans le répertoire racine du projet (où se trouve le `Makefile`) et exécutez la commande :

```bash
make
```

Cela générera un exécutable nommé `hospital_queue_manager` dans le même répertoire.

Pour nettoyer les fichiers objets et l'exécutable, utilisez :

```bash
make clean
```

## 4. Utilisation

Une fois compilé, lancez le programme depuis le terminal :

```bash
./hospital_queue_manager
```

Le programme affichera un menu avec les options suivantes :

1.  **Ajouter Patient** : Permet d'enregistrer un nouveau patient en entrant son nom et le motif de sa visite. Le système assignera une priorité initiale basée sur des mots-clés dans le motif.
2.  **Appeler Prochain Patient** : Extrait et affiche le patient ayant la plus haute priorité actuelle dans la file.
3.  **Afficher la File d'Attente** : Liste tous les patients actuellement en attente, triés par ordre de priorité décroissante.
4.  **Mettre à jour Priorité Manuellement** : Permet de changer le score de priorité d'un patient spécifique en entrant son ID et le nouveau score.
5.  **Mettre à jour Toutes les Priorités (Logique IA)** : Déclenche la logique qui parcourt la file et augmente potentiellement le score de priorité des patients en fonction de leur temps d'attente.
6.  **Quitter** : Termine le programme et nettoie la mémoire allouée.

Suivez les instructions à l'écran pour chaque option.

## 5. Fichiers Inclus

*   `main.c`
*   `patient.c`, `patient.h`
*   `priority_queue.c`, `priority_queue.h`
*   `queue_logic.c`, `queue_logic.h`
*   `cli_interface.c`, `cli_interface.h`
*   `Makefile`
*   `README.md` (ce fichier)
*   `requirements.md`
*   `architecture.md`
*   `todo.md` (trace de développement)

## 6. Limitations et Extensions Possibles

*   **IA Simpliste** : La logique d'IA est basée sur des règles fixes (mots-clés, seuils de temps). Une IA plus avancée nécessiterait des bibliothèques externes ou un langage différent.
*   **Persistance** : L'état de la file n'est pas sauvegardé et est perdu à la fermeture du programme.
*   **Gestion Mémoire** : La gestion de la mémoire des patients est basique (registre global). Une approche plus robuste serait nécessaire pour une application réelle.
*   **Interface** : L'interface est une CLI simple. Une interface graphique (GUI) pourrait être développée.
*   **Gestion Ressources** : Ne prend pas en compte les médecins, salles, ou autres ressources hospitalières.
*   **Affichage File** : L'affichage actuel nécessite d'extraire et réinsérer les éléments, ce qui est inefficace. Une fonction d'itération ou de copie serait préférable.

