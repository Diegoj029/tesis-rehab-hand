/*
  PRUEBA ADAPTATIVA PARA DEDO ÍNDICE
  Tesis Nuria - Actuador lineal Actuonix 12V / 20N
  Arduino Mega 2560 + puente H con ENABLE + FSR402

  Objetivo:
  - Controlar únicamente el dedo índice.
  - Abrir completamente el actuador al inicio.
  - Cerrar hasta alcanzar un umbral de fuerza definido por el FSR.
  - Guardar el tiempo que tardó en llegar a ese umbral.
  - Usar ese tiempo como aproximación de distancia/rango funcional.
  - Repetir 5 ciclos:
        abrir durante el tiempo medido
        esperar 0.5 segundos
        cerrar durante el tiempo medido
        esperar 0.5 segundos
  - Después de 5 ciclos, volver a medir el rango.
*/


// ============================================================
// PINOUT DEL DEDO ÍNDICE
// ============================================================

const int PIN_ENABLE = 6;   // PWM del puente H
const int PIN_IN1 = 42;     // Dirección 1
const int PIN_IN2 = 43;     // Dirección 2

const int PIN_FSR = A1;     // Sensor FSR del índice


// ============================================================
// PARÁMETROS DE CONTROL
// ============================================================

const int PWM_CIERRE = 170;
const int PWM_APERTURA = 200;

// Antes estaba en 8000 ms.
// Ahora queda en 4000 ms.
const unsigned long TIEMPO_APERTURA_REFERENCIA = 4000; // ms

// Antes estaba en 8000 ms.
// Ahora queda en 4000 ms.
const unsigned long TIEMPO_MEDICION_MAXIMO = 4000; // ms

// Tiempo mínimo guardado.
// Evita que por ruido se registre una distancia casi cero.
const unsigned long TIEMPO_MINIMO_UTIL = 300; // ms

// Espera fija entre movimientos.
// Siempre medio segundo.
const unsigned long TIEMPO_ESPERA_FIJO = 500; // ms

// Número de ciclos antes de volver a medir.
const int CICLOS_ENTRE_MEDICION = 5;


// ============================================================
// CALIBRACIÓN DEL FSR
// ============================================================

const int FSR_UMBRAL_FUERZA = 190;

// Si el umbral es 190 y el margen es 40,
// libera hasta que el FSR baje a 150.
const int FSR_MARGEN_LIBERACION = 40;


// ============================================================
// MONITOR SERIAL
// ============================================================

const unsigned long INTERVALO_SERIAL = 500; // ms
unsigned long ultimoReporteSerial = 0;


// ============================================================
// FILTRADO DEL SENSOR
// ============================================================

const int NUM_MUESTRAS_FSR = 10;


// ============================================================
// ESTADOS DE LA PRUEBA
// ============================================================

enum EstadoPrueba {
  ABRIENDO_REFERENCIA,
  PAUSA_ANTES_MEDICION,
  MIDIENDO_CIERRE,
  PAUSA_DESPUES_MEDICION,
  CICLO_ABRIENDO,
  PAUSA_ABIERTO,
  CICLO_CERRANDO,
  PAUSA_CERRADO,
  LIBERANDO_PRESION
};

EstadoPrueba estadoActual = ABRIENDO_REFERENCIA;


// ============================================================
// VARIABLES DE LA PRUEBA
// ============================================================

unsigned long tiempoInicioEstado = 0;
unsigned long tiempoInicioMedicion = 0;
unsigned long tiempoMedido = 1000;

int ciclosCompletados = 0;

int fsrActual = 0;
int pwmActual = 0;


// ============================================================
// SETUP
// ============================================================

void setup() {
  Serial.begin(115200);

  pinMode(PIN_ENABLE, OUTPUT);
  pinMode(PIN_IN1, OUTPUT);
  pinMode(PIN_IN2, OUTPUT);

  detenerMotor();

  tiempoInicioEstado = millis();

  Serial.println();
  Serial.println("==================================================");
  Serial.println("PRUEBA ADAPTATIVA - DEDO INDICE");
  Serial.println("Arduino Mega 2560 + Actuonix + MX1508 + FSR402");
  Serial.println("==================================================");
  Serial.println();

  Serial.println("Iniciando prueba...");
  Serial.println("Primero se abrira el dedo indice completamente.");
  Serial.println();
}


// ============================================================
// LOOP PRINCIPAL
// ============================================================

void loop() {
  fsrActual = leerFSRPromediado();

  actualizarPrueba();

  if (millis() - ultimoReporteSerial >= INTERVALO_SERIAL) {
    imprimirEstado();
    ultimoReporteSerial = millis();
  }
}


