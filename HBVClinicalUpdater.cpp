#include "include.h"

/** \brief Constructor takes in the patient object */
HBVClinicalUpdater::HBVClinicalUpdater(Patient *patient) : StateUpdater(patient) {

}

/** \brief Destructor is empty, no cleanup required */
HBVClinicalUpdater::~HBVClinicalUpdater(void) {

}

/** \brief performInitialUpdates perform all of the state and statistics updates upon patient creation */
void HBVClinicalUpdater::performInitialUpdates() {
	/** First calls the parent function to perform general updates and initialization */
	StateUpdater::performInitialUpdates();
	setInitialHBVCareState();
	setMonthOfHBVDiagnosticInit(SimContext::NOT_APPL);
	setHBVStateTestResultPickup(false, SimContext::NOT_APPL, SimContext::HBV_STATE_UNINFECTED);
	setObservedHBVState(false, false, SimContext::HBV_STATE_UNINFECTED);
	// Roll for whether interval-based testing is available to this patient
	bool screenUnlinked = false;
	bool screenInCare = false;
	if(simContext->getHBVInputs()->enableHBV && simContext->getHBVInputs()->enableHBVDiagnostics){
		double randNum = CepacUtil::getRandomDouble(70061, patient);
		if (randNum < simContext->getHBVInputs()->HBVDiagnosticsIntvlTestEligibleProb[0]){
			screenUnlinked = true;
		}
		randNum = CepacUtil::getRandomDouble(70065, patient);
		if (randNum < simContext->getHBVInputs()->HBVDiagnosticsIntvlTestEligibleProb[1]){
			screenInCare = true;
		}
	}
	setIntvlHBVTestingEligibility(screenUnlinked, screenInCare);
} /* end performInitialUpdates */

/** \brief performMonthlyUpdates perform all of the state and statistics updates for a simulated month**/
void HBVClinicalUpdater::performMonthlyUpdates() {
	if (!simContext->getHBVInputs()->enableHBV || !simContext->getHBVInputs()->enableHBVDiagnostics){
		return;
	}
	if(simContext->getHBVInputs()->integratedHBVHIVClinic){
		if(patient->getHBVState()->isHBVLTFU){
			return;
		}
	}
	else if(simContext->getHBVInputs()->useHBVLTFU && patient->getHBVState()->linkedToHBVCare && !patient->getHBVState()->isHBVLTFU && rollForHBVLTFU()){
		return;
	}
	// TODO would they prefer this to be before model entry rather than Month 0?
	if (patient->getGeneralState()->monthNum == patient->getGeneralState()->initialMonthNum && patient->getHBVState()->isHBsAgPos){
		checkForStartingInCare();
	} 

	bool startHBVDiagnostics = false;
	// Roll for RTC before diagnostics because people should be tested in the RTC month
	if(patient->getHBVState()->isHBVLTFU){
		startHBVDiagnostics = rollForHBVRTC();
	}
	// Check regular criteria for people who did not start the month HBV LTFU
	else if(!patient->getHBVState()->hasPendingHBVTestResult){
		startHBVDiagnostics = evaluateStartHBVDiagnostics();	
	}
	if(startHBVDiagnostics){
		setMonthOfHBVDiagnosticInit(patient->getGeneralState()->monthNum);
		// Skip to testing HBV state only if they are already in care and the user has not enabled the use of the main HBV test in care
		if(patient->getHBVState()->linkedToHBVCare && !simContext->getHBVInputs()->useHBVTestAfterLinkage){
			performHBVStateTestingUpdates();
		}
		else{
			performHBVTestingUpdates();
		}	
	}
	// Check for changes in observed HBV state
	bool hasNewObservedState = false;
	if(patient->getHBVState()->hasPendingHBVTestResult && patient->getGeneralState()->monthNum >= patient->getHBVState()->monthOfHBVTestResultReturn){
		if(patient->getGeneralState()->tracingEnabled){
			tracer->printTrace(1, "**%d HBV STATE TEST RETURNED;\n", patient->getGeneralState()->monthNum);
		}
		// Update observed state if it has changed
		if(patient->getHBVState()->currObservedHBVState != patient->getHBVState()->stateTestResult){
			hasNewObservedState = true;
		}
		setObservedHBVState(true, hasNewObservedState, patient->getHBVState()->stateTestResult);
		
		if(patient->getGeneralState()->tracingEnabled){
			tracer->printTrace(1, "**%d OBSERVED HBV STATE: %s;\n", patient->getGeneralState()->monthNum, SimContext::HBV_STATE_STRS[patient->getHBVState()->currObservedHBVState]);
		}
		setHBVStateTestResultPickup(false);
	}
} /* end performMonthlyUpdates */

