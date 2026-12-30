# ChessRepManager

Gestionnaire de répertoires d'ouvertures d'échecs, en console.
- **Édition** : construire un arbre de coups et de variantes, avec l'aide de la base Lichess.
- **Entraînement** : rejouer son répertoire. Un coup qui n'y figure pas est refusé.

## Commandes

| Saisie | Action |
|---|---|
| `e2e4` | jouer un coup (roque : `e1h1` ou `e1a1`) |
| `1`, `2`… | jouer un coup enregistré, par son numéro |
| Entrée | jouer le coup le plus populaire sur Lichess, pas encore enregistré |
| `b` | jouer le meilleur coup selon Stockfish (via Lichess) |
| `rem` | revenir de deux coups en arrière |
| `hist` / `fen` | afficher les coups joués / la position en FEN |
| `mode` | passer de l'édition à l'entraînement, et inversement |
| `save` | sauvegarder dans un fichier `.rep` (en édition) |
| `e` | quitter |

## Utilisation

Pour les coups populaires, créer un [token Lichess](https://lichess.org/account/oauth/token), puis relancer Visual Studio :
   ```powershell
   setx LICHESS_TOKEN "votre_token"
   ```

## Limites actuelles

La légalité des coups n'est pas vérifiée, et les promotions ne sont pas gérées.
