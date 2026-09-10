#include "include.h"

/** \brief Constructor takes in the patient object */
ChronicOIClinicalUpdater::ChronicOIClinicalUpdater(Patient *patient) : StateUpdater(patient) {

}

/** \brief Destructor is empty, no cleanup required */
ChronicOIClinicalUpdater::~ChronicOIClinicalUpdater(void) {

}

/** \brief performInitialUpdates perform all of the state and statistics updates upon patient creation */
void ChronicOIClinicalUpdater::performInitialUpdates() {
	/** First calls the parent function to perform general updates and initialization */
	StateUpdater::performInitialUpdates();

	//Set everyone to not in Chronic OI Care
	setChronicOICareState(SimContext::CHRONIC_OI_CARE_UNLINKED);

	setInitialChronicOITreatmentState();
	/** Determine whether Chronic OI tests are available and initiate Chronic OI screening accordingly */
	bool testAvailable = false;
	//Check whether a first test is available for either symptom state
	if (simContext->getChronicOIInputs()->chronicOIDiagnosticsTestOrder[SimContext::CHRONIC_OI_ASYMP][0] != SimContext::NOT_APPL || simContext->getChronicOIInputs()->chronicOIDiagnosticsTestOrder[SimContext::CHRONIC_OI_SYMP][0] != SimContext::NOT_APPL){
		testAvailable = true;
	}
	setInitialChronicOIScreeningState(testAvailable);
	resetChronicOITesting(true);

	/** Set the initial Chronic OI proph state to not be on or scheduled for Chronic OI proph */
	setInitialChronicOIProphState();

	/** Identify the first available Chronic OI proph line */
	bool hasNext = false;
	int prophIndex = SimContext::NOT_APPL;
	int prophNum =  SimContext::NOT_APPL;
	for (int i = 0; i < SimContext::CHRONIC_OI_NUM_PROPHS; i++) {
		if (simContext->getChronicOIInputs()->prophOrder[i]!= SimContext::NOT_APPL) {
			hasNext = true;
			prophIndex = i;
			prophNum = simContext->getChronicOIInputs()->prophOrder[i];
			break;
		}
	}

	setNextChronicOIProph(hasNext, prophIndex, prophNum);
	
} /* end performInitialUpdates */

/** \brief performMonthlyUpdates perform all of the state and statistics updates for a simulated month**/
void ChronicOIClinicalUpdater::performMonthlyUpdates() {
	if (!simContext->getChronicOIInputs()->enableChronicOI)
		return;

	if (patient->getGeneralState()->monthNum == patient->getGeneralState()->initialMonthNum){
		rollForStartingInChronicOICare();
	}

	if (simContext->getChronicOIInputs()->allowMultipleTests){
		bool continueTesting = true;

		while(continueTesting){
			continueTesting = performChronicOIDiagnosticUpdates();
		}
	}
	else
		performChronicOIDiagnosticUpdates();
	performChronicOITreatmentUpdates();
	performChronicOILTFUUpdates();
	checkForChronicOITreatmentDefault();
	performChronicOIProphProgramUpdates();
	performChronicOITreatmentCostsUpdates();


} /* end performMonthlyUpdates */

/** \brief rollForStartingInChronicOICare rolls for whether patients should start already in Chronic OI care in Month 0 */
void ChronicOIClinicalUpdater::rollForStartingInChronicOICare() {
	if (!simContext->getChronicOIInputs()->enableChronicOIDiagnostics)
		return;
	//Check to see if patient should start in either type of Chronic OI Treatment automatically
	double probInitInActiveTreatment = simContext->getChronicOIInputs()->chronicOIDiagInitInActiveTreatment[patient->getChronicOIState()->currTrueChronicOIState];
	double probInitInLatentTreatment = simContext->getChronicOIInputs()->chronicOIDiagInitInLatentTreatment[patient->getChronicOIState()->currTrueChronicOIState];
	double probNotInitInTreatment = (1 - probInitInActiveTreatment) * (1 - probInitInLatentTreatment);
	double randNum = CepacUtil::getRandomDouble(100130, patient);
	if(randNum >= probNotInitInTreatment){
		//Set their Chronic OI state to in care
		setChronicOICareState(SimContext::CHRONIC_OI_CARE_IN_CARE);

		//Determine the type of diagnosis their treatment is associated with
		double probOnlyActiveTreatment = probInitInActiveTreatment * (1 - probInitInLatentTreatment);
		double probOnlyLatentTreatment = probInitInLatentTreatment * (1 - probInitInActiveTreatment);
		double distActiveTreat = 1.0;
		if ((probOnlyActiveTreatment + probOnlyLatentTreatment) > 0){
			distActiveTreat = probOnlyActiveTreatment/ (probOnlyActiveTreatment + probOnlyLatentTreatment);
			double randNum = CepacUtil::getRandomDouble(100131, patient);
			bool hasActivePosDiag = false;
			if(randNum < distActiveTreat){
				setChronicOIDiagnosticState(SimContext::CHRONIC_OI_DIAG_POS_ACTIVE);
				hasActivePosDiag = true;
			}
			else{
				setChronicOIDiagnosticState(SimContext::CHRONIC_OI_DIAG_POS_LATENT);
			}
			// Output tracing if enabled
			if (patient->getGeneralState()->tracingEnabled) {
				tracer->printTrace(1, "**%d LINKING TO CHRONIC OI CARE; Diagnosis: %s \n", patient->getGeneralState()->monthNum, hasActivePosDiag? SimContext::CHRONIC_OI_STATE_STRS[SimContext::CHRONIC_OI_STATE_ACTIVE]:SimContext::CHRONIC_OI_STATE_STRS[SimContext::CHRONIC_OI_STATE_LATENT]);
			}

			// If patient is HIV Pos and hsa not yet linked to HIV care, roll for detection and schedule initial visit if so
			if (patient->getDiseaseState()->infectedHIVState != SimContext::HIV_INF_NEG && !patient->getMonitoringState()->isLinked){
				double randNum = CepacUtil::getRandomDouble(140080, patient);
				double probDet = 0;
				if (simContext->getChronicOIInputs()->isIntegrated)
					probDet = simContext->getChronicOIInputs()->probHIVDetUponLinkageIntegrated;
				else
					probDet = simContext->getChronicOIInputs()->probHIVDetUponLinkageNonIntegrated;

				if (randNum < probDet) {
					if(patient->getMonitoringState()->isDetectedHIVPositive){
						setDetectedHIVState(true, SimContext::HIV_DET_CHRONIC_OI_PREV_DET);
						setLinkedState(true, SimContext::HIV_DET_CHRONIC_OI_PREV_DET);
					}
					else{
						setDetectedHIVState(true, SimContext::HIV_DET_CHRONIC_OI);
						setLinkedState(true, SimContext::HIV_DET_CHRONIC_OI);
					}

					// Set next month as a clinic visit
					scheduleInitialClinicVisit(patient->getGeneralState()->monthNum +1);
					if (patient->getGeneralState()->tracingEnabled){
						tracer->printTrace(1, "**%d HIV DETECTED AND LINKED BY CHRONIC OI;\n", patient->getGeneralState()->monthNum);
					}
				}
			}
			// if they are already HIV LTFU check for returning to HIV care upon linkage to Chronic OI care at integrated clinic
			else if(patient->getMonitoringState()->careState == SimContext::HIV_CARE_LTFU && simContext->getChronicOIInputs()->isIntegrated && simContext->getChronicOIInputs()->RTCForHIVUponLinkageIntegrated){
				setCurrLTFUState(SimContext::LTFU_STATE_RETURNED);
			}
		}
	}	
} /* end rollForStartingInChronicOICare */

