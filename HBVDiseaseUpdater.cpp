#include "include.h"

/** \brief Constructor takes in the patient object */
HBVDiseaseUpdater::HBVDiseaseUpdater(Patient *patient) : StateUpdater(patient) {

}

/** \brief Destructor is empty, no cleanup required */
HBVDiseaseUpdater::~HBVDiseaseUpdater(void) {

}

/** \brief performInitialUpdates perform all of the state and statistics updates upon patient creation */
void HBVDiseaseUpdater::performInitialUpdates() {
	/** First calls the parent function to perform general updates and initialization */
	StateUpdater::performInitialUpdates();

	if (!simContext->getHBVInputs()->enableHBV){
		setHBVDiseaseState(SimContext::HBV_STATE_UNINFECTED, false, SimContext::HBV_STATE_UNINFECTED, true);
		return;
	}

	/** Set the initial HBV disease state */
	SimContext::HBV_STATE hbvState = SimContext::HBV_STATE_UNINFECTED;
	SimContext::CD4_STRATA cd4Strata;
	if (patient->getDiseaseState()->infectedHIVState != SimContext::HIV_INF_NEG)
		cd4Strata = patient->getDiseaseState()->currTrueCD4Strata;

	double randNum = CepacUtil::getRandomDouble(160020, patient);
	double distProb = 0;
	for (int i = 0; i < SimContext::HBV_NUM_STATES; i++) {
		if (patient->getDiseaseState()->infectedHIVState == SimContext::HIV_INF_NEG){
			distProb = simContext->getHBVInputs()->initialDistributionHBVStatesHIVNeg[i];
		}
		else{
			distProb = simContext->getHBVInputs()->initialDistributionHBVStatesHIVPos[cd4Strata][i];
		}

		if ((distProb > 0) && (randNum < distProb)) {
			hbvState = (SimContext::HBV_STATE) i;
			break;
		}
		randNum -= distProb;
	}
	bool isHBVPos = false;
	if(hbvState != SimContext::HBV_STATE_UNINFECTED && hbvState != SimContext::HBV_STATE_HBSAG_LOSS){
		isHBVPos = true;
	}
	setHBVDiseaseState(hbvState, isHBVPos, SimContext::HBV_STATE_UNINFECTED, true);

} /* end performInitialUpdates */

/** \brief performMonthlyUpdates perform all of the state and statistics updates for a simulated month, then updates mortality risks
 *
 * Depending on Patient's current true HBV disease state, call one or more of the following
 *  - HBVDiseaseUpdater::performHepFlareUpdates()
 * 	- HBVDiseaseUpdater::rollForHepFlare();
 *  - HBVDiseaseUpdater::performHCCUpdates() 
 *  - HBVDiseaseUpdater::performCirrhosisUpdates()
 *  - HBVDiseaseUpdater::performFibrosisUpdates()
 *  - HBVDiseaseUpdater::performNoFibrosisUpdates()
 *  - HBVDiseaseUpdater::performUninfectedHBVUpdates()
 **/
