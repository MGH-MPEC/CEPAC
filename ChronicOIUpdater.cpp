#include "include.h"

/** \brief Constructor takes in the patient object */
ChronicOIUpdater::ChronicOIUpdater(Patient *patient) : StateUpdater(patient) {

}

/** \brief Destructor is empty, no cleanup required */
ChronicOIUpdater::~ChronicOIUpdater(void) {

}

/** \brief performInitialUpdates perform all of the state and statistics updates upon patient creation */
void ChronicOIUpdater::performInitialUpdates() {
	/** First calls the parent function to perform general updates and initialization */
	StateUpdater::performInitialUpdates();

	if (!simContext->getChronicOIInputs()->enableChronicOI){
		setChronicOIDiseaseState(SimContext::CHRONIC_OI_STATE_UNINFECTED, false, SimContext::CHRONIC_OI_INFECT_PREVALENT, SimContext::CHRONIC_OI_STATE_UNINFECTED);
		return;
	}

	/** Set the initial Chronic OI disease state */
	SimContext::CHRONIC_OI_STATE chronicOIState = SimContext::CHRONIC_OI_STATE_UNINFECTED;
	SimContext::CHRONIC_OI_CURE amountCured = SimContext::CHRONIC_OI_CURE_NONE;

	SimContext::CD4_STRATA cd4Strata;
	if (patient->getDiseaseState()->infectedHIVState != SimContext::HIV_INF_NEG)
		cd4Strata = patient->getDiseaseState()->currTrueCD4Strata;

	double randNum = CepacUtil::getRandomDouble(140010, patient);
	double distProb = 0;
	for (int i = 0; i < SimContext::CHRONIC_OI_NUM_STATES; i++) {
		if (patient->getDiseaseState()->infectedHIVState == SimContext::HIV_INF_NEG){
			distProb = simContext->getChronicOIInputs()->probChronicOIStateAtEntryHIVNeg[i];
		}
		else{
			distProb = simContext->getChronicOIInputs()->probChronicOIStateAtEntryHIVPos[cd4Strata][i];
		}

		if ((distProb > 0) &&
			(randNum < distProb)) {
				chronicOIState = (SimContext::CHRONIC_OI_STATE) i;
				break;
		}
		randNum -= distProb;
	}

	bool hasProphResistance = false;
	bool hasTreatmentResistance = false;
	/** Draw for Chronic OI drug resistance */
	if (chronicOIState != SimContext::CHRONIC_OI_STATE_UNINFECTED) {
		// Set initial Chronic OI resistance 
		randNum = CepacUtil::getRandomDouble(140020, patient);
		if(randNum < simContext->getChronicOIInputs()->probInitProphResistance){
			hasProphResistance = true;
		}
		randNum = CepacUtil::getRandomDouble(140021, patient);
		if(randNum < simContext->getChronicOIInputs()->probInitTreatmentResistance){
			hasTreatmentResistance = true;
		}	

		if(chronicOIState == SimContext::CHRONIC_OI_STATE_LATENT_TREAT_DEFAULT || chronicOIState == SimContext::CHRONIC_OI_STATE_ACTIVE_TREAT_DEFAULT){
			amountCured = SimContext::CHRONIC_OI_CURE_PARTIAL;
		}
		if(chronicOIState == SimContext::CHRONIC_OI_STATE_PREV_TREATED_LATENT || chronicOIState == SimContext::CHRONIC_OI_STATE_PREV_TREATED_ACTIVE){
			amountCured = SimContext::CHRONIC_OI_CURE_FULL;
		}
	}

	setChronicOIProphResistance(hasProphResistance);
	setChronicOITreatmentResistance(hasTreatmentResistance, false);
	setChronicOICureState(amountCured);
	setChronicOIDiseaseState(chronicOIState, chronicOIState != SimContext::CHRONIC_OI_STATE_UNINFECTED, SimContext::CHRONIC_OI_INFECT_PREVALENT, SimContext::CHRONIC_OI_STATE_UNINFECTED);
	
	/** Draw for symptoms at entry */
	double probSymptoms = 0; 
	randNum = CepacUtil::getRandomDouble(140025, patient);
	if (patient->getDiseaseState()->infectedHIVState == SimContext::HIV_INF_NEG){
		probSymptoms = simContext->getChronicOIInputs()->probChronicOISymptomsAtEntryHIVNeg[patient->getChronicOIState()->currTrueChronicOIState];
	}
	else{
		probSymptoms = simContext->getChronicOIInputs()->probChronicOISymptomsAtEntryHIVPos[cd4Strata][patient->getChronicOIState()->currTrueChronicOIState];
	}
	if (randNum < probSymptoms)
		setChronicOISymptoms(true, true);
	else
		setChronicOISymptoms(false);
	
	/** Add the initial chronic OI state to the runStats for "at entry" */
	countInitialChronicOIState();

} /* end performInitialUpdates */

