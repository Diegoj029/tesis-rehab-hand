# Tesis — Fuentes LaTeX

Esta carpeta contiene las fuentes LaTeX completas de la tesis
**"Dispositivo Rehabilitador Mecatrónico para Artritis"** (ITAM, 2026).

El PDF compilado se incluye también en [`../docs/tesis.pdf`](../docs/tesis.pdf).

---

## Estructura

```
thesis/
├── Main.tex                # Documento maestro
├── Capitulos/
│   ├── Intro.tex
│   ├── Analisis.tex        # Estado del arte
│   ├── MarcoTeorico.tex    # Sensores y rehabilitación manual
│   ├── Diseño.tex          # Diseño del mecanismo
│   ├── Implementación.tex  # Construcción del prototipo
│   ├── Pruebas.tex
│   └── Conclusiones.tex
├── Apendices/
│   └── Apendices.tex       # Diagramas de flujo y de conexiones
├── Imagenes/               # Figuras
└── Referencias/
    └── Documentos/
        └── references.bib
```

---

## Compilación

El documento utiliza **XeLaTeX** porque emplea `fontspec` y `unicode-math`.

### Requisitos

- Distribución TeX (TeX Live 2024+ o MiKTeX reciente).
- Las siguientes fuentes instaladas en el sistema operativo:
  - **TeX Gyre Termes** (cuerpo del texto)
  - **TeX Gyre Heros** (sans-serif)
  - **TeX Gyre Pagella Math** (math)
  - **JetBrains Mono** (monoespaciada)

### Con `latexmk` (recomendado)

```bash
cd thesis
latexmk -xelatex -interaction=nonstopmode Main.tex
```

Para limpiar archivos intermedios:

```bash
latexmk -c
```

### Manual

```bash
cd thesis
xelatex Main.tex
bibtex  Main
xelatex Main.tex
xelatex Main.tex
```

El bibtex usa el estilo `IEEEtranN` (incluido en TeX Live / MiKTeX).
