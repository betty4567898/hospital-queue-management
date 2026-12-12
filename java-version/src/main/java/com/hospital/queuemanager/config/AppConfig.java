package com.hospital.queuemanager.config;

import org.springframework.context.annotation.Bean;
import org.springframework.context.annotation.Configuration;
import org.springframework.web.servlet.config.annotation.ResourceHandlerRegistry;
import org.springframework.web.servlet.config.annotation.WebMvcConfigurer;
import com.hospital.queuemanager.model.HospitalPriorityQueue;

/**
 * Configuration Spring Boot pour l'application.
 * Configure les ressources statiques et les beans nécessaires.
 */
@Configuration
public class AppConfig implements WebMvcConfigurer {

    /**
     * Configure les gestionnaires de ressources pour servir les fichiers statiques.
     */
    @Override
    public void addResourceHandlers(ResourceHandlerRegistry registry) {
        registry.addResourceHandler("/**")
                .addResourceLocations("classpath:/static/");
    }
    
    /**
     * Crée un bean HospitalPriorityQueue pour l'injection de dépendances.
     * 
     * @return Une nouvelle instance de HospitalPriorityQueue
     */
    @Bean
    public HospitalPriorityQueue hospitalPriorityQueue() {
        return new HospitalPriorityQueue();
    }
}
