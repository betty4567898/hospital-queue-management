/********* queue_logic.c *********/
#include "queue_logic.h"
#include "patient.h" // Pour les constantes PRIORITY_LEVEL_*
#include "priority_queue.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h> // Pour floor()
#include <ctype.h> // Pour tolower()

// --- Fonctions d'aide internes (static) ---

// Fonction pour convertir une chaîne en minuscules (simplifie la recherche de mots-clés)
static void str_tolower(char *dest, const char *src, size_t n) {
    if (n == 0) return;
    size_t i = 0;
    while (i < n - 1 && src[i] != '\0') {
        dest[i] = tolower((unsigned char)src[i]);
        i++;
    }
    dest[i] = '\0';
}

// --- Implémentation des fonctions publiques ---

void ql_assign_initial_priority(Patient* patient) {
    if (!patient) return;

    int level = PRIORITY_LEVEL_NON_URGENT; // Niveau par défaut
    char lower_reason[sizeof(patient->reason)];
    str_tolower(lower_reason, patient->reason, sizeof(lower_reason));

    // Logique de triage très simpliste basée sur des mots-clés
    if (strstr(lower_reason, "vital") || strstr(lower_reason, "cardiaque") || strstr(lower_reason, "trauma majeur")) {
        level = PRIORITY_LEVEL_URGENT_VITAL;
    } else if (strstr(lower_reason, "thoracique") || strstr(lower_reason, "respiratoire") || strstr(lower_reason, "fracture ouverte")) {
        level = PRIORITY_LEVEL_VERY_URGENT;
    } else if (strstr(lower_reason, "fièvre") || strstr(lower_reason, "infection") || strstr(lower_reason, "fracture simple")) {
        level = PRIORITY_LEVEL_URGENT;
    } else if (strstr(lower_reason, "consultation") || strstr(lower_reason, "suivi") || strstr(lower_reason, "renouvellement")) {
        level = PRIORITY_LEVEL_NORMAL;
    }
    // Sinon, reste NON_URGENT

    patient->initial_priority_level = level;
    // Le score initial est basé sur le niveau
    patient->current_priority_score = (double)level;
}

// Constantes pour la mise à jour dynamique
#define WAITING_TIME_THRESHOLD_MINUTES 15 // Augmenter la priorité toutes les 15 minutes
#define PRIORITY_BOOST_FACTOR 0.1       // Augmentation du score à chaque seuil dépassé

bool ql_update_dynamic_priorities(PriorityQueue* pq) {
    if (!pq || pq_is_empty(pq)) {
        return false; // Rien à faire
    }

    bool updated = false;
    time_t current_time = time(NULL);
    size_t original_size = pq_get_size(pq);

    // 1. Extraire tous les patients et les stocker temporairement
    //    (Inefficace, mais respecte l'interface opaque de PriorityQueue)
    Patient** temp_storage = malloc(original_size * sizeof(Patient*));
    if (!temp_storage) {
        perror("Erreur malloc pour stockage temporaire dans ql_update_dynamic_priorities");
        return false; // Impossible de continuer
    }

    for (size_t i = 0; i < original_size; ++i) {
        temp_storage[i] = pq_extract_max(pq); // Vide la file originale
        if (!temp_storage[i]) {
             // Cela ne devrait pas arriver si original_size était correct
             fprintf(stderr, "Erreur: Incohérence de taille lors de l'extraction dans ql_update_dynamic_priorities\n");
             // Libérer ce qui a été alloué et tenter de réinsérer ce qui a été extrait
             for(size_t j = 0; j < i; ++j) pq_insert(pq, temp_storage[j]);
             free(temp_storage);
             return false;
        }
    }

    // 2. Itérer sur les patients extraits, calculer et mettre à jour les scores
    for (size_t i = 0; i < original_size; ++i) {
        Patient* p = temp_storage[i];
        if (p->status == WAITING) { // Ne mettre à jour que les patients en attente
            double waiting_time_seconds = difftime(current_time, p->arrival_time);
            if (waiting_time_seconds < 0) waiting_time_seconds = 0; // Éviter les temps négatifs

            double waiting_time_minutes = waiting_time_seconds / 60.0;

            // Calculer le nombre de seuils de 15 minutes dépassés
            int thresholds_passed = floor(waiting_time_minutes / WAITING_TIME_THRESHOLD_MINUTES);

            // Calculer le nouveau score potentiel
            // Le score augmente par paliers toutes les X minutes
            double potential_new_score = (double)p->initial_priority_level + (thresholds_passed * PRIORITY_BOOST_FACTOR);

            // Mettre à jour si le score a changé
            // Utiliser une petite tolérance pour les comparaisons de flottants
            if (fabs(potential_new_score - p->current_priority_score) > 1e-6) {
                //printf("DEBUG: Mise à jour Patient ID %d: Temps attente %.0f min, Score %.2f -> %.2f\n",
                //       p->id, waiting_time_minutes, p->current_priority_score, potential_new_score);
                patient_update_priority_score(p, potential_new_score);
                updated = true;
            }
        }
    }

    // 3. Réinsérer tous les patients dans la file de priorité
    bool reinsert_ok = true;
    for (size_t i = 0; i < original_size; ++i) {
        if (!pq_insert(pq, temp_storage[i])) {
            fprintf(stderr, "Erreur: Échec de la réinsertion du patient ID %d après mise à jour.\n", temp_storage[i]->id);
            // Que faire ici ? Le patient est perdu pour la file...
            // Pourrait essayer de le remettre dans temp_storage et le libérer plus tard ?
            // Pour l'instant, on signale juste l'erreur.
            reinsert_ok = false;
            // Important: Ne pas libérer le patient ici, car il appartient toujours logiquement
            // au système principal qui gère la mémoire des patients.
        }
    }

    // 4. Libérer le stockage temporaire
    free(temp_storage);

    return updated && reinsert_ok;
}

