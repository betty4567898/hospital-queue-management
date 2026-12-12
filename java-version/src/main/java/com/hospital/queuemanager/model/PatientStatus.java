package com.hospital.queuemanager.model;

/**
 * Énumération des statuts possibles pour un patient dans le système.
 */
public enum PatientStatus {
    WAITING("En attente"),
    IN_SERVICE("En service"),
    DONE("Terminé");

    private final String displayName;

    /**
     * Constructeur pour un statut de patient.
     * 
     * @param displayName Nom d'affichage pour l'interface utilisateur
     */
    PatientStatus(String displayName) {
        this.displayName = displayName;
    }

    /**
     * Obtient le nom d'affichage du statut.
     * 
     * @return Nom d'affichage
     */
    public String getDisplayName() {
        return displayName;
    }
}
