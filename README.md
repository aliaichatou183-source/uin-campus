# UIN-Campus

**Système de gestion académique de l'Université Islamique au Niger (UIN)**

## Présentation

UIN-Campus est un projet pédagogique développé en C++ dans le cadre du cours de Programmation Orientée Objet (POO).

Il consiste à concevoir progressivement un système de gestion académique permettant notamment de saisir les notes des étudiants, calculer leurs moyennes, déterminer leurs mentions et analyser leurs résultats.

Le projet met en pratique les notions fondamentales et avancées du C++, la structuration d'un projet logiciel, la gestion des bibliothèques, les modules et les outils modernes de construction.

La configuration et la compilation du projet principal reposent sur **CMake et Ninja**.

---

## Fonctionnalités actuelles

Le programme principal propose notamment :

- Saisie du nom d'un étudiant.
- Saisie du nombre d'unités d'enseignement (entre 1 et 30).
- Saisie des notes comprises entre 0 et 20.
- Acceptation de la virgule ou du point comme séparateur décimal.
- Vérification des saisies incorrectes.
- Saisie des coefficients des unités d'enseignement.
- Calcul de la moyenne arithmétique.
- Calcul de la moyenne pondérée par les coefficients.
- Calcul de la note minimale et maximale.
- Calcul de l'écart-type des notes.
- Comptage des unités d'enseignement validées.
- Attribution automatique d'une mention.
- Affichage d'un relevé récapitulatif des résultats.
- Affichage de la version avec `--version`.
- Affichage de l'aide avec `--aide`.
- Détection des options inconnues avec un code de sortie d'erreur.

### Barème des mentions

| Moyenne | Mention |
|---|---|
| Inférieure à 10 | Ajourné |
| De 10 à moins de 12 | Passable |
| De 12 à moins de 14 | Assez bien |
| De 14 à moins de 16 | Bien |
| De 16 à 20 | Très bien |

Le seuil de validation est fixé à **10/20**.

---

## Concepts C++23 utilisés

Le projet met en pratique plusieurs fonctionnalités du C++ moderne :

- `std::array` : stockage des seuils de mentions dans un tableau de taille fixe.
- `static_assert` : vérification de certaines règles à la compilation.
- `std::span` : accès aux séquences de notes sans transfert de propriété des données.
- `std::vector` et `reserve()` : gestion des collections dynamiques.
- `std::format` et `std::print` : formatage et affichage des informations.
- `constexpr` : calcul et évaluation de certaines expressions à la compilation.
- `enum class` : représentation des mentions avec un type énuméré fortement typé.
- `[[nodiscard]]` : signalement des valeurs de retour qui ne devraient pas être ignorées.

### Organisation et construction du projet

Le projet utilise également :

- Des bibliothèques C++ séparant les interfaces et les implémentations.
- Des bibliothèques statiques et dynamiques dans les exercices.
- Les modules C++20 pour séparer les interfaces des implémentations.
- Les en-têtes précompilés (PCH) pour étudier l'amélioration des temps de compilation.
- CMake pour organiser la construction du projet.
- Ninja comme générateur de construction.

---

## Environnement de développement

Le projet est développé dans l'environnement suivant :

- Système d'exploitation : Parrot Security OS.
- Langage : C++.
- Standard : C++23.

| Outil | Version |
|---|---|
| GCC (g++) | 14.2.0-19 |
| Clang (clang++) | 19.1.7 |
| CMake | 3.31.6 |
| Ninja | 1.12.1 |
| GDB | 16.3-1 |
| Git | 2.47.3 |

---

## Prérequis

Pour compiler le projet principal, il faut disposer de :

- Un compilateur compatible avec les fonctionnalités C++23 utilisées.
- CMake 3.25 ou supérieur.
- Ninja.
- Git.

Certaines fonctionnalités expérimentales ou récentes, notamment les modules C++ et `import std;`, dépendent également du support du compilateur et de la version de CMake.

---

## Récupération du projet

Cloner le dépôt :

```bash
git clone https://github.com/aliaichatou183-source/uin-campus.git
```

Accéder au dossier :

```bash
cd uin-campus
```

---

## Configuration et compilation

Les commandes suivantes sont exécutées depuis la racine du projet.

### Mode Debug

Configuration :

```bash
cmake --preset debug
```

Compilation :

```bash
cmake --build --preset debug
```

Exécution :

```bash
./build/debug/app/uin-campus
```

Le mode Debug active les outils AddressSanitizer et UndefinedBehaviorSanitizer afin de détecter certaines erreurs mémoire et certains comportements indéfinis.

### Mode Release

Configuration :

```bash
cmake --preset release
```

Compilation :

```bash
cmake --build --preset release
```

Exécution :

```bash
./build/release/app/uin-campus
```

### Options de la ligne de commande

Afficher la version :

```bash
./build/debug/app/uin-campus --version
```

Afficher l'aide :

```bash
./build/debug/app/uin-campus --aide
```

Une option inconnue affiche un message d'erreur et retourne le code de sortie `1`.

---

## Structure du projet

