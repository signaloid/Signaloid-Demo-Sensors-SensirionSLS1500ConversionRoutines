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

/**
 *	@brief	Runs `numberOfMonteCarloIterations` independent evaluations of the sensor
 *		conversion routine, one per iteration, and fills `monteCarloOutputSamples`.
 *		Each iteration draws fresh inputs via
 *		`SensirionSLS1500SetInputVariablesViaUxHwCall()` (the same
 *		`UxHwDoubleUniformDist()` calls the UxHw kernel uses) and evaluates
 *		`SensirionSLS1500_calculateOutput()`.
 *
 *	@param	numberOfMonteCarloIterations	: Number of Monte Carlo iterations to run.
 *	@param	inputVariables			: Scratch array of size `kSensirionSLS1500InputVariableIndexMax`.
 *	@param	outputVariables			: An array of output variables, holding the last
 *						  iteration's result on return.
 *	@param	monteCarloOutputSamples		: Array of `numberOfMonteCarloIterations` doubles,
 *						  filled with one calibrated flow rate per iteration.
 *	@return	double				: Returns the calibrated flow rate of the last iteration.
 */
double
SensirionSLS1500MonteCarlo(
	size_t      numberOfMonteCarloIterations,
	double *    inputVariables,
	double *    outputVariables,
	double *    monteCarloOutputSamples);
