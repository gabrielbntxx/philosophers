*This project has been created as part of the 42 curriculum by gbenetri.*

# Philosophers

> I never thought philosophy would be so deadly

## Description

Ce projet est une simulation du célèbre **Problème des Philosophes Dîneurs**, un concept fondamental en programmation concurrente et synchronisation.

Des philosophes sont assis autour d'une table ronde avec un bol de spaghettis au centre. Ils alternent entre trois états : **manger**, **penser** et **dormir**. Pour manger, un philosophe doit prendre la fourchette à sa gauche et celle à sa droite. Après avoir mangé, il pose les fourchettes et dort. À son réveil, il recommence à penser.

Le défi est de concevoir une solution où :
- Aucun philosophe ne meurt de faim
- Aucun deadlock ne survient
- Les data races sont évitées

Cette implémentation utilise des **threads** et des **mutex** pour gérer l'accès concurrent aux ressources partagées (les fourchettes).

## Instructions

### Compilation

```bash
make
```

### Utilisation

```bash
./philo nombre_de_philosophes temps_pour_mourir temps_pour_manger temps_pour_dormir [nombre_de_repas]
```

| Argument | Description |
|----------|-------------|
| `nombre_de_philosophes` | Nombre de philosophes (et de fourchettes) |
| `temps_pour_mourir` | Temps en ms avant qu'un philosophe meure sans manger |
| `temps_pour_manger` | Temps en ms que prend un philosophe pour manger |
| `temps_pour_dormir` | Temps en ms qu'un philosophe passe à dormir |
| `nombre_de_repas` | (Optionnel) La simulation s'arrête quand tous les philosophes ont mangé ce nombre de fois |

### Exemples

```bash
./philo 5 800 200 200        # 5 philosophes, personne ne doit mourir
./philo 4 410 200 200        # 4 philosophes, personne ne doit mourir
./philo 1 800 200 200        # 1 philosophe, va mourir (1 seule fourchette)
./philo 5 800 200 200 7      # S'arrête après que chaque philosophe ait mangé 7 fois
```

## Ressources

### Documentation
- [Problème des Philosophes Dîneurs - Wikipedia](https://fr.wikipedia.org/wiki/D%C3%AEner_des_philosophes)
- [Programmation POSIX Threads](https://computing.llnl.gov/tutorials/pthreads/)
- `man pthread_create`, `man pthread_mutex_lock`, `man gettimeofday`

### Utilisation de l'IA
L'IA (Claude) a été utilisée comme **compagnon d'apprentissage** pour ce projet :
- Comprendre le problème des philosophes et ses défis
- Discuter des choix d'architecture (threads vs processus, stratégies de mutex)
- Explorer les techniques de prévention du deadlock (ordre de prise des fourchettes pair/impair)
- Clarifier les concepts par des questions (méthode socratique) sans fournir de solutions de code directes

Tout le code a été écrit et compris par l'étudiant.
