// app.js - Script principal pour l'application de gestion des files d'attente

// Variables globales
let currentCalledPatient = null;
const apiBaseUrl = '/api/queue';
const toastNotification = new bootstrap.Toast(document.getElementById('notification-toast'));

// Initialisation de l'application
document.addEventListener('DOMContentLoaded', function() {
    // Charger la file d'attente initiale
    refreshQueue();
    
    // Mettre à jour les statistiques
    updateStatistics();
    
    // Configurer les écouteurs d'événements
    setupEventListeners();
    
    // Rafraîchir automatiquement la file toutes les 30 secondes
    setInterval(refreshQueue, 30000);
});

// Configuration des écouteurs d'événements
function setupEventListeners() {
    // Bouton d'ajout de patient
    document.getElementById('btn-submit-patient').addEventListener('click', addPatient);
    
    // Bouton d'appel du prochain patient
    document.getElementById('btn-call-next').addEventListener('click', callNextPatient);
    
    // Bouton de mise à jour des priorités (IA)
    document.getElementById('btn-update-priorities').addEventListener('click', updateAllPriorities);
    
    // Bouton de rafraîchissement de la file
    document.getElementById('btn-refresh-queue').addEventListener('click', refreshQueue);
    
    // Bouton de fin de service
    document.getElementById('btn-complete-service').addEventListener('click', completeService);
    
    // Bouton de soumission de mise à jour de priorité
    document.getElementById('btn-submit-priority').addEventListener('click', updatePriority);
}

// Fonction pour rafraîchir la file d'attente
function refreshQueue() {
    fetch(`${apiBaseUrl}/all`)
        .then(response => response.json())
        .then(patients => {
            displayQueue(patients);
            updateStatistics();
        })
        .catch(error => {
            console.error('Erreur lors du chargement de la file:', error);
            showNotification('Erreur', 'Impossible de charger la file d\'attente.', 'danger');
        });
}

// Fonction pour afficher la file d'attente
function displayQueue(patients) {
    const tableBody = document.getElementById('queue-table-body');
    const emptyMessage = document.getElementById('empty-queue-message');
    
    // Vider le tableau
    tableBody.innerHTML = '';
    
    if (patients.length === 0) {
        // Afficher le message "file vide"
        emptyMessage.classList.remove('d-none');
        return;
    }
    
    // Cacher le message "file vide"
    emptyMessage.classList.add('d-none');
    
    // Ajouter chaque patient au tableau
    patients.forEach(patient => {
        const row = document.createElement('tr');
        
        // Ajouter une classe selon le niveau de priorité
        const priorityClass = getPriorityClass(patient.initialPriorityLevel);
        if (priorityClass) {
            row.classList.add(priorityClass);
        }
        
        row.innerHTML = `
            <td>${patient.id}</td>
            <td>${escapeHtml(patient.name)}</td>
            <td>${escapeHtml(patient.reason)}</td>
            <td>${formatPriority(patient.initialPriorityLevel)} (${patient.currentPriorityScore.toFixed(1)})</td>
            <td>${patient.waitingTimeInMinutes} min</td>
            <td>
                <button class="btn btn-sm btn-warning update-priority-btn" data-patient-id="${patient.id}" data-patient-name="${escapeHtml(patient.name)}">
                    <i class="bi bi-pencil"></i>
                </button>
            </td>
        `;
        
        tableBody.appendChild(row);
    });
    
    // Ajouter des écouteurs pour les boutons de mise à jour de priorité
    document.querySelectorAll('.update-priority-btn').forEach(button => {
        button.addEventListener('click', function() {
            const patientId = this.getAttribute('data-patient-id');
            const patientName = this.getAttribute('data-patient-name');
            openUpdatePriorityModal(patientId, patientName);
        });
    });
}

// Fonction pour mettre à jour les statistiques
function updateStatistics() {
    fetch(`${apiBaseUrl}/size`)
        .then(response => response.json())
        .then(data => {
            document.getElementById('waiting-count').textContent = data.size;
            
            // Calculer le temps d'attente moyen (à implémenter côté serveur dans une version future)
            // Pour l'instant, on affiche une valeur fictive
            document.getElementById('avg-waiting-time').textContent = '12';
        })
        .catch(error => {
            console.error('Erreur lors du chargement des statistiques:', error);
        });
}

