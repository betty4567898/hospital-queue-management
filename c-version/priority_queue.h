/********* priority_queue.h *********/
#ifndef PRIORITY_QUEUE_H
#define PRIORITY_QUEUE_H

#include "patient.h" // La file contient des pointeurs vers des Patients
#include <stddef.h> // Pour size_t
#include <stdbool.h> // Pour bool

// Structure opaque pour la file de priorité (implémentation cachée dans .c)
// Typiquement implémentée avec un tas binaire (max-heap dans ce cas)
typedef struct PriorityQueue PriorityQueue;

/**
 * @brief Crée une nouvelle file de priorité vide.
 *
 * @param initial_capacity Capacité initiale de la file.
 * @return Pointeur vers la nouvelle file de priorité, ou NULL en cas d'erreur.
 *         L'appelant doit libérer la mémoire avec pq_free().
 */
PriorityQueue* pq_create(size_t initial_capacity);

/**
 * @brief Libère la mémoire allouée pour la file de priorité.
 * @note Ne libère PAS la mémoire des patients eux-mêmes, seulement la structure de la file.
 *
 * @param pq Pointeur vers la file de priorité à libérer.
 */
void pq_free(PriorityQueue* pq);

/**
 * @brief Insère un patient dans la file de priorité.
 *
 * @param pq Pointeur vers la file de priorité.
 * @param patient Pointeur vers le patient à insérer.
 * @return true si l'insertion réussit, false sinon (ex: erreur d'allocation).
 */
bool pq_insert(PriorityQueue* pq, Patient* patient);

/**
 * @brief Extrait (retire) le patient ayant la plus haute priorité de la file.
 *
 * @param pq Pointeur vers la file de priorité.
 * @return Pointeur vers le patient le plus prioritaire, ou NULL si la file est vide.
 *         Le patient n'est plus dans la file après cet appel.
 */
Patient* pq_extract_max(PriorityQueue* pq);

/**
 * @brief Consulte le patient ayant la plus haute priorité sans le retirer de la file.
 *
 * @param pq Pointeur vers la file de priorité.
 * @return Pointeur vers le patient le plus prioritaire, ou NULL si la file est vide.
 */
Patient* pq_peek_max(const PriorityQueue* pq);

/**
 * @brief Vérifie si la file de priorité est vide.
 *
 * @param pq Pointeur vers la file de priorité.
 * @return true si la file est vide, false sinon.
 */
bool pq_is_empty(const PriorityQueue* pq);

/**
 * @brief Retourne le nombre d'éléments actuellement dans la file.
 *
 * @param pq Pointeur vers la file de priorité.
 * @return Le nombre de patients dans la file.
 */
size_t pq_get_size(const PriorityQueue* pq);

/**
 * @brief Met à jour la priorité d'un patient déjà présent dans la file.
 * @note Cette fonction est plus complexe à implémenter efficacement dans un tas binaire.
 *       Elle nécessite de trouver le patient dans le tas, de mettre à jour son score,
 *       puis de restaurer la propriété du tas (heapify up ou down).
 *       Une alternative pourrait être de retirer puis réinsérer, mais moins efficace.
 *       Pour cette version, on pourrait nécessiter l'ID du patient.
 *
 * @param pq Pointeur vers la file de priorité.
 * @param patient_id ID du patient dont la priorité doit être mise à jour.
 * @param new_priority_score Nouveau score de priorité pour ce patient.
 * @return true si la mise à jour est effectuée, false si le patient n'est pas trouvé ou en cas d'erreur.
 */
bool pq_update_priority(PriorityQueue* pq, int patient_id, double new_priority_score);

/**
 * @brief (Optionnel) Affiche le contenu de la file (pour le débogage).
 *        Peut nécessiter une fonction pour obtenir tous les éléments sans les extraire.
 *
 * @param pq Pointeur vers la file de priorité.
 */
void pq_print_debug(const PriorityQueue* pq);


#endif // PRIORITY_QUEUE_H

