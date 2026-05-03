# ChipWhisperer Guide

## Table of Contents

1. Installation de l’environnement de travail  
2. Téléverser les notebooks (.ipynb)  
3. Codes cibles (target code)  

---

## 1. Installation de l’environnement de travail

Pour le lancement d’une campagne, il faut tout d’abord :

- Installer **ChipWhisperer (CW)** en suivant ce guide :  
  https://chipwhisperer.readthedocs.io/en/latest/linux-install.html#quick-installation  

- Installer les outils suivants :
  - `riscv64-unknown-elf-gcc`
  - `riscv-openocd`

Disponibles ici :  
https://github.com/sifive/freedom-tools/releases/tag/v2019.05.0  

---

### Configuration de l’environnement

Dans un premier terminal :

```bash
source setup.sh
(Adapter les chemins selon votre environnement)
```

### Configuration de la cible et flash firmware
Dans un second terminal :
```bash
cd ~/Documents/riscv-openocd-0.10.0-2019.05.1-x86_64-linux-ubuntu14
export PATH=$PWD/bin:$PATH
```

### Flash du firmware
```bash
openocd \
-s /home/marwa/Documents/chipwhisperer/openocd \
-f cw_openocd.cfg \
-c 'ftdi_vid_pid 0x2b3e 0xace2' \
-c 'transport select jtag' \
-f /home/marwa/Documents/chipwhisperer/openocd/fe310.cfg \
-c 'init; targets; halt; program /home/marwa/Documents/chipwhisperer/firmware/mcu/simpleserial-glitch/simpleserial-glitch-CW308_FE310.elf verify reset exit'
```
En cas d’échec
- Étape 1 — Initialisation
```bash
openocd \
-s /home/marwa/Documents/chipwhisperer/openocd \
-f cw_openocd.cfg \
-c 'ftdi_vid_pid 0x2b3e 0xace2' \
-c 'transport select jtag' \
-f /home/marwa/Documents/chipwhisperer/openocd/fe310.cfg
```
- Étape 2 — Flash firmware
```bash
openocd \
-s /home/marwa/Documents/chipwhisperer/openocd \
-f cw_openocd.cfg \
-c 'ftdi_vid_pid 0x2b3e 0xace2' \
-c 'transport select jtag' \
-f /home/marwa/Documents/chipwhisperer/openocd/fe310.cfg \
-c 'init; targets; halt; program /home/marwa/Documents/chipwhisperer/firmware/mcu/simpleserial-glitch/simpleserial-glitch-CW308_FE310.elf verify reset exit'
```

## 2. Téléverser les notebooks (.ipynb)
Dans le répertoire ChipWhisperer (ex: jupyter/), ajouter les notebooks suivants :

- RISCV_clock_glitch
→ Configuration et campagnes de glitch d’horloge
- RISCV_voltage_glitch
→ Configuration et campagnes de glitch de tension
- RISCV_verify_pin
→ Campagnes verify_pin avec voltage glitch

## 3. Codes cibles (target code)
Les fichiers .c se trouvent dans :
```bash
/home/username/Documents/chipwhisperer/firmware/mcu/
```
### Options possibles
- Ajouter vos fichiers .c dans :
```bash
simpleserial-glitch/
```
- OU créer un nouveau projet :
  -Copier le dossier simpleserial-glitch
  -Adapter :
    - le Makefile
    - les sources
    - la cible

 ## Exemples
 - RISCV-exemple.c
 - RISCV-verify-pin.c

## Remarque
Ce guide permet de configurer un environnement complet pour :
- les attaques par glitch d’horloge
- les attaques par glitch de tension
- l’expérimentation sur microcontrôleurs RISC-V








