# Système de Gestion de Bibliothèque ENSAH

Un système complet de gestion de bibliothèque développé en C++ pour l'École Nationale des Sciences Appliquées Al-Hoceima.

## Description

Ce projet est une application console qui permet de gérer efficacement une bibliothèque universitaire. Le système offre deux interfaces distinctes : **Administrateur** et **Étudiant**, avec des fonctionnalités adaptées à chaque profil.

## Authentification

### Administrateur
- **Mot de passe** : `ensah` ou `ENSAH`
- Accès complet à toutes les fonctionnalités de gestion

### Étudiant
- Accès libre avec saisie du prénom
- Fonctionnalités limitées à la consultation et l'emprunt

## Structure du Projet
Bibliothèque/
├── Livres/
│ ├── Affichage
│ ├── Recherche
│ ├── Ajout
│ ├── Modification
│ └── Suppression
├── Règlements/
│ ├── Affichage
│ ├── Ajout
│ ├── Recherche
│ └── Suppression
├── Emprunts/
│ ├── Gestion
│ └── Historique
└── Interface/
├── Administrateur
└── Étudiant


##  Fonctionnalités

### Interface Administrateur
- **Gestion des livres** :
  - 📖 Affichage de tous les livres
  - 🔍 Recherche de livres
  - ➕ Ajout de nouveaux livres
  - ✏️ Modification des informations des livres
  - 🗑️ Suppression de livres

- **Gestion des règlements** :
  - 📜 Affichage des lois
  - ➕ Ajout de nouvelles lois
  - 🔍 Recherche de lois
  - 🗑️ Suppression de lois

### Interface Étudiant
- 📚 Consultation des livres disponibles
- 🔍 Recherche de livres
- 📖 Emprunt de livres
- 📊 Historique des emprunts
- 📜 Consultation des règlements

## Technologies Utilisées

- **Langage** : C++
- **Structures de données** : Listes, Tableaux
- **Gestion des fichiers** : Persistance des données

## Installation et Exécution

1. **Compilation** :
```bash
g++ -o bibliotheque main.cpp [autres_fichiers.cpp]

