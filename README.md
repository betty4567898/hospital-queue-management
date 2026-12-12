# AI-Based Hospital Queue Management

A patient queue system for a hospital emergency room. Patients are ordered in a **priority queue** (binary max-heap). Their first priority comes from keywords in the reason for their visit (for example "chest pain" means very urgent). Simple rule-based "AI" logic then raises a patient's priority the longer they wait, so nobody waits forever.

The project has two implementations:

| Folder | Description |
|---|---|
| `c-version/` | Command-line program in C. It covers the core data structure work: heap-based priority queue, patient module, priority logic and CLI menu. |
| `java-version/` | Desktop app with Spring Boot (REST API) and JavaFX (embedded web UI in HTML/CSS/JS) built on the same priority-queue logic |

## Features
- Add a patient (priority set automatically from the reason for the visit)
- Call the next patient (highest priority first)
- Show the waiting queue, sorted by priority
- Change a patient's priority manually
- Update all priorities based on waiting time

## Tools
C (GCC, Make), Java 11, Spring Boot 2.7, JavaFX 17, Maven, HTML/CSS/JavaScript

## How to run

**C version**
```bash
cd c-version
make
./hospital_queue_manager
```

**Java version** (needs JDK 11+ and Maven)
```bash
cd java-version
mvn clean package
java -jar target/queuemanager-1.0.0.jar
```
The app uses port 8080.

> Code comments, the user interface and the docs (`architecture.md`, `requirements.md`, `user_guide.md`) are in French.

## Context
Course project for *Advanced Algorithms and Data Structures*, **Semester 6**.

## Author
Ibtissam El Hichou