/** \brief performMonthlyUpdates perform all of the state and statistics updates for a simulated month
 *
 * Depending on Patient's current true Chronic OI disease state, call one of the following
 * 	- ChronicOIUpdater::performUninfectedChronicOIUpdates()
 *  - ChronicOIUpdater::performLatentChronicOIUpdates()
 *  - ChronicOIUpdater::performActiveChronicOIUpdates()
 *  - ChronicOIUpdater::performTreatDefaultChronicOIUpdates()
 *  - ChronicOIUpdater::performPrevTreatChronicOIUpdates()
 **/
void ChronicOIUpdater::performMonthlyUpdates() {
	if (!simContext->getChronicOIInputs()->enableChronicOI)
		return;

	if (patient->getChronicOIState()->currTrueChronicOIState == SimContext::CHRONIC_OI_STATE_UNINFECTED)
		performUninfectedChronicOIUpdates();
	if (patient->getChronicOIState()->currTrueChronicOIState == SimContext::CHRONIC_OI_STATE_PREV_TREATED_LATENT ||patient->getChronicOIState()->currTrueChronicOIState == SimContext::CHRONIC_OI_STATE_PREV_TREATED_ACTIVE)
		performPrevTreatChronicOIUpdates();
	if (patient->getChronicOIState()->currTrueChronicOIState == SimContext::CHRONIC_OI_STATE_LATENT_TREAT_DEFAULT || patient->getChronicOIState()->currTrueChronicOIState == SimContext::CHRONIC_OI_STATE_ACTIVE_TREAT_DEFAULT)
		performTreatDefaultChronicOIUpdates();
	if (patient->getChronicOIState()->currTrueChronicOIState == SimContext::CHRONIC_OI_STATE_LATENT)
		performLatentChronicOIUpdates();
	if (patient->getChronicOIState()->currTrueChronicOIState == SimContext::CHRONIC_OI_STATE_ACTIVE)
		performActiveChronicOIUpdates();
	if(patient->getGeneralState()->monthNum != 0)
		rollForSymptoms();
	//Add mortality risk for death from Chronic OI, modified by treatment success or failure where applicable - active states only; non-Active states do not incur risk of death from Chronic OI 
	SimContext::CHRONIC_OI_STATE currChronicOIState = patient->getChronicOIState()->currTrueChronicOIState;
	if( currChronicOIState == SimContext::CHRONIC_OI_STATE_ACTIVE ){
		double probChronicOIDeath = 0.0;
		int stage = 1;
		int timeSinceActive = patient->getGeneralState()->monthNum - patient->getChronicOIState()->monthOfChronicOIStateChange;
		if(timeSinceActive <= simContext->getChronicOIInputs()->mortalityMthThreshold){
			stage = 0;
		}
		if (patient->getDiseaseState()->infectedHIVState == SimContext::HIV_INF_NEG){
			probChronicOIDeath = simContext->getChronicOIInputs()->probDeathHIVNeg[stage];
		}
		// HIV positive patients
		else{
			SimContext::CD4_STRATA cd4Strata = patient->getDiseaseState()->currTrueCD4Strata;
			probChronicOIDeath = simContext->getChronicOIInputs()->probDeathHIVPos[stage][cd4Strata];
		}

		//Modify by treatment status
		int timeOnTreatment = SimContext::NOT_APPL;
		if (patient->getChronicOIState()->isOnTreatment){
			timeOnTreatment = patient->getGeneralState()->monthNum - patient->getChronicOIState()->monthOfTreatmentStart;
		}	
		else if(patient->getChronicOIState()->hasIncompleteTreatment && patient->getGeneralState()->monthNum <= patient->getChronicOIState()->monthOfMortMultStop){
			timeOnTreatment = patient->getChronicOIState()->previousTreatmentDuration;
		}

		if(timeOnTreatment != SimContext::NOT_APPL){
			double treatMult;
			if(patient->getDiseaseState()->infectedHIVState == SimContext::HIV_INF_NEG){
				if(patient->getChronicOIState()->treatmentSuccess){
					treatMult = simContext->getChronicOIInputs()->mortMultTreatSuccessHIVNeg[2];
					for (int i = 0; i < 2; i++) {
						if(timeOnTreatment <= simContext->getChronicOIInputs()->mortMultTreatSuccessBounds[i]){
							treatMult = simContext->getChronicOIInputs()->mortMultTreatSuccessHIVNeg[i];
							break;
						}	
					}
				}	
				else{
					treatMult = simContext->getChronicOIInputs()->mortMultTreatFailureHIVNeg[2];
					for (int i = 0; i < 2; i++) {
						if(timeOnTreatment <= simContext->getChronicOIInputs()->mortMultTreatFailureBounds[i]){
							treatMult = simContext->getChronicOIInputs()->mortMultTreatFailureHIVNeg[i];
							break;
						}	
					}
				}	
			}	
			else{
				if(patient->getChronicOIState()->treatmentSuccess){
					treatMult = simContext->getChronicOIInputs()->mortMultTreatSuccessHIVPos[patient->getDiseaseState()->currTrueCD4Strata][2];
					for (int i = 0; i < 2; i++) {
						if(timeOnTreatment <= simContext->getChronicOIInputs()->mortMultTreatSuccessBounds[i]){
							treatMult = simContext->getChronicOIInputs()->mortMultTreatSuccessHIVPos[patient->getDiseaseState()->currTrueCD4Strata][i];
							break;
						}	
					}
				}	
				else{
					treatMult = simContext->getChronicOIInputs()->mortMultTreatFailureHIVPos[patient->getDiseaseState()->currTrueCD4Strata][2];
					for (int i = 0; i < 2; i++) {
						if(timeOnTreatment <= simContext->getChronicOIInputs()->mortMultTreatFailureBounds[i]){
							treatMult = simContext->getChronicOIInputs()->mortMultTreatFailureHIVPos[patient->getDiseaseState()->currTrueCD4Strata][i];
							break;
						}
					}
				}	
			}	
			probChronicOIDeath = CepacUtil::probRateMultiply(probChronicOIDeath, treatMult);
		}
		// Modify by calendar month multiplier for the time period
		int period = 2;
		for (int i = 0; i < 2; i++) {
			if (patient->getGeneralState()->monthNum  <= simContext->getChronicOIInputs()->mortMultTimeBounds[i]) {
				period = i;
				break;
			}
		}	
		probChronicOIDeath = CepacUtil::probRateMultiply(probChronicOIDeath, simContext->getChronicOIInputs()->mortMultTime[period]);

		if(probChronicOIDeath > 0){
			addMortalityRisk(SimContext::DTH_CHRONIC_OI, probChronicOIDeath);
		}	
	}
}
 /* end performMonthlyUpdates */			