/** \brief performChronicOIDiagnosticUpdates determines eligibility and performs diagnostics and Chronic OI tests
 * returns True if testing updates should be done twice this month (multiple tests in the same month must be enabled for that to happen after the function returns True) **/
bool ChronicOIClinicalUpdater::performChronicOIDiagnosticUpdates() {
	if (!simContext->getChronicOIInputs()->enableChronicOIDiagnostics)
		return false;

	bool doSecondTest = false;

	if (patient->getChronicOIState()->careState == SimContext::CHRONIC_OI_CARE_UNLINKED){
		bool startDiagnostics = false;
		bool hasSymptoms = patient->getChronicOIState()->currChronicOISymptoms;
		//If patient is unlinked to Chronic OI care and they have no ongoing tests check for eligibility to start testing
		if (patient->getChronicOIState()->currTestIndex == SimContext::NOT_APPL){
			startDiagnostics = evaluateStartChronicOIDiagnostics();
		}
		//Start a new testing chain
		if (startDiagnostics){
			setMonthOfDiagnosticInit();
			//Start a new testing chain if tests are available
			if(!patient->getChronicOIState()->chronicOITestAvailable){
				//If no tests available, check for provisional diagnosis
				performChronicOIDiagnosis(-1, hasSymptoms, true);
				return false;
			}
			else{
				setCurrChronicOITestIndex(0);
			}	
		}
		
		//If there are no pending results and they have a curr test do curr test
		if (!patient->getChronicOIState()->hasPendingResult && patient->getChronicOIState()->currTestIndex != SimContext::NOT_APPL){
			//Determine the test num of curr test
			int currTestNum = simContext->getChronicOIInputs()->chronicOIDiagnosticsTestOrder[hasSymptoms][patient->getChronicOIState()->currTestIndex];
			if (currTestNum != SimContext::NOT_APPL){
				performChronicOITest(currTestNum);
			}
		}

		//Check for results
		if (patient->getChronicOIState()->hasPendingResult &&  patient->getGeneralState()->monthNum >= patient->getChronicOIState()->monthOfResultPickup){
			bool willPickupResult = patient->getChronicOIState()->willPickupResult;
			bool resetTests = patient->getChronicOIState()->resetTestsOnPickup;
			int resultTestNum = patient->getChronicOIState()->currPendingResultTestNum;
			SimContext::CHRONIC_OI_TEST_RESULT result = patient->getChronicOIState()->currPendingResult;

			//Remove pending result
			setChronicOITestResultPickup(false, -1, false, SimContext::CHRONIC_OI_TEST_NEG, -1, false);
			int currIndex = patient->getChronicOIState()->currTestIndex;

			//Patient will pickup test
			if (willPickupResult){
				// Output tracing if enabled
				if (patient->getGeneralState()->tracingEnabled) {
					tracer->printTrace(1, "**%d CHRONIC OI TESTING PICKING UP RESULTS, index: %d, result: %s, reset tests: %s;\n", patient->getGeneralState()->monthNum,
						currIndex,
						SimContext::DIAG_STATUS_STRS[result],
						resetTests?"yes":"no");
				}

				//if reset test, do not count result and set curr test to first test
				if (resetTests){
					resetChronicOITesting();
				}
				else{
					//Update result of test 
					setChronicOITestResult(result, currIndex);
					
					//Determine if second test is available and if it should be done based on test sequence matrix
					//It can be done this month if multiple tests are enabled
					if (currIndex == 0 && simContext->getChronicOIInputs()->chronicOIDiagnosticsTestOrder[hasSymptoms][1] != SimContext::NOT_APPL){
						if (simContext->getChronicOIInputs()->chronicOIDiagnosticSequenceMatrix[hasSymptoms][patient->getChronicOIState()->testResults[0]]){
							doSecondTest = true;
							setCurrChronicOITestIndex(1);
						}
						else{
							//End of chain so interpret results
							performChronicOIDiagnosis(currIndex, hasSymptoms);
						}	
					}
					else{
						//End of chain so interpret results
						performChronicOIDiagnosis(currIndex, hasSymptoms);
					}	
				}
			}//end will pickup result
			else{
				// Output tracing if enabled
				if (patient->getGeneralState()->tracingEnabled) {
					tracer->printTrace(1, "**%d CHRONIC OI TESTING FAILIURE TO PICK UP RESULTS, index: %d, reset tests: %s;\n", patient->getGeneralState()->monthNum,
						currIndex,
						resetTests?"yes":"no");
				}

				//will not pickup result
				if (resetTests){
					resetChronicOITesting();
				}
			}
		}//end has pending result
	}
	return doSecondTest;

} /* end performChronicOIDiagnosticUpdates */


