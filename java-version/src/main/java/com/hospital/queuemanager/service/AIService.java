package com.hospital.queuemanager.service;

import com.hospital.queuemanager.model.Patient;
import com.hospital.queuemanager.model.PatientStatus;
import com.hospital.queuemanager.model.PriorityLevel;

import org.springframework.stereotype.Service;

/**
 * Service responsable de la logique "IA" pour l'ajustement dynamique des priorités
 * des patients en fonction de divers facteurs comme le temps d'attente.
 */
@Service
public class AIService {

    // Constantes pour l'ajustement des priorités
    private static final int WAITING_TIME_THRESHOLD_MINUTES = 15; // Seuil de temps d'attente en minutes
    private static final double PRIORITY_BOOST_FACTOR = 0.1; // Facteur d'augmentation de la priorité
    private static final double MAX_WAITING_TIME_BOOST = 2.0; // Limite maximale de boost par temps d'attente

    /**
     * Calcule le score de priorité initial pour un nouveau patient
     * en fonction de son niveau de priorité initial.
     * 
     * @param patient Le patient pour lequel calculer le score initial
     */
    public void assignInitialPriority(Patient patient) {
        if (patient == null) {
            return;
        }

        // Déterminer le niveau de priorité initial en fonction du motif
        PriorityLevel level = determinePriorityLevelFromReason(patient.getReason());
        patient.setInitialPriorityLevel(level);
        
        // Le score initial est basé sur le niveau de priorité
        patient.setCurrentPriorityScore(level.getValue());
    }

    /**
     * Détermine le niveau de priorité initial en fonction du motif de visite.
     * Utilise une logique simple basée sur des mots-clés.
     * 
     * @param reason Motif de la visite
     * @return Niveau de priorité déterminé
     */
    private PriorityLevel determinePriorityLevelFromReason(String reason) {
        if (reason == null || reason.isEmpty()) {
            return PriorityLevel.NORMAL; // Valeur par défaut
        }

        String lowerReason = reason.toLowerCase();

        // Mots-clés pour les urgences vitales
        if (lowerReason.contains("arrêt cardiaque") || 
            lowerReason.contains("arret cardiaque") ||
            lowerReason.contains("hémorragie") || 
            lowerReason.contains("hemorragie") ||
            lowerReason.contains("inconscient") || 
            lowerReason.contains("trauma majeur") ||
            lowerReason.contains("choc") || 
            lowerReason.contains("anaphylaxie")) {
            return PriorityLevel.URGENT_VITAL;
        }

        // Mots-clés pour les cas très urgents
        if (lowerReason.contains("douleur thoracique") || 
            lowerReason.contains("difficulté respiratoire") || 
            lowerReason.contains("difficulte respiratoire") ||
            lowerReason.contains("fracture ouverte") || 
            lowerReason.contains("brûlure grave") ||
            lowerReason.contains("brulure grave") ||
            lowerReason.contains("avc") || 
            lowerReason.contains("accident vasculaire")) {
            return PriorityLevel.VERY_URGENT;
        }

        // Mots-clés pour les cas urgents
        if (lowerReason.contains("fièvre élevée") || 
            lowerReason.contains("fievre elevee") ||
            lowerReason.contains("infection") || 
            lowerReason.contains("fracture") ||
            lowerReason.contains("plaie") || 
            lowerReason.contains("douleur abdominale") ||
            lowerReason.contains("migraine")) {
            return PriorityLevel.URGENT;
        }

        // Mots-clés pour les cas normaux
        if (lowerReason.contains("consultation") || 
            lowerReason.contains("suivi") ||
            lowerReason.contains("renouvellement") || 
            lowerReason.contains("douleur légère") ||
            lowerReason.contains("douleur legere") ||
            lowerReason.contains("rhume") || 
            lowerReason.contains("grippe")) {
            return PriorityLevel.NORMAL;
        }

        // Par défaut, cas non urgent
        return PriorityLevel.NON_URGENT;
    }

    /**
     * Met à jour dynamiquement le score de priorité d'un patient
     * en fonction de son temps d'attente et d'autres facteurs.
     * 
     * @param patient Le patient à mettre à jour
     * @return true si le score a été modifié, false sinon
     */
    public boolean updatePatientPriority(Patient patient) {
        if (patient == null || patient.getStatus() != PatientStatus.WAITING) {
            return false;
        }

        double oldScore = patient.getCurrentPriorityScore();
        double newScore = calculateDynamicPriorityScore(patient);

        // Mettre à jour le score seulement s'il a changé
        if (Math.abs(newScore - oldScore) > 0.001) {
            patient.setCurrentPriorityScore(newScore);
            return true;
        }
        return false;
    }

    /**
     * Calcule le score de priorité dynamique pour un patient
     * en tenant compte de son niveau initial et du temps d'attente.
     * 
     * @param patient Le patient pour lequel calculer le score
     * @return Le nouveau score de priorité
     */
    private double calculateDynamicPriorityScore(Patient patient) {
        // Score de base = niveau de priorité initial
        double baseScore = patient.getInitialPriorityLevel().getValue();
        
        // Calculer le boost basé sur le temps d'attente
        long waitingTimeMinutes = patient.getWaitingTimeInMinutes();
        int thresholdsPassed = (int) (waitingTimeMinutes / WAITING_TIME_THRESHOLD_MINUTES);
        double waitingTimeBoost = Math.min(thresholdsPassed * PRIORITY_BOOST_FACTOR, MAX_WAITING_TIME_BOOST);
        
        // Facteurs supplémentaires potentiels (à développer selon les besoins)
        // - Âge du patient (enfants, personnes âgées)
        // - Type de service demandé
        // - Historique médical
        
        // Score final = score de base + boost de temps d'attente + autres facteurs
        return baseScore + waitingTimeBoost;
    }
}
