# TP7 — La carte de campus

## 1. Présentation

Ce TP consiste à concevoir une classe `CarteCampus` en C++ afin de gérer une carte universitaire permettant à un étudiant d'effectuer des paiements et des rechargements.

L'objectif principal est de mettre en pratique la notion d'**invariant de classe**, l'encapsulation, les méthodes `const`, les exceptions et la gestion d'un historique d'opérations.

## 2. Objectifs pédagogiques

- Concevoir une classe en respectant des invariants.
- Protéger les données grâce à l'encapsulation.
- Utiliser un type entier pour représenter un montant en FCFA.
- Distinguer les erreurs d'utilisation des situations normales de refus.
- Utiliser les exceptions pour signaler les opérations invalides.
- Enregistrer les opérations dans un historique.
- Utiliser correctement les méthodes de consultation `const`.

## 3. Organisation des fichiers

```text
TP7/
├── carte_campus/
├── carte_campus.hpp
├── carte_campus.cpp
├── main.cpp
└── README.md
```

| Fichier | Rôle |
|---|---|
| `carte_campus.hpp` | Déclaration de la classe, de la structure `Operation` et de l'énumération `TypeOperation`. |
| `carte_campus.cpp` | Implémentation des méthodes de la classe `CarteCampus`. |
| `main.cpp` | Programme principal permettant de tester les fonctionnalités. |

## 4. Invariants de la classe

La classe `CarteCampus` doit toujours respecter les règles suivantes :

1. Le numéro de la carte ne doit pas être vide.
2. Le matricule du titulaire ne doit pas être vide.
3. Le solde doit être un entier positif ou nul.
4. Une opération de recharge ou de paiement doit avoir un montant strictement positif.
5. Une carte bloquée ne peut effectuer aucune opération financière.
6. L'historique doit refléter les opérations réellement effectuées.

Le solde est représenté par `std::int64_t` afin d'éviter l'utilisation de nombres décimaux pour les montants en FCFA.

## 5. Fonctionnalités implémentées

### Création d'une carte
Le constructeur initialise une carte avec son numéro et le matricule de son titulaire. Il refuse les valeurs vides.

### Rechargement
La méthode `recharger(montant)` permet d'ajouter de l'argent au solde.

- Le montant doit être strictement positif.
- Une carte bloquée ne peut pas être rechargée.
- Une recharge valide est enregistrée dans l'historique.

### Paiement
La méthode `payer(montant, libelle)` permet d'effectuer un paiement.

- Le montant doit être strictement positif.
- Une carte bloquée ne peut pas effectuer de paiement.
- Si le solde est insuffisant, le paiement est refusé et la méthode retourne `false`.
- Si le paiement est accepté, le solde est diminué et l'opération est enregistrée.

### Blocage et déblocage
Les méthodes `bloquer()` et `debloquer()` permettent de modifier l'état de la carte.

### Historique
La méthode `historique()` permet de consulter les opérations effectuées. Chaque opération contient :

- Le type d'opération.
- Le montant.
- Le libellé.
- Le solde après l'opération.

## 6. Gestion des erreurs

Les exceptions permettent de signaler les opérations invalides :

| Situation | Comportement |
|---|---|
| Numéro ou matricule vide | `std::invalid_argument` |
| Montant nul ou négatif | `std::invalid_argument` |
| Opération sur une carte bloquée | `std::logic_error` |
| Solde insuffisant | Retour de `false` |

La différence est importante : un solde insuffisant est une situation normale de gestion, tandis qu'un montant invalide constitue une erreur d'utilisation.

## 7. Encapsulation et méthodes `const`

Les attributs de la classe sont privés afin d'empêcher leur modification directe.

Il n'existe pas de méthode publique `setSolde()`, car le solde doit évoluer uniquement à travers les opérations autorisées : rechargement et paiement.

Les méthodes de consultation sont déclarées `const`, car elles ne modifient pas l'état de la carte.

La méthode `historique()` retourne une référence constante pour empêcher la modification directe de l'historique depuis l'extérieur.

## 8. Compilation et exécution

Depuis le dossier `TP7`, compiler avec :

```bash
g++ -std=c++23 -Wall -Wextra -Wpedantic -Wshadow -Wconversion carte_campus.cpp main.cpp -o carte_campus_demo
```

Exécuter le programme :

```bash
./carte_campus_demo
```

## 9. Tests réalisés

Le programme de démonstration permet notamment de vérifier :

- La création d'une carte.
- Le rechargement du solde.
- Un paiement accepté.
- Un paiement refusé pour insuffisance de solde.
- La consultation de l'historique.
- Le blocage de la carte.
- Le refus d'une opération sur une carte bloquée.

## 10. Conclusion

Ce TP met en évidence l'importance des invariants dans la conception d'une classe C++.

La classe `CarteCampus` garantit la cohérence de ses données en contrôlant les opérations autorisées. Elle illustre ainsi plusieurs principes fondamentaux de la programmation orientée objet : encapsulation, protection de l'état interne, validation des données et gestion des erreurs.