/** \brief performChronicOITreatmentUpdates handles treatment of Chronic OI for those in Chronic OI care */
void ChronicOIClinicalUpdater::performChronicOITreatmentUpdates() {
	if (patient->getChronicOIState()->careState != SimContext::CHRONIC_OI_CARE_IN_CARE)
		return;

	//If patient is not on treatment or not scheduled for treatment start them on initial line
	if (!patient->getChronicOIState()->isOnTreatment && !patient->getChronicOIState()->isScheduledForTreatment){
		// Roll for initial line

		int lineNum = SimContext::CHRONIC_OI_NUM_TREATMENTS - 1;
		double randNum = CepacUtil::getRandomDouble(60190, patient);

		for (int i = 0; i < SimContext::CHRONIC_OI_NUM_TREATMENTS; i++) {
			if (randNum < simContext->getChronicOIInputs()->chronicOITreatmentProbInitialLine[patient->getChronicOIState()->mostRecentDiagnosticResult][i]) {
				lineNum = i;
				break;
			}
			randNum -= simContext->getChronicOIInputs()->chronicOITreatmentProbInitialLine[patient->getChronicOIState()->mostRecentDiagnosticResult][i];
		}

		//determine lag to treatment start
		double timeLagMean = simContext->getChronicOIInputs()->monthsLagToTreatMean;
		double timeLagStdDev = simContext->getChronicOIInputs()->monthsLagToTreatStdDev;
		int timeLag = (int) (CepacUtil::getRandomGaussian(timeLagMean, timeLagStdDev, 60200, patient) + 0.5);
		if (timeLag < 0)
			timeLag = 0;

		//Schedule initial treatment
		scheduleNextChronicOITreatment(lineNum, patient->getGeneralState()->monthNum + timeLag, true);
	}

	// Evaluate treatment changes related to toxicity and success
	if (patient->getChronicOIState()->isOnTreatment) {
		int monthsTreat = patient->getGeneralState()->monthNum - patient->getChronicOIState()->monthOfTreatmentStart + patient->getChronicOIState()->previousTreatmentDuration;

		int treatNum = patient->getChronicOIState()->currTreatmentNum;
		SimContext::ChronicOIInputs::ChronicOITreatment chronicOITreat = simContext->getChronicOIInputs()->chronicOITreatments[treatNum];

		//Check to see if time to stop treatment
		if (monthsTreat >= chronicOITreat.totalDuration) {
			bool isSuccess = patient->getChronicOIState()->treatmentSuccess;

			SimContext::CHRONIC_OI_STATE chronicOIState = patient->getChronicOIState()->currTrueChronicOIState;

			//Change Chronic OI state if successful. Those who are latent or active move to the corresponding prev treated state. Those in other states stay where they are.
			if (isSuccess){
				//Remove them from the in care health state
				setChronicOICareState(SimContext::CHRONIC_OI_CARE_UNLINKED);
				if (chronicOIState == SimContext::CHRONIC_OI_STATE_ACTIVE){
					setChronicOICureState(SimContext::CHRONIC_OI_CURE_FULL);
					setChronicOIDiseaseState(SimContext::CHRONIC_OI_STATE_PREV_TREATED_ACTIVE, false, SimContext::CHRONIC_OI_INFECT_INITIAL, chronicOIState);
				} 
				else if(chronicOIState == SimContext::CHRONIC_OI_STATE_LATENT){
					setChronicOICureState(SimContext::CHRONIC_OI_CURE_FULL);
					setChronicOIDiseaseState(SimContext::CHRONIC_OI_STATE_PREV_TREATED_LATENT, false, SimContext::CHRONIC_OI_INFECT_INITIAL, chronicOIState);
				}
				// Output tracing if enabled
				if (patient->getGeneralState()->tracingEnabled) {
					tracer->printTrace(1, "**%d CHRONIC OI TREAT %d DURATION COMPLETED SUCCESSFULLY;\n", patient->getGeneralState()->monthNum, treatNum);
				}
			}
			//Patients who completed failed treatment line may have another line available
			else{
				if (patient->getGeneralState()->tracingEnabled) {
					tracer->printTrace(1, "**%d CHRONIC OI TREAT %d DURATION COMPLETED UNSUCCESSFULLY;\n", patient->getGeneralState()->monthNum, treatNum);
				}
				//If failed treatment roll for increased resistance
				if (chronicOIState != SimContext::CHRONIC_OI_STATE_UNINFECTED && !patient->getChronicOIState()->hasTreatmentResistance){
					double randNum = CepacUtil::getRandomDouble(60210, patient);
					if (randNum < simContext->getChronicOIInputs()->chronicOITreatmentProbResistAfterFail[treatNum]) {
						setChronicOITreatmentResistance(true);
						if (patient->getGeneralState()->tracingEnabled) {
							tracer->printTrace(1, "**%d CHRONIC OI TREAT RESISTANCE BEGINS;\n",patient->getGeneralState()->monthNum);
						}
					}
				}
				//Determine next line and schedule treatment 
				//Check to see if should repeat same line
				bool repeatLine = false;
				int nextLine = SimContext::NOT_APPL;
				if(patient->getChronicOIState()->hasMajorTreatmentTox){
					nextLine = chronicOITreat.nextTreatNumMajorTox;
				}
				else if (patient->getChronicOIState()->numRepeatCurrTreatment < simContext->getChronicOIInputs()->chronicOITreatmentMaxRepeats[treatNum]){
					double randNum = CepacUtil::getRandomDouble(60210, patient);
					if (randNum < simContext->getChronicOIInputs()->chronicOITreatmentProbRepeatLine[treatNum]){
						repeatLine = true;
						nextLine = treatNum;
					}	
				}
				else{
					nextLine = chronicOITreat.nextLineAfterFinishingFailed;
				}	
				if (nextLine != SimContext::NOT_APPL){
					scheduleNextChronicOITreatment(nextLine, patient->getGeneralState()->monthNum, false, repeatLine);
				}
				else{
					//Remove them from the in care health state if they have no next line
					setChronicOICareState(SimContext::CHRONIC_OI_CARE_UNLINKED);
				}
			}
			stopCurrChronicOITreatment(true, isSuccess);
		} //End if duration is complete
		else{
			//Check for early observed failure
			if (!patient->getChronicOIState()->treatmentSuccess){
				//Roll for observing failure early
				double randNum = CepacUtil::getRandomDouble(90210, patient);
				if (randNum < chronicOITreat.probObsvEarlyFail){
					setChronicOIEarlyFailure(treatNum);
					//Roll for whether early failure was observed using a test
					randNum = CepacUtil::getRandomDouble(60211, patient);
					if(randNum < chronicOITreat.probEarlyFailObservedWithTest){
						// Output tracing if enabled
						if (patient->getGeneralState()->tracingEnabled) {
							tracer->printTrace(1, "**%d EARLY CHRONIC OI TREATMENT FAILURE OBSERVED WITH A TEST;\n", patient->getGeneralState()->monthNum);
						}
						incrementCostsChronicOITreatment(chronicOITreat.costObsvEarlyFailureTest, treatNum);
					}
					else{
						// Output tracing if enabled
						if (patient->getGeneralState()->tracingEnabled) {
							tracer->printTrace(1, "**%d EARLY CHRONIC OI TREATMENT FAILURE OBSERVED;\n", patient->getGeneralState()->monthNum);
						}
					}
					
					//Roll for switch lines if available
					int nextLine = chronicOITreat.nextLineAfterObsvEarlyFail;
					randNum = CepacUtil::getRandomDouble(60212, patient);
					
					if (nextLine != SimContext::NOT_APPL && randNum < chronicOITreat.probSwitchEarlyFail){
						//Note that stopCurrChronicOITreatment is not called here
						if(patient->getGeneralState()->tracingEnabled){
							tracer->printTrace(1, "**%d Switch from Line %d to Line %d due to failure;\n", patient->getGeneralState()->monthNum, treatNum, nextLine);
						}
						scheduleNextChronicOITreatment(nextLine, patient->getGeneralState()->monthNum, false);
					}
				}
			}

			//Check for switching before duration is completed due to toxicity and schedule the switch if necessary - note that stopCurrChronicOITreatment() will not be called before they start the new line
			if(patient->getChronicOIState()->hasMajorTreatmentTox){
				int nextLine = chronicOITreat.nextTreatNumMajorTox;
				if (nextLine != SimContext::NOT_APPL){
					if(patient->getGeneralState()->tracingEnabled){
						tracer->printTrace(1, "**%d Switch from Line %d to Line %d due to major toxicity;\n", patient->getGeneralState()->monthNum, treatNum, nextLine);
					}
					scheduleNextChronicOITreatment(nextLine, patient->getGeneralState()->monthNum);
				}
			}
		}
	}//End if duration is not complete

	//Check to see if treatment is scheduled to start this month
	if (patient->getChronicOIState()->isScheduledForTreatment &&
		(patient->getGeneralState()->monthNum >= patient->getChronicOIState()->monthOfTreatmentStart)){
		startNextChronicOITreatment();
		performChronicOITreatEfficacyUpdates();
	}

} /* end performChronicOITreatmentUpdates */

