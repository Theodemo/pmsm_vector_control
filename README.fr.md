# Commande vectorielle d'une MSAP – de pysimCoder à la STM32

*[English version](README.md)*

Commande vectorielle (FOC) d'une machine synchrone à aimants permanents (MSAP), conçue en schéma-blocs avec **pysimCoder** puis convertie en code C qui tourne sur une **STM32F446** associée à un onduleur triphasé **X-NUCLEO-IHM07M1**. Labo d'automatique de l'ENIB, 2023–2024.

![Chaîne FOC](docs/img/foc_chain.png)

## Principe

La boucle de commande tourne toutes les **200 µs** en **virgule fixe 16 bits** (valeurs mises à l'échelle par 32767) :

1. Les courants de phase Ia et Ib sont mesurés sur les shunts, puis convertis par la transformée de **Clarke** (Iα, Iβ) et la transformée de **Park** (Id, Iq). L'angle électrique θe vient du codeur.
2. Deux correcteurs INT16 régulent les courants : **Id\* = 0** (pas de défluxage) et **Iq\***, la consigne de couple, lue sur un potentiomètre.
3. Les tensions de sortie (Vd, Vq) passent par les transformées de **Park inverse** et de **Clarke inverse**, puis par la **modulation vectorielle** (SVM).
4. Chaque sortie est décalée de 1024 et convertie en trois rapports cycliques PWM pour l'onduleur.

## Contenu

| Chemin | Description |
|---|---|
| `pysimcoder/pmsm_base.dgm` | Modèle de simulation du moteur et de l'onduleur : circuits RL par phase, force contre-électromotrice, inertie mécanique |
| `pysimcoder/pmsm_target.dgm` | Schéma FOC en virgule fixe pour la cible STM32 |
| `pysimcoder/pmsm_courant.dgm` | Même boucle de courant, révision ultérieure de la mise en page |
| `pysimcoder/contexte.py` | Paramètres du moteur et mises à l'échelle (p = 4 paires de pôles, R, L, J, Ke, bus 24 V, gains de courant et de rapport cyclique) |
| `pysimcoder/pmsm_target_gen/pmsm_target.c` | Code C généré par pysimCoder à partir de `pmsm_target.dgm` |
| `pysimcoder/blocks/`, `pysimcoder/CodeGen/` | Bibliothèque de blocs ENIB : Clarke/Park, sin/cos et PID INT16, SVM, blocs ADC/codeur/PWM |
| `firmware/pmsm/` | Projet STM32F446 (makefile) qui exécute le modèle généré dans l'interruption du timer |
| `tools/RTScope.py` | Oscilloscope temps réel PyQt5 qui lit les données de la carte sur le port série |

## Compiler et lancer

1. Installer [pysimCoder](https://github.com/robertobucher/pysimCoder), puis copier `pysimcoder/blocks/*` et `pysimcoder/CodeGen/*` dans ses dossiers `resources/blocks/` et `CodeGen/`.
2. Ouvrir `pysimcoder/pmsm_target.dgm` dans pysimCoder et générer le code. Cela réécrit `pmsm_target_gen/pmsm_target.c`.
3. Compiler le firmware avec la chaîne ARM GCC :
   ```bash
   cd firmware/pmsm
   make
   ```
   Le makefile cherche le code généré dans `../../pysimcoder`.
4. Flasher la NUCLEO-F446RE, puis tourner le potentiomètre pour régler le courant de couple.
5. Optionnel : `python tools/RTScope.py` trace les signaux envoyés par la carte sur l'UART.

## Matériel

- NUCLEO-F446RE (Cortex-M4F, 180 MHz)
- X-NUCLEO-IHM07M1 (driver triphasé L6230, mesure de courant par shunts)
- MSAP 24 V avec codeur incrémental, potentiomètre de consigne

## Crédits

Labo d'automatique de l'ENIB. Les schémas pysimCoder et le paramétrage sont mon travail. La bibliothèque de blocs ENIB et le projet STM32 de base ont été fournis par l'équipe pédagogique. [pysimCoder](https://github.com/robertobucher/pysimCoder) est développé par Roberto Bucher, sous licence GPL-3.0 (voir `pysimcoder/LICENSE.pysimCoder`). La HAL STM32 et FreeRTOS gardent leurs propres licences.
