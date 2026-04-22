// ═══════════════════════════════════════
//   MODO RC — Control desde Unity
//   W = avanzar   S = retroceder
//   A = izquierda D = derecha
//   Soltar tecla  = detener
// ═══════════════════════════════════════

#define IN1 8
#define IN2 9
#define IN3 10
#define IN4 11
#define ENA 5
#define ENB 6

// ── Calibración de velocidad ──
#define VEL_IZQ      255
#define VEL_DER      255 
#define VEL_GIRO_IZQ 230
#define VEL_GIRO_DER 230
// ─────────────────────────────

void setup() {
  Serial.begin(9600);
  pinMode(IN1, OUTPUT); pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT); pinMode(IN4, OUTPUT);
  pinMode(ENA, OUTPUT); pinMode(ENB, OUTPUT);
  detener();
  Serial.println("MODO: RC — Esperando comandos...");
}

void loop() {
  if (Serial.available()) {
    char comando = Serial.read();
    switch (comando) {
      case 'F': avanzar();        Serial.println("CMD: AVANZAR");   break;
      case 'B': retroceder();     Serial.println("CMD: RETROCEDER"); break;
      case 'L': girarIzquierda(); Serial.println("CMD: IZQUIERDA"); break;
      case 'R': girarDerecha();   Serial.println("CMD: DERECHA");   break;
      case 'S': detener();        Serial.println("CMD: STOP");      break;
    }
  }
}

void avanzar() {
  digitalWrite(IN1, HIGH); digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH); digitalWrite(IN4, LOW);
  analogWrite(ENA, VEL_IZQ);
  analogWrite(ENB, VEL_DER);
}

void retroceder() {
  digitalWrite(IN1, LOW);  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW);  digitalWrite(IN4, HIGH);
  analogWrite(ENA, VEL_IZQ);
  analogWrite(ENB, VEL_DER);
}

void girarDerecha() {
  digitalWrite(IN1, HIGH); digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);  digitalWrite(IN4, HIGH);
  analogWrite(ENA, VEL_GIRO_IZQ);
  analogWrite(ENB, VEL_GIRO_DER);
}

void girarIzquierda() {
  digitalWrite(IN1, LOW);  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH); digitalWrite(IN4, LOW);
  analogWrite(ENA, VEL_GIRO_DER);
  analogWrite(ENB, VEL_GIRO_IZQ);
}

void detener() {
  digitalWrite(IN1, LOW); digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW); digitalWrite(IN4, LOW);
  analogWrite(ENA, 0);    analogWrite(ENB, 0);
}