/** \brief performChronicOILTFUUpdates handles LTFU and RTC in cases which are not handled by an integrated HIV/Chronic OI clinic */
void ChronicOIClinicalUpdater::performChronicOILTFUUpdates() {
	if (!simContext->getChronicOIInputs()->useChronicOILTFU)
		return;
	if (simContext->getChronicOIInputs()->isIntegrated && patient->getMonitoringState()->careState >= SimContext::HIV_CARE_IN_CARE)
		return;
	if (patient->getChronicOIState()->careState == SimContext::CHRONIC_OI_CARE_UNLINKED)
		return;
	SimContext::CHRONIC_OI_STATE chronicOIState = patient->getChronicOIState()->currTrueChronicOIState;
	//If patient is LTFU from Chronic OI roll for RTC
	if (patient->getChronicOIState()->careState == SimContext::CHRONIC_OI_CARE_LTFU){
		//Check if patient has exceded max months to remain LTFU and if so, unlink them from Chronic OI care
		int monthsLTFU = patient->getGeneralState()->monthNum - patient->getChronicOIState()->monthOfLTFU;
		if (monthsLTFU > simContext->getChronicOIInputs()->maxMonthsLTFU){
			setChronicOIRTC(true);
			return;
		}

		double probRTC;
		if (patient->getDiseaseState()->infectedHIVState == SimContext::HIV_INF_NEG)
			probRTC = simContext->getChronicOIInputs()->probRTCHIVNeg[chronicOIState];
		else
			probRTC = simContext->getChronicOIInputs()->probRTCHIVPos[chronicOIState];

		double randNum = CepacUtil::getRandomDouble(80060, patient);
		if (randNum < probRTC)
			setChronicOIRTC();
	}
	else{
		//Due to the timing of treatment start within the simulation month, the first Chronic OI treatment stage is calculated differently depending on whether it is at the end of the month (LTFU and costs: threshold month excluded) or the beginning of the month (toxicity: threshold month included)
		int stage = 1;
		if(patient->getChronicOIState()->isOnTreatment){
			int treatNum = patient->getChronicOIState()->currTreatmentNum;
			if((patient->getGeneralState()->monthNum - patient->getChronicOIState()->monthOfTreatmentStart + patient->getChronicOIState()->previousTreatmentDuration) < simContext->getChronicOIInputs()->chronicOITreatments[treatNum].stage1Duration)
				stage = 0;
		}		
		//Roll for going LTFU
		double probLTFU = simContext->getChronicOIInputs()->probLTFU[stage][chronicOIState];
		double randNum = CepacUtil::getRandomDouble(80060, patient);
		if (randNum < probLTFU)
			setChronicOILTFU();
	}


} /* end performChronicOILTFUUpdates */


