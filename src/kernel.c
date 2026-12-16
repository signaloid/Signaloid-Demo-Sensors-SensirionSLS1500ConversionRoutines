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

#include <stddef.h>
#include <uxhw.h>
#include "kernel.h"
#include "sensirion-sls1500-uxhw.h"
#include "sensirion-sls1500-monte-carlo.h"

double
SensirionSLS1500_calculateOutput(double * inputVariables, double * outputVariables)
{
	double  Vout;
	double  Vmax;
	double  Vmin;
	double  FlowRateAtVmax;
	double  FlowRateAtVmin;
	double  calibratedValue;

	Vout            = inputVariables[kSensirionSLS1500InputVariableIndexVout];
	Vmax            = inputVariables[kSensirionSLS1500InputVariableIndexVmax];
	Vmin            = inputVariables[kSensirionSLS1500InputVariableIndexVmin];
	FlowRateAtVmax  = inputVariables[kSensirionSLS1500InputVariableIndexFlowRateAtVmax];
	FlowRateAtVmin  = inputVariables[kSensirionSLS1500InputVariableIndexFlowRateAtVmin];

	/*
	 *	The datasheet conversion is
	 *
	 *		(Vout - Vmin) * ((FlowRateAtVmax - FlowRateAtVmin) / (Vmax - Vmin)) + FlowRateAtVmin.
	 *
	 *	We evaluate the algebraically equivalent form below, which measures
	 *	`Vout` from the midpoint of the voltage range and adds the midpoint
	 *	of the flow-rate range. In the datasheet form, `Vmin` and
	 *	`FlowRateAtVmin` each enter twice. In the form below, the midpoint
	 *	and the range of each pair of inputs are uncorrelated.
	 */
	calibratedValue = 0.5 * (FlowRateAtVmax + FlowRateAtVmin) + (FlowRateAtVmax - FlowRateAtVmin) * ((Vout - 0.5 * (Vmax + Vmin)) / (Vmax - Vmin));
	outputVariables[kSensirionSLS1500OutputVariableIndexCalibratedFlowRate] = calibratedValue;

	return calibratedValue;
}

void
SensirionSLS1500SetInputVariablesViaUxHwCall(double * inputVariables)
{
	inputVariables[kSensirionSLS1500InputVariableIndexVout] = UxHwDoubleUniformDist(
		kSensirionSLS1500DefaultInputDistributionVoutUniformDistLow,
		kSensirionSLS1500DefaultInputDistributionVoutUniformDistHigh
	);

	inputVariables[kSensirionSLS1500InputVariableIndexVmax] = UxHwDoubleUniformDist(
		kSensirionSLS1500DefaultInputDistributionVmaxUniformDistLow,
		kSensirionSLS1500DefaultInputDistributionVmaxUniformDistHigh
	);

	inputVariables[kSensirionSLS1500InputVariableIndexVmin] = UxHwDoubleUniformDist(
		kSensirionSLS1500DefaultInputDistributionVminUniformDistLow,
		kSensirionSLS1500DefaultInputDistributionVminUniformDistHigh
	);

	inputVariables[kSensirionSLS1500InputVariableIndexFlowRateAtVmax] = UxHwDoubleUniformDist(
		kSensirionSLS1500DefaultInputDistributionFlowRateAtVmaxUniformDistLow,
		kSensirionSLS1500DefaultInputDistributionFlowRateAtVmaxUniformDistHigh
	);

	inputVariables[kSensirionSLS1500InputVariableIndexFlowRateAtVmin] = UxHwDoubleUniformDist(
		kSensirionSLS1500DefaultInputDistributionFlowRateAtVminUniformDistLow,
		kSensirionSLS1500DefaultInputDistributionFlowRateAtVminUniformDistHigh
	);

	return;
}

double
SensirionSLS1500CalculateOutputUxHw(
	double *    outputVariables,
	double *    monteCarloOutputSamples)
{
	double  inputVariables[kSensirionSLS1500InputVariableIndexMax];
	double  calibratedSensorOutput;

	calibratedSensorOutput      = SensirionSLS1500UxHw(inputVariables, outputVariables);
	monteCarloOutputSamples[0]  = calibratedSensorOutput;

	return calibratedSensorOutput;
}

double
SensirionSLS1500CalculateOutputMonteCarlo(
	size_t      numberOfMonteCarloIterations,
	double *    outputVariables,
	double *    monteCarloOutputSamples)
{
	double inputVariables[kSensirionSLS1500InputVariableIndexMax];

	return SensirionSLS1500MonteCarlo(
		numberOfMonteCarloIterations,
		inputVariables,
		outputVariables,
		monteCarloOutputSamples
	);
}
