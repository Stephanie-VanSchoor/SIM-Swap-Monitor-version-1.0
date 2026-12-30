# SIM Swap Monitor — prototype C++17

Petit outil local pour consigner des événements et repérer ceux qui méritent une vérification auprès de l'opérateur.

## Compilation

### Avec g++
```bash
g++ -std=c++17 -Wall -Wextra -pedantic main.cpp -o sim_swap_monitor
```

### Avec CMake
```bash
cmake -S . -B build
cmake --build build
```

Lancer ensuite `./sim_swap_monitor` (Windows : `sim_swap_monitor.exe`).

## Utilisation

Le menu permet d'ajouter un événement, d'analyser le journal et d'exporter un rapport.
Les données sont enregistrées dans `events.txt` dans le dossier courant.

Types reconnus :
- `NETWORK_LOSS` : perte de réseau constatée.
- `CALL_DROPPED` : appel interrompu.
- `SIM_REPLACEMENT` : remplacement SIM/eSIM signalé par l'opérateur.
- `PORT_OUT` : demande de portabilité sortante signalée par l'opérateur.
- `BANK_ALERT` : alerte bancaire ou de connexion suspecte.
- `OPERATOR_CONFIRMATION` : information confirmée par l'opérateur.

Format du fichier `events.txt` :
`AAAA-MM-JJ HH:MM|TYPE|description factuelle`

Exemple :
```text
2026-12-28 14:10|CALL_DROPPED|Appel interrompu deux fois
2026-12-29 09:00|NETWORK_LOSS|Aucun service pendant 5 minutes
```

## Limites et sécurité

- Le programme ne lit pas la carte SIM, ne contacte pas l'opérateur et ne détecte pas un SIM swap en temps réel.
- Une coupure d'appel seule n'est pas une preuve de SIM swapping.
- Le score est un indicateur heuristique, pas une probabilité ni un diagnostic.
- Saisir uniquement des faits non sensibles. Ne jamais enregistrer PIN, PUK, mots de passe, codes SMS, numéros complets de carte bancaire ou données d'identification.
- Conserver le fichier localement dans un dossier protégé. Ne pas publier le journal.
- Pour toute demande SIM/eSIM ou portabilité non reconnue, contacter immédiatement l'opérateur via ses coordonnées officielles et demander le blocage/protection du compte.