void HBVDiseaseUpdater::performMonthlyUpdates() {
	if (!simContext->getHBVInputs()->enableHBV)
		return;
	performHepFlareUpdates();

	// Since currently only one state transition is allowed per month, go through a switch/case table to find the appropriate update function for the state at the start of the month
	SimContext::HBV_STATE currState = patient->getHBVState()->currTrueHBVState;

	switch (currState){
		case SimContext::HBV_STATE_UNINFECTED:
			performUninfectedHBVUpdates();
			break;
		case SimContext::HBV_STATE_NO_FIB:
			performNoFibrosisUpdates();
			break;
		case SimContext::HBV_STATE_FIB:
			performFibrosisUpdates();
			break;
		case SimContext::HBV_STATE_CIRRHOSIS:
			performCirrhosisUpdates();
			break;
		case SimContext::HBV_STATE_HCC:
			performHCCUpdates();
			break;
		case SimContext::HBV_STATE_ESLD:
		case SimContext::HBV_STATE_HBSAG_LOSS:
			// Currently there are no monthly updates specific to these states; they cannot transition beyond them
			break;
		default: 
			// Checking for errors such as adding to the enum without updating this block
			assert(!"Patient's HBV state not handled in enum cases");
	}
	
	if(patient->getHBVState()->isHBsAgPos){
		SimContext::HBV_POS hbvPosState = patient->getHBVState()->currHBVPosState;
		double probDeathHBV = 0;
		double probDeathHepFlare = 0;

		int stage = 1;
		SimContext::HBV_TREAT_TYPE treatType = SimContext::HBV_TREAT_NONE;
		if(patient->getHBVState()->isOnTreatment){
			if(patient->getGeneralState()->monthNum < patient->getHBVState()->monthOfTreatStage2Start){
				stage = 0;
			}
			treatType = patient->getHBVState()->currTreatmentType;
		}	

		if(patient->getHBVState()->hasHepatitisFlare){
			if(patient->getDiseaseState()->infectedHIVState == SimContext::HIV_INF_NEG){
				probDeathHepFlare = simContext->getHBVInputs()->probDeathHepFlareHIVNeg[hbvPosState];
			}
			else{
				SimContext::CD4_STRATA cd4Strata = patient->getDiseaseState()->currTrueCD4Strata;
				probDeathHepFlare = simContext->getHBVInputs()->probDeathHepFlareHIVPos[cd4Strata][hbvPosState];
			}	
			if(treatType != SimContext::HBV_TREAT_NONE){
				probDeathHepFlare = CepacUtil::probRateMultiply(probDeathHepFlare, simContext->getHBVInputs()->HBVTreatments[treatType].treatMultHepFlareMort[stage]);
			}	
			if(probDeathHepFlare > 0){
				addMortalityRisk(SimContext::DTH_HEP_FLARE, probDeathHepFlare, simContext->getHBVInputs()->costHepFlareDeath);
			}
		}

		if(patient->getDiseaseState()->infectedHIVState == SimContext::HIV_INF_NEG){
			probDeathHBV = simContext->getHBVInputs()->probHBVDeathHIVNeg[hbvPosState];
			if(treatType != SimContext::HBV_TREAT_NONE){
				probDeathHBV = CepacUtil::probRateMultiply(probDeathHBV, simContext->getHBVInputs()->HBVTreatments[treatType].treatMultHBVMortHIVNeg[stage]);
			}
		}	
		else{
			SimContext::CD4_STRATA cd4Strata = patient->getDiseaseState()->currTrueCD4Strata;
			probDeathHBV = simContext->getHBVInputs()->probHBVDeathHIVPos[cd4Strata][hbvPosState];
			if(treatType != SimContext::HBV_TREAT_NONE){
				probDeathHBV = CepacUtil::probRateMultiply(probDeathHBV,  simContext->getHBVInputs()->HBVTreatments[treatType].treatMultHBVMortHIVPos[cd4Strata][stage]);
			}		
		}

		if(probDeathHBV > 0){
			SimContext::DTH_CAUSES causeOfDeath = SimContext::DTH_HBV_UNCOMP;
			if(hbvPosState > SimContext::HBV_POS_FIB){
				int offset = (int) (hbvPosState - SimContext::HBV_POS_FIB);
				causeOfDeath = (SimContext::DTH_CAUSES) (causeOfDeath + offset);
			}
			addMortalityRisk(causeOfDeath, probDeathHBV, simContext->getHBVInputs()->costHBVDeath[hbvPosState]);
		}
	}	
}
 /* end performMonthlyUpdates */			

