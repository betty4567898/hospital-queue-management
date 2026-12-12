/********* patient.h *********/
#ifndef PATIENT_H
#define PATIENT_H

#include <time.h> // Pour time_t

// Niveaux de priorité initiaux (exemple)
#define PRIORITY_LEVEL_URGENT_VITAL 5
#define PRIORITY_LEVEL_VERY_URGENT 4
#define PRIORITY_LEVEL_URGENT 3
#define PRIORITY_LEVEL_NORMAL 2
#define PRIORITY_LEVEL_NON_URGENT 1

// Statut possible du patient
typedef enum {
    WAITING,
    IN_SERVICE,
    DONE
} PatientStatus;

// Structure pour représenter un patient
typedef struct {
    int id;                      // Identifiant unique (pourrait être généré)
    char name[100];              // Nom du patient
    time_t arrival_time;         // Heure d'arrivée système
    char reason[256];            // Motif de la visite / Symptômes
    int initial_priority_level;  // Niveau de priorité assigné au triage
    double current_priority_score; // Score utilisé par la file (peut être ajusté dynamiquement)
    PatientStatus status;        // Statut actuel du patient
    // Ajoutez d'autres champs si nécessaire (ex: temps de début de service)
} Patient;

/**
 * @brief Crée un nouveau patient.
 *
 * @param id Identifiant unique.
 * @param name Nom du patient.
 * @param reason Motif de la visite.
 * @param initial_priority Niveau de priorité initial.
 * @return Pointeur vers le nouveau patient alloué, ou NULL en cas d'erreur.
 *         L'heure d'arrivée et le score de priorité initial sont définis ici.
 *         L'appelant doit libérer la mémoire avec patient_free().
 */
Patient* patient_create(int id, const char* name, const char* reason, int initial_priority);

/**
 * @brief Libère la mémoire allouée pour un patient.
 *
 * @param patient Pointeur vers le patient à libérer.
 */
void patient_free(Patient* patient);

/**
 * @brief Affiche les informations d'un patient.
 *
 * @param patient Pointeur vers le patient à afficher.
 */
void patient_print(const Patient* patient);

/**
 * @brief Met à jour le score de priorité d'un patient.
 *
 * @param patient Pointeur vers le patient.
 * @param new_score Nouveau score de priorité.
 */
void patient_update_priority_score(Patient* patient, double new_score);

/**
 * @brief Met à jour le statut d'un patient.
 *
 * @param patient Pointeur vers le patient.
 * @param new_status Nouveau statut.
 */
void patient_update_status(Patient* patient, PatientStatus new_status);


#endif // PATIENT_H

