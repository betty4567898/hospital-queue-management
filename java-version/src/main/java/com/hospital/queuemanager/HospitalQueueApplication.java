package com.hospital.queuemanager;

import org.springframework.boot.SpringApplication;
import org.springframework.boot.autoconfigure.SpringBootApplication;
import javafx.application.Application;
import javafx.stage.Stage;
import javafx.scene.Scene;
import javafx.scene.web.WebView;
import javafx.scene.layout.StackPane;
import org.springframework.context.ConfigurableApplicationContext;

/**
 * Point d'entrée principal de l'application.
 * Combine JavaFX pour l'interface utilisateur et Spring Boot pour la logique métier.
 */
@SpringBootApplication
public class HospitalQueueApplication extends Application {

    private ConfigurableApplicationContext springContext;
    private static String[] savedArgs;

    /**
     * Point d'entrée principal.
     * 
     * @param args Arguments de ligne de commande
     */
    public static void main(String[] args) {
        savedArgs = args;
        // Lance l'application JavaFX
        launch(args);
    }

    /**
     * Initialise l'application Spring Boot.
     */
    @Override
    public void init() {
        // Démarrer Spring Boot dans un thread séparé
        springContext = SpringApplication.run(HospitalQueueApplication.class, savedArgs);
    }

    /**
     * Configure et affiche l'interface utilisateur JavaFX.
     * 
     * @param primaryStage Stage principal de JavaFX
     */
    @Override
    public void start(Stage primaryStage) {
        // Créer un WebView pour afficher le contenu HTML/CSS
        WebView webView = new WebView();
        
        // Obtenir le moteur web et charger la page HTML principale
        webView.getEngine().load("http://localhost:8080/index.html");
        
        // Créer la scène JavaFX
        StackPane root = new StackPane();
        root.getChildren().add(webView);
        Scene scene = new Scene(root, 1024, 768);
        
        // Configurer et afficher la fenêtre
        primaryStage.setTitle("Gestion des Files d'Attente Hospitalières");
        primaryStage.setScene(scene);
        primaryStage.show();
    }

    /**
     * Nettoie les ressources lors de la fermeture de l'application.
     */
    @Override
    public void stop() {
        // Fermer proprement le contexte Spring Boot
        springContext.close();
    }
}
