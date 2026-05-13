# Hardware

Archivos mecánicos y electrónicos del prototipo: modelos CAD, mallas para impresión 3D, G-code de ejemplo y el esquemático del circuito en Fritzing.

> Para la visión completa del proyecto, consulta el [README principal](../README.md).

---

## Contenido

```
hardware/
├── cad/        # Archivos nativos Autodesk Fusion 360 (.f3d)
├── stl/        # Mallas listas para impresión 3D
├── gcode/      # G-code de ejemplo (impreso en PLA)
└── circuit/    # Esquemático Fritzing (.fzz) y exportaciones
```

---

## `cad/` — Modelos Fusion 360

| Archivo | Descripción |
|---|---|
| `Exo_V1_v30.f3d` | Versión iterativa del modelo (revisión 30). |
| `Exo_V1_tesis_v1.f3d` | Versión final entregada con la tesis. |

Se abren con **Autodesk Fusion 360** (gratuito para uso personal y académico). Permiten modificar parámetros antes de regenerar los STL.

---

## `stl/` — Piezas imprimibles

### Estructura dorsal

| Archivo | Función |
|---|---|
| `Dorso.stl` | Base dorsal original (V1). |
| `Dorso_V2.stl` | **Base dorsal final** que sostiene los 5 actuadores. |

### Dedos

| Archivo | Falange | Notas |
|---|---|---|
| `dedo1.stl` … `dedo1_7.stl` | Subpiezas del módulo de dedo (versión 1 con varias revisiones). | Imprimir en resina para mejor tolerancia. |
| `dedo2_2.stl` | Módulo de un segundo dedo (revisión 2). | |
| `dedo3_2.stl` | Módulo de un tercer dedo (revisión 2). | |

### Pulgar

| Archivo | Función |
|---|---|
| `pulgar_1.stl`, `pulgar_2.stl`, `pulgar_3.stl` | Submódulos específicos del pulgar. |

### Ejes y tapones

| Archivo | Longitud / Función |
|---|---|
| `Eje9M.stl` | Eje de 9 mm. |
| `Eje12M.stl` | Eje de 12 mm. |
| `Eje15M.stl` | Eje de 15 mm. |
| `TaponEje.stl` | Tapón retenedor para los ejes. |

### Soporte y acople del actuador

| Archivo | Función |
|---|---|
| `Acople motor.stl` | Acople entre el actuador y el mecanismo del dedo. |
| `CaseMotor.stl` | Carcasa para el motor del primer prototipo (no usada en la versión final con actuadores comerciales). |
| `Lineal1.stl` | Guía/elemento lineal de transmisión. |

### Comprimidos auxiliares

| Archivo | Contenido |
|---|---|
| `dedos.7z` | Versión empaquetada con variantes de los dedos. |
| `pulgar.zip` | Versión empaquetada con piezas del pulgar. |
| `Ejes_ExoMano.rar` | Empaquetado con variantes de ejes. |

### Recomendaciones de impresión

| Material | Cuándo usarlo |
|---|---|
| **Resina (SLA/MSLA)** | Versión final. Mejor tolerancia, menos atascamiento entre piezas móviles. |
| **PLA** | Iteraciones rápidas y baratas; partes no críticas. |
| **PETG** | Alternativa al PLA si se requiere algo más tenaz. |

> La experiencia de la tesis fue clara: PLA y PETG funcionaron para validar el concepto, pero **la resina fue necesaria** para que los mecanismos móviles deslizaran sin atorarse.

---

## `gcode/` — G-code de ejemplo

| Archivo | Pieza | Material | Tiempo |
|---|---|---|---|
| `Dorso_PLA_5h12m.gcode` | Dorso V2 | PLA | ≈ 5 h 12 min |

Es un ejemplo de slicing usado durante el desarrollo. Para tu propia impresora deberás regenerar el G-code con tu slicer (Cura, PrusaSlicer, OrcaSlicer, etc.) ajustando perfil, temperatura, altura de capa y soportes.

---

## `circuit/` — Esquemático

| Archivo | Tipo |
|---|---|
| `CircuitoTesis.fzz` | **Archivo nativo de Fritzing**, editable. |
| `diagrama-fritzing-circuito-completo.png` | Exportación PNG (alta resolución). |
| `diagrama-electronica-fritzing-preview.pdf` | Exportación PDF. |
| `diagrama-electronica-fritzing-preview.svg` | Exportación SVG (vector). |

### Vista general

![Diagrama del circuito](circuit/diagrama-fritzing-circuito-completo.png)

### Resumen eléctrico

- **Microcontrolador:** Arduino Mega 2560.
- **Potencia de actuadores:** 5 puentes H L298N, alimentados con 12 V externos.
- **Sensorización:** 5 sensores FSR402 en divisor de voltaje con resistencia de **670 Ω** a 5 V.
- **Tierras unidas:** GND del Arduino, los L298N y la fuente de 12 V comparten referencia.

| Dedo | ENABLE (PWM) | IN1 | IN2 | FSR (analógico) |
|:---|:---:|:---:|:---:|:---:|
| Pulgar  | D4 | D40 | D41 | A0 |
| Índice  | D5 | D42 | D43 | A1 |
| Medio   | D6 | D44 | D45 | A2 |
| Anular  | D7 | D46 | D47 | A3 |
| Meñique | D8 | D48 | D49 | A4 |

---

## Advertencias de seguridad eléctrica

- **No alimentes los actuadores desde el Arduino.** Usa siempre la fuente externa de 12 V con capacidad suficiente para los cinco actuadores en simultáneo (≥ 3 A recomendado).
- **Une todas las tierras** (Arduino, L298N, fuente). De lo contrario, las lecturas analógicas de los FSR serán inestables o erróneas.
- **Verifica la dirección de cada actuador sin colocarlo sobre la mano** antes de la primera prueba. Una conexión invertida del L298N hará que el actuador cierre cuando debería abrir.
- **Revisa visualmente la integridad del cableado** antes de cada sesión: los cables sueltos sobre un protoboard son una fuente común de fallas.