/** \brief performHepFlareUpdates manages updates related to true and observed Hepatitis Flares. Calls rollForHepFlare. */
void HBVDiseaseUpdater::performHepFlareUpdates(){
	//Check for observed Hepatitis Flare - first clear any observed flares from last month 
	setObservedHepatitisFlare(false);
	// Use probabilities from HBV tab if not in HBV care
	if(!patient->getHBVState()->linkedToHBVCare){
		double probObservedFlare = 0;
		if(patient->getHBVState()->hasHepatitisFlare){
			probObservedFlare = simContext->getHBVInputs()->probTrueObservedFlare[patient->getHBVState()->currTrueHBVState];
		}
		else{
			probObservedFlare = simContext->getHBVInputs()->probFalseObservedFlare[patient->getHBVState()->currTrueHBVState];
		}
		double randNum = CepacUtil::getRandomDouble(160011, patient);
		if(randNum < probObservedFlare){
			setObservedHepatitisFlare(true);
		}
	}
	// People in the Uninfected or HBsAg Loss states can only have false observation of flares; nothing left for them to do this month
	if (!patient->getHBVState()->isHBsAgPos){
		return;
	}
	// For eligible states, continue with flare-related updates
	// End ongoing flare if it is time to do so
	if(patient->getHBVState()->hasHepatitisFlare){
		if(patient->getGeneralState()->monthNum >= patient->getHBVState()->monthOfHepFlareStart + patient->getHBVState()->currFlareDuration){
			setHepatitisFlareState(false);
		}
	}
	// Roll for new flares to start
	else{
		rollForHepFlare(patient->getHBVState()->currHBVPosState);
	}
} /* end performHepFlareUpdates */

/** \brief performHCCUpdates manages HBV updates for the HCC state */
void HBVDiseaseUpdater::performHCCUpdates() {
	// No progression if they have a flare
	if(patient->getHBVState()->hasHepatitisFlare){
		return;
	}
	updateHBVRiskState(SimContext::HBV_STATE_ESLD);
	SimContext::HBV_STATE hbvState = patient->getHBVState()->currTrueHBVState;
	// Calculate probability of transition to ESLD
	double probESLD = 0;
	SimContext::CD4_STRATA cd4Strata;
	int ageCat = getAgeCategoryHBV(patient->getGeneralState()->ageMonths);
		
	if(patient->getDiseaseState()->infectedHIVState == SimContext::HIV_INF_NEG){
		probESLD = simContext->getHBVInputs()->hivNegHCCtoESLD[ageCat];
	}
	else{
		cd4Strata = patient->getDiseaseState()->currTrueCD4Strata;
		probESLD = simContext->getHBVInputs()->hivPosHCCtoESLD[cd4Strata][ageCat];
	}
	double rateMult = 1.0;
	if(patient->getGeneralState()->gender == SimContext::GENDER_MALE){
		rateMult = simContext->getHBVInputs()->HCCtoESLDGenderMult;
	}
	if(patient->getHBVState()->isOnTreatment){
		int stage = 1;
		if(patient->getGeneralState()->monthNum < patient->getHBVState()->monthOfTreatStage2Start){
			stage = 0;
		}
		SimContext::HBV_TREAT_TYPE treatType = patient->getHBVState()->currTreatmentType;
		rateMult *= simContext->getHBVInputs()->HBVTreatments[treatType].HCCtoESLDTreatMult[stage];
	}
	probESLD= CepacUtil::probRateMultiply(probESLD, rateMult);
	double randNum = CepacUtil::getRandomDouble(160018, patient);
	if(randNum < probESLD){
		setHBVDiseaseState(SimContext::HBV_STATE_ESLD, true, patient->getHBVState()->currTrueHBVState);
	}
} /* end performHCCUpdates */

