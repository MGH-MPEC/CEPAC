#include "include.h"

/** \brief Constructor takes in the patient object */
HVLTestUpdater::HVLTestUpdater(Patient *patient) : StateUpdater(patient) {

}

/** \brief Destructor is empty, no cleanup required */
HVLTestUpdater::~HVLTestUpdater(void) {

}

/** \brief performInitialUpdates perform all of the state and statistics updates upon patient creation */
void HVLTestUpdater::performInitialUpdates() {
	/** Calls the parent function to perform general updates and initialization */
	StateUpdater::performInitialUpdates();
	setPauseHVLTesting(false);
	resetHadHVLTest();
} /* end performInitialUpdates */

/** \brief performMonthlyUpdates perform all of the state and statistics updates for a simulated month */
void HVLTestUpdater::performMonthlyUpdates() {
	/** Return if patient is LTFU */
	if (patient->getMonitoringState()->currLTFUState == SimContext::LTFU_STATE_LOST)
		return;

    // The flag for HVL test having been performed this month is reset in CD4TestUpdater::performMonthlyUpdates because an HVL test can be performed during the CD4 test result return updates

    /** Perform test return updates */
    returnPendingHVLTests(false);

    // This actually simplifies the logic compared to the original version. I promise.
	bool hasRegularTest = false;
	int testThisMonth = SimContext::NOT_APPL;
    bool confirmFailure = false;
    bool reschedule = false;

    const Patient::ARTState *artState = patient->getARTState();

	// Check for test on ART start or restart
    if(artState->isOnART){
        const SimContext::ClinicInputs::ExtraTestsPolicy *extraTestPolicy = &(simContext->getClinicInputs()->extraTests[artState->currRegimenNum]);
        if (patient->getGeneralState()->monthNum - artState->monthOfCurrRegimenStart == extraTestPolicy->delayToExtraTests){
            if (artState->isOnResupp ? extraTestPolicy->testOnARTRestart : extraTestPolicy->testOnARTInit){
                testThisMonth = extraTestPolicy->hvlAssayNumber;
                // if specified HVL Assay is -1, will use regular test
                hasRegularTest = true;
                // if testing has been paused then restart regular testing
                if (extraTestPolicy->pauseRoutineHVLMonitoring){
                    setPauseHVLTesting(false);
                    scheduleHVLTest();
                }
            }
        } 
	}
	// Check for scheduled test
    if (!patient->getMonitoringState()->HVLTestingPaused &&
         patient->getMonitoringState()->hasScheduledHVLTest){
        if(patient->getMonitoringState()->monthOfScheduledHVLTest <= patient->getGeneralState()->monthNum){
            hasRegularTest = true;
        }
        else if(artState->isOnART){
            int monthsSinceLinkage = patient->getGeneralState()->monthNum - patient->getMonitoringState()->monthOfLinkage;
            int t = getTimeCatCD4HVLTesting(monthsSinceLinkage);
            if(t != SimContext::NOT_APPL && monthsSinceLinkage == simContext->getClinicInputs()->cd4HVLTestingPeriodStarts[t]){
                if (patient->getGeneralState()->tracingEnabled){
                    tracer->printTrace(1,"  %d Updating HVL testing schedule for new on-ART time period\n", patient->getGeneralState()->monthNum);
                }
                if(simContext->getClinicInputs()->testHVLatPeriodStart){
                    hasRegularTest = true;
                    reschedule = true;
                }
                scheduleHVLTest();
            }
        }    
    }
 
    // Check for repeat test or confirmatory test if patient will attend clinic
    // include edge cases for regular testing visits and monthly confirmatory testing
    bool testMonthly = simContext->getClinicInputs()->testMonthlyToConfirmFailure;
    // disable monthly confirmation testing if follow up tests are scheduled
    if(patient->getMonitoringState()->hvlFollowUpTests.size() > 0){
        testMonthly = false;
    }
    if ((artState->isOnART && !artState->hasObservedFailure) &&
        (hasRegularTest || testMonthly || willAttendClinicThisMonth()) ){
        /** possibility to trigger extra tests this month */
		if (patient->getPedsState()->ageCategoryPediatrics >= SimContext::PEDS_AGE_LATE){
            const SimContext::TreatmentInputs::ARTFailPolicy &failART = simContext->getTreatmentInputs()->failART[artState->currRegimenNum];           
            /** repeat failed regular HVL */
            if ((artState->numFailedHVLTests > 0) &&
                (artState->numFailedHVLTests < failART.diagnoseNumTestsFail)){
                hasRegularTest = true;
                confirmFailure = true;
            }     
            /** confirm immunologic failure - if a special test is designated for immunologic and/or clinical failure, this can be used instead of the regular HVL to confirm virologic failure as well */ 
            if (failART.diagnoseHVLAssayToConfirm != SimContext::NOT_APPL) {
                if ((artState->numFailedCD4Tests >= failART.diagnoseNumTestsFail) &&
                    (artState->numFailedHVLTests < failART.diagnoseNumTestsConfirm) ){
                    testThisMonth = failART.diagnoseHVLAssayToConfirm;
                    confirmFailure = true;
                }        
                /** confirm clinical failure */
                else if ((artState->numFailedOIs >= failART.OIsMinNum) &&
                    (artState->numFailedHVLTests < failART.diagnoseNumTestsConfirm) ){
                    testThisMonth = failART.diagnoseHVLAssayToConfirm;
                    confirmFailure = true;
                }
            }
		}
		else{ // use Peds inputs
            const SimContext::PedsInputs::ARTFailPolicy &failART = simContext->getPedsInputs()->failART[artState->currRegimenNum];
            /** repeat failed regular HVL */
            if ((artState->numFailedHVLTests > 0) &&
                (artState->numFailedHVLTests < failART.diagnoseNumTestsFail)){
                hasRegularTest = true;
                confirmFailure = true;
            }        
            /** confirm immunologic failure - if a special test is designated for immunologic and/or clinical failure, this can be used instead of the regular HVL to confirm virologic failure as well */
            if (failART.diagnoseHVLAssayToConfirm != SimContext::NOT_APPL){
                if((artState->numFailedCD4Tests >= failART.diagnoseNumTestsFail) &&
                    (artState->numFailedHVLTests < failART.diagnoseNumTestsConfirm)){
                    testThisMonth = failART.diagnoseHVLAssayToConfirm;
                    confirmFailure = true;
                }
                /** confirm clinical failure */
                else if ( (failART.diagnoseHVLAssayToConfirm != SimContext::NOT_APPL) &&
                    (artState->numFailedOIs >= failART.OIsMinNum) &&
                    (artState->numFailedHVLTests < failART.diagnoseNumTestsConfirm)){
                    testThisMonth = failART.diagnoseHVLAssayToConfirm;
                    confirmFailure = true;
                }
            }
        }// end if pediatric
	}//end if on ART and no observed failure

	// Check if a follow-up HVL test triggered by previous failed test is due to be performed
	int followUpTest = returnScheduledHVLFollowUp();

	if (followUpTest != SimContext::NOT_APPL){
        testThisMonth = followUpTest;
        if(patient->getGeneralState()->tracingEnabled){
            tracer->printTrace(1,"  %d FOLLOW UP HVL TEST THIS MONTH = %d ;\n", patient->getGeneralState()->monthNum, followUpTest);
        }
	}

    // Determine which regular HVL assay to perform if applicable and not overridden by OI/CD4 failure confirmation or a scheduled follow up test
    if (testThisMonth == SimContext::NOT_APPL && hasRegularTest){
        if (artState->hasTakenART){
            int monthsSinceLinkage = patient->getGeneralState()->monthNum - patient->getMonitoringState()->monthOfLinkage;
            int t = getTimeCatCD4HVLTesting(monthsSinceLinkage);
            if (t != SimContext::NOT_APPL){
                testThisMonth = simContext->getClinicInputs()->hvlTestNumberForInterval[t];
            }
        }
        else {
            testThisMonth = simContext->getClinicInputs()->hvlTestNumberOffART;
        }
    }
  
    // Perform test if applicable
    if (testThisMonth != SimContext::NOT_APPL){
        scheduleEmergencyClinicVisit(SimContext::EMERGENCY_TEST, patient->getGeneralState()->monthNum);
        performHVLTest(testThisMonth, confirmFailure);
        //If a special same-month test was just offered but not performed and it should be reoffered, schedule it now for reoffer next month.
        if(reschedule && !patient->getMonitoringState()->hadHVLTestThisMonth){
            scheduleHVLTest(true);
        }
	}
} /* end performMonthlyUpdates */