/** \brief performChronicOIProphProgramUpdates evaluates Chronic OI proph policies and alters the treatment program */
void ChronicOIClinicalUpdater::performChronicOIProphProgramUpdates() {
	if (!simContext->getChronicOIInputs()->enableChronicOI)
		return;
	if (patient->getChronicOIState()->careState != SimContext::CHRONIC_OI_CARE_UNLINKED)
		return;

	// If patient is on proph, evaluate if they should drop out or stop by calling evaluateStopChronicOIProphPolicy() and update if so
	if (patient->getChronicOIState()->isOnProph) {
		int currProphIndex = patient->getChronicOIState()->currProphIndex;
		int currProphNum = patient->getChronicOIState()->currProphNum;

		// Roll for Chronic OI proph dropout first
		double randNum = CepacUtil::getRandomDouble(70070, patient);
		if (randNum < simContext->getChronicOIInputs()->probDropoffProph) {
			stopCurrChronicOIProph();

			//They are not eligible to get proph again if they drop out
			setChronicOIProphEligibility(false, true);

			// Output tracing if enabled
			if (patient->getGeneralState()->tracingEnabled) {
				tracer->printTrace(1, "**%d CHRONIC OI PROPH %d DROPOUT;\n",
				patient->getGeneralState()->monthNum, currProphNum);
			}
			return;
		}
		// For patients who did not drop out, check for completing the line
		bool finishedProphLine = false;
		int prophDuration = patient->getGeneralState()->monthNum - patient->getChronicOIState()->monthOfProphStart;
		if(prophDuration >= simContext->getChronicOIInputs()->prophDuration[currProphIndex] ){
			finishedProphLine = true;
		}
			
		if (finishedProphLine || evaluateStopChronicOIProphPolicy()){
			// Stop the Chronic OI proph
			stopCurrChronicOIProph(finishedProphLine);

			// determine the next Chronic OI proph that is available for use
			bool hasNext = false;
			int nextProphIndex = SimContext::NOT_APPL;
			int nextProphNum = SimContext::NOT_APPL;
			if (!patient->getChronicOIState()->hasMajorProphToxicity || simContext->getChronicOIInputs()->moveToNextProphAfterTox){
				for (int i = currProphIndex + 1; i < SimContext::CHRONIC_OI_NUM_PROPHS; i++) {
					if (simContext->getChronicOIInputs()->prophOrder[i] != SimContext::NOT_APPL) {
						hasNext = true;
						nextProphIndex = i;
						nextProphNum = simContext->getChronicOIInputs()->prophOrder[i];
						break;
					}
				}
			}
			setNextChronicOIProph(hasNext, nextProphIndex, nextProphNum);
		}
	}

	// If proph available and patient is not on proph or scheduled, evaluate whether to start by calling ChronicOIClinicalUpdater::evaluateStartChronicOIProphPolicy() and rolling for the lag to start time
	if (!patient->getChronicOIState()->isOnProph && patient->getChronicOIState()->hasNextProphAvailable && !patient->getChronicOIState()->isScheduledForProph) {
		if (evaluateStartChronicOIProphPolicy()) {
			bool isEligible = false;
			//Check for eligibility to get Chronic OI proph
			if (patient->getChronicOIState()->hasRolledForProphEligibility){
				isEligible = patient->getChronicOIState()->isEligibleForProph;
			}
			else{
				// Roll for being eligible to receive proph
				double probProph = 0.0;
				if (!patient->getMonitoringState()->isDetectedHIVPositive)
					probProph = simContext->getChronicOIInputs()->probReceiveProphNotKnownPos;
				else if (patient->getARTState()->isOnART)
					probProph = simContext->getChronicOIInputs()->probReceiveProphOnART;
				else
					probProph = simContext->getChronicOIInputs()->probReceiveProphKnownPosOffART;
				double randNum = CepacUtil::getRandomDouble(60160, patient);
				if (randNum < probProph)
					isEligible = true;
				setChronicOIProphEligibility(isEligible, true);
			}

			if (isEligible) {
				double timeLagMean = simContext->getChronicOIInputs()->monthsLagToProphStartMean;
				double timeLagStdDev = simContext->getChronicOIInputs()->monthsLagToProphStartStdDev;
				int timeLag = (int) (CepacUtil::getRandomGaussian(timeLagMean, timeLagStdDev, 60170, patient) + 0.5);
				if (timeLag < 0)
					timeLag = 0;
				scheduleNextChronicOIProph(patient->getGeneralState()->monthNum + timeLag);
			}
		}
	}

	// Start proph if scheduled to do so and reached month of schedule
	if (patient->getChronicOIState()->isScheduledForProph &&
		(patient->getGeneralState()->monthNum >= patient->getChronicOIState()->monthOfProphStart)) {
			startNextChronicOIProph();

			// Output tracing if enabled
			if (patient->getGeneralState()->tracingEnabled) {
				tracer->printTrace(1, "**%d START CHRONIC OI PROPH %d;\n",
					patient->getGeneralState()->monthNum,
					patient->getChronicOIState()->currProphNum);
			}
	}

} /* end performChronicOIProphProgramUpdates */