/** \brief performCirrhosisUpdates manages HBV updates for the Cirrhosis state */
void HBVDiseaseUpdater::performCirrhosisUpdates() {
	// No progression if they have a flare
	if(patient->getHBVState()->hasHepatitisFlare){
		return;
	}
	updateHBVRiskState(SimContext::HBV_STATE_ESLD);
	SimContext::HBV_STATE hbvState = patient->getHBVState()->currTrueHBVState;
	// Calculate probability of transition to ESLD
	double probESLD = 0;
	SimContext::CD4_STRATA cd4Strata;
	int ageCat = getAgeCategoryHBV(patient->getGeneralState()->ageMonths);
		
	if(patient->getDiseaseState()->infectedHIVState == SimContext::HIV_INF_NEG){
		probESLD = simContext->getHBVInputs()->hivNegCirrhosisToESLD[ageCat];
	}
	else{
		cd4Strata = patient->getDiseaseState()->currTrueCD4Strata;
		probESLD = simContext->getHBVInputs()->hivPosCirrhosisToESLD[cd4Strata][ageCat];
	}
	double rateMult = 1.0;
	if(patient->getGeneralState()->gender == SimContext::GENDER_MALE){
		rateMult = simContext->getHBVInputs()->cirrhosisToESLDGenderMult;
	}
	if(patient->getHBVState()->isOnTreatment){
		int stage = 1;
		if(patient->getGeneralState()->monthNum < patient->getHBVState()->monthOfTreatStage2Start){
			stage = 0;
		}
		SimContext::HBV_TREAT_TYPE treatType = patient->getHBVState()->currTreatmentType;
		rateMult *= simContext->getHBVInputs()->HBVTreatments[treatType].cirrhosisToESLDTreatMult[stage];
	}
	probESLD= CepacUtil::probRateMultiply(probESLD, rateMult);
	double randNum = CepacUtil::getRandomDouble(160016, patient);
	if(randNum < probESLD){
		setHBVDiseaseState(SimContext::HBV_STATE_ESLD, true, patient->getHBVState()->currTrueHBVState);
	}
} /* end performCirrhosisUpdates */

/** \brief performFibrosisUpdates manages HBV updates for the Fibrosis state */
void HBVDiseaseUpdater::performFibrosisUpdates() {
	int stage = SimContext::NOT_APPL;
	SimContext::HBV_TREAT_TYPE treatType = SimContext::HBV_TREAT_NONE;
	if(patient->getHBVState()->isOnTreatment){
		if(patient->getGeneralState()->monthNum < patient->getHBVState()->monthOfTreatStage2Start){
			stage = 0;
		}
		else{
			stage = 1;
		}
		treatType = patient->getHBVState()->currTreatmentType;
	}	
	
	if(!patient->getHBVState()->hasHepatitisFlare){
		// Roll for transition to Cirrhosis or HCC
		double probCirr = 0;
		double probHCC = 0;
		updateHBVRiskState(SimContext::HBV_STATE_CIRRHOSIS);
		updateHBVRiskState(SimContext::HBV_STATE_HCC);
		SimContext::CD4_STRATA cd4Strata;
		int ageCat = getAgeCategoryHBV(patient->getGeneralState()->ageMonths);
		if(patient->getDiseaseState()->infectedHIVState == SimContext::HIV_INF_NEG){
			probCirr = simContext->getHBVInputs()->hivNegFibToCirr[ageCat];
			probHCC = simContext->getHBVInputs()->hivNegFibToHCC[ageCat];
		}
		else{
			cd4Strata = patient->getDiseaseState()->currTrueCD4Strata;
			probCirr = simContext->getHBVInputs()->hivPosFibToCirr[cd4Strata][ageCat];
			probHCC = simContext->getHBVInputs()->hivPosFibToHCC[cd4Strata][ageCat];
		}
		double rateMultCirr = 1.0;
		double rateMultHCC = 1.0;
		if(patient->getGeneralState()->gender == SimContext::GENDER_MALE){
			rateMultCirr = simContext->getHBVInputs()->fibToCirrGenderMult;
			rateMultHCC = simContext->getHBVInputs()->fibToHCCGenderMult;
		}
		if(treatType != SimContext::HBV_TREAT_NONE){
			rateMultCirr *= simContext->getHBVInputs()->HBVTreatments[treatType].fibToCirrTreatMult[stage];
			rateMultHCC *= simContext->getHBVInputs()->HBVTreatments[treatType].fibToHCCTreatMult[stage];
		}
		probCirr = CepacUtil::probRateMultiply(probCirr, rateMultCirr);
		probHCC = CepacUtil::probRateMultiply(probHCC, rateMultHCC);
		double probNoProgression = (1 - probCirr) * (1 - probHCC);
		double randNum = CepacUtil::getRandomDouble(160015, patient);
		// Determine which state they progress to if progression occurrs
		if(randNum >= probNoProgression){
			// Find probability of each state occurring on its own - can't do both at once
			double probOnlyCirr = probCirr * (1 - probHCC);
			double probOnlyHCC = probHCC * (1 - probCirr);
			// Quick data val for catching user error; total should never be 0 because the probabilities of transition to Cirrhosis and HCC should not both equal 1 at the same time
			if(probOnlyCirr + probOnlyHCC > 0){
				double transitionToCirr = probOnlyCirr / (probOnlyCirr + probOnlyHCC);
				randNum = CepacUtil::getRandomDouble(160017, patient);
				if(randNum < transitionToCirr){
					setHBVDiseaseState(SimContext::HBV_STATE_CIRRHOSIS, true, patient->getHBVState()->currTrueHBVState);
				}
				else{
					setHBVDiseaseState(SimContext::HBV_STATE_HCC, true, patient->getHBVState()->currTrueHBVState);
				}
			}
		}
	}
	// Roll for surface antigen loss if they did not progress this month. Return if no antigen loss occurs. 
	if(patient->getHBVState()->currTrueHBVState == SimContext::HBV_STATE_FIB){
		rollForHBsAgLoss(stage, treatType);
	}	
} /* end performFibrosisUpdates */


