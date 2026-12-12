/********* cli_interface.c *********/
#include "cli_interface.h"
#include "priority_queue.h" // Pour pq_get_size, pq_peek_max, etc.
#include "patient.h"      // Pour patient_print
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h> // Pour isspace

// --- Fonctions d'aide internes (static) ---

/**
 * @brief Lit une ligne de texte depuis stdin de manière sécurisée.
 *        Gère le caractère de nouvelle ligne final et les dépassements de tampon.
 * @param buffer Tampon pour stocker la chaîne lue.
 * @param size Taille maximale du tampon (y compris le caractère nul).
 * @return Pointeur vers le buffer si la lecture réussit, NULL en cas d'erreur ou EOF.
 */
static char* read_line_safe(char* buffer, size_t size) {
    if (fgets(buffer, size, stdin) == NULL) {
        buffer[0] = '\0'; // Assurer une chaîne vide en cas d'erreur/EOF
        return NULL;
    }
    // Enlever le newline final s'il existe
    size_t len = strlen(buffer);
    if (len > 0 && buffer[len - 1] == '\n') {
        buffer[len - 1] = '\0';
        len--;
    } else {
        // Si newline n'est pas là, le tampon était trop petit, vider le reste de stdin
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF);
    }
    return buffer;
}

/**
 * @brief Vide le tampon d'entrée stdin.
 *        Utile après une lecture de nombre pour consommer le newline restant.
 */
static void clear_input_buffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

// --- Implémentation des fonctions publiques ---

void cli_display_main_menu(void) {
    printf("\n--- Gestion File d'Attente Hôpital ---\n");
    printf("1. Ajouter Patient\n");
    printf("2. Appeler Prochain Patient\n");
    printf("3. Afficher la File d'Attente\n");
    printf("4. Mettre à jour Priorité Manuellement\n");
    printf("5. Mettre à jour Toutes les Priorités (Logique IA)\n");
    printf("6. Quitter\n");
    printf("--------------------------------------\n");
}

int cli_get_user_choice(void) {
    int choice = 0;
    char buffer[10];

    printf("Votre choix : ");
    if (read_line_safe(buffer, sizeof(buffer))) {
        if (sscanf(buffer, "%d", &choice) == 1) {
            if (choice >= 1 && choice <= 6) {
                return choice;
            }
        }
    }
    // Si on arrive ici, l'entrée est invalide
    cli_display_error("Choix invalide. Veuillez entrer un nombre entre 1 et 6.");
    return 0; // 0 indique une erreur ou un choix invalide
}

bool cli_get_new_patient_info(NewPatientInfo* info) {
    if (!info) return false;

    printf("--- Ajout Nouveau Patient ---\n");

    printf("Nom du patient : ");
    if (!read_line_safe(info->name, sizeof(info->name)) || strlen(info->name) == 0) {
        cli_display_error("Saisie du nom annulée ou invalide.");
        return false;
    }

    printf("Motif de visite/Symptômes : ");
    if (!read_line_safe(info->reason, sizeof(info->reason)) || strlen(info->reason) == 0) {
        cli_display_error("Saisie du motif annulée ou invalide.");
        return false;
    }

    // La priorité initiale sera déterminée plus tard par la logique métier
    printf("Informations patient enregistrées.\n");
    return true;
}

void cli_display_queue(const PriorityQueue* pq) {
    if (!pq) {
        cli_display_error("Erreur: La file de priorité n'est pas initialisée.");
        return;
    }

    size_t size = pq_get_size(pq);
    printf("\n--- État Actuel de la File d'Attente (Taille: %zu) ---\n", size);

    if (size == 0) {
        printf("  (La file est vide)\n");
        printf("----------------------------------------------------\n");
        return;
    }

    // Méthode d'affichage : extraire tout, afficher, réinsérer.
    // C'est inefficace mais respecte l'interface actuelle de la PQ.
    // Une meilleure approche nécessiterait une fonction d'itération ou de copie dans priority_queue.h/c.

    PriorityQueue* temp_pq = (PriorityQueue*)pq; // Cast pour pouvoir extraire (pas idéal)
    Patient** temp_storage = malloc(size * sizeof(Patient*));
    if (!temp_storage) {
        cli_display_error("Erreur mémoire lors de l'affichage de la file.");
        return;
    }

    printf("Patients en attente (par ordre de priorité décroissante) :\n");
    for (size_t i = 0; i < size; ++i) {
        temp_storage[i] = pq_extract_max(temp_pq);
        if (temp_storage[i]) {
            printf("  %zu. ", i + 1);
            patient_print(temp_storage[i]); // Utilise la fonction d'affichage de patient.c
        } else {
             // Ne devrait pas arriver
             fprintf(stderr, "Erreur: NULL extrait de la file lors de l'affichage.\n");
        }
    }

    // Réinsérer les patients dans la file
    for (size_t i = 0; i < size; ++i) {
        if (temp_storage[i]) {
            if (!pq_insert(temp_pq, temp_storage[i])) {
                 fprintf(stderr, "Erreur: Échec de la réinsertion du patient ID %d lors de l'affichage.\n", temp_storage[i]->id);
                 // Le patient est perdu pour la file...
            }
        }
    }

    free(temp_storage);
    printf("----------------------------------------------------\n");
}

void cli_display_called_patient(const Patient* patient) {
    printf("\n--- Patient Appelé ---\n");
    if (patient) {
        patient_print(patient);
    } else {
        printf("  (Aucun patient à appeler, la file est vide)\n");
    }
    printf("----------------------\n");
}

void cli_display_message(const char* message) {
    printf("[INFO] %s\n", message);
}

void cli_display_error(const char* error_message) {
    fprintf(stderr, "[ERREUR] %s\n", error_message);
}

int cli_get_patient_id_for_update(void) {
    int id = -1;
    char buffer[20];
    printf("Entrez l'ID du patient à mettre à jour (ou 0 pour annuler) : ");
    if (read_line_safe(buffer, sizeof(buffer))) {
        if (sscanf(buffer, "%d", &id) == 1) {
            if (id >= 0) { // 0 est valide pour annuler
                 return id;
            }
        }
    }
    cli_display_error("ID invalide.");
    return -1; // Indique une erreur ou une entrée invalide
}

double cli_get_new_priority_score(void) {
    double score = -1.0;
    char buffer[20];
    printf("Entrez le nouveau score de priorité (nombre décimal) : ");
     if (read_line_safe(buffer, sizeof(buffer))) {
        if (sscanf(buffer, "%lf", &score) == 1) {
            if (score >= 0) { // Accepter les scores positifs ou nuls
                 return score;
            }
        }
    }
    cli_display_error("Score invalide.");
    return -1.0; // Indique une erreur
}


