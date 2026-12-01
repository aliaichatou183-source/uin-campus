# TP8 — Observer le cycle de vie

## 1. Présentation

Ce TP a pour objectif d'observer expérimentalement le cycle de vie des objets en C++ : leur construction, leur copie, leur destruction et le comportement des objets lors d'une exception ou d'une réallocation d'un conteneur.

Il prépare également le chapitre 9 consacré à la sémantique de déplacement.

## 2. Objectifs pédagogiques

- Comprendre l'ordre de construction et de destruction des objets.
- Étudier la durée de vie des objets temporaires.
- Comprendre les références constantes.
- Observer les allocations dynamiques et les fuites mémoire.
- Découvrir la gestion automatique des ressources avec `std::unique_ptr`.
- Comprendre la destruction des membres lors d'une exception.
- Comparer `push_back`, `emplace_back` et `reserve`.

## 3. Organisation

```text
TP8/
├── main.cpp
└── README.md
```

Le fichier `main.cpp` contient toutes les expériences du TP, organisées en fonctions indépendantes et accessibles depuis un menu.

## 4. Partie A — Objets simples

Cette partie étudie :

- La construction et la destruction des attributs d'une classe `Salle`.
- La liaison d'un temporaire à une référence constante.
- La différence entre une allocation dynamique avec `new` et une gestion automatique avec `std::make_unique`.
- Le problème des fuites mémoire en l'absence de libération.

## 5. Partie B — Exceptions pendant la construction

La classe `Fragile` contient deux attributs de type `Trace`.

Lorsque son constructeur lance une exception, les attributs déjà construits sont détruits dans l'ordre inverse de leur construction. Le destructeur de l'objet complet n'est pas exécuté, puisque sa construction n'a pas abouti.

Lorsque la construction réussit, le corps du destructeur est exécuté normalement avant la destruction des attributs.

## 6. Partie C — Objets dans un std::vector

Quatre variantes sont comparées :

| Variante | Opération | Réservation |
|---|---|---|
| 1 | `push_back` | Sans `reserve` |
| 2 | `push_back` | Avec `reserve(3)` |
| 3 | `emplace_back` | Sans `reserve` |
| 4 | `emplace_back` | Avec `reserve(3)` |

La comparaison montre que `reserve` permet d'éviter certaines réallocations et que `emplace_back` construit directement les objets dans le conteneur.

Les copies observées lors des réallocations dépendent de la stratégie de croissance de la bibliothèque standard.

## 7. Compilation et exécution

Depuis le dossier `TP8` :

```bash
g++ -std=c++23 -Wall -Wextra -Wpedantic -Wshadow -Wconversion -g main.cpp -o tp8
./tp8
```

Pour tester la fuite mémoire de la partie A.3 :

```bash
g++ -std=c++23 -g -fsanitize=address -fno-omit-frame-pointer main.cpp -o tp8_asan
ASAN_OPTIONS=detect_leaks=1 ./tp8_asan
```

## 8. Conclusion

Ce TP permet de comprendre concrètement le cycle de vie des objets en C++.

Il montre que les attributs sont construits avant le corps du constructeur et détruits après le corps du destructeur, dans l'ordre inverse.

Il met également en évidence l'importance de la gestion automatique des ressources, de la sécurité lors des exceptions et de l'optimisation des conteneurs.

Ces notions constituent une préparation essentielle à l'étude de la sémantique de déplacement au chapitre 9.