/** \brief performUninfectedChronicOIUpdates determines if a first Chronic OI infection occurs from the no history state*/
void ChronicOIUpdater::performUninfectedChronicOIUpdates() {
	//Roll for Chronic OI infection, or reinfection if they previously had Latent Chronic OI which was treated with prophylaxis before progression to the Active state
	rollForInfection(SimContext::CHRONIC_OI_STATE_UNINFECTED);
} /* end performUninfectedChronicOIUpdates */

/** \brief performLatentChronicOIUpdates determines if Chronic OI progresses to Active or a reinfection occurs from the latent state */
void ChronicOIUpdater::performLatentChronicOIUpdates() {
	//Roll for self-cure if enabled
	if(simContext->getChronicOIInputs()->enableSelfCure){
		double probSelfCure = simContext->getChronicOIInputs()->selfCureProb[SimContext::CHRONIC_OI_POS_LATENT][2];
		int timeSinceInfection = patient->getGeneralState()->monthNum - patient->getChronicOIState()->monthOfChronicOIStateChange;
		for (int i = 0; i < 2; i++) {
			if(timeSinceInfection <= simContext->getChronicOIInputs()->selfCureTimeBounds[SimContext::CHRONIC_OI_POS_LATENT][i]){
				probSelfCure = simContext->getChronicOIInputs()->selfCureProb[SimContext::CHRONIC_OI_POS_LATENT][i];
				break;
			}	
		}
		double randNum = CepacUtil::getRandomDouble(140067, patient);
		if(randNum < probSelfCure){
			setChronicOISelfCure(SimContext::CHRONIC_OI_STATE_LATENT);
			return;
		}	
	}	

	//Roll for Chronic OI reinfection
	rollForInfection(SimContext::CHRONIC_OI_STATE_LATENT);
	//If a patient with Latent Chronic OI gets reinfected, their chronic OI state will still be Latent, but they may have a strain which is resistant to the drugs used in prophylaxis and/or treatment. They can be reinfected and progress from Latent to Active in the same month.

	const SimContext::ChronicOIInputs *chronicOIInputs = simContext->getChronicOIInputs();

	// Calculate probability of progression
	double probProgression = 0.0;
	SimContext::CD4_STRATA cd4Strata;
	int stage = 1;
	int timeSinceLatent = patient->getGeneralState()->monthNum - patient->getChronicOIState()->monthOfChronicOIStateChange;
	if (timeSinceLatent <= simContext->getChronicOIInputs()->probProgressionMthThreshold)
		stage = 0;
	if (patient->getDiseaseState()->infectedHIVState != SimContext::HIV_INF_NEG){
		cd4Strata = patient->getDiseaseState()->currTrueCD4Strata;
		probProgression = chronicOIInputs->probProgressionHIVPos[stage][cd4Strata];
	}
	else
		probProgression = chronicOIInputs->probProgressionHIVNeg[stage];

	// Modify prob by proph efficacy if on Chronic OI proph
	bool hasProphEfficacy = false;
	// Decay multiplier is equal to 1 until they reach the decay period after stopping
	double prophDecayMult = 1.0;
	
	if (patient->getChronicOIState()->isOnProph){
		hasProphEfficacy = true;
	}
	else if (patient->getChronicOIState()->hasCompletedProph){
		int recentProphNum = patient->getChronicOIState()->mostRecentProphNum;
		int effHorizon = chronicOIInputs->chronicOIProphInputs[recentProphNum].monthsOfEfficacyProgression;
		int decayPeriod = chronicOIInputs->chronicOIProphInputs[recentProphNum].decayPeriodProgression;
		if(patient->getGeneralState()->monthNum <=
			patient->getChronicOIState()->monthOfProphStop + effHorizon + decayPeriod){
			hasProphEfficacy = true;
			if(patient->getGeneralState()->monthNum > patient->getChronicOIState()->monthOfProphStop + effHorizon){
				int monthsSinceDecay = patient->getGeneralState()->monthNum - (patient->getChronicOIState()->monthOfProphStop + effHorizon);
				prophDecayMult = 1 - ((double) monthsSinceDecay / decayPeriod);
			}
		}
	}	

	if (hasProphEfficacy) {
		int prophNum = patient->getChronicOIState()->mostRecentProphNum;
		double efficacy;

		if (patient->getDiseaseState()->infectedHIVState == SimContext::HIV_INF_NEG)
			efficacy = chronicOIInputs->chronicOIProphInputs[prophNum].efficacyProgressionHIVNeg;
		else
			efficacy = chronicOIInputs->chronicOIProphInputs[prophNum].efficacyProgressionHIVPos[cd4Strata];
		if(patient->getChronicOIState()->hasProphResistance){
			efficacy *= chronicOIInputs->chronicOIProphInputs[prophNum].resistMultEfficacyProgression;
		}
		// Decay multiplier is 1.0 until they reach the decay period
		efficacy *= prophDecayMult;
		probProgression = CepacUtil::probRateMultiply(probProgression, 1 - efficacy);
	}

	// Modify prob by treat efficacy if on Chronic OI treat
	int effectiveTreatNum = SimContext::NOT_APPL;
	double treatDecayMult = 1.0;
	if (patient->getChronicOIState()->isOnTreatment){
		effectiveTreatNum = patient->getChronicOIState()->currTreatmentNum;
	}	
	else if (patient->getChronicOIState()->hasStoppedTreatment){
		int recentTreatNum = patient->getChronicOIState()->mostRecentTreatNum;
		int effHorizon = chronicOIInputs->chronicOITreatments[recentTreatNum].monthsOfEfficacyProgression;
		int decayPeriod = chronicOIInputs->chronicOITreatments[recentTreatNum].decayPeriodProgression;

		if(patient->getGeneralState()->monthNum <= patient->getChronicOIState()->monthOfTreatmentStop + effHorizon + decayPeriod){
			if(!patient->getChronicOIState()->hasIncompleteTreatment || patient->getChronicOIState()->previousTreatmentDuration >= chronicOIInputs->chronicOITreatments[recentTreatNum].minMthsForEfficacyAfterStop){
				effectiveTreatNum = recentTreatNum;
				if(patient->getGeneralState()->monthNum > patient->getChronicOIState()->monthOfTreatmentStop + effHorizon){
					int monthsSinceDecay = patient->getGeneralState()->monthNum - (patient->getChronicOIState()->monthOfTreatmentStop + effHorizon);
					treatDecayMult = 1 - ((double) monthsSinceDecay / decayPeriod);
				}
			}		
		}				
	}

	if (effectiveTreatNum != SimContext::NOT_APPL) {
		double efficacy;

		if (patient->getDiseaseState()->infectedHIVState == SimContext::HIV_INF_NEG)
			efficacy = chronicOIInputs->chronicOITreatments[effectiveTreatNum].efficacyProgressionHIVNeg;
		else
			efficacy = chronicOIInputs->chronicOITreatments[effectiveTreatNum].efficacyProgressionHIVPos[cd4Strata];
		if(patient->getChronicOIState()->hasTreatmentResistance){
			efficacy *= chronicOIInputs->chronicOITreatments[effectiveTreatNum].resistMultEfficacyProgression;
		}	
		efficacy *= treatDecayMult;
		probProgression = CepacUtil::probRateMultiply(probProgression, 1 - efficacy);
	}

	//Roll for progression
	double randNum = CepacUtil::getRandomDouble(140140, patient);
	if(randNum < probProgression){
		setChronicOIDiseaseState(SimContext::CHRONIC_OI_STATE_ACTIVE, false, SimContext::CHRONIC_OI_INFECT_PROGRESSION, SimContext::CHRONIC_OI_STATE_LATENT);

		// Output tracing if enabled
		if (patient->getGeneralState()->tracingEnabled) {
			tracer->printTrace(1, "**%d Chronic OI Progression to %s;\n", patient->getGeneralState()->monthNum,
				SimContext::CHRONIC_OI_STATE_STRS[patient->getChronicOIState()->currTrueChronicOIState]);
		}

		// If patient is on proph and has progressed to Active but doesn't have resistance yet, roll for prob of resistance
		if (patient->getChronicOIState()->isOnProph){
			if(!patient->getChronicOIState()->hasProphResistance) {
				int prophNum = patient->getChronicOIState()->currProphNum;
				double randNum = CepacUtil::getRandomDouble(140070, patient);
				if (randNum < chronicOIInputs->chronicOIProphInputs[prophNum].probResistanceAfterFailure) {
					setChronicOIProphResistance(true);
					if (patient->getGeneralState()->tracingEnabled) {
						tracer->printTrace(1, "**%d CHRONIC OI PROPH RESIST;\n",
						patient->getGeneralState()->monthNum);
					}
				}
			}	
		}
		// Update treatment outcome if on successful treatment 
		else if(patient->getChronicOIState()->isOnTreatment && patient->getChronicOIState()->treatmentSuccess){
			performChronicOITreatEfficacyUpdates();
		}
	} // end if the patient progresses from Latent to Active
} /* end performLatentChronicOIUpdates */

