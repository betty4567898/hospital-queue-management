/********* cli_interface.h *********/
#ifndef CLI_INTERFACE_H
#define CLI_INTERFACE_H

#include "priority_queue.h" // Pour afficher la file
#include "patient.h"      // Pour obtenir les détails du patient
#include <stdbool.h>

// Structure pour contenir les informations saisies par l'utilisateur pour un nouveau patient
typedef struct {
    char name[100];
    char reason[256];
    // La priorité initiale sera déterminée par la logique métier (queue_logic)
} NewPatientInfo;

/**
 * @brief Affiche le menu principal des options à l'utilisateur.
 */
void cli_display_main_menu(void);

/**
 * @brief Lit et valide le choix de l'utilisateur dans le menu principal.
 *
 * @return Le numéro de l'option choisie (1-5), ou 0 en cas d'entrée invalide.
 */
int cli_get_user_choice(void);

/**
 * @brief Demande à l'utilisateur les informations pour un nouveau patient.
 *
 * @param info Pointeur vers une structure NewPatientInfo qui sera remplie.
 * @return true si les informations ont été saisies correctement, false si l'utilisateur annule ou en cas d'erreur.
 */
bool cli_get_new_patient_info(NewPatientInfo* info);

/**
 * @brief Affiche l'état actuel de la file d'attente à l'utilisateur.
 *
 * @param pq Pointeur vers la file de priorité à afficher.
 */
void cli_display_queue(const PriorityQueue* pq);

/**
 * @brief Affiche les détails d'un patient appelé.
 *
 * @param patient Pointeur vers le patient appelé.
 */
void cli_display_called_patient(const Patient* patient);

/**
 * @brief Affiche un message d'information à l'utilisateur.
 *
 * @param message Chaîne de caractères du message.
 */
void cli_display_message(const char* message);

/**
 * @brief Affiche un message d'erreur à l'utilisateur.
 *
 * @param error_message Chaîne de caractères du message d'erreur.
 */
void cli_display_error(const char* error_message);

/**
 * @brief Demande à l'utilisateur l'ID d'un patient pour une action spécifique (ex: mise à jour manuelle).
 *
 * @return L'ID entré par l'utilisateur, ou -1 si l'entrée est invalide ou annulée.
 */
int cli_get_patient_id_for_update(void);

/**
 * @brief Demande à l'utilisateur le nouveau score de priorité pour une mise à jour manuelle.
 *
 * @return Le score entré par l'utilisateur, ou une valeur négative (ex: -1.0) si l'entrée est invalide.
 */
double cli_get_new_priority_score(void);


#endif // CLI_INTERFACE_H

