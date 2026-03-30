# 💻 Projets de Récursion & Backtracking (C)

Ce dépôt contient une collection d'algorithmes classiques résolus en **C**, mettant l'accent sur la récursion profonde et le backtracking optimisé. Chaque programme est conçu pour être efficace, sans fuites de mémoire, et respecte les contraintes de tri lexicographique ou de minimalité.

---

## 🚀 Algorithmes Inclus

### 1. 👑 N-Queens (Les N-Dames)
Place `N` reines sur un échiquier `N x N` sans qu'aucune ne puisse s'attaquer.
* **Logique :** Backtracking par colonne.
* **Vérification :** Diagonales calculées via $|row_1 - row_2| = |col_1 - col_2|$.

### 2. 🔢 Subset Sum (Powerset)
Trouve les sous-ensembles dont la somme est égale à une cible donnée.
* **Logique :** Arbre de décision binaire (Inclusion / Exclusion).
* **Particularité :** Parcourt l'intégralité du set pour gérer les `0` et les nombres négatifs.

### 3. 🔄 Permutations (Rotation Method)
Génère toutes les permutations d'une chaîne dans l'ordre lexicographique.
* **Logique :** Utilise `rotate_left` et `rotate_right` pour maintenir l'ordre trié initial sans swap désordonné.

### 4. 📎 RIP (Remove Invalid Parentheses)
Rend une expression de parenthèses équilibrée avec un nombre minimum de suppressions.
* **Logique :** Pré-calcul du retrait minimal requis, puis backtracking avec filtrage des doublons.

---

## 🛠️ Outils de Visualisation (IA-Assisted)

Les simulateurs et débogueurs interactifs (fichiers HTML/JS) inclus dans ce projet ont été **générés par Intelligence Artificielle**.



Ces outils permettent de faire le pont entre le code source brut et la compréhension logique des algorithmes :
* **Synchronisation du Code :** Surlignage en temps réel de la ligne de code C en cours d'exécution.
* **Analyse de Trace (Time Travel) :** Possibilité de rejouer chaque solution trouvée étape par étape via un curseur.
* **Diagnostic Dynamique :** Explications textuelles automatiques sur les décisions de l'algorithme (ex: "Conflit détecté", "Inclusion de l'élément").
* **Visualisation Active :** Affichage des "Reines Fantômes" ou des éléments en cours de test avant leur validation.

---

## 📖 Installation et Utilisation

### Compilation du code C
Utilisez `gcc` avec les flags de sécurité habituels :
```bash
gcc -Wall -Wextra -Werror -o n_queens n_queens.c
gcc -Wall -Wextra -Werror -o powerset powerset.c
gcc -Wall -Wextra -Werror -o permutations permutations.c
gcc -Wall -Wextra -Werror -o rip rip.c