/** \brief performActiveChronicOIUpdates handles transitions for the active chronic OI state */
void ChronicOIUpdater::performActiveChronicOIUpdates() {
	//roll for self-cure
	if(simContext->getChronicOIInputs()->enableSelfCure){
		double probSelfCure = simContext->getChronicOIInputs()->selfCureProb[SimContext::CHRONIC_OI_POS_ACTIVE][2];
		int timeSinceActive = patient->getGeneralState()->monthNum - patient->getChronicOIState()->monthOfChronicOIStateChange;
		for (int i = 0; i < 2; i++) {
			if(timeSinceActive <= simContext->getChronicOIInputs()->selfCureTimeBounds[SimContext::CHRONIC_OI_POS_ACTIVE][i]){
				probSelfCure = simContext->getChronicOIInputs()->selfCureProb[SimContext::CHRONIC_OI_POS_ACTIVE][i];
				break;
			}	
		}
		double randNum = CepacUtil::getRandomDouble(140068, patient);
		if(randNum < probSelfCure){
			setChronicOISelfCure(SimContext::CHRONIC_OI_STATE_ACTIVE);
			return;
		}	
	}	
} /* end performActiveChronicOIUpdates */

/** \brief performPrevTreatChronicOIUpdates handles transitions from the previously treated (successful) chronic OI state */
void ChronicOIUpdater::performPrevTreatChronicOIUpdates() {
	//Roll for Chronic OI reinfection
	rollForInfection(patient->getChronicOIState()->currTrueChronicOIState);
	//If reinfected, chronic OI state changes to Latent
	if (patient->getChronicOIState()->currTrueChronicOIState == SimContext::CHRONIC_OI_STATE_LATENT)
		return;

	rollForRelapse(patient->getChronicOIState()->currTrueChronicOIState);
} /* end performPrevTreatChronicOIUpdates */

