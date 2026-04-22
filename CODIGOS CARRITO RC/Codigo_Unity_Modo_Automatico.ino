// ═══════════════════════════════════════
//   MODO AUTOMÁTICO — Control por sensor
//   Acerca la mano → arranca
//   Acerca la mano → para
// ═══════════════════════════════════════

#define IN1 8
#define IN2 9
#define IN3 10
#define IN4 11
#define ENA 5
#define ENB 6
#define TRIG 2
#define ECHO 3

// ── Calibración de velocidad ──
#define VEL_IZQ      255
#define VEL_DER      255
#define VEL_GIRO_IZQ 180
#define VEL_GIRO_DER 230
// ─────────────────────────────

bool carroEncendido     = false;
bool manoDetectadaAntes = false;
unsigned long tiempoUltimoToggle = 0;

void setup() {
  Serial.begin(9600);
  pinMode(IN1, OUTPUT); pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT); pinMode(IN4, OUTPUT);
  pinMode(ENA, OUTPUT); pinMode(ENB, OUTPUT);
  pinMode(TRIG, OUTPUT); pinMode(ECHO, INPUT);
  detener();
  Serial.println("MODO: AUTOMATICO");
}

void loop() {
  long distancia = medirDistancia();
  bool manoCerca = (distancia > 0 && distancia < 15);

  Serial.print("cm: "); Serial.println(distancia);

  if (manoCerca && !manoDetectadaAntes) {
    if (millis() - tiempoUltimoToggle > 500) {
      carroEncendido = !carroEncendido;
      tiempoUltimoToggle = millis();
      if (!carroEncendido) {
        detener();
        Serial.println("CARRO: PARADO");
      } else {
        Serial.println("CARRO: AVANZANDO");
      }
    }
  }

  manoDetectadaAntes = manoCerca;

  if (carroEncendido) {
    avanzar();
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

long medirDistancia() {
  digitalWrite(TRIG, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG, LOW);
  long duracion = pulseIn(ECHO, HIGH, 30000);
  if (duracion == 0) return -1;
  return duracion * 0.034 / 2;
}