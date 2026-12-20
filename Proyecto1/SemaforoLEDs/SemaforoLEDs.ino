const int ROJO = 18, AMARILLO = 19, VERDE = 21, BOTON = 33;

volatile bool pidieronCruzar = false;
volatile unsigned long ultimoIrq = 0;

void IRAM_ATTR alBoton() {
  unsigned long ahora = millis();
  if (ahora - ultimoIrq > 50) {      // antirrebote dentro de la ISR
    pidieronCruzar = true;
    ultimoIrq = ahora;
  }
}

enum Estado { S_VERDE, S_AMARILLO, S_ROJO };
Estado estado = S_VERDE;
unsigned long inicio = 0;

void poner(bool r, bool a, bool v) {
  digitalWrite(ROJO, r);
  digitalWrite(AMARILLO, a);
  digitalWrite(VERDE, v);
}

void setup() {
  pinMode(ROJO, OUTPUT);
  pinMode(AMARILLO, OUTPUT);
  pinMode(VERDE, OUTPUT);
  pinMode(BOTON, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(BOTON), alBoton, FALLING);
  poner(0, 0, 1);
  inicio = millis();
}

void loop() {
  unsigned long t = millis() - inicio;
  switch (estado) {
    case S_VERDE:
      if (t >= 8000 || (pidieronCruzar && t >= 3000)) {
        estado = S_AMARILLO; inicio = millis(); poner(0, 1, 0);
      }
      break;
    case S_AMARILLO:
      if (t >= 2000) {
        estado = S_ROJO; inicio = millis(); poner(1, 0, 0);
        pidieronCruzar = false;
      }
      break;
    case S_ROJO:
      if (t >= 6000) {
        estado = S_VERDE; inicio = millis(); poner(0, 0, 1);
      }
      break;
  }
}