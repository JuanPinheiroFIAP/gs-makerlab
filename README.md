# 🦾 Braço Robótico Espacial

> **GS MakerLab** | Manipulação de carga em microgravidade com Arduino e servomotores

---

## 👥 Identificação

| Campo | Informação |
|---|---|
| **Projeto** | Braço Robótico de Coleta de Amostras — Docking & Retrieval |
| **Disciplina** | MakerLab |
| **Tema** | Manipulação em Microgravidade (Indústria Espacial) |
| **Software 3D** | OpenSCAD |

---

## 🔗 Acesso ao Simulador

**Tinkercad (público):** [https://www.tinkercad.com/things/bfcG4CZPsC6-gs-makerlab](https://www.tinkercad.com/things/bfcG4CZPsC6-gs-makerlab)

---

## 🗂️ Estrutura do Repositório

```
gs-makerlab/
├── src/
│   └── braco_robotico.ino      # Código Arduino
├── model/
│   ├── braco_robotico.scad     # Projeto nativo OpenSCAD
│   └── braco_robotico.stl      # Exportação universal (STL)
├── images/
│   ├── modelo_3d.png           # Render do modelo no OpenSCAD
│   └── circuito_tinkercad.png  # Print do circuito simulado
└── README.md
```

---

## ⚡ Especificações Técnicas

### Pinagem Arduino Uno

| Componente | Pino Arduino | Função |
|---|---|---|
| Servo 1 — elo vertical | **D6** | Controla subida/descida do braço (U / D) |
| Servo 2 — garra | **D9** | Controla abertura/fechamento (O / C) |
| LED de status | **D13** | Indica sistema ativo (aceso) / comando recebido (pisca) |
| Resistor R1 1kΩ | D13 → LED | Limita corrente do LED |

### Alimentação

| Parâmetro | Valor |
|---|---|
| Fonte de bancada | **5V** (configurada no simulador) |
| Corrente máxima estimada | ~500 mA (2 servos + Arduino) |
| Tensão servos SG90 | 4.8V – 6V (operado a 5V) |

> ⚠️ Os servos são alimentados diretamente pela fonte de 5V, **não** pelo pino 5V do Arduino, evitando sobrecarga na placa.

---

## 🎮 Guia de Operação — Monitor Serial

### Como abrir o Monitor Serial

1. Abra o **Arduino IDE** (ou use o Tinkercad/Wokwi)
2. Conecte o Arduino ou inicie a simulação
3. Clique em **Ferramentas → Monitor Serial** (ou `Ctrl+Shift+M`)
4. Configure o baud rate para **9600**
5. Certifique-se de que o campo de envio está em **"Sem final de linha"** ou **"Nova linha"**

### Comandos disponíveis

| Comando | Ação | Servo | Ângulo resultante |
|---|---|---|---|
| `U` | **Up** — Sobe o braço | Servo 1 (D6) | +10° por comando (máx. 90°) |
| `D` | **Down** — Desce o braço | Servo 1 (D6) | −10° por comando (mín. 0°) |
| `O` | **Open** — Abre a garra | Servo 2 (D9) | 90° → 150° |
| `C` | **Close** — Fecha a garra | Servo 2 (D9) | 150° → 90° |

> Comandos aceitam maiúsculas ou minúsculas (`U` = `u`).

### Sequência típica de captura de amostra

```
1. D D D     → desce o braço até a amostra
2. O         → abre a garra
3. C         → fecha e captura a amostra
4. U U U     → sobe o braço com a amostra
```

### Exemplo de saída no Monitor Serial

```
============================================
 BRACO ROBOTICO ESPACIAL — GS MakerLab
 Docking & Retrieval | Microgravidade
============================================
 Comandos disponiveis:
   U → Sobe o braco   (servo 1)
   D → Desce o braco  (servo 1)
   O → Abre a garra   (servo 2)
   C → Fecha a garra  (servo 2)
============================================
[U] Braco subindo → 10 graus
[U] Braco subindo → 20 graus
[O] Garra aberta → 150 graus
[C] Garra fechada → 90 graus
[D] Braco descendo → 10 graus
```

---

## 🖨️ Modelo 3D — OpenSCAD

### Software utilizado

**OpenSCAD** (versão 2021.01 ou superior) — software livre de modelagem 3D paramétrica baseado em código.

### Variáveis principais (ajustáveis)

```scad
// Dimensões do servo SG90 — altere para outros servos
servo_x = 23;    // largura (mm)
servo_y = 12.5;  // profundidade (mm)
servo_z = 22.5;  // altura (mm)

// Dimensões do Arduino Uno
ard_x = 69;
ard_y = 53;
ard_z = 2;

// Dimensões da bateria 9V
bat_x = 48;
bat_y = 26;
bat_z = 17;
```

### Peças do modelo

| Peça | Descrição | Cor no render |
|---|---|---|
| Base hexagonal | Suporte principal com encaixe Servo 1 | Azul |
| Elo vertical | Braço principal oco com encaixe Servo 2 no topo | Verde |
| Elo horizontal | Viga de extensão com pino de articulação | Laranja |
| Garra espacial | Suporte Servo 3 com 2 dedos ±20° | Vermelho |
| Painéis solares ×2 | Placas com grade de células (tema espacial) | Azul escuro |

### Como renderizar no OpenSCAD

```
1. Abra o arquivo braco_robotico.scad no OpenSCAD
2. Pressione F5 → preview rápido (colorido)
3. Pressione F6 → render completo (para exportar STL)
4. File → Export → Export as STL...
```

### Isolar peças individuais

No final do arquivo `.scad`, comente a montagem completa e descomente a peça desejada:

```scad
// Descomente apenas UMA linha:
// base_espacial();
// elo_vertical();
// elo_horizontal();
// garra();
// painel();
```

---

## 🔌 Diagrama de Ligações

```
Fonte 5V ──────────────────────────────────────────┐
                                                   │
         ┌─────────────────────────────────────┐   │
         │           Arduino Uno               │   │
         │                                     │   │
5V ──────┤ 5V                                  │   │
GND ─────┤ GND                                 │   │
         │                                     │   │
         │ D6  ──── SIG Servo 1 (elo)          │   │
         │ D9  ──── SIG Servo 2 (garra)        │   │
         │ D13 ──── R1 1kΩ ──── LED (+) ── GND │   │
         └─────────────────────────────────────┘   │
                                                   │
Servo 1: PWR ──────────────────────────────────────┤
Servo 2: PWR ──────────────────────────────────────┘
Servo 1: GND ──── GND comum
Servo 2: GND ──── GND comum
```

---

## 📐 Contexto do Projeto

O braço robótico foi projetado para operar em ambiente de **microgravidade**, inspirado em sistemas de docking e recuperação de amostras em órbita. O design hexagonal da base oferece estabilidade em qualquer orientação, e os painéis solares reforçam o tema espacial.

A garra utiliza dois dedos convergentes em ângulos de ±20°, permitindo capturar objetos de formatos variados com um único servo, minimizando massa e complexidade mecânica requisito fundamental em missões espaciais.
