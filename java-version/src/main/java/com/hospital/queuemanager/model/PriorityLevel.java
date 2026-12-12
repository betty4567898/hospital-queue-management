package com.hospital.queuemanager.model;

/**
 * Énumération des niveaux de priorité pour les patients.
 * Chaque niveau a une valeur numérique associée qui sera utilisée
 * pour le calcul du score de priorité.
 */
public enum PriorityLevel {
    URGENT_VITAL(5, "Urgence Vitale"),
    VERY_URGENT(4, "Très Urgent"),
    URGENT(3, "Urgent"),
    NORMAL(2, "Normal"),
    NON_URGENT(1, "Non Urgent");

    private final int value;
    private final String displayName;

    /**
     * Constructeur pour un niveau de priorité.
     * 
     * @param value Valeur numérique associée au niveau de priorité
     * @param displayName Nom d'affichage pour l'interface utilisateur
     */
    PriorityLevel(int value, String displayName) {
        this.value = value;
        this.displayName = displayName;
    }

    /**
     * Obtient la valeur numérique du niveau de priorité.
     * 
     * @return Valeur numérique
     */
    public int getValue() {
        return value;
    }

    /**
     * Obtient le nom d'affichage du niveau de priorité.
     * 
     * @return Nom d'affichage
     */
    public String getDisplayName() {
        return displayName;
    }

    /**
     * Trouve un niveau de priorité à partir de sa valeur numérique.
     * 
     * @param value Valeur numérique à rechercher
     * @return Niveau de priorité correspondant, ou NON_URGENT si non trouvé
     */
    public static PriorityLevel fromValue(int value) {
        for (PriorityLevel level : PriorityLevel.values()) {
            if (level.getValue() == value) {
                return level;
            }
        }
        return NON_URGENT; // Valeur par défaut
    }
}
