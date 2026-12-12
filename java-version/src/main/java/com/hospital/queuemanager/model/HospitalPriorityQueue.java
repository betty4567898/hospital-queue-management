package com.hospital.queuemanager.model;

import java.util.Comparator;
import java.util.PriorityQueue;
import java.util.ArrayList;
import java.util.List;
import java.util.NoSuchElementException;

/**
 * Classe implémentant une file de priorité pour les patients.
 * Utilise la structure PriorityQueue de Java avec un comparateur personnalisé
 * pour trier les patients selon leur score de priorité et leur temps d'attente.
 */
public class HospitalPriorityQueue {
    
    // File de priorité Java standard avec un comparateur personnalisé
    private final PriorityQueue<Patient> queue;
    
    /**
     * Constructeur initialisant la file de priorité avec un comparateur personnalisé.
     * Les patients sont triés d'abord par score de priorité (décroissant),
     * puis par temps d'arrivée (croissant) en cas d'égalité.
     */
    public HospitalPriorityQueue() {
        // Comparateur qui trie d'abord par score de priorité (décroissant)
        // puis par temps d'arrivée (croissant) en cas d'égalité
        Comparator<Patient> patientComparator = (p1, p2) -> {
            // Comparer les scores de priorité (ordre décroissant)
            int priorityComparison = Double.compare(p2.getCurrentPriorityScore(), p1.getCurrentPriorityScore());
            if (priorityComparison != 0) {
                return priorityComparison;
            }
            // En cas d'égalité, comparer les temps d'arrivée (ordre croissant)
            return p1.getArrivalTime().compareTo(p2.getArrivalTime());
        };
        
        this.queue = new PriorityQueue<>(patientComparator);
    }
    
    /**
     * Ajoute un patient à la file de priorité.
     * 
     * @param patient Le patient à ajouter
     * @return true si l'ajout a réussi
     */
    public boolean add(Patient patient) {
        if (patient == null) {
            return false;
        }
        return queue.offer(patient);
    }
    
    /**
     * Retire et renvoie le patient ayant la plus haute priorité.
     * 
     * @return Le patient le plus prioritaire
     * @throws NoSuchElementException si la file est vide
     */
    public Patient poll() {
        if (queue.isEmpty()) {
            throw new NoSuchElementException("La file d'attente est vide");
        }
        return queue.poll();
    }
    
    /**
     * Consulte le patient ayant la plus haute priorité sans le retirer.
     * 
     * @return Le patient le plus prioritaire
     * @throws NoSuchElementException si la file est vide
     */
    public Patient peek() {
        if (queue.isEmpty()) {
            throw new NoSuchElementException("La file d'attente est vide");
        }
        return queue.peek();
    }
    
    /**
     * Vérifie si la file est vide.
     * 
     * @return true si la file est vide
     */
    public boolean isEmpty() {
        return queue.isEmpty();
    }
    
    /**
     * Renvoie le nombre de patients dans la file.
     * 
     * @return Nombre de patients
     */
    public int size() {
        return queue.size();
    }
    
    /**
     * Renvoie une liste de tous les patients dans la file, triés par priorité.
     * Cette méthode est inefficace car elle nécessite de vider et remplir la file,
     * mais elle est utile pour l'affichage.
     * 
     * @return Liste des patients triés par priorité
     */
    public List<Patient> getAllPatientsSorted() {
        List<Patient> sortedPatients = new ArrayList<>();
        
        // Créer une copie temporaire de la file
        PriorityQueue<Patient> tempQueue = new PriorityQueue<>(queue);
        
        // Extraire tous les patients dans l'ordre de priorité
        while (!tempQueue.isEmpty()) {
            sortedPatients.add(tempQueue.poll());
        }
        
        return sortedPatients;
    }
    
    /**
     * Met à jour la priorité d'un patient spécifique.
     * Cette méthode est inefficace car elle nécessite de retirer et réinsérer le patient,
     * mais c'est la façon la plus simple avec PriorityQueue standard de Java.
     * 
     * @param patientId ID du patient à mettre à jour
     * @param newScore Nouveau score de priorité
     * @return true si la mise à jour a réussi
     */
    public boolean updatePriority(int patientId, double newScore) {
        // Trouver et retirer le patient
        Patient patientToUpdate = null;
        List<Patient> otherPatients = new ArrayList<>();
        
        while (!queue.isEmpty()) {
            Patient p = queue.poll();
            if (p.getId() == patientId) {
                patientToUpdate = p;
            } else {
                otherPatients.add(p);
            }
        }
        
        // Si patient trouvé, mettre à jour son score et le réinsérer
        if (patientToUpdate != null) {
            patientToUpdate.setCurrentPriorityScore(newScore);
            queue.offer(patientToUpdate);
            
            // Réinsérer les autres patients
            for (Patient p : otherPatients) {
                queue.offer(p);
            }
            return true;
        } else {
            // Patient non trouvé, réinsérer tous les autres patients
            for (Patient p : otherPatients) {
                queue.offer(p);
            }
            return false;
        }
    }
    
    /**
     * Trouve un patient par son ID sans le retirer de la file.
     * Cette méthode est inefficace car elle nécessite de vider et remplir la file,
     * mais c'est la façon la plus simple avec PriorityQueue standard de Java.
     * 
     * @param patientId ID du patient à trouver
     * @return Le patient trouvé, ou null si non trouvé
     */
    public Patient findPatientById(int patientId) {
        Patient foundPatient = null;
        List<Patient> allPatients = new ArrayList<>();
        
        // Vider la file et chercher le patient
        while (!queue.isEmpty()) {
            Patient p = queue.poll();
            if (p.getId() == patientId) {
                foundPatient = p;
            }
            allPatients.add(p);
        }
        
        // Réinsérer tous les patients
        for (Patient p : allPatients) {
            queue.offer(p);
        }
        
        return foundPatient;
    }
    
    /**
     * Supprime tous les patients de la file.
     */
    public void clear() {
        queue.clear();
    }
}
