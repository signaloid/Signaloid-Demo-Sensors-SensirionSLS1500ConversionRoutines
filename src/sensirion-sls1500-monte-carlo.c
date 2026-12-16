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
#include "kernel.h"
#include "sensirion-sls1500-monte-carlo.h"

double
SensirionSLS1500MonteCarlo(
	size_t      numberOfMonteCarloIterations,
	double *    inputVariables,
	double *    outputVariables,
	double *    monteCarloOutputSamples)
{
	double calibratedSensorOutput = 0.0;

	for (size_t ii = 0; ii < numberOfMonteCarloIterations; ii++)
	{
		/*
		 *	Set the inputs inside the loop, so that each iteration draws a
		 *	fresh sample in the native Monte Carlo execution mode.
		 */
		SensirionSLS1500SetInputVariablesViaUxHwCall(inputVariables);
		calibratedSensorOutput = SensirionSLS1500_calculateOutput(inputVariables, outputVariables);

		monteCarloOutputSamples[ii] = calibratedSensorOutput;
	}

	return calibratedSensorOutput;
}
