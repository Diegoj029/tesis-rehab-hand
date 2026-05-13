/*
  Control cíclico de 5 actuadores lineales Actuonix 12V / 20N
  Arduino Mega 2560 + 5 puentes H con ENABLE
  Sensores: 5 FSR402, uno por actuador

  Lógica:
  - Al iniciar, todos los actuadores se extienden.
  - Después cada actuador trabaja de forma independiente.
  - Cada dedo alterna entre intentar cerrar completamente e intentar abrir completamente.
  - Si un FSR llega a presión máxima, ese dedo abre para liberar presión.
  - Si está cerca de presión máxima, ese dedo se detiene.
  - No hay bloqueo de seguridad por tiempo.
  - El tiempo solo se usa para alternar el ciclo abrir/cerrar, no para bloquear motores.

  Importante:
  - Los actuadores Actuonix suelen tener fin de carrera interno.
  - El Arduino no sabe directamente cuándo llegó al fin de carrera si no hay sensor externo.
  - Por eso se usa un tiempo aproximado de apertura/cierre completa.
*/


// ------------------------------------------------------------
// CONFIGURACIÓN GENERAL
// ------------------------------------------------------------

const int NUM_MOTORES = 5;

const char* nombreMotor[NUM_MOTORES] = {
  "Pulgar",
  "Indice",
  "Medio",
  "Anular",
  "Menique"
};


// ------------------------------------------------------------
// PINOUT DE PUENTES H
// ------------------------------------------------------------

// Pines PWM para ENABLE
const int PIN_ENABLE[NUM_MOTORES] = {
  4, 5, 6, 7, 8
};

// Pines digitales de dirección
const int PIN_IN1[NUM_MOTORES] = {
  40, 42, 44, 46, 48
};

const int PIN_IN2[NUM_MOTORES] = {
  41, 43, 45, 47, 49
};


// ------------------------------------------------------------
// PINOUT DE SENSORES FSR
// ------------------------------------------------------------

const int PIN_FSR[NUM_MOTORES] = {
  A0, A1, A2, A3, A4
};


// ------------------------------------------------------------
// PARÁMETROS DE CONTROL
// ------------------------------------------------------------

const unsigned long TIEMPO_EXTENSION_INICIAL = 6000; // ms

// Estos tiempos son de ciclo, no de seguridad.
// Ajustarlos según la carrera real de los actuadores.
const unsigned long TIEMPO_CIERRE_COMPLETO = 8000;   // ms
const unsigned long TIEMPO_APERTURA_COMPLETA = 8000; // ms

const int PWM_EXTENSION_INICIAL = 220;
const int PWM_RETRACCION_MAX = 170;
const int PWM_APERTURA_MAX = 200;
const int PWM_LIBERACION = 200;

// Debajo de este PWM el actuador puede vibrar o no moverse bien.
const int PWM_MIN_UTIL = 70;


// ------------------------------------------------------------
// CALIBRACIÓN DE SENSORES FSR
// ------------------------------------------------------------

const int FSR_SIN_PRESION[NUM_MOTORES] = {
  150, 150, 150, 150, 150
};

const int FSR_CONTACTO[NUM_MOTORES] = {
  230, 230, 230, 230, 230
};

// Presión máxima
const int FSR_PRESION_MAXIMA[NUM_MOTORES] = {
  450, 450, 450, 450, 450
};

// Histéresis debajo de la presión máxima.
// Entre 410 y 449 se detiene.
// En 450 o más libera presión.
const int FSR_LIBERADO_DE_MAXIMA[NUM_MOTORES] = {
  410, 410, 410, 410, 410
};


// ------------------------------------------------------------
// FILTRADO Y MONITOR SERIAL
// ------------------------------------------------------------

const int NUM_MUESTRAS = 10;
const unsigned long INTERVALO_SERIAL = 500; // ms

unsigned long ultimoReporteSerial = 0;


// ------------------------------------------------------------
// ESTADOS POR MOTOR
// ------------------------------------------------------------

enum EstadoMotor {
  INICIALIZANDO,
  CERRANDO,
  ABRIENDO,
  LIBERANDO_PRESION,
  DETENIDO_CERCA_DEL_MAXIMO
};

EstadoMotor estadoMotor[NUM_MOTORES];


// ------------------------------------------------------------
// VARIABLES DE ESTADO
// ------------------------------------------------------------

int fsrActual[NUM_MOTORES];
int pwmActual[NUM_MOTORES];

unsigned long tiempoInicioEstado[NUM_MOTORES];

bool inicializacionTerminada = false;
unsigned long tiempoInicioSistema = 0;


