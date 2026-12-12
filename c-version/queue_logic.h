/********* queue_logic.h *********/
#ifndef QUEUE_LOGIC_H
#define QUEUE_LOGIC_H

#include "patient.h"
#include "priority_queue.h"
#include <time.h> // Pour time_t

/**
 * @brief Calcule et assigne le score de priorité initial pour un nouveau patient.
 *        Cette fonction encapsule la logique de "triage" initial.
 *
 * @param patient Pointeur vers le patient nouvellement créé.
 *                La fonction modifiera patient->initial_priority_level et
 *                patient->current_priority_score.
 */
void ql_assign_initial_priority(Patient* patient);

/**
 * @brief Évalue la file d'attente et met à jour dynamiquement les priorités si nécessaire.
 *        C'est ici que la logique "IA" (basée sur règles) intervient.
 *        Par exemple, augmenter la priorité si le temps d'attente dépasse un seuil.
 *
 * @param pq Pointeur vers la file de priorité.
 *           La fonction peut appeler pq_update_priority pour modifier la file.
 * @return true si des mises à jour ont été effectuées, false sinon.
 */
bool ql_update_dynamic_priorities(PriorityQueue* pq);


#endif // QUEUE_LOGIC_H