/** \brief performNoFibrosisUpdates manages HBV updates for No Fibrosis state */
void HBVDiseaseUpdater::performNoFibrosisUpdates() {
	int stage = SimContext::NOT_APPL;
	SimContext::HBV_TREAT_TYPE treatType = SimContext::HBV_TREAT_NONE;
		
	if(patient->getHBVState()->isOnTreatment){
		if(patient->getGeneralState()->monthNum < patient->getHBVState()->monthOfTreatStage2Start){
			stage = 0;
		}
		else{
			stage = 1;
		}
		treatType = patient->getHBVState()->currTreatmentType;
	}
	if(!patient->getHBVState()->hasHepatitisFlare){
		// Roll for progression to Fibrosis if not currently having a flare
		double probFib = 0;
		updateHBVRiskState(SimContext::HBV_STATE_FIB);
		SimContext::CD4_STRATA cd4Strata;
		int ageCat = getAgeCategoryHBV(patient->getGeneralState()->ageMonths);
			
		if(patient->getDiseaseState()->infectedHIVState == SimContext::HIV_INF_NEG){
			probFib = simContext->getHBVInputs()->hivNegNoFibToFib[ageCat];
		}
		else{
			cd4Strata = patient->getDiseaseState()->currTrueCD4Strata;
			probFib = simContext->getHBVInputs()->hivPosNoFibToFib[cd4Strata][ageCat];
		}
		double rateMult = 1.0;
		if(patient->getGeneralState()->gender == SimContext::GENDER_MALE){
			rateMult = simContext->getHBVInputs()->noFibToFibGenderMult;
		}
		if(treatType != SimContext::HBV_TREAT_NONE){
			rateMult *= simContext->getHBVInputs()->HBVTreatments[treatType].noFibToFibTreatMult[stage];
		}
		probFib = CepacUtil::probRateMultiply(probFib, rateMult);
		double randNum = CepacUtil::getRandomDouble(160013, patient);
		if(randNum < probFib){
			setHBVDiseaseState(SimContext::HBV_STATE_FIB, true, patient->getHBVState()->currTrueHBVState);
		}
	}
	// Roll for surface antigen loss if they did not progress this month. Return if no antigen loss occurs. 
	if(patient->getHBVState()->currTrueHBVState == SimContext::HBV_STATE_NO_FIB){
		rollForHBsAgLoss(stage, treatType);
	}
} /* end performNoFibrosisUpdates */