/** \brief performChronicOITreatmentCostsUpdates handles cost of untreated Chronic OI or costs related to Chronic OI treatment **/
void ChronicOIClinicalUpdater::performChronicOITreatmentCostsUpdates(){
	SimContext::CHRONIC_OI_STATE chronicOIState = patient->getChronicOIState()->currTrueChronicOIState;

	if (patient->getChronicOIState()->isOnTreatment){
		//Add costs related to Chronic OI treatment
		int monthOfTreatmentStart = patient->getChronicOIState()->monthOfTreatmentStart;
		SimContext::CHRONIC_OI_DIAG_STATE diagType = patient->getChronicOIState()->mostRecentDiagnosticResult;
		const double *costArray;

		if ((patient->getGeneralState()->monthNum - monthOfTreatmentStart)%simContext->getChronicOIInputs()->frequencyVisitCosts[diagType] == 0){
			costArray = simContext->getChronicOIInputs()->treatedCostsProviderVisit[diagType];
			incrementCostsChronicOIClinicVisit(costArray, true, 1.0);
		}

		if ((patient->getGeneralState()->monthNum - monthOfTreatmentStart)%simContext->getChronicOIInputs()->frequencyMedCosts[diagType] == 0){
			costArray = simContext->getChronicOIInputs()->treatedCostsMedVisit[diagType];
			incrementCostsChronicOIClinicVisit(costArray, false, 1.0);
		}
	}
	else{
		//Add costs of untreated Chronic OI if patient is active or latent
		const double *costArray;
		if (chronicOIState == SimContext::CHRONIC_OI_STATE_LATENT){
			costArray = simContext->getChronicOIInputs()->untreatedCosts[SimContext::CHRONIC_OI_POS_LATENT];
			incrementCostsChronicOIUntreated(costArray, SimContext::CHRONIC_OI_POS_LATENT, 1.0);
		}
		else if(chronicOIState == SimContext::CHRONIC_OI_STATE_ACTIVE )	{
			costArray = simContext->getChronicOIInputs()->untreatedCosts[SimContext::CHRONIC_OI_POS_ACTIVE];
			incrementCostsChronicOIUntreated(costArray,SimContext::CHRONIC_OI_POS_ACTIVE, 1.0);
		}
	}
} /* end performChronicOITreatmentCostsUpdates */

