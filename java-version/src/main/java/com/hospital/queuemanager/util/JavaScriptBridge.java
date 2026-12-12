package com.hospital.queuemanager.util;

import javafx.application.Platform;
import javafx.scene.web.WebEngine;
import netscape.javascript.JSObject;

/**
 * Classe utilitaire pour faciliter la communication entre Java et JavaScript.
 * Permet d'exposer des méthodes Java au contexte JavaScript et d'exécuter du code JavaScript depuis Java.
 */
public class JavaScriptBridge {

    private final WebEngine webEngine;

    /**
     * Constructeur avec le moteur web JavaFX.
     * 
     * @param webEngine Moteur web JavaFX
     */
    public JavaScriptBridge(WebEngine webEngine) {
        this.webEngine = webEngine;
    }

    /**
     * Expose un objet Java au contexte JavaScript.
     * 
     * @param name Nom de l'objet dans le contexte JavaScript
     * @param object Objet Java à exposer
     */
    public void exposeJavaObject(String name, Object object) {
        JSObject window = (JSObject) webEngine.executeScript("window");
        window.setMember(name, object);
    }

    /**
     * Exécute du code JavaScript dans le moteur web.
     * 
     * @param script Code JavaScript à exécuter
     * @return Résultat de l'exécution, ou null en cas d'erreur
     */
    public Object executeScript(String script) {
        try {
            return webEngine.executeScript(script);
        } catch (Exception e) {
            System.err.println("Erreur lors de l'exécution du script JavaScript: " + e.getMessage());
            return null;
        }
    }

    /**
     * Exécute du code JavaScript de manière asynchrone dans le thread JavaFX.
     * 
     * @param script Code JavaScript à exécuter
     */
    public void executeScriptAsync(String script) {
        Platform.runLater(() -> {
            try {
                webEngine.executeScript(script);
            } catch (Exception e) {
                System.err.println("Erreur lors de l'exécution asynchrone du script JavaScript: " + e.getMessage());
            }
        });
    }

    /**
     * Appelle une fonction JavaScript avec des arguments.
     * 
     * @param functionName Nom de la fonction JavaScript
     * @param args Arguments à passer à la fonction
     * @return Résultat de l'appel de fonction, ou null en cas d'erreur
     */
    public Object callFunction(String functionName, Object... args) {
        try {
            StringBuilder script = new StringBuilder(functionName).append("(");
            for (int i = 0; i < args.length; i++) {
                if (i > 0) {
                    script.append(",");
                }
                
                if (args[i] instanceof String) {
                    // Échapper les guillemets dans les chaînes
                    script.append("'").append(((String) args[i]).replace("'", "\\'")).append("'");
                } else if (args[i] == null) {
                    script.append("null");
                } else {
                    script.append(args[i].toString());
                }
            }
            script.append(")");
            
            return webEngine.executeScript(script.toString());
        } catch (Exception e) {
            System.err.println("Erreur lors de l'appel de la fonction JavaScript: " + e.getMessage());
            return null;
        }
    }
}