// ------------------------------------------------------------
// SETUP
// ------------------------------------------------------------

void setup() {
  Serial.begin(115200);

  for (int i = 0; i < NUM_MOTORES; i++) {
    pinMode(PIN_ENABLE[i], OUTPUT);
    pinMode(PIN_IN1[i], OUTPUT);
    pinMode(PIN_IN2[i], OUTPUT);

    detenerMotor(i);

    fsrActual[i] = 0;
    pwmActual[i] = 0;

    estadoMotor[i] = INICIALIZANDO;
    tiempoInicioEstado[i] = millis();
  }

  tiempoInicioSistema = millis();

  Serial.println("Sistema iniciado.");
  Serial.println("Extendiendo los 5 actuadores a posicion inicial...");
  Serial.println();
}


// ------------------------------------------------------------
// LOOP PRINCIPAL
// ------------------------------------------------------------

void loop() {
  actualizarInicializacion();

  for (int motor = 0; motor < NUM_MOTORES; motor++) {
    fsrActual[motor] = leerFSRPromediado(PIN_FSR[motor]);

    if (inicializacionTerminada) {
      actualizarMotor(motor);
    }
  }

  if (millis() - ultimoReporteSerial >= INTERVALO_SERIAL) {
    imprimirEstadoGeneral();
    ultimoReporteSerial = millis();
  }
}


// ------------------------------------------------------------
// INICIALIZACIÓN
// ------------------------------------------------------------

void actualizarInicializacion() {
  if (!inicializacionTerminada) {
    if (millis() - tiempoInicioSistema < TIEMPO_EXTENSION_INICIAL) {
      for (int i = 0; i < NUM_MOTORES; i++) {
        extenderMotor(i, PWM_EXTENSION_INICIAL);
        estadoMotor[i] = INICIALIZANDO;
        pwmActual[i] = PWM_EXTENSION_INICIAL;
      }
    }
    else {
      for (int i = 0; i < NUM_MOTORES; i++) {
        detenerMotor(i);

        // Después de abrir al inicio, comienza el ciclo cerrando.
        estadoMotor[i] = CERRANDO;
        tiempoInicioEstado[i] = millis();
        pwmActual[i] = 0;
      }

      inicializacionTerminada = true;

      Serial.println("Actuadores inicializados.");
      Serial.println("Iniciando ciclo independiente abrir/cerrar por dedo.");
      Serial.println();
    }
  }
}


// ------------------------------------------------------------
// CONTROL PRINCIPAL POR MOTOR
// ------------------------------------------------------------

void actualizarMotor(int motor) {
  /*
    Prioridad 1:
    Paro de emergencia por presión máxima.
    Si llega a presión máxima, abre para liberar.
  */
  if (fsrActual[motor] >= FSR_PRESION_MAXIMA[motor]) {
    cambiarEstado(motor, LIBERANDO_PRESION);
    extenderMotor(motor, PWM_LIBERACION);
    pwmActual[motor] = PWM_LIBERACION;
    return;
  }

  /*
    Prioridad 2:
    Zona cercana al máximo.
    Se detiene para no seguir apretando.
  */
  if (fsrActual[motor] >= FSR_LIBERADO_DE_MAXIMA[motor]) {
    cambiarEstado(motor, DETENIDO_CERCA_DEL_MAXIMO);
    detenerMotor(motor);
    pwmActual[motor] = 0;
    return;
  }

  /*
    Prioridad 3:
    Si venía liberando presión y ya bajó suficiente,
    vuelve a cerrar.
  */
  if (estadoMotor[motor] == LIBERANDO_PRESION ||
      estadoMotor[motor] == DETENIDO_CERCA_DEL_MAXIMO) {
    cambiarEstado(motor, CERRANDO);
  }

  /*
    Prioridad 4:
    Ciclo normal abrir/cerrar.
  */
  if (estadoMotor[motor] == CERRANDO) {
    ejecutarCierre(motor);
  }
  else if (estadoMotor[motor] == ABRIENDO) {
    ejecutarApertura(motor);
  }
}


// ------------------------------------------------------------
// CICLO NORMAL
// ------------------------------------------------------------

void ejecutarCierre(int motor) {
  unsigned long tiempoCerrando = millis() - tiempoInicioEstado[motor];

  if (tiempoCerrando >= TIEMPO_CIERRE_COMPLETO) {
    /*
      Si ya pasó el tiempo necesario para cerrar completamente,
      asumimos que llegó al fin de carrera físico y cambiamos a abrir.
    */
    cambiarEstado(motor, ABRIENDO);
    return;
  }

  int pwmRetraccion = calcularPWMRetraccion(motor, fsrActual[motor]);

  if (pwmRetraccion <= 0) {
    detenerMotor(motor);
    pwmActual[motor] = 0;
  }
  else {
    retraerMotor(motor, pwmRetraccion);
    pwmActual[motor] = pwmRetraccion;
  }
}


