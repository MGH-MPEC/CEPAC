#include "include.h"

/** \brief Constructor takes in the patient object */
CD4TestUpdater::CD4TestUpdater(Patient *patient) : StateUpdater(patient) {

}

/** \brief Destructor is empty, no cleanup required */
CD4TestUpdater::~CD4TestUpdater(void) {

}

/** \brief performInitialUpdates perform all of the state and statistics updates upon patient creation */
void CD4TestUpdater::performInitialUpdates() {
	/** Calls the parent function to perform general updates and initialization */
	StateUpdater::performInitialUpdates();
	setPauseCD4Testing(false);
	resetHadCD4Test();
} /* end performInitialUpdates */

/** \brief performMonthlyUpdates perform all of the state and statistics updates for a simulated month */
void CD4TestUpdater::performMonthlyUpdates() {
	/** Return if patient is LTFU */
	if (patient->getMonitoringState()->currLTFUState == SimContext::LTFU_STATE_LOST)
		return;

    // reset flag for CD4 test having been performed this month
    resetHadCD4Test();
    // also reset the flag for HVL test having been performed, because one can be performed during CD4 test result return
    resetHadHVLTest();

    /** Perform test return updates */
    returnPendingCD4Tests(false);

    // This actually simplifies the logic. I promise.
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
                testThisMonth = extraTestPolicy->cd4AssayNumber;
                // if specified CD4 Assay is -1, will use regular test
                hasRegularTest = true;
                // if testing has been paused then restart regular testing
                if (extraTestPolicy->pauseRoutineCD4Monitoring){
                    setPauseCD4Testing(false);
                    scheduleCD4Test();
                }
            }
        } 
	}
	// Check for scheduled test
    if (!patient->getMonitoringState()->CD4TestingPaused &&
        patient->getMonitoringState()->hasScheduledCD4Test){
        if(patient->getMonitoringState()->monthOfScheduledCD4Test <= patient->getGeneralState()->monthNum){
            hasRegularTest = true;
        }
        else if(artState->isOnART){
            int monthsSinceLinkage = patient->getGeneralState()->monthNum - patient->getMonitoringState()->monthOfLinkage;
            int t = getTimeCatCD4HVLTesting(monthsSinceLinkage);
            if(t != SimContext::NOT_APPL && monthsSinceLinkage == simContext->getClinicInputs()->cd4HVLTestingPeriodStarts[t]){
                if (patient->getGeneralState()->tracingEnabled){
                    tracer->printTrace(1,"  %d Updating CD4 testing schedule for new on-ART time period\n", patient->getGeneralState()->monthNum);
                }
                if(simContext->getClinicInputs()->testCD4atPeriodStart){
                    hasRegularTest = true;
                    reschedule = true;
                }
                scheduleCD4Test();
            }
        }    
    }

    // Check for repeat test or confirmatory test if patient will attend clinic
    // include edge cases for regular testing visits and monthly confirmatory testing
    if ((artState->isOnART && !artState->hasObservedFailure) &&
        (hasRegularTest || simContext->getClinicInputs()->testMonthlyToConfirmFailure || willAttendClinicThisMonth()) ){
        int artLineNum = artState->currRegimenNum;
		if (patient->getPedsState()->ageCategoryPediatrics>=SimContext::PEDS_AGE_LATE){
			const SimContext::TreatmentInputs::ARTFailPolicy &failART = simContext->getTreatmentInputs()->failART[artLineNum];
            if ((failART.diagnoseCD4AssayToConfirm != SimContext::NOT_APPL) &&
                (artState->numFailedOIs >= failART.OIsMinNum) &&
                (artState->numFailedCD4Tests < failART.diagnoseNumTestsConfirm)){
                    testThisMonth = failART.diagnoseCD4AssayToConfirm;
                    confirmFailure = true;
            }    
            else if ((artState->numFailedCD4Tests > 0) &&
                (artState->numFailedCD4Tests < failART.diagnoseNumTestsFail)){
                    hasRegularTest = true;
                    confirmFailure = true; 
			}
		}
		else{
			const SimContext::PedsInputs::ARTFailPolicy &failART = simContext->getPedsInputs()->failART[artLineNum];
            if ((failART.diagnoseCD4AssayToConfirm != SimContext::NOT_APPL) &&
                (artState->numFailedOIs >= failART.OIsMinNum) &&
                (artState->numFailedCD4Tests < failART.diagnoseNumTestsConfirm)){
                    testThisMonth = failART.diagnoseCD4AssayToConfirm;
                    confirmFailure = true;
            }        
            else if ((artState->numFailedCD4Tests > 0) &&
                 (artState->numFailedCD4Tests < failART.diagnoseNumTestsFail)){
                    hasRegularTest = true;
                    confirmFailure = true;     
			}
		}
	}

    // Determine which regular CD4 assay to perform if applicable and not overridden by OI Confirm
    if (testThisMonth == SimContext::NOT_APPL && hasRegularTest){
        if (artState->hasTakenART){
            int monthsSinceLinkage = patient->getGeneralState()->monthNum - patient->getMonitoringState()->monthOfLinkage;
            int t = getTimeCatCD4HVLTesting(monthsSinceLinkage);
            if (t != SimContext::NOT_APPL){
                testThisMonth = simContext->getClinicInputs()->cd4TestNumberForInterval[t];
	        }
		}
		else {
            testThisMonth = simContext->getClinicInputs()->cd4TestNumberOffART;
		}
	}

    // Perform test if applicable
    if (testThisMonth != SimContext::NOT_APPL){
        scheduleEmergencyClinicVisit(SimContext::EMERGENCY_TEST, patient->getGeneralState()->monthNum);
        performCD4Test(testThisMonth, confirmFailure);
        //If a special same-month test was just offered but not performed and it should be reoffered, schedule it now for reoffer next month.
        if(reschedule && !patient->getMonitoringState()->hadCD4TestThisMonth){
            scheduleCD4Test(true);
        }
	}
} /* end performMonthlyUpdates */