/** \brief checkForStartingInCare checks whether to bypass testing and go straight to care in the first simulation month. In its own function so that it can most easily be moved if they decide to do this in the initial updates rather than the initial monthly updater. 
 * If that move does take place, knock-on effects will need to be addressed. 
 * 
*/
void HBVClinicalUpdater::checkForStartingInCare(){
	double probStartInTreat = 0.0;
	SimContext::HBV_POS hbvPosState = patient->getHBVState()->currHBVPosState;
	if(patient->getDiseaseState()->infectedHIVState == SimContext::HIV_INF_NEG){
		probStartInTreat = simContext->getHBVInputs()->probHBVCareAtInitHIVNeg[hbvPosState];
	}
	else{
		probStartInTreat = simContext->getHBVInputs()->probHBVCareAtInitHIVPos[hbvPosState];
	}
	double randNum = CepacUtil::getRandomDouble(20011, patient);
	if(randNum < probStartInTreat){
		setHBVCareState(true);
		// If they entered the model already in care and have not started ART or PrEP as HBV treatment, it is assumed that their true HBV state is known for the purposes of determining HBV treatment policies
		if(!patient->getHBVState()->isOnTreatment){
			if(simContext->getHBVInputs()->provideHBVTreatment[hbvPosState]){
				startNextHBVTreatment(getHBVTreatmentLine(hbvPosState));
			}	
		}	
	}
} /* end checkForStartingInCare */

/** \brief evaluateStartHBVDiagnostics determines if the patient is eligible for HBV Diagnostics **/
bool HBVClinicalUpdater::evaluateStartHBVDiagnostics(){
	// always test at RTC - usually happening after a minimum number of months since LTFU
	if(simContext->getHBVInputs()->integratedHBVHIVClinic){
		if(patient->getMonitoringState()->careState == SimContext::HIV_CARE_RTC && patient->getGeneralState()->monthNum == patient->getMonitoringState()->monthOfLTFUStateChange){
			return true;
		}
		if(patient->getPrEPState()->careState == SimContext::PREP_CARE_RTC && patient->getGeneralState()->monthNum == patient->getPrEPState()->monthOfPrEPStart){
			return true; 
		}
	} 
	// return if too soon to reinitiate testing 
	if(patient->getHBVState()->monthOfLastHBVDiagnosticInit != SimContext::NOT_APPL){
		if(patient->getGeneralState()->monthNum - patient->getHBVState()->monthOfLastHBVDiagnosticInit < simContext->getHBVInputs()->HBVDiagnosticsInitMinMths){
			return false; 
		}
	}

	bool hasPassedOneCriteria = false;
	bool hasFailedOneCriteria = false;

	//Upon HIV Diagnosis
	if (simContext->getHBVInputs()->HBVDiagnosticsInitPolicies[SimContext::HBV_DIAG_INIT_HIV]){
		if (patient->getMonitoringState()->isDetectedHIVPositive && patient->getMonitoringState()->monthOfDetection == patient->getGeneralState()->monthNum)
			hasPassedOneCriteria = true;
		else
			hasFailedOneCriteria = true;
	}

	if (simContext->getHBVInputs()->HBVDiagnosticsInitPolicies[SimContext::HBV_DIAG_INIT_INEFF_ART]){
		if (patient->getARTState()->isOnART && patient->getARTState()->monthOfCurrRegimenStart == patient->getGeneralState()->monthNum && !simContext->getHBVInputs()->ARTRegimenHasHBVEfficacy[patient->getARTState()->currRegimenNum])
			hasPassedOneCriteria = true;
		else
			hasFailedOneCriteria = true;
	}

	//With Hepatitis Flare
	if (simContext->getHBVInputs()->HBVDiagnosticsInitPolicies[SimContext::HBV_DIAG_INIT_FLARE]){
		if (patient->getHBVState()->hasObservedHepatitisFlare){
			double randNum = CepacUtil::getRandomDouble(70060, patient);
			if (randNum < simContext->getHBVInputs()->HBVDiagnosticsInitObsvFlareProb){
				hasPassedOneCriteria = true;
			}
			else{
				hasFailedOneCriteria = true;
			}
		}
		else{
			hasFailedOneCriteria = true;
		}
	}

	//With OI
	if (simContext->getHBVInputs()->HBVDiagnosticsInitPolicies[SimContext::HBV_DIAG_INIT_OI]){
		if (patient->getDiseaseState()->hasCurrObservedOI){
			double randNum = CepacUtil::getRandomDouble(70062, patient);
			if (randNum < simContext->getHBVInputs()->HBVDiagnosticsInitObsvOIProb){
				hasPassedOneCriteria = true;
			}
			else{
				hasFailedOneCriteria = true;
			}
		}
		else{
			hasFailedOneCriteria = true;
		}
	}

	//Observed CD4
	if (simContext->getHBVInputs()->HBVDiagnosticsInitPolicies[SimContext::HBV_DIAG_INIT_CD4]){
		if (patient->getMonitoringState()->hasObservedCD4){
			double currCD4 = patient->getMonitoringState()->currObservedCD4;
			if (currCD4 >= simContext->getHBVInputs()->HBVDiagnosticsInitCD4Bounds[SimContext::LOWER_BOUND] && currCD4 <= simContext->getHBVInputs()->HBVDiagnosticsInitCD4Bounds[SimContext::UPPER_BOUND]){
				hasPassedOneCriteria = true;
			}	
			else{
				hasFailedOneCriteria = true;
			}	
		}
	}

	//Interval
	bool intvlPolicy = SimContext::HBV_DIAG_INIT_INTERVAL;
	int freqIndex = 0;
	if(patient->getHBVState()->linkedToHBVCare){
		intvlPolicy = simContext->getHBVInputs()->HBVDiagnosticsInitPolicies[SimContext::HBV_DIAG_INIT_INCARE_INTERVAL]; 
		freqIndex = 1;
	}
	if (simContext->getHBVInputs()->HBVDiagnosticsInitPolicies[intvlPolicy]){
		if(patient->getHBVState()->isIntvlHBVTestEligible[freqIndex] && (patient->getGeneralState()->monthNum % simContext->getHBVInputs()->HBVDiagnosticsIntvlTestOfferFreq[freqIndex] == 0)){
			hasPassedOneCriteria = true;
		}
		else
			hasFailedOneCriteria = true;
	}

	// return true if using OR evaluation and at least one criteria has been met,
	//	return true if using AND evaluation and at least one criteria has been met and none have failed,
	//	return false otherwise
	if (simContext->getHBVInputs()->HBVDiagnosticsInitPoliciesUseOrEvaluation && hasPassedOneCriteria){
		return true;
	}	
	if (!simContext->getHBVInputs()->HBVDiagnosticsInitPoliciesUseOrEvaluation && hasPassedOneCriteria && !hasFailedOneCriteria){
		return true;
	}	

	return false;
} /* end evaluateStartHBVDiagnostics */