/** \brief performTreatDefaultChronicOIUpdates handles transitions from the previously treated but defaulted chronic OI state*/
void ChronicOIUpdater::performTreatDefaultChronicOIUpdates() {
	//Roll for Chronic OI reinfection
	rollForInfection(patient->getChronicOIState()->currTrueChronicOIState);
	//If reinfected, chronic OI state changes to Latent
	if (patient->getChronicOIState()->currTrueChronicOIState == SimContext::CHRONIC_OI_STATE_LATENT)
		return;

	rollForRelapse(patient->getChronicOIState()->currTrueChronicOIState);
} /* end performTreatDefaultChronicOIUpdates */



/** \brief rollForSymptoms checks to see if patient experiences symptoms, meaning signs of illness which are observed either by the patients themselves or by a clinician, this month and clears symptoms experienced in the previous month (active chronic OI states do not clear symptoms)
 */
void ChronicOIUpdater::rollForSymptoms() {

	//Clear chronic OI symptoms if not in active chronic OI state
	SimContext::CHRONIC_OI_STATE chronicOIState = patient->getChronicOIState()->currTrueChronicOIState;
	if (chronicOIState != SimContext::CHRONIC_OI_STATE_ACTIVE)
		setChronicOISymptoms(false);

	//Roll for chronic OI symptoms
	double probSymptoms;

	if(patient->getDiseaseState()->infectedHIVState != SimContext::HIV_INF_NEG){
		SimContext::CD4_STRATA cd4Strata = patient->getDiseaseState()->currTrueCD4Strata;
		probSymptoms = simContext->getChronicOIInputs()->probChronicOISymptomsMonthHIVPos[cd4Strata][patient->getChronicOIState()->currTrueChronicOIState];
	}
	else{
		probSymptoms = simContext->getChronicOIInputs()->probChronicOISymptomsMonthHIVNeg[patient->getChronicOIState()->currTrueChronicOIState];
	}
	double randNum = CepacUtil::getRandomDouble(140065, patient);

	if (randNum < probSymptoms)
		setChronicOISymptoms(true, (patient->getChronicOIState()->currTrueChronicOIState == SimContext::CHRONIC_OI_STATE_ACTIVE));

} /* end rollForSymptoms */

/** \brief rollForInfection handles Infection and Reinfection from the uninfected, latent, prev treated or default chronic OI states
 * \param chronicOIState is the state from which infection is rolled from
 */
