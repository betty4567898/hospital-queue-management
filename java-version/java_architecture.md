# Architecture du Système : Application Java Desktop pour la Gestion des Files d'Attente Hospitalières

## 1. Vue d'ensemble

Ce document décrit l'architecture logicielle de l'application Java desktop pour la gestion des files d'attente hospitalières. L'application est conçue selon une architecture en couches, avec Spring Boot comme framework principal, et une interface utilisateur HTML/CSS intégrée via JavaFX WebView.

## 2. Architecture Globale

L'architecture suit un modèle en couches avec une séparation claire des responsabilités :

```
+------------------------------------------+
|                                          |
|  Interface Utilisateur (HTML/CSS/JS)     |
|  (Intégrée via JavaFX WebView)           |
|                                          |
+------------------+---------------------+
                   |
+------------------v---------------------+
|                                        |
|  Contrôleurs Spring Boot               |
|  (Gestion des requêtes et réponses)    |
|                                        |
+------------------+---------------------+
                   |
+------------------v---------------------+
|                                        |
|  Services (Logique métier)             |
|  - Gestion des patients                |
|  - Logique de file de priorité         |
|  - Logique "IA" d'ajustement           |
|                                        |
+------------------+---------------------+
                   |
+------------------v---------------------+
|                                        |
|  Modèles de données                    |
|  (Entités et structures de données)    |
|                                        |
+------------------------------------------+
```

## 3. Modules Principaux

### 3.1 Module UI (Interface Utilisateur)

**Responsabilité :** Présenter l'interface utilisateur et gérer les interactions.

**Composants :**
- **JavaFX Application :** Point d'entrée de l'application desktop
- **WebView :** Composant JavaFX pour afficher le contenu HTML/CSS
- **Pages HTML/CSS :** Interface utilisateur web intégrée
- **JavaScript :** Pour les interactions dynamiques côté client
- **Bridge Java-JavaScript :** Pour la communication entre l'UI web et le backend Java

**Technologies :**
- JavaFX
- HTML5/CSS3
- JavaScript
- Bootstrap (pour le design responsive)

### 3.2 Module Contrôleur

**Responsabilité :** Gérer les requêtes de l'interface utilisateur et coordonner les réponses.

**Composants :**
- **MainController :** Contrôleur principal de l'application
- **PatientController :** Gestion des opérations liées aux patients
- **QueueController :** Gestion des opérations sur la file d'attente
- **UIBridgeController :** Facilite la communication entre Java et JavaScript

