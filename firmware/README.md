# Firmware

Esta carpeta contiene los tres sketches de Arduino utilizados durante el desarrollo y las pruebas del dispositivo rehabilitador.

> Para una descripción completa del sistema, el cableado y la calibración, consulta el [README principal del repositorio](../README.md).

---

## Sketches

| Carpeta | Propósito | Placa objetivo |
|---|---|---|
| [`tesisNuria/`](tesisNuria/) | **Firmware principal.** Controla los 5 dedos de forma independiente con lógica de seguridad por umbrales de FSR. | Arduino Mega 2560 |
| [`pruebaGuardadoMovimiento/`](pruebaGuardadoMovimiento/) | **Prueba adaptativa por ciclos** (solo dedo índice). Mide el tiempo hasta un umbral de fuerza y lo reutiliza para 5 ciclos consecutivos. | Arduino Mega 2560 |
| [`pruebaSensorFSR/`](pruebaSensorFSR/) | **Caracterización de un FSR402.** Imprime por serie el valor crudo y el voltaje estimado. Útil para calibrar resistencias y umbrales. | Cualquier Arduino |

---

## Compilación

### Con el Arduino IDE

1. Abre el `.ino` correspondiente.
2. Selecciona **Tools → Board → Arduino Mega 2560** (excepto para `pruebaSensorFSR`, que es compatible con cualquier Arduino).
3. Selecciona el puerto serie y carga el sketch.
4. Abre el monitor serie a **115200 baudios**.

### Con `arduino-cli`

```bash
arduino-cli core install arduino:avr

arduino-cli compile --fqbn arduino:avr:mega tesisNuria
arduino-cli upload  --fqbn arduino:avr:mega -p <PUERTO> tesisNuria

arduino-cli compile --fqbn arduino:avr:mega pruebaGuardadoMovimiento
arduino-cli upload  --fqbn arduino:avr:mega -p <PUERTO> pruebaGuardadoMovimiento

arduino-cli compile --fqbn arduino:avr:mega pruebaSensorFSR
arduino-cli upload  --fqbn arduino:avr:mega -p <PUERTO> pruebaSensorFSR
```

En Windows, `<PUERTO>` suele ser `COM3`, `COM4`, etc.; en Linux/macOS, `/dev/ttyACM0`, `/dev/cu.usbmodem*`, etc.

---

## Parámetros clave del firmware principal

Estos valores en [`tesisNuria/tesisNuria.ino`](tesisNuria/tesisNuria.ino) son los que **conviene revisar primero** al replicar el sistema:

```cpp
const unsigned long TIEMPO_EXTENSION_INICIAL = 6000; // ms — extensión inicial al arrancar
const unsigned long TIEMPO_CIERRE_COMPLETO    = 8000; // ms — duración aproximada del cierre
const unsigned long TIEMPO_APERTURA_COMPLETA  = 8000; // ms — duración aproximada de la apertura

const int PWM_EXTENSION_INICIAL = 220;  // arranque inicial
const int PWM_RETRACCION_MAX    = 170;  // PWM máximo al cerrar
const int PWM_APERTURA_MAX      = 200;  // PWM al abrir
const int PWM_MIN_UTIL          = 70;   // bajo este valor el actuador puede vibrar
```

Los **umbrales de FSR** (`FSR_SIN_PRESION`, `FSR_CONTACTO`, `FSR_PRESION_MAXIMA`,
`FSR_LIBERADO_DE_MAXIMA`) **deben recalibrarse para cada montaje**. Consulta la
sección de [calibración](../README.md#4-calibrar-los-sensores) del README
principal.

---

## Estados de la máquina de control (firmware principal)

| Estado | Disparado por | Acción |
|---|---|---|
| `INICIALIZANDO` | Arranque | Extiende todos los actuadores durante 6 s. |
| `CERRANDO` | Fin de inicialización / fin de apertura | Retrae el motor con PWM modulado por la presión. |
| `ABRIENDO` | Fin de cierre / liberación | Extiende con PWM fijo. |
| `LIBERANDO_PRESION` | `FSR ≥ FSR_PRESION_MAXIMA` | Extiende inmediatamente para liberar. |
| `DETENIDO_CERCA_DEL_MAXIMO` | `FSR_LIBERADO_DE_MAXIMA ≤ FSR < FSR_PRESION_MAXIMA` | Detiene el motor con histéresis para evitar oscilaciones. |

La prioridad de las transiciones es **liberación > detención > ciclo normal**.

---

## Monitor serie

El firmware principal imprime el estado de los 5 dedos cada 500 ms a 115200 baudios:

```
--------------- ESTADO DEL SISTEMA ---------------
Pulgar  | FSR: 178 | Estado: CERRANDO / RETRAYENDO        | PWM: 170 | Tiempo estado: 2.41 s
Indice  | FSR: 412 | Estado: DETENIDO CERCA DEL MAXIMO    | PWM: 0   | Tiempo estado: 0.10 s
Medio   | FSR: 210 | Estado: ABRIENDO / EXTENDIENDO       | PWM: 200 | Tiempo estado: 3.55 s
Anular  | FSR: 165 | Estado: CERRANDO / RETRAYENDO        | PWM: 170 | Tiempo estado: 0.50 s
Menique | FSR: 188 | Estado: CERRANDO / RETRAYENDO        | PWM: 170 | Tiempo estado: 0.90 s
---------------------------------------------------
```

---

## Diagramas de flujo

Diagramas del control principal y de la prueba por ciclos:

| Control principal | Prueba por ciclos (índice) |
|:---:|:---:|
| ![Flujo principal](../docs/images/diagrama-flujo-codigo-principal.png) | ![Flujo prueba ciclos](../docs/images/diagrama-flujo-prueba-ciclos-indice.png) |

---

## Nota sobre `pruebaSensorFSR.ino`

El sketch original presentaba un error tipográfico (`const int pinFSR = A;`) que impedía la compilación; en esta copia se corrigió a `A0`. Si se desea utilizar otro canal analógico, basta con cambiar esta línea.