void ChronicOIUpdater::rollForInfection(SimContext::CHRONIC_OI_STATE chronicOIState) {
	const SimContext::ChronicOIInputs *chronicOIInputs = simContext->getChronicOIInputs();

	// Calculate the probability of a first infection
	double probInfect;
	SimContext::CD4_STRATA cd4Strata;
	if(patient->getDiseaseState()->infectedHIVState != SimContext::HIV_INF_NEG)
		cd4Strata = patient->getDiseaseState()->currTrueCD4Strata;

	int ageCat = getAgeCategoryChronicOIInfection(patient->getGeneralState()->ageMonths);
	if (patient->getDiseaseState()->infectedHIVState == SimContext::HIV_INF_NEG){
		probInfect = chronicOIInputs->probInfectionHIVNeg[ageCat];
	}
	else{
		probInfect = chronicOIInputs->probInfectionHIVPos[cd4Strata][ageCat];
	}

	// Multiply by factor for chronic OI state
	probInfect *= chronicOIInputs->infectionMultiplier[chronicOIState];

	// Modify prob by proph efficacy if on Chronic OI proph
	bool hasProphEfficacy = false;
	// Decay multiplier is equal to 1 until they reach the decay period after finishing proph
	double prophDecayMult = 1.0;

	if (patient->getChronicOIState()->isOnProph){
		hasProphEfficacy = true;
	} 
	else if (patient->getChronicOIState()->hasCompletedProph){
		int recentProphNum = patient->getChronicOIState()->mostRecentProphNum;
		int effHorizon;
		int decayPeriod;
		if (!patient->getChronicOIState()->hasTrueHistoryChronicOI){
			effHorizon = chronicOIInputs->chronicOIProphInputs[recentProphNum].monthsOfEfficacyInfection;
			decayPeriod = chronicOIInputs->chronicOIProphInputs[recentProphNum].decayPeriodInfection;
		}
		else{
			effHorizon = chronicOIInputs->chronicOIProphInputs[recentProphNum].monthsOfEfficacyReinfection;
			decayPeriod = chronicOIInputs->chronicOIProphInputs[recentProphNum].decayPeriodReinfection;
		}	
		if(patient->getGeneralState()->monthNum <=
		patient->getChronicOIState()->monthOfProphStop + effHorizon + decayPeriod){
			hasProphEfficacy = true;
			if(patient->getGeneralState()->monthNum > patient->getChronicOIState()->monthOfProphStop + effHorizon){
				int monthsSinceDecay = patient->getGeneralState()->monthNum - (patient->getChronicOIState()->monthOfProphStop + effHorizon);
				prophDecayMult = 1 - ((double) monthsSinceDecay / decayPeriod);
			}	
		}
	}

	if (hasProphEfficacy) {
		int prophNum = patient->getChronicOIState()->mostRecentProphNum;
		double efficacy;

		//Use infection values
		if (!patient->getChronicOIState()->hasTrueHistoryChronicOI){
			if (patient->getDiseaseState()->infectedHIVState == SimContext::HIV_INF_NEG)
				efficacy = chronicOIInputs->chronicOIProphInputs[prophNum].efficacyInfectionHIVNeg;
			else
				efficacy = chronicOIInputs->chronicOIProphInputs[prophNum].efficacyInfectionHIVPos[cd4Strata];
		}
		else{
			//use reinfection values
			if (patient->getDiseaseState()->infectedHIVState == SimContext::HIV_INF_NEG)
				efficacy = chronicOIInputs->chronicOIProphInputs[prophNum].efficacyReinfectionHIVNeg;
			else
				efficacy = chronicOIInputs->chronicOIProphInputs[prophNum].efficacyReinfectionHIVPos[cd4Strata];
			if(patient->getChronicOIState()->hasProphResistance){
				efficacy *= chronicOIInputs->chronicOIProphInputs[prophNum].resistMultEfficacyReinfection;
			}	
		}
		efficacy *= prophDecayMult;
		probInfect = CepacUtil::probRateMultiply(probInfect, 1 - efficacy);
	}

	// Modify prob by treat efficacy if on or recently stopped Chronic OI treat
	int effectiveTreatNum = SimContext::NOT_APPL;
	double treatDecayMult = 1.0;

	if (patient->getChronicOIState()->isOnTreatment){
		effectiveTreatNum = patient->getChronicOIState()->currTreatmentNum;
	}	
	else if (patient->getChronicOIState()->hasStoppedTreatment){
		int recentTreatNum = patient->getChronicOIState()->mostRecentTreatNum;
		int effHorizon;
		int decayPeriod;
		if (!patient->getChronicOIState()->hasTrueHistoryChronicOI){
			effHorizon = chronicOIInputs->chronicOITreatments[recentTreatNum].monthsOfEfficacyInfection;
			decayPeriod = chronicOIInputs->chronicOITreatments[recentTreatNum].decayPeriodInfection;
		}
		else{
			effHorizon = chronicOIInputs->chronicOITreatments[recentTreatNum].monthsOfEfficacyReinfection;
			decayPeriod = chronicOIInputs->chronicOITreatments[recentTreatNum].decayPeriodReinfection;
		}

		if(patient->getGeneralState()->monthNum <= patient->getChronicOIState()->monthOfTreatmentStop + effHorizon + decayPeriod){
			if(!patient->getChronicOIState()->hasIncompleteTreatment || patient->getChronicOIState()->previousTreatmentDuration >= chronicOIInputs->chronicOITreatments[recentTreatNum].minMthsForEfficacyAfterStop){
				effectiveTreatNum = recentTreatNum;
				if(patient->getGeneralState()->monthNum > patient->getChronicOIState()->monthOfTreatmentStop + effHorizon){
					int monthsSinceDecay = patient->getGeneralState()->monthNum - (patient->getChronicOIState()->monthOfTreatmentStop + effHorizon);
					treatDecayMult = 1 - ((double) monthsSinceDecay / decayPeriod);
				}
			}	
		}	
	}

	if (effectiveTreatNum != SimContext::NOT_APPL) {
		double efficacy;

		//Use infection values
		if (!patient->getChronicOIState()->hasTrueHistoryChronicOI){
			if (patient->getDiseaseState()->infectedHIVState == SimContext::HIV_INF_NEG)
				efficacy = chronicOIInputs->chronicOITreatments[effectiveTreatNum].efficacyInfectionHIVNeg;
			else
				efficacy = chronicOIInputs->chronicOITreatments[effectiveTreatNum].efficacyInfectionHIVPos[cd4Strata];
		}
		else{
			//use reinfection values
			if (patient->getDiseaseState()->infectedHIVState == SimContext::HIV_INF_NEG)
				efficacy = chronicOIInputs->chronicOITreatments[effectiveTreatNum].efficacyReinfectionHIVNeg;
			else
				efficacy = chronicOIInputs->chronicOITreatments[effectiveTreatNum].efficacyReinfectionHIVPos[cd4Strata];
			if(patient->getChronicOIState()->hasTreatmentResistance){
				efficacy *= chronicOIInputs->chronicOITreatments[effectiveTreatNum].resistMultEfficacyReinfection;
			}		
		}
		efficacy *= treatDecayMult;
		probInfect = CepacUtil::probRateMultiply(probInfect, 1 - efficacy);
	}

	// Determine if infection/reinfection occurs
	double randNum = CepacUtil::getRandomDouble(140090, patient);
	if (randNum < probInfect) {
		setChronicOICureState(SimContext::CHRONIC_OI_CURE_NONE);
		// Roll for proph and treatment resistance
		bool hasProphResistance = false;
		bool hasTreatmentResistance = false;
		randNum = CepacUtil::getRandomDouble(140022, patient);
		if(randNum < simContext->getChronicOIInputs()->probInitProphResistance){
			hasProphResistance = true;
		}
		randNum = CepacUtil::getRandomDouble(140023, patient);
		if(randNum < simContext->getChronicOIInputs()->probInitTreatmentResistance){
			hasTreatmentResistance = true;
		}	
		setChronicOIProphResistance(hasProphResistance);
		setChronicOITreatmentResistance(hasTreatmentResistance, false);

		if(!patient->getChronicOIState()->hasTrueHistoryChronicOI){
			setChronicOIDiseaseState(SimContext::CHRONIC_OI_STATE_LATENT, true, SimContext::CHRONIC_OI_INFECT_INITIAL, chronicOIState);
		}
		//Note that, although these chronic OI states are all being reinfected, if the original chronicOIState is Latent Chronic OI their chronic OI state will not actually change. 
		else{
			setChronicOIDiseaseState(SimContext::CHRONIC_OI_STATE_LATENT, true, SimContext::CHRONIC_OI_INFECT_REINFECT, chronicOIState);
		}	

		// Output tracing if enabled
		if (patient->getGeneralState()->tracingEnabled) {
			tracer->printTrace(1, "**%d CHRONIC OI INFECTION %s%s%s;\n", patient->getGeneralState()->monthNum, patient->getChronicOIState()->hasProphResistance?"Proph Resistant ":"", patient->getChronicOIState()->hasTreatmentResistance?"Treatment Resistant ":"",	SimContext::CHRONIC_OI_STATE_STRS[patient->getChronicOIState()->currTrueChronicOIState]);
		}
		// Update treatment outcome after infection/reinfection if on successful treatment
		if(patient->getChronicOIState()->isOnTreatment && patient->getChronicOIState()->treatmentSuccess){
			performChronicOITreatEfficacyUpdates();
		}
	} //end if infection/reinfection occurs
} /* end rollForInfection */