// ============================================================
// CONTROL PRINCIPAL DE LA PRUEBA
// ============================================================

void actualizarPrueba() {
  unsigned long ahora = millis();
  unsigned long tiempoEnEstado = ahora - tiempoInicioEstado;

  int umbralLiberacion = FSR_UMBRAL_FUERZA - FSR_MARGEN_LIBERACION;

  if (umbralLiberacion < 0) {
    umbralLiberacion = 0;
  }

  switch (estadoActual) {

    // --------------------------------------------------------
    // 1. Abrir completamente para partir de referencia
    // --------------------------------------------------------
    case ABRIENDO_REFERENCIA:
      abrirMotor(PWM_APERTURA);
      pwmActual = PWM_APERTURA;

      if (tiempoEnEstado >= TIEMPO_APERTURA_REFERENCIA) {
        detenerMotor();
        pwmActual = 0;
        cambiarEstado(PAUSA_ANTES_MEDICION);
      }
      break;


    // --------------------------------------------------------
    // 2. Pausa fija antes de medir
    // --------------------------------------------------------
    case PAUSA_ANTES_MEDICION:
      detenerMotor();
      pwmActual = 0;

      if (tiempoEnEstado >= TIEMPO_ESPERA_FIJO) {
        tiempoInicioMedicion = millis();
        cambiarEstado(MIDIENDO_CIERRE);
      }
      break;


    // --------------------------------------------------------
    // 3. Cerrar hasta alcanzar el umbral de fuerza
    // --------------------------------------------------------
    case MIDIENDO_CIERRE: {
      unsigned long tiempoMidiendo = ahora - tiempoInicioMedicion;

      cerrarMotor(PWM_CIERRE);
      pwmActual = PWM_CIERRE;

      if (fsrActual >= FSR_UMBRAL_FUERZA) {
        detenerMotor();
        pwmActual = 0;

        tiempoMedido = tiempoMidiendo;

        if (tiempoMedido < TIEMPO_MINIMO_UTIL) {
          tiempoMedido = TIEMPO_MINIMO_UTIL;
        }

        ciclosCompletados = 0;

        cambiarEstado(PAUSA_DESPUES_MEDICION);
      }
      else if (tiempoMidiendo >= TIEMPO_MEDICION_MAXIMO) {
        detenerMotor();
        pwmActual = 0;

        tiempoMedido = TIEMPO_MEDICION_MAXIMO;
        ciclosCompletados = 0;

        cambiarEstado(PAUSA_DESPUES_MEDICION);
      }

      break;
    }


    // --------------------------------------------------------
    // 4. Pausa fija después de medir
    // --------------------------------------------------------
    case PAUSA_DESPUES_MEDICION:
      detenerMotor();
      pwmActual = 0;

      if (tiempoEnEstado >= TIEMPO_ESPERA_FIJO) {
        cambiarEstado(CICLO_ABRIENDO);
      }
      break;


    // --------------------------------------------------------
    // 5. Abrir durante el tiempo medido
    // --------------------------------------------------------
    case CICLO_ABRIENDO:
      abrirMotor(PWM_APERTURA);
      pwmActual = PWM_APERTURA;

      if (tiempoEnEstado >= tiempoMedido) {
        detenerMotor();
        pwmActual = 0;
        cambiarEstado(PAUSA_ABIERTO);
      }
      break;


    // --------------------------------------------------------
    // 6. Pausa fija después de abrir
    // --------------------------------------------------------
    case PAUSA_ABIERTO:
      detenerMotor();
      pwmActual = 0;

      if (tiempoEnEstado >= TIEMPO_ESPERA_FIJO) {
        cambiarEstado(CICLO_CERRANDO);
      }
      break;


    // --------------------------------------------------------
    // 7. Cerrar durante el tiempo medido
    // --------------------------------------------------------
    case CICLO_CERRANDO:
      if (fsrActual >= FSR_UMBRAL_FUERZA) {
        detenerMotor();
        pwmActual = 0;
        cambiarEstado(LIBERANDO_PRESION);
        break;
      }

      cerrarMotor(PWM_CIERRE);
      pwmActual = PWM_CIERRE;

      if (tiempoEnEstado >= tiempoMedido) {
        detenerMotor();
        pwmActual = 0;

        ciclosCompletados++;

        cambiarEstado(PAUSA_CERRADO);
      }
      break;


    // --------------------------------------------------------
    // 8. Pausa fija después de cerrar
    // --------------------------------------------------------
    case PAUSA_CERRADO:
      detenerMotor();
      pwmActual = 0;

      if (tiempoEnEstado >= TIEMPO_ESPERA_FIJO) {

        if (ciclosCompletados >= CICLOS_ENTRE_MEDICION) {
          cambiarEstado(ABRIENDO_REFERENCIA);
        }
        else {
          cambiarEstado(CICLO_ABRIENDO);
        }
      }
      break;


    // --------------------------------------------------------
    // 9. Abrir para liberar presión
    // --------------------------------------------------------
    case LIBERANDO_PRESION:
      abrirMotor(PWM_APERTURA);
      pwmActual = PWM_APERTURA;

      if (fsrActual <= umbralLiberacion) {
        detenerMotor();
        pwmActual = 0;

        ciclosCompletados++;

        cambiarEstado(PAUSA_CERRADO);
      }

      /*
        Protección:
        Si el sensor no baja por ruido o mala lectura,
        no se queda liberando indefinidamente.
        Usa el mismo tiempo medido como límite de liberación.
      */
      else if (tiempoEnEstado >= tiempoMedido) {
        detenerMotor();
        pwmActual = 0;

        ciclosCompletados++;

        cambiarEstado(PAUSA_CERRADO);
      }
      break;
  }
}


