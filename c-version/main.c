/********* main.c *********/
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h> // Pour srand

#include "patient.h"
#include "priority_queue.h"
#include "queue_logic.h"
#include "cli_interface.h"

// Pour garder une trace des patients alloués et les libérer à la fin
// C'est une simplification. Une gestion plus robuste serait nécessaire
// dans une vraie application (ex: stocker les patients dans une liste séparée).
#define MAX_PATIENTS 1000 // Limite arbitraire pour cet exemple
Patient* patient_registry[MAX_PATIENTS];
int patient_count = 0;
int next_patient_id = 1;

// Fonction pour ajouter un patient au registre (pour le nettoyage)
void register_patient(Patient* p) {
    if (patient_count < MAX_PATIENTS) {
        patient_registry[patient_count++] = p;
    } else {
        fprintf(stderr, "[ERREUR] Registre de patients plein !\n");
        // Dans une vraie application, il faudrait redimensionner ou utiliser une autre structure
    }
}

// Fonction pour libérer tous les patients enregistrés
void free_all_registered_patients() {
    printf("Nettoyage des patients enregistrés...\n");
    for (int i = 0; i < patient_count; ++i) {
        // Vérifier si le patient existe encore (n'a pas été extrait et libéré ailleurs)
        // Note: Cette vérification est basique. Une meilleure gestion serait nécessaire.
        if (patient_registry[i] != NULL) { 
             //printf("Libération patient ID %d\n", patient_registry[i]->id);
             patient_free(patient_registry[i]);
             patient_registry[i] = NULL; // Marquer comme libéré
        }
    }
    patient_count = 0; // Réinitialiser le compteur
}

int main() {
    // Initialiser le générateur de nombres aléatoires (si nécessaire pour la logique future)
    srand(time(NULL));

    // Créer la file de priorité
    size_t initial_capacity = 10;
    PriorityQueue* pq = pq_create(initial_capacity);
    if (!pq) {
        cli_display_error("Impossible d'initialiser la file de priorité. Arrêt.");
        return 1;
    }

    bool running = true;
    while (running) {
        cli_display_main_menu();
        int choice = cli_get_user_choice();

        switch (choice) {
            case 1: { // Ajouter Patient
                NewPatientInfo info;
                if (cli_get_new_patient_info(&info)) {
                    // Créer le patient
                    Patient* new_patient = patient_create(next_patient_id++, info.name, info.reason, 0); // Priorité initiale à 0, sera définie par ql_assign
                    if (new_patient) {
                        // Assigner la priorité initiale via la logique métier
                        ql_assign_initial_priority(new_patient);
                        printf("Patient créé avec ID %d et priorité initiale %.2f\n", new_patient->id, new_patient->current_priority_score);
                        
                        // Enregistrer pour nettoyage futur
                        register_patient(new_patient);

                        // Insérer dans la file
                        if (pq_insert(pq, new_patient)) {
                            cli_display_message("Patient ajouté à la file avec succès.");
                        } else {
                            cli_display_error("Échec de l'ajout du patient à la file.");
                            // Note: Le patient est créé mais pas dans la file. Il sera libéré à la fin.
                        }
                    } else {
                        cli_display_error("Échec de la création du patient.");
                    }
                }
                break;
            }
            case 2: { // Appeler Prochain Patient
                if (pq_is_empty(pq)) {
                    cli_display_message("La file d'attente est vide.");
                } else {
                    Patient* next_patient = pq_extract_max(pq);
                    if (next_patient) {
                        cli_display_called_patient(next_patient);
                        // Mettre à jour le statut (optionnel, dépend des besoins)
                        patient_update_status(next_patient, IN_SERVICE);
                        // IMPORTANT: Dans ce modèle simple, le patient extrait n'est plus géré
                        // par la file. Sa mémoire sera libérée à la fin via le registre.
                        // Une vraie application pourrait avoir une étape "Fin de service".
                    } else {
                        // Ne devrait pas arriver si pq_is_empty est faux, mais sécurité
                        cli_display_error("Erreur lors de l'extraction du patient.");
                    }
                }
                break;
            }
            case 3: { // Afficher la File d'Attente
                cli_display_queue(pq);
                break;
            }
            case 4: { // Mettre à jour Priorité Manuellement
                int patient_id = cli_get_patient_id_for_update();
                if (patient_id > 0) { // 0 est pour annuler
                    double new_score = cli_get_new_priority_score();
                    if (new_score >= 0) {
                        if (pq_update_priority(pq, patient_id, new_score)) {
                            cli_display_message("Priorité mise à jour avec succès.");
                        } else {
                            // L'erreur spécifique (patient non trouvé) est déjà affichée par pq_update_priority
                            // cli_display_error("Échec de la mise à jour de la priorité (patient non trouvé ?).");
                        }
                    } else {
                         cli_display_error("Score invalide, mise à jour annulée.");
                    }
                } else if (patient_id == 0) {
                     cli_display_message("Mise à jour manuelle annulée.");
                } else {
                     // Erreur déjà affichée par cli_get_patient_id_for_update
                }
                break;
            }
            case 5: { // Mettre à jour Toutes les Priorités (Logique IA)
                 cli_display_message("Lancement de la mise à jour dynamique des priorités...");
                 if (ql_update_dynamic_priorities(pq)) {
                     cli_display_message("Mise à jour dynamique terminée. Certaines priorités ont peut-être changé.");
                 } else {
                     cli_display_message("Mise à jour dynamique terminée. Aucune priorité n'a été modifiée ou la file est vide/erreur.");
                 }
                 break;
            }
            case 6: { // Quitter
                running = false;
                cli_display_message("Arrêt du programme...");
                break;
            }
            default: { // Choix invalide (déjà géré par cli_get_user_choice, mais sécurité)
                // cli_display_error("Choix invalide.");
                break;
            }
        }
    }

    // Nettoyage avant de quitter
    cli_display_message("Nettoyage final...");
    // Libérer les patients restants dans la file (s'il y en a)
    // Note: Ils devraient aussi être dans le registre.
    while (!pq_is_empty(pq)) {
        Patient* p = pq_extract_max(pq);
        // Normalement, on ne libère pas ici car ils sont dans le registre.
        // Mais si un patient était dans la file sans être dans le registre (bug),
        // il faudrait le gérer. Pour ce modèle simple, on suppose que le registre est fiable.
        if (p) {
             printf("Patient ID %d était encore dans la file lors de la sortie.\n", p->id);
        }
    }
    
    // Libérer la structure de la file elle-même
    pq_free(pq);
    pq = NULL;

    // Libérer tous les patients alloués via le registre
    free_all_registered_patients();

    cli_display_message("Programme terminé.");
    return 0;
}

