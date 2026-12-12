/********* patient.c *********/
#include "patient.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

Patient* patient_create(int id, const char* name, const char* reason, int initial_priority) {
    Patient* p = malloc(sizeof(Patient));
    if (!p) {
        perror("Erreur malloc Patient");
        return NULL;
    }

    p->id = id;
    strncpy(p->name, name, sizeof(p->name) - 1);
    p->name[sizeof(p->name) - 1] = '\0'; // Assurer la terminaison null

    strncpy(p->reason, reason, sizeof(p->reason) - 1);
    p->reason[sizeof(p->reason) - 1] = '\0'; // Assurer la terminaison null

    p->arrival_time = time(NULL); // Heure actuelle
    p->initial_priority_level = initial_priority;
    // Initialiser le score de priorité actuel. Pourrait être égal au niveau initial,
    // ou calculé différemment selon la logique métier.
    // Ici, on l'initialise simplement au niveau.
    p->current_priority_score = (double)initial_priority;
    p->status = WAITING; // Statut initial

    return p;
}

void patient_free(Patient* patient) {
    free(patient); // Libère juste la structure, car les champs sont statiques ou gérés ailleurs (time_t)
}

void patient_print(const Patient* patient) {
    if (!patient) {
        printf("Patient: (NULL)\n");
        return;
    }
    // Convertir time_t en chaîne lisible
    char arrival_str[30];
    struct tm *tm_info;
    tm_info = localtime(&patient->arrival_time);
    strftime(arrival_str, sizeof(arrival_str), "%Y-%m-%d %H:%M:%S", tm_info);

    const char* status_str;
    switch (patient->status) {
        case WAITING: status_str = "En attente"; break;
        case IN_SERVICE: status_str = "En service"; break;
        case DONE: status_str = "Terminé"; break;
        default: status_str = "Inconnu"; break;
    }

    printf("Patient ID: %d | Nom: %s | Arrivée: %s | Motif: %s | Priorité Init: %d | Score Actuel: %.2f | Statut: %s\n",
           patient->id,
           patient->name,
           arrival_str,
           patient->reason,
           patient->initial_priority_level,
           patient->current_priority_score,
           status_str);
}

void patient_update_priority_score(Patient* patient, double new_score) {
    if (patient) {
        patient->current_priority_score = new_score;
    }
}

void patient_update_status(Patient* patient, PatientStatus new_status) {
    if (patient) {
        patient->status = new_status;
    }
}