// ============================================================
// CAMBIO DE ESTADO
// ============================================================

void cambiarEstado(EstadoPrueba nuevoEstado) {
  estadoActual = nuevoEstado;
  tiempoInicioEstado = millis();
}


// ============================================================
// FUNCIONES DE MOTOR
// ============================================================

void abrirMotor(int pwm) {
  pwm = constrain(pwm, 0, 255);

  digitalWrite(PIN_IN1, HIGH);
  digitalWrite(PIN_IN2, LOW);

  analogWrite(PIN_ENABLE, pwm);
}


void cerrarMotor(int pwm) {
  pwm = constrain(pwm, 0, 255);

  digitalWrite(PIN_IN1, LOW);
  digitalWrite(PIN_IN2, HIGH);

  analogWrite(PIN_ENABLE, pwm);
}


void detenerMotor() {
  analogWrite(PIN_ENABLE, 0);

  digitalWrite(PIN_IN1, LOW);
  digitalWrite(PIN_IN2, LOW);
}


// ============================================================
// LECTURA DEL SENSOR FSR
// ============================================================

int leerFSRPromediado() {
  long suma = 0;

  for (int i = 0; i < NUM_MUESTRAS_FSR; i++) {
    suma += analogRead(PIN_FSR);
    delay(1);
  }

  return suma / NUM_MUESTRAS_FSR;
}


// ============================================================
// MONITOR SERIAL
// ============================================================

void imprimirEstado() {
  Serial.println("------------- PRUEBA ADAPTATIVA INDICE -------------");

  Serial.print("FSR: ");
  Serial.print(fsrActual);

  Serial.print(" | Estado: ");
  Serial.print(nombreEstado(estadoActual));

  Serial.print(" | Tiempo medido: ");
  Serial.print(tiempoMedido / 1000.0, 2);
  Serial.print(" s");

  Serial.print(" | Ciclo: ");
  Serial.print(ciclosCompletados);
  Serial.print("/");
  Serial.print(CICLOS_ENTRE_MEDICION);

  Serial.print(" | Espera fija: ");
  Serial.print(TIEMPO_ESPERA_FIJO / 1000.0, 1);
  Serial.print(" s");

  Serial.print(" | PWM: ");
  Serial.println(pwmActual);

  Serial.println("-----------------------------------------------------");
  Serial.println();
}


const char* nombreEstado(EstadoPrueba estado) {
  switch (estado) {
    case ABRIENDO_REFERENCIA:
      return "ABRIENDO REFERENCIA";

    case PAUSA_ANTES_MEDICION:
      return "PAUSA FIJA ANTES MEDICION";

    case MIDIENDO_CIERRE:
      return "MIDIENDO CIERRE HASTA UMBRAL";

    case PAUSA_DESPUES_MEDICION:
      return "PAUSA FIJA DESPUES MEDICION";

    case CICLO_ABRIENDO:
      return "CICLO ABRIENDO";

    case PAUSA_ABIERTO:
      return "PAUSA FIJA ABIERTO";

    case CICLO_CERRANDO:
      return "CICLO CERRANDO";

    case PAUSA_CERRADO:
      return "PAUSA FIJA CERRADO";

    case LIBERANDO_PRESION:
      return "LIBERANDO PRESION";

    default:
      return "ESTADO DESCONOCIDO";
  }
}