/** \brief evaluateStartChronicOIDiagnostics determines if the patient is eligible for Chronic OI Diagnostics **/
bool ChronicOIClinicalUpdater::evaluateStartChronicOIDiagnostics(){
	// check first whether this is too soon to intitiate a testing chain
	if(patient->getChronicOIState()->monthOfLastDiagnosticInit != SimContext::NOT_APPL){
		int monthsSinceLastInit = patient->getGeneralState()->monthNum - patient->getChronicOIState()->monthOfLastDiagnosticInit;
		if(monthsSinceLastInit < simContext->getChronicOIInputs()		->chronicOIDiagnosticsInitMinMths){
			return false;
		}	
	}

	bool hasPassedOneCriteria = false;
	bool hasFailedOneCriteria = false;

	//Upon HIV Detection
	if (simContext->getChronicOIInputs()->chronicOIDiagnosticsInitPolicies[SimContext::CHRONIC_OI_DIAG_INIT_HIV]){
		if (patient->getMonitoringState()->isDetectedHIVPositive && patient->getMonitoringState()->monthOfDetection == patient->getGeneralState()->monthNum)
			hasPassedOneCriteria = true;
		else
			hasFailedOneCriteria = true;
	}

	//With symptoms (signs of illness observed by the patient and/or clinician)
	if (simContext->getChronicOIInputs()->chronicOIDiagnosticsInitPolicies[SimContext::CHRONIC_OI_DIAG_INIT_SYMPTOMS]){
		if (patient->getChronicOIState()->currChronicOISymptoms){
			double randNum = CepacUtil::getRandomDouble(80060, patient);
			if (randNum < simContext->getChronicOIInputs()->chronicOIDiagnosticsInitSymptomsProb)
				hasPassedOneCriteria = true;
			else
				hasFailedOneCriteria = true;
		}
		else
			hasFailedOneCriteria = true;
	}

	//With current observed OI
	if (simContext->getChronicOIInputs()->chronicOIDiagnosticsInitPolicies[SimContext::CHRONIC_OI_DIAG_INIT_OI]){
		if (patient->getDiseaseState()->hasCurrObservedOI){
			double randNum = CepacUtil::getRandomDouble(80062, patient);
			if (randNum < simContext->getChronicOIInputs()->chronicOIDiagnosticsInitWithOIProb)
				hasPassedOneCriteria = true;
			else
				hasFailedOneCriteria = true;
		}	
		else{
			hasFailedOneCriteria = true;
		}	
	}

	//Observed CD4
	if (simContext->getChronicOIInputs()->chronicOIDiagnosticsInitPolicies[SimContext::CHRONIC_OI_DIAG_INIT_CD4]){
		if (patient->getMonitoringState()->hasObservedCD4){
			double currCD4 = patient->getMonitoringState()->currObservedCD4;
			if (currCD4 >= simContext->getChronicOIInputs()->chronicOIDiagnosticsInitCD4Bounds[SimContext::LOWER_BOUND] && currCD4 <= simContext->getChronicOIInputs()->chronicOIDiagnosticsInitCD4Bounds[SimContext::UPPER_BOUND])
				hasPassedOneCriteria = true;
			else
				hasFailedOneCriteria = true;
		}
	}

	//Calendar Month
	if (simContext->getChronicOIInputs()->chronicOIDiagnosticsInitPolicies[SimContext::CHRONIC_OI_DIAG_INIT_MONTH]){
		if (patient->getGeneralState()->monthNum == simContext->getChronicOIInputs()->chronicOIDiagnosticsInitMonth)
			hasPassedOneCriteria = true;
		else
			hasFailedOneCriteria = true;
	}

	// return true if using or evaluation and at least one criteria has been met,
	//	return true if using and evaluation and at least one criteria has been met and none have failed,
	//	return false otherwise
	if (simContext->getChronicOIInputs()->chronicOIDiagnosticsInitPoliciesUseOrEvaluation && hasPassedOneCriteria)
		return true;
	if (!simContext->getChronicOIInputs()->chronicOIDiagnosticsInitPoliciesUseOrEvaluation && hasPassedOneCriteria && !hasFailedOneCriteria){
		return true;
	}

	return false;

} /* end evaluateStartChronicOIDiagnostics */


/** \brief evaluateStartChronicOIProphPolicy determines if the start criteria for Chronic OI proph has been met
 *
 * \return true if Patient meets the Chronic OI Prophylaxis starting criteria */
bool ChronicOIClinicalUpdater::evaluateStartChronicOIProphPolicy() {
	// return false if there is not another available proph
	if (!patient->getChronicOIState()->hasNextProphAvailable)
		return false;
	// return false if on Chronic OI treatment
	if (patient->getChronicOIState()->isOnTreatment)
		return false;
	// return false if the patient is LTFU from HIV care at an integrated Chronic OI/HIV clinic and they can't start while HIV LTFU from the integrated clinic
	if(patient->getMonitoringState()->careState == SimContext::HIV_CARE_LTFU){
		if(simContext->getChronicOIInputs()->useChronicOILTFU && simContext->getChronicOIInputs()->isIntegrated && !simContext->getChronicOIInputs()->allowChronicOIProphStartWhileHIVLTFU ){
			return false;
		}
	}		
	bool hasPassedOneCriteria = false;
	bool hasFailedOneCriteria = false;

	//HIV Positive, Detected
	if (patient->getMonitoringState()->isDetectedHIVPositive){
		//All on proph criteria
		if (simContext->getChronicOIInputs()->startProphAllKnownPos){
			hasPassedOneCriteria = true;
		}

		// Evaluate the current observed CD4 criteria
		if (patient->getMonitoringState()->hasObservedCD4) {
			double currCD4 = patient->getMonitoringState()->currObservedCD4;
			if ((simContext->getChronicOIInputs()->startProphObservedCD4Bounds[SimContext::LOWER_BOUND] != SimContext::NOT_APPL) ||
			(simContext->getChronicOIInputs()->startProphObservedCD4Bounds[SimContext::UPPER_BOUND] != SimContext::NOT_APPL)) {
				if ((currCD4 >= simContext->getChronicOIInputs()->startProphObservedCD4Bounds[SimContext::LOWER_BOUND]) &&
				(currCD4 <= simContext->getChronicOIInputs()->startProphObservedCD4Bounds[SimContext::UPPER_BOUND])) {
					hasPassedOneCriteria = true;
				}
				else {
					hasFailedOneCriteria = true;
				}
			}
		}

		// Evaluate ART criteria
		if (simContext->getChronicOIInputs()->startProphARTStatusKnownPos != SimContext::NOT_APPL) {
			bool requiredARTStatus = (bool) simContext->getChronicOIInputs()->startProphARTStatusKnownPos;
			if(patient->getARTState()->isOnART == requiredARTStatus){
				hasPassedOneCriteria = true;
			}
			else{
				hasFailedOneCriteria = true;
			}
		}	

		if (simContext->getChronicOIInputs()->startProphObsvHistChronicOIKnownPos != SimContext::NOT_APPL) {
			bool requiredHistStatus = (bool) simContext->getChronicOIInputs()->startProphObsvHistChronicOIKnownPos;
			if(patient->getChronicOIState()->hasObservedHistChronicOI == requiredHistStatus){
				hasPassedOneCriteria = true;
			}
			else{
				hasFailedOneCriteria = true;
			}
		}	

		// return true if using or evaluation and at least one criteria has been met,
		//	return true if using and evaluation and at least one criteria has been met and none have failed,
		//	return false otherwise
		if (simContext->getChronicOIInputs()->startProphUseOrEvaluationKnownPos && hasPassedOneCriteria)
			return true;
		if (!simContext->getChronicOIInputs()->startProphUseOrEvaluationKnownPos && hasPassedOneCriteria && !hasFailedOneCriteria)
			return true;
	}
	//HIV Negatives and Undetected HIV+
	else{
		//All on proph criteria
		if (simContext->getChronicOIInputs()->startProphAllNotKnownPos){
			hasPassedOneCriteria = true;
		}

		// Evaluate history of active Chronic OI
		if (simContext->getChronicOIInputs()->startProphObsvHistChronicOINotKnownPos != SimContext::NOT_APPL) {
			bool requiredHistStatus = (bool) simContext->getChronicOIInputs()->startProphObsvHistChronicOINotKnownPos;
			if(patient->getChronicOIState()->hasObservedHistChronicOI == requiredHistStatus){
				hasPassedOneCriteria = true;
			}
			else{
				hasFailedOneCriteria = true;
			}
		}	

		// return true if using or evaluation and at least one criteria has been met,
		//	return true if using and evaluation and at least one criteria has been met and none have failed,
		//	return false otherwise
		if (simContext->getChronicOIInputs()->startProphUseOrEvaluationNotKnownPos && hasPassedOneCriteria)
			return true;
		if (!simContext->getChronicOIInputs()->startProphUseOrEvaluationNotKnownPos && hasPassedOneCriteria && !hasFailedOneCriteria)
			return true;
	}
	return false;

} /* end evaluateStartChronicOIProphPolicy */

