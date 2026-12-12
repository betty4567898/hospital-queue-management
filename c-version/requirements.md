# Analyse des Exigences : Gestion des Files d'Attente Hospitalières IA

## 1. Introduction

Ce document détaille les exigences fonctionnelles et non fonctionnelles pour le projet de système de gestion des files d'attente hospitalières basé sur l'IA, implémenté en langage C. L'objectif principal est de créer un système qui gère efficacement les patients en attente en utilisant une file de priorité dynamique, potentiellement améliorée par des éléments d'intelligence artificielle simples.

## 2. Objectifs du Projet

*   Développer un système robuste en C pour gérer les files d'attente des patients.
*   Implémenter un algorithme de file de priorité efficace.
*   Intégrer une logique (potentiellement basée sur des règles ou heuristiques simples simulant l'IA) pour attribuer et ajuster dynamiquement les priorités des patients.
*   Fournir une interface utilisateur (initialement en ligne de commande) pour interagir avec le système.
*   Optimiser le flux des patients et réduire les temps d'attente perçus et réels.

## 3. Exigences Fonctionnelles

Le système doit permettre les fonctionnalités suivantes :

*   **Enregistrement des Patients :**
    *   Ajouter un nouveau patient à la file d'attente.
    *   Collecter les informations pertinentes : nom, identifiant unique, heure d'arrivée, motif de la visite/symptômes initiaux.
*   **Assignation de Priorité Initiale :**
    *   Attribuer une priorité initiale basée sur des critères prédéfinis (par exemple, triage médical simplifié, type de service demandé).
    *   Les niveaux de priorité pourraient être : Urgence Vitale, Très Urgent, Urgent, Normal, Non Urgent.
*   **Gestion de la File de Priorité :**
    *   Insérer les patients dans la file selon leur priorité.
    *   Gérer les égalités de priorité (par exemple, par ordre d'arrivée - FIFO).
*   **Logique "IA" (Basée sur des Règles/Heuristiques) :**
    *   **Ajustement Dynamique de Priorité :** Permettre la mise à jour de la priorité d'un patient si son état change ou si le temps d'attente dépasse un certain seuil pour sa catégorie.
    *   **Suggestion de Prochain Patient :** Identifier et proposer le patient suivant à appeler en fonction de la priorité la plus élevée.
*   **Appel du Patient Suivant :**
    *   Retirer le patient ayant la plus haute priorité de la file.
    *   Enregistrer l'heure de début de service.
*   **Fin de Service/Sortie :**
    *   Marquer un patient comme ayant terminé son service.
    *   (Optionnel) Collecter des données sur la durée du service.
*   **Visualisation de la File :**
    *   Afficher l'état actuel de la file d'attente (liste des patients en attente, leur priorité, temps d'attente estimé simple).
*   **Interface Utilisateur (CLI) :**
    *   Fournir des commandes textuelles claires pour toutes les fonctionnalités ci-dessus (ajouter patient, appeler suivant, afficher file, modifier priorité, etc.).

## 4. Critères de Priorisation

La priorité sera déterminée par une combinaison des facteurs suivants, avec un poids potentiellement ajustable :

1.  **Urgence Médicale :** Le facteur le plus important (basé sur une évaluation initiale/triage).
2.  **Temps d'Attente :** Pour éviter une attente excessive, la priorité peut augmenter avec le temps passé dans la file, surtout pour certaines catégories.
3.  **Heure d'Arrivée :** Utilisé comme critère secondaire pour départager les patients de même priorité.
4.  **Type de Patient/Service :** (Optionnel) Certains types de patients (enfants, personnes âgées) ou services pourraient avoir une priorité intrinsèquement différente.

## 5. Exigences Non Fonctionnelles

*   **Performance :** Le système doit être capable de gérer un nombre raisonnable de patients (par exemple, 100+) avec des temps de réponse rapides pour les opérations courantes (ajout, retrait, affichage).
*   **Fiabilité :** Le système doit être stable et éviter la perte de données sur les patients en file d'attente.
*   **Maintenabilité :** Le code C doit être bien structuré, commenté et modulaire pour faciliter les modifications futures.
*   **Portabilité :** Le code C doit être standard (par exemple, C99 ou C11) pour être compilable sur différentes plateformes Linux/Unix.
*   **Simplicité de l'IA :** Compte tenu de la contrainte du langage C et de l'absence de bibliothèques d'IA complexes, la logique "IA" se limitera à des règles et heuristiques claires et implémentables directement en C.

## 6. Contraintes Techniques

*   **Langage de Programmation :** C (standard C99 ou C11).
*   **Structure de Données :** Implémentation manuelle d'une file de priorité (par exemple, en utilisant un tas binaire).
*   **Interface :** Interface en Ligne de Commande (CLI) initialement.
*   **Dépendances :** Minimiser les dépendances externes. Utiliser uniquement la bibliothèque standard C si possible.
*   **Persistance des Données :** (Hors périmètre initial) Le système fonctionnera en mémoire. La persistance des données (sauvegarde/chargement de l'état de la file) n'est pas requise pour la première version mais pourrait être une extension future.

## 7. Périmètre

*   **Inclus :** Logique de base de la file de priorité, enregistrement, assignation/ajustement de priorité basé sur règles, appel du patient, interface CLI.
*   **Exclus (pour la version initiale) :** Interface graphique complexe, intégration avec des systèmes hospitaliers existants (DSE), algorithmes d'apprentissage automatique complexes, prédictions avancées de temps d'attente, gestion des ressources (médecins, salles), persistance des données.

## 8. Livrables

*   Code source complet en C, commenté.
*   Fichier Makefile ou script de compilation.
*   Documentation : Ce fichier d'exigences, une description de l'architecture, un guide d'utilisation simple pour la CLI.
*   (Optionnel) Rapport de test simple.
