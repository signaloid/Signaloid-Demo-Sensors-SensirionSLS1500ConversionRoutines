/*
 *	Copyright (c) 2023-2026, Signaloid.
 *
 *	Permission is hereby granted, free of charge, to any person obtaining a copy
 *	of this software and associated documentation files (the "Software"), to deal
 *	in the Software without restriction, including without limitation the rights
 *	to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 *	copies of the Software, and to permit persons to whom the Software is
 *	furnished to do so, subject to the following conditions:
 *
 *	The above copyright notice and this permission notice shall be included in all
 *	copies or substantial portions of the Software.
 *
 *	THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 *	IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 *	FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 *	AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 *	LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 *	OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
 *	SOFTWARE.
 */

#pragma once

#include <stddef.h>


/*
 *	These constant values are taken from the Example in
 *	Section 1.1, page 3 of
 *	Sensirion_Liquid_Flow_Meters_SCC1-Analog_Sensor_Cable_Datasheet.pdf,
 *	2024-07-05.
 */
#define kSensirionSLS1500DefaultInputDistributionVoutUniformDistLow     (6.45)
#define kSensirionSLS1500DefaultInputDistributionVoutUniformDistHigh    (6.55)

#define kSensirionSLS1500DefaultInputDistributionVminUniformDistLow     (0.05)
#define kSensirionSLS1500DefaultInputDistributionVminUniformDistHigh    (0.15)

#define kSensirionSLS1500DefaultInputDistributionVmaxUniformDistLow     (9.95)
#define kSensirionSLS1500DefaultInputDistributionVmaxUniformDistHigh    (10.05)

#define kSensirionSLS1500DefaultInputDistributionFlowRateAtVmaxUniformDistLow   (64.50)
#define kSensirionSLS1500DefaultInputDistributionFlowRateAtVmaxUniformDistHigh  (65.50)

#define kSensirionSLS1500DefaultInputDistributionFlowRateAtVminUniformDistLow   (-65.50)
#define kSensirionSLS1500DefaultInputDistributionFlowRateAtVminUniformDistHigh  (-64.50)

/*
 *	Input Variables:
 *		kSensirionSLS1500InputVariableIndexVout			: Ratiometric Analog Voltage output for flowrate measurement (in Volt)
 *		kSensirionSLS1500InputVariableIndexVmax			: Vmax Voltage configuration parameter (in Volt)
 *		kSensirionSLS1500InputVariableIndexVmin			: Vmin Voltage configuration parameter (in Volt)
 *		kSensirionSLS1500InputVariableIndexFlowRateAtVmax	: Flowrate at Vmax (in ml/min)
 *		kSensirionSLS1500InputVariableIndexFlowRateAtVmin	: Flowrate at Vmin (in ml/min)
 */
typedef enum
{
	kSensirionSLS1500InputVariableIndexVout             = 0,
	kSensirionSLS1500InputVariableIndexVmax             = 1,
	kSensirionSLS1500InputVariableIndexVmin             = 2,
	kSensirionSLS1500InputVariableIndexFlowRateAtVmax   = 3,
	kSensirionSLS1500InputVariableIndexFlowRateAtVmin   = 4,
	kSensirionSLS1500InputVariableIndexMax,
} SensirionSLS1500InputVariableIndex;

/*
 *	Output Variable:
 *		kSensirionSLS1500OutputVariableIndexCalibratedFlowRate	: Calibrated Flowrate (in ml/min)
 */
typedef enum
{
	kSensirionSLS1500OutputVariableIndexCalibratedFlowRate = 0,
	kSensirionSLS1500OutputVariableIndexMax,
} SensirionSLS1500OutputVariableIndex;

/**
 *	@brief	Sensor calibration routines taken from Section 1.1, page 3 of
 *		Sensirion_Liquid_Flow_Meters_SCC1-Analog_Sensor_Cable_Datasheet.pdf,
 *		2024-07-05.
 *
 *	@param	inputVariables	: The array of input variables used in the calculation.
 *	@param	outputVariables	: An array of output variables.
 *				  Writes the result to `outputVariables[kSensirionSLS1500OutputVariableIndexCalibratedFlowRate]`.
 *	@return	double		: Returns the distributional value calculated.
 */
double
SensirionSLS1500_calculateOutput(double * inputVariables, double * outputVariables);

/**
 *	@brief	Sets the input variables to their distributions via the UxHw
 *		parametric distribution constructors. In the native Monte Carlo
 *		build each call draws one fresh sample per input. Both kernels
 *		below set their inputs through this function.
 *
 *	@param	inputVariables	: Array of size `kSensirionSLS1500InputVariableIndexMax` to fill.
 */
void
SensirionSLS1500SetInputVariablesViaUxHwCall(double * inputVariables);

/**
 *	@brief	UxHw-mode calculation kernel. Evaluates the calibration once
 *		using distributional inputs (see `SensirionSLS1500UxHw()`). Writes
 *		the result to `outputVariables` and `monteCarloOutputSamples[0]`.
 *
 *	@param	outputVariables		: Array of size `kSensirionSLS1500OutputVariableIndexMax` to fill.
 *	@param	monteCarloOutputSamples	: Single-element array for the distributional result.
 *	@return	double			: Returns the calibrated flow rate.
 */
double
SensirionSLS1500CalculateOutputUxHw(
	double *    outputVariables,
	double *    monteCarloOutputSamples);

/**
 *	@brief	Monte Carlo calculation kernel. Runs
 *		`numberOfMonteCarloIterations` evaluations
 *		of the calibration, each with freshly sampled inputs (see
 *		`SensirionSLS1500MonteCarlo()`), and stores each result in
 *		`monteCarloOutputSamples`.
 *
 *	@param	numberOfMonteCarloIterations	: Number of Monte Carlo iterations to run.
 *	@param	outputVariables		: Array of size `kSensirionSLS1500OutputVariableIndexMax` to fill.
 *	@param	monteCarloOutputSamples	: Array of `numberOfMonteCarloIterations` doubles, filled with samples.
 *	@return	double			: Returns the last calibrated flow rate sample.
 */
double
SensirionSLS1500CalculateOutputMonteCarlo(
	size_t      numberOfMonteCarloIterations,
	double *    outputVariables,
	double *    monteCarloOutputSamples);