void ejecutarApertura(int motor) {
  unsigned long tiempoAbriendo = millis() - tiempoInicioEstado[motor];

  if (tiempoAbriendo >= TIEMPO_APERTURA_COMPLETA) {
    /*
      Si ya pasó el tiempo necesario para abrir completamente,
      asumimos que llegó al fin de carrera físico y cambiamos a cerrar.
    */
    cambiarEstado(motor, CERRANDO);
    return;
  }

  extenderMotor(motor, PWM_APERTURA_MAX);
  pwmActual[motor] = PWM_APERTURA_MAX;
}


// ------------------------------------------------------------
// CAMBIO DE ESTADO
// ------------------------------------------------------------

void cambiarEstado(int motor, EstadoMotor nuevoEstado) {
  if (estadoMotor[motor] != nuevoEstado) {
    estadoMotor[motor] = nuevoEstado;
    tiempoInicioEstado[motor] = millis();
  }
}


// ------------------------------------------------------------
// FUNCIONES DE MOTOR
// ------------------------------------------------------------

void retraerMotor(int motor, int pwm) {
  pwm = constrain(pwm, 0, 255);

  digitalWrite(PIN_IN1[motor], LOW);
  digitalWrite(PIN_IN2[motor], HIGH);

  analogWrite(PIN_ENABLE[motor], pwm);
}


void extenderMotor(int motor, int pwm) {
  pwm = constrain(pwm, 0, 255);

  digitalWrite(PIN_IN1[motor], HIGH);
  digitalWrite(PIN_IN2[motor], LOW);

  analogWrite(PIN_ENABLE[motor], pwm);
}


void detenerMotor(int motor) {
  analogWrite(PIN_ENABLE[motor], 0);

  digitalWrite(PIN_IN1[motor], LOW);
  digitalWrite(PIN_IN2[motor], LOW);
}


// ------------------------------------------------------------
// CÁLCULO DE PWM SEGÚN PRESIÓN
// ------------------------------------------------------------

int calcularPWMRetraccion(int motor, int fsr) {
  if (fsr < FSR_CONTACTO[motor]) {
    return PWM_RETRACCION_MAX;
  }

  int pwm = map(
    fsr,
    FSR_CONTACTO[motor],
    FSR_PRESION_MAXIMA[motor],
    PWM_RETRACCION_MAX,
    0
  );

  pwm = constrain(pwm, 0, PWM_RETRACCION_MAX);

  if (pwm > 0 && pwm < PWM_MIN_UTIL) {
    pwm = 0;
  }

  return pwm;
}


// ------------------------------------------------------------
// LECTURA DE SENSOR FSR
// ------------------------------------------------------------

int leerFSRPromediado(int pinFSR) {
  long suma = 0;

  for (int i = 0; i < NUM_MUESTRAS; i++) {
    suma += analogRead(pinFSR);
    delay(1);
  }

  return suma / NUM_MUESTRAS;
}


// ------------------------------------------------------------
// MONITOR SERIAL
// ------------------------------------------------------------

void imprimirEstadoGeneral() {
  Serial.println("--------------- ESTADO DEL SISTEMA ---------------");

  for (int i = 0; i < NUM_MOTORES; i++) {
    Serial.print(nombreMotor[i]);

    Serial.print(" | FSR: ");
    Serial.print(fsrActual[i]);

    Serial.print(" | Estado: ");
    Serial.print(nombreEstado(estadoMotor[i]));

    Serial.print(" | PWM: ");
    Serial.print(pwmActual[i]);

    Serial.print(" | Tiempo estado: ");
    Serial.print((millis() - tiempoInicioEstado[i]) / 1000.0, 2);
    Serial.println(" s");
  }

  Serial.println("---------------------------------------------------");
  Serial.println();
}


const char* nombreEstado(EstadoMotor estado) {
  switch (estado) {
    case INICIALIZANDO:
      return "INICIALIZANDO";

    case CERRANDO:
      return "CERRANDO / RETRAYENDO";

    case ABRIENDO:
      return "ABRIENDO / EXTENDIENDO";

    case LIBERANDO_PRESION:
      return "LIBERANDO PRESION";

    case DETENIDO_CERCA_DEL_MAXIMO:
      return "DETENIDO CERCA DEL MAXIMO";

    default:
      return "ESTADO DESCONOCIDO";
  }
}