**Technologies :**
- Spring Boot (pour l'injection de dépendances et la gestion des contrôleurs)
- JavaFX WebEngine (pour l'exécution de JavaScript depuis Java)

### 3.3 Module Service (Logique Métier)

**Responsabilité :** Implémenter la logique métier de l'application.

**Composants :**
- **PatientService :** Gestion des patients (création, modification)
- **QueueService :** Gestion de la file de priorité (insertion, extraction)
- **PriorityService :** Calcul et ajustement des priorités
- **AIService :** Logique "IA" pour l'ajustement dynamique des priorités

**Technologies :**
- Spring Boot (pour l'injection de dépendances)
- Java Collections Framework (pour les structures de données)

### 3.4 Module Modèle (Entités et Structures de Données)

**Responsabilité :** Définir les structures de données et les entités métier.

**Composants :**
- **Patient :** Entité représentant un patient
- **PriorityQueue :** Structure de données pour la file de priorité
- **PriorityLevel :** Énumération des niveaux de priorité
- **PatientStatus :** Énumération des statuts possibles d'un patient

**Technologies :**
- Java POJOs (Plain Old Java Objects)
- Java Collections Framework

## 4. Flux de Données et Interactions

### 4.1 Ajout d'un Patient

1. L'utilisateur remplit le formulaire d'ajout de patient dans l'interface HTML/CSS
2. JavaScript capture les données et les envoie au bridge Java-JavaScript
3. Le bridge transmet les données au PatientController
4. PatientController appelle PatientService pour créer un nouveau patient
5. PatientService utilise PriorityService pour calculer la priorité initiale
6. QueueService insère le patient dans la file de priorité
7. Le résultat est renvoyé à l'interface utilisateur via le bridge

### 4.2 Appel du Patient Suivant

1. L'utilisateur clique sur le bouton "Appeler Patient Suivant" dans l'interface
2. JavaScript envoie la requête au bridge Java-JavaScript
3. Le bridge transmet la requête au QueueController
4. QueueController appelle QueueService pour extraire le patient le plus prioritaire
5. QueueService met à jour le statut du patient via PatientService
6. Les détails du patient appelé sont renvoyés à l'interface utilisateur

### 4.3 Mise à Jour Dynamique des Priorités

1. Déclenchée périodiquement ou manuellement par l'utilisateur
2. QueueController appelle AIService
3. AIService parcourt tous les patients en attente via QueueService
4. Pour chaque patient, AIService calcule un nouveau score de priorité basé sur le temps d'attente et d'autres facteurs
5. QueueService met à jour la file de priorité avec les nouveaux scores
6. L'interface utilisateur est mise à jour pour refléter les changements

## 5. Intégration JavaFX et HTML/CSS

L'intégration entre Java et l'interface web se fait via JavaFX WebView :

```
+-------------------------------------+
|  Application JavaFX                 |
|                                     |
|  +-------------------------------+  |
|  |  WebView                      |  |
|  |                               |  |
|  |  +-------------------------+  |  |
|  |  |  HTML/CSS/JS            |  |  |
|  |  |  (Interface utilisateur)|  |  |
|  |  +-------------------------+  |  |
|  |                               |  |
|  +-------------------------------+  |
|                                     |
+-------------------------------------+
        |
        | Communication bidirectionnelle
        v
+-------------------------------------+
|  Backend Spring Boot                |
|  (Contrôleurs, Services, Modèles)   |
+-------------------------------------+
```

La communication entre Java et JavaScript se fait via :
- **Java vers JavaScript :** WebEngine.executeScript() pour manipuler l'UI
- **JavaScript vers Java :** Objets Java exposés au contexte JavaScript pour appeler des méthodes Java

## 6. Structure des Packages

```
com.hospital.queuemanager/
├── HospitalQueueApplication.java (Point d'entrée)
├── config/
│   └── AppConfig.java (Configuration Spring Boot)
├── controller/
│   ├── MainController.java
│   ├── PatientController.java
│   ├── QueueController.java
│   └── UIBridgeController.java
├── model/
│   ├── Patient.java
│   ├── PriorityLevel.java
│   └── PatientStatus.java
├── service/
│   ├── PatientService.java
│   ├── QueueService.java
│   ├── PriorityService.java
│   └── AIService.java
├── ui/
│   ├── JavaFXApplication.java
│   └── WebViewManager.java
└── util/
    └── JavaScriptBridge.java
```

## 7. Interface Utilisateur

L'interface utilisateur HTML/CSS sera organisée en plusieurs vues :

1. **Vue Principale :** Dashboard avec aperçu de la file d'attente et statistiques
2. **Vue Ajout Patient :** Formulaire pour ajouter un nouveau patient
3. **Vue File d'Attente :** Liste détaillée des patients en attente
4. **Vue Patient Appelé :** Détails du patient actuellement appelé
5. **Vue Paramètres :** Configuration des règles de priorité et des paramètres "IA"

## 8. Compilation et Déploiement

L'application sera compilée en un fichier JAR exécutable unique incluant :
- Toutes les dépendances Java (Spring Boot, JavaFX)
- Les ressources HTML/CSS/JS pour l'interface utilisateur
- Les fichiers de configuration

L'utilisateur pourra lancer l'application avec une simple commande :
```
java -jar hospital-queue-manager.jar
```

## 9. Considérations Techniques

- **Gestion de la Mémoire :** L'application fonctionnera entièrement en mémoire pour cette version
- **Multithreading :** Utilisation de threads séparés pour l'UI et la logique métier
- **Réactivité :** Mise à jour en temps réel de l'interface utilisateur lors des changements d'état
- **Extensibilité :** Architecture modulaire permettant d'ajouter facilement de nouvelles fonctionnalités