/**	\brief rollForHBVRTC checks whether people who are LTFU from HBV care will return this month
 * 	\return true if they RTC this month, false if they remain lost
*/
bool HBVClinicalUpdater::rollForHBVRTC(){
	assert(!simContext->getHBVInputs()->integratedHBVHIVClinic);
	int monthsLost = patient->getGeneralState()->monthNum - patient->getHBVState()->monthOfHBVLTFU;
	if(monthsLost >= simContext->getHBVInputs()->minMonthsHBVLTFU){
		int stage = 2;
		if(monthsLost <= simContext->getHBVInputs()->HBVLTFUStageBounds[1]){
			stage = 1;
		}
		else if(monthsLost <= simContext->getHBVInputs()->HBVLTFUStageBounds[0]){
			stage = 0;
		}

		double randNum = CepacUtil::getRandomDouble(20012, patient);
		double probHBVRTC = 0.0;
		if(!patient->getHBVState()->hasHepatitisFlare){
			probHBVRTC = simContext->getHBVInputs()->probHBVRTC[stage][patient->getHBVState()->currTrueHBVState];
		}
		else{
			probHBVRTC = simContext->getHBVInputs()->probHBVRTC[stage][SimContext::HBV_NUM_STATES];
		}
		if(randNum < probHBVRTC){
			setHBVLTFUState(false);
			if(patient->getGeneralState()->tracingEnabled){
				tracer->printTrace(1, "**%d HBV RTC;\n", patient->getGeneralState()->monthNum);
			}
			return true;
		}
	}
	return false;
} //end rollForHBVRTC

bool HBVClinicalUpdater::rollForHBVLTFU(){
	// Should have returned out of the top of the function if the clinics are integrated
	assert(!simContext->getHBVInputs()->integratedHBVHIVClinic);
	int stage = 1;
	if(patient->getHBVState()->isOnTreatment && patient->getGeneralState()->monthNum < patient->getHBVState()->monthOfTreatStage2Start){
		stage = 0;
	}
	double randNum = CepacUtil::getRandomDouble(70066, patient);
	double probHBVLTFU = 0.0;
	if(!patient->getHBVState()->hasHepatitisFlare){
		probHBVLTFU = simContext->getHBVInputs()->probHBVLTFU[stage][patient->getHBVState()->currTrueHBVState];
	}
	else{
		probHBVLTFU = simContext->getHBVInputs()->probHBVLTFU[stage][SimContext::HBV_NUM_STATES];
	}
	if(randNum < probHBVLTFU){
		setHBVLTFUState(true);
		if(patient->getGeneralState()->tracingEnabled){
			tracer->printTrace(1, "**%d HBV LTFU;\n", patient->getGeneralState()->monthNum);
		}
		return true;
	}
	return false;
}


