# Guide d'Utilisation : Application Java Desktop de Gestion des Files d'Attente Hospitalières

## 1. Introduction

Cette application Java desktop avec interface HTML/CSS intégrée permet de gérer efficacement les files d'attente dans un environnement hospitalier. Elle utilise une file de priorité dynamique et une logique "IA" simple pour ajuster automatiquement les priorités des patients en fonction de leur temps d'attente et de l'urgence de leur cas.

## 2. Prérequis

Pour exécuter l'application, vous aurez besoin de :

- Java JDK 11 ou supérieur
- Maven (pour la compilation)
- Un système d'exploitation compatible avec JavaFX (Windows, macOS, Linux)

## 3. Installation

### 3.1 Compilation depuis les sources

1. Clonez ou téléchargez le code source du projet
2. Ouvrez un terminal dans le répertoire racine du projet
3. Exécutez la commande Maven pour compiler et créer le JAR exécutable :
   ```
   mvn clean package
   ```
4. Le fichier JAR exécutable sera généré dans le dossier `target/`

### 3.2 Exécution directe du JAR

Si vous avez reçu le fichier JAR précompilé, vous pouvez simplement l'exécuter :

```
java -jar hospital-queue-manager.jar
```

## 4. Utilisation de l'Application

### 4.1 Interface Principale

L'interface de l'application est divisée en trois sections principales :

1. **Menu et Statistiques (gauche)** : Contient les boutons d'action et affiche des statistiques sur la file d'attente.
2. **File d'Attente (centre)** : Affiche la liste des patients en attente, triés par priorité.
3. **Patient Appelé (droite)** : Affiche les détails du patient actuellement appelé.

### 4.2 Ajouter un Patient

1. Cliquez sur le bouton "Ajouter Patient" dans le menu de gauche
2. Dans la fenêtre qui s'ouvre, saisissez :
   - Le nom du patient
   - Le motif de la visite (soyez précis, car cela détermine la priorité initiale)
3. Cliquez sur "Ajouter"
4. Le patient sera ajouté à la file d'attente avec une priorité calculée automatiquement

### 4.3 Appeler le Prochain Patient

1. Cliquez sur le bouton "Appeler Prochain Patient" dans le menu de gauche
2. Le patient ayant la plus haute priorité sera retiré de la file d'attente
3. Ses informations s'afficheront dans la section "Patient Appelé" à droite
4. Une notification confirmera l'appel du patient

### 4.4 Terminer le Service

1. Lorsqu'un patient est en service (affiché dans la section de droite)
2. Cliquez sur le bouton "Terminer Service" pour indiquer que le service est terminé
3. Le patient sera retiré du système

### 4.5 Mettre à Jour les Priorités Manuellement

1. Dans la liste des patients, cliquez sur l'icône de crayon à côté du patient concerné
2. Dans la fenêtre qui s'ouvre, saisissez le nouveau score de priorité (entre 1 et 5)
3. Cliquez sur "Mettre à jour"
4. La file d'attente sera réorganisée en fonction de la nouvelle priorité

### 4.6 Mettre à Jour Toutes les Priorités (IA)

1. Cliquez sur le bouton "Mettre à jour Priorités (IA)" dans le menu de gauche
2. Le système ajustera automatiquement les priorités de tous les patients en fonction de leur temps d'attente
3. Une notification indiquera le nombre de patients dont la priorité a été modifiée

### 4.7 Rafraîchir la File d'Attente

- La file d'attente se rafraîchit automatiquement toutes les 30 secondes
- Vous pouvez également cliquer sur le bouton "Rafraîchir" en haut de la liste pour forcer une mise à jour

## 5. Comprendre les Priorités

### 5.1 Niveaux de Priorité Initiaux

- **Urgence Vitale (5)** : Situations mettant la vie en danger (arrêt cardiaque, hémorragie grave, etc.)
- **Très Urgent (4)** : Situations nécessitant une attention rapide (douleur thoracique, difficulté respiratoire, etc.)
- **Urgent (3)** : Situations sérieuses mais non critiques (fractures, infections, etc.)
- **Normal (2)** : Consultations standard (douleurs légères, rhume, etc.)
- **Non Urgent (1)** : Situations pouvant attendre (renouvellements, suivis de routine, etc.)

### 5.2 Ajustement Dynamique des Priorités

Le système augmente automatiquement la priorité des patients qui attendent depuis longtemps :
- Toutes les 15 minutes d'attente, le score de priorité augmente de 0.1
- Cette augmentation est plafonnée à +2.0 points au-dessus de la priorité initiale
- Cela permet d'éviter qu'un patient avec une priorité basse ne reste indéfiniment en attente

## 6. Dépannage

### 6.1 L'application ne démarre pas

- Vérifiez que vous avez Java 11 ou supérieur installé : `java -version`
- Assurez-vous que JavaFX est disponible dans votre installation Java
- Vérifiez que le port 8080 n'est pas déjà utilisé par une autre application

### 6.2 L'interface ne s'affiche pas correctement

- Redémarrez l'application
- Vérifiez que votre système prend en charge JavaFX
- Essayez de redimensionner la fenêtre

### 6.3 Les requêtes échouent

- Vérifiez que le serveur Spring Boot intégré est bien démarré
- Regardez les logs dans la console pour identifier d'éventuelles erreurs

## 7. Limitations Connues

- L'application fonctionne entièrement en mémoire, les données sont perdues à la fermeture
- La logique "IA" est basée sur des règles simples, pas sur un véritable apprentissage automatique
- L'interface est optimisée pour les écrans de bureau, pas pour les petits écrans
- Le nombre maximum de patients est limité par la mémoire disponible

## 8. Support

Pour toute question ou problème, veuillez contacter le support technique à l'adresse support@example.com.
