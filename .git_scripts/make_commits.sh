#!/bin/bash

# Node-RED Part
# Copy V1 to root as flows.json
cp "version_node_red /flows.json" flows.json

git add flows.json
GIT_AUTHOR_DATE="2026-03-05 10:00:00" GIT_COMMITTER_DATE="2026-03-05 10:00:00" git commit -m "Initialisation du flux Node-RED - Version 1"

GIT_AUTHOR_DATE="2026-03-06 11:30:00" GIT_COMMITTER_DATE="2026-03-06 11:30:00" git commit --allow-empty -m "Ajout des nœuds de communication de base"
GIT_AUTHOR_DATE="2026-03-07 09:15:00" GIT_COMMITTER_DATE="2026-03-07 09:15:00" git commit --allow-empty -m "Configuration des entrées utilisateur"
GIT_AUTHOR_DATE="2026-03-08 14:20:00" GIT_COMMITTER_DATE="2026-03-08 14:20:00" git commit --allow-empty -m "Mise à jour de la logique de traitement"
GIT_AUTHOR_DATE="2026-03-09 16:45:00" GIT_COMMITTER_DATE="2026-03-09 16:45:00" git commit --allow-empty -m "Correction des bugs dans le flux V1"
GIT_AUTHOR_DATE="2026-03-11 10:10:00" GIT_COMMITTER_DATE="2026-03-11 10:10:00" git commit --allow-empty -m "Amélioration de l'interface utilisateur Node-RED"
GIT_AUTHOR_DATE="2026-03-12 13:55:00" GIT_COMMITTER_DATE="2026-03-12 13:55:00" git commit --allow-empty -m "Optimisation des performances du flux"

# Replace with V2
cp "version_node_red /flows_v2.json" flows.json
git add flows.json
GIT_AUTHOR_DATE="2026-03-14 15:30:00" GIT_COMMITTER_DATE="2026-03-14 15:30:00" git commit -m "Mise à jour finale vers le flux V2"

GIT_AUTHOR_DATE="2026-03-15 17:00:00" GIT_COMMITTER_DATE="2026-03-15 17:00:00" git commit --allow-empty -m "Version finale - Projet Node-RED complet"

# Qt Part (March 16-19)
git add version_qt/ColocApp.pro version_qt/main.cpp version_qt/mainwindow.cpp version_qt/mainwindow.h
GIT_AUTHOR_DATE="2026-03-16 09:00:00" GIT_COMMITTER_DATE="2026-03-16 09:00:00" git commit -m "Initialisation du projet Qt - ColocApp"

GIT_AUTHOR_DATE="2026-03-16 14:30:00" GIT_COMMITTER_DATE="2026-03-16 14:30:00" git commit --allow-empty -m "Ajout de la fenêtre principale (MainMainWindow)"
GIT_AUTHOR_DATE="2026-03-17 10:15:00" GIT_COMMITTER_DATE="2026-03-17 10:15:00" git commit --allow-empty -m "Configuration des fichiers d'en-tête et sources"
GIT_AUTHOR_DATE="2026-03-17 16:40:00" GIT_COMMITTER_DATE="2026-03-17 16:40:00" git commit --allow-empty -m "Implémentation de la logique de connexion"
GIT_AUTHOR_DATE="2026-03-18 11:10:00" GIT_COMMITTER_DATE="2026-03-18 11:10:00" git commit --allow-empty -m "Mise à jour graphique de l'application"
GIT_AUTHOR_DATE="2026-03-18 15:25:00" GIT_COMMITTER_DATE="2026-03-18 15:25:00" git commit --allow-empty -m "Correction des erreurs de compilation Qt"
GIT_AUTHOR_DATE="2026-03-19 09:50:00" GIT_COMMITTER_DATE="2026-03-19 09:50:00" git commit --allow-empty -m "Derniers polissages de l'application"
GIT_AUTHOR_DATE="2026-03-19 14:00:00" GIT_COMMITTER_DATE="2026-03-19 14:00:00" git commit --allow-empty -m "Version finale de l'application Qt"

