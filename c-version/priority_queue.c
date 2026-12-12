/********* priority_queue.c *********/
#include "priority_queue.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h> // Pour memcpy si besoin de redimensionner
#include <stdbool.h>

// Structure interne de la file de priorité (Tas Binaire Max)
struct PriorityQueue {
    Patient** heap_array; // Tableau de pointeurs vers les patients
    size_t capacity;      // Capacité actuelle du tableau
    size_t size;          // Nombre d'éléments actuellement dans le tas
};

// --- Fonctions d'aide internes (static) ---

/**
 * @brief Compare deux patients pour la file de priorité.
 *        Priorité plus élevée signifie "plus grand".
 *        En cas d'égalité de priorité, le patient arrivé plus tôt est prioritaire.
 * @param p1 Patient 1
 * @param p2 Patient 2
 * @return > 0 si p1 > p2, < 0 si p1 < p2, 0 si égaux (ne devrait pas arriver avec time_t)
 */
static int compare_patients(const Patient* p1, const Patient* p2) {
    if (p1->current_priority_score > p2->current_priority_score) {
        return 1;
    } else if (p1->current_priority_score < p2->current_priority_score) {
        return -1;
    } else {
        // Égalité de score : priorité à celui arrivé plus tôt (temps inférieur)
        if (p1->arrival_time < p2->arrival_time) {
            return 1; // p1 est arrivé avant, donc plus prioritaire
        } else if (p1->arrival_time > p2->arrival_time) {
            return -1; // p2 est arrivé avant
        } else {
            return 0; // Arrivés exactement au même moment (très improbable)
        }
    }
}

/**
 * @brief Échange deux pointeurs de patients dans le tableau du tas.
 */
static void swap(Patient** a, Patient** b) {
    Patient* temp = *a;
    *a = *b;
    *b = temp;
}

/**
 * @brief Fait "remonter" un élément dans le tas pour maintenir la propriété du tas max.
 * @param pq Pointeur vers la file.
 * @param index Index de l'élément à faire remonter.
 */
static void heapify_up(PriorityQueue* pq, size_t index) {
    if (index == 0) return; // Racine atteinte
    size_t parent_index = (index - 1) / 2;

    // Si l'élément courant est plus prioritaire que son parent
    if (compare_patients(pq->heap_array[index], pq->heap_array[parent_index]) > 0) {
        swap(&pq->heap_array[index], &pq->heap_array[parent_index]);
        heapify_up(pq, parent_index); // Appel récursif sur le parent
    }
}

/**
 * @brief Fait "descendre" un élément dans le tas pour maintenir la propriété du tas max.
 * @param pq Pointeur vers la file.
 * @param index Index de l'élément à faire descendre.
 */
static void heapify_down(PriorityQueue* pq, size_t index) {
    size_t left_child_index = 2 * index + 1;
    size_t right_child_index = 2 * index + 2;
    size_t largest_index = index; // Index de l'élément le plus prioritaire (parent ou enfants)

    // Vérifier si l'enfant gauche existe et est plus prioritaire que le parent actuel
    if (left_child_index < pq->size && compare_patients(pq->heap_array[left_child_index], pq->heap_array[largest_index]) > 0) {
        largest_index = left_child_index;
    }

    // Vérifier si l'enfant droit existe et est plus prioritaire que le plus prioritaire trouvé jusqu'ici
    if (right_child_index < pq->size && compare_patients(pq->heap_array[right_child_index], pq->heap_array[largest_index]) > 0) {
        largest_index = right_child_index;
    }

    // Si le plus prioritaire n'est pas le parent actuel, échanger et continuer la descente
    if (largest_index != index) {
        swap(&pq->heap_array[index], &pq->heap_array[largest_index]);
        heapify_down(pq, largest_index); // Appel récursif sur l'index échangé
    }
}

/**
 * @brief Redimensionne le tableau du tas si nécessaire.
 * @param pq Pointeur vers la file.
 * @return true si le redimensionnement réussit ou n'est pas nécessaire, false en cas d'erreur d'allocation.
 */
static bool ensure_capacity(PriorityQueue* pq) {
    if (pq->size >= pq->capacity) {
        size_t new_capacity = pq->capacity * 2;
        if (new_capacity == 0) new_capacity = 10; // Cas initial si capacity était 0
        Patient** new_heap_array = realloc(pq->heap_array, new_capacity * sizeof(Patient*));
        if (!new_heap_array) {
            perror("Erreur realloc PriorityQueue");
            return false;
        }
        pq->heap_array = new_heap_array;
        pq->capacity = new_capacity;
    }
    return true;
}

// --- Implémentation des fonctions publiques ---

PriorityQueue* pq_create(size_t initial_capacity) {
    PriorityQueue* pq = malloc(sizeof(PriorityQueue));
    if (!pq) {
        perror("Erreur malloc PriorityQueue");
        return NULL;
    }

    // Allouer le tableau initial pour les pointeurs de patients
    pq->heap_array = malloc(initial_capacity * sizeof(Patient*));
    if (!pq->heap_array && initial_capacity > 0) {
        perror("Erreur malloc heap_array");
        free(pq);
        return NULL;
    }
    if (initial_capacity == 0) {
         pq->heap_array = NULL; // Gérer le cas où la capacité initiale est 0
    }

    pq->capacity = initial_capacity;
    pq->size = 0;
    return pq;
}

void pq_free(PriorityQueue* pq) {
    if (!pq) return;
    // Important : Ne libère que le tableau et la structure PQ,
    // PAS les patients eux-mêmes. La gestion de la mémoire des patients
    // est externe à la file de priorité.
    free(pq->heap_array);
    free(pq);
}

bool pq_insert(PriorityQueue* pq, Patient* patient) {
    if (!pq || !patient) return false;

    // Vérifier et augmenter la capacité si nécessaire
    if (!ensure_capacity(pq)) {
        return false;
    }

    // Ajouter le patient à la fin du tableau
    pq->heap_array[pq->size] = patient;
    pq->size++;

    // Faire remonter le nouvel élément pour maintenir la propriété du tas
    heapify_up(pq, pq->size - 1);

    return true;
}

Patient* pq_extract_max(PriorityQueue* pq) {
    if (!pq || pq->size == 0) {
        return NULL; // File vide
    }

    // Le patient le plus prioritaire est à la racine (index 0)
    Patient* max_patient = pq->heap_array[0];

    // Remplacer la racine par le dernier élément
    pq->heap_array[0] = pq->heap_array[pq->size - 1];
    pq->size--;

    // Restaurer la propriété du tas en faisant descendre le nouvel élément racine
    if (pq->size > 0) { // S'il reste des éléments
        heapify_down(pq, 0);
    }

    // Optionnel : Réduire la capacité si la taille devient très petite
    // (à implémenter si nécessaire pour économiser la mémoire)

    return max_patient;
}

Patient* pq_peek_max(const PriorityQueue* pq) {
    if (!pq || pq->size == 0) {
        return NULL;
    }
    return pq->heap_array[0]; // La racine contient le max
}

bool pq_is_empty(const PriorityQueue* pq) {
    return (!pq || pq->size == 0);
}

size_t pq_get_size(const PriorityQueue* pq) {
    return pq ? pq->size : 0;
}

/**
 * @brief Trouve l'index d'un patient dans le tas par son ID.
 * @note Parcours linéaire, O(n). Nécessaire pour pq_update_priority.
 * @param pq La file.
 * @param patient_id L'ID à chercher.
 * @return L'index si trouvé, -1 sinon.
 */
static int find_patient_index(const PriorityQueue* pq, int patient_id) {
     if (!pq) return -1;
     for (size_t i = 0; i < pq->size; ++i) {
         if (pq->heap_array[i]->id == patient_id) {
             return (int)i;
         }
     }
     return -1; // Non trouvé
}

bool pq_update_priority(PriorityQueue* pq, int patient_id, double new_priority_score) {
    if (!pq) return false;

    int index = find_patient_index(pq, patient_id);
    if (index == -1) {
        fprintf(stderr, "Erreur: Patient ID %d non trouvé dans la file pour mise à jour.\n", patient_id);
        return false; // Patient non trouvé
    }

    // Mettre à jour le score dans la structure Patient elle-même
    Patient* patient_to_update = pq->heap_array[index];
    double old_score = patient_to_update->current_priority_score;
    patient_update_priority_score(patient_to_update, new_priority_score);

    // Restaurer la propriété du tas
    if (new_priority_score > old_score) {
        // Si la priorité a augmenté, essayer de faire remonter
        heapify_up(pq, (size_t)index);
    } else if (new_priority_score < old_score) {
        // Si la priorité a diminué, essayer de faire descendre
        heapify_down(pq, (size_t)index);
    }
    // Si score identique, rien à faire pour la structure du tas

    return true;
}

void pq_print_debug(const PriorityQueue* pq) {
    if (!pq) {
        printf("File de priorité non initialisée.\n");
        return;
    }
    printf("--- Contenu File Priorité (Taille: %zu, Capacité: %zu) ---\n", pq->size, pq->capacity);
    if (pq->size == 0) {
        printf("  (Vide)\n");
        return;
    }
    // Afficher dans l'ordre du tableau (pas l'ordre de priorité)
    for (size_t i = 0; i < pq->size; ++i) {
        printf("  Index %zu: ", i);
        patient_print(pq->heap_array[i]); // Utilise la fonction d'affichage de patient.h
    }
    printf("----------------------------------------------------\n");
}