// Fonction pour ajouter un patient
function addPatient() {
    const name = document.getElementById('patient-name').value.trim();
    const reason = document.getElementById('patient-reason').value.trim();
    
    if (!name || !reason) {
        showNotification('Erreur', 'Veuillez remplir tous les champs.', 'danger');
        return;
    }
    
    const patientData = {
        name: name,
        reason: reason
    };
    
    fetch(`${apiBaseUrl}/add`, {
        method: 'POST',
        headers: {
            'Content-Type': 'application/json'
        },
        body: JSON.stringify(patientData)
    })
    .then(response => {
        if (!response.ok) {
            throw new Error('Erreur lors de l\'ajout du patient');
        }
        return response.json();
    })
    .then(newPatient => {
        // Fermer le modal
        const modal = bootstrap.Modal.getInstance(document.getElementById('addPatientModal'));
        modal.hide();
        
        // Réinitialiser le formulaire
        document.getElementById('add-patient-form').reset();
        
        // Rafraîchir la file
        refreshQueue();
        
        // Afficher une notification
        showNotification('Succès', `Patient ${newPatient.name} ajouté avec succès.`, 'success');
    })
    .catch(error => {
        console.error('Erreur:', error);
        showNotification('Erreur', 'Impossible d\'ajouter le patient.', 'danger');
    });
}

// Fonction pour appeler le prochain patient
function callNextPatient() {
    fetch(`${apiBaseUrl}/next`)
        .then(response => {
            if (response.status === 204) {
                // File vide
                showNotification('Information', 'La file d\'attente est vide.', 'info');
                return null;
            }
            return response.json();
        })
        .then(patient => {
            if (patient) {
                // Stocker le patient appelé
                currentCalledPatient = patient;
                
                // Afficher les informations du patient
                displayCalledPatient(patient);
                
                // Rafraîchir la file
                refreshQueue();
                
                // Afficher une notification
                showNotification('Patient Appelé', `${patient.name} a été appelé.`, 'success');
            }
        })
        .catch(error => {
            console.error('Erreur lors de l\'appel du patient:', error);
            showNotification('Erreur', 'Impossible d\'appeler le prochain patient.', 'danger');
        });
}

// Fonction pour afficher le patient appelé
function displayCalledPatient(patient) {
    const noCalledPatientDiv = document.getElementById('no-called-patient');
    const calledPatientInfoDiv = document.getElementById('called-patient-info');
    
    if (!patient) {
        // Aucun patient appelé
        noCalledPatientDiv.classList.remove('d-none');
        calledPatientInfoDiv.classList.add('d-none');
        return;
    }
    
    // Afficher les informations du patient
    document.getElementById('called-patient-name').textContent = patient.name;
    document.getElementById('called-patient-id').textContent = patient.id;
    document.getElementById('called-patient-reason').textContent = patient.reason;
    document.getElementById('called-patient-priority').textContent = 
        `${formatPriority(patient.initialPriorityLevel)} (${patient.currentPriorityScore.toFixed(1)})`;
    document.getElementById('called-patient-waiting-time').textContent = patient.waitingTimeInMinutes;
    
    // Afficher la section d'informations
    noCalledPatientDiv.classList.add('d-none');
    calledPatientInfoDiv.classList.remove('d-none');
}

// Fonction pour terminer le service d'un patient
function completeService() {
    if (!currentCalledPatient) {
        showNotification('Erreur', 'Aucun patient en service.', 'warning');
        return;
    }
    
    // Dans une version complète, on enverrait une requête au serveur pour marquer le patient comme terminé
    // Pour cette version, on se contente de réinitialiser l'affichage
    
    showNotification('Service Terminé', `Service pour ${currentCalledPatient.name} terminé avec succès.`, 'success');
    
    // Réinitialiser l'affichage
    currentCalledPatient = null;
    displayCalledPatient(null);
}

