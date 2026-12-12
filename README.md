# PTLIR — Power Transmission Line Inspection Robot

[![MSc Dissertation](https://img.shields.io/badge/UTFPR%20CPGEI-MSc%20Dissertation%20(2025)-blue)](dissertation/pdf/PTLIR_Dissertation_Alexandre_Domingues.pdf)
[![Firmware](https://img.shields.io/badge/Firmware-Arduino%20Mega%20(C%2B%2B)-00979D?logo=arduino)](firmware/PTLIR/PTLIR.ino)
[![Hardware](https://img.shields.io/badge/Hardware-STL%20%26%20SolidWorks-orange)](hardware/stl/)
[![License](https://img.shields.io/badge/License-MIT%20%2F%20CC%20BY%204.0-green)](LICENSE)

> **MSc Dissertation & Open Hardware/Firmware Repository**  
> **Title:** *Protótipo Robótico para Navegação em Cabos de Linhas de Transmissão: Concepção e Validação Experimental*  
> *(Robotic Prototype for Navigation on Power Transmission Lines: Design and Experimental Validation)*  
> **Author:** Alexandre Domingues — **CPGEI / UTFPR**, Curitiba, Brazil (2025)  
> **Advisors:** Prof. Dr. André Schneider de Oliveira & Prof. Dr. Ronnier Frates Rohrich

[English Documentation](#overview) · [Studio Gallery](#studio-gallery) · [Resumo em Português (PT-BR)](#resumo-em-português-pt-br) · [Heavy Assets & High-Res PDF (Release v1.0.0)](https://github.com/Wartronick/PTLIR-Robot/releases/tag/v1.0.0)

---

<p align="center">
  <img src="docs/images/studio-hero.jpg" alt="PTLIR Robot — Studio Hero View" width="90%" />
</p>

---

## Overview

This repository hosts the complete MSc dissertation, LaTeX source files, Arduino Mega control firmware, 3D-printable STL files, and technical drawings for **PTLIR** (*Protótipo Robótico para Navegação em Cabos de Linhas de Transmissão*), a robotic prototype designed for power transmission line inspection.

### Abstract

This dissertation addresses the development of a robotic prototype aimed at inspecting power transmission lines, focusing on the challenges of maintaining such infrastructures and ensuring their safe and continuous operation. The study emphasizes the mechanical topology of the robot, particularly its mobility and ability to overcome typical structural obstacles such as spacers, insulators, and cable geometry variations.

Given the limitations of conventional inspection approaches—which often involve high costs and operational risks—a robotic solution is proposed that, even without embedded sensors, allows for the validation of mobility, balance, and mechanical efficiency concepts. The prototype was developed through 3D CAD modeling, featuring a symmetrical structure composed of extruded aluminum profiles and components manufactured via additive manufacturing (3D printing). Locomotion combines DC traction motors and stepper motors controlled via serial communication, enabling controlled laboratory tests and virtual simulations to validate mechanical stability and obstacle traversal capability.

---

## Studio Gallery

<p align="center">
  <img src="docs/images/studio-isometric.jpg" alt="PTLIR Isometric Studio View" width="31%" />
  <img src="docs/images/studio-front.jpg" alt="PTLIR Front Studio View" width="31%" />
  <img src="docs/images/studio-gripper.jpg" alt="PTLIR 3D-Printed Cable Gripper" width="31%" />
</p>

### 3D CAD & Mechanical Design

<p align="center">
  <img src="docs/images/cad-main-frame.jpg" alt="PTLIR CAD Main Frame" width="31%" />
  <img src="docs/images/cad-exploded.jpg" alt="PTLIR Exploded CAD View" width="31%" />
  <img src="docs/images/cad-assembly.jpg" alt="PTLIR Full CAD Assembly" width="31%" />
</p>

---

## Repository Structure

```text
PTLIR-Robot/
├── dissertation/
│   ├── pdf/
│   │   └── PTLIR_Dissertation_Alexandre_Domingues.pdf   # Compacted full dissertation PDF (1.4 MB)
│   ├── latex/                                           # Complete UTFPR-CPGEI LaTeX source & figures
│   └── presentation/
│       └── Apresentacao_Defesa.pptx                     # MSc defense slides
├── firmware/
│   ├── PTLIR/PTLIR.ino                                  # Main Arduino Mega serial controller
│   ├── PTLIR_v1/PTLIR_v1.ino                            # Non-blocking millis() obstacle routine firmware
│   └── Gripper_Test/Gripper_Test.ino                    # Single-axis stepper gripper test sketch
├── hardware/
│   ├── stl/
│   │   ├── robot/                                       # 3D-printable robot chassis, racks, gears & mounts
│   │   └── gripper/                                     # 3D-printable gripper parts & ASM.3mf
│   ├── drawings/                                        # SolidWorks 2D drawings (.SLDDRW) & gripper PDF
│   └── diagrams/                                        # System block diagram & flowchart (.vsdx)
├── docs/
│   └── images/                                          # DSLR studio photos, CAD renders & block diagram
├── CITATION.cff
├── LICENSE
└── README.md
```

---

## Heavy Assets & High-Resolution PDF (GitHub Releases)

To keep this Git repository fast and lightweight, large native SolidWorks CAD assemblies and the high-resolution dissertation PDF are published on **[Release v1.0.0](https://github.com/Wartronick/PTLIR-Robot/releases/tag/v1.0.0)**:

| Asset | Contents |
| :--- | :--- |
| `PTLIR_Dissertation_HighRes.pdf` | Uncompressed high-resolution MSc dissertation PDF (53.6 MB) |
| `PTLIR_SolidWorks_Robot_CAD.zip` | Native SolidWorks `.SLDPRT` / `.SLDASM` files for the robot chassis & hardware |
| `PTLIR_SolidWorks_Gripper_CAD.zip` | Native SolidWorks `.SLDPRT` / `.SLDASM` files for the gripper assembly |

---

## Mechanical & Electrical Architecture

<p align="center">
  <img src="docs/images/studio-electronics.jpg" alt="PTLIR Electronics Bay (Arduino Mega Sensor Shield & L298)" width="48%" />
  <img src="docs/images/block-diagram.jpg" alt="PTLIR System Block Diagram" width="48%" />
</p>

- **Mechanical Topology:** Symmetrical dual-arm/fork suspended structure built from extruded aluminum profiles and 3D-printed (additive manufacturing) gears, racks, mounts, and cable-engaging wheels.
- **Controller:** Arduino Mega (with Sensor Shield v2.0) communicating over USB/Serial at **57600 baud**.
- **Stepper Actuation (6 Axes):** Driven via [`AccelStepper`](https://www.airspayce.com/mikem/arduino/AccelStepper/) in `DRIVER` mode (`maxSpeed = 5000`, `acceleration = 2000`):
  - `motor_1`: Step `22`, Dir `23` (`1500` steps in `PTLIR.ino` / `1000` in `PTLIR_v1.ino`)
  - `motor_2`: Step `24`, Dir `25` (`10000` steps)
  - `motor_3`: Step `26`, Dir `27` (`16000` steps)
  - `motor_4`: Step `28`, Dir `29` (`16000` steps)
  - `motor_5`: Step `30`, Dir `31` (`100` steps)
  - `motor_6`: Step `32`, Dir `33` (`100` steps)
- **DC Traction Motors (2 Axes):** Driven via L298 H-bridge:
  - `DC Motor 1`: `IN1 = 8`, `IN2 = 9`, `ENA (PWM) = 2`
  - `DC Motor 2`: `IN3 = 10`, `IN4 = 11`, `ENB (PWM) = 3`

---

## Firmware & Serial Control Protocol

Upload `firmware/PTLIR/PTLIR.ino` or `firmware/PTLIR_v1/PTLIR_v1.ino` to an Arduino Mega (requires the `AccelStepper` library) and connect via Serial Monitor at **`57600` baud**:

| Key | Action |
| :--- | :--- |
| `1` – `6` | Select Stepper Motor `1` through `6` |
| `7`, `8` | Select DC Traction Motor `1` or `2` |
| `e` | Actuate selected motor in the positive direction |
| `q` | Actuate selected motor in the negative direction |
| `w` | Stop all stepper and DC motors immediately |
| `r` | Trigger preset sequence (`PTLIR.ino`) / start non-blocking `millis()` obstacle routine (`PTLIR_v1.ino`) |
| `t` | Trigger reverse preset sequence (`PTLIR.ino`) / stop routine (`PTLIR_v1.ino`) |

---

## Building the Dissertation (LaTeX)

The dissertation uses the `utfprct` LaTeX class in [`dissertation/latex/`](dissertation/latex/). You can upload the folder directly to Overleaf or compile locally:

```bash
cd dissertation/latex
# On Linux / macOS:
make
# On Windows:
make.bat
```

The main entry point is [`dissertation/latex/utfprct.tex`](dissertation/latex/utfprct.tex) with metadata in [`dissertation/latex/utfprct-dados.tex`](dissertation/latex/utfprct-dados.tex).

---

## Citation

If this work helps your research, please cite it using [`CITATION.cff`](CITATION.cff) or the BibTeX entry below:

```bibtex
@mastersthesis{domingues2025ptlir,
  author  = {Alexandre Domingues},
  title   = {Protótipo Robótico para Navegação em Cabos de Linhas de Transmissão: Concepção e Validação Experimental},
  school  = {Universidade Tecnológica Federal do Paraná (UTFPR), Programa de Pós-Graduação em Engenharia Elétrica e Informática Industrial (CPGEI)},
  year    = {2025},
  month   = {jan},
  address = {Curitiba, PR, Brazil},
  note    = {Advisors: Prof. Dr. André Schneider de Oliveira and Prof. Dr. Ronnier Frates Rohrich. Code and CAD available at \url{https://github.com/Wartronick/PTLIR-Robot}}
}
```

---

## Resumo em Português (PT-BR)

Este repositório reúne a dissertação de mestrado, o código-fonte em LaTeX, a apresentação de defesa, o firmware de controle (Arduino Mega), os modelos 3D para impressão (STL) e os desenhos técnicos do protótipo **PTLIR** (*Protótipo Robótico para Navegação em Cabos de Linhas de Transmissão*).

A dissertação aborda o desenvolvimento de um protótipo robótico voltado à inspeção de linhas de transmissão de energia elétrica, concentrando-se no estudo e validação da topologia mecânica do robô, com ênfase na sua capacidade de movimentação e na transposição de obstáculos estruturais típicos (como espaçadores, isoladores e variações na geometria dos cabos). O protótipo possui estrutura simétrica composta por perfis de alumínio extrudado e componentes produzidos por manufatura aditiva, utilizando motores de corrente contínua e motores de passo comandados via comunicação serial (`57600` bps). Os resultados experimentais e de simulação demonstram que a configuração mecânica adotada é robusta e adequada para futuras aplicações autônomas.

- **PDF da Dissertação (compactado):** [`dissertation/pdf/PTLIR_Dissertation_Alexandre_Domingues.pdf`](dissertation/pdf/PTLIR_Dissertation_Alexandre_Domingues.pdf)
- **PDF em Alta Resolução (53,6 MB) e CADs Nativos SolidWorks:** disponíveis na seção **[Releases (`v1.0.0`)](https://github.com/Wartronick/PTLIR-Robot/releases/tag/v1.0.0)**.
