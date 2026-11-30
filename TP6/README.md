# TP6 — Bibliothèques et modules C++

## Objectif

Ce TP a pour objectif de comprendre le fonctionnement des bibliothèques en C++, les modules C++20 et les mécanismes permettant d'améliorer les temps de compilation.

## Partie A — Bibliothèques à la main

- Construction d'une bibliothèque statique `.a` avec `g++` et `ar`.
- Construction d'une bibliothèque dynamique `.so`.
- Utilisation de `LD_LIBRARY_PATH`.
- Comparaison de la taille des exécutables.
- Analyse des symboles avec `nm -C`.
- Analyse des dépendances avec `ldd`.
- Décodage des noms décorés avec `c++filt`.

## Partie B — Modules C++20

- Création d'un module C++.
- Utilisation de `export` et `import`.
- Étude de la visibilité des déclarations.
- Vérification de la visibilité des macros.
- Découverte de `import std;`.

## Partie C — Temps de compilation

- Mesure du temps de compilation avec `time`.
- Utilisation des en-têtes précompilés (PCH).
- Étude des dépendances entre fichiers.
- Analyse de la cascade de recompilation.

## Environnement

- Système : Parrot Security OS
- Langage : C++20 / C++23
- Compilateur : GCC
- Outils : CMake, Ninja, ar, nm, ldd, c++filt

## Organisation

Les différentes parties sont organisées dans des sous-répertoires afin de séparer les exercices et leurs fichiers.

## Compilation

Les commandes de compilation et d'exécution sont détaillées dans les fichiers et les exercices de chaque partie.
