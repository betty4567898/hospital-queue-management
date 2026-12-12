# Architecture du Système : Gestion des Files d'Attente Hospitalières IA

## 1. Vue d'ensemble

Ce document décrit l'architecture logicielle du système de gestion des files d'attente hospitalières. Le système est conçu en langage C standard avec une approche modulaire pour faciliter la maintenance et l'évolution. L'architecture sépare clairement la gestion des données des patients, la logique de la file de priorité, les règles de priorisation "IA" et l'interface utilisateur.

## 2. Modules Principaux

Le système est divisé en plusieurs modules C, chacun avec un fichier d'en-tête (`.h`) définissant son interface publique et un fichier source (`.c`) contenant l'implémentation.

*   **`patient` (`patient.h`, `patient.c`)**
    *   **Responsabilité :** Gérer les données relatives aux patients.
    *   **Fonctionnalités Clés :**
        *   Définition de la structure `Patient` (ID, nom, heure d'arrivée, motif, priorité actuelle, statut, etc.).
        *   Fonctions pour créer, libérer, et afficher les informations d'un patient.
    *   **Dépendances :** Aucune (utilise uniquement les types standards).

*   **`priority_queue` (`priority_queue.h`, `priority_queue.c`)**
    *   **Responsabilité :** Implémenter la structure de données de la file de priorité.
    *   **Fonctionnalités Clés :**
        *   Définition de la structure `PriorityQueue` (probablement basée sur un tas binaire max).
        *   Opérations : initialisation (`pq_create`), insertion (`pq_insert`), extraction du patient prioritaire (`pq_extract_max`), consultation du patient prioritaire (`pq_peek_max`), mise à jour de la priorité d'un patient (`pq_update_priority`), vérification si vide (`pq_is_empty`), libération de la mémoire (`pq_free`).
        *   La file stockera des pointeurs vers des structures `Patient`.
        *   La comparaison des éléments se basera sur la priorité (primaire) et l'heure d'arrivée (secondaire).
    *   **Dépendances :** `patient.h` (pour manipuler les `Patient*`).

*   **`queue_logic` (`queue_logic.h`, `queue_logic.c`)**
    *   **Responsabilité :** Contenir la logique métier et les règles "IA" pour la gestion des priorités.
    *   **Fonctionnalités Clés :**
        *   Assigner une priorité initiale à un nouveau patient en fonction de son motif/état.
        *   Implémenter les règles pour l'ajustement dynamique des priorités (par exemple, augmentation de la priorité basée sur le temps d'attente excessif).
        *   Fournir une fonction pour évaluer périodiquement la file et déclencher les mises à jour de priorité nécessaires.
    *   **Dépendances :** `patient.h`, `priority_queue.h` (pour interagir avec les patients et potentiellement la structure de file pour l'évaluation).

*   **`cli_interface` (`cli_interface.h`, `cli_interface.c`)**
    *   **Responsabilité :** Gérer toutes les interactions avec l'utilisateur via la ligne de commande.
    *   **Fonctionnalités Clés :**
        *   Afficher le menu principal et les options.
        *   Lire et parser les commandes de l'utilisateur.
        *   Demander les informations nécessaires (détails du patient, etc.).
        *   Afficher l'état de la file d'attente, les messages de confirmation, les erreurs.
        *   Formater et présenter les informations des patients.
    *   **Dépendances :** `patient.h`, `priority_queue.h` (pour afficher les informations pertinentes).

*   **`main` (`main.c`)**
    *   **Responsabilité :** Point d'entrée principal du programme, orchestration des modules.
    *   **Fonctionnalités Clés :**
        *   Initialiser les structures de données (la file de priorité).
        *   Contenir la boucle principale du programme qui lit les commandes via `cli_interface`.
        *   Appeler les fonctions appropriées des autres modules en réponse aux commandes utilisateur (ajouter patient, appeler suivant, afficher file, etc.).
        *   Gérer le cycle de vie global de l'application (initialisation, exécution, nettoyage).
    *   **Dépendances :** Tous les autres modules (`patient.h`, `priority_queue.h`, `queue_logic.h`, `cli_interface.h`).

## 3. Structures de Données Clés

*   **`struct Patient` :**
    ```c
    typedef struct {
        int id; // Identifiant unique
        char name[100];
        time_t arrival_time;
        char reason[256];
        int initial_priority_level; // Niveau basé sur le triage initial
        double current_priority_score; // Score utilisé par la file, peut être ajusté
        time_t time_entered_queue;
        // enum PatientStatus status; // WAITING, IN_SERVICE, DONE
        // ... autres champs si nécessaire
    } Patient;
    ```
*   **`struct PriorityQueue` :**
    *   Implémentation interne via un tableau dynamique pour représenter un tas binaire.
    *   Contiendra un tableau de `Patient*`.
    *   Attributs : `capacity`, `size`, `heap_array`.
    *   Fonction de comparaison interne pour maintenir l'ordre du tas basé sur `current_priority_score` et `arrival_time`.

## 4. Flux de Données et Interactions

1.  **Démarrage :** `main` initialise la `PriorityQueue`.
2.  **Ajout Patient :**
    *   L'utilisateur choisit "Ajouter" via `cli_interface`.
    *   `cli_interface` collecte les détails.
    *   `main` crée un `Patient` (via `patient.c`).
    *   `main` appelle `queue_logic.c` pour déterminer la priorité initiale et le score `current_priority_score`.
    *   `main` insère le `Patient*` dans la `PriorityQueue` (via `priority_queue.c`).
3.  **Appel Patient Suivant :**
    *   L'utilisateur choisit "Appeler Suivant" via `cli_interface`.
    *   `main` appelle `pq_extract_max` (via `priority_queue.c`) pour obtenir le `Patient*` le plus prioritaire.
    *   `main` met à jour le statut du patient (potentiellement via `patient.c`).
    *   `main` utilise `cli_interface` pour afficher les détails du patient appelé.
4.  **Affichage File :**
    *   L'utilisateur choisit "Afficher" via `cli_interface`.
    *   `main` récupère les informations de la file (potentiellement via une fonction dédiée dans `priority_queue.c` ou en itérant prudemment sur le tas).
    *   `main` utilise `cli_interface` pour formater et afficher la liste des patients en attente.
5.  **Mise à Jour Priorités (Périodique/Déclenchée) :**
    *   `main` (ou un mécanisme interne) appelle périodiquement `queue_logic.c` pour évaluer les patients dans la file.
    *   `queue_logic.c` identifie les patients nécessitant une mise à jour (ex: temps d'attente > seuil).
    *   Pour chaque patient à mettre à jour, `queue_logic.c` calcule le nouveau `current_priority_score`.
    *   `main` (ou `queue_logic.c`) appelle `pq_update_priority` (via `priority_queue.c`) pour réorganiser la file.

## 5. Interface (CLI)

L'interface en ligne de commande (`cli_interface`) fournira un menu textuel simple : 

```
--- Gestion File d'Attente Hôpital ---
1. Ajouter Patient
2. Appeler Prochain Patient
3. Afficher la File d'Attente
4. Mettre à jour Priorité Manuellement (Optionnel)
5. Quitter
Votre choix : 
```
Chaque option déclenchera les interactions décrites ci-dessus.

## 6. Compilation

Un `Makefile` sera fourni pour compiler les différents modules `.c` et les lier ensemble pour créer l'exécutable final.

```makefile
CC=gcc
CFLAGS=-Wall -Wextra -std=c11 -g # Flags de compilation
LDFLAGS= # Flags de linkage (ex: -lm si math.h est utilisé)

SRCS=main.c patient.c priority_queue.c queue_logic.c cli_interface.c
OBJS=$(SRCS:.c=.o)
EXEC=hospital_queue_manager

all: $(EXEC)

$(EXEC): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(EXEC) $(LDFLAGS)

%.o: %.c %.h
	$(CC) $(CFLAGS) -c $< -o $@

# Cible spéciale pour main.o qui dépend de tous les .h
main.o: main.c patient.h priority_queue.h queue_logic.h cli_interface.h
	$(CC) $(CFLAGS) -c main.c -o main.o

# Dépendances spécifiques pour chaque .o
patient.o: patient.c patient.h
	$(CC) $(CFLAGS) -c patient.c -o patient.o

priority_queue.o: priority_queue.c priority_queue.h patient.h
	$(CC) $(CFLAGS) -c priority_queue.c -o priority_queue.o

queue_logic.o: queue_logic.c queue_logic.h patient.h priority_queue.h
	$(CC) $(CFLAGS) -c queue_logic.c -o queue_logic.o

cli_interface.o: cli_interface.c cli_interface.h patient.h priority_queue.h
	$(CC) $(CFLAGS) -c cli_interface.c -o cli_interface.o

clean:
	rm -f $(OBJS) $(EXEC)

.PHONY: all clean
```
*(Note: Le Makefile ci-dessus est une ébauche et pourrait nécessiter des ajustements, notamment pour les dépendances précises des en-têtes)*