// Fonction pour mettre à jour toutes les priorités (IA)
function updateAllPriorities() {
    fetch(`${apiBaseUrl}/update-all`, {
        method: 'POST'
    })
    .then(response => response.json())
    .then(data => {
        refreshQueue();
        showNotification('Priorités Mises à Jour', `${data.updatedCount} patient(s) ont eu leur priorité ajustée.`, 'info');
    })
    .catch(error => {
        console.error('Erreur lors de la mise à jour des priorités:', error);
        showNotification('Erreur', 'Impossible de mettre à jour les priorités.', 'danger');
    });
}

// Fonction pour ouvrir le modal de mise à jour de priorité
function openUpdatePriorityModal(patientId, patientName) {
    document.getElementById('update-patient-id').value = patientId;
    document.getElementById('update-patient-name').value = patientName;
    document.getElementById('update-priority-score').value = '';
    
    const modal = new bootstrap.Modal(document.getElementById('updatePriorityModal'));
    modal.show();
}

// Fonction pour mettre à jour la priorité d'un patient
function updatePriority() {
    const patientId = document.getElementById('update-patient-id').value;
    const newScore = parseFloat(document.getElementById('update-priority-score').value);
    
    if (isNaN(newScore) || newScore < 1 || newScore > 5) {
        showNotification('Erreur', 'Veuillez entrer un score valide entre 1 et 5.', 'danger');
        return;
    }
    
    fetch(`${apiBaseUrl}/update/${patientId}`, {
        method: 'PUT',
        headers: {
            'Content-Type': 'application/json'
        },
        body: JSON.stringify({ newScore: newScore })
    })
    .then(response => {
        if (!response.ok) {
            throw new Error('Erreur lors de la mise à jour de la priorité');
        }
        return response.text();
    })
    .then(message => {
        // Fermer le modal
        const modal = bootstrap.Modal.getInstance(document.getElementById('updatePriorityModal'));
        modal.hide();
        
        // Rafraîchir la file
        refreshQueue();
        
        // Afficher une notification
        showNotification('Succès', 'Priorité mise à jour avec succès.', 'success');
    })
    .catch(error => {
        console.error('Erreur:', error);
        showNotification('Erreur', 'Impossible de mettre à jour la priorité.', 'danger');
    });
}

// Fonction pour afficher une notification
function showNotification(title, message, type = 'primary') {
    const toast = document.getElementById('notification-toast');
    const toastTitle = document.getElementById('toast-title');
    const toastMessage = document.getElementById('toast-message');
    
    // Définir le contenu
    toastTitle.textContent = title;
    toastMessage.textContent = message;
    
    // Définir la couleur selon le type
    toast.className = 'toast';
    toast.classList.add(`bg-${type === 'danger' ? 'danger' : 'light'}`);
    
    if (type !== 'danger') {
        toast.classList.add('text-dark');
    } else {
        toast.classList.add('text-white');
    }
    
    // Afficher la notification
    const toastInstance = new bootstrap.Toast(toast);
    toastInstance.show();
}

// Fonction utilitaire pour échapper les caractères HTML
function escapeHtml(unsafe) {
    return unsafe
        .replace(/&/g, "&amp;")
        .replace(/</g, "&lt;")
        .replace(/>/g, "&gt;")
        .replace(/"/g, "&quot;")
        .replace(/'/g, "&#039;");
}

// Fonction pour formater le niveau de priorité
function formatPriority(level) {
    if (!level) return 'Normal';
    
    switch(level) {
        case 'URGENT_VITAL': return 'Urgence Vitale';
        case 'VERY_URGENT': return 'Très Urgent';
        case 'URGENT': return 'Urgent';
        case 'NORMAL': return 'Normal';
        case 'NON_URGENT': return 'Non Urgent';
        default: return level;
    }
}

// Fonction pour obtenir la classe CSS selon le niveau de priorité
function getPriorityClass(level) {
    if (!level) return '';
    
    switch(level) {
        case 'URGENT_VITAL': return 'priority-urgent-vital';
        case 'VERY_URGENT': return 'priority-very-urgent';
        case 'URGENT': return 'priority-urgent';
        case 'NORMAL': return 'priority-normal';
        default: return '';
    }
}
