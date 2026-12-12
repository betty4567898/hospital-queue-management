package com.hospital.queuemanager.service;

import com.hospital.queuemanager.model.HospitalPriorityQueue;
import com.hospital.queuemanager.model.Patient;
import com.hospital.queuemanager.model.PatientStatus;

import org.springframework.beans.factory.annotation.Autowired;
import org.springframework.stereotype.Service;

import java.util.List;
import java.util.NoSuchElementException;

/**
 * Service responsable de la gestion de la file d'attente des patients.
 * Coordonne les opérations sur la file de priorité et l'ajustement des priorités.
 */
@Service
public class QueueService {

    private final HospitalPriorityQueue priorityQueue;
    private final AIService aiService;
    
    // Compteur pour générer des IDs uniques pour les patients
    private int nextPatientId = 1;

    /**
     * Constructeur avec injection des dépendances Spring.
     * 
     * @param aiService Service IA pour l'ajustement des priorités
     */
    @Autowired
    public QueueService(AIService aiService) {
        this.priorityQueue = new HospitalPriorityQueue();
        this.aiService = aiService;
    }

    /**
     * Crée un nouveau patient et l'ajoute à la file d'attente.
     * 
     * @param name Nom du patient
     * @param reason Motif de la visite
     * @return Le patient créé et ajouté
     */
    public Patient addPatient(String name, String reason) {
        // Créer un nouveau patient avec un ID unique
        Patient patient = new Patient(nextPatientId++, name, reason);
        
        // Assigner la priorité initiale via le service IA
        aiService.assignInitialPriority(patient);
        
        // Ajouter à la file de priorité
        priorityQueue.add(patient);
        
        return patient;
    }

    /**
     * Appelle le patient suivant (le plus prioritaire) de la file d'attente.
     * 
     * @return Le patient appelé
     * @throws NoSuchElementException si la file est vide
     */
    public Patient callNextPatient() {
        if (priorityQueue.isEmpty()) {
            throw new NoSuchElementException("La file d'attente est vide");
        }
        
        // Extraire le patient le plus prioritaire
        Patient nextPatient = priorityQueue.poll();
        
        // Mettre à jour son statut
        nextPatient.setStatus(PatientStatus.IN_SERVICE);
        
        return nextPatient;
    }

    /**
     * Consulte le patient suivant sans le retirer de la file.
     * 
     * @return Le patient le plus prioritaire
     * @throws NoSuchElementException si la file est vide
     */
    public Patient peekNextPatient() {
        return priorityQueue.peek();
    }

    /**
     * Obtient la liste de tous les patients en attente, triés par priorité.
     * 
     * @return Liste des patients en attente
     */
    public List<Patient> getAllWaitingPatients() {
        return priorityQueue.getAllPatientsSorted();
    }

    /**
     * Met à jour manuellement la priorité d'un patient spécifique.
     * 
     * @param patientId ID du patient à mettre à jour
     * @param newScore Nouveau score de priorité
     * @return true si la mise à jour a réussi
     */
    public boolean updatePatientPriority(int patientId, double newScore) {
        return priorityQueue.updatePriority(patientId, newScore);
    }

    /**
     * Déclenche la mise à jour dynamique des priorités pour tous les patients en attente.
     * Utilise la logique "IA" du AIService.
     * 
     * @return Nombre de patients dont la priorité a été modifiée
     */
    public int updateAllPriorities() {
        int updatedCount = 0;
        
        // Extraire tous les patients
        List<Patient> allPatients = priorityQueue.getAllPatientsSorted();
        
        // Vider la file
        priorityQueue.clear();
        
        // Mettre à jour chaque patient et le réinsérer
        for (Patient patient : allPatients) {
            if (aiService.updatePatientPriority(patient)) {
                updatedCount++;
            }
            priorityQueue.add(patient);
        }
        
        return updatedCount;
    }

    /**
     * Trouve un patient par son ID.
     * 
     * @param patientId ID du patient à trouver
     * @return Le patient trouvé, ou null si non trouvé
     */
    public Patient findPatientById(int patientId) {
        return priorityQueue.findPatientById(patientId);
    }

    /**
     * Obtient le nombre de patients actuellement en attente.
     * 
     * @return Nombre de patients en attente
     */
    public int getQueueSize() {
        return priorityQueue.size();
    }
}