/** \brief performUninfectedHBVUpdates rolls for initial HBV infection */
void HBVDiseaseUpdater::performUninfectedHBVUpdates() {
	// Calculate the probability of a first infection
	double probInfect;
	updateHBVRiskState(SimContext::HBV_STATE_NO_FIB);
	SimContext::CD4_STRATA cd4Strata;
	if(patient->getDiseaseState()->infectedHIVState != SimContext::HIV_INF_NEG)
		cd4Strata = patient->getDiseaseState()->currTrueCD4Strata;

	int ageCat = getAgeCategoryHBV(patient->getGeneralState()->ageMonths);
	if (patient->getDiseaseState()->infectedHIVState == SimContext::HIV_INF_NEG){
		probInfect = simContext->getHBVInputs()->probHBVInfectionHIVNeg[ageCat];
	}
	else{
		probInfect = simContext->getHBVInputs()->probHBVInfectionHIVPos[cd4Strata][ageCat];
	}
	double rateMult = 1.0;
	if(patient->getGeneralState()->gender == SimContext::GENDER_MALE){
		rateMult = simContext->getHBVInputs()->hbvIncidGenderMult;
	}

	if (patient->getHBVState()->isOnTreatment){
		const SimContext::HBVInputs::HBVTreatment &hbvTreat = simContext->getHBVInputs()->HBVTreatments[patient->getHBVState()->currTreatmentType];
		int stage = 1;
		if(patient->getGeneralState()->monthNum < patient->getHBVState()->monthOfTreatStage2Start){
			stage = 0;
		}
		if (patient->getDiseaseState()->infectedHIVState == SimContext::HIV_INF_NEG){
			rateMult *= hbvTreat.rateMultHBVInfectionHIVNeg[stage];
		}
		else{
			rateMult *= hbvTreat.rateMultHBVInfectionHIVPos[cd4Strata][stage];
		}
	}
	probInfect = CepacUtil::probRateMultiply(probInfect, rateMult);
	// Determine if infection occurs
	double randNum = CepacUtil::getRandomDouble(160010, patient);
	if (randNum < probInfect) {
		setHBVDiseaseState(SimContext::HBV_STATE_NO_FIB, true, patient->getHBVState()->currTrueHBVState);
	}
} /* end performUninfectedHBVUpdates */


/** \brief rollForHBsAgLoss handles transition from No Fibrosis or Fibrosis (uncomplicated HBV) states to the HBsAg Loss HBV state
 *  \param stage an int for the patient's current treatment stage if they are on treatment, SimContext::NOT_APPL if off treatment
 *  \param treatType a SimContext::HBV_TREAT_TYPE for the current treatment (or HBV_TREAT_NONE if not on treatmeent)
 *  
 */
void HBVDiseaseUpdater::rollForHBsAgLoss(int stage, SimContext::HBV_TREAT_TYPE treatType) {
	double probHBsAgLoss = simContext->getHBVInputs()->probHBsAgLossOffTreatment;
	updateHBVRiskState(SimContext::HBV_STATE_HBSAG_LOSS);
	if(stage != SimContext::NOT_APPL){
		probHBsAgLoss = simContext->getHBVInputs()->HBVTreatments[treatType].probHBsAgLossOnTreatment[stage];
	}	
	if(patient->getHBVState()->everHadHepFlare){
		double hepFlareMult = simContext->getHBVInputs()->hbsAgLossRateMultHepFlare;
		
		if(patient->getHBVState()->hasHepatitisFlare){
			probHBsAgLoss = CepacUtil::probRateMultiply(probHBsAgLoss, hepFlareMult);
		}
		// if they have a flare history but no current flare, adjust the rate multiplier according to the decay function
		else{
			int decayPeriod = simContext->getHBVInputs()->decayPeriodHBsAgLossRateMult;
			int monthsSinceFlare = patient->getGeneralState()->monthNum - patient->getHBVState()->monthOfLastFlareEnd;
			if(monthsSinceFlare < decayPeriod){
				double propDecay = (double) monthsSinceFlare / decayPeriod;
				// Interpolate using an exponential factor between the full rate multiplier and 1 by multiplying the proportion which has decayed by 1 and the proportion which has not yet decayed by the rate multiplier. 
				double decayFactor = pow(propDecay, simContext->getHBVInputs()->decayExponentHBsAgLossMult);
				hepFlareMult = decayFactor + ((1-decayFactor) * hepFlareMult);
				probHBsAgLoss = CepacUtil::probRateMultiply(probHBsAgLoss, hepFlareMult);
			}	
		}
	}
	double randNum = CepacUtil::getRandomDouble(160014, patient);
	if(randNum < probHBsAgLoss){
		setHBVDiseaseState(SimContext::HBV_STATE_HBSAG_LOSS, false, patient->getHBVState()->currTrueHBVState);
		// Transitioning to HBsAg Loss ends a Hepatitis Flare
		if(patient->getHBVState()->hasHepatitisFlare){
			setHepatitisFlareState(false);
		}
	}
} /* end rollForHBsAgLoss */

