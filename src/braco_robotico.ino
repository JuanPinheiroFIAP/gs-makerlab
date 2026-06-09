// ============================================================
// BRAÇO ROBÓTICO ESPACIAL — GS MakerLab
// Docking & Retrieval | Microgravidade
// ============================================================
// Componentes:
//   - Arduino Uno R3
//   - Servo 1 (elo vertical)  → pino D6
//   - Servo 2 (garra)         → pino D9
//   - LED de status           → pino D13 (com R1 1kΩ)
//   - Fonte de bancada        → 5V (pinos PWR do simulador)
//
// Comandos via Monitor Serial (9600 baud):
//   U → sobe o braço   (Servo 1: 0° → 90°)
//   D → desce o braço  (Servo 1: 90° → 0°)
//   O → abre a garra   (Servo 2: 90° → 150°)
//   C → fecha a garra  (Servo 2: 150° → 90°)
// ============================================================

#include <Servo.h>

// ---------- Pinos ----------
const int PINO_SERVO_BRACO  = 6;   // Servo 1 — elo vertical
const int PINO_SERVO_GARRA  = 9;   // Servo 2 — garra
const int PINO_LED          = 13;  // LED de status

// ---------- Objetos Servo ----------
Servo servoBraco;
Servo servoGarra;

// ---------- Ângulos iniciais ----------
int anguloBraco = 0;    // braço começa recolhido
int anguloGarra = 90;   // garra começa fechada (posição neutra)

// ---------- Limites de movimento ----------
const int BRACO_MIN  = 0;
const int BRACO_MAX  = 90;
const int GARRA_FECHADA = 90;
const int GARRA_ABERTA  = 150;
const int PASSO         = 10;   // graus por comando

// ============================================================
// SETUP
// ============================================================
void setup() {
  Serial.begin(9600);

  // Inicializa servos
  servoBraco.attach(PINO_SERVO_BRACO);
  servoGarra.attach(PINO_SERVO_GARRA);

  // Posição inicial
  servoBraco.write(anguloBraco);
  servoGarra.write(anguloGarra);

  // LED de status
  pinMode(PINO_LED, OUTPUT);
  digitalWrite(PINO_LED, HIGH); // LED aceso = sistema ativo

  // Mensagem de boas-vindas
  Serial.println("============================================");
  Serial.println(" BRACO ROBOTICO ESPACIAL — GS MakerLab");
  Serial.println(" Docking & Retrieval | Microgravidade");
  Serial.println("============================================");
  Serial.println(" Comandos disponiveis:");
  Serial.println("   U → Sobe o braco   (servo 1)");
  Serial.println("   D → Desce o braco  (servo 1)");
  Serial.println("   O → Abre a garra   (servo 2)");
  Serial.println("   C → Fecha a garra  (servo 2)");
  Serial.println("============================================");
  Serial.print(" Braco: "); Serial.print(anguloBraco); Serial.println(" graus");
  Serial.print(" Garra: "); Serial.print(anguloGarra); Serial.println(" graus");
  Serial.println("============================================");
}

// ============================================================
// LOOP PRINCIPAL
// ============================================================
void loop() {
  if (Serial.available() > 0) {
    char cmd = Serial.read();

    // Ignora caracteres de controle (Enter, espaço)
    if (cmd == '\n' || cmd == '\r' || cmd == ' ') return;

    // Pisca LED ao receber comando
    piscarLED(1);

    // Processa comando
    switch (cmd) {

      // --- U: Sobe o braço ---
      case 'U':
      case 'u':
        if (anguloBraco + PASSO <= BRACO_MAX) {
          anguloBraco += PASSO;
          moverServo(servoBraco, anguloBraco);
          Serial.print("[U] Braco subindo → ");
          Serial.print(anguloBraco);
          Serial.println(" graus");
        } else {
          Serial.println("[U] LIMITE maximo atingido (90 graus)");
        }
        break;

      // --- D: Desce o braço ---
      case 'D':
      case 'd':
        if (anguloBraco - PASSO >= BRACO_MIN) {
          anguloBraco -= PASSO;
          moverServo(servoBraco, anguloBraco);
          Serial.print("[D] Braco descendo → ");
          Serial.print(anguloBraco);
          Serial.println(" graus");
        } else {
          Serial.println("[D] LIMITE minimo atingido (0 graus)");
        }
        break;

      // --- O: Abre a garra ---
      case 'O':
      case 'o':
        anguloGarra = GARRA_ABERTA;
        moverServo(servoGarra, anguloGarra);
        Serial.print("[O] Garra aberta → ");
        Serial.print(anguloGarra);
        Serial.println(" graus");
        break;

      // --- C: Fecha a garra ---
      case 'C':
      case 'c':
        anguloGarra = GARRA_FECHADA;
        moverServo(servoGarra, anguloGarra);
        Serial.print("[C] Garra fechada → ");
        Serial.print(anguloGarra);
        Serial.println(" graus");
        break;

      // --- Comando desconhecido ---
      default:
        Serial.print("[?] Comando desconhecido: '");
        Serial.print(cmd);
        Serial.println("' | Use: U D O C");
        break;
    }
  }
}

// ============================================================
// FUNÇÕES AUXILIARES
// ============================================================

// Move servo suavemente, grau a grau
void moverServo(Servo &servo, int alvo) {
  int atual = servo.read();
  int direcao = (alvo > atual) ? 1 : -1;

  for (int pos = atual; pos != alvo; pos += direcao) {
    servo.write(pos);
    delay(15); // velocidade do movimento (ms por grau)
  }
  servo.write(alvo); // garante posição final exata
}

// Pisca o LED n vezes
void piscarLED(int n) {
  for (int i = 0; i < n; i++) {
    digitalWrite(PINO_LED, LOW);
    delay(80);
    digitalWrite(PINO_LED, HIGH);
    delay(80);
  }
}
