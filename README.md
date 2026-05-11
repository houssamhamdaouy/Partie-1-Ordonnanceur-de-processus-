# Ordonnanceur de Processus (Partie 1)

Ce projet implémente un simulateur d'ordonnancement de processus en langage C. Il a été réalisé dans le cadre du module de Programmation Système.

## Description
L'objectif est de simuler la gestion des processus par le processeur en utilisant différentes stratégies (ex: FIFO, Round Robin, ou Priorités). Cette partie se concentre sur l'utilisation des **threads POSIX**, des **mutex** et des **sémaphores** pour gérer l'accès aux ressources partagées.

## Fonctionnalités
- Création dynamique de processus (threads).
- Synchronisation sécurisée pour éviter les "Race Conditions".
- Simulation de l'exécution et de l'attente des processus.

## Compilation
Utilisez le Makefile fourni :
```bash
make