/** \brief rollForHepFlare checks if a new Hepatitis Flare will start for people in HBsAg-positive states
 * \param hbvPosState is the state from which Hepatitis Flare is rolled from
 */
void HBVDiseaseUpdater::rollForHepFlare(SimContext::HBV_POS hbvPosState) {
	// Calculate probability of Hepatitis Flare
	double probHepFlare = 0;
	SimContext::CD4_STRATA cd4Strata;
	updateNewFlareRisk();
	if(patient->getDiseaseState()->infectedHIVState == SimContext::HIV_INF_NEG){
		probHepFlare = simContext->getHBVInputs()->probHepFlareHIVNeg[hbvPosState];
	}
	else{
		probHepFlare = simContext->getHBVInputs()->probHepFlareHIVPos[cd4Strata][hbvPosState];
	}
	if(patient->getHBVState()->isOnTreatment){
		double treatMult = 1.0;
		const SimContext::HBVInputs::HBVTreatment &hbvTreat = simContext->getHBVInputs()->HBVTreatments[patient->getHBVState()->currTreatmentType];
		int stage = 1;
		if(patient->getGeneralState()->monthNum < patient->getHBVState()->monthOfTreatStage2Start){
			stage = 0;
		}
		if(patient->getDiseaseState()->infectedHIVState == SimContext::HIV_INF_NEG){
			treatMult = hbvTreat.treatMultHepFlareHIVNeg[hbvPosState][stage];
		}
		else{
			treatMult = hbvTreat.treatMultHepFlareHIVPos[cd4Strata][hbvPosState][stage];
		}
		probHepFlare = CepacUtil::probRateMultiply(probHepFlare, treatMult);
	}
	else if(patient->getHBVState()->hasInterruptedTreatment && patient->getGeneralState()->monthNum > patient->getHBVState()->monthOfTreatmentStop){
		//currTreatmentType is updated at regimen start rather than stop, so it is also the most recent one
		const SimContext::HBVInputs::HBVTreatment &mostRecentTx = simContext->getHBVInputs()->HBVTreatments[patient->getHBVState()->currTreatmentType];
		int decayPeriod = mostRecentTx.treatInterruptDecayPeriod[hbvPosState];
		// Need at least 1 month of treatment interruption before the flare risk changes or does it start the same month the treatment was stopped?
		int timeSinceRiskStart = patient->getGeneralState()->monthNum - (patient->getHBVState()->monthOfTreatmentStop + 1);
		if(timeSinceRiskStart < decayPeriod){
			double riskMult = mostRecentTx.treatInterruptFlareMult[hbvPosState];
			double propDecay = (double) timeSinceRiskStart / decayPeriod;
			// Interpolate using an exponential factor between the rate multiplier and 1 by multiplying the proportion which has decayed by 1 and the proportion which has not yet decayed by the rate multiplier. 
			double decayFactor = pow(propDecay, mostRecentTx.decayExponentFlareMult);
			riskMult = decayFactor + ((1-decayFactor) * riskMult);
			probHepFlare = CepacUtil::probRateMultiply(probHepFlare, riskMult);
		}
	}

	double randNum = CepacUtil::getRandomDouble(160012, patient);
	if(randNum < probHepFlare){
		setHepatitisFlareState(true);
	}
} /* end rollForHepFlare */
