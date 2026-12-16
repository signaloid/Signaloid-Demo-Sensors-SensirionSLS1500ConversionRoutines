[<img src="https://assets.signaloid.io/add-to-signaloid-cloud-logo-dark-latest.png#gh-dark-mode-only" alt="[Add to signaloid.io]" height="30">](https://signaloid.io/repositories?connect=https://github.com/signaloid/Signaloid-Demo-Sensors-SensirionSLS1500ConversionRoutines#gh-dark-mode-only)
[<img src="https://assets.signaloid.io/add-to-signaloid-cloud-logo-light-latest.png#gh-light-mode-only" alt="[Add to signaloid.io]" height="30">](https://signaloid.io/repositories?connect=https://github.com/signaloid/Signaloid-Demo-Sensors-SensirionSLS1500ConversionRoutines#gh-light-mode-only)

# Sensirion SLS-1500 with SCC1-Analog Cable Conversion Routines

Distribution of the calibrated flow rate computed by the Sensirion SCC1-Analog sensor cable conversion routine for an SLS-1500 liquid flow meter, given the uncertainty in its output voltage and configuration parameters.

## Overview

The Sensirion SCC1-Analog sensor cable converts the digital output of the Sensirion SLQ, SLI, SLS and SLG liquid flow meters to an analog voltage between 0 and 10 V [1]. A data acquisition system reads that voltage and converts it back to a flow rate with a linear conversion, using the voltage range ($V_{min}$, $V_{max}$) and the flow rates at the two ends of the range. This application uses the SLS-1500 as the flow meter connected to the cable.

The measured voltage carries quantization and measurement error, and the configuration parameters are known only to within a tolerance. This application models each of the five inputs of the conversion as a distribution and computes the resulting distribution of the calibrated flow rate.

When running on the Signaloid UxHw acceleration platform, the application carries each input as a distribution and evaluates the conversion routine once, with no sampling loop. The same source code also runs natively as a Monte Carlo simulation, using the UxHw® compatibility layer with the GNU Scientific Library (GSL) [2].

### Features

This application calculates:
- **Calibrated flow rate**: The distribution of the flow rate, in ml/min, computed from the analog output voltage of the sensor cable and the configuration parameters of the conversion.

## Getting started

### Cloning the repository

The correct way to clone this repository to get the submodules is:
```sh
git clone --recursive git@github.com:signaloid/Signaloid-Demo-Sensors-SensirionSLS1500ConversionRoutines.git
```

If you forgot to clone with `--recursive` and end up with empty submodule directories, you can remedy this with:
```sh
git submodule update --init
```

## Running on Signaloid Cloud Developer Platform

To run this application on the [Signaloid Cloud Developer Platform](https://signaloid.io), you need a Signaloid account. You can sign up using [this link](https://get.signaloid.io).

Once you have an account, click the "add to signaloid.io" button at the top of this README to connect this repository to the platform and run the application.

The plot below shows an example output distribution of the calibrated flow rate, computed on the Signaloid platform.

![Example output plot](./docs/plots/calibrated-flow-rate.png)

### Choosing a core

The default core, a C0Pro Mercury core at precision 32 with dependency tracking `Advanced`, gives accurate results. These results were checked against a native Monte Carlo reference with 1,000,000 samples:

| Core type | Suitability |
|---|---|
| Mercury, dependency tracking `Advanced` | Recommended (default). The mean matches Monte Carlo and the variance is within 1 percent. |
| Athens, dependency tracking `None` | Also accurate. The mean matches Monte Carlo and the variance is within 1 percent at precision 32 and within 0.1 percent at precision 128. |
| Athens, dependency tracking `Basic` | Not recommended. The mean matches Monte Carlo, but the variance is about 35 percent too wide at every precision. |
| Rome, dependency tracking `None` or `Basic` | Not recommended. The mean matches Monte Carlo, but the variance is about 35 percent too wide at every precision. |
| Jupiter, Europa | Not evaluated. |

## Running locally

You can compile and run this application locally as a native Monte Carlo implementation using GSL to generate samples.

### Prerequisites

The native build needs GNU Make, a C compiler, and GSL.

On Linux (Debian/Ubuntu):
```bash
sudo apt-get install -y build-essential libgsl-dev
```

On macOS, install the Xcode Command Line Tools and then install GSL with [Homebrew](https://brew.sh):
```bash
xcode-select --install
brew install gsl
```

### Compilation

From the repository root:
```bash
make local-build
```

This builds the native Monte Carlo executable `demo-native-mc` at the repository root, against the UxHw compatibility shim in `submodules/compat`. Run `make clean` to remove the build artifacts.

### Execution

Run in Monte Carlo mode with 100,000 iterations:
```bash
./demo-native-mc -M 100000 -S 0
```

Monte Carlo mode needs a single output, so pass `-S 0` together with `-M`. The application prints the mean, variance, minimum and maximum of the output samples. The samples themselves are in `data.out`. Its first line has the execution time in microseconds, and the next lines have the 100,000 output samples.

> **Note:** Without `-M`, the native build evaluates the conversion routine once, with a *single sample* from the compatibility layer, so it prints one sample of the flow rate. The distributional result comes from running on the Signaloid platform. Use Monte Carlo mode (`-M N -S 0`) for a representative native result.

## Command-line options

| Short | Long | Type | Default | Description |
|-------|------|------|---------|-------------|
| `-S` | `--select-output` | int | 1 | Select an output: 0 for the calibrated flow rate, or 1 for all outputs. See [Outputs](#outputs) |
| `-o` | `--output` | string | - | Write the outputs to a CSV file. Not supported with `-M` |
| `-M` | `--multiple-executions` | int | 1 | Number of Monte Carlo iterations (only needed for local execution). Requires `-S 0` |
| `-T` | `--time` | flag | false | Print the execution time of the kernel |
| `-j` | `--json` | flag | false | Print the outputs in JSON format |
| `-h` | `--help` | flag | false | Display the help message |

**Note**: When running on Signaloid's platform, do not set `-M`. The platform's distribution arithmetic gives the output distribution in a single execution, and `-M` selects the sample-statistics path, which would report a variance of zero.

## Outputs

| `-S` | Output | Type | Description |
|------|--------|------|-------------|
| 0 | `calibratedSensorOutput` | Distribution | The calibrated flow rate, in ml/min. |
| 1 | All outputs | | |

## Model

### Inputs

The inputs to the conversion are the ratiometric analog output voltage $V_{out}$, the voltage configuration parameters $V_{min}$ and $V_{max}$, and the flow rates at the two ends of the voltage range, $FlowRate_{AtVmin}$ and $FlowRate_{AtVmax}$. The nominal values follow the example in Section 1.1 of the datasheet [1]. Each input is an independent uniform distribution:

| Input | Distribution | Unit |
|---|---|---|
| $V_{out}$ | `UniformDist(6.45, 6.55)` | V |
| $V_{min}$ | `UniformDist(0.05, 0.15)` | V |
| $V_{max}$ | `UniformDist(9.95, 10.05)` | V |
| $FlowRate_{AtVmin}$ | `UniformDist(-65.50, -64.50)` | ml/min |
| $FlowRate_{AtVmax}$ | `UniformDist(64.50, 65.50)` | ml/min |

The distribution bounds are constants in `src/kernel.h`.

### Calibrated flow rate

The conversion routine follows Section 1.1 of the datasheet [1]:

```math
\mathrm{FlowRate} = (V_{out} - V_{min}) \cdot \frac{FlowRate_\mathrm{AtVmax} - FlowRate_\mathrm{AtVmin}}{V_{max} - V_{min}} + FlowRate_\mathrm{AtVmin}
```

The code evaluates the algebraically equivalent form

```math
\mathrm{FlowRate} = \frac{FlowRate_\mathrm{AtVmax} + FlowRate_\mathrm{AtVmin}}{2} + \left(FlowRate_\mathrm{AtVmax} - FlowRate_\mathrm{AtVmin}\right) \cdot \frac{V_{out} - \frac{1}{2}\left(V_{max} + V_{min}\right)}{V_{max} - V_{min}}
```

which measures $V_{out}$ from the midpoint of the voltage range and adds the midpoint of the flow-rate range. In the datasheet form, $V_{min}$ and $FlowRate_{AtVmin}$ each appear twice. In this form, the midpoint and the range of each pair of inputs are uncorrelated.

## Implementation details

### One model, two backends

The conversion routine in `kernel.c` is written once, against the UxHw API, and both kernels call it:

- **Monte Carlo** (native build, GSL compatibility layer): every UxHw distribution constructor returns one random sample, so each iteration of the Monte Carlo kernel draws fresh values for the five inputs and evaluates the routine once.
- **Distributional** (Signaloid platform): the same calls operate on full distributions, so a single evaluation gives the distribution of the calibrated flow rate.

The UxHw kernel is in `sensirion-sls1500-uxhw.c` and the Monte Carlo kernel in `sensirion-sls1500-monte-carlo.c`.

## Expected results

Native Monte Carlo, `-S 0`, 1,000,000 iterations, `GSL_RNG_SEED=1`:

| Mean (ml/min) | Variance (ml²/min²) | Minimum | Maximum |
|---|---|---|---|
| 19.042 | 0.2666 | 17.32 | 20.74 |

The standard deviation of the calibrated flow rate is about 0.52 ml/min. The uncertainty in $V_{out}$ contributes about half of the variance: a 0.1 V range on $V_{out}$ maps to a range of about 1.3 ml/min on the flow rate, because the conversion slope is about 13.1 ml/min per volt.

## Repository structure

```
.
├── README.md                    # This file
├── Makefile                     # Native Monte Carlo build (make local-build)
├── signaloid.yaml               # Signaloid platform configuration
├── docs/plots/                  # Example output plot
├── inputs/                      # No input files are needed
├── src/
│   ├── main.c                   # Entry point and output handling
│   ├── kernel.c                 # Conversion routine, input distributions, kernel entry points
│   ├── sensirion-sls1500-uxhw.c         # UxHw kernel (one distributional pass)
│   ├── sensirion-sls1500-monte-carlo.c  # Monte Carlo kernel (one sample per iteration)
│   ├── utilities.c              # Command-line parsing
│   └── config.mk                # Source list for the Signaloid build
└── submodules/
    ├── common/                  # Command-line parsing and output routines
    └── compat/                  # UxHw compatibility layer for native builds
```

## References

1. Sensirion, "SCC1-Analog Sensor Cable for Liquid Flow Meters," datasheet. [Sensirion_Liquid_Flow_Meters_SCC1-Analog_Sensor_Cable_Datasheet.pdf](https://sensirion.com/media/documents/76525D97/61656EA1/Sensirion_Liquid_Flow_Meters_SCC1-Analog_Sensor_Cable_Datasheet.pdf)
2. [GNU Scientific Library](https://www.gnu.org/software/gsl/)
3. [Signaloid Developer Documentation](https://docs.signaloid.io)
4. [UxHw API Reference](https://docs.signaloid.io/docs/uxhw-api/)

## License

See [LICENSE](LICENSE).
