package com.hospital.queuemanager.controller;

import com.hospital.queuemanager.model.Patient;
import com.hospital.queuemanager.service.QueueService;
import org.springframework.beans.factory.annotation.Autowired;
import org.springframework.http.HttpStatus;
import org.springframework.http.ResponseEntity;
import org.springframework.web.bind.annotation.*;

import java.util.List;
import java.util.Map;
import java.util.NoSuchElementException;

/**
 * Contrôleur REST pour gérer les opérations liées à la file d'attente des patients.
 * Fournit des endpoints pour l'interface web.
 */
@RestController
@RequestMapping("/api/queue")
public class QueueController {

    private final QueueService queueService;

    @Autowired
    public QueueController(QueueService queueService) {
        this.queueService = queueService;
    }

    /**
     * Ajoute un nouveau patient à la file d'attente.
     *
     * @param patientData Map contenant les données du patient (name, reason)
     * @return Le patient créé
     */
    @PostMapping("/add")
    public ResponseEntity<Patient> addPatient(@RequestBody Map<String, String> patientData) {
        String name = patientData.get("name");
        String reason = patientData.get("reason");
        
        if (name == null || name.trim().isEmpty() || reason == null || reason.trim().isEmpty()) {
            return ResponseEntity.badRequest().build();
        }
        
        Patient newPatient = queueService.addPatient(name, reason);
        return ResponseEntity.status(HttpStatus.CREATED).body(newPatient);
    }

    /**
     * Appelle le patient suivant (le plus prioritaire) de la file d'attente.
     *
     * @return Le patient appelé
     */
    @GetMapping("/next")
    public ResponseEntity<Patient> callNextPatient() {
        try {
            Patient nextPatient = queueService.callNextPatient();
            return ResponseEntity.ok(nextPatient);
        } catch (NoSuchElementException e) {
            return ResponseEntity.noContent().build();
        }
    }

    /**
     * Consulte le patient suivant sans le retirer de la file.
     *
     * @return Le patient le plus prioritaire
     */
    @GetMapping("/peek")
    public ResponseEntity<Patient> peekNextPatient() {
        try {
            Patient nextPatient = queueService.peekNextPatient();
            return ResponseEntity.ok(nextPatient);
        } catch (NoSuchElementException e) {
            return ResponseEntity.noContent().build();
        }
    }

    /**
     * Obtient la liste de tous les patients en attente, triés par priorité.
     *
     * @return Liste des patients en attente
     */
    @GetMapping("/all")
    public ResponseEntity<List<Patient>> getAllWaitingPatients() {
        List<Patient> patients = queueService.getAllWaitingPatients();
        return ResponseEntity.ok(patients);
    }

    /**
     * Met à jour manuellement la priorité d'un patient spécifique.
     *
     * @param patientId ID du patient à mettre à jour
     * @param updateData Map contenant le nouveau score (newScore)
     * @return Statut de la mise à jour
     */
    @PutMapping("/update/{patientId}")
    public ResponseEntity<String> updatePatientPriority(
            @PathVariable int patientId,
            @RequestBody Map<String, Double> updateData) {
        
        Double newScore = updateData.get("newScore");
        if (newScore == null || newScore < 0) {
            return ResponseEntity.badRequest().body("Score invalide");
        }
        
        boolean updated = queueService.updatePatientPriority(patientId, newScore);
        if (updated) {
            return ResponseEntity.ok("Priorité mise à jour avec succès");
        } else {
            return ResponseEntity.status(HttpStatus.NOT_FOUND).body("Patient non trouvé");
        }
    }

    /**
     * Déclenche la mise à jour dynamique des priorités pour tous les patients en attente.
     *
     * @return Nombre de patients dont la priorité a été modifiée
     */
    @PostMapping("/update-all")
    public ResponseEntity<Map<String, Integer>> updateAllPriorities() {
        int updatedCount = queueService.updateAllPriorities();
        return ResponseEntity.ok(Map.of("updatedCount", updatedCount));
    }

    /**
     * Obtient le nombre de patients actuellement en attente.
     *
     * @return Nombre de patients en attente
     */
    @GetMapping("/size")
    public ResponseEntity<Map<String, Integer>> getQueueSize() {
        int size = queueService.getQueueSize();
        return ResponseEntity.ok(Map.of("size", size));
    }
}