```text
uin-campus/
│
├── app/
│   ├── CMakeLists.txt
│   └── main.cpp
│
├── include/
│   └── uincampus/
│       ├── uincampus.hpp
│       ├── version.hpp
│       ├── regles.hpp
│       ├── saisie.hpp
│       └── calculs.hpp
│
├── src/
│   ├── CMakeLists.txt
│   ├── config.hpp.in
│   ├── version.cpp
│   ├── regles.cpp
│   ├── saisie.cpp
│   └── calculs.cpp
│
├── tests/
│
├── TP3/
│   ├── main.cpp
│   └── README.md
│
├── TP4/
│   ├── main.cpp
│   └── README.md
│
├── TP5/
│   ├── main.cpp
│   └── README.md
│
├── TP6/
│   ├── README.md
│   ├── partie_A/
│   │   ├── .gitignore
│   │   └── main.cpp
│   └── partie_B/
│       ├── CMakeLists.txt
│       ├── main.cpp
│       ├── regles.cppm
│       └── regles_impl.cpp
│
├── CMakeLists.txt
├── CMakePresets.json
├── .clang-format
├── .clang-tidy
├── .gitignore
└── README.md
```

---

## Organisation du code

Le code du projet principal est organisé en plusieurs fichiers afin de séparer les responsabilités.

| Fichier | Rôle |
|---|---|
| `version.hpp` et `version.cpp` | Gestion des informations de version et de construction. |
| `regles.hpp` et `regles.cpp` | Constantes académiques, validation des notes et attribution des mentions. |
| `saisie.hpp` et `saisie.cpp` | Gestion des saisies utilisateur et vérification des données. |
| `calculs.hpp` et `calculs.cpp` | Fonctions de calcul des sommes, moyennes et statistiques. |
| `uincampus.hpp` | En-tête global regroupant les interfaces publiques du projet. |
| `app/main.cpp` | Point d'entrée du programme principal. |

Les fichiers `CMakeLists.txt` permettent de répartir la configuration de construction entre le projet principal, la bibliothèque interne et l'application.

---

## Travaux pratiques

Les dossiers TP3 à TP6 regroupent des exercices réalisés dans le cadre de la formation. Ils permettent d'étudier progressivement différentes notions de programmation et de conception logicielle.

### TP3 — Statistiques d'une série de notes

Ce travail pratique porte sur le traitement statistique d'une série de notes.

Notions étudiées :

- Calcul de la somme et de la moyenne.
- Recherche de la note minimale et maximale.
- Calcul de l'écart-type.
- Comptage des notes validées.
- Calcul du pourcentage de réussite.
- Répartition des étudiants selon les mentions.

Compilation :

```bash
mkdir -p build
g++ -std=c++23 -Wall -Wextra -Wpedantic -Wshadow -Wconversion TP3/main.cpp -o build/tp3-statistiques
```

Exécution :

```bash
./build/tp3-statistiques
```

### TP4 — Carnet de notes en mode menu

Ce travail pratique porte sur la structuration d'un programme en fonctions et la réalisation d'un carnet de notes interactif en mode menu.

Compilation :

```bash
mkdir -p build
g++ -std=c++23 -Wall -Wextra -Wpedantic -Wshadow -Wconversion TP4/main.cpp -o build/tp4-carnet
```

Exécution :

```bash
./build/tp4-carnet
```

### TP5 — Réinventer std::vector : comprendre la gestion dynamique de la mémoire

Ce travail pratique permet de comprendre le fonctionnement interne d'un tableau dynamique en C++.

Notions étudiées :

- Allocation dynamique de mémoire avec `new[]`.
- Libération de mémoire avec `delete[]`.
- Gestion de la taille et de la capacité.
- Redimensionnement automatique d'un tableau.
- Copie des éléments vers un nouvel espace mémoire.
- Problèmes liés à la copie superficielle et à la gestion des pointeurs.
- Détection des erreurs mémoire avec AddressSanitizer et UndefinedBehaviorSanitizer.
- Utilisation de `std::vector` comme alternative à la gestion manuelle de la mémoire.

Compilation :

```bash
mkdir -p build
g++ -std=c++23 -Wall -Wextra -Wpedantic -g -O1 \
-fsanitize=address,undefined -fno-omit-frame-pointer \
TP5/main.cpp -o build/tp5
```

Exécution :

```bash
./build/tp5
```

### TP6 — Bibliothèques, modules et temps de compilation

Ce travail pratique porte sur les mécanismes de construction et d'organisation du code C++.

Notions étudiées :

- Création de bibliothèques statiques (`.a`).
- Création de bibliothèques dynamiques (`.so`).
- Utilisation de `ar`, `nm`, `ldd` et `c++filt`.
- Gestion des bibliothèques partagées avec `LD_LIBRARY_PATH`.
- Découverte des modules C++20 avec `export` et `import`.
- Étude de la visibilité des déclarations et des macros.
- Mesure des temps de compilation.
- Utilisation des en-têtes précompilés (PCH).
- Étude des dépendances entre fichiers et de la recompilation.

Les exercices et leurs fichiers sont disponibles dans le dossier `TP6/`.

---

## Dépôt GitHub

Le code source du projet est disponible sur GitHub :

[https://github.com/aliaichatou183-source/uin-campus](https://github.com/aliaichatou183-source/uin-campus)

---

*Projet pédagogique réalisé dans le cadre de la formation en informatique à l'Université Islamique au Niger.*