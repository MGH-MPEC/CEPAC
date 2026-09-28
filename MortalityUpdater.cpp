#include "include.h"

/** \brief Constructor takes in the patient object and determines if updatesCanOccur */
MortalityUpdater::MortalityUpdater(Patient *patient) : StateUpdater(patient) {

}

/** \brief Destructor is empty, no cleanup required */
MortalityUpdater::~MortalityUpdater(void) {

}

/** \brief performInitialUpdates perform all of the state and statistics updates upon patient creation */
void MortalityUpdater::performInitialUpdates() {
	/** Calls the parent function to perform general updates and initialization */
	StateUpdater::performInitialUpdates();
} /* end performInitialUpdates */

/** \brief performMonthlyUpdates perform all of the state and statistics updates for a simulated month */
void MortalityUpdater::performMonthlyUpdates() {
	const SimContext::NatHistInputs *natHist = simContext->getNatHistInputs();

	/** For adults, add the mortality risk from background mortality */
	double probDeathBackgroundMort = 0.0;
	SimContext::GENDER_TYPE gender = patient->getGeneralState()->gender;
	SimContext::PEDS_AGE_CAT pedsAgeCat = patient->getPedsState()->ageCategoryPediatrics;

	int ageYears = patient->getGeneralState()->ageMonths / 12;
	if (ageYears > SimContext::AGE_MAXIMUM) {
		probDeathBackgroundMort = 1.0;
	}
	else{	
		if (pedsAgeCat >= SimContext::PEDS_AGE_LATE) {
			// Use the adult lifetables for probability of background mortality
			probDeathBackgroundMort = natHist->monthlyBackgroundDeathProb[gender][ageYears];
						}
		else {
			// Use the pediatrics lifetables for early childhood
			if (simContext->getPedsInputs()->useExposedUninfectedDefs && patient->getDiseaseState()->useHEUMortality)
				probDeathBackgroundMort = simContext->getPedsInputs()->backgroundDeathProbExposedUninfectedEarly[gender][pedsAgeCat];
			else
				probDeathBackgroundMort = simContext->getPedsInputs()->backgroundDeathProbEarly[gender][pedsAgeCat];
		}

		if (pedsAgeCat < SimContext::PEDS_AGE_LATE){
			/** - Modify by maternal mortality rate multiplier */
			if (!patient->getPedsState()->isMotherAlive && patient->getGeneralState()->monthNum < patient->getPedsState()->monthOfMaternalDeath+simContext->getPedsInputs()->durationBackgroundMorthMultMaternalDeathEarly) {
				double rateMult = simContext->getPedsInputs()->backgroundMortMultiplierMaternalDeathEarly;
				probDeathBackgroundMort = CepacUtil::probRateMultiply(probDeathBackgroundMort, rateMult);
			}
			/** - Modify by replacement fed mortality rate multiplier */
			// Modify by replacement feeding death rate ratios if applicable - only if the mother is alive, to avoid the potential for applying both this and the maternal mortality rate multiplier in the same month
			if (patient->getPedsState()->isMotherAlive && patient->getPedsState()->breastfeedingStoppedEarly && (patient->getGeneralState()->monthNum < patient->getPedsState()->monthOfReplacementFeedingStart + simContext->getPedsInputs()->durationBackgroundMortMultReplacementFedEarly)) {
				double rateMult = simContext->getPedsInputs()->backgrounddMortMultiplierReplacementFedEarly;
				probDeathBackgroundMort = CepacUtil::probRateMultiply(probDeathBackgroundMort, rateMult);
			}
		}
		else if (pedsAgeCat == SimContext::PEDS_AGE_LATE){
			/** - Modify by maternal mortality rate multiplier */
			if (!patient->getPedsState()->isMotherAlive && patient->getGeneralState()->monthNum < patient->getPedsState()->monthOfMaternalDeath+simContext->getPedsInputs()->durationBackgroundMortMultMaternalDeathLate) {
				double rateMult = simContext->getPedsInputs()->backgroundMortMultiplierMaternalDeathLate;
				probDeathBackgroundMort = CepacUtil::probRateMultiply(probDeathBackgroundMort, rateMult);
			}	
		}
	}	

	// Adjust background mortality by overall modifier if enabled
	if (simContext->getNatHistInputs()->backgroundMortModifierType== SimContext::MORT_MOD_INCREMENTAL){
		//Incremental method increments probability in proportion to the probability of not dying to ensure it stays less than or equal to 1
        double extraBackgroundMortRisk = simContext->getNatHistInputs()->backgroundMortModifier;

       probDeathBackgroundMort =probDeathBackgroundMort + extraBackgroundMortRisk - (probDeathBackgroundMort*extraBackgroundMortRisk);
       probDeathBackgroundMort = max(probDeathBackgroundMort, 0.0);

	}
	else if (simContext->getNatHistInputs()->backgroundMortModifierType == SimContext::MORT_MOD_RATE_MULT){
		//With this method, the modifier is a rate multiplier
		probDeathBackgroundMort = CepacUtil::probRateMultiply(probDeathBackgroundMort, simContext->getNatHistInputs()->backgroundMortModifier);
	}
	if(probDeathBackgroundMort > 0)	{
		addMortalityRisk(SimContext::DTH_BKGD_MORT, probDeathBackgroundMort);

		/** Add the excess mortality risk from CHRMs, if any. The CHRM spline yields a death rate 
		 ratio relative to background mortality; if the only mortality risks were CHRMs and background mortality then the person's death probability this month would be calculated as 	
		 	1-(1-p_bgMort)^rateRatio (convert prob->rate, multiply by rateRatio, convert rate->prob).
			Given the independence assumption, this must equal 1-(1-p_bgMort)*(1-p_chrmMort).
			Subtracting 1 from both sides and dividing by -(1-p_bgMort), we get 
			(1-p_bgMort)^(rateRatio -1) = (1-p_chrmMort), or
			p_chrmMort = 1 - (1-p_bgMort)^(rateRatio -1), 
			which is probRateMultiply(p_bgMort, rateRatio-1). 
			Background death probability is checked first so that it takes precedence if both risks reach 1. A rate ratio at or below 1 contributes no excess risk.
			The ratio is deliberately applied to the final, fully adjusted background mortality - ater all modifiers above have been applied - so that a person with CHRMs always
			carries the rate ratio times whatever background mortality the scenario specifies. */
		double chrmRateRatio = patient->getDiseaseState()->chrmDeathRateRatio;
		if ((chrmRateRatio > 1.0) && (probDeathBackgroundMort < 1.0)) {
			double probDeathCHRM = CepacUtil::probRateMultiply(probDeathBackgroundMort, chrmRateRatio - 1.0);
			if (patient->getGeneralState()->tracingEnabled) {
				tracer->printTrace(1, "\nprob CHRM death %1.10lf; rate ratio %1.10lf; prob bkgd death %1.10lf\n",
					probDeathCHRM, chrmRateRatio, probDeathBackgroundMort);
			}
			if (probDeathCHRM > 0) {
				addMortalityRisk(SimContext::DTH_CHRM, probDeathCHRM, simContext->getCHRMsInputs()->QOLModDeathCHRM, simContext->getCHRMsInputs()->costDeathCHRM);
			}
		}
		// Starting with a basic assertion here because warnings often get missed and this is a new feature; if the assertion actually gets called then we can use a more detailed warning
		else if (patient->getDiseaseState()->numTrueCHRMs > 0) {
			assert(chrmRateRatio > 0.9995); /** A summed rate ratio below 1 means the CHRMs are protective overall, with no excess risk added (using 0.9995 to allow for precision loss). Individual DeathRiskBaseline terms may legitimately be negative, since the history group adjustments represent sub-multiplicative interactions, but the sum should be at least 1*/
		}
	}

	/** If HIV-positive, calculate probability of HIV death */
	if (patient->getDiseaseState()->infectedHIVState != SimContext::HIV_INF_NEG) {
		/** - Determine prob of HIV death */
		double probDeathHIV = 0.0;
		SimContext::HIST_EXT oiHistory = patient->getDiseaseState()->typeTrueOIHistory;
		SimContext::PEDS_AGE_CAT pedsAgeCat = patient->getPedsState()->ageCategoryPediatrics;
		if (patient->getGeneralState()->isAdolescent){
			/** - Use the adolescent probability of HIV death */
			int ageCatAdolescent = getAgeCategoryAdolescent();
			SimContext::CD4_STRATA currCD4 = patient->getDiseaseState()->currTrueCD4Strata;
			SimContext::CD4_STRATA minCD4 = patient->getDiseaseState()->minTrueCD4Strata;
			SimContext::HIST_EXT oiHistToUse = SimContext::HIST_EXT_N;
			
			if(patient->getGeneralState()->monthNum > 0){
				if(patient->getGeneralState()->monthNum - patient->getDiseaseState()->lastMonthSevereOI <= simContext->getAdolescentInputs()->severeOIHistEffectDuration[ageCatAdolescent]){
					oiHistToUse = oiHistory;
				}
			}	
			/** - Account for HIV death fraction of benefit */
			double fractionOfBenefit = simContext->getRunSpecsInputs()->deathFractionOfBenefit[SimContext::DTH_HIV];
			
			double probDeathCurrCD4 = simContext->getAdolescentInputs()->HIVDeathProb[oiHistToUse][currCD4][ageCatAdolescent];
			double probDeathMinCD4 = simContext->getAdolescentInputs()->HIVDeathProb[oiHistToUse][minCD4][ageCatAdolescent];

			probDeathHIV = fractionOfBenefit * probDeathCurrCD4 +
					(1 - fractionOfBenefit) * probDeathMinCD4;

			/** - Adjust for ART effect */
			// TODO CHRMs are these helping? Try map?
			if (patient->getARTState()->applyARTEffect && patient->getARTState()->responseFactorCurrRegimen[SimContext::HET_OUTCOME_ARTEFFECT_MORT] > 0.0) {
				double rateMult = simContext->getAdolescentInputs()->HIVDeathProbOnARTMult[currCD4][ageCatAdolescent];
				if(patient->getARTState()->responseFactorCurrRegimen[SimContext::HET_OUTCOME_ARTEFFECT_MORT] < 1.0){
					/** - Adjust multiplier between full ART effect and no ART effect according to the factor from the ART response type */
					rateMult = 1 - (patient->getARTState()->responseFactorCurrRegimen[SimContext::HET_OUTCOME_ARTEFFECT_MORT] * (1 - rateMult));
				}
				
				probDeathHIV = CepacUtil::probRateMultiply(probDeathHIV, rateMult);
			}
		}
		else if (pedsAgeCat == SimContext::PEDS_AGE_ADULT) {
			/** - Use the adult probability of HIV death */
			SimContext::CD4_STRATA currCD4 = patient->getDiseaseState()->currTrueCD4Strata;
			SimContext::CD4_STRATA minCD4 = patient->getDiseaseState()->minTrueCD4Strata;
			/** - Account for HIV death fraction of benefit */
			double fractionOfBenefit = simContext->getRunSpecsInputs()->deathFractionOfBenefit[SimContext::DTH_HIV];

			SimContext::HIST_EXT oiHistToUse = SimContext::HIST_EXT_N;
			if(patient->getGeneralState()->monthNum > 0){
				if(patient->getGeneralState()->monthNum - patient->getDiseaseState()->lastMonthSevereOI <= simContext->getNatHistInputs()->severeOIHistEffectDuration[currCD4]){
					oiHistToUse = oiHistory;
				}
			}	

			double probDeathCurrCD4 = natHist->HIVDeathProbOffART[oiHistToUse][currCD4];
			double probDeathMinCD4 = natHist->HIVDeathProbOffART[oiHistToUse][minCD4];
			probDeathHIV = fractionOfBenefit * probDeathCurrCD4 +
					(1 - fractionOfBenefit) * probDeathMinCD4;
			/** - Adjust for ART effect */
			if (patient->getARTState()->applyARTEffect &&  patient->getARTState()->responseFactorCurrRegimen[SimContext::HET_OUTCOME_ARTEFFECT_MORT] > 0.0) {
				double rateMult = simContext->getNatHistInputs()->HIVDeathProbOnARTMult[oiHistToUse][currCD4];
				if(patient->getARTState()->responseFactorCurrRegimen[SimContext::HET_OUTCOME_ARTEFFECT_MORT] < 1.0){
					/** - Adjust multiplier between full ART effect and no ART effect according to the factor from the ART response type */
					rateMult = 1 - (patient->getARTState()->responseFactorCurrRegimen[SimContext::HET_OUTCOME_ARTEFFECT_MORT] * (1 - rateMult));
				}
				probDeathHIV = CepacUtil::probRateMultiply(probDeathHIV, rateMult);
			}
		}
		else if (pedsAgeCat == SimContext::PEDS_AGE_LATE) {
			// Use the late childhood probability of HIV death
			SimContext::CD4_STRATA currCD4 = patient->getDiseaseState()->currTrueCD4Strata;
			SimContext::HIST_EXT oiHistToUse = SimContext::HIST_EXT_N;
			// Special handling is required if they have recently had a mild OI, either since model start or before model entry
			bool hadRecentMildOI = false;
			if(patient->getDiseaseState()->lastMonthMildOI != SimContext::NOT_APPL || oiHistory == SimContext::HIST_EXT_MILD){
				if(patient->getGeneralState()->monthNum - patient->getDiseaseState()->lastMonthMildOI <= simContext->getPedsInputs()->mildOIHistEffectDurationLate[currCD4]) {
					hadRecentMildOI = true;
				}
			}
			// Modify by recent OIs
			if(patient->getGeneralState()->monthNum > 0){
				if((oiHistory == SimContext::HIST_EXT_SEVR) && (patient->getGeneralState()->monthNum - patient->getDiseaseState()->lastMonthSevereOI <= simContext->getPedsInputs()->severeOIHistEffectDurationLate[currCD4])){
					// If the patient recently had both a severe and a mild OI, use the maximum of the post-mild and post-severe OI probabilities of HIV death
					if(hadRecentMildOI && 
					(simContext->getPedsInputs()->probDeathHIVLate[SimContext::HIST_EXT_SEVR][currCD4] < 
					simContext->getPedsInputs()->probDeathHIVLate[SimContext::HIST_EXT_MILD][currCD4])){
						oiHistToUse = SimContext::HIST_EXT_MILD;
					}
					else{
						oiHistToUse = SimContext::HIST_EXT_SEVR;
					}	
				}	
				else if(hadRecentMildOI){
					oiHistToUse = SimContext::HIST_EXT_MILD;
				}	
			}	
			probDeathHIV = simContext->getPedsInputs()->probDeathHIVLate[oiHistToUse][currCD4];

			// If on ART, adjust for heterogeneity based pediatric ART effect
			if (patient->getARTState()->applyARTEffect &&  patient->getARTState()->responseFactorCurrRegimen[SimContext::HET_OUTCOME_ARTEFFECT_MORT] > 0.0) {
				double rateMult = simContext->getPedsInputs()->HIVDeathProbOnARTMultLate[oiHistToUse][currCD4];
				if(patient->getARTState()->responseFactorCurrRegimen[SimContext::HET_OUTCOME_ARTEFFECT_MORT] < 1.0){
					// Adjust multiplier between full ART effect and no ART effect according
					//	to the factor from the ART response type
					rateMult = 1 - (patient->getARTState()->responseFactorCurrRegimen[SimContext::HET_OUTCOME_ARTEFFECT_MORT] * (1 - rateMult));
				}
				probDeathHIV = CepacUtil::probRateMultiply(probDeathHIV, rateMult);
			}		

			/** - Modify by maternal mortality rate multiplier */
			if (!patient->getPedsState()->isMotherAlive && patient->getGeneralState()->monthNum < patient->getPedsState()->monthOfMaternalDeath+simContext->getPedsInputs()->durationHIVDeathMultiplierMaternalDeathLate) {
				double rateMult = simContext->getPedsInputs()->probHIVDeathMultiplierMaternalDeathLate;
				probDeathHIV = CepacUtil::probRateMultiply(probDeathHIV, rateMult);
			}	
		}	
		else {
			// Use the early childhood probability of HIV death
			SimContext::PEDS_CD4_PERC cd4PercStrata = patient->getDiseaseState()->currTrueCD4PercentageStrata;
			SimContext::HIST_EXT oiHistToUse = SimContext::HIST_EXT_N;
			bool hadRecentMildOI = false;
			// Special handling is required if they recently had a mild OI; note that currently early childhood patients cannot enter the model with a mild OI history because they all start with acute HIV. If that changes the conditions should be updated.
			if(patient->getDiseaseState()->lastMonthMildOI != SimContext::NOT_APPL){
				if(patient->getGeneralState()->monthNum - patient->getDiseaseState()->lastMonthMildOI <= simContext->getPedsInputs()->mildOIHistEffectDurationEarly[pedsAgeCat]){
					hadRecentMildOI = true;
				}
			}
			// Modify by recent OIs
			if(patient->getGeneralState()->monthNum > 0){
				if((oiHistory == SimContext::HIST_EXT_SEVR) && (patient->getGeneralState()->monthNum - patient->getDiseaseState()->lastMonthSevereOI <= simContext->getPedsInputs()->severeOIHistEffectDurationEarly[pedsAgeCat])){
					// If the patient recently had both a severe and a mild OI, use the maximum of the post-mild and post-severe OI probabilities of HIV death
					if(hadRecentMildOI && (simContext->getPedsInputs()->probDeathHIVEarly[SimContext::HIST_EXT_SEVR][pedsAgeCat][cd4PercStrata] < simContext->getPedsInputs()->probDeathHIVEarly[SimContext::HIST_EXT_MILD][pedsAgeCat][cd4PercStrata])){
						oiHistToUse = SimContext::HIST_EXT_MILD;
					}
					else{
						oiHistToUse = SimContext::HIST_EXT_SEVR;
					}
				}	
				else if(hadRecentMildOI){
					oiHistToUse = SimContext::HIST_EXT_MILD;
				}	
			}	
			probDeathHIV = simContext->getPedsInputs()->probDeathHIVEarly[oiHistToUse][pedsAgeCat][cd4PercStrata];

			// If on ART and eligible for ART effect, adjust for heterogeneity based pediatric ART effect
			if (patient->getARTState()->applyARTEffect &&  patient->getARTState()->responseFactorCurrRegimen[SimContext::HET_OUTCOME_ARTEFFECT_MORT] > 0.0) {
				double rateMult = simContext->getPedsInputs()->HIVDeathProbOnARTMultEarly[cd4PercStrata][2];
				int monthsOnART = patient->getGeneralState()->monthNum - patient->getARTState()->monthOfCurrRegimenStart;
												
				for (int i = 0; i < 2; i++) {
					if (monthsOnART <= simContext->getPedsInputs()->stageBoundsHIVDeathProbOnARTMultEarly[i]) {
						rateMult = simContext->getPedsInputs()->HIVDeathProbOnARTMultEarly[cd4PercStrata][i];
						break;
					}
				}	
				if(patient->getARTState()->responseFactorCurrRegimen[SimContext::HET_OUTCOME_ARTEFFECT_MORT] < 1.0){
					// Adjust multiplier between full ART effect and no ART effect according
					//	to the factor from the ART response type
					rateMult = 1 - (patient->getARTState()->responseFactorCurrRegimen[SimContext::HET_OUTCOME_ARTEFFECT_MORT] * (1 - rateMult));
				}
				probDeathHIV = CepacUtil::probRateMultiply(probDeathHIV, rateMult);
			}	

			/** - Modify by maternal mortality rate multiplier */
			if (!patient->getPedsState()->isMotherAlive && patient->getGeneralState()->monthNum < patient->getPedsState()->monthOfMaternalDeath+simContext->getPedsInputs()->durationHIVDeathMultiplierMaternalDeathEarly) {
				double rateMult = simContext->getPedsInputs()->probHIVDeathMultiplierMaternalDeathEarly;
				probDeathHIV = CepacUtil::probRateMultiply(probDeathHIV, rateMult);
			}
			/** - Modify by replacement fed mortality rate multiplier - only if mother is alive so that we avoid overly increasing the probability for those who are replacement feeding after their mothers die */
			if (patient->getPedsState()->isMotherAlive && patient->getPedsState()->breastfeedingStoppedEarly && (patient->getGeneralState()->monthNum < patient->getPedsState()->monthOfReplacementFeedingStart + simContext->getPedsInputs()->durationHIVDeathMultiplierReplacementFedEarly)) {
				double rateMult = simContext->getPedsInputs()->probHIVDeathMultiplierReplacementFedEarly;
				probDeathHIV = CepacUtil::probRateMultiply(probDeathHIV, rateMult);
			}	
		}
			
		/** Add mortality risks of HIV death */
		if (probDeathHIV > 0) {
			addMortalityRisk(SimContext::DTH_HIV, probDeathHIV);
		}	
	} // end if patient is HIV+		
	// Add risk of death from the generic risk factors if applicable
	for (int i = 0; i < SimContext::RISK_FACT_NUM; i++){
		if (patient->getGeneralState()->hasRiskFactor[i] ){
			double probDeathRiskFactor = 0.0;
			if(patient->getGeneralState()->isAdolescent){
				probDeathRiskFactor = simContext->getAdolescentInputs()->probDeathGenericRisk[i][getAgeCategoryAdolescent()];
			}	
			else if(pedsAgeCat == SimContext::PEDS_AGE_ADULT){
				probDeathRiskFactor = simContext->getNatHistInputs()->probDeathGenericRisk[i];
			}
			else{
				probDeathRiskFactor = simContext->getPedsInputs()->probDeathGenericRisk[i][pedsAgeCat];
			}
				
			if(probDeathRiskFactor > 0.0){
				addMortalityRisk((SimContext::DTH_CAUSES)(SimContext::DTH_RISK_1 + i), probDeathRiskFactor);
			}	
		}
	}	
	/** Calculate the combined probability of the patient not dying this month */
	bool deathOccurs = false;
	int causeOfDeathId = 0;
	double probNoDeath = 1.0;
	const vector<SimContext::MortalityRisk> &mortalityRisks = patient->getDiseaseState()->mortalityRisks;
	int numRisks = mortalityRisks.size();
	for (int i = 0; i < numRisks; i++) {
		int cod = mortalityRisks[i].causeOfDeath;
		/** Set as the cause of death if any prob is >= 1 */
		if (mortalityRisks[i].probDeath >= 1) {
			deathOccurs = true;
			causeOfDeathId = i;
			break;
		}
		/** Accumulate the probability of death not occurring: \f$ p(noDeath) = \prod_{i \in MortalityRisks} (1 - p(Death_i)) \f$ */
		probNoDeath *= (1 - mortalityRisks[i].probDeath);
	}

	if (!deathOccurs) {
		/** Roll for death not occurring this month, return if patient survives */
		double randNum = CepacUtil::getRandomDouble(120010, patient);
		if (randNum < probNoDeath){
			if(patient->getGeneralState()->monthNum == simContext->getRunSpecsInputs()->maxMonthNumber){
				// Log children who exit the model never having been exposed to HIV
				if(pedsAgeCat < SimContext::PEDS_AGE_LATE && patient->getDiseaseState()->infectedPediatricsHIVState == SimContext::PEDS_HIV_NEG){
					updatePedsNeverExposed(true);
				}	
				setCauseOfDeath(SimContext::DTH_MAX_MONTH);
			}
			return;
		}

		// Calculate the individual probability of each cause of death occurring and none of the others
		//Change to rate per Milt's direction
		/*double *indivProbDeath = new double[numRisks];
		double sumOfProbs = 0;
		for (int i = 0; i < numRisks; i++) {
			indivProbDeath[i] = (probNoDeath / (1 - mortalityRisks[i].probDeath)) * mortalityRisks[i].probDeath;
			sumOfProbs += indivProbDeath[i];
		}*/
		/** 2/2/2010: Calculate the rate each cause of death occurs (per Milt) -- errhode */
		double *indivRateDeath = new double[numRisks];
		double sumOfRates = 0;
		for (int i = 0; i < numRisks; i++) {
			indivRateDeath[i] = CepacUtil::probToRate(mortalityRisks[i].probDeath);
			sumOfRates += indivRateDeath[i];
		}

		/** Roll for the cause of death from a normalized distribution of the individual rates */
		randNum = CepacUtil::getRandomDouble(120020, patient);
		for (int i = 0; i < numRisks; i++) {
			indivRateDeath[i] = indivRateDeath[i] / sumOfRates;
			if ((indivRateDeath[i] > 0) && (randNum < indivRateDeath[i])) {
				deathOccurs = true;
				causeOfDeathId = i;
				break;
			}
			randNum -= indivRateDeath[i];
		}
		delete [] indivRateDeath;
	}

	/** Perform death-related updates if death occurs */
	if (deathOccurs) {
		/* Set unfavorable outcome for TB if death occurs during initial treatment*/
		if (simContext->getTBInputs()->enableTB){
			if ((patient->getTBState()->isOnTreatment || patient->getTBState()->isOnEmpiricTreatment) && !patient->getTBState()->everHadNonInitialTreatmentOrEmpiric)
				setTBUnfavorableOutcome(SimContext::TB_UNFAVORABLE_DEATH);
		}
		/** Set cause of death */
		setCauseOfDeath(mortalityRisks[causeOfDeathId].causeOfDeath);
		/** add cost here if it has been saved to the mortalityRisks vector. Some death costs are incremented in EndMonthUpdater using incrementCostsDeath because they are cost arrays stratified by type rather than single values */
		incrementCostsMisc(mortalityRisks[causeOfDeathId].costDeath, 1.0);
		/** apply QoL modifier if there is one for this cause */
		accumulateDeathQOLModifier(mortalityRisks[causeOfDeathId].QOLDeath);
		
		// if this is an HIV negative child, check if they died having never been exposed to HIV
		if(pedsAgeCat < SimContext::PEDS_AGE_LATE && patient->getDiseaseState()->infectedPediatricsHIVState == SimContext::PEDS_HIV_NEG){
			updatePedsNeverExposed(true);
		}		
	}
} /* end performMonthlyUpdates */

/** accumulateDeathQOLModifier determines which death QOL modifier to use for the cause of death, if any, and applies it 
 * 
 * \param deathQOL a double representing the QOL modifier to be applied; or a null value if not konwn yet
 * 
*/
void MortalityUpdater::accumulateDeathQOLModifier(double deathQOL){
	if(deathQOL != SimContext::QOL_NULL_VALUE){
		accumulateQOLModifier(deathQOL);
	}
	else{
		SimContext::DTH_CAUSES causeOfDeath = patient->getDiseaseState()->causeOfDeath;
		if(causeOfDeath == SimContext::DTH_HIV) {
			if (!patient->getMonitoringState()->isDetectedHIVPositive) {
				accumulateQOLModifier(simContext->getHIVTestInputs()->HIVDeathQOLHIVUndetected);
			}
			else {
				accumulateQOLModifier(simContext->getQOLInputs()->deathBasicQOL[SimContext::DTH_HIV]);
			}
		}
		else if (causeOfDeath == SimContext::DTH_BKGD_MORT) {
			if (patient->getDiseaseState()->infectedHIVState == SimContext::HIV_INF_NEG) {
				accumulateQOLModifier(simContext->getHIVTestInputs()->deathQOLHIVNegative);
			}
			else if (!patient->getMonitoringState()->isDetectedHIVPositive) {
				accumulateQOLModifier(simContext->getHIVTestInputs()->backgroundMortDeathQOLHIVUndetected);
			}
			else {
				accumulateQOLModifier(simContext->getQOLInputs()->deathBasicQOL[SimContext::DTH_BKGD_MORT]);
			}
		}
	}
} /* end accumulateDeathQOLModifier */