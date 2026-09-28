#include "include.h"

/** \brief Constructor takes in the associated patient object */
CHRMsUpdater::CHRMsUpdater(Patient *patient) : StateUpdater(patient) {

}

/** \brief Destructor is empty, no cleanup required */
CHRMsUpdater::~CHRMsUpdater(void) {

}

/** \brief performInitialUpdates perform all of the state and statistics updates upon patient creation */
void CHRMsUpdater::performInitialUpdates() {
	/** Calls the parent function to perform general updates and initialization */
	StateUpdater::performInitialUpdates();

	// Start by setting all history groups to false and number of CHRMs to 0
	setInitialCHRMHistory();
	setCHRMMortRisks(true);
	// Set the HIV state for determining CHRMs and the baseline CHRM risks given that HIV state
	SimContext::CHRM_HIV_STATE chrmHIVState = SimContext::CHRM_HIV_UNSUPP;
	int hivIndex = 1;
	if (patient->getDiseaseState()->infectedHIVState == SimContext::HIV_INF_NEG) {
		chrmHIVState = SimContext::CHRM_HIV_NEG;
		hivIndex = 0;
	}
	else if(patient->getDiseaseState()->currTrueHVLStrata == SimContext::HVL_VLO){
		chrmHIVState = SimContext::CHRM_HIV_SUPP;
	}
	setCHRMHIVState(chrmHIVState);

	SimContext::GENDER_TYPE gender = patient->getGeneralState()->gender;
	double ageYears = (double) patient->getGeneralState()->ageMonths/12.0;
	int ageIndex = patient->getGeneralState()->ageMonths;
	
	if(!simContext->getCHRMsInputs()->calculatedPrevalenceDist[ageIndex][gender][hivIndex]){
		double *newPrevalenceDist = new double[SimContext::CHRM_PREVAL_NUM_STATES];
		double minProb = 0.0;
		double sumOfProbs = 0.0;
		for (int i = 0; i < 31; ++i) {
			double probCHRMGroup = simContext->getCHRMsInputs()->prevalenceBaseline[i][0][gender][hivIndex] + simContext->getCHRMsInputs()->prevalenceBaseline[i][1][gender][hivIndex]*ageYears;
			for(int j = 0; j < SimContext::SPLINE_REGRESSION_NUM_KNOTS; ++j){
				if(simContext->getCHRMsInputs()->prevalenceTerms[i][j][gender][hivIndex] != 0.0){
					if(simContext->getCHRMsInputs()->knotCubes[ageIndex][j] > 0.0){
						probCHRMGroup += simContext->getCHRMsInputs()->prevalenceTerms[i][j][gender][hivIndex] * simContext->getCHRMsInputs()->knotCubes[ageIndex][j];
					}
					else{
						if(ageYears > simContext->getCHRMsInputs()->splineRegressionKnots[j]){
							double knotCube = pow((ageYears - simContext->getCHRMsInputs()->splineRegressionKnots[j]), 3);
							simContext->updateKnotCubes(ageIndex, j, knotCube);
							assert(knotCube == simContext->getCHRMsInputs()->knotCubes[ageIndex][j]);
							probCHRMGroup += simContext->getCHRMsInputs()->prevalenceTerms[i][j][gender][hivIndex] * knotCube;
						}
					}
				}
			}
			if(probCHRMGroup < minProb){
				minProb = probCHRMGroup;
			}
			//Prevalence is a linear spline and already a probability so there is no need to tranform further
			newPrevalenceDist[i+1] = probCHRMGroup;
			sumOfProbs += probCHRMGroup;
		}
		
		newPrevalenceDist[0] = 1.0 - sumOfProbs;
		if(newPrevalenceDist[0] < minProb){
			minProb = newPrevalenceDist[0];
		}
		// re-normalising if there are negative probabilities
		if(minProb < 0){
			sumOfProbs = 1.0;
			double correction = -1*minProb;
			for(int i = 0; i < 32; ++i){
				if(newPrevalenceDist[i] != 0.0){
					newPrevalenceDist[i] += correction;
					sumOfProbs += correction;
				}
				
			}
			for(int i = 0; i < 32; ++i){
				newPrevalenceDist[i] = newPrevalenceDist[i]/sumOfProbs;
			}
		}
		
		simContext->updatePrevalenceDistributions(gender, hivIndex, ageIndex, newPrevalenceDist);
		delete [] newPrevalenceDist;
	}
	
	/** Roll for prevalent CHRMs at model entry */
	/** Determine if CHRMs occur and update state */
	double randNum = CepacUtil::getRandomDouble(150010, patient);
	
	int prevalenceState = 0; 
	//Since getCHRMsInputs returns a const pointer, the map cannot be indexed directly using brackets so we use the at() method instead
	const double *prevDist = simContext->getCHRMsInputs()->prevalenceDistributions[gender][hivIndex].at(ageIndex);
//TODO CHRMs remove extra traces before release
	for(int i = 0; i < 32; ++i){
		if (randNum <  prevDist[i]) {
			prevalenceState = i;
			logCHRMPrevalenceGroup(i);
			if(patient->getGeneralState()->tracingEnabled){
				tracer->printTrace(1, "\n%lf prevDist %d age %d", prevDist[i], i, ageIndex);
			}
			break;
		}
		else{
			if(patient->getGeneralState()->tracingEnabled){
				tracer->printTrace(1, "\n%lf prevDist %d randNum %lf", prevDist[i], i, randNum);
			}
		}
		randNum -=  prevDist[i];
	}

	if(prevalenceState != 0){
		//Can only have combinations of the first 5 CHRMs at entry
		//Prevalence states are baesd on consecutive binary numbers, so we decompose them by comparing bits - for example, someone who has CHRMs a, b, and c will have a prevalence state of 2^(a-1)+2^(b-1)+2^(c-1).
		for(int i = 0; i < 5; ++i){			
			if(prevalenceState & 1){
				// Patient has CHRM i at model entry, roll for month of start and update state
				double monthsMean = simContext->getCHRMsInputs()->prevalentCHRMsMonthsSinceStartMean[i];
				double monthsStdDev = simContext->getCHRMsInputs()->prevalentCHRMsMonthsSinceStartStdDev[i];
				int monthsStart = (int) (CepacUtil::getRandomGaussian(monthsMean, monthsStdDev, 150020, patient) + 0.5);
				
				if(monthsStart < 0){
					monthsStart = 0;
				}	
				setTrueCHRMsState(i, true, monthsStart);
			}
			prevalenceState >>=1;
		}
		setCHRMHistoryGroups(true);
	}
} /* end performInitialUpdates */

/** \brief performMonthlyUpdates perform all of the state and statistics updates for a simulated month */
void CHRMsUpdater::performMonthlyUpdates() {
	double ageYears = (double) patient->getGeneralState()->ageMonths/12.0;
	int ageIndex = patient->getGeneralState()->ageMonths;
	bool newCHRMThisMonth = false;

	/** Roll for patient developing each CHRM if they don't already have it */
	for (int i = 0; i < SimContext::CHRM_NUM; i++) {
		if (!patient->getDiseaseState()->hasTrueCHRMs[i]) {
			/** - Set the base incidence probability */
			SimContext::CD4_STRATA cd4Strata = patient->getDiseaseState()->currTrueCD4Strata;
			SimContext::GENDER_TYPE gender = patient->getGeneralState()->gender;
			double probCHRM = 0.0;
			double logRateCHRM = patient->getDiseaseState()->baselineRiskCHRM[i] + patient->getDiseaseState()->baselineRiskAgeCoeffCHRM[i]*ageYears;
			for(int j = 0; j < SimContext::SPLINE_REGRESSION_NUM_KNOTS; ++j){
				if(patient->getDiseaseState()->knotCoefficientsIncidCHRM[i][j] != 0.0){
					if(simContext->getCHRMsInputs()->knotCubes[ageIndex][j] > 0.0){
						logRateCHRM += patient->getDiseaseState()->knotCoefficientsIncidCHRM[i][j] * simContext->getCHRMsInputs()->knotCubes[ageIndex][j];
					}
					else{
						if(ageYears > simContext->getCHRMsInputs()->splineRegressionKnots[j]){
							double knotCube = pow((ageYears - simContext->getCHRMsInputs()->splineRegressionKnots[j]), 3);
							simContext->updateKnotCubes(ageIndex, j, knotCube);
							logRateCHRM += patient->getDiseaseState()->knotCoefficientsIncidCHRM[i][j] * simContext->getCHRMsInputs()->knotCubes[ageIndex][j];
						}
					}
				}
			}
			
			/** - Modify by generic risk factor logit adjustments */
			double logitSum = 0.0;
			
			for (int j = 0; j < SimContext::RISK_FACT_NUM; j++) {
				if (patient->getGeneralState()->hasRiskFactor[j])
					logitSum += simContext->getCHRMsInputs()->probIncidentCHRMsRiskFactorLogit[i][j];
			}
			/** The spline is fitted as the rate per person-year, so the yearly rate is divided by 12 to convert it to a monthly rate */
			double rateCHRM = exp(logRateCHRM) / 12.0;
			if(logitSum != 0.0){
				double logitCHRM = CepacUtil::rateToLogit(rateCHRM);
				logitCHRM += logitSum;
				probCHRM = CepacUtil::logitToProb(logitCHRM);
			}
			else{
				probCHRM = CepacUtil::rateToProb(rateCHRM);
			}

			/** Determine if CHRM occurs and update state if so */
			double randNum = CepacUtil::getRandomDouble(150030, patient);
			if (randNum < probCHRM) {
				newCHRMThisMonth = true;
				/** Print out tracing for the incidence of the CHRM */
				if (patient->getGeneralState()->tracingEnabled) {
					tracer->printTrace(1, "**%d INCIDENT CHRMs %s prob %lf lograte %lf logitSum %lf;\n",
						patient->getGeneralState()->monthNum, SimContext::CHRM_STRS[i], probCHRM, logRateCHRM, logitSum);
				}
				setTrueCHRMsState(i);

				/** - Add the risk that this incident CHRM is immediately fatal.  Some conditions carry a
					  case fatality at onset, so only a fraction of incident events produce a surviving
					  prevalent case.  This is a one-off probability rather than a rate ratio on background
					  mortality, so it is added as its own entry in the month's mortality risks and as a separate cause of death; 
					  It applies only at incidence - later transitions between CHRM combinations do not
					  re-apply it, since the CHRM is acquired only once. */
				double probFatal = simContext->getCHRMsInputs()->probFatalIncidentCHRM[i][gender];
				if (probFatal > 0) {
					if (patient->getGeneralState()->tracingEnabled) {
						tracer->printTrace(1, "     - Risk of fatal incident %s, prob %lf;\n",
							SimContext::CHRM_STRS[i], probFatal);
					}
					addMortalityRisk(SimContext::DTH_CHRM_FATAL_INCID, probFatal,
						simContext->getCHRMsInputs()->QOLFatalIncidentCHRM[i][gender],
						simContext->getCHRMsInputs()->costFatalIncidentCHRM[i][gender]);
				}
			}
		}
		else if(patient->getGeneralState()->monthNum == patient->getDiseaseState()->monthNextCHRMStageStart[i]){
			setCHRMStage(i, false, patient->getGeneralState()->monthNum);
			if (patient->getGeneralState()->tracingEnabled) {
				tracer->printTrace(1, "**%d CHRM %s Stage %d begins;\n",
				patient->getGeneralState()->monthNum, SimContext::CHRM_STRS[i], patient->getDiseaseState()->currCHRMStage[i]+1);
			}
		}
	}
	if(newCHRMThisMonth){
		setCHRMHistoryGroups(false);
	}
	//Roll for risk factors which can affect their likelihood of new CHRMs starting next month. Also can affect PTR and mortality risk
	for (int i = 0; i < SimContext::RISK_FACT_NUM; i++) {
		if (!patient->getGeneralState()->hasRiskFactor[i]) {
			double randNum = CepacUtil::getRandomDouble(30010, patient);
			if (randNum < simContext->getCohortInputs()->probRiskFactorIncid[i]) {
				setRiskFactor(i, true);
				if (patient->getGeneralState()->tracingEnabled) {
					tracer->printTrace(1, "**%d INCIDENT RISK FACTOR %s;\n",
					patient->getGeneralState()->monthNum, SimContext::RISK_FACT_STRS[i]);
				}
			}
		}
	}
	if(patient->getDiseaseState()->numTrueCHRMs > 0){
		double logRateDeath = patient->getDiseaseState()->baselineCHRMMortRisk + patient->getDiseaseState()->baselineCHRMMortRiskAgeCoeff*ageYears;
		for(int j = 0; j < SimContext::SPLINE_REGRESSION_NUM_KNOTS; ++j){
			if(patient->getDiseaseState()->knotCoefficientsCHRMMort[j] != 0.0){
				if(simContext->getCHRMsInputs()->knotCubes[ageIndex][j] > 0.0){
					logRateDeath += patient->getDiseaseState()->knotCoefficientsCHRMMort[j] * simContext->getCHRMsInputs()->knotCubes[ageIndex][j];
				}
				else{
					if(ageYears > simContext->getCHRMsInputs()->splineRegressionKnots[j]){
						double knotCube = pow((ageYears - simContext->getCHRMsInputs()->splineRegressionKnots[j]), 3);
						simContext->updateKnotCubes(ageIndex, j, knotCube);
						logRateDeath+= patient->getDiseaseState()->knotCoefficientsCHRMMort[j] * simContext->getCHRMsInputs()->knotCubes[ageIndex][j];
					}
				}
			}
		}
		/** The spline gives the death rate from the patient's CHRMs relative to background mortality,
			so store it as a rate ratio; MortalityUpdater converts it to the excess probability of death
			once background mortality for the month is known.  Unlike the incidence spline this needs no
			yearly-to-monthly conversion: the coefficients are differences of log rates, so the ratio is
			dimensionless and identical whether the underlying rates are yearly or monthly. */
		double rateRatioDeath = exp(logRateDeath);
		if (patient->getGeneralState()->tracingEnabled) {
			tracer->printTrace(1, "\nMort risk baseline %1.10lf age coeff %1.12lf first knot coeff %1.12lf", patient->getDiseaseState()->baselineCHRMMortRisk, patient->getDiseaseState()->baselineCHRMMortRiskAgeCoeff, patient->getDiseaseState()->knotCoefficientsCHRMMort[0]);
			tracer->printTrace(1, "\nCHRM death rate ratio %1.10lf; logRate %1.10lf; curr CHRMs: ", rateRatioDeath, logRateDeath);
			for(int i = 0; i < SimContext::CHRM_NUM; ++i){
				if(patient->getDiseaseState()->hasTrueCHRMs[i]){
					tracer->printTrace(1, "%s ", SimContext::CHRM_STRS[i]);
				}
			}
			tracer->printTrace(1, "\n");
		}
		setCHRMDeathRateRatio(rateRatioDeath);
	}
	
	/** For each CHRM condition that exists, handle the costs, QOL, and risk of mortality */
	for (int i = 0; i < SimContext::CHRM_NUM; i++) {
		
		if (patient->getDiseaseState()->hasTrueCHRMs[i]) {
			/** Get the stage of CHRMs and patient state */
			SimContext::GENDER_TYPE gender = patient->getGeneralState()->gender;
			int ageCat = getAgeCategoryCHRMs(patient->getGeneralState()->ageMonths, i);
			
			int stage = patient->getDiseaseState()->currCHRMStage[i];
			/** Add the risk of mortality */
			
			
			/** Accumulate the costs of each CHRM */
			double costCHRM = simContext->getCHRMsInputs()->costCHRMs[i][stage][gender][ageCat];
			if(patient->getDiseaseState()->numTrueCHRMs > 1){
				for(int j = 0; j < SimContext::CHRM_HISTORY_NUM_GROUPS; ++j){
					if(patient->getDiseaseState()->hasCHRMMortHistOfInterest[j]){
						costCHRM += simContext->getCHRMsInputs()->costAdjustmentMultiCHRMs[i][j][stage][gender];
					}
				}
			}
			// TODO CHRMs change assert to warning before release
			assert(costCHRM >= 0.0);
			incrementCostsCHRMs((SimContext::CHRM_TYPE)i,costCHRM);

			/** Accumulate the QOL modifiers for each CHRM */
			double qolCHRM = simContext->getCHRMsInputs()->QOLModCHRMs[i][stage][gender][ageCat];
			accumulateQOLModifier(qolCHRM);
		}
	}	
	// if the calculation type is marginal, accumulate the appropriate QOL modifier for multiple CHRMs based on the number of CHRMs the person has, ranging in single values from 2 to 10
	if ( simContext->getQOLInputs()->QOLCalculationType == SimContext::MARGINAL){
		if (patient->getDiseaseState()->numTrueCHRMs > 1){	
			accumulateQOLModifier(simContext->getCHRMsInputs()->QOLModMultipleCHRMs[patient->getDiseaseState()->numTrueCHRMs -2]);
		}
	}
	
	
} /* end performMonthlyUpdates */
