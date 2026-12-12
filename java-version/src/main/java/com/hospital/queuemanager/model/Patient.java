package com.hospital.queuemanager.model;

import java.time.LocalDateTime;

/**
 * Classe représentant un patient dans le système de gestion de file d'attente.
 */
public class Patient {
    private int id;
    private String name;
    private String reason;
    private LocalDateTime arrivalTime;
    private PriorityLevel initialPriorityLevel;
    private double currentPriorityScore;
    private PatientStatus status;
    private LocalDateTime serviceStartTime;

    /**
     * Constructeur pour créer un nouveau patient.
     * 
     * @param id Identifiant unique du patient
     * @param name Nom du patient
     * @param reason Motif de la visite
     */
    public Patient(int id, String name, String reason) {
        this.id = id;
        this.name = name;
        this.reason = reason;
        this.arrivalTime = LocalDateTime.now();
        this.status = PatientStatus.WAITING;
    }

    // Getters et Setters
    public int getId() {
        return id;
    }

    public String getName() {
        return name;
    }

    public void setName(String name) {
        this.name = name;
    }

    public String getReason() {
        return reason;
    }

    public void setReason(String reason) {
        this.reason = reason;
    }

    public LocalDateTime getArrivalTime() {
        return arrivalTime;
    }

    public PriorityLevel getInitialPriorityLevel() {
        return initialPriorityLevel;
    }

    public void setInitialPriorityLevel(PriorityLevel initialPriorityLevel) {
        this.initialPriorityLevel = initialPriorityLevel;
    }

    public double getCurrentPriorityScore() {
        return currentPriorityScore;
    }

    public void setCurrentPriorityScore(double currentPriorityScore) {
        this.currentPriorityScore = currentPriorityScore;
    }

    public PatientStatus getStatus() {
        return status;
    }

    public void setStatus(PatientStatus status) {
        this.status = status;
        if (status == PatientStatus.IN_SERVICE) {
            this.serviceStartTime = LocalDateTime.now();
        }
    }

    public LocalDateTime getServiceStartTime() {
        return serviceStartTime;
    }

    /**
     * Calcule le temps d'attente en minutes depuis l'arrivée jusqu'à maintenant.
     * 
     * @return Temps d'attente en minutes
     */
    public long getWaitingTimeInMinutes() {
        LocalDateTime endTime = (status == PatientStatus.WAITING) ? 
                                LocalDateTime.now() : serviceStartTime;
        return java.time.Duration.between(arrivalTime, endTime).toMinutes();
    }

    @Override
    public String toString() {
        return "Patient{" +
                "id=" + id +
                ", name='" + name + '\'' +
                ", priority=" + initialPriorityLevel +
                ", score=" + currentPriorityScore +
                ", status=" + status +
                ", waitingTime=" + getWaitingTimeInMinutes() + " min" +
                '}';
    }
}