/** \brief rollForRelapse handles Relapse from the previously treated or treat default states to the latent or active states
 * \param chronicOIState is the state from which infection is rolled from
 */
void ChronicOIUpdater::rollForRelapse(SimContext::CHRONIC_OI_STATE chronicOIState) {	
	SimContext::CHRONIC_OI_STATE newChronicOIState;
	const SimContext::ChronicOIInputs *chronicOIInputs = simContext->getChronicOIInputs();
	int timeSinceInitTreatment = SimContext::NOT_APPL;
	
	// Calculate probability of Relapse
	double probRelapseToLatent = 0.0;
	double probRelapseToActive = 0.0;
	
	float treatMult = 1.0;

	if (patient->getChronicOIState()->hasStoppedTreatment){
		timeSinceInitTreatment = patient->getGeneralState()->monthNum - patient->getChronicOIState()->monthOfInitialTreatmentStop;
	
		// Check whether the relapse multiplier is still in effect
		int treatNum = patient->getChronicOIState()->mostRecentTreatNum;
		if(patient->getGeneralState()->monthNum <= patient->getChronicOIState()->monthOfTreatmentStop + chronicOIInputs->chronicOITreatments[treatNum].relapseMultDuration){
			treatMult = chronicOIInputs->chronicOITreatments[treatNum].relapseMult;
		}	
	}

	if(chronicOIState == SimContext::CHRONIC_OI_STATE_PREV_TREATED_LATENT || chronicOIState == SimContext::CHRONIC_OI_STATE_LATENT_TREAT_DEFAULT){
		if(patient->getDiseaseState()->infectedHIVState == SimContext::HIV_INF_NEG){
			probRelapseToLatent = chronicOIInputs->probRelapseFromLatentHIVNeg[patient->getChronicOIState()->levelOfCure];
		}
		else{
			probRelapseToLatent = chronicOIInputs->probRelapseFromLatentHIVPos[patient->getDiseaseState()->currTrueCD4Strata][patient->getChronicOIState()->levelOfCure];
		}
	}
	else{
		int monthsSinceCure = 0;
		
		//patients who have been partially or fully cured of Active Chronic OI since model entry
		if(patient->getChronicOIState()->monthOfActiveCure != SimContext::NOT_APPL){
			monthsSinceCure = patient->getGeneralState()->monthNum - patient->getChronicOIState()->monthOfActiveCure;
		}
		//patients who entered the model in their current state
		else{
			if(chronicOIState == SimContext::CHRONIC_OI_STATE_ACTIVE_TREAT_DEFAULT){
				monthsSinceCure = timeSinceInitTreatment - simContext->getChronicOIInputs()->monthsToLongTermEffectsLTFU;
			}
			else{
				monthsSinceCure = timeSinceInitTreatment;
			}	
		}

		int stage = 1;
		if(monthsSinceCure <= chronicOIInputs->activeRelapseMthThreshold)
			stage = 0;
		if(patient->getDiseaseState()->infectedHIVState == SimContext::HIV_INF_NEG){
			probRelapseToLatent = chronicOIInputs->probRelapseActiveToLatentHIVNeg[stage][patient->getChronicOIState()->levelOfCure];
		}
		else{
			probRelapseToLatent = chronicOIInputs->probRelapseActiveToLatentHIVPos[patient->getDiseaseState()->currTrueCD4Strata][stage][patient->getChronicOIState()->levelOfCure];
		}	
		if(patient->getDiseaseState()->infectedHIVState == SimContext::HIV_INF_NEG){
			probRelapseToActive = chronicOIInputs->probRelapseActiveToActiveHIVNeg[stage][patient->getChronicOIState()->levelOfCure];
		}
		else{
			probRelapseToActive = chronicOIInputs->probRelapseActiveToActiveHIVPos[patient->getDiseaseState()->currTrueCD4Strata][stage][patient->getChronicOIState()->levelOfCure];
		}	
	}
	
	probRelapseToActive = CepacUtil::probRateMultiply(probRelapseToActive, treatMult);
	probRelapseToLatent = CepacUtil::probRateMultiply(probRelapseToLatent, treatMult);
	//Roll for Relapse
	double probNoRelapse = (1-probRelapseToLatent) * (1-probRelapseToActive);
	double randNum = CepacUtil::getRandomDouble(140180, patient);
	if(randNum < probNoRelapse){
		return;
	}	
	// If relapse occurred, determine normalized distribution of the state they will relapse to
	double probOnlyRelapseToLatent = probRelapseToLatent * (1 - probRelapseToActive);
	double probOnlyRelapseToActive = probRelapseToActive * (1 - probRelapseToLatent);
	
	double distRelapseToLatent = 1.0;
	if ((probOnlyRelapseToLatent + probOnlyRelapseToActive) > 0){
		distRelapseToLatent = probOnlyRelapseToLatent / (probOnlyRelapseToLatent + probOnlyRelapseToActive);
	}
	randNum = CepacUtil::getRandomDouble(140181, patient);
	if(randNum < distRelapseToLatent){
		newChronicOIState = SimContext::CHRONIC_OI_STATE_LATENT;	
	}
	else{
		newChronicOIState = SimContext::CHRONIC_OI_STATE_ACTIVE;
	}	
	setChronicOIDiseaseState(newChronicOIState, false, SimContext::CHRONIC_OI_INFECT_RELAPSE, chronicOIState);
	// Update treatment outcome for the new state if on successful treatment
	if(patient->getChronicOIState()->isOnTreatment && patient->getChronicOIState()->treatmentSuccess){
		performChronicOITreatEfficacyUpdates();
	}

	if((timeSinceInitTreatment != SimContext::NOT_APPL) && (timeSinceInitTreatment <= chronicOIInputs->monthRelapseUnfavorableOutcome)){
		setChronicOIUnfavorableOutcome(SimContext::CHRONIC_OI_UNFAVORABLE_RELAPSE);
	}	
	setChronicOICureState(SimContext::CHRONIC_OI_CURE_NONE);

	// Output tracing if enabled
	if (patient->getGeneralState()->tracingEnabled) {
		tracer->printTrace(1, "**%d Chronic OI Relapse to %s;\n", patient->getGeneralState()->monthNum,
		SimContext::CHRONIC_OI_STATE_STRS[newChronicOIState]);
	}
} /* end rollForRelapse */
