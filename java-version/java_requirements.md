# Analyse des Besoins : Application Java Desktop pour la Gestion des Files d'Attente Hospitalières

## 1. Introduction

Ce document détaille les exigences fonctionnelles et non fonctionnelles pour le projet d'application Java desktop de gestion des files d'attente hospitalières avec interface HTML/CSS intégrée. L'objectif principal est de créer un système qui gère efficacement les patients en attente en utilisant une file de priorité dynamique, améliorée par des éléments d'intelligence artificielle simples.

## 2. Objectifs du Projet

* Développer une application Java desktop avec Spring Boot
* Implémenter un algorithme de file de priorité efficace en Java
* Intégrer une logique "IA" pour attribuer et ajuster dynamiquement les priorités des patients
* Fournir une interface utilisateur HTML/CSS intégrée à l'application Java
* Optimiser le flux des patients et réduire les temps d'attente perçus et réels

## 3. Exigences Fonctionnelles

L'application doit permettre les fonctionnalités suivantes :

### 3.1 Gestion des Patients
* **Enregistrement des Patients :**
  * Ajouter un nouveau patient à la file d'attente
  * Collecter les informations pertinentes : nom, identifiant unique, heure d'arrivée, motif de la visite/symptômes initiaux
* **Assignation de Priorité Initiale :**
  * Attribuer une priorité initiale basée sur des critères prédéfinis (triage médical simplifié)
  * Niveaux de priorité : Urgence Vitale, Très Urgent, Urgent, Normal, Non Urgent
* **Gestion de la File de Priorité :**
  * Insérer les patients dans la file selon leur priorité
  * Gérer les égalités de priorité (par ordre d'arrivée - FIFO)

### 3.2 Logique "IA" (Basée sur des Règles/Heuristiques)
* **Ajustement Dynamique de Priorité :** 
  * Mettre à jour la priorité d'un patient si son état change
  * Augmenter la priorité si le temps d'attente dépasse un certain seuil pour sa catégorie
* **Suggestion de Prochain Patient :** 
  * Identifier et proposer le patient suivant à appeler en fonction de la priorité la plus élevée

### 3.3 Opérations sur la File
* **Appel du Patient Suivant :**
  * Retirer le patient ayant la plus haute priorité de la file
  * Enregistrer l'heure de début de service
* **Fin de Service/Sortie :**
  * Marquer un patient comme ayant terminé son service
  * Collecter des données sur la durée du service

### 3.4 Visualisation et Interface
* **Visualisation de la File :**
  * Afficher l'état actuel de la file d'attente (liste des patients en attente, priorité, temps d'attente estimé)
  * Présenter les informations de manière claire et intuitive via l'interface HTML/CSS
* **Interface Utilisateur :**
  * Interface HTML/CSS intégrée à l'application Java desktop
  * Navigation intuitive entre les différentes fonctionnalités
  * Formulaires pour l'ajout et la modification des patients
  * Tableaux de bord pour visualiser l'état de la file et les statistiques

## 4. Critères de Priorisation

La priorité sera déterminée par une combinaison des facteurs suivants :

1. **Urgence Médicale :** Le facteur le plus important (basé sur une évaluation initiale/triage)
2. **Temps d'Attente :** Pour éviter une attente excessive, la priorité peut augmenter avec le temps
3. **Heure d'Arrivée :** Utilisé comme critère secondaire pour départager les patients de même priorité
4. **Type de Patient/Service :** Certains types de patients (enfants, personnes âgées) pourraient avoir une priorité différente

## 5. Exigences Non Fonctionnelles

### 5.1 Performance et Fiabilité
* L'application doit être capable de gérer un nombre raisonnable de patients (100+) sans ralentissement
* Le système doit être stable et éviter la perte de données sur les patients en file d'attente
* Temps de réponse rapide pour les opérations courantes (ajout, retrait, affichage)

### 5.2 Maintenabilité et Portabilité
* Code Java bien structuré, commenté et modulaire pour faciliter les modifications futures
* Application portable fonctionnant sur différentes plateformes (Windows, macOS, Linux) où Java est disponible
* Architecture claire séparant la logique métier, l'interface utilisateur et la gestion des données

### 5.3 Interface Utilisateur
* Interface HTML/CSS responsive et intuitive
* Design moderne et professionnel
* Expérience utilisateur fluide et cohérente
* Feedback visuel clair pour les actions importantes

### 5.4 Simplicité de l'IA
* Logique "IA" basée sur des règles et heuristiques claires implémentées en Java
* Paramètres ajustables pour les seuils de temps d'attente et les facteurs de priorité

## 6. Contraintes Techniques

* **Langage de Programmation :** Java (JDK 11 ou supérieur)
* **Framework Backend :** Spring Boot pour la logique métier et la gestion des données
* **Interface Utilisateur :** HTML/CSS intégrée à l'application Java (via JavaFX WebView ou équivalent)
* **Structure de Données :** Implémentation d'une file de priorité en Java (PriorityQueue ou implémentation personnalisée)
* **Persistance des Données :** Stockage en mémoire pour la version initiale, avec possibilité d'extension vers une persistance locale
* **Exécution :** Application desktop locale ne nécessitant pas de serveur externe

## 7. Périmètre

### 7.1 Inclus
* Logique de base de la file de priorité
* Enregistrement et gestion des patients
* Assignation/ajustement de priorité basé sur règles
* Interface utilisateur HTML/CSS intégrée
* Fonctionnement en mode local (desktop)

### 7.2 Exclus (pour la version initiale)
* Intégration avec des systèmes hospitaliers existants
* Algorithmes d'apprentissage automatique complexes
* Prédictions avancées de temps d'attente
* Gestion des ressources (médecins, salles)
* Déploiement sur serveur distant ou cloud

## 8. Livrables

* Code source complet en Java avec Spring Boot
* Interface HTML/CSS intégrée
* Documentation : Ce fichier d'exigences, description de l'architecture, guide d'utilisation
* Instructions de compilation et d'exécution
* Fichier JAR exécutable pour une installation facile