/** \brief evaluateStopChronicOIProphPolicy determines if the stopping criteria for Chronic OI proph has been met
 *
 * \return true if Patient meets criteria for stopping Chronic OI prophylaxis
 **/
bool ChronicOIClinicalUpdater::evaluateStopChronicOIProphPolicy() {
	// return true if patient is on Chronic OI treatment
	bool hasPassedOneCriteria = false;
	bool hasFailedOneCriteria = false;

	//HIV Positive, Detected
	if (patient->getMonitoringState()->isDetectedHIVPositive){
		// Evaluate the current observed CD4 criteria
		if (patient->getMonitoringState()->hasObservedCD4) {
			double currCD4 = patient->getMonitoringState()->currObservedCD4;
			if ((simContext->getChronicOIInputs()->stopProphObservedCD4Bounds[SimContext::LOWER_BOUND] != SimContext::NOT_APPL) ||
				(simContext->getChronicOIInputs()->stopProphObservedCD4Bounds[SimContext::UPPER_BOUND] != SimContext::NOT_APPL)) {
				if ((currCD4 >= simContext->getChronicOIInputs()->stopProphObservedCD4Bounds[SimContext::LOWER_BOUND]) &&
				(currCD4 <= simContext->getChronicOIInputs()->stopProphObservedCD4Bounds[SimContext::UPPER_BOUND])) {
					hasPassedOneCriteria = true;
				}
				else {
					hasFailedOneCriteria = true;
				}
			}
		}

		// Evaluate months on proph criteria,
		if (simContext->getChronicOIInputs()->stopProphNumMonthsKnownPos != SimContext::NOT_APPL) {
			int monthsOnProph = patient->getGeneralState()->monthNum - patient->getChronicOIState()->monthOfProphStart;
			if (monthsOnProph >= simContext->getChronicOIInputs()->stopProphNumMonthsKnownPos) {
				hasPassedOneCriteria = true;
			}
			else {
				hasFailedOneCriteria = true;
			}
		}

		//Evaluate major toxicity criteria
		if (simContext->getChronicOIInputs()->stopProphMajorToxKnownPos){
			if (patient->getChronicOIState()->hasMajorProphToxicity) {
				hasPassedOneCriteria = true;
			}
			else {
				hasFailedOneCriteria = true;
			}
		}

		// return true if using or evaluation and at least one criteria has been met,
		//	return true if using and evaluation and at least one criteria has been met and none have failed,
		//	return false otherwise
		if (simContext->getChronicOIInputs()->stopProphUseOrEvaluationKnownPos && hasPassedOneCriteria)
			return true;
		if (!simContext->getChronicOIInputs()->stopProphUseOrEvaluationKnownPos && hasPassedOneCriteria && !hasFailedOneCriteria)
			return true;
	}
	else{
		//HIV Negatives and Undetected HIV+

		// Evaluate months on proph criteria,
		if (simContext->getChronicOIInputs()->stopProphNumMonthsNotKnownPos != SimContext::NOT_APPL) {
			int monthsOnProph = patient->getGeneralState()->monthNum - patient->getChronicOIState()->monthOfProphStart;
			if (monthsOnProph >= simContext->getChronicOIInputs()->stopProphNumMonthsNotKnownPos) {
				hasPassedOneCriteria = true;
			}
			else {
				hasFailedOneCriteria = true;
			}
		}

		//Evaluate major toxicity criteria
		if (simContext->getChronicOIInputs()->stopProphMajorToxNotKnownPos){
			if (patient->getChronicOIState()->hasMajorProphToxicity) {
				hasPassedOneCriteria = true;
			}
			else {
				hasFailedOneCriteria = true;
			}
		}

		// return true if using or evaluation and at least one criteria has been met,
		//	return true if using and evaluation and at least one criteria has been met and none have failed,
		//	return false otherwise
		if (simContext->getChronicOIInputs()->stopProphUseOrEvaluationNotKnownPos && hasPassedOneCriteria)
			return true;
		if (!simContext->getChronicOIInputs()->stopProphUseOrEvaluationNotKnownPos && hasPassedOneCriteria && !hasFailedOneCriteria)
			return true;
	}

	return false;
} /* end evaluateStopChronicOIProphPolicy */
