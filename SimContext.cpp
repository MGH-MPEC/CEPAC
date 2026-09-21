#include "include.h"

/* Constructor takes run name as parameter */
SimContext::SimContext(string runName) {

	counter=0;
	inputFileName = runName;
	inputFileName.append(".in");
	runSpecsInputs.runName = runName;
}

/* Destructor cleans up the allocated memory for art and proph inputs */
SimContext::~SimContext(void) {
	for (int i = 0; i < ART_NUM_LINES; i++) {
		delete artInputs[i];
		delete pedsARTInputs[i];
		delete adolescentARTInputs[i];
	}
	for (int i = 0; i < PROPH_NUM_TYPES; i++) {
		for (int j = 0; j < OI_NUM; j++) {
			for (int k = 0; k < PROPH_NUM; k++) {
				delete prophsInputs[i][j][k];
				delete pedsProphsInputs[i][j][k];
			}
		}
	}
}

/* Initialize the number of patients to trace*/
int SimContext::numPatientsToTrace = MAX_NUM_TRACES;

/* Initialize the constant character strings */
const char *SimContext::CD4_STRATA_STRS[] = {
	"CD4vlo", "CD4_lo", "CD4mlo", "CD4mhi", "CD4_hi", "CD4vhi", "CD4unk"
};
const char *SimContext::HVL_STRATA_STRS[] = {
	"HVLvlo", "HVL_lo", "HVLmlo", "HVLmed", "HVLmhi", "HVL_hi", "HVLvhi", "HVLunk"
};
const double SimContext::HVL_STRATA_MIDPTS[] = {
	10.0, 250.0, 1750.0, 6500.0, 20000.0, 65000.0, 550000.0
};
const char *SimContext::GENDER_STRS[] = {
	"male", "female"
};
const char *SimContext::TRANSM_RISK_STRS[] = {
	"MSM", "IDU", "Other"
};
char SimContext::OI_STRS[SimContext::OI_NUM][32];	// OI_STRS is set during readRunSpecsInputs
char SimContext::DTH_CAUSES_STRS[SimContext::DTH_NUM_CAUSES][32]; 	// DTH_CAUSES_STRS is set during readRunSpecsInputs, readCHRMsInputs, and readCohortInputs
const char *SimContext::HIST_OI_CATS_STRS[] = {
	"NoOIHist", "MildOIHist", "SevrOIHist"
};
char SimContext::CHRM_STRS[SimContext::CHRM_NUM][32];	// CHRM_STRS is set during readCHRMsInputs

char SimContext::RISK_FACT_STRS[SimContext::RISK_FACT_NUM][32];	// RISK_FACT_STRS is set during readCohortInputs

const char *SimContext::CHRM_AGE_CAT_STRS[]={
		"CHRMs Age Bucket 1","CHRMs Age Bucket 2","CHRMs Age Bucket 3","CHRMs Age Bucket 4","CHRMs Age Bucket 5","CHRMs Age Bucket 6","CHRMs Age Bucket 7"
};

const char *SimContext::OUTPUT_AGE_CAT_STRS[]={
		"<20","20-24","25-29","30-34","35-39","40-44","45-49","50-54","55-59","60-64","65-69","70-74","75-79",">=80"
};

const char *SimContext::LINKAGE_STATS_AGE_CAT_STRS[]={
		"<15","15-19","20-24","25-29","30-34","35-39","40-44","45-49",">50"
};

const char *SimContext::COST_CD4_STRATA_STRS[] = {
	"CD4vlo", "CD4_lo", "CD4mlo", "CD4mhi", "CD4_hi", "CD4vhi", "CD4Unknown", "CD4All"
};

const char *SimContext::COST_SUBGROUPS_STRS[] = {
	"All Patients", "HIV-", "HIV+", "HIV+ Pre Linkage", "HIV+ Pre ART In Care", "On ART", "LTFU After ART", "LTFU Never had ART", "RTC", "On ART Never Lost", "On ART first 6 mths", "On 1st Line ART", "On 2nd Line or Higher ART"
};

const char *SimContext::CLINIC_VISITS_STRS[] = {
	"initial", "acute", "sched"
};

const char *SimContext::EMERGENCY_TYPE_STRS[] = {
	"Acute OI", "Testing", "ART Policies", "OI Proph Policies", "Routine"
};

const char *SimContext::ART_EFF_STRS[] = {
	"suppressed", "failure"
};
const char *SimContext::CD4_RESPONSE_STRS[] = {
	"Type_1", "Type_2", "Type_3", "Type_4"
};
const char *SimContext::RESP_TYPE_STRS[] = {
	"Full Responder", "Partial Responder", "Non Responder"
};
const char *SimContext::HET_OUTCOME_STRS[]={
	"Suppression", "Late Failure", "ART Effect OI","ART Effect CHRMs", "ART Effect Mortality",
	"Resistance", "Toxicity", "Cost", "Restart Regimen", "Resuppression"
};
const char *SimContext::ART_TOX_SEVERITY_STRS[] = {
	"Min","Chr","Maj","Dth"
};
const char *SimContext::ART_FAIL_TYPE_STRS[] = {
	"Virologic", "Immunologic", "Clinical", "Not Failed"
};
const char *SimContext::ART_STOP_TYPE_STRS[] = {
	"Max Months on ART", "With Major Toxicity","With Chronic Toxicity", "On Observed Failure", "Fail and CD4", "Fail and Severe OI",
	"Fail and Max Months", "LTFU", "Not Stopped", "STI"
};
const char *SimContext::PROPH_TYPE_STRS[] = {
	"PRIMARY", "SECONDARY"
};
const char *SimContext::COST_TYPES_STRS[] = {
		"Direct Medical", "Direct Nonmedical", "Time", "Indirect"
};
const char *SimContext::TB_STRAIN_STRS[] = {
	"dsTB", "mdrTB", "xdrTB"
};
const char *SimContext::TB_STATE_STRS[] = {
	"Uninfected", "Latent", "Active Pulmonary", "Active Extrapulmonary","Previously Treated", "Treatment Default"
};
const char *SimContext::TB_TRACKER_STRS[] = {
	"Sputum Bacillary Load Hi", "Immune Reactive", "TB Symptoms"
};

const char *SimContext::TB_DIAG_STATUS_STRS[] = {
	"Pos", "Neg"
};

const char *SimContext::TB_UNFAVORABLE_STRS[] = {
	"Failure", "Relapse", "LTFU", "Death"
};

const char *SimContext::HBV_STATE_STRS[] = {
	"Uninfected", "No Fibrosis", "Fibrosis", "Cirrhosis","HCC", "ESLD", "HBsAg Loss"
};

const char *SimContext::HBV_TREAT_TYPE_STRS[] = {
	"HBVTreat1", "HBVTreat2", "HBVTreat3", "HBVTreat4", "HBVTreat5", "PrEPforHBV", "ART1forHBV", "ART2forHBV", "ART3forHBV", "ART4forHBV", "ART5forHBV", "ART6forHBV", "ART7forHBV", "ART8forHBV", "ART9forHBV", "ART10forHBV"
};

const char *SimContext::HIV_ID_STRS[] = {
	"HIVneg", "unidentHIV+", "identHIV+"
};
const char *SimContext::HIV_POS_STRS[] = {
	"HIVasym", "HIVsymp", "HIVacut"
};
const char *SimContext::HIV_EXT_INF_STRS[] =  {
	"HIVneg_hiRisk", "HIVasym", "HIVsymp", "HIVacut", "HIVneg_loRisk"
};
const char *SimContext::HIV_DET_STRS[] = {
	"initial", "HIVscreening", "HIVscreeningPrevDetected","HIVbackground", "HIVbackgroundPrevDetected", "presentingOI", "presentingOIPrevDetected", "linkingToTBCare", "linkingToTBCarePrevDetected", "linkingToHBVCare", "linkingToHBVCarePrevDetected", "unidentified"
};
const char *SimContext::HIV_CARE_STRS[] = {
	"HIV-", "HIV+undetected", "HIV+unlinked(detected not in care)","HIV+in_care","HIV+LTFU","HIV+RTC"
};
const char *SimContext::PREP_EXT_CARE_STRS[] = {
	"On PrEP (never LTFU)", "PrEP RTC", "PrEP LTFU Stage 1", "PrEP LTFU Stage 2", "PrEP LTFU Stage 3", "PrEP Stopped at False Pos", "HIV Detected While Linked", "Unlinked at Maj Tox", "Unlinked at Max Age", "Never PrEP"
};

const char *SimContext::TEST_RESULT_STRS[] = {
	"truePos", "falsPos", "trueNeg", "falsNeg", "indeterminate"
};
const char *SimContext::PEDS_HIV_STATE_STRS[] = {
	"HIVposIU", "HIVposIP", "HIVposPP", "HIVneg"
};
const char *SimContext::PEDS_MATERNAL_STATUS_STRS[] = {
		"negative", "HIVchr CD4 high", "HIVchr CD4 low", "HIVacut"
};
const char *SimContext::EID_TEST_TYPE_STRS[] = {
		"Base Test", "First Confirmatory", "Second Confirmatory"
};

const char *SimContext::PEDS_BF_TYPE_STRS[] = {
	"Exclusive Feeding", "Mixed Feeding", "Complementary Feeding", "Replacement Feeding"
};
const char *SimContext::PEDS_AGE_CAT_STRS[] = {
	"0-2mth", "3-5mth", "6-8mth", "9-11mth", "12-14mth", "15-17mth", "18-23mth", "2yr", "3yr", "4yr", ">4yr"
};
const char *SimContext::PEDS_CD4_PERC_STRS[] = {
	"0-5perc", "5-10perc", "10-15perc", "15-20perc", "20-25perc", "25-30perc", "30-35perc", ">35perc"
};

/* readInputs function reads in all the inputs from the given input file,
	throws exception if there is an error */
void SimContext::readInputs() {
	/* Open the input file for reading */
	CepacUtil::changeDirectoryToInputs();
	inputFile = CepacUtil::openFile(inputFileName.c_str(), "r");
	if (inputFile == NULL) {
		string errorString = "   ERROR - Could not open input file ";
		errorString.append(inputFileName);
		throw errorString;
	}

	/* Read all the input data from the file */
	readRunSpecsInputs();
	readOutputInputs();
	readCohortInputs();
	readLTFUInputs();
	readHeterogeneityInputs();
	readHIVTestInputs();
	readNatHistInputs();
	readCHRMsInputs();
	readQOLInputs();
	readCostInputs();
	readTreatmentInputsPart1();
	readARTInputs();
	readTreatmentInputsPart2();
	readProphInputs();
	readSTIInputs();
	readTBInputs();
	readHBVInputs();
	readPedsInputs();
	readPedsProphInputs();
	readPedsARTInputs();
	readPedsCostInputs();
	readEIDInputs();
	readAdolescentInputs();
	readAdolescentARTInputs();

	/* Close the input file */
	CepacUtil::closeFile(inputFile);
	// TODO PrEP Screening comment out before release
	// printNewInputs();
} /* end readInputs */

/* readRunSpecsInputs reads data from the RunSpecs tab of the input sheet */
void SimContext::readRunSpecsInputs() {
	char buffer[256];
	int i, tempBool;
	// read in name of set this run belongs to
	readAndSkipPast( "Runset", inputFile );
	fscanf( inputFile, "%299s", buffer );
	runSpecsInputs.runSetName = buffer;
	// read in cohort size
	readAndSkipPast( "CohortSize", inputFile );
	fscanf( inputFile, "%ld", &runSpecsInputs.numCohorts );
	// read in discount rate, convert to monthly rate from yearly
	readAndSkipPast( "DiscFactor", inputFile );
	fscanf( inputFile, "%lf", &runSpecsInputs.originalDiscRate );
	runSpecsInputs.discountFactor = pow(1.0 + runSpecsInputs.originalDiscRate, -1.0 / 12.0);
	// read in max actual CD4 count for patient
	readAndSkipPast( "MaxPatCD4", inputFile );
	fscanf( inputFile, "%lf", &runSpecsInputs.maxPatientCD4 );

	// read in mth times A - C to rec ART eff
	readAndSkipPast( "MthRecARTEffA", inputFile );
	fscanf( inputFile, "%d", &runSpecsInputs.monthRecordARTEfficacy[0] );
	readAndSkipPast( "MthRecARTEffB", inputFile );
	fscanf( inputFile, "%d", &runSpecsInputs.monthRecordARTEfficacy[1] );
	readAndSkipPast( "MthRecARTEffC", inputFile );
	fscanf( inputFile, "%d", &runSpecsInputs.monthRecordARTEfficacy[2] );
	// read in whether to use time to init rand seeds
	readAndSkipPast( "RandSeedByTime", inputFile );
	fscanf( inputFile, "%d", &tempBool);
	runSpecsInputs.randomSeedByTime = (bool) tempBool;
	// read in user locale
	readAndSkipPast( "UserLocale", inputFile );
	fscanf( inputFile, " %32s", buffer );
	runSpecsInputs.userProgramLocale = buffer;

	// read in input's internal version
	readAndSkipPast( "InpVer", inputFile );
	fscanf( inputFile, " %20s", buffer );
	// Verify input version, throw error if it does not match up
	if (strcmp(buffer, CepacUtil::CEPAC_INPUT_VERSION) != 0) {
		string errorString = "   ERROR - Input file version incompatible with the CEPAC executable";
		throw errorString;
	}
	runSpecsInputs.inputVersion = buffer;
	// read in the model version
	readAndSkipPast( "ModelVer", inputFile );
	fscanf( inputFile, " %20s", buffer );
	runSpecsInputs.modelVersion = buffer;

	// read in user defined OI names, and set causes of death names
	readAndSkipPast( "OIstrs", inputFile );
	for ( i = 0; i < OI_NUM; ++i ) {
		fscanf( inputFile, " %32s", OI_STRS[i] );
		strcpy(DTH_CAUSES_STRS[i], OI_STRS[i]);
	}
	strcpy(DTH_CAUSES_STRS[DTH_HIV], "HIV");
	strcpy(DTH_CAUSES_STRS[DTH_BKGD_MORT], "backgroundMort");
	strcpy(DTH_CAUSES_STRS[DTH_ACTIVE_TB], "TB(Active)");
	strcpy(DTH_CAUSES_STRS[DTH_HBV_UNCOMP], "uncompHBV");
	strcpy(DTH_CAUSES_STRS[DTH_HBV_CIRRH], "cirrhHBV");
	strcpy(DTH_CAUSES_STRS[DTH_HBV_HCC], "hccHBV");
	strcpy(DTH_CAUSES_STRS[DTH_HBV_ESLD], "esldHBV");
	strcpy(DTH_CAUSES_STRS[DTH_HEP_FLARE], "hepFlare");

	strcpy(DTH_CAUSES_STRS[DTH_TOX_ART], "toxART");
	strcpy(DTH_CAUSES_STRS[DTH_TOX_PROPH], "toxProph");
	strcpy(DTH_CAUSES_STRS[DTH_TOX_TB_PROPH], "toxTBProph");
	strcpy(DTH_CAUSES_STRS[DTH_TOX_TB_TREATM], "toxTBTreatment");
	strcpy(DTH_CAUSES_STRS[DTH_TOX_INFANT_HIV_PROPH], "toxInfantHIVProph");
	strcpy(DTH_CAUSES_STRS[DTH_TOX_PREP], "toxPrEP");
	strcpy(DTH_CAUSES_STRS[DTH_TOX_HBV_TREATM], "toxHBVTreatment");

	// read in whether to output monthly cohort summaries to file
	readAndSkipPast( "LongitLogCohort", inputFile );
	fscanf( inputFile, "%d", &runSpecsInputs.longitLoggingLevel );
	// read in OIs considered as first OIs in the log
	readAndSkipPast( "LongitLogFirstOIs", inputFile );
	for ( i = 0; i < OI_NUM; ++i )
		fscanf( inputFile, "%d", &(runSpecsInputs.firstOIsLongitLogging[i]) );

	// read in whether to output CD4 distribution of OI histories
	readAndSkipPast( "LogPriorOIHistProb", inputFile );
	fscanf( inputFile, "%d", &tempBool);
	runSpecsInputs.enableOIHistoryLogging = (bool) tempBool;
	// read in the number of ART failures pat has to log OI hists
	readAndSkipPast( "LogOIHistwithARTfails", inputFile );
	fscanf( inputFile, "%d", &runSpecsInputs.numARTFailuresForOIHistoryLogging );
	// read in CD4 bounds to constrain when pat mths are included in OI hist logging
	readAndSkipPast( "LogOIHistwithCD4", inputFile );
	fscanf( inputFile, "%lf %lf", &(runSpecsInputs.CD4BoundsForOIHistoryLogging[LOWER_BOUND]), &(runSpecsInputs.CD4BoundsForOIHistoryLogging[UPPER_BOUND]) );
	// read in HVL bnds to constrain when pat mths included in OI hist logging
	readAndSkipPast( "LogOIHistwithHVL", inputFile );
	fscanf( inputFile, "%d %d", &(runSpecsInputs.HVLBoundsForOIHistoryLogging[LOWER_BOUND]), &(runSpecsInputs.HVLBoundsForOIHistoryLogging[UPPER_BOUND]) );
	// read in whether to excl pat mths from OI hist log if there's OI hist of given OI
	readAndSkipPast( "LogOIHistExcludeOITypes", inputFile );
	for ( i = 0; i < OI_NUM; ++i ) {
		fscanf( inputFile, "%d", &tempBool);
		runSpecsInputs.OIsToExcludeOIHistoryLogging[i] = (bool) tempBool;
	}

	// read in OI Fraction of Benefit
	readAndSkipPast( "FOB_OIs", inputFile );
	for ( i = 0; i < OI_NUM; ++i )
		fscanf( inputFile, "%lf", &(runSpecsInputs.OIsFractionOfBenefit[i]) );
	// read in dth FOBs
	readAndSkipPast( "FOB_Dth", inputFile );
	for ( i = 0; i < DTH_NUM_CAUSES_BASIC-1; ++i ){
		fscanf( inputFile, "%lf", &(runSpecsInputs.deathFractionOfBenefit[i]) );
	}
	// read in severe OI classification
	readAndSkipPast( "Severe_OIs", inputFile );
	for ( i = 0; i < OI_NUM; ++i ) {
		fscanf( inputFile, "%d", &tempBool);
		runSpecsInputs.severeOIs[i] = (bool) tempBool;
	}
	// read in CD4 count boundaries for strata
	readAndSkipPast( "CD4Bounds", inputFile );
	for ( i = CD4__HI; i >= CD4_VLO; i-- )
		fscanf( inputFile, "%lf", &(runSpecsInputs.CD4StrataUpperBounds[i]) );

	// read in whether to enable Multiple disocunt rates
	readAndSkipPast( "EnableMultDiscountOutput", inputFile );
	fscanf( inputFile, "%d", &tempBool );
	runSpecsInputs.enableMultipleDiscountRates = (bool) tempBool;

	// read in multiple discount rate, convert to monthly rate from yearly
	readAndSkipPast( "DiscountRatesCost", inputFile );
	for (i = 0; i < NUM_DISCOUNT_RATES; i++){
		double annualDiscountRate;
		fscanf( inputFile, "%lf", &annualDiscountRate);
		runSpecsInputs.multDiscountRatesCost[i] = pow(1.0+annualDiscountRate, -1.0/12.0);
	}

	// read in multiple discount rate, convert to monthly rate from yearly
	readAndSkipPast( "DiscountRatesBenefit", inputFile );
	for (i = 0; i < NUM_DISCOUNT_RATES; i++){
		double annualDiscountRate;
		fscanf( inputFile, "%lf", &annualDiscountRate);
		runSpecsInputs.multDiscountRatesBenefit[i] = pow(1.0+annualDiscountRate, -1.0/12.0);
	}


} /* end readRunSpecsInputs */

/* readOutputInputs reads data from the Output tab of the input sheet */
void SimContext::readOutputInputs() {
	int i, tempBool;

	readAndSkipPast("NumPatientsToTrace", inputFile);
	fscanf(inputFile, "%d", &(outputInputs.traceNumSelection));
	if(outputInputs.traceNumSelection < MAX_NUM_TRACES){
		numPatientsToTrace = outputInputs.traceNumSelection;
	}
	//read in sub cohort parameters
	readAndSkipPast("EnableSubCohorts", inputFile);
	fscanf(inputFile, "%d", &tempBool);
	outputInputs.enableSubCohorts = (bool) tempBool;
	readAndSkipPast("SubCohortValues", inputFile);
	for (i = 0; i < MAX_NUM_SUBCOHORTS; i++)
		fscanf(inputFile, "%ld", &(outputInputs.subCohorts[i]));

	//read in cost output parameters
	readAndSkipPast("EnableDetailedCosts", inputFile);
	fscanf(inputFile, "%d", &tempBool);
	outputInputs.enableDetailedCostOutputs = (bool) tempBool;
}

/* readCohortInputs reads data from the Cohort tab of the input sheet */
void SimContext::readCohortInputs() {
	int i, j, k, tempInt, tempBool;
	double dTemp;
	char scratch[256];

	// read in popul initial CD4 distrib
	readAndSkipPast( "InitCD4", inputFile );
	fscanf(inputFile,"%lf %lf", &(cohortInputs.initialCD4Mean), &(cohortInputs.initialCD4StdDev));
	readAndSkipPast("UseSqRtTransform", inputFile);
	fscanf(inputFile, "%d", &tempBool);
	cohortInputs.enableSquareRootTransform = (bool) tempBool;

	// read in popul initial HVL distrib
	for ( j = CD4_NUM_STRATA - 1; j >= 0; --j ) {
		readAndSkipPast( "InitHVL", inputFile );
		readAndSkipPast( CD4_STRATA_STRS[j], inputFile );
		for ( i = HVL_NUM_STRATA - 1; i >= HVL_VLO; --i )
			fscanf( inputFile, "%lf", &(cohortInputs.initialHVLDistribution[j][i]) );
	}
	// read in popul initial age (mths) distrib
	readAndSkipPast( "InitAge", inputFile );
	fscanf(inputFile,"%lf %lf", &cohortInputs.initialAgeMean, &cohortInputs.initialAgeStdDev);

    // read in custom age dist bool
	readAndSkipPast( "InitAgeCustomDist", inputFile );
	fscanf(inputFile, "%d", &tempBool);
	cohortInputs.useCustomAgeDist = (bool) tempBool;

    // store age dist strata mins/maxes in same array!
    readAndSkipPast( "AgeStratMins", inputFile );
    for (i = 0; i < INIT_AGE_NUM_STRATA; ++i) {
        fscanf(inputFile, "%lf", &cohortInputs.ageStrata[i] );
    }
    readAndSkipPast( "AgeStratMaxes", inputFile );
    for (i = 0; i < INIT_AGE_NUM_STRATA; ++i) {
        fscanf(inputFile, "%lf", &cohortInputs.ageStrata[INIT_AGE_NUM_STRATA + i] );
    }

    // read in age strata probabilites as CDF
    readAndSkipPast( "AgeStratProbs", inputFile );
    for (i = 0; i < INIT_AGE_NUM_STRATA; ++i) {
        fscanf(inputFile, "%lf", &cohortInputs.ageProbs[i]);
        if (i > 0)
            cohortInputs.ageProbs[i] += cohortInputs.ageProbs[i - 1];
    }

	// read in male percentage of cohort
	readAndSkipPast( "InitGender", inputFile );
	fscanf( inputFile, "%lf", &cohortInputs.maleGenderDistribution );
	// read in OI proph noncompliance prob and degree
	readAndSkipPast( "ProphNonCompliance", inputFile );
	fscanf( inputFile, "%lf %lf", &cohortInputs.OIProphNonComplianceRisk, &cohortInputs.OIProphNonComplianceDegree );

	// read in distribution of clinic visit patient types
	readAndSkipPast( "PatClinicTypes", inputFile );
	dTemp = 1.0;
	for ( i = 0; i < CLINIC_VISITS_NUM - 1; ++i ) {
		fscanf( inputFile, "%lf", &(cohortInputs.clinicVisitTypeDistribution[i]) );
		dTemp -= cohortInputs.clinicVisitTypeDistribution[i];
	}
	cohortInputs.clinicVisitTypeDistribution[CLINIC_VISITS_NUM - 1] = dTemp;
	// read in distribution of proph and ART implement patient types
	readAndSkipPast( "PatTreatmentTypes", inputFile );
	dTemp = 1.0;
	for ( i = 0; i < THERAPY_IMPL_NUM - 1; ++i ) {
		fscanf( inputFile, "%lf", &(cohortInputs.therapyImplementationDistribution[i]) );
		dTemp -= cohortInputs.therapyImplementationDistribution[i];
	}
	cohortInputs.therapyImplementationDistribution[THERAPY_IMPL_NUM - 1] = dTemp;
	// read in distribution of CD4 response types on ART
	readAndSkipPast("PatCD4ResponeTypeOnART", inputFile);
	dTemp = 1.0;
	for (i = 0; i < CD4_RESPONSE_NUM_TYPES - 1; i++) {
		fscanf(inputFile, "%lf", &(cohortInputs.CD4ResponseTypeOnARTDistribution[i]));
		dTemp -= cohortInputs.CD4ResponseTypeOnARTDistribution[i];
	}
	cohortInputs.CD4ResponseTypeOnARTDistribution[CD4_RESPONSE_NUM_TYPES - 1] = dTemp;

	// read in popul prob of prev OI histories
	readAndSkipPast( "PriorOIHistAtEntry", inputFile );
	for ( i = 0; i < OI_NUM; ++i ) {
		readAndSkipPast( OI_STRS[i], inputFile );
		for ( k = HVL_NUM_STRATA - 1; k >= 0; --k ) {
			readAndSkipPast( HVL_STRATA_STRS[k], inputFile );
			for ( j = CD4_NUM_STRATA - 1; j >= 0; --j )
				fscanf( inputFile, "%lf", &(cohortInputs.probOIHistoryAtEntry[j][k][i]) );
		}
	}

	// read in prevalence and incidence of generic risk factors, along with string labels for them 
	readAndSkipPast("ProbRiskFactorPrev", inputFile);
	for (int i = 0; i < RISK_FACT_NUM; i++) {
		fscanf(inputFile, "%lf ", &(cohortInputs.probRiskFactorPrev[i]));
	}
	readAndSkipPast("ProbRiskFactorIncid", inputFile);
	for (int i = 0; i < RISK_FACT_NUM; i++) {
		fscanf(inputFile, "%lf ", &(cohortInputs.probRiskFactorIncid[i]));
	}
	readAndSkipPast( "GenRiskFactorStrs", inputFile);
	for (int i = 0; i < RISK_FACT_NUM; i++) {
		fscanf( inputFile, "%32s", RISK_FACT_STRS[i] );
		strcpy(DTH_CAUSES_STRS[DTH_RISK_1 + i], RISK_FACT_STRS[i]);
	}

	//Read in transmission inputs
	readAndSkipPast("ShowTransmissionOutput", inputFile);
	fscanf(inputFile, "%d", &tempBool);
	cohortInputs.showTransmissionOutput = (bool) tempBool;

	for ( k = HVL_NUM_STRATA - 1; k >= 0; --k ) {
		readAndSkipPast2( "TransmissionRateOnART", HVL_STRATA_STRS[k], inputFile );
		for ( j = CD4_NUM_STRATA - 1; j >= 0; --j )
			fscanf( inputFile, "%lf", &(cohortInputs.transmRateOnART[j][k]) );
	}
	readAndSkipPast2( "TransmissionRateOnART", "Acute", inputFile );
	for ( j = CD4_NUM_STRATA - 1; j >= 0; --j )
		fscanf( inputFile, "%lf", &(cohortInputs.transmRateOnARTAcute[j]) );

	for ( k = HVL_NUM_STRATA - 1; k >= 0; --k ) {
		readAndSkipPast2( "TransmissionRateOffART", HVL_STRATA_STRS[k], inputFile );
		for ( j = CD4_NUM_STRATA - 1; j >= 0; --j )
			fscanf( inputFile, "%lf", &(cohortInputs.transmRateOffART[j][k]) );
	}
	readAndSkipPast2( "TransmissionRateOffART", "Acute", inputFile );
	for ( j = CD4_NUM_STRATA - 1; j >= 0; --j )
		fscanf( inputFile, "%lf", &(cohortInputs.transmRateOffARTAcute[j]) );

	readAndSkipPast("TransmissionUseHIVTestAcuteDef", inputFile);
	fscanf(inputFile, "%d", &tempBool);
	cohortInputs.transmUseHIVTestAcuteDefinition = (bool) tempBool;

	readAndSkipPast("TransmissionAcuteDuration", inputFile);
	fscanf(inputFile, "%d", &(cohortInputs.transmAcuteDuration));

	readAndSkipPast("IntvlTransmissionRateMultiplier", inputFile);
	for (i = 0; i < 2; i++)
		fscanf(inputFile, "%d", &(cohortInputs.transmRateMultInterval[i]));

	readAndSkipPast("TransmissionRateMultiplier", inputFile);
	for (i = 0; i < 3; i++)
		fscanf(inputFile, "%lf", &(cohortInputs.transmRateMult[i]));

	for ( i = 0; i < TRANSM_RISK_NUM; i++){
		readAndSkipPast2("TransmissionRiskDistribution", TRANSM_RISK_STRS[i], inputFile);
		for (j = 0; j < TRANSM_RISK_AGE_NUM; j++){
			fscanf(inputFile, "%lf", &(cohortInputs.transmRiskDistrib[GENDER_MALE][j][i]));
		}
		for (j = 0; j < TRANSM_RISK_AGE_NUM; j++){
			fscanf(inputFile, "%lf", &(cohortInputs.transmRiskDistrib[GENDER_FEMALE][j][i]));
		}
	}

	readAndSkipPast("TransmissionRiskMultiplierBounds", inputFile);
	for ( i = 0; i < 2; i++){
		fscanf( inputFile, "%d", &(cohortInputs.transmRiskMultBounds[i]));
	}

	for (i = 0; i < 3; i++){
		sprintf(scratch, "TransmissionRiskMultiplier_T%d", i + 1);
		readAndSkipPast(scratch, inputFile);
		for ( j = 0; j < TRANSM_RISK_NUM; j++){
			fscanf( inputFile, "%lf", &(cohortInputs.transmRiskMult[j][i]));
		}
	}

	readAndSkipPast("UseDynamicTransmission", inputFile);
	fscanf(inputFile, "%d", &tempBool);
	cohortInputs.useDynamicTransm = (bool) tempBool;
	cohortInputs.updateDynamicTransmInc = true;

	readAndSkipPast("DynamicTransmissionNumTransmissionsHRG", inputFile);
	fscanf(inputFile, "%lf", &(cohortInputs.dynamicTransmHRGTransmissions));
	readAndSkipPast("DynamicTransmissionPropHRGAttrib", inputFile);
	fscanf(inputFile, "%lf", &(cohortInputs.dynamicTransmPropHRGAttributable));
	readAndSkipPast("DynamicTransmissionNumHIVPosHRG", inputFile);
	fscanf(inputFile, "%lf", &(cohortInputs.dynamicTransmNumHIVPosHRG));
	readAndSkipPast("DynamicTransmissionNumHIVNegHRG", inputFile);
	fscanf(inputFile, "%lf", &(cohortInputs.dynamicTransmNumHIVNegHRG));
	readAndSkipPast("DynamicTransmissionWarmupSize", inputFile);
	fscanf(inputFile, "%d", &(cohortInputs.dynamicTransmWarmupSize));

	readAndSkipPast("DynamicTransmissionKeepPrEPAfterWarmup", inputFile);
	fscanf(inputFile, "%d", &tempBool);
	cohortInputs.keepPrEPAfterWarmup = (bool) tempBool;
	readAndSkipPast("DynamicTransmissionUsePrEPDuringWarmup", inputFile);
	fscanf(inputFile, "%d", &tempBool);
	cohortInputs.usePrEPDuringWarmup = (bool) tempBool;

	readAndSkipPast("TransmissionUseEndLifeHVLAdjust", inputFile);
	fscanf(inputFile, "%d", &tempBool);
	cohortInputs.useTransmEndLifeHVLAdjustment = (bool) tempBool;

	readAndSkipPast("TransmissionEndLifeAdjustCD4Threshold", inputFile);
	fscanf(inputFile, "%lf", &(cohortInputs.transmEndLifeHVLAdjustmentCD4Threshold));

	readAndSkipPast("TransmissionEndLifeAdjustARTLineThreshold", inputFile);
	fscanf(inputFile, "%d", &tempInt);
	cohortInputs.transmEndLifeHVLAdjustmentARTLineThreshold = tempInt - 1;
} /* end readCohortInputs */

/* readTreatmentInputsPart1 reads data from the Treatment tab of the input sheet, 
	split in the middle for the reading of ARTs tab */
void SimContext::readTreatmentInputsPart1() {
	int i, j, tempBool;

	// read in clinic visit interval
	readAndSkipPast( "IntvlClinicVisit", inputFile );
	fscanf( inputFile, "%d", &(treatmentInputs.clinicVisitInterval) );
	// read in probabilities of detecting patient's prior OI history
	readAndSkipPast( "ProbDetOI_Entry", inputFile );
	for ( j = 0; j < OI_NUM; ++j )
		fscanf( inputFile, "%lf", &(treatmentInputs.probDetectOIAtEntry[j]) );
	readAndSkipPast( "ProbDetOI_LastVst", inputFile );
	for ( j = 0; j < OI_NUM; ++j )
		fscanf( inputFile, "%lf", &(treatmentInputs.probDetectOISinceLastVisit[j]) );
	// read in probabilities of switching to secondary proph at OI event
	readAndSkipPast( "ProbSwitchSecProph", inputFile );
	for ( j = 0; j < OI_NUM; ++j )
		fscanf( inputFile, "%lf", &(treatmentInputs.probSwitchSecondaryProph[j]) );

	// read in CD4 and on ART months thresholds used for testing frequency
	readAndSkipPast( "IntvlCD4Tst_CD4Threshold", inputFile );
	fscanf( inputFile, "%lf", &treatmentInputs.testingIntervalCD4Threshold );
	readAndSkipPast("IntvlCD4Tst_MonthsThreshold", inputFile);
	fscanf( inputFile, "%d %d", &treatmentInputs.testingIntervalARTMonthsThreshold,
			&treatmentInputs.testingIntervalLastARTMonthsThreshold);
	// read in CD4/HVL test intervals
	readAndSkipPast( "IntvlCD4Tst", inputFile );
	fscanf( inputFile, "%d %d %d %d %d %d %d",
		&treatmentInputs.CD4TestingIntervalPreARTHighCD4, &treatmentInputs.CD4TestingIntervalPreARTLowCD4,
		&treatmentInputs.CD4TestingIntervalOnART[0], &treatmentInputs.CD4TestingIntervalOnART[1],
		&treatmentInputs.CD4TestingIntervalOnLastART[0], &treatmentInputs.CD4TestingIntervalOnLastART[1],
		&treatmentInputs.CD4TestingIntervalPostART);
	readAndSkipPast( "IntvlHVLTst", inputFile );
	fscanf( inputFile, "%d %d %d %d %d %d %d",
		&treatmentInputs.HVLTestingIntervalPreARTHighCD4, &treatmentInputs.HVLTestingIntervalPreARTLowCD4,
		&treatmentInputs.HVLTestingIntervalOnART[0], &treatmentInputs.HVLTestingIntervalOnART[1],
		&treatmentInputs.HVLTestingIntervalOnLastART[0], &treatmentInputs.HVLTestingIntervalOnLastART[1],
		&treatmentInputs.HVLTestingIntervalPostART );

	// read in HVL test err prob (lower & higher)
	readAndSkipPast( "HVLtestErrProb", inputFile );
	fscanf( inputFile, "%lf %lf", &treatmentInputs.probHVLTestErrorHigher, &treatmentInputs.probHVLTestErrorLower );
	// read in CD4 test err deviation and bias
	readAndSkipPast( "CD4testErrSDev", inputFile );
	fscanf( inputFile, "%lf", &treatmentInputs.CD4TestStdDevPercentage );
	readAndSkipPast( "CD4testBiasMean", inputFile );
	fscanf( inputFile, "%lf", &treatmentInputs.CD4TestBiasMean );
	readAndSkipPast( "CD4testBiasSdev", inputFile );
	fscanf( inputFile, "%lf", &treatmentInputs.CD4TestBiasStdDevPercentage );

	// read in whether to perform ART obsv fail CD4/HVL tests outside clinic visit
	readAndSkipPast( "ObsvARTFailTestOnRegClinicVst", inputFile );
	fscanf( inputFile, "%d", &tempBool);
	treatmentInputs.ARTFailureOnlyAtRegularVisit = (bool) tempBool;
	// read in numbers of CD4/HVL tests outside clinic visit at ART initiation
	readAndSkipPast( "ARTInitHVLTestsWOClinicVst", inputFile );
	fscanf( inputFile, "%d", &treatmentInputs.numARTInitialHVLTests );
	readAndSkipPast( "ARTInitCD4TestsWOClinicVst", inputFile );
	fscanf( inputFile, "%d", &treatmentInputs.numARTInitialCD4Tests );
	// read in if OI visits are not treated as regular clinic visits
	readAndSkipPast( "OIVstAsNotSchedClinicVst", inputFile );
	fscanf( inputFile, "%d", &tempBool);
	treatmentInputs.emergencyVisitIsNotRegularVisit = (bool) tempBool;

	// read in months to lag of cd4/hvl testing availability
	readAndSkipPast( "LagToCD4Test", inputFile );
	fscanf( inputFile, "%d", &treatmentInputs.CD4TestingLag );
	readAndSkipPast( "LagToHVLTest", inputFile );
	fscanf( inputFile, "%d", &treatmentInputs.HVLTestingLag );

	//read in criteria to end CD4 monitoring for this line of ART
	readAndSkipPast( "StopCD4MonitoringEnable", inputFile );
	fscanf( inputFile, "%d", &tempBool);
	treatmentInputs.cd4MonitoringStopEnable = (bool) tempBool;

	readAndSkipPast( "StopCD4MonitoringThreshold", inputFile );
	fscanf( inputFile, "%lf", &treatmentInputs.cd4MonitoringStopThreshold );
	readAndSkipPast( "StopCD4MonitoringMthsPostARTInit", inputFile );
	fscanf( inputFile, "%d", &treatmentInputs.cd4MonitoringStopMthsPostARTInit );

	//ART starting criteria
	// read in CD4 bounds
	readAndSkipPast2( "ARTstart_CD4", "upp", inputFile );
	for (i = 0; i < ART_NUM_LINES; ++i)
		fscanf( inputFile, "%lf", &(treatmentInputs.startART[i].CD4BoundsOnly[UPPER_BOUND]) );
	readAndSkipPast2( "ARTstart_CD4", "lwr", inputFile );
	for (i = 0; i < ART_NUM_LINES; ++i)
		fscanf( inputFile, "%lf", &(treatmentInputs.startART[i].CD4BoundsOnly[LOWER_BOUND]) );
	// read in HVL bounds to administer ARTs
	readAndSkipPast2( "ARTstart_HVL", "upp", inputFile );
	for (i = 0; i < ART_NUM_LINES; ++i)
		fscanf( inputFile, "%d", &(treatmentInputs.startART[i].HVLBoundsOnly[UPPER_BOUND]) );
	readAndSkipPast2( "ARTstart_HVL", "lwr", inputFile );
	for (i = 0; i < ART_NUM_LINES; ++i)
		fscanf( inputFile, "%d", &(treatmentInputs.startART[i].HVLBoundsOnly[LOWER_BOUND]) );
	// read in CD4 & HVL bounds to administer ARTs
	readAndSkipPast2( "ARTstart_CD4HVL", "CD4upp", inputFile );
	for (i = 0; i < ART_NUM_LINES; ++i)
		fscanf( inputFile, "%lf", &(treatmentInputs.startART[i].CD4BoundsWithHVL[UPPER_BOUND]) );
	readAndSkipPast2( "ARTstart_CD4HVL", "CD4lwr", inputFile );
	for (i = 0; i < ART_NUM_LINES; ++i)
		fscanf( inputFile, "%lf", &(treatmentInputs.startART[i].CD4BoundsWithHVL[LOWER_BOUND]) );
	readAndSkipPast2( "ARTstart_CD4HVL", "HVLupp", inputFile );
	for (i = 0; i < ART_NUM_LINES; ++i)
		fscanf( inputFile, "%d", &(treatmentInputs.startART[i].HVLBoundsWithCD4[UPPER_BOUND]) );
	readAndSkipPast2( "ARTstart_CD4HVL", "HVLlwr", inputFile );
	for (i = 0; i < ART_NUM_LINES; ++i)
		fscanf( inputFile, "%d", &(treatmentInputs.startART[i].HVLBoundsWithCD4[LOWER_BOUND]) );
	// read in OI criteria to administer ARTs
	for (j = 0; j < OI_NUM; ++j) {
		readAndSkipPast2( "ARTstart_OIs", OI_STRS[j], inputFile );
		for (i = 0; i < ART_NUM_LINES; ++i) {
			fscanf( inputFile, "%d", &tempBool);
			treatmentInputs.startART[i].OIHistory[j] = (bool) tempBool;
		}
	}
	readAndSkipPast2( "ARTstart_OIs", "numOIs", inputFile );
	for (i = 0; i < ART_NUM_LINES; ++i)
		fscanf( inputFile, "%d", &(treatmentInputs.startART[i].numOIs) );
	// read in CD4 & OI criteria to administer ARTs
	readAndSkipPast2( "ARTstart_CD4OI", "CD4upp", inputFile );
	for (i = 0; i < ART_NUM_LINES; ++i)
		fscanf( inputFile, "%lf", &(treatmentInputs.startART[i].CD4BoundsWithOIs[UPPER_BOUND]) );
	readAndSkipPast2( "ARTstart_CD4OI", "CD4lwr", inputFile );
	for (i = 0; i < ART_NUM_LINES; ++i)
		fscanf( inputFile, "%lf", &(treatmentInputs.startART[i].CD4BoundsWithOIs[LOWER_BOUND]) );
	for (j = 0; j < OI_NUM; ++j) {
		readAndSkipPast2( "ARTstart_CD4OI", OI_STRS[j], inputFile );
		for (i = 0; i < ART_NUM_LINES; ++i) {
			fscanf( inputFile, "%d", &tempBool);
			treatmentInputs.startART[i].OIHistoryWithCD4[j] = (bool) tempBool;
		}
	}

	readAndSkipPast2( "ARTstart", "obsvFailFPSuppression", inputFile );
	for (i = 0; i < ART_NUM_LINES; ++i){
		fscanf( inputFile, "%d", &tempBool);
		treatmentInputs.startART[i].ensureSuppFalsePositiveFailure = (bool) tempBool;
	}

	readAndSkipPast2( "ARTstart", "OnlyIfINSTIEligible", inputFile );
	for (i = 0; i < ART_NUM_LINES; ++i){
		fscanf( inputFile, "%d", &tempBool);
		treatmentInputs.startART[i].mustBeEligibleForINSTI = (bool) tempBool;
	}

	// read in minimum/maximum mth # to start ART
	readAndSkipPast2( "ARTstart", "minMthNum", inputFile );
	for (i = 0; i < ART_NUM_LINES; ++i)
		fscanf( inputFile, "%d", &(treatmentInputs.startART[i].minMonthNum) );

	readAndSkipPast2( "ARTstart", "maxMthNum", inputFile );
	for (i = 0; i < ART_NUM_LINES; ++i)
		fscanf( inputFile, "%d", &(treatmentInputs.startART[i].maxMonthNum) );

	readAndSkipPast2( "ARTstart", "MthsSincePrevRegStop", inputFile );
	for (i = 0; i < ART_NUM_LINES; ++i)
		fscanf( inputFile, "%d", &(treatmentInputs.startART[i].monthsSincePrevRegimen) );
} /* endReadTreatmentInputsPart1 */

/* readTreatmentInputsPart2 reads data from the second half of the Treatment tab of the input sheet, split in the middle for the reading of ARTs tab */
void SimContext::readTreatmentInputsPart2() {
	int i, j, tempBool, tempInt;
	char buffer[256];

	// read in whether to enable interruption of ART
	readAndSkipPast( "EnableSTIforART", inputFile );
	for ( i = 0; i < ART_NUM_LINES; ++i ) {
		fscanf( inputFile, "%d", &tempBool);
		treatmentInputs.enableSTIForART[i] = (bool) tempBool;
	}

	// ART Failure parameters
	// read in # HVL lvls to incr for fail diag
	readAndSkipPast( "ARTfail_hvlNumIncr", inputFile );
	for ( i = 0; i < ART_NUM_LINES; ++i )
		fscanf( inputFile, "%d", &(treatmentInputs.failART[i].HVLNumIncrease) );
	// read in absolute HVL counts for fail diag
	readAndSkipPast( "ARTfail_hvlAbsol", inputFile );
	readAndSkipPast( "uppBnd", inputFile );
	for ( i = 0; i < ART_NUM_LINES; ++i )
		fscanf( inputFile, "%d", &(treatmentInputs.failART[i].HVLBounds[UPPER_BOUND]) );
	readAndSkipPast( "ARTfail_hvlAbsol", inputFile );
	readAndSkipPast( "lwrBnd", inputFile );
	for ( i = 0; i < ART_NUM_LINES; ++i )
		fscanf( inputFile, "%d", &(treatmentInputs.failART[i].HVLBounds[LOWER_BOUND]) );
	// read in true/false use HVL as setpoint for fail diag
	readAndSkipPast( "ARTfail_hvlAtSetptAsFailDiag", inputFile );
	for ( i = 0; i < ART_NUM_LINES; ++i ) {
		fscanf( inputFile, "%d", &tempBool);
		treatmentInputs.failART[i].HVLFailAtSetpoint = (bool) tempBool;
	}
	// read in # of months before using HVL criteria
	readAndSkipPast( "ARTfail_hvlMthsFromInit", inputFile );
	for ( i = 0; i < ART_NUM_LINES; ++i )
		fscanf( inputFile, "%d", &(treatmentInputs.failART[i].HVLMonthsFromInit) );
	// read in CD4 percentage to decr for fail diag
	readAndSkipPast( "ARTfail_cd4PercDrop", inputFile );
	for ( i = 0; i < ART_NUM_LINES; ++i )
		fscanf( inputFile, "%lf", &(treatmentInputs.failART[i].CD4PercentageDrop) );
	// read in true/false use CD4 as below pre-ART nadir for fail diag
	readAndSkipPast( "ARTfail_cd4BelowPreARTNadir", inputFile );
	for ( i = 0; i < ART_NUM_LINES; ++i ) {
		fscanf( inputFile, "%d", &tempBool);
		treatmentInputs.failART[i].CD4BelowPreARTNadir = (bool) tempBool;
	}
	// read in absolute CD4 counts as OR criteria for fail diag
	readAndSkipPast( "ARTfail_cd4AbsolOR", inputFile );
	readAndSkipPast( "uppBnd", inputFile );
	for ( i = 0; i < ART_NUM_LINES; ++i )
		fscanf( inputFile, "%lf", &(treatmentInputs.failART[i].CD4BoundsOR[UPPER_BOUND]) );
	readAndSkipPast( "ARTfail_cd4AbsolOR", inputFile );
	readAndSkipPast( "lwrBnd", inputFile );
	for ( i = 0; i < ART_NUM_LINES; ++i )
		fscanf( inputFile, "%lf", &(treatmentInputs.failART[i].CD4BoundsOR[LOWER_BOUND]) );
	// read in absolute CD4 counts as AND criteria for fail diag
	readAndSkipPast( "ARTfail_cd4AbsolAND", inputFile );
	readAndSkipPast( "uppBnd", inputFile );
	for ( i = 0; i < ART_NUM_LINES; ++i )
		fscanf( inputFile, "%lf", &(treatmentInputs.failART[i].CD4BoundsAND[UPPER_BOUND]) );
	readAndSkipPast( "ARTfail_cd4AbsolAND", inputFile );
	readAndSkipPast( "lwrBnd", inputFile );
	for ( i = 0; i < ART_NUM_LINES; ++i )
		fscanf( inputFile, "%lf", &(treatmentInputs.failART[i].CD4BoundsAND[LOWER_BOUND]) );
	// read in # of months before using CD4 criteria
	readAndSkipPast( "ARTfail_cd4MthsFromInit", inputFile );
	for ( i = 0; i < ART_NUM_LINES; ++i )
		fscanf( inputFile, "%d", &(treatmentInputs.failART[i].CD4MonthsFromInit) );
	// read in whether to treat OI event as ART fail diag
	for ( j = 0; j < OI_NUM; ++j ) {
		readAndSkipPast( "ARTfail_OIs", inputFile );
		readAndSkipPast( OI_STRS[j], inputFile );
		for ( i = 0; i < ART_NUM_LINES; ++i ){
			fscanf( inputFile, "%d", &tempInt);
			treatmentInputs.failART[i].OIsEvent[j] = (ART_FAIL_BY_OI) tempInt;
		}
	}
	readAndSkipPast( "ARTfail_OIsMinNum", inputFile );
	for ( i = 0; i < ART_NUM_LINES; ++i )
		fscanf( inputFile, "%d", &(treatmentInputs.failART[i].OIsMinNum) );
	readAndSkipPast( "ARTfail_OIsMthsFromInit", inputFile );
	for ( i = 0; i < ART_NUM_LINES; ++i )
		fscanf( inputFile, "%d", &(treatmentInputs.failART[i].OIsMonthsFromInit) );
	// read in ART failure diagnoses criteria parameters
	readAndSkipPast( "ARTfail_diagNumTestsFail", inputFile );
	for ( i = 0; i < ART_NUM_LINES; ++i )
		fscanf( inputFile, "%d", &(treatmentInputs.failART[i].diagnoseNumTestsFail) );
	readAndSkipPast( "ARTfail_diagUseHVLTestsConfirm", inputFile );
	for ( i = 0; i < ART_NUM_LINES; ++i ) {
		fscanf( inputFile, "%d", &tempBool);
		treatmentInputs.failART[i].diagnoseUseHVLTestsConfirm = (bool) tempBool;
	}
	readAndSkipPast( "ARTfail_diagUseCD4TestsConfirm", inputFile );
	for ( i = 0; i < ART_NUM_LINES; ++i ) {
		fscanf( inputFile, "%d", &tempBool);
		treatmentInputs.failART[i].diagnoseUseCD4TestsConfirm = (bool) tempBool;
	}
	readAndSkipPast( "ARTfail_diagNumTestsConfirm", inputFile );
	for ( i = 0; i < ART_NUM_LINES; ++i )
		fscanf( inputFile, "%d", &(treatmentInputs.failART[i].diagnoseNumTestsConfirm) );

	//read in ART stopping policy
	// read in maximum number of months to be on ART
	readAndSkipPast( "ARTstop_MaxMthsOnART", inputFile );
	for ( i = 0; i < ART_NUM_LINES; ++i )
		fscanf( inputFile, "%d", &(treatmentInputs.stopART[i].maxMonthsOnART));
	// read in stop on major toxicity
	readAndSkipPast("ARTstop_MajorToxicity", inputFile);
	for (i = 0; i < ART_NUM_LINES; i++) {
		fscanf(inputFile, "%d", &tempBool);
		treatmentInputs.stopART[i].withMajorToxicty = (bool) tempBool;
	}
	// read in criteria to use after failure has been observed
	readAndSkipPast( "ARTstop_OnFailImmed", inputFile );
	for ( i = 0; i < ART_NUM_LINES; ++i ) {
		fscanf( inputFile, "%d", &tempBool);
		treatmentInputs.stopART[i].afterFailImmediate = (bool) tempBool;
	}
	readAndSkipPast( "ARTstop_OnFailBelowCD4", inputFile );
	for ( i = 0; i < ART_NUM_LINES; ++i )
		fscanf( inputFile, "%lf", &(treatmentInputs.stopART[i].afterFailCD4LowerBound));
	readAndSkipPast( "ARTstop_OnFailSevereOI", inputFile );
	for ( i = 0; i < ART_NUM_LINES; ++i ) {
		fscanf( inputFile, "%d", &tempBool);
		treatmentInputs.stopART[i].afterFailWithSevereOI = (bool) tempBool;
	}
	readAndSkipPast( "ARTstop_OnFailMthsAfterObsv", inputFile );
	for ( i = 0; i < ART_NUM_LINES; ++i )
		fscanf( inputFile, "%d", &(treatmentInputs.stopART[i].afterFailMonthsFromObserved));
	// read in minimum month number to stop ART
	readAndSkipPast( "ARTstop_OnFailMinMthNum", inputFile );
	for ( i = 0; i < ART_NUM_LINES; ++i )
		fscanf( inputFile, "%d", &(treatmentInputs.stopART[i].afterFailMinMonthNum) );
	readAndSkipPast( "ARTstop_OnFailMthsFromInit", inputFile );
	for ( i = 0; i < ART_NUM_LINES; ++i )
		fscanf( inputFile, "%d", &(treatmentInputs.stopART[i].afterFailMonthsFromInit) );

	//Read in next line if stopping for major tox
	readAndSkipPast( "ARTStopMajorToxNextLine", inputFile );
	for (i = 0; i < ART_NUM_LINES; ++i){
		fscanf( inputFile, "%d", &tempInt);
		if (tempInt != NOT_APPL)
			tempInt--;
		treatmentInputs.stopART[i].nextLineAfterMajorTox = tempInt;
	}

	// read in ART resistance penalty parameters
	for (i = 0; i < ART_NUM_LINES; i++) {
		sprintf(buffer, "reg_%d", i + 1);
		readAndSkipPast2("ARTresistRed_initSucc", buffer, inputFile);
		for (j = 0; j < ART_NUM_LINES; j++) {
			fscanf(inputFile, "%lf", &(treatmentInputs.ARTResistancePriorRegimen[i][j]));
		}
	}
	readAndSkipPast( "ARTresistRed_HVL", inputFile );
	for (i = HVL_NUM_STRATA - 1; i >= 0; --i) {
		fscanf(inputFile, "%lf", &(treatmentInputs.ARTResistanceHVL[i]));
	}

	// read in primary OI proph regimen starting criteria
	readAndSkipPast( "PriProphStart", inputFile );
	readAndSkipPast( "boolFlag", inputFile );
	for ( i = 0; i < OI_NUM; ++i ) {
		fscanf( inputFile, "%d", &tempBool);
		treatmentInputs.startProph[PROPH_PRIMARY][i].useOrEvaluation = (bool) tempBool;
	}
	readAndSkipPast( "PriProphStart", inputFile );
	readAndSkipPast( "curCD4upp", inputFile );
	for ( i = 0; i < OI_NUM; ++i )
		fscanf( inputFile, "%lf", &(treatmentInputs.startProph[PROPH_PRIMARY][i].currCD4Bounds[UPPER_BOUND]) );
	readAndSkipPast( "PriProphStart", inputFile );
	readAndSkipPast( "curCD4lwr", inputFile );
	for ( i = 0; i < OI_NUM; ++i )
		fscanf( inputFile, "%lf", &(treatmentInputs.startProph[PROPH_PRIMARY][i].currCD4Bounds[LOWER_BOUND]) );
	readAndSkipPast( "PriProphStart", inputFile );
	readAndSkipPast( "minCD4upp", inputFile );
	for ( i = 0; i < OI_NUM; ++i )
		fscanf( inputFile, "%lf", &(treatmentInputs.startProph[PROPH_PRIMARY][i].minCD4Bounds[UPPER_BOUND]) );
	readAndSkipPast( "PriProphStart", inputFile );
	readAndSkipPast( "minCD4lwr", inputFile );
	for ( i = 0; i < OI_NUM; ++i )
		fscanf( inputFile, "%lf", &(treatmentInputs.startProph[PROPH_PRIMARY][i].minCD4Bounds[LOWER_BOUND]) );
	for ( j = 0; j < OI_NUM; ++j ) {
		readAndSkipPast( "PriProphStart", inputFile );
		readAndSkipPast( OI_STRS[j], inputFile );
		for ( i = 0; i < OI_NUM; ++i )
			fscanf( inputFile, "%d", &(treatmentInputs.startProph[PROPH_PRIMARY][i].OIHistory[j]) );
	}
	readAndSkipPast( "PriProphStart", inputFile );
	readAndSkipPast( "minMthNum", inputFile );
	for ( i = 0; i < OI_NUM; ++i )
		fscanf( inputFile, "%d", &(treatmentInputs.startProph[PROPH_PRIMARY][i].minMonthNum) );

	// read in primary OI proph regimen stopping criteria
	readAndSkipPast( "PriProphStop", inputFile );
	readAndSkipPast( "boolFlag", inputFile );
	for ( i = 0; i < OI_NUM; ++i ) {
		fscanf( inputFile, "%d", &tempBool);
		treatmentInputs.stopProph[PROPH_PRIMARY][i].useOrEvaluation = (bool) tempBool;
	}
	readAndSkipPast( "PriProphStop", inputFile );
	readAndSkipPast( "curCD4upp", inputFile );
	for ( i = 0; i < OI_NUM; ++i )
		fscanf( inputFile, "%lf", &(treatmentInputs.stopProph[PROPH_PRIMARY][i].currCD4Bounds[UPPER_BOUND]) );
	readAndSkipPast( "PriProphStop", inputFile );
	readAndSkipPast( "curCD4lwr", inputFile );
	for ( i = 0; i < OI_NUM; ++i )
		fscanf( inputFile, "%lf", &(treatmentInputs.stopProph[PROPH_PRIMARY][i].currCD4Bounds[LOWER_BOUND]) );
	readAndSkipPast( "PriProphStop", inputFile );
	readAndSkipPast( "minCD4upp", inputFile );
	for ( i = 0; i < OI_NUM; ++i )
		fscanf( inputFile, "%lf", &(treatmentInputs.stopProph[PROPH_PRIMARY][i].minCD4Bounds[UPPER_BOUND]) );
	readAndSkipPast( "PriProphStop", inputFile );
	readAndSkipPast( "minCD4lwr", inputFile );
	for ( i = 0; i < OI_NUM; ++i )
		fscanf( inputFile, "%lf", &(treatmentInputs.stopProph[PROPH_PRIMARY][i].minCD4Bounds[LOWER_BOUND]) );
	for ( j = 0; j < OI_NUM; ++j ) {
		readAndSkipPast( "PriProphStop", inputFile );
		readAndSkipPast( OI_STRS[j], inputFile );
		for ( i = 0; i < OI_NUM; ++i )
			fscanf( inputFile, "%d", &(treatmentInputs.stopProph[PROPH_PRIMARY][i].OIHistory[j]) );
	}
	readAndSkipPast( "PriProphStop", inputFile );
	readAndSkipPast( "minMthNum", inputFile );
	for ( i = 0; i < OI_NUM; ++i )
		fscanf( inputFile, "%d", &(treatmentInputs.stopProph[PROPH_PRIMARY][i].minMonthNum) );
	readAndSkipPast( "PriProphStop", inputFile );
	readAndSkipPast( "mthsOnProph", inputFile );
	for ( i = 0; i < OI_NUM; ++i )
		fscanf( inputFile, "%d", &(treatmentInputs.stopProph[PROPH_PRIMARY][i].monthsOnProph) );

	// read in secondart OI proph regimen starting criteria
	readAndSkipPast( "SecProphStart", inputFile );
	readAndSkipPast( "boolFlag", inputFile );
	for ( i = 0; i < OI_NUM; ++i ){
		fscanf( inputFile, "%d", &tempBool);
		treatmentInputs.startProph[PROPH_SECONDARY][i].useOrEvaluation = (bool) tempBool;
	}	
	readAndSkipPast( "SecProphStart", inputFile );
	readAndSkipPast( "curCD4upp", inputFile );
	for ( i = 0; i < OI_NUM; ++i )
		fscanf( inputFile, "%lf", &(treatmentInputs.startProph[PROPH_SECONDARY][i].currCD4Bounds[UPPER_BOUND]) );
	readAndSkipPast( "SecProphStart", inputFile );
	readAndSkipPast( "curCD4lwr", inputFile );
	for ( i = 0; i < OI_NUM; ++i )
		fscanf( inputFile, "%lf", &(treatmentInputs.startProph[PROPH_SECONDARY][i].currCD4Bounds[LOWER_BOUND]) );
	readAndSkipPast( "SecProphStart", inputFile );
	readAndSkipPast( "minCD4upp", inputFile );
	for ( i = 0; i < OI_NUM; ++i )
		fscanf( inputFile, "%lf", &(treatmentInputs.startProph[PROPH_SECONDARY][i].minCD4Bounds[UPPER_BOUND]) );
	readAndSkipPast( "SecProphStart", inputFile );
	readAndSkipPast( "minCD4lwr", inputFile );
	for ( i = 0; i < OI_NUM; ++i )
		fscanf( inputFile, "%lf", &(treatmentInputs.startProph[PROPH_SECONDARY][i].minCD4Bounds[LOWER_BOUND]) );
	for ( j = 0; j < OI_NUM; ++j ) {
		readAndSkipPast( "SecProphStart", inputFile );
		readAndSkipPast( OI_STRS[j], inputFile );
		for ( i = 0; i < OI_NUM; ++i )
			fscanf( inputFile, "%d", &(treatmentInputs.startProph[PROPH_SECONDARY][i].OIHistory[j]) );
	}
	readAndSkipPast( "SecProphStart", inputFile );
	readAndSkipPast( "minMthNum", inputFile );
	for ( i = 0; i < OI_NUM; ++i )
		fscanf( inputFile, "%d", &(treatmentInputs.startProph[PROPH_SECONDARY][i].minMonthNum) );

	// read in secondary OI proph regimen stopping criteria
	readAndSkipPast( "SecProphStop", inputFile );
	readAndSkipPast( "boolFlag", inputFile );
	for ( i = 0; i < OI_NUM; ++i ){
		fscanf( inputFile, "%d", &tempBool);
		treatmentInputs.stopProph[PROPH_SECONDARY][i].useOrEvaluation = (bool) tempBool;
	}	
	readAndSkipPast( "SecProphStop", inputFile );
	readAndSkipPast( "curCD4upp", inputFile );
	for ( i = 0; i < OI_NUM; ++i )
		fscanf( inputFile, "%lf", &(treatmentInputs.stopProph[PROPH_SECONDARY][i].currCD4Bounds[UPPER_BOUND]) );
	readAndSkipPast( "SecProphStop", inputFile );
	readAndSkipPast( "curCD4lwr", inputFile );
	for ( i = 0; i < OI_NUM; ++i )
		fscanf( inputFile, "%lf", &(treatmentInputs.stopProph[PROPH_SECONDARY][i].currCD4Bounds[LOWER_BOUND]) );
	readAndSkipPast( "SecProphStop", inputFile );
	readAndSkipPast( "minCD4upp", inputFile );
	for ( i = 0; i < OI_NUM; ++i )
		fscanf( inputFile, "%lf", &(treatmentInputs.stopProph[PROPH_SECONDARY][i].minCD4Bounds[UPPER_BOUND]) );
	readAndSkipPast( "SecProphStop", inputFile );
	readAndSkipPast( "minCD4lwr", inputFile );
	for ( i = 0; i < OI_NUM; ++i )
		fscanf( inputFile, "%lf", &(treatmentInputs.stopProph[PROPH_SECONDARY][i].minCD4Bounds[LOWER_BOUND]) );
	for ( j = 0; j < OI_NUM; ++j ) {
		readAndSkipPast( "SecProphStop", inputFile );
		readAndSkipPast( OI_STRS[j], inputFile );
		for ( i = 0; i < OI_NUM; ++i )
			fscanf( inputFile, "%d", &(treatmentInputs.stopProph[PROPH_SECONDARY][i].OIHistory[j]) );
	}
	readAndSkipPast( "SecProphStop", inputFile );
	readAndSkipPast( "minMthNum", inputFile );
	for ( i = 0; i < OI_NUM; ++i )
		fscanf( inputFile, "%d", &(treatmentInputs.stopProph[PROPH_SECONDARY][i].minMonthNum) );
	readAndSkipPast( "SecProphStop", inputFile );
	readAndSkipPast( "mthsOnProph", inputFile );
	for ( i = 0; i < OI_NUM; ++i )
		fscanf( inputFile, "%d", &(treatmentInputs.stopProph[PROPH_SECONDARY][i].monthsOnProph) );
} /* end readTreatmentInputsPart2 */

/* readLTFUInputs reads data from the LTFU tab of the input sheet */
void SimContext::readLTFUInputs() {
	int tempBool;
	char scratch[256];

	// read in LTFU variables
	readAndSkipPast( "UseLTFU", inputFile);
	fscanf( inputFile, "%d", &tempBool);
	ltfuInputs.useLTFU = (bool) tempBool;
	readAndSkipPast( "PropRespLTFUPreART", inputFile);
	fscanf( inputFile, "%lf %lf", &(ltfuInputs.propRespondLTFUPreARTLogitMean),
		&(ltfuInputs.propRespondLTFUPreARTLogitStdDev));

	readAndSkipPast( "UseInterventionHetOutcomes", inputFile);
	fscanf( inputFile, "%d", &tempBool);
	ltfuInputs.useInterventionLTFU = (bool) tempBool;

	readAndSkipPast("HetOutcomes", inputFile);
	readAndSkipPast("LTFU",inputFile);
	fscanf(inputFile, "%lf %lf %lf %lf", &(ltfuInputs.responseThresholdLTFU[0]), &(ltfuInputs.responseThresholdLTFU[1]),&(ltfuInputs.responseValueLTFU[0]),&(ltfuInputs.responseValueLTFU[1]));

	for (int i = 0; i < HET_INTV_NUM_PERIODS; i++){
		sprintf( scratch, "HetOutcomesPeriod%d", i );
		readAndSkipPast( scratch, inputFile );
		readAndSkipPast("LTFU",inputFile);
		fscanf(inputFile, "%lf %lf %lf %lf", &(ltfuInputs.responseThresholdPeriodLTFU[i][0]), &(ltfuInputs.responseThresholdPeriodLTFU[i][1]),
				&(ltfuInputs.responseValuePeriodLTFU[i][0]),&(ltfuInputs.responseValuePeriodLTFU[i][1]));
	}

	readAndSkipPast("HetOutcomesOffIntervention", inputFile);
	readAndSkipPast("LTFU",inputFile);
	fscanf(inputFile, "%lf %lf %lf %lf", &(ltfuInputs.responseThresholdLTFUOffIntervention[0]), &(ltfuInputs.responseThresholdLTFUOffIntervention[1]),
			&(ltfuInputs.responseValueLTFUOffIntervention[0]),&(ltfuInputs.responseValueLTFUOffIntervention[1]));


	readAndSkipPast("PropGenMedCostsByState",inputFile);
	fscanf(inputFile, "%lf %lf %lf %lf", &(ltfuInputs.propGeneralMedicineCost[HIV_CARE_UNDETECTED]), &(ltfuInputs.propGeneralMedicineCost[HIV_CARE_UNLINKED]), &(ltfuInputs.propGeneralMedicineCost[HIV_CARE_IN_CARE]), &(ltfuInputs.propGeneralMedicineCost[HIV_CARE_LTFU]));
	ltfuInputs.propGeneralMedicineCost[HIV_CARE_NEG] = 1.0;
	ltfuInputs.propGeneralMedicineCost[HIV_CARE_RTC] = ltfuInputs.propGeneralMedicineCost[HIV_CARE_IN_CARE];

	readAndSkipPast("PropInterventionCostsByState",inputFile);
	fscanf(inputFile, "%lf %lf %lf %lf", &(ltfuInputs.propInterventionCost[HIV_CARE_UNDETECTED]), &(ltfuInputs.propInterventionCost[HIV_CARE_UNLINKED]),
			&(ltfuInputs.propInterventionCost[HIV_CARE_IN_CARE]), &(ltfuInputs.propInterventionCost[HIV_CARE_LTFU]));
	ltfuInputs.propInterventionCost[HIV_CARE_NEG] = 1.0;
	ltfuInputs.propInterventionCost[HIV_CARE_RTC] = ltfuInputs.propInterventionCost[HIV_CARE_IN_CARE];


	readAndSkipPast( "pLTFUOIProph", inputFile);
	fscanf( inputFile, "%lf", &ltfuInputs.probRemainOnOIProph);
	readAndSkipPast( "pLTFUOITreat", inputFile);
	fscanf( inputFile, "%lf", &ltfuInputs.probRemainOnOITreatment);

	//Return to Care variables...
	readAndSkipPast( "RTCMinMonthsLost", inputFile);
	fscanf( inputFile, "%d", &ltfuInputs.minMonthsRemainLost);
	readAndSkipPast( "RTCBackground", inputFile);
	fscanf( inputFile, "%lf", &(ltfuInputs.regressionCoefficientsRTC[RTC_BACKGROUND]));
	readAndSkipPast( "RTCCD4", inputFile);
	fscanf( inputFile, "%lf", &(ltfuInputs.regressionCoefficientsRTC[RTC_CD4]));
	readAndSkipPast( "RTCAcuteSevereOI", inputFile);
	fscanf( inputFile, "%lf", &(ltfuInputs.regressionCoefficientsRTC[RTC_ACUTESEVEREOI]));
	readAndSkipPast( "RTCAcuteMildOI", inputFile);
	fscanf( inputFile, "%lf", &(ltfuInputs.regressionCoefficientsRTC[RTC_ACUTEMILDOI]));
	readAndSkipPast( "RTCTBPosDiagnosis", inputFile);
	fscanf( inputFile, "%lf", &(ltfuInputs.regressionCoefficientsRTC[RTC_TBPOS]));
	readAndSkipPast( "RTCCD4Threshold", inputFile);
	fscanf( inputFile, "%lf", &ltfuInputs.CD4ThresholdRTC);
	readAndSkipPast("RTCSevereOIType", inputFile);
	for (int i = 0; i < OI_NUM; i++) {
		fscanf(inputFile, "%d ", &tempBool);
		ltfuInputs.severeOIsRTC[i] = (bool) tempBool;
	}
	readAndSkipPast( "RTCMaxTimePrevOnART", inputFile);
	fscanf( inputFile, "%d", &ltfuInputs.maxMonthsAfterObservedFailureToRestartRegimen);
	readAndSkipPast( "RTCProbTakeSameART", inputFile);
	fscanf( inputFile, "%lf", &ltfuInputs.probRestartRegimenWithoutObservedFailure);
	readAndSkipPast( "RTCRecheckARTPolicies", inputFile);
	fscanf( inputFile, "%d", &tempBool);
	ltfuInputs.recheckARTStartPoliciesAtRTC = (bool) tempBool;

	readAndSkipPast( "RTCProbSuppByPrevOutcome", inputFile);
	fscanf( inputFile, "%d", &tempBool);
	ltfuInputs.useProbSuppByPrevOutcome = (bool) tempBool;
	readAndSkipPast( "RTCProbSuppPrevFail", inputFile);
	for (int i = 0; i < ART_NUM_LINES; i++) {
		fscanf(inputFile, "%lf", &(ltfuInputs.probSuppressionWhenReturnToFailed[i]));
	}
	readAndSkipPast( "RTCProbSuppPrevSupp", inputFile);
	for (int i = 0; i < ART_NUM_LINES; i++) {
		fscanf(inputFile, "%lf", &(ltfuInputs.probSuppressionWhenReturnToSuppressed[i]));
	}

	readAndSkipPast( "RTCProbResumeIntervention", inputFile);
	fscanf(inputFile, "%lf", &(ltfuInputs.probResumeInterventionRTC));

	readAndSkipPast( "RTCResumeInterventionCost", inputFile);
	fscanf(inputFile, "%lf", &(ltfuInputs.costResumeInterventionRTC));
} /* end readLTFUInputs */

/* readHeterogeneityInputs reads data from the Heterogeneity tab of the input sheet */
void SimContext::readHeterogeneityInputs() {
	int tempBool, tempInt;
	// read in the propensity to respond coefficients
	readAndSkipPast("PropRespBaseline", inputFile);
	fscanf(inputFile, "%lf %lf", &(heterogeneityInputs.propRespondBaselineLogitMean),
			&(heterogeneityInputs.propRespondBaselineLogitStdDev));
	readAndSkipPast("PropRespAge", inputFile);
	for (int i = 0; i < RESP_AGE_CAT_NUM; i++) {
		fscanf(inputFile, "%lf ", &(heterogeneityInputs.propRespondAge[i]));
	}

	readAndSkipPast("PropRespPedsAge", inputFile);
	fscanf(inputFile, "%lf %lf", &(heterogeneityInputs.propRespondAgeEarly),&(heterogeneityInputs.propRespondAgeLate));

	readAndSkipPast("PropRespCD4", inputFile);
	for (int i = CD4_NUM_STRATA - 1; i >= 0; i--) {
		fscanf(inputFile, "%lf ", &(heterogeneityInputs.propRespondCD4[i]));
	}
	readAndSkipPast("PropRespFemale", inputFile);
	fscanf(inputFile, "%lf", &(heterogeneityInputs.propRespondFemale));
	readAndSkipPast("PropRespHistOIs", inputFile);
	fscanf(inputFile, "%lf", &(heterogeneityInputs.propRespondHistoryOIs));
	readAndSkipPast("PropRespPriorARTTox", inputFile);
	fscanf(inputFile, "%lf", &(heterogeneityInputs.propRespondPriorARTToxicity));
	readAndSkipPast("PropRespRiskFactors", inputFile);
	for (int i = 0; i < RISK_FACT_NUM; i++) {
		fscanf(inputFile, "%lf ", &(heterogeneityInputs.propRespondRiskFactor[i]));
	}
	// Duration-based adherence events/interventions
	readAndSkipPast( "UseIntervention", inputFile);
	for (int i = 0; i < HET_INTV_NUM_PERIODS; i++){
		fscanf( inputFile, "%d", &tempBool);
		heterogeneityInputs.useIntervention[i] = (bool) tempBool;
	}

	readAndSkipPast("InterventionDurationMean", inputFile);
	for (int i = 0; i < HET_INTV_NUM_PERIODS; i++)
		fscanf(inputFile, "%lf", &(heterogeneityInputs.interventionDurationMean[i]));
	readAndSkipPast("InterventionDurationSD", inputFile);
	for (int i = 0; i < HET_INTV_NUM_PERIODS; i++)
		fscanf(inputFile, "%lf", &(heterogeneityInputs.interventionDurationSD[i]));


	readAndSkipPast("InterventionPropAdjustmentMean", inputFile);
	for (int i = 0; i < HET_INTV_NUM_PERIODS; i++)
		fscanf(inputFile, "%lf", &(heterogeneityInputs.interventionAdjustmentMean[i]));
	readAndSkipPast("InterventionPropAdjustmentSD", inputFile);
	for (int i = 0; i < HET_INTV_NUM_PERIODS; i++)
		fscanf(inputFile, "%lf", &(heterogeneityInputs.interventionAdjustmentSD[i]));

	readAndSkipPast("InterventionPropAdjustmentDistribution", inputFile);
	for (int i = 0; i < HET_INTV_NUM_PERIODS; i++){
		fscanf(inputFile, "%d", &tempInt);
		heterogeneityInputs.interventionAdjustmentDistribution[i] = (HET_ART_LOGIT_DISTRIBUTION) tempInt;
	}

	readAndSkipPast("InterventionCostStartup", inputFile);
	for (int i = 0; i < HET_INTV_NUM_PERIODS; i++)
		fscanf(inputFile, "%lf", &(heterogeneityInputs.interventionCostInit[i]));
	readAndSkipPast("InterventionCostMonthly", inputFile);
	for (int i = 0; i < HET_INTV_NUM_PERIODS; i++)
		fscanf(inputFile, "%lf", &(heterogeneityInputs.interventionCostMonthly[i]));
	
	// Age-based adherence changes/events/interventions
	readAndSkipPast( "AdjustmentBeginAge", inputFile);
	for (int i = 0; i < HET_INTV_NUM_PERIODS; i++){
		fscanf( inputFile, "%d", &(heterogeneityInputs.ageBasedAdjustmentBeginAge[i]));
	}
	readAndSkipPast( "AdjustmentEndAge", inputFile);
	for (int i = 0; i < HET_INTV_NUM_PERIODS; i++){
		fscanf( inputFile, "%d", &(heterogeneityInputs.ageBasedAdjustmentEndAge[i]));
	}
	
	readAndSkipPast("AgeBasedPropAdjustmentMean", inputFile);
	for (int i = 0; i < HET_INTV_NUM_PERIODS; i++)
		fscanf(inputFile, "%lf", &(heterogeneityInputs.ageBasedAdjustmentMean[i]));
	readAndSkipPast("AgeBasedPropAdjustmentSD", inputFile);
	for (int i = 0; i < HET_INTV_NUM_PERIODS; i++)
		fscanf(inputFile, "%lf", &(heterogeneityInputs.ageBasedAdjustmentSD[i]));

	readAndSkipPast("AgeBasedPropAdjustmentDistribution", inputFile);
	for (int i = 0; i < HET_INTV_NUM_PERIODS; i++){
		fscanf(inputFile, "%d", &tempInt);
		heterogeneityInputs.ageBasedAdjustmentDistribution[i] = (HET_ART_LOGIT_DISTRIBUTION) tempInt;
	}

	readAndSkipPast("AgeBasedAdjustmentCostStartup", inputFile);
	for (int i = 0; i < HET_INTV_NUM_PERIODS; i++)
		fscanf(inputFile, "%lf", &(heterogeneityInputs.ageBasedAdjustmentCostInit[i]));
	readAndSkipPast("AgeBasedAdjustmentCostMonthly", inputFile);
	for (int i = 0; i < HET_INTV_NUM_PERIODS; i++)
		fscanf(inputFile, "%lf", &(heterogeneityInputs.ageBasedAdjustmentCostMonthly[i]));
} /* end readHeterogeneityInputs */

/* readSTIInputs reads data from the STI tab of the input sheet */
void SimContext::readSTIInputs() {
	char tmpBuf1[256], tmpBuf2[256];
	int i, j, tempBool;

	// read in STI initiation parameters
	// read in CD4 bounds
	readAndSkipPast2( "STIstart_CD4", "upp", inputFile );
	for (i = 0; i < ART_NUM_LINES; ++i)
		fscanf( inputFile, "%lf", &(stiInputs.firstInterruption[i].CD4BoundsOnly[UPPER_BOUND]) );
	readAndSkipPast2( "STIstart_CD4", "lwr", inputFile );
	for (i = 0; i < ART_NUM_LINES; ++i)
		fscanf( inputFile, "%lf", &(stiInputs.firstInterruption[i].CD4BoundsOnly[LOWER_BOUND]) );
	// read in HVL bounds to begin STI
	readAndSkipPast2( "STIstart_HVL", "upp", inputFile );
	for (i = 0; i < ART_NUM_LINES; ++i)
		fscanf( inputFile, "%d", &(stiInputs.firstInterruption[i].HVLBoundsOnly[UPPER_BOUND]) );
	readAndSkipPast2( "STIstart_HVL", "lwr", inputFile );
	for (i = 0; i < ART_NUM_LINES; ++i)
		fscanf( inputFile, "%d", &(stiInputs.firstInterruption[i].HVLBoundsOnly[LOWER_BOUND]) );
	// read in CD4 & HVL bounds to begin STI
	readAndSkipPast2( "STIstart_CD4HVL", "CD4upp", inputFile );
	for (i = 0; i < ART_NUM_LINES; ++i)
		fscanf( inputFile, "%lf", &(stiInputs.firstInterruption[i].CD4BoundsWithHVL[UPPER_BOUND]) );
	readAndSkipPast2( "STIstart_CD4HVL", "CD4lwr", inputFile );
	for (i = 0; i < ART_NUM_LINES; ++i)
		fscanf( inputFile, "%lf", &(stiInputs.firstInterruption[i].CD4BoundsWithHVL[LOWER_BOUND]) );
	readAndSkipPast2( "STIstart_CD4HVL", "HVLupp", inputFile );
	for (i = 0; i < ART_NUM_LINES; ++i)
		fscanf( inputFile, "%d", &(stiInputs.firstInterruption[i].HVLBoundsWithCD4[UPPER_BOUND]) );
	readAndSkipPast2( "STIstart_CD4HVL", "HVLlwr", inputFile );
	for (i = 0; i < ART_NUM_LINES; ++i)
		fscanf( inputFile, "%d", &(stiInputs.firstInterruption[i].HVLBoundsWithCD4[LOWER_BOUND]) );
	// read in OI criteria to begin STI
	for (j = 0; j < OI_NUM; ++j) {
		readAndSkipPast2( "STIstart_OIs", OI_STRS[j], inputFile );
		for (i = 0; i < ART_NUM_LINES; ++i) {
			fscanf( inputFile, "%d", &tempBool);
			stiInputs.firstInterruption[i].OIHistory[j] = (bool) tempBool;
		}
	}
	readAndSkipPast2( "STIstart_OIs", "numOIs", inputFile );
	for (i = 0; i < ART_NUM_LINES; ++i)
		fscanf( inputFile, "%d", &(stiInputs.firstInterruption[i].numOIs) );
	// read in CD4 & OI criteria to begin STI
	readAndSkipPast2( "STIstart_CD4OI", "CD4upp", inputFile );
	for (i = 0; i < ART_NUM_LINES; ++i)
		fscanf( inputFile, "%lf", &(stiInputs.firstInterruption[i].CD4BoundsWithOIs[UPPER_BOUND]) );
	readAndSkipPast2( "STIstart_CD4OI", "CD4lwr", inputFile );
	for (i = 0; i < ART_NUM_LINES; ++i)
		fscanf( inputFile, "%lf", &(stiInputs.firstInterruption[i].CD4BoundsWithOIs[LOWER_BOUND]) );
	for (j = 0; j < OI_NUM; ++j) {
		readAndSkipPast2( "STIstart_CD4OI", OI_STRS[j], inputFile );
		for (i = 0; i < ART_NUM_LINES; ++i) {
			fscanf( inputFile, "%d", &tempBool);
			stiInputs.firstInterruption[i].OIHistoryWithCD4[j] = (bool) tempBool;
		}
	}
	// read in minimum mth # to beginSTI
	readAndSkipPast2( "STIstart", "minMthNum", inputFile );
	for (i = 0; i < ART_NUM_LINES; ++i)
		fscanf( inputFile, "%d", &(stiInputs.firstInterruption[i].minMonthNum) );
	readAndSkipPast2( "STIstart", "minMthNum_ARTinit", inputFile );
	for (i = 0; i < ART_NUM_LINES; ++i)
		fscanf( inputFile, "%d", &(stiInputs.firstInterruption[i].monthsSinceARTStart) );

	// read in STI ART restarting parameters
	readAndSkipPast2( "STI_restartART", "cd4upp", inputFile );
	for (i = 0; i < ART_NUM_LINES; ++i)
		fscanf( inputFile, "%lf", &(stiInputs.ARTRestartCD4Bounds[i][UPPER_BOUND]) );
	readAndSkipPast2( "STI_restartART", "cd4lwr", inputFile );
	for (i = 0; i < ART_NUM_LINES; ++i)
		fscanf( inputFile, "%lf", &(stiInputs.ARTRestartCD4Bounds[i][LOWER_BOUND]) );
	readAndSkipPast2( "STI_restartART", "hvlupp", inputFile );
	for (i = 0; i < ART_NUM_LINES; ++i)
		fscanf( inputFile, "%d", &(stiInputs.ARTRestartHVLBounds[i][UPPER_BOUND]) );
	readAndSkipPast2( "STI_restartART", "hvllwr", inputFile );
	for (i = 0; i < ART_NUM_LINES; ++i)
		fscanf( inputFile, "%d", &(stiInputs.ARTRestartHVLBounds[i][LOWER_BOUND]) );

	// read in STI ART successive interruption parameters
	readAndSkipPast2( "STI_restopART", "cd4upp", inputFile );
	for (i = 0; i < ART_NUM_LINES; ++i)
		fscanf( inputFile, "%lf", &(stiInputs.ARTRestopCD4Bounds[i][UPPER_BOUND]) );
	readAndSkipPast2( "STI_restopART", "cd4lwr", inputFile );
	for (i = 0; i < ART_NUM_LINES; ++i)
		fscanf( inputFile, "%lf", &(stiInputs.ARTRestopCD4Bounds[i][LOWER_BOUND]) );
	readAndSkipPast2( "STI_restopART", "hvlupp", inputFile );
	for (i = 0; i < ART_NUM_LINES; ++i)
		fscanf( inputFile, "%d", &(stiInputs.ARTRestopHVLBounds[i][UPPER_BOUND]) );
	readAndSkipPast2( "STI_restopART", "hvllwr", inputFile );
	for (i = 0; i < ART_NUM_LINES; ++i)
		fscanf( inputFile, "%d", &(stiInputs.ARTRestopHVLBounds[i][LOWER_BOUND]) );

	// read in STI endpoint parameters
	// read in CD4 bounds
	readAndSkipPast2( "STIendpt_CD4", "upp", inputFile );
	for (i = 0; i < ART_NUM_LINES; ++i)
		fscanf( inputFile, "%lf", &(stiInputs.endpoint[i].CD4BoundsOnly[UPPER_BOUND]) );
	readAndSkipPast2( "STIendpt_CD4", "lwr", inputFile );
	for (i = 0; i < ART_NUM_LINES; ++i)
		fscanf( inputFile, "%lf", &(stiInputs.endpoint[i].CD4BoundsOnly[LOWER_BOUND]) );
	// read in HVL bounds for STI endpoint
	readAndSkipPast2( "STIendpt_HVL", "upp", inputFile );
	for (i = 0; i < ART_NUM_LINES; ++i)
		fscanf( inputFile, "%d", &(stiInputs.endpoint[i].HVLBoundsOnly[UPPER_BOUND]) );
	readAndSkipPast2( "STIendpt_HVL", "lwr", inputFile );
	for (i = 0; i < ART_NUM_LINES; ++i)
		fscanf( inputFile, "%d", &(stiInputs.endpoint[i].HVLBoundsOnly[LOWER_BOUND]) );
	// read in CD4 & HVL bounds for STI endpoint
	readAndSkipPast2( "STIendpt_CD4HVL", "CD4upp", inputFile );
	for (i = 0; i < ART_NUM_LINES; ++i)
		fscanf( inputFile, "%lf", &(stiInputs.endpoint[i].CD4BoundsWithHVL[UPPER_BOUND]) );
	readAndSkipPast2( "STIendpt_CD4HVL", "CD4lwr", inputFile );
	for (i = 0; i < ART_NUM_LINES; ++i)
		fscanf( inputFile, "%lf", &(stiInputs.endpoint[i].CD4BoundsWithHVL[LOWER_BOUND]) );
	readAndSkipPast2( "STIendpt_CD4HVL", "HVLupp", inputFile );
	for (i = 0; i < ART_NUM_LINES; ++i)
		fscanf( inputFile, "%d", &(stiInputs.endpoint[i].HVLBoundsWithCD4[UPPER_BOUND]) );
	readAndSkipPast2( "STIendpt_CD4HVL", "HVLlwr", inputFile );
	for (i = 0; i < ART_NUM_LINES; ++i)
		fscanf( inputFile, "%d", &(stiInputs.endpoint[i].HVLBoundsWithCD4[LOWER_BOUND]) );
	// read in OI criteria for STI endpoint
	for (j = 0; j < OI_NUM; ++j) {
		readAndSkipPast2( "STIendpt_OIs", OI_STRS[j], inputFile );
		for (i = 0; i < ART_NUM_LINES; ++i) {
			fscanf( inputFile, "%d", &tempBool);
			stiInputs.endpoint[i].OIHistory[j] = (bool) tempBool;
		}
	}
	readAndSkipPast2( "STIendpt_OIs", "numOIs", inputFile );
	for (i = 0; i < ART_NUM_LINES; ++i)
		fscanf( inputFile, "%d", &(stiInputs.endpoint[i].numOIs) );
	// read in CD4 & OI criteria for STI endpoint
	readAndSkipPast2( "STIendpt_CD4OI", "CD4upp", inputFile );
	for (i = 0; i < ART_NUM_LINES; ++i)
		fscanf( inputFile, "%lf", &(stiInputs.endpoint[i].CD4BoundsWithOIs[UPPER_BOUND]) );
	readAndSkipPast2( "STIendpt_CD4OI", "CD4lwr", inputFile );
	for (i = 0; i < ART_NUM_LINES; ++i)
		fscanf( inputFile, "%lf", &(stiInputs.endpoint[i].CD4BoundsWithOIs[LOWER_BOUND]) );
	for (j = 0; j < OI_NUM; ++j) {
		readAndSkipPast2( "STIendpt_CD4OI", OI_STRS[j], inputFile );
		for (i = 0; i < ART_NUM_LINES; ++i) {
			fscanf( inputFile, "%d", &tempBool);
			stiInputs.endpoint[i].OIHistoryWithCD4[j] = (bool) tempBool;
		}
	}
	// read in minimum mth # for STI endpoint
	readAndSkipPast2( "STIendpt", "minMthNum", inputFile );
	for (i = 0; i < ART_NUM_LINES; ++i)
		fscanf( inputFile, "%d", &(stiInputs.endpoint[i].monthsSinceSTIStart) );
} /* end readSTIInputs */

/* readProphInputs reads data from the Prophs tab of the input sheet */
void SimContext::readProphInputs() {
	char scratch[256], buffer[256];
	int i, j, k, tempBool;

	for ( k = 0; k < OI_NUM; ++k) {
		for ( i = 0; i < PROPH_NUM; ++i ) {

			// read in OI proph id and name
			sprintf( scratch, "OI%d_PriProph%d", k + 1, i + 1 );
			readAndSkipPast( scratch, inputFile );
			readAndSkipPast( "Id", inputFile );
			int idNum;
			fscanf( inputFile, " %d", &idNum);



			// continue to next proph if this one is unspecified
			if (idNum == NOT_APPL) {
				prophsInputs[PROPH_PRIMARY][k][i] = NULL;

				continue;
			}
			// allocate a proph input structure
			prophsInputs[PROPH_PRIMARY][k][i] = new ProphInputs();

			// read in OI proph efficacy (for primary proph, primary OIs only in LDC model)
			readAndSkipPast( scratch, inputFile );
			readAndSkipPast( "EffPriOIs", inputFile );

			for ( j = 0; j < OI_NUM; ++j ){
				fscanf( inputFile, "%lf", &(prophsInputs[PROPH_PRIMARY][k][i]->primaryOIEfficacy[j]) );

			}
			// read in OI primary proph efficacy on secondary OIs
			readAndSkipPast( scratch, inputFile );
			readAndSkipPast( "EffSecOIs", inputFile );
			for ( j = 0; j < OI_NUM; ++j )
				fscanf( inputFile, "%lf", &(prophsInputs[PROPH_PRIMARY][k][i]->secondaryOIEfficacy[j]) );

			// read in proph resist prob, level of proph resistance, time of proph resistance,
			// cost factor of proph resistance, and mortality factor of proph resistance for the primary proph
			readAndSkipPast( scratch, inputFile );
			readAndSkipPast( "Resist", inputFile );
			fscanf( inputFile, "%lf", &(prophsInputs[PROPH_PRIMARY][k][i]->monthlyProbResistance) );
			fscanf( inputFile, "%lf", &(prophsInputs[PROPH_PRIMARY][k][i]->percentResistance) );
			fscanf( inputFile, "%d", &(prophsInputs[PROPH_PRIMARY][k][i]->timeOfResistance) );
			fscanf( inputFile, "%lf", &(prophsInputs[PROPH_PRIMARY][k][i]->costFactorResistance) );
			fscanf( inputFile, "%lf", &(prophsInputs[PROPH_PRIMARY][k][i]->mortalityFactorResistance) );

			// read in min & maj tox for proph
			readAndSkipPast( scratch, inputFile );
			readAndSkipPast( "Tox", inputFile );
			fscanf( inputFile, "%lf", &(prophsInputs[PROPH_PRIMARY][k][i]->probMinorToxicity) );
			fscanf( inputFile, "%lf", &(prophsInputs[PROPH_PRIMARY][k][i]->probMajorToxicity) );
			fscanf( inputFile, "%d", &(prophsInputs[PROPH_PRIMARY][k][i]->monthsToToxicity) );
			fscanf( inputFile, "%lf", &(prophsInputs[PROPH_PRIMARY][k][i]->probDeathMajorToxicity) );

			// read in costs and QOL for proph
			readAndSkipPast( scratch, inputFile );
			readAndSkipPast( "CostQOL", inputFile );
			fscanf( inputFile, "%lf", &(prophsInputs[PROPH_PRIMARY][k][i]->costMonthly) );
			fscanf( inputFile, "%lf", &(prophsInputs[PROPH_PRIMARY][k][i]->costMinorToxicity) );
			fscanf( inputFile, "%lf", &(prophsInputs[PROPH_PRIMARY][k][i]->QOLMinorToxicity) );
			fscanf( inputFile, "%lf", &(prophsInputs[PROPH_PRIMARY][k][i]->costMajorToxicity) );
			fscanf( inputFile, "%lf", &(prophsInputs[PROPH_PRIMARY][k][i]->QOLMajorToxicity) );

			// read in proph switching inputs
			readAndSkipPast(scratch, inputFile);
			readAndSkipPast("Switch", inputFile);
			fscanf( inputFile, "%d", &(prophsInputs[PROPH_PRIMARY][k][i]->monthsToSwitch) );
			fscanf( inputFile, "%d", &tempBool);
			prophsInputs[PROPH_PRIMARY][k][i]->switchOnMinorToxicity = (bool) tempBool;
			fscanf( inputFile, "%d", &tempBool);
			prophsInputs[PROPH_PRIMARY][k][i]->switchOnMajorToxicity = (bool) tempBool;
		}
	}

	for ( k = 0; k < OI_NUM; ++k) {
		for ( i = 0; i < PROPH_NUM; ++i ) {
			// read in OI proph id and name
			sprintf( scratch, "OI%d_SecProph%d", k + 1, i + 1 );
			readAndSkipPast( scratch, inputFile );
			readAndSkipPast( "Id", inputFile );
			int idNum;
			fscanf( inputFile, " %d", &idNum);
			// continue to next proph if this one is unspecified
			if (idNum == NOT_APPL) {
				prophsInputs[PROPH_SECONDARY][k][i] = NULL;
				continue;
			}
			// allocate a proph input structure
			prophsInputs[PROPH_SECONDARY][k][i] = new ProphInputs();

			// read in OI proph efficacy (for primary proph, primary OIs only in LDC model)
			readAndSkipPast( scratch, inputFile );
			readAndSkipPast( "EffPriOIs", inputFile );
			for ( j = 0; j < OI_NUM; ++j )
				fscanf( inputFile, "%lf", &(prophsInputs[PROPH_SECONDARY][k][i]->primaryOIEfficacy[j]) );

			// read in OI primary proph efficacy on secondary OIs
			readAndSkipPast( scratch, inputFile );
			readAndSkipPast( "EffSecOIs", inputFile );
			for ( j = 0; j < OI_NUM; ++j )
				fscanf( inputFile, "%lf", &(prophsInputs[PROPH_SECONDARY][k][i]->secondaryOIEfficacy[j]) );

			// read in proph resist prob, level of proph resistance, time of proph resistance,
			// cost factor of proph resistance, and mortality factor of proph resistance for the secondary proph
			readAndSkipPast( scratch, inputFile );
			readAndSkipPast( "Resist", inputFile );
			fscanf( inputFile, "%lf", &(prophsInputs[PROPH_SECONDARY][k][i]->monthlyProbResistance) );
			fscanf( inputFile, "%lf", &(prophsInputs[PROPH_SECONDARY][k][i]->percentResistance) );
			fscanf( inputFile, "%d", &(prophsInputs[PROPH_SECONDARY][k][i]->timeOfResistance) );
			fscanf( inputFile, "%lf", &(prophsInputs[PROPH_SECONDARY][k][i]->costFactorResistance) );
			fscanf( inputFile, "%lf", &(prophsInputs[PROPH_SECONDARY][k][i]->mortalityFactorResistance) );

			// read in min & maj tox for proph
			readAndSkipPast( scratch, inputFile );
			readAndSkipPast( "Tox", inputFile );
			fscanf( inputFile, "%lf", &(prophsInputs[PROPH_SECONDARY][k][i]->probMinorToxicity) );
			fscanf( inputFile, "%lf", &(prophsInputs[PROPH_SECONDARY][k][i]->probMajorToxicity) );
			fscanf( inputFile, "%d", &(prophsInputs[PROPH_SECONDARY][k][i]->monthsToToxicity) );
			fscanf( inputFile, "%lf", &(prophsInputs[PROPH_SECONDARY][k][i]->probDeathMajorToxicity) );

			// read in costs and QOL for proph
			readAndSkipPast( scratch, inputFile );
			readAndSkipPast( "CostQOL", inputFile );
			fscanf( inputFile, "%lf", &(prophsInputs[PROPH_SECONDARY][k][i]->costMonthly) );
			fscanf( inputFile, "%lf", &(prophsInputs[PROPH_SECONDARY][k][i]->costMinorToxicity) );
			fscanf( inputFile, "%lf", &(prophsInputs[PROPH_SECONDARY][k][i]->QOLMinorToxicity) );
			fscanf( inputFile, "%lf", &(prophsInputs[PROPH_SECONDARY][k][i]->costMajorToxicity) );
			fscanf( inputFile, "%lf", &(prophsInputs[PROPH_SECONDARY][k][i]->QOLMajorToxicity) );

			// read in proph switching inputs
			readAndSkipPast(scratch, inputFile);
			readAndSkipPast("Switch", inputFile);
			fscanf( inputFile, "%d", &(prophsInputs[PROPH_SECONDARY][k][i]->monthsToSwitch) );
			fscanf( inputFile, "%d", &tempBool);
			prophsInputs[PROPH_SECONDARY][k][i]->switchOnMinorToxicity = (bool) tempBool;
			fscanf( inputFile, "%d", &tempBool);
			prophsInputs[PROPH_SECONDARY][k][i]->switchOnMajorToxicity = (bool) tempBool;
		}
	}
} /* end readProphInputs */

/* readARTInputs reads data from the ARTs tab of the input sheet */
void SimContext::readARTInputs() {
	char tmpBuf[256], buffer[256];
	int i, j, k, tempBool, tempInt;
	double tempCost;
	FILE *file = inputFile;

	for (int artNum = 1; artNum <= ART_NUM_LINES; artNum++) {
		// read in regimen id num and name
		sprintf(tmpBuf, "ART%dId", artNum);
		readAndSkipPast( tmpBuf, file );
		int idNum;
		fscanf( file, " %d", &idNum );
		// skip to next regimen if this one is not specified
		if (idNum == NOT_APPL) {
			artInputs[artNum - 1] = NULL;
			continue;
		}
		// create new regimen input structure
		artInputs[artNum - 1] = new ARTInputs();
		ARTInputs &artInput = *(artInputs[artNum - 1]);

		// read in one-time startup cost
		sprintf(tmpBuf, "ART%dInitCost", artNum);
		readAndSkipPast( tmpBuf, file );
		fscanf( file, "%lf", &artInput.costInitial );
		// read in additional cost from the treatment tab and add to initial cost
		sprintf(tmpBuf, "ART%dInitCostAdd", artNum);
		readAndSkipPast( tmpBuf, file );
		fscanf( file, "%lf", &tempCost );
		artInput.costInitial += tempCost;
		// read in monthly cost
		sprintf(tmpBuf, "ART%dMthCost", artNum);
		readAndSkipPast( tmpBuf, file );
		fscanf( file, "%lf", &artInput.costMonthly );
		// read in additional cost from the treatment tab and add to monthly cost
		sprintf(tmpBuf, "ART%dMthCostAdd", artNum);
		readAndSkipPast( tmpBuf, file );
		fscanf( file, "%lf", &tempCost );
		artInput.costMonthly += tempCost;

		// read in efficacy time horizon
		sprintf(tmpBuf, "ART%dEffTimeHorizon", artNum);
		readAndSkipPast( tmpBuf, file );
		fscanf( file, "%d", &artInput.efficacyTimeHorizon );

		sprintf(tmpBuf, "ART%dResuppEffTimeHorizon", artNum);
		readAndSkipPast( tmpBuf, file );
		fscanf( file, "%d", &artInput.efficacyTimeHorizonResuppression );

		// read in mth by which all would fail
		sprintf(tmpBuf, "ART%dMthForceFail", artNum);
		readAndSkipPast( tmpBuf, file );
		fscanf( file, "%d", &artInput.forceFailAtMonth );

		// read in CD4 effect on ART
		sprintf(tmpBuf, "ART%dMthStageCD4Eff_Succ", artNum);
		readAndSkipPast( tmpBuf, file );
		fscanf( file, "%d %d", &(artInput.stageBoundsCD4ChangeOnSuppART[0]), &(artInput.stageBoundsCD4ChangeOnSuppART[1]));
		for (j = 0; j < CD4_RESPONSE_NUM_TYPES; j++) {
			sprintf(tmpBuf, "ART%dCD4EffSlope_Succ", artNum);
			readAndSkipPast2( tmpBuf, CD4_RESPONSE_STRS[j], file );
			fscanf( file, "%lf %lf %lf %lf %lf %lf",
				&(artInput.CD4ChangeOnSuppARTMean[j][0]), &(artInput.CD4ChangeOnSuppARTStdDev[j][0]),
				&(artInput.CD4ChangeOnSuppARTMean[j][1]), &(artInput.CD4ChangeOnSuppARTStdDev[j][1]),
				&(artInput.CD4ChangeOnSuppARTMean[j][2]), &(artInput.CD4ChangeOnSuppARTStdDev[j][2]));
		}
		sprintf(tmpBuf, "ART%dMthStageCD4Eff_Fail", artNum);
		readAndSkipPast( tmpBuf, file );
		fscanf( file, "%d", &(artInput.stageBoundCD4ChangeOnARTFail));
		for (j = 0; j < CD4_RESPONSE_NUM_TYPES; j++) {
			sprintf(tmpBuf, "ART%dCD4EffMult_Fail", artNum);
			readAndSkipPast2( tmpBuf, CD4_RESPONSE_STRS[j], file);
			fscanf( file, "%lf %lf",
				&(artInput.CD4MultiplierOnFailedART[j][0]),
				&(artInput.CD4MultiplierOnFailedART[j][1]));
		}
		sprintf(tmpBuf, "ART%dMthCD4SecStdDev", artNum);
		readAndSkipPast( tmpBuf, file );
		fscanf( file, "%lf", &artInput.secondaryCD4ChangeOnARTStdDev);

		// read in CD4 effect off ART
		sprintf(tmpBuf, "ART%dCD4EffOffART_Succ", artNum);
		readAndSkipPast( tmpBuf, file );
		fscanf( file, "%lf %lf", &(artInput.monthlyCD4MultiplierOffARTPreSetpoint[ART_EFF_SUCCESS]),
			&(artInput.monthlyCD4MultiplierOffARTPostSetpoint[ART_EFF_SUCCESS]) );
		sprintf(tmpBuf, "ART%dCD4EffOffART_Fail", artNum);
		readAndSkipPast( tmpBuf, file );
		fscanf( file, "%lf %lf", &(artInput.monthlyCD4MultiplierOffARTPreSetpoint[ART_EFF_FAILURE]),
			&(artInput.monthlyCD4MultiplierOffARTPostSetpoint[ART_EFF_FAILURE]) );

		// read in HVL change probability
		sprintf(tmpBuf, "ART%dHVLChgProb", artNum);
		readAndSkipPast( tmpBuf, file );
		readAndSkipPast( "Supp", file );
		fscanf( file, "%lf %d", &(artInput.monthlyProbHVLChange[ART_EFF_SUCCESS]), &(artInput.monthlyNumStrataHVLChange[ART_EFF_SUCCESS]) );
		readAndSkipPast( tmpBuf, file );
		readAndSkipPast( "Fail", file );
		fscanf( file, "%lf %d", &(artInput.monthlyProbHVLChange[ART_EFF_FAILURE]), &(artInput.monthlyNumStrataHVLChange[ART_EFF_FAILURE]) );

		//read in toxicity structure
		for (i = 0; i < ART_NUM_SUBREGIMENS; i++) {
			for (j = 0; j < ART_NUM_TOX_SEVERITY; j++) {
				for (k = 0; k < ART_NUM_TOX_PER_SEVERITY; k++) {
					sprintf(tmpBuf, "ART%dToxicity1.%d",artNum, i);
					readAndSkipPast( tmpBuf, file );
					//read in name of toxicity
					fscanf( file, "%32s", buffer);
					artInput.toxicity[i][j][k].toxicityName = buffer;
					//these parameters are shared by all toxicities
					int qolDur, costDur;
					fscanf( file, "%lf %lf %lf %lf %d %lf %d %d",
						&(artInput.toxicity[i][j][k].probToxicity),
						&(artInput.toxicity[i][j][k].timeToToxicityMean),
						&(artInput.toxicity[i][j][k].timeToToxicityStdDev),
						&(artInput.toxicity[i][j][k].QOLModifier),
						&(qolDur),
						&(artInput.toxicity[i][j][k].costAmount),
						&(costDur),
						&(artInput.toxicity[i][j][k].switchSubRegimenOnToxicity));
					artInput.toxicity[i][j][k].QOLDuration = (ART_TOX_DUR) qolDur;
					artInput.toxicity[i][j][k].costDuration = (ART_TOX_DUR) costDur;
					//depending in the severity if the toxicity, there might be extra parameters
					if (j == ART_TOX_CHRONIC) {
						int deathDur;
						fscanf( file, "%d %d %lf %d",
                            &(tempInt),
							&(artInput.toxicity[i][j][k].timeToChronicDeathImpact),
							&(artInput.toxicity[i][j][k].probDeathChronicToxicity),
							&(deathDur));
						if (tempInt != NOT_APPL)
                        	tempInt--;
                      	artInput.toxicity[i][j][k].switchARTRegimenOnToxicity = tempInt;
						artInput.toxicity[i][j][k].chronicDeathDuration = (ART_TOX_DUR) deathDur;
					}
					else if (j == ART_TOX_MAJOR) {
						fscanf( file, "%lf %lf",
							 &(artInput.toxicity[i][j][k].probAcuteDeathMajorToxicity),
							 &(artInput.toxicity[i][j][k].costAcuteDeathMajorToxicity));
					}
				}
			}
			sprintf(tmpBuf, "ART%dToxicity1.%d",artNum, i);
			readAndSkipPast( tmpBuf, file );
			readAndSkipPast("TimeToSwitch", file);
			fscanf( file, "%d",&(artInput.monthsToSwitchSubRegimen[i]));
		}

		//read regimen specific heterogeneity inputs
		sprintf(tmpBuf, "ART%dPropMthCostNonResponders", artNum);
		readAndSkipPast(tmpBuf, file);
		fscanf(file, "%lf", &(artInput.propMthCostNonResponders));

		sprintf(tmpBuf, "ART%dProbRestartRegimen", artNum);
		readAndSkipPast(tmpBuf, file);
		fscanf(file, "%lf %lf %lf", &(artInput.probRestartARTRegimenAfterFailure[RESP_TYPE_FULL]),&(artInput.probRestartARTRegimenAfterFailure[RESP_TYPE_PARTIAL]),&(artInput.probRestartARTRegimenAfterFailure[RESP_TYPE_NON]));

		sprintf(tmpBuf, "ART%dMaxResuppAttempts", artNum);
		readAndSkipPast(tmpBuf, file);
		fscanf(file, "%d", &(artInput.maxRestartAttempts));

		sprintf(tmpBuf, "ART%dHetPropRespRegCoeff", artNum);
		readAndSkipPast(tmpBuf, file);
		fscanf(file, "%lf %lf", &(artInput.propRespondARTRegimenLogitMean), &(artInput.propRespondARTRegimenLogitStdDev));
		sprintf(tmpBuf, "ART%dHetPropRespRegCoeffDistribution", artNum);
		readAndSkipPast(tmpBuf, file);
		fscanf(file, "%d", &(artInput.propRespondARTRegimenLogitDistribution));
		sprintf(tmpBuf, "ART%dHetPropRespRegCoeffUseDuration", artNum);
		readAndSkipPast(tmpBuf, file);
		fscanf(file, "%d", &tempBool);
		artInput.propRespondARTRegimenUseDuration = (bool) tempBool;
		sprintf(tmpBuf, "ART%dHetPropRespRegCoeffDuration", artNum);
		readAndSkipPast(tmpBuf, file);
		fscanf(file, "%lf %lf", &(artInput.propRespondARTRegimenDurationMean), &(artInput.propRespondARTRegimenDurationStdDev));

		sprintf(tmpBuf, "ART%dHetOutcomes", artNum);
		readAndSkipPast(tmpBuf, file);
		readAndSkipPast("Supp",file);
		fscanf(file, "%lf %lf %lf %lf %lf", &(artInput.responseTypeThresholds[HET_OUTCOME_SUPP][0]), &(artInput.responseTypeThresholds[HET_OUTCOME_SUPP][1]),&(artInput.responseTypeValues[HET_OUTCOME_SUPP][0]),&(artInput.responseTypeValues[HET_OUTCOME_SUPP][1]), &(artInput.responseTypeExponents[HET_OUTCOME_SUPP]));
		readAndSkipPast(tmpBuf, file);
		readAndSkipPast("LateFail",file);
		fscanf(file, "%lf %lf %lf %lf %lf", &(artInput.responseTypeThresholds[HET_OUTCOME_LATEFAIL][0]), &(artInput.responseTypeThresholds[HET_OUTCOME_LATEFAIL][1]),&(artInput.responseTypeValues[HET_OUTCOME_LATEFAIL][0]),&(artInput.responseTypeValues[HET_OUTCOME_LATEFAIL][1]), &(artInput.responseTypeExponents[HET_OUTCOME_LATEFAIL]));
		readAndSkipPast(tmpBuf, file);
		readAndSkipPast("ARTEffectOI",file);
		fscanf(file, "%lf %lf", &(artInput.responseTypeThresholds[HET_OUTCOME_ARTEFFECT_OI][0]), &(artInput.responseTypeThresholds[HET_OUTCOME_ARTEFFECT_OI][1]));
		readAndSkipPast(tmpBuf, file);
		readAndSkipPast("ARTEffectCHRMs",file);
		fscanf(file, "%lf %lf", &(artInput.responseTypeThresholds[HET_OUTCOME_ARTEFFECT_CHRMS][0]), &(artInput.responseTypeThresholds[HET_OUTCOME_ARTEFFECT_CHRMS][1]));
		readAndSkipPast(tmpBuf, file);
		readAndSkipPast("ARTEffectMort",file);
		fscanf(file, "%lf %lf", &(artInput.responseTypeThresholds[HET_OUTCOME_ARTEFFECT_MORT][0]), &(artInput.responseTypeThresholds[HET_OUTCOME_ARTEFFECT_MORT][1]));
		readAndSkipPast(tmpBuf, file);
		readAndSkipPast("Resist",file);
		fscanf(file, "%lf %lf", &(artInput.responseTypeThresholds[HET_OUTCOME_RESIST][0]), &(artInput.responseTypeThresholds[HET_OUTCOME_RESIST][1]));
		readAndSkipPast(tmpBuf, file);
		readAndSkipPast("Tox",file);
		fscanf(file, "%lf %lf", &(artInput.responseTypeThresholds[HET_OUTCOME_TOX][0]), &(artInput.responseTypeThresholds[HET_OUTCOME_TOX][1]));
		readAndSkipPast(tmpBuf, file);
		readAndSkipPast("Cost",file);
		fscanf(file, "%lf %lf", &(artInput.responseTypeThresholds[HET_OUTCOME_COST][0]), &(artInput.responseTypeThresholds[HET_OUTCOME_COST][1]));
		readAndSkipPast(tmpBuf, file);
		readAndSkipPast("RestartAfterFail",file);
		fscanf(file, "%lf %lf", &(artInput.responseTypeThresholds[HET_OUTCOME_RESTART][0]), &(artInput.responseTypeThresholds[HET_OUTCOME_RESTART][1]));
		readAndSkipPast(tmpBuf, file);
		readAndSkipPast("Resuppression",file);
		fscanf(file, "%lf %lf %lf %lf %lf", &(artInput.responseTypeThresholds[HET_OUTCOME_RESUPP][0]), &(artInput.responseTypeThresholds[HET_OUTCOME_RESUPP][1]),&(artInput.responseTypeValues[HET_OUTCOME_RESUPP][0]),&(artInput.responseTypeValues[HET_OUTCOME_RESUPP][1]), &(artInput.responseTypeExponents[HET_OUTCOME_RESUPP]));
        sprintf(tmpBuf, "ART%dARTEffectOnFail", artNum);
        readAndSkipPast(tmpBuf, file);
        fscanf(file, "%d", &tempBool);
        artInput.applyARTEffectOnFailed = (bool) tempBool;

	}
} /* end readARTInputs */

/* readNatHistInputs reads data from the NatHist tab of the input sheet */
void SimContext::readNatHistInputs() {
	int i, j;

	// read in HIV dth prob
	for ( j = 0; j < HIST_EXT_NUM; ++j ) {
		if (j == HIST_EXT_MILD){
			for ( i = CD4_NUM_STRATA - 1; i >= 0; --i )
				natHistInputs.HIVDeathProbOffART[j][i] = natHistInputs.HIVDeathProbOffART[HIST_EXT_N][i];
		}
		else{
			readAndSkipPast( "HIVDthProb_noART", inputFile );
			readAndSkipPast( HIST_OI_CATS_STRS[j], inputFile );
			for ( i = CD4_NUM_STRATA - 1; i >= 0; --i )
				fscanf( inputFile, "%lf", &(natHistInputs.HIVDeathProbOffART[j][i]) );
		}
	}
	readAndSkipPast("HIVDthProb_noART_Sevr_Duration", inputFile);
	for ( i = CD4_NUM_STRATA - 1; i >= 0; --i )
		fscanf(inputFile, "%lf", &(natHistInputs.severeOIHistEffectDuration[i]));
	for ( j = 0; j < HIST_EXT_NUM; ++j ) {
		if (j == HIST_EXT_MILD){
			for ( i = CD4_NUM_STRATA - 1; i >= 0; --i )
				natHistInputs.HIVDeathProbOnARTMult[j][i] = natHistInputs.HIVDeathProbOnARTMult[HIST_EXT_N][i];
		}
		else{
			readAndSkipPast( "HIVDthProb_onART_Mult", inputFile );
			readAndSkipPast( HIST_OI_CATS_STRS[j], inputFile );
			for ( i = CD4_NUM_STRATA - 1; i >= 0; --i )
				fscanf( inputFile, "%lf", &(natHistInputs.HIVDeathProbOnARTMult[j][i]) );
		}
	}

	// read in generic risk factor death probabilities
	readAndSkipPast( "GenRiskDthProb", inputFile);
	for( i = 0; i<RISK_FACT_NUM; ++i)
		fscanf( inputFile, "%lf", &(natHistInputs.probDeathGenericRisk[i]));

	// read in acute OI prob w/ no OI hist, not on ART
	for ( j = CD4_NUM_STRATA - 1; j >= 0; --j ) {
		readAndSkipPast( "OIProb_NoHist_noART", inputFile );
		readAndSkipPast( CD4_STRATA_STRS[j], inputFile );
		for ( i = 0; i < OI_NUM; ++i )
			fscanf( inputFile, "%lf", &(natHistInputs.monthlyOIProbOffART[j][i][HIST_N]) );
	}
	// read in acute OI prob w/ OI hist, not on ART
	for ( j = CD4_NUM_STRATA - 1; j >= 0; --j ) {
		readAndSkipPast( "OIProb_Hist_noART", inputFile );
		readAndSkipPast( CD4_STRATA_STRS[j], inputFile );
		for ( i = 0; i < OI_NUM; ++i )
			fscanf( inputFile, "%lf", &(natHistInputs.monthlyOIProbOffART[j][i][HIST_Y]) );
	}
	// read in acute OI prob on ART multipliers
	for ( j = CD4_NUM_STRATA - 1; j >= 0; --j ) {
		readAndSkipPast( "OIProb_onART_Mult", inputFile );
		readAndSkipPast( CD4_STRATA_STRS[j], inputFile );
		for ( i = 0; i < OI_NUM; ++i )
			fscanf( inputFile, "%lf", &(natHistInputs.monthlyOIProbOnARTMult[j][i]) );
	}
	
	// read in dth from acute OI prob w/ no OI hist - treated
	for ( j = CD4_NUM_STRATA - 1; j >= 0; --j ) {
		readAndSkipPast( "OIDthProb_NoHist_treated", inputFile );
		readAndSkipPast( CD4_STRATA_STRS[j], inputFile );
		for ( i = 0; i < OI_NUM; ++i )
			fscanf( inputFile, "%lf", &(natHistInputs.probDeathFromOITreated[j][i][HIST_N]) );
	}
	// read in dth from acute OI prob w/ OI hist - treated
	for ( j = CD4_NUM_STRATA - 1; j >= 0; --j ) {
		readAndSkipPast( "OIDthProb_Hist_treated", inputFile );
		readAndSkipPast( CD4_STRATA_STRS[j], inputFile );
		for ( i = 0; i < OI_NUM; ++i )
			fscanf( inputFile, "%lf", &(natHistInputs.probDeathFromOITreated[j][i][HIST_Y]) );
	}
	// read in dth from acute OI prob w/ no OI hist - untreated
	for ( j = CD4_NUM_STRATA - 1; j >= 0; --j ) {
		readAndSkipPast( "OIDthProb_NoHist_untreated", inputFile );
		readAndSkipPast( CD4_STRATA_STRS[j], inputFile );
		for ( i = 0; i < OI_NUM; ++i )
			fscanf( inputFile, "%lf", &(natHistInputs.probDeathFromOIUntreated[j][i][HIST_N]) );
	}
	// read in dth from acute OI prob w/ OI hist - untreated
	for ( j = CD4_NUM_STRATA - 1; j >= 0; --j ) {
		readAndSkipPast( "OIDthProb_Hist_untreated", inputFile );
		readAndSkipPast( CD4_STRATA_STRS[j], inputFile );
		for ( i = 0; i < OI_NUM; ++i )
			fscanf( inputFile, "%lf", &(natHistInputs.probDeathFromOIUntreated[j][i][HIST_Y]) );
	}
	
	// read in nat hist (Mellors) decl
	for ( j = CD4_NUM_STRATA - 1; j >= 0; --j ) {
		readAndSkipPast( "BslCD4Decl_Mean", inputFile );
		readAndSkipPast( CD4_STRATA_STRS[j], inputFile );
		for ( i = HVL_NUM_STRATA - 1; i >= HVL_VLO; --i )
			fscanf( inputFile, "%lf", &(natHistInputs.monthlyCD4DeclineMean[j][i]) );
		readAndSkipPast( "BslCD4Decl_SDev", inputFile );
		readAndSkipPast( CD4_STRATA_STRS[j], inputFile );
		for ( i = HVL_NUM_STRATA - 1; i >= HVL_VLO; --i )
			fscanf( inputFile, "%lf", &(natHistInputs.monthlyCD4DeclineStdDev[j][i]) );
	}

	readAndSkipPast( "BslCD4Decl_BtwSbjct", inputFile);
	//read in between subject cd4 decline.  This std dev is used to draw between subject cd4 decline for each patient once per run
	fscanf( inputFile, "%lf", &(natHistInputs.monthlyCD4DeclineBtwSubject) );

	// read in background dth prob
	readAndSkipPast( "BackgroundDthProb_Male", inputFile );
	for ( i = AGE_STARTING; i < AGE_YRS; ++i )
		fscanf( inputFile, "%lf", &(natHistInputs.monthlyBackgroundDeathProb[GENDER_MALE][i]) );
	readAndSkipPast( "BackgroundDthProb_Female", inputFile );
	for ( i = AGE_STARTING; i < AGE_YRS; ++i )
		fscanf( inputFile, "%lf", &(natHistInputs.monthlyBackgroundDeathProb[GENDER_FEMALE][i]) );
	// read in the background mortality modifier type
	readAndSkipPast( "BackgroundMortModifierType", inputFile) ;
	fscanf(inputFile, "%d", &(natHistInputs.backgroundMortModifierType));
	// read in background mortality modifier
    readAndSkipPast( "BackgroundMortModifier", inputFile) ;
    fscanf( inputFile, "%lf", &(natHistInputs.backgroundMortModifier) );
} /* end readNatHistInputs */

/* readCHRMsInputs reads data from the CHRMs tab of the input sheet */
void SimContext::readCHRMsInputs() {
	char scratch[256];
	int tempBool;

	// Read in CHRMs names
	readAndSkipPast("CHRMstrs", inputFile);
	for (int i = 0; i < CHRM_NUM; i++) {
		fscanf( inputFile, "%32s", CHRM_STRS[i] );
		strcpy(DTH_CAUSES_STRS[DTH_CHRM_1 + i], CHRM_STRS[i]);
	}

	//Output CHRMs output
	readAndSkipPast("ShowCHRMOutput", inputFile);
	fscanf(inputFile,"%d", &tempBool);
	chrmsInputs.showCHRMsOutput = (bool) tempBool;

	//Orphans input
	readAndSkipPast("EnableOrphans", inputFile);
	fscanf(inputFile,"%d", &tempBool);
	chrmsInputs.enableOrphans = (bool) tempBool;

	readAndSkipPast("ShowOrphansOutput", inputFile);
	fscanf(inputFile,"%d", &tempBool);
	chrmsInputs.showOrphansOutput = (bool) tempBool;

	//CHRMs Age Bounds
	for (int i = 0; i < CHRM_NUM; i++) {
		sprintf(scratch, "CHRMAgeCat%s", CHRM_STRS[i]);
		readAndSkipPast(scratch, inputFile);
		for (int l = 0; l < CHRM_AGE_CAT_NUM-1; l++)
			fscanf(inputFile, "%d", &(chrmsInputs.ageBounds[i][l]));
	}
	
	// CHRMs stage durations and std. deviations
	for (int i = 0; i < CHRM_TIME_PER_NUM-1; i++){
        for (int j = 0; j < CHRM_NUM; j++){
            sprintf(scratch, "Duration%dandSD%s", i, CHRM_STRS[j]);
            readAndSkipPast(scratch, inputFile);
            for (int k = 0; k < 2; k++){
                fscanf( inputFile, "%lf", &(chrmsInputs.durationCHRMSstage[i][j][k]));
            }
        }
	}

    // Square root transformation settings
	readAndSkipPast("CHRMDurationUseSqrtTrans", inputFile);
	fscanf(inputFile,"%d", &tempBool);
	chrmsInputs.enableCHRMSDurationSqrtTransform = (bool) tempBool;

	// Read in probability of prevalent CHRMs, modifiers, and months since start
	for (int i = 0; i < CHRM_NUM; i++) {
		sprintf(scratch, "ProbPrevCHRM_%s", CHRM_STRS[i]);
		readAndSkipPast2(scratch, "HIVneg", inputFile);
		for (int k = 0; k < GENDER_NUM; k++) {
			for (int l = 0; l < CHRM_AGE_CAT_NUM; l++) {
				fscanf(inputFile, "%lf", &(chrmsInputs.probPrevalentCHRMsHIVneg[i][k][l]));
			}
		}
		for (int j = CD4_NUM_STRATA - 1; j >= 0; j--) {
			readAndSkipPast2(scratch, CD4_STRATA_STRS[j], inputFile);
			for (int k = 0; k < GENDER_NUM; k++) {
				for (int l = 0; l < CHRM_AGE_CAT_NUM; l++) {
					fscanf(inputFile, "%lf", &(chrmsInputs.probPrevalentCHRMs[i][j][k][l]));
				}
			}
		}
	}
	for (int i = 0; i < CHRM_NUM; i++) {
		readAndSkipPast2("PrevCHRMRiskLogit", CHRM_STRS[i], inputFile);
		for (int j = 0; j < RISK_FACT_NUM; j++) {
			fscanf(inputFile, "%lf", &(chrmsInputs.probPrevalentCHRMsRiskFactorLogit[i][j]));
		}
	}
	for (int i = 0; i < CHRM_NUM; i++) {
		readAndSkipPast2("PrevCHRMNumMonths", CHRM_STRS[i], inputFile);
		fscanf(inputFile, "%lf %lf", &(chrmsInputs.prevalentCHRMsMonthsSinceStartMean[i]),
				&(chrmsInputs.prevalentCHRMsMonthsSinceStartStdDev[i]));
	}

	for (int i = 0; i < CHRM_NUM; i++) {
		readAndSkipPast2("PrevCHRMNumMonthsOrphans", CHRM_STRS[i], inputFile);
		for (int j = 0; j < CHRM_ORPHANS_AGE_CAT_NUM; j++)
			fscanf(inputFile, "%d", &(chrmsInputs.prevalentCHRMsMonthsSinceStartOrphans[i][j]));
	}

	// Read in probability of incident CHRMs and modifiers
	readAndSkipPast("MinMthsSincePrevCHRMSOrphans", inputFile);
	fscanf(inputFile,"%d", &(chrmsInputs.incidentCHRMsMonthsSincePreviousOrphans));

	for (int i = 0; i < CHRM_NUM; i++) {
		sprintf(scratch, "ProbIncidCHRM_%s", CHRM_STRS[i]);
		readAndSkipPast2(scratch, "HIVneg", inputFile);
		for (int k = 0; k < GENDER_NUM; k++) {
			for (int l = 0; l < CHRM_AGE_CAT_NUM; l++) {
				fscanf(inputFile, "%lf", &(chrmsInputs.probIncidentCHRMsHIVneg[i][k][l]));
			}
		}
		for (int j = CD4_NUM_STRATA - 1; j >= 0; j--) {
			readAndSkipPast2(scratch, CD4_STRATA_STRS[j], inputFile);
			for (int k = 0; k < GENDER_NUM; k++) {
				for (int l = 0; l < CHRM_AGE_CAT_NUM; l++) {
					fscanf(inputFile, "%lf", &(chrmsInputs.probIncidentCHRMs[i][j][k][l]));
				}
			}
		}
	}
	for (int i = 0; i < CHRM_NUM; i++) {
		readAndSkipPast2("IncidCHRMOnARTMult", CHRM_STRS[i], inputFile);
		for (int j = CD4_NUM_STRATA - 1; j >= 0; j--) {
			fscanf(inputFile, "%lf", &(chrmsInputs.probIncidentCHRMsOnARTMult[i][j]));
		}
	}
	for (int i = 0; i < CHRM_NUM; i++) {
		readAndSkipPast2("IncidCHRMRiskLogit", CHRM_STRS[i], inputFile);
		for (int j = 0; j < RISK_FACT_NUM; j++) {
			fscanf(inputFile, "%lf", &(chrmsInputs.probIncidentCHRMsRiskFactorLogit[i][j]));
		}
	}
	for (int i = 0; i < CHRM_NUM; i++) {
		readAndSkipPast2("IncidCHRMHistoryLogit", CHRM_STRS[i], inputFile);
		for (int j = 0; j < CHRM_NUM; j++) {
			fscanf(inputFile, "%lf", &(chrmsInputs.probIncidentCHRMsPriorHistoryLogit[i][j]));
		}
	}

	// Read in probability of CHRMs death for each stage
	for (int i = 0; i < CHRM_NUM; i++) {
		for (int j = 0; j < CHRM_TIME_PER_NUM; j++) {
			sprintf(scratch, "ProbDeathCHRM_%s_T%d", CHRM_STRS[i], j + 1);
			readAndSkipPast2(scratch, "HIVneg", inputFile);
			for (int l = 0; l < GENDER_NUM; l++) {
				for (int m = 0; m < CHRM_AGE_CAT_NUM; m++) {
					fscanf(inputFile, "%lf", &(chrmsInputs.probDeathCHRMsHIVneg[i][j][l][m]));
				}
			}
			for (int k = CD4_NUM_STRATA - 1; k >= 0; k--) {
				readAndSkipPast2(scratch, CD4_STRATA_STRS[k], inputFile);
				for (int l = 0; l < GENDER_NUM; l++) {
					for (int m = 0; m < CHRM_AGE_CAT_NUM; m++) {
						fscanf(inputFile, "%lf", &(chrmsInputs.probDeathCHRMs[i][j][k][l][m]));
					}
				}
			}
		}
	}

	// Read in cost of CHRMs for each stage
	for (int i = 0; i < CHRM_NUM; i++) {
		for (int j = 0; j < CHRM_TIME_PER_NUM; j++) {
			sprintf(scratch, "CostCHRM_%s", CHRM_STRS[i]);
			readAndSkipPast(scratch, inputFile);
			sprintf(scratch, "T%d", j + 1);
			readAndSkipPast(scratch, inputFile);
			for (int k = 0; k < GENDER_NUM; k++) {
				for (int l = 0; l < CHRM_AGE_CAT_NUM; l++) {
					fscanf(inputFile, "%lf", &(chrmsInputs.costCHRMs[i][j][k][l]));
				}
			}
		}
		sprintf(scratch, "CostDeathCHRM_%s", CHRM_STRS[i]);
		readAndSkipPast(scratch, inputFile);
		fscanf(inputFile, "%lf", &(chrmsInputs.costDeathCHRMs[i]));
	}

	// Read in QOL of CHRMs for each stage
	for (int i = 0; i < CHRM_NUM; i++) {
		for (int j = 0; j < CHRM_TIME_PER_NUM; j++) {
			sprintf(scratch, "QOLCHRM_%s", CHRM_STRS[i]);
			readAndSkipPast(scratch, inputFile);
			sprintf(scratch, "T%d", j + 1);
			readAndSkipPast(scratch, inputFile);
			for (int k = 0; k < GENDER_NUM; k++) {
				for (int l = 0; l < CHRM_AGE_CAT_NUM; l++) {
					fscanf(inputFile, "%lf", &(chrmsInputs.QOLModCHRMs[i][j][k][l]));
				}
			}
		}	
		sprintf(scratch, "QOLModDeathCHRM_%s", CHRM_STRS[i]);
		readAndSkipPast(scratch, inputFile);
		fscanf(inputFile, "%lf", &(chrmsInputs.QOLModDeathCHRMs[i]));
	}

	// Read in QOL modifiers for multiple CHRMs
	readAndSkipPast("QOLModMultipleCHRMs",inputFile);
	for (int i = 0; i < CHRM_NUM-1; i++) {
		fscanf(inputFile, "%lf", &(chrmsInputs.QOLModMultipleCHRMs[i]));
	}
} /* end readCHRMsInputs */

/* readCostInputs reads data from the Cost tab of the input sheet */
void SimContext::readCostInputs() {
	char tmpBuf[256];
	int i, j, k;

	// read in cost age category bounds
	readAndSkipPast( "CostAgeBounds", inputFile );
	readAndSkipPast( "EndYr", inputFile );
	for (i = 0; i < COST_AGE_CAT_NUM - 1; ++i) {
		fscanf( inputFile, "%d", &(costInputs.costAgeBounds[i]));
	}

	for (int t=1; t <= COST_AGE_CAT_NUM; t++){
	// read in acute OI costs
		for ( i = 0; i < OI_NUM; ++i ) {
			sprintf(tmpBuf, "AgeCat%dCostAcuteOI_noART_treated", t);
			readAndSkipPast( tmpBuf, inputFile );
			readAndSkipPast( OI_STRS[i], inputFile );
			for (j = 0; j < COST_NUM_TYPES; j++) {
				fscanf(inputFile, "%lf", &(costInputs.acuteOICostTreated[t-1][ART_OFF_STATE][i][j]) );
			}
		}
		for ( i = 0; i < OI_NUM; ++i ) {
			sprintf(tmpBuf, "AgeCat%dCostAcuteOI_noART_untreated", t);
			readAndSkipPast( tmpBuf, inputFile );
			readAndSkipPast( OI_STRS[i], inputFile );
			for (j = 0; j < COST_NUM_TYPES; j++) {
				fscanf(inputFile, "%lf", &(costInputs.acuteOICostUntreated[t-1][ART_OFF_STATE][i][j]) );
			}
		}
		for ( i = 0; i < OI_NUM; ++i ) {
			sprintf(tmpBuf, "AgeCat%dCostAcuteOI_onART_treated", t);
			readAndSkipPast( tmpBuf, inputFile );
			readAndSkipPast( OI_STRS[i], inputFile );
			for (j = 0; j < COST_NUM_TYPES; j++) {
				fscanf(inputFile, "%lf", &(costInputs.acuteOICostTreated[t-1][ART_ON_STATE][i][j]) );
			}
		}
		for ( i = 0; i < OI_NUM; ++i ) {
			sprintf(tmpBuf, "AgeCat%dCostAcuteOI_onART_untreated", t);
			readAndSkipPast( tmpBuf, inputFile );
			readAndSkipPast( OI_STRS[i], inputFile );
			for (j = 0; j < COST_NUM_TYPES; j++) {
				fscanf(inputFile, "%lf", &(costInputs.acuteOICostUntreated[t-1][ART_ON_STATE][i][j]) );
			}
		}
		// read in CD4 / HVL test costs
		sprintf(tmpBuf, "AgeCat%dCostCD4Test", t);
		readAndSkipPast( tmpBuf, inputFile );
		for (i = 0; i < COST_NUM_TYPES; i++) {
			fscanf(inputFile, "%lf", &(costInputs.CD4TestCost[t-1][i]) );
		}
		sprintf(tmpBuf, "AgeCat%dCostHVLTest", t);
		readAndSkipPast( tmpBuf, inputFile );
		for (i = 0; i < COST_NUM_TYPES; i++) {
			fscanf(inputFile, "%lf", &(costInputs.HVLTestCost[t-1][i]) );
		}
		// read in death from OI costs
		for ( i = 0; i < DTH_NUM_CAUSES_BASIC; ++i ) {
			sprintf(tmpBuf, "AgeCat%dCostDth_noART_treated", t);
			readAndSkipPast( tmpBuf, inputFile );
			readAndSkipPast( DTH_CAUSES_STRS[i], inputFile);
			for (j = 0; j < COST_NUM_TYPES; j++) {
				fscanf(inputFile, "%lf", &(costInputs.deathCostTreated[t-1][ART_OFF_STATE][i][j]) );
			}
		}
		for ( i = 0; i < DTH_NUM_CAUSES_BASIC; ++i ) {
			sprintf(tmpBuf, "AgeCat%dCostDth_noART_untreated", t);
			readAndSkipPast( tmpBuf, inputFile );
			readAndSkipPast( DTH_CAUSES_STRS[i], inputFile);
			for (j = 0; j < COST_NUM_TYPES; j++) {
				fscanf(inputFile, "%lf", &(costInputs.deathCostUntreated[t-1][ART_OFF_STATE][i][j]) );
			}
		}
		for ( i = 0; i < DTH_NUM_CAUSES_BASIC; ++i ) {
			sprintf(tmpBuf, "AgeCat%dCostDth_onART_treated", t);
			readAndSkipPast( tmpBuf, inputFile );
			readAndSkipPast( DTH_CAUSES_STRS[i], inputFile);
			for (j = 0; j < COST_NUM_TYPES; j++) {
				fscanf(inputFile, "%lf", &(costInputs.deathCostTreated[t-1][ART_ON_STATE][i][j]) );
			}
		}
		for ( i = 0; i < DTH_NUM_CAUSES_BASIC; ++i ) {
			sprintf(tmpBuf, "AgeCat%dCostDth_onART_untreated", t);
			readAndSkipPast( tmpBuf, inputFile );
			readAndSkipPast( DTH_CAUSES_STRS[i], inputFile);
			for (j = 0; j < COST_NUM_TYPES; j++) {
				fscanf(inputFile, "%lf", &(costInputs.deathCostUntreated[t-1][ART_ON_STATE][i][j]) );
			}
		}
	}
	
	// read in general medicine costs
	readAndSkipPast("CostGenMed_dmed", inputFile);
	for (i = 0; i < GENDER_NUM; i++) {
		for (j = 0; j < COST_AGE_CAT_NUM; j++) {
			fscanf(inputFile, "%lf", &(costInputs.generalMedicineCost[i][j][COST_DIR_MED]));
		}
	}
	readAndSkipPast("CostGenMed_nmed", inputFile);
	for (i = 0; i < GENDER_NUM; i++) {
		for (j = 0; j < COST_AGE_CAT_NUM; j++) {
			fscanf(inputFile, "%lf", &(costInputs.generalMedicineCost[i][j][COST_DIR_NONMED]));
		}
	}
	readAndSkipPast("CostGenMed_time", inputFile);
	for (i = 0; i < GENDER_NUM; i++) {
		for (j = 0; j < COST_AGE_CAT_NUM; j++) {
			fscanf(inputFile, "%lf", &(costInputs.generalMedicineCost[i][j][COST_TIME]));
		}
	}
	readAndSkipPast("CostGenMed_indr", inputFile);
	for (i = 0; i < GENDER_NUM; i++) {
		for (j = 0; j < COST_AGE_CAT_NUM; j++) {
			fscanf(inputFile, "%lf", &(costInputs.generalMedicineCost[i][j][COST_INDIR]));
		}
	}
	// read in routine care costs for HIV positive, not on ART
	for (i = CD4_NUM_STRATA - 1; i >= 0; i--) {
		readAndSkipPast2("CostRoutine_HIVpos_noART_dmed", CD4_STRATA_STRS[i], inputFile);
		for (j = 0; j < GENDER_NUM; j++) {
			for (k = 0; k < COST_AGE_CAT_NUM; k++) {
				fscanf(inputFile, "%lf", &(costInputs.routineCareCostHIVPositive[ART_OFF_STATE][i][j][k][COST_DIR_MED]));
			}
		}
		readAndSkipPast2("CostRoutine_HIVpos_noART_nmed", CD4_STRATA_STRS[i], inputFile);
		for (j = 0; j < GENDER_NUM; j++) {
			for (k = 0; k < COST_AGE_CAT_NUM; k++) {
				fscanf(inputFile, "%lf", &(costInputs.routineCareCostHIVPositive[ART_OFF_STATE][i][j][k][COST_DIR_NONMED]));
			}
		}
		readAndSkipPast2("CostRoutine_HIVpos_noART_time", CD4_STRATA_STRS[i], inputFile);
		for (j = 0; j < GENDER_NUM; j++) {
			for (k = 0; k < COST_AGE_CAT_NUM; k++) {
				fscanf(inputFile, "%lf", &(costInputs.routineCareCostHIVPositive[ART_OFF_STATE][i][j][k][COST_TIME]));
			}
		}
		readAndSkipPast2("CostRoutine_HIVpos_noART_indr", CD4_STRATA_STRS[i], inputFile);
		for (j = 0; j < GENDER_NUM; j++) {
			for (k = 0; k < COST_AGE_CAT_NUM; k++) {
				fscanf(inputFile, "%lf", &(costInputs.routineCareCostHIVPositive[ART_OFF_STATE][i][j][k][COST_INDIR]));
			}
		}
	}
	// read in routine care costs for HIV positive, on ART
	for (i = CD4_NUM_STRATA - 1; i >= 0; i--) {
		readAndSkipPast2("CostRoutine_HIVpos_onART_dmed", CD4_STRATA_STRS[i], inputFile);
		for (j = 0; j < GENDER_NUM; j++) {
			for (k = 0; k < COST_AGE_CAT_NUM; k++) {
				fscanf(inputFile, "%lf", &(costInputs.routineCareCostHIVPositive[ART_ON_STATE][i][j][k][COST_DIR_MED]));
			}
		}
		readAndSkipPast2("CostRoutine_HIVpos_onART_nmed", CD4_STRATA_STRS[i], inputFile);
		for (j = 0; j < GENDER_NUM; j++) {
			for (k = 0; k < COST_AGE_CAT_NUM; k++) {
				fscanf(inputFile, "%lf", &(costInputs.routineCareCostHIVPositive[ART_ON_STATE][i][j][k][COST_DIR_NONMED]));
			}
		}
		readAndSkipPast2("CostRoutine_HIVpos_onART_time", CD4_STRATA_STRS[i], inputFile);
		for (j = 0; j < GENDER_NUM; j++) {
			for (k = 0; k < COST_AGE_CAT_NUM; k++) {
				fscanf(inputFile, "%lf", &(costInputs.routineCareCostHIVPositive[ART_ON_STATE][i][j][k][COST_TIME]));
			}
		}
		readAndSkipPast2("CostRoutine_HIVpos_onART_indr", CD4_STRATA_STRS[i], inputFile);
		for (j = 0; j < GENDER_NUM; j++) {
			for (k = 0; k < COST_AGE_CAT_NUM; k++) {
				fscanf(inputFile, "%lf", &(costInputs.routineCareCostHIVPositive[ART_ON_STATE][i][j][k][COST_INDIR]));
			}
		}
	}

	//Routine care costs hiv neg and undetected pos
	readAndSkipPast("CostNeg_dmed", inputFile);
	for (i = 0; i < GENDER_NUM; i++) {
		for (j = 0; j < COST_AGE_CAT_NUM; j++) {
			fscanf(inputFile, "%lf", &(costInputs.routineCareCostHIVNegative[i][j][COST_DIR_MED]));
		}
	}
	readAndSkipPast("CostNeg_nmed", inputFile);
	for (i = 0; i < GENDER_NUM; i++) {
		for (j = 0; j < COST_AGE_CAT_NUM; j++) {
			fscanf(inputFile, "%lf", &(costInputs.routineCareCostHIVNegative[i][j][COST_DIR_NONMED]));
		}
	}
	readAndSkipPast("CostNeg_time", inputFile);
	for (i = 0; i < GENDER_NUM; i++) {
		for (j = 0; j < COST_AGE_CAT_NUM; j++) {
			fscanf(inputFile, "%lf", &(costInputs.routineCareCostHIVNegative[i][j][COST_TIME]));
		}
	}
	readAndSkipPast("CostNeg_indr", inputFile);
	for (i = 0; i < GENDER_NUM; i++) {
		for (j = 0; j < COST_AGE_CAT_NUM; j++) {
			fscanf(inputFile, "%lf", &(costInputs.routineCareCostHIVNegative[i][j][COST_INDIR]));
		}
	}
	readAndSkipPast("CostNegStopAge", inputFile);
	fscanf(inputFile, "%d", &(costInputs.routineCareCostHIVNegativeStopAge));

	readAndSkipPast("CostUndet_dmed", inputFile);
	for (i = 0; i < GENDER_NUM; i++) {
		for (j = 0; j < COST_AGE_CAT_NUM; j++) {
			fscanf(inputFile, "%lf", &(costInputs.routineCareCostHIVPositiveUndetected[i][j][COST_DIR_MED]));
		}
	}
	readAndSkipPast("CostUndet_nmed", inputFile);
	for (i = 0; i < GENDER_NUM; i++) {
		for (j = 0; j < COST_AGE_CAT_NUM; j++) {
			fscanf(inputFile, "%lf", &(costInputs.routineCareCostHIVPositiveUndetected[i][j][COST_DIR_NONMED]));
		}
	}
	readAndSkipPast("CostUndet_time", inputFile);
	for (i = 0; i < GENDER_NUM; i++) {
		for (j = 0; j < COST_AGE_CAT_NUM; j++) {
			fscanf(inputFile, "%lf", &(costInputs.routineCareCostHIVPositiveUndetected[i][j][COST_TIME]));
		}
	}
	readAndSkipPast("CostUndet_indr", inputFile);
	for (i = 0; i < GENDER_NUM; i++) {
		for (j = 0; j < COST_AGE_CAT_NUM; j++) {
			fscanf(inputFile, "%lf", &(costInputs.routineCareCostHIVPositiveUndetected[i][j][COST_INDIR]));
		}
	}
	readAndSkipPast("CostUndetStopAge", inputFile);
	fscanf(inputFile, "%d", &(costInputs.routineCareCostHIVPositiveUndetectedStopAge));

	// read in contact/clinic vist costs
	for (int t=1; t <= COST_AGE_CAT_NUM; t++){
		for ( i = 0; i < GENDER_NUM; ++i) {
			for ( j = CD4_NUM_STRATA - 1; j >= 0; j-- ) {
				sprintf(tmpBuf, "AgeCat%dCostVisit_%s_routine", t, GENDER_STRS[i]);
				readAndSkipPast2( tmpBuf, CD4_STRATA_STRS[j], inputFile );
				for (k = 0; k < COST_NUM_TYPES; k++) {
					fscanf(inputFile, "%lf", &(costInputs.clinicVisitCostRoutine[t-1][i][j][k]) );
				}
			}
		}
	}	
} /* end readCostInputs */

/* readTBInputs reads data from the TB tab of the input sheet */
void SimContext::readTBInputs() {
	char tmpBuf[256], tmpBuf2[256];
	int i, j, k, tempBool, tempInt;
	FILE *file = inputFile;

	// read in enable tb toggle
	readAndSkipPast("EnableTB", inputFile);
	fscanf( file, "%d", &tempBool);
	tbInputs.enableTB = (bool) tempBool;

	readAndSkipPast("TBClinicIntegrated", inputFile);
	fscanf( file, "%d", &tempBool);
	tbInputs.isIntegrated = (bool) tempBool;

	// read in TB distribution at entry
	readAndSkipPast2( "ProbTB_Entry", "HIV_Neg", file );
	for (j = 0; j < TB_NUM_STATES; j++)
		fscanf( file, "%lf", &(tbInputs.distributionTBStateAtEntryHIVNeg[j]));

	for (i = CD4_NUM_STRATA - 1; i >= 0; --i) {
		readAndSkipPast2( "ProbTB_Entry", CD4_STRATA_STRS[i], file );
		for (j = 0; j < TB_NUM_STATES; j++)
			fscanf( file, "%lf", &(tbInputs.distributionTBStateAtEntryHIVPos[i][j]));
	}

	//Read in tb strain at entry
	readAndSkipPast( "DistTB_Entry_Strain", file );
	for (i = 0; i < TB_NUM_STRAINS; ++i)
		fscanf( file, "%lf", &(tbInputs.distributionTBStrainAtEntry[i]));

	readAndSkipPast( "MthsSinceInitTBTreatStop_Entry", file );
	fscanf( file, "%lf %lf",  &(tbInputs.monthsSinceInitTreatStopMean),  &(tbInputs.monthsSinceInitTreatStopStdDev));

	//Read in tracker variables
	readAndSkipPast2( "ProbSputum_Entry", "HIV_Neg", file );
	for (j = 0; j < TB_NUM_STATES; j++)
		fscanf( file, "%lf", &(tbInputs.distributionTBTrackerAtEntryHIVNeg[TB_TRACKER_SPUTUM_HI][j]));

	for (i = CD4_NUM_STRATA - 1; i >= 0; --i) {
		readAndSkipPast2( "ProbSputum_Entry", CD4_STRATA_STRS[i], file );
		for (j = 0; j < TB_NUM_STATES; j++)
			fscanf( file, "%lf", &(tbInputs.distributionTBTrackerAtEntryHIVPos[i][TB_TRACKER_SPUTUM_HI][j]));
	}

	readAndSkipPast2( "ProbImmune_Entry", "HIV_Neg", file );
	for (j = 0; j < TB_NUM_STATES; j++)
		fscanf( file, "%lf", &(tbInputs.distributionTBTrackerAtEntryHIVNeg[TB_TRACKER_IMMUNE_REACTIVE][j]));

	for (i = CD4_NUM_STRATA - 1; i >= 0; --i) {
		readAndSkipPast2( "ProbImmune_Entry", CD4_STRATA_STRS[i], file );
		for (j = 0; j < TB_NUM_STATES; j++)
			fscanf( file, "%lf", &(tbInputs.distributionTBTrackerAtEntryHIVPos[i][TB_TRACKER_IMMUNE_REACTIVE][j]));
	}

	readAndSkipPast2( "ProbSymptoms_Entry", "HIV_Neg", file );
	for (j = 0; j < TB_NUM_STATES; j++)
		fscanf( file, "%lf", &(tbInputs.distributionTBTrackerAtEntryHIVNeg[TB_TRACKER_SYMPTOMS][j]));

	for (i = CD4_NUM_STRATA - 1; i >= 0; --i) {
		readAndSkipPast2( "ProbSymptoms_Entry", CD4_STRATA_STRS[i], file );
		for (j = 0; j < TB_NUM_STATES; j++)
			fscanf( file, "%lf", &(tbInputs.distributionTBTrackerAtEntryHIVPos[i][TB_TRACKER_SYMPTOMS][j]));
	}

	// nat hist
	//Prob infection or reinfection
	readAndSkipPast2( "ProbMthTBIncid", "HIV_Neg", file );
	for (j = 0; j < TB_INFECT_NUM_AGE_CAT; j++)
		fscanf( file, "%lf", &(tbInputs.probInfectionHIVNeg[j]));
	for (i = CD4_NUM_STRATA - 1; i >= 0; --i) {
		readAndSkipPast2( "ProbMthTBIncid", CD4_STRATA_STRS[i], file );
		for (j = 0; j < TB_INFECT_NUM_AGE_CAT; j++)
			fscanf( file, "%lf", &(tbInputs.probInfectionHIVPos[i][j]));
	}

	readAndSkipPast( "TBInfectionMultiplier", file );
	for (j = 0; j < TB_NUM_STATES; j++)
		fscanf( file, "%lf", &(tbInputs.infectionMultiplier[j]));

	//prob immune reactive on infection
	readAndSkipPast( "ProbImmune_Infection", file );
	fscanf( file, "%lf", &(tbInputs.probImmuneReactiveOnInfectionHIVNeg));
	for (i = CD4_NUM_STRATA - 1; i >= 0; --i) {
		fscanf( file, "%lf", &(tbInputs.probImmuneReactiveOnInfectionHIVPos[i]));
	}

	//Nat Hist Activation
	readAndSkipPast( "TBActivationMthThreshold", file );
	fscanf( file, "%d", &(tbInputs.probActivateMthThreshold));

	readAndSkipPast( "TBActivationProbActivate1", file );
	fscanf( file, "%lf", &(tbInputs.probActivateHIVNeg[0]));
	for (i = CD4_NUM_STRATA - 1; i >= 0; --i) {
		fscanf( file, "%lf", &(tbInputs.probActivateHIVPos[0][i]));
	}

	readAndSkipPast( "TBActivationProbActivate2", file );
	fscanf( file, "%lf", &(tbInputs.probActivateHIVNeg[1]));
	for (i = CD4_NUM_STRATA - 1; i >= 0; --i) {
		fscanf( file, "%lf", &(tbInputs.probActivateHIVPos[1][i]));
	}

	readAndSkipPast( "TBActivationPropPulm", file );
	fscanf( file, "%lf", &(tbInputs.probPulmonaryOnActivationHIVNeg));
	for (i = CD4_NUM_STRATA - 1; i >= 0; --i) {
		fscanf( file, "%lf", &(tbInputs.probPulmonaryOnActivationHIVPos[i]));
	}

	readAndSkipPast( "ProbSputumHiOnActivation", file );
	fscanf( file, "%lf", &(tbInputs.probSputumHiOnActivationPulmHIVNeg));
	for (i = CD4_NUM_STRATA - 1; i >= 0; --i) {
		fscanf( file, "%lf", &(tbInputs.probSputumHiOnActivationPulmHIVPos[i]));
	}


	//Nat Hist Relapse
	readAndSkipPast( "TBIncidenceRelapse", file );
	fscanf( file, "%lf %lf %d %d", &(tbInputs.probRelapseTtoARateMultiplier), &(tbInputs.probRelapseTtoAExponent), &(tbInputs.probRelapseTtoAThreshold),&(tbInputs.probRelapseEffHorizon));

	readAndSkipPast( "TBRelapseFCD4", file );
	for (i = CD4_NUM_STRATA - 1; i >= 0; --i) {
		fscanf( file, "%lf", &(tbInputs.probRelapseTtoAFCD4[i]));
	}
	readAndSkipPast( "TBTreatDefaultRelapseMult", file);
	fscanf( file, "%lf", &(tbInputs.relapseRateMultTBTreatDefault));

	readAndSkipPast( "TBRelapsePropPulm", file );
	fscanf( file, "%lf", &(tbInputs.probPulmonaryOnRelapseHIVNeg));
	for (i = CD4_NUM_STRATA - 1; i >= 0; --i) {
		fscanf( file, "%lf", &(tbInputs.probPulmonaryOnRelapseHIVPos[i]));
	}

	readAndSkipPast( "ProbSputumHiOnRelapse", file );
	fscanf( file, "%lf", &(tbInputs.probSputumHiOnRelapsePulmHIVNeg));
	for (i = CD4_NUM_STRATA - 1; i >= 0; --i) {
		fscanf( file, "%lf", &(tbInputs.probSputumHiOnRelapsePulmHIVPos[i]));
	}

	readAndSkipPast( "TBRelapseMthUnfavorableOutcome", file );
	fscanf( file, "%d", &(tbInputs.monthRelapseUnfavorableOutcome));

	// read in TB Sypmtoms monthly incidence
	readAndSkipPast2( "TBSymptomsIncidence", "HIV_Neg", file );
	for (j = 0; j < TB_NUM_STATES; j++)
		fscanf( file, "%lf", &(tbInputs.probTBSymptomsMonthHIVNeg[j]));

	for (i = CD4_NUM_STRATA - 1; i >= 0; --i) {
		readAndSkipPast2( "TBSymptomsIncidence", CD4_STRATA_STRS[i], file );
		for (j = 0; j < TB_NUM_STATES; j++)
			fscanf( file, "%lf", &(tbInputs.probTBSymptomsMonthHIVPos[i][j]));
	}

	// read in TB Mortality for active
	readAndSkipPast2( "ActiveTBMortality", "HIV_Neg", file );
	fscanf( file, "%lf %lf", &(tbInputs.probDeathActivePulmHIVNeg),&(tbInputs.probDeathActiveExtraPulmHIVNeg) );

	for (i = CD4_NUM_STRATA - 1; i >= 0; --i) {
		readAndSkipPast2( "ActiveTBMortality", CD4_STRATA_STRS[i], file );
		fscanf( file, "%lf %lf", &(tbInputs.probDeathActivePulmHIVPos[i]), &(tbInputs.probDeathActiveExtraPulmHIVPos[i]));
	}

	// read in mortality multipliers for treatment success and failure
	readAndSkipPast( "ActiveTBMortMultTx", file );
	fscanf( file, "%lf %lf", &(tbInputs.mortMultTreatmentSuccess),&(tbInputs.mortMultTreatmentFailure));
	
	// read in natural history multipliers by calendar month
	readAndSkipPast( "NatHistMultType", file );
	fscanf( file, "%d", &tempInt);
	tbInputs.natHistMultType = (TB_MULT_TYPE) tempInt;
	
	readAndSkipPast( "NatHistMultTimeBounds", file );
	fscanf( file, "%d %d", &(tbInputs.natHistMultTimeBounds[0]), &(tbInputs.natHistMultTimeBounds[1]));

	readAndSkipPast( "NatHistMultTime", file );
	fscanf( file, "%lf %lf %lf", &(tbInputs.natHistMultTime[0]), &(tbInputs.natHistMultTime[1]),&(tbInputs.natHistMultTime[2]));
	
	// self cure inputs
	readAndSkipPast( "TBSelfCureEnable", file );
	fscanf( file, "%d", &tempBool);
	tbInputs.enableSelfCure = (bool) tempBool;

	readAndSkipPast( "TBMonthOfSelfCure", file );
	fscanf( file, "%d", &(tbInputs.selfCureTime));

	// prophylaxis policy for TB
	readAndSkipPast( "TBProphOrder", file );
	for(i = 0; i < TB_NUM_PROPHS; i++)
		fscanf( file, "%d", &(tbInputs.prophOrder[i]));

	readAndSkipPast( "TBProphDuration", file );
	for(i = 0; i < TB_NUM_PROPHS; i++)
		fscanf( file, "%d", &(tbInputs.prophDuration[i]));
	readAndSkipPast( "TBProphMaxRestarts", file );
	for(i = 0; i < TB_NUM_PROPHS; i++)
		fscanf( file, "%d", &(tbInputs.maxRestarts[i]));

	readAndSkipPast( "TBProphStartKnownPos", file );
	fscanf( file, "%d", &tempBool);
	tbInputs.startProphUseOrEvaluationKnownPos = (bool) tempBool;
	fscanf( file, "%d", &tempBool);
	tbInputs.startProphAllKnownPos = (bool) tempBool;
	fscanf( file, "%lf %lf", &(tbInputs.startProphObservedCD4Bounds[UPPER_BOUND]),
			&(tbInputs.startProphObservedCD4Bounds[LOWER_BOUND]));
	fscanf( file, "%d", &(tbInputs.startProphARTStatusKnownPos));
	fscanf( file, "%d", &(tbInputs.startProphHistTBDiagKnownPos));
	fscanf( file, "%d", &(tbInputs.startProphHistTreatmentKnownPos));
	fscanf( file, "%d", &(tbInputs.startProphImmuneReactiveKnownPos));

	readAndSkipPast( "TBProphStartNotKnownPos", file );
	fscanf( file, "%d", &tempBool);
	tbInputs.startProphUseOrEvaluationNotKnownPos = (bool) tempBool;
	fscanf( file, "%d", &tempBool);
	tbInputs.startProphAllNotKnownPos = (bool) tempBool;
	fscanf( file, "%d", &(tbInputs.startProphHistTBDiagNotKnownPos));
	fscanf( file, "%d", &(tbInputs.startProphHistTreatmentNotKnownPos));
	fscanf( file, "%d", &(tbInputs.startProphImmuneReactiveNotKnownPos));

	readAndSkipPast( "TBProphStartPropToReceiveUponQual", file);
	fscanf(file, "%lf %lf %lf", &(tbInputs.probReceiveProphNotKnownPos), &(tbInputs.probReceiveProphKnownPosOffART),&(tbInputs.probReceiveProphOnART));
	readAndSkipPast( "TBProphStartLagToStart", file);
	fscanf(file, "%lf %lf", &(tbInputs.monthsLagToStartProphMean), &(tbInputs.monthsLagToStartProphStdDev));
	readAndSkipPast( "TBProphStopMthDropoutProb", file);
	fscanf(file, "%lf", &(tbInputs.probDropoffProph));

	readAndSkipPast( "TBProphStopKnownPos", file );
	fscanf( file, "%d", &tempBool);
	tbInputs.stopProphUseOrEvaluationKnownPos = (bool) tempBool;
	fscanf( file, "%lf %lf", &(tbInputs.stopProphObservedCD4Bounds[UPPER_BOUND]),
			&(tbInputs.stopProphObservedCD4Bounds[LOWER_BOUND]));
	fscanf( file, "%d", &(tbInputs.stopProphNumMonthsKnownPos));
	fscanf( file, "%d", &tempBool);
	tbInputs.stopProphAfterTBDiagKnownPos = (bool) tempBool;
	fscanf( file, "%d", &tempBool);
	tbInputs.stopProphMajorToxKnownPos = (bool) tempBool;

	readAndSkipPast( "TBProphStopNotKnownPos", file );
	fscanf( file, "%d", &tempBool);
	tbInputs.stopProphUseOrEvaluationNotKnownPos = (bool) tempBool;
	fscanf( file, "%d", &(tbInputs.stopProphNumMonthsNotKnownPos));
	fscanf( file, "%d", &tempBool);
	tbInputs.stopProphAfterTBDiagNotKnownPos = (bool) tempBool;
	fscanf( file, "%d", &tempBool);
	tbInputs.stopProphMajorToxNotKnownPos = (bool) tempBool;

	readAndSkipPast( "TBProphMoveToNextAfterTox",file);
	fscanf( file, "%d", &tempBool);
	tbInputs.moveToNextProphAfterTox = (bool) tempBool;

	//prophylaxis efficacy and cost for TB
	for (int prophNum = 0; prophNum < TB_NUM_PROPHS; ++prophNum) {
		TBInputs::TBProph &tbProph = tbInputs.tbProphInputs[prophNum];

		sprintf(tmpBuf, "OnTBProph%dEffInfect", prophNum);
		readAndSkipPast( tmpBuf, file );
		fscanf( file, "%lf", &(tbProph.efficacyInfectionHIVNeg[0]));

		for (j = CD4_NUM_STRATA - 1; j >= 0; --j){
			fscanf( file, "%lf", &(tbProph.efficacyInfectionHIVPos[j][0]));
		}
		sprintf(tmpBuf, "PostTBProph%dEffInfect", prophNum);
		readAndSkipPast( tmpBuf, file );
		fscanf( file, "%lf", &(tbProph.efficacyInfectionHIVNeg[1]));

		for (j = CD4_NUM_STRATA - 1; j >= 0; --j){
			fscanf( file, "%lf", &(tbProph.efficacyInfectionHIVPos[j][1]));
		}
		fscanf( file, "%d", &(tbProph.monthsOfEfficacyInfection));
		fscanf( file, "%d", &(tbProph.decayPeriodInfection));

		sprintf(tmpBuf, "OnTBProph%dEffActivate", prophNum);
		readAndSkipPast2( tmpBuf,"DS", file );
		fscanf( file, "%lf", &(tbProph.efficacyActivationHIVNeg[TB_STRAIN_DS][0]));
		for (j = CD4_NUM_STRATA - 1; j >= 0; --j)
			fscanf( file, "%lf", &(tbProph.efficacyActivationHIVPos[TB_STRAIN_DS][j][0]));

		sprintf(tmpBuf, "OnTBProph%dEffActivate", prophNum);
		readAndSkipPast2( tmpBuf,"MDR", file );
		fscanf( file, "%lf", &(tbProph.efficacyActivationHIVNeg[TB_STRAIN_MDR][0]));
		for (j = CD4_NUM_STRATA - 1; j >= 0; --j)
			fscanf( file, "%lf", &(tbProph.efficacyActivationHIVPos[TB_STRAIN_MDR][j][0]));

		sprintf(tmpBuf, "OnTBProph%dEffActivate", prophNum);
		readAndSkipPast2( tmpBuf,"XDR", file );
		fscanf( file, "%lf", &(tbProph.efficacyActivationHIVNeg[TB_STRAIN_XDR][0]));
		for (j = CD4_NUM_STRATA - 1; j >= 0; --j)
			fscanf( file, "%lf", &(tbProph.efficacyActivationHIVPos[TB_STRAIN_XDR][j][0]));

		sprintf(tmpBuf, "PostTBProph%dEffActivate", prophNum);
		readAndSkipPast2( tmpBuf,"DS", file );
		fscanf( file, "%lf", &(tbProph.efficacyActivationHIVNeg[TB_STRAIN_DS][1]));
		for (j = CD4_NUM_STRATA - 1; j >= 0; --j)
			fscanf( file, "%lf", &(tbProph.efficacyActivationHIVPos[TB_STRAIN_DS][j][1]));
		fscanf( file, "%d", &(tbProph.monthsOfEfficacyActivation[TB_STRAIN_DS]));
		fscanf( file, "%d", &(tbProph.decayPeriodActivation[TB_STRAIN_DS]));

		sprintf(tmpBuf, "PostTBProph%dEffActivate", prophNum);
		readAndSkipPast2( tmpBuf,"MDR", file );
		fscanf( file, "%lf", &(tbProph.efficacyActivationHIVNeg[TB_STRAIN_MDR][1]));
		for (j = CD4_NUM_STRATA - 1; j >= 0; --j)
			fscanf( file, "%lf", &(tbProph.efficacyActivationHIVPos[TB_STRAIN_MDR][j][1]));
		fscanf( file, "%d", &(tbProph.monthsOfEfficacyActivation[TB_STRAIN_MDR]));
		fscanf( file, "%d", &(tbProph.decayPeriodActivation[TB_STRAIN_MDR]));

		sprintf(tmpBuf, "PostTBProph%dEffActivate", prophNum);
		readAndSkipPast2( tmpBuf,"XDR", file );
		fscanf( file, "%lf", &(tbProph.efficacyActivationHIVNeg[TB_STRAIN_XDR][1]));
		for (j = CD4_NUM_STRATA - 1; j >= 0; --j)
			fscanf( file, "%lf", &(tbProph.efficacyActivationHIVPos[TB_STRAIN_XDR][j][1]));
		fscanf( file, "%d", &(tbProph.monthsOfEfficacyActivation[TB_STRAIN_XDR]));
		fscanf( file, "%d", &(tbProph.decayPeriodActivation[TB_STRAIN_XDR]));
		
		sprintf(tmpBuf, "OnTBProph%dEffReinfect", prophNum);
		readAndSkipPast2( tmpBuf,"DS", file );
		fscanf( file, "%lf", &(tbProph.efficacyReinfectionHIVNeg[TB_STRAIN_DS][0]));
		for (j = CD4_NUM_STRATA - 1; j >= 0; --j)
			fscanf( file, "%lf", &(tbProph.efficacyReinfectionHIVPos[TB_STRAIN_DS][j][0]));
		
		sprintf(tmpBuf, "OnTBProph%dEffReinfect", prophNum);
		readAndSkipPast2( tmpBuf,"MDR", file );
		fscanf( file, "%lf", &(tbProph.efficacyReinfectionHIVNeg[TB_STRAIN_MDR][0]));
		for (j = CD4_NUM_STRATA - 1; j >= 0; --j)
			fscanf( file, "%lf", &(tbProph.efficacyReinfectionHIVPos[TB_STRAIN_MDR][j][0]));
		
		sprintf(tmpBuf, "OnTBProph%dEffReinfect", prophNum);
		readAndSkipPast2( tmpBuf,"XDR", file );
		fscanf( file, "%lf", &(tbProph.efficacyReinfectionHIVNeg[TB_STRAIN_XDR][0]));
		for (j = CD4_NUM_STRATA - 1; j >= 0; --j)
			fscanf( file, "%lf", &(tbProph.efficacyReinfectionHIVPos[TB_STRAIN_XDR][j][0]));
		
		sprintf(tmpBuf, "PostTBProph%dEffReinfect", prophNum);
		readAndSkipPast2( tmpBuf,"DS", file );
		fscanf( file, "%lf", &(tbProph.efficacyReinfectionHIVNeg[TB_STRAIN_DS][1]));
		for (j = CD4_NUM_STRATA - 1; j >= 0; --j)
			fscanf( file, "%lf", &(tbProph.efficacyReinfectionHIVPos[TB_STRAIN_DS][j][1]));
		fscanf( file, "%d", &(tbProph.monthsOfEfficacyReinfection[TB_STRAIN_DS]));
		fscanf( file, "%d", &(tbProph.decayPeriodReinfection[TB_STRAIN_DS]));

		sprintf(tmpBuf, "PostTBProph%dEffReinfect", prophNum);
		readAndSkipPast2( tmpBuf,"MDR", file );
		fscanf( file, "%lf", &(tbProph.efficacyReinfectionHIVNeg[TB_STRAIN_MDR][1]));
		for (j = CD4_NUM_STRATA - 1; j >= 0; --j)
			fscanf( file, "%lf", &(tbProph.efficacyReinfectionHIVPos[TB_STRAIN_MDR][j][1]));
		fscanf( file, "%d", &(tbProph.monthsOfEfficacyReinfection[TB_STRAIN_MDR]));
		fscanf( file, "%d", &(tbProph.decayPeriodReinfection[TB_STRAIN_MDR]));

		sprintf(tmpBuf, "PostTBProph%dEffReinfect", prophNum);
		readAndSkipPast2( tmpBuf,"XDR", file );
		fscanf( file, "%lf", &(tbProph.efficacyReinfectionHIVNeg[TB_STRAIN_XDR][1]));
		for (j = CD4_NUM_STRATA - 1; j >= 0; --j)
			fscanf( file, "%lf", &(tbProph.efficacyReinfectionHIVPos[TB_STRAIN_XDR][j][1]));
		fscanf( file, "%d", &(tbProph.monthsOfEfficacyReinfection[TB_STRAIN_XDR]));
		fscanf( file, "%d", &(tbProph.decayPeriodReinfection[TB_STRAIN_XDR]));

		sprintf(tmpBuf, "TBProph%dCostQOL", prophNum);
		readAndSkipPast( tmpBuf, file );
		fscanf( file, "%lf %lf %lf %lf %lf", &(tbProph.costMonthly),
			&(tbProph.costMinorToxicity),
			&(tbProph.QOLModifierMinorToxicity),
			&(tbProph.costMajorToxicity),
			&(tbProph.QOLModifierMajorToxicity));

		sprintf(tmpBuf, "TBProph%dToxicity", prophNum);
		readAndSkipPast2( tmpBuf, "Minor", file );
		fscanf( file, "%lf %lf %lf ", &(tbProph.probMinorToxicityHIVNeg), &(tbProph.probMinorToxicityOffART), &(tbProph.probMinorToxicityOnART));
		
		sprintf(tmpBuf, "TBProph%dToxicity", prophNum);
		readAndSkipPast2( tmpBuf, "Major", file );
		fscanf( file, "%lf %lf %lf %lf", &(tbProph.probMajorToxicityHIVNeg), &(tbProph.probMajorToxicityOffART), &(tbProph.probMajorToxicityOnART),
			&(tbProph.probDeathMajorToxicity));

		sprintf(tmpBuf, "TBProph%dProbResist", prophNum);
		readAndSkipPast( tmpBuf, file );
		fscanf( file, "%lf", &(tbProph.probResistanceInActiveStates) );
	}

	//TB LTFU
	readAndSkipPast("UseTBLTFU", inputFile);
	fscanf( file, "%d", &tempBool);
	tbInputs.useTBLTFU = (bool) tempBool;

	readAndSkipPast( "MthsToLongTermEffects", file );
	fscanf( file, "%d", &(tbInputs.monthsToLongTermEffectsLTFU));

	readAndSkipPast( "TBMaxMthsLTFU", file );
	fscanf( file, "%d", &(tbInputs.maxMonthsLTFU));

	readAndSkipPast( "TBProbLTFU_Stage1", file );
	for (j = 0; j < TB_NUM_STATES; j++)
		fscanf( file, "%lf", &(tbInputs.probLTFU[0][j]));
	readAndSkipPast( "TBProbLTFU_Stage2", file );
	for (j = 0; j < TB_NUM_STATES; j++)
		fscanf( file, "%lf", &(tbInputs.probLTFU[1][j]));

	readAndSkipPast( "TBProbRTCHIVNeg", file );
	for (j = 0; j < TB_NUM_STATES; j++)
		fscanf( file, "%lf", &(tbInputs.probRTCHIVNeg[j]));

	readAndSkipPast( "TBProbRTCHIVPos", file );
	for (j = 0; j < TB_NUM_STATES; j++)
		fscanf( file, "%lf", &(tbInputs.probRTCHIVPos[j]));

	readAndSkipPast( "TBProphStartWhileHIVLTFU", file );
	fscanf( file, "%d", &tempBool);
	tbInputs.allowTBProphStartWhileHIVLTFU = (bool) tempBool;

	readAndSkipPast( "TBProphStopWhileHIVLTFUProb", file );
	fscanf( file, "%lf", &(tbInputs.probStopTBProphAtHIVLTFU));
	
	readAndSkipPast( "TBRTCRestartReg", file );
	for (j = 0; j < TB_RTC_TIME_CAT_NUM; j++)
		fscanf( file, "%lf", &(tbInputs.rtcProbRestart[j]));

	readAndSkipPast( "TBRTCResumeReg", file );
	for (j = 0; j < TB_RTC_TIME_CAT_NUM; j++)
		fscanf( file, "%lf", &(tbInputs.rtcProbResume[j]));

	readAndSkipPast( "TBRTCRetest", file );
	for (j = 0; j < TB_RTC_TIME_CAT_NUM; j++)
		fscanf( file, "%lf", &(tbInputs.rtcProbRetest[j]));

	readAndSkipPast( "TBRTCNextReg", file );
	for (j = 0; j < TB_RTC_TIME_CAT_NUM; j++)
		fscanf( file, "%lf", &(tbInputs.rtcProbNext[j]));

	//TB Costs
	readAndSkipPast( "CostsTBUntreated", file );
	for (i = 0; i < COST_NUM_TYPES; i++) {
		fscanf( file, "%lf", &(tbInputs.untreatedCosts[i]));
	}

	readAndSkipPast2( "CostsTBTreated", "Visit", file );
	for (i = 0; i < COST_NUM_TYPES; i++) {
		fscanf( file, "%lf", &(tbInputs.treatedCostsVisit[i]));
	}
	fscanf( file, "%d", &(tbInputs.frequencyVisitCosts));

	readAndSkipPast2( "CostsTBTreated", "Medication", file );
	for (i = 0; i < COST_NUM_TYPES; i++) {
		fscanf( file, "%lf", &(tbInputs.treatedCostsMed[i]));
	}
	fscanf( file, "%d", &(tbInputs.frequencyMedCosts));

	readAndSkipPast2( "CostsTBDeath", "Adult", file );
	for (i = 0; i < COST_NUM_TYPES; i++) {
		fscanf( file, "%lf", &(tbInputs.costTBDeath[i]));
	}
	for (i = 1; i <=PEDS_COST_AGE_CAT_NUM; i++){
		// read in acute OI costs
		sprintf(tmpBuf, "Peds%dCostsTBDeath", i);
		readAndSkipPast( tmpBuf, inputFile );
		for (j = 0; j < COST_NUM_TYPES; j++) {
			fscanf(inputFile, "%lf", &(tbInputs.costTBDeathPeds[i-1][j]) );
		}
	}
	readAndSkipPast("QOLActiveTB", file);
	fscanf(file, "%lf", &(tbInputs.QOLModActiveTB));
	readAndSkipPast("QOLDeathActiveTB", file);
	fscanf(file, "%lf", &(tbInputs.QOLModDeathActiveTB));

	//TB Diagnostics
	readAndSkipPast("EnableTBDiagnostics", inputFile);
	fscanf( file, "%d", &tempBool );
	tbInputs.enableTBDiagnostics = (bool) tempBool;

	readAndSkipPast("AllowMultipleTestsSameMonth", inputFile);
	fscanf( file, "%d", &tempBool );
	tbInputs.allowMultipleTests = (bool) tempBool;

	//Init Policy
	readAndSkipPast( "TBDiagInitPolicyAndOr", file );
	fscanf( file, "%d", &tempBool );
	tbInputs.TBDiagnosticsInitPoliciesUseOrEvaluation = (bool) tempBool;

	readAndSkipPast( "TBDiagInitPolicy", file );
	for (i = 0; i < TB_DIAG_INIT_POLICY_NUM; i++){
		fscanf( file, "%d", &tempBool );
		tbInputs.TBDiagnosticsInitPolicies[i] = (bool) tempBool;
	}

	readAndSkipPast( "TBDiagInitPolicySymptomsProb", file );
	fscanf( file, "%lf", &(tbInputs.TBDiagnosticsInitSymptomsProb) );

	readAndSkipPast( "TBDiagInitPolicyCD4Bounds", file );
	fscanf( file, "%lf %lf", &(tbInputs.TBDiagnosticsInitCD4Bounds[0]),&(tbInputs.TBDiagnosticsInitCD4Bounds[1]) );
	readAndSkipPast( "TBDiagInitPolicyCalendarMth", file );
	fscanf( file, "%d", &(tbInputs.TBDiagnosticsInitMonth) );


	readAndSkipPast( "TBDiagInitPolicyMthIntvlProb", file );
	fscanf( file, "%lf", &(tbInputs.TBDiagnosticsInitIntervalProb) );
	readAndSkipPast( "TBDiagInitPolicyMthIntvlBounds", file );
	for (i = 0; i < TB_DIAG_INIT_POLICY_INTV_NUM-1; i++)
		fscanf( file, "%d", &(tbInputs.TBDiagnosticsInitIntervalBounds[i]) );

	readAndSkipPast( "TBDiagInitPolicyMthIntvl", file );
	for (i = 0; i < TB_DIAG_INIT_POLICY_INTV_NUM; i++)
		fscanf( file, "%d", &(tbInputs.TBDiagnosticsInitInterval[i]) );
	readAndSkipPast( "TBDiagInitMinMthsPostTreatment", file );
	fscanf( file, "%d", &(tbInputs.TBDiagnosticsInitMinMthsPostTreat) );

	//Diagnostics Test order
	readAndSkipPast( "TBDiagTestOrderNeverTreat", file );
	for (i = 0; i < TB_DIAG_TEST_ORDER_NUM; i++)
		fscanf( file, "%d", &(tbInputs.TBDiagnosticsTestOrder[0][i]));
	readAndSkipPast( "TBDiagTestOrderNeverTreatDST", file );
	for (i = 0; i < TB_DIAG_TEST_ORDER_NUM; i++){
		fscanf( file, "%d", &tempBool);
		tbInputs.TBDiagnosticsTestOrderDST[0][i] = (bool) tempBool;
	}

	readAndSkipPast( "TBDiagTestOrderEverTreat", file );
	for (i = 0; i < TB_DIAG_TEST_ORDER_NUM; i++)
		fscanf( file, "%d", &(tbInputs.TBDiagnosticsTestOrder[1][i]));
	readAndSkipPast( "TBDiagTestOrderEverTreatDST", file );
	for (i = 0; i < TB_DIAG_TEST_ORDER_NUM; i++){
		fscanf( file, "%d", &tempBool);
		tbInputs.TBDiagnosticsTestOrderDST[1][i] = (bool) tempBool;
	}

	readAndSkipPast2( "TBDiagStartInTreat", "HIVNeg", file );
	for (i = 0; i < TB_NUM_STATES; i++)
		fscanf( file, "%lf", &(tbInputs.TBDiagnosticsInitInTreatmentHIVNeg[i]));
	
	readAndSkipPast2( "TBDiagStartInTreat", "HIVPos", file );
	for (i = 0; i < TB_NUM_STATES; i++)
		fscanf( file, "%lf", &(tbInputs.TBDiagnosticsInitInTreatmentHIVPos[i]));

	//Test Sequence Matrix
	readAndSkipPast2( "TBDiagSeq", "2Tests", file );
	for ( i = 0; i < TB_DIAG_STATUS_NUM; i++){
		fscanf( file, "%d", &tempBool);
		tbInputs.TBDiagnosticSequenceMatrix2Tests[i] = (bool) tempBool;
	}

	readAndSkipPast2( "TBDiagSeq", "3Tests1Pos", file );
	for ( i = 0; i < TB_DIAG_STATUS_NUM; i++){
		fscanf( file, "%d", &tempBool);
		tbInputs.TBDiagnosticSequenceMatrix3Tests[i][TB_DIAG_STATUS_POS] = (bool) tempBool;
	}
	readAndSkipPast2( "TBDiagSeq", "3Tests1Neg", file );
	for ( i = 0; i < TB_DIAG_STATUS_NUM; i++){
		fscanf( file, "%d", &tempBool);
		tbInputs.TBDiagnosticSequenceMatrix3Tests[i][TB_DIAG_STATUS_NEG] = (bool) tempBool;
	}

	readAndSkipPast2( "TBDiagSeq", "4Tests2Pos1Pos", file );
	for ( i = 0; i < TB_DIAG_STATUS_NUM; i++){
		fscanf( file, "%d", &tempBool);
		tbInputs.TBDiagnosticSequenceMatrix4Tests[i][TB_DIAG_STATUS_POS][TB_DIAG_STATUS_POS] = (bool) tempBool;
	}
	readAndSkipPast2( "TBDiagSeq", "4Tests2Pos1Neg", file );
	for ( i = 0; i < TB_DIAG_STATUS_NUM; i++){
		fscanf( file, "%d", &tempBool);
		tbInputs.TBDiagnosticSequenceMatrix4Tests[i][TB_DIAG_STATUS_NEG][TB_DIAG_STATUS_POS] = (bool) tempBool;
	}
	readAndSkipPast2( "TBDiagSeq", "4Tests2Neg1Pos", file );
	for ( i = 0; i < TB_DIAG_STATUS_NUM; i++){
		fscanf( file, "%d", &tempBool);
		tbInputs.TBDiagnosticSequenceMatrix4Tests[i][TB_DIAG_STATUS_POS][TB_DIAG_STATUS_NEG] = (bool) tempBool;
	}
	readAndSkipPast2( "TBDiagSeq", "4Tests2Neg1Neg", file );
	for ( i = 0; i < TB_DIAG_STATUS_NUM; i++){
		fscanf( file, "%d", &tempBool);
		tbInputs.TBDiagnosticSequenceMatrix4Tests[i][TB_DIAG_STATUS_NEG][TB_DIAG_STATUS_NEG] = (bool) tempBool;
	}

	//Result Interpretation matrix
	readAndSkipPast( "TBDiagAllowIncomplete", file );
	fscanf( file, "%d", &tempBool);
	tbInputs.TBDiagnosticAllowIncomplete = (bool) tempBool;

	readAndSkipPast( "TBDiagAllowNoDiagnosis", file );
	fscanf( file, "%d", &tempBool);
	tbInputs.TBDiagnosticAllowNoDiagnosis = (bool) tempBool;

	readAndSkipPast2( "TBDiagResultMatrix", "1Test", file );
	for ( i = 0; i < TB_DIAG_STATUS_NUM; i++){
		fscanf( file, "%d", &tempBool);
		tbInputs.TBDiagnosticResultMatrix1Test[i] = (bool) tempBool;
	}

	readAndSkipPast2( "TBDiagResultMatrix", "2Tests1Pos", file );
	for ( i = 0; i < TB_DIAG_STATUS_NUM; i++){
		fscanf( file, "%d", &tempBool);
		tbInputs.TBDiagnosticResultMatrix2Tests[i][TB_DIAG_STATUS_POS] = (bool) tempBool;
	}
	readAndSkipPast2( "TBDiagResultMatrix", "2Tests1Neg", file );
	for ( i = 0; i < TB_DIAG_STATUS_NUM; i++){
		fscanf( file, "%d", &tempBool);
		tbInputs.TBDiagnosticResultMatrix2Tests[i][TB_DIAG_STATUS_NEG] = (bool) tempBool;
	}

	readAndSkipPast2( "TBDiagResultMatrix", "3Tests2Pos1Pos", file );
	for ( i = 0; i < TB_DIAG_STATUS_NUM; i++){
		fscanf( file, "%d", &tempBool);
		tbInputs.TBDiagnosticResultMatrix3Tests[i][TB_DIAG_STATUS_POS][TB_DIAG_STATUS_POS] = (bool) tempBool;
	}
	readAndSkipPast2( "TBDiagResultMatrix", "3Tests2Pos1Neg", file );
	for ( i = 0; i < TB_DIAG_STATUS_NUM; i++){
		fscanf( file, "%d", &tempBool);
		tbInputs.TBDiagnosticResultMatrix3Tests[i][TB_DIAG_STATUS_NEG][TB_DIAG_STATUS_POS] = (bool) tempBool;
	}
	readAndSkipPast2( "TBDiagResultMatrix", "3Tests2Neg1Pos", file );
	for ( i = 0; i < TB_DIAG_STATUS_NUM; i++){
		fscanf( file, "%d", &tempBool);
		tbInputs.TBDiagnosticResultMatrix3Tests[i][TB_DIAG_STATUS_POS][TB_DIAG_STATUS_NEG] = (bool) tempBool;
	}
	readAndSkipPast2( "TBDiagResultMatrix", "3Tests2Neg1Neg", file );
	for ( i = 0; i < TB_DIAG_STATUS_NUM; i++){
		fscanf( file, "%d", &tempBool);
		tbInputs.TBDiagnosticResultMatrix3Tests[i][TB_DIAG_STATUS_NEG][TB_DIAG_STATUS_NEG] = (bool) tempBool;
	}

	readAndSkipPast2( "TBDiagResultMatrix", "4Tests3Pos2Pos1Pos", file );
	for ( i = 0; i < TB_DIAG_STATUS_NUM; i++){
		fscanf( file, "%d", &tempBool);
		tbInputs.TBDiagnosticResultMatrix4Tests[i][TB_DIAG_STATUS_POS][TB_DIAG_STATUS_POS][TB_DIAG_STATUS_POS] = (bool) tempBool;
	}
	readAndSkipPast2( "TBDiagResultMatrix", "4Tests3Pos2Pos1Neg", file );
	for ( i = 0; i < TB_DIAG_STATUS_NUM; i++){
		fscanf( file, "%d", &tempBool);
		tbInputs.TBDiagnosticResultMatrix4Tests[i][TB_DIAG_STATUS_NEG][TB_DIAG_STATUS_POS][TB_DIAG_STATUS_POS] = (bool) tempBool;
	}
	readAndSkipPast2( "TBDiagResultMatrix", "4Tests3Pos2Neg1Pos", file );
	for ( i = 0; i < TB_DIAG_STATUS_NUM; i++){
		fscanf( file, "%d", &tempBool);
		tbInputs.TBDiagnosticResultMatrix4Tests[i][TB_DIAG_STATUS_POS][TB_DIAG_STATUS_NEG][TB_DIAG_STATUS_POS] = (bool) tempBool;
	}
	readAndSkipPast2( "TBDiagResultMatrix", "4Tests3Pos2Neg1Neg", file );
	for ( i = 0; i < TB_DIAG_STATUS_NUM; i++){
		fscanf( file, "%d", &tempBool);
		tbInputs.TBDiagnosticResultMatrix4Tests[i][TB_DIAG_STATUS_NEG][TB_DIAG_STATUS_NEG][TB_DIAG_STATUS_POS] = (bool) tempBool;
	}
	readAndSkipPast2( "TBDiagResultMatrix", "4Tests3Neg2Pos1Pos", file );
	for ( i = 0; i < TB_DIAG_STATUS_NUM; i++){
		fscanf( file, "%d", &tempBool);
		tbInputs.TBDiagnosticResultMatrix4Tests[i][TB_DIAG_STATUS_POS][TB_DIAG_STATUS_POS][TB_DIAG_STATUS_NEG] = (bool) tempBool;
	}
	readAndSkipPast2( "TBDiagResultMatrix", "4Tests3Neg2Pos1Neg", file );
	for ( i = 0; i < TB_DIAG_STATUS_NUM; i++){
		fscanf( file, "%d", &tempBool);
		tbInputs.TBDiagnosticResultMatrix4Tests[i][TB_DIAG_STATUS_NEG][TB_DIAG_STATUS_POS][TB_DIAG_STATUS_NEG] = (bool) tempBool;
	}
	readAndSkipPast2( "TBDiagResultMatrix", "4Tests3Neg2Neg1Pos", file );
	for ( i = 0; i < TB_DIAG_STATUS_NUM; i++){
		fscanf( file, "%d", &tempBool);
		tbInputs.TBDiagnosticResultMatrix4Tests[i][TB_DIAG_STATUS_POS][TB_DIAG_STATUS_NEG][TB_DIAG_STATUS_NEG] = (bool) tempBool;
	}
	readAndSkipPast2( "TBDiagResultMatrix", "4Tests3Neg2Neg1Neg", file );
	for ( i = 0; i < TB_DIAG_STATUS_NUM; i++){
		fscanf( file, "%d", &tempBool);
		tbInputs.TBDiagnosticResultMatrix4Tests[i][TB_DIAG_STATUS_NEG][TB_DIAG_STATUS_NEG][TB_DIAG_STATUS_NEG] = (bool) tempBool;
	}

	//prob of linkage
	readAndSkipPast( "TBDiagProbLinkTBTreatmentIntegrated", file );
	fscanf( file, "%lf", &(tbInputs.probLinkTBTreatmentIntegrated));
	readAndSkipPast( "TBDiagProbLinkTBTreatmentUnintegrated", file );
	fscanf( file, "%lf", &(tbInputs.probLinkTBTreatmentNonIntegrated));
	readAndSkipPast( "TBDiagRTCForHIVUponLinkageIntegrated", file);
	fscanf( file, "%d", &tempBool );
	tbInputs.RTCForHIVUponLinkageIntegrated = (bool) tempBool;

	//read prob of hiv det upon tb linkage
	readAndSkipPast( "TBDiagProbHIVDetUponTBLinkageIntegrated", file );
	fscanf( file, "%lf", &(tbInputs.probHIVDetUponLinkageIntegrated));
	readAndSkipPast( "TBDiagProbHIVDetUponTBLinkageUnintegrated", file );
	fscanf( file, "%lf", &(tbInputs.probHIVDetUponLinkageNonIntegrated));

	for (int testNum = 0; testNum < TB_NUM_TESTS; testNum++) {
		TBInputs::TBTest &tbTest = tbInputs.TBTests[testNum];

		//read in test accuracy
		sprintf(tmpBuf, "TBTest%dPosProb", testNum);
		readAndSkipPast2( tmpBuf, "HIV_Neg", file );
		for (i = 0; i < TB_NUM_STATES; i++)
			fscanf( file, "%lf", &(tbTest.probPositiveHIVNeg[i]));

		sprintf(tmpBuf, "TBTest%dPosProb", testNum);
		for (j = CD4_NUM_STRATA - 1; j >= 0; --j) {
			readAndSkipPast2( tmpBuf, CD4_STRATA_STRS[j], file );
			for (i = 0; i < TB_NUM_STATES; i++)
				fscanf( file, "%lf", &(tbTest.probPositiveHIVPos[i][j]));
		}

		//Prob accept and return
		sprintf(tmpBuf, "TBTest%dProbAccept", testNum);
		readAndSkipPast( tmpBuf, file );
		fscanf(file, "%lf", &(tbTest.probAccept));

		sprintf(tmpBuf, "TBTest%dProbPickup", testNum);
		readAndSkipPast( tmpBuf, file );
		fscanf(file, "%lf", &(tbTest.probPickup));

		sprintf(tmpBuf, "TBTest%dLagToReset", testNum);
		readAndSkipPast( tmpBuf, file );
		fscanf(file, "%d", &(tbTest.monthsToReset));

		sprintf(tmpBuf, "TBTest%dMonthsToPickup", testNum);
		readAndSkipPast( tmpBuf, file );
		fscanf(file, "%lf %lf", &(tbTest.timeToPickupMean), &(tbTest.timeToPickupStdDev));

		//DST
		sprintf(tmpBuf, "TBTest%dDSTPosProb", testNum);
		readAndSkipPast2( tmpBuf, "DS", file );
		for(i = 0; i < TB_NUM_STRAINS; i++)
			fscanf(file, "%lf", &(tbTest.DSTMatrixObsvTrue[TB_STRAIN_DS][i]));
		fscanf(file, "%d", &(tbTest.DSTMonthsToResult[TB_STRAIN_DS]));


		sprintf(tmpBuf, "TBTest%dDSTPosProb", testNum);
		readAndSkipPast2( tmpBuf, "MDR", file );
		for(i = 0; i < TB_NUM_STRAINS; i++)
			fscanf(file, "%lf", &(tbTest.DSTMatrixObsvTrue[TB_STRAIN_MDR][i]));
		fscanf(file, "%d", &(tbTest.DSTMonthsToResult[TB_STRAIN_MDR]));


		sprintf(tmpBuf, "TBTest%dDSTPosProb", testNum);
		readAndSkipPast2( tmpBuf, "XDR", file );
		for(i = 0; i < TB_NUM_STRAINS; i++)
			fscanf(file, "%lf", &(tbTest.DSTMatrixObsvTrue[TB_STRAIN_XDR][i]));
		fscanf(file, "%d", &(tbTest.DSTMonthsToResult[TB_STRAIN_XDR]));


		sprintf(tmpBuf, "TBTest%dDSTLinked", testNum);
		readAndSkipPast( tmpBuf, file );
		fscanf( file, "%d", &tempBool);
		tbTest.DSTLinked = (bool) tempBool;

		sprintf(tmpBuf, "TBTest%dDSTProbPickup", testNum);
		readAndSkipPast( tmpBuf, file );
		fscanf( file, "%lf", &(tbTest.DSTProbPickup));

		//Prob Empiric
		sprintf(tmpBuf, "TBTest%dProbEmpiricWaitingResultsHIVNegSymptomatic", testNum);
		readAndSkipPast( tmpBuf, file );
		fscanf( file, "%lf", &(tbTest.probEmpiricAwaitingResultsSymptomaticHIVNeg));

		sprintf(tmpBuf, "TBTest%dProbEmpiricWaitingResultsHIVPosSymptomatic", testNum);
		readAndSkipPast( tmpBuf, file );
		for (i = CD4_NUM_STRATA - 1; i >= 0; --i) {
			fscanf( file, "%lf", &(tbTest.probEmpiricAwaitingResultsSymptomaticHIVPos[i]));
		}

		sprintf(tmpBuf, "TBTest%dProbEmpiricWaitingResultsHIVNegAsymptomatic", testNum);
		readAndSkipPast( tmpBuf, file );
		fscanf( file, "%lf", &(tbTest.probEmpiricAwaitingResultsAsymptomaticHIVNeg));

		sprintf(tmpBuf, "TBTest%dProbEmpiricWaitingResultsHIVPosAsymptomatic", testNum);
		readAndSkipPast( tmpBuf, file );
		for (i = CD4_NUM_STRATA - 1; i >= 0; --i) {
			fscanf( file, "%lf", &(tbTest.probEmpiricAwaitingResultsAsymptomaticHIVPos[i]));
		}

		sprintf(tmpBuf, "TBTest%dProbEmpiricPositiveResultHIVNegSymptomatic", testNum);
		readAndSkipPast( tmpBuf, file );
		fscanf( file, "%lf", &(tbTest.probEmpiricPositiveResultSymptomaticHIVNeg));

		sprintf(tmpBuf, "TBTest%dProbEmpiricPositiveResultHIVPosSymptomatic", testNum);
		readAndSkipPast( tmpBuf, file );
		for (i = CD4_NUM_STRATA - 1; i >= 0; --i) {
			fscanf( file, "%lf", &(tbTest.probEmpiricPositiveResultSymptomaticHIVPos[i]));
		}

		sprintf(tmpBuf, "TBTest%dProbEmpiricPositiveResultHIVNegAsymptomatic", testNum);
		readAndSkipPast( tmpBuf, file );
		fscanf( file, "%lf", &(tbTest.probEmpiricPositiveResultAsymptomaticHIVNeg));

		sprintf(tmpBuf, "TBTest%dProbEmpiricPositiveResultHIVPosAsymptomatic", testNum);
		readAndSkipPast( tmpBuf, file );
		for (i = CD4_NUM_STRATA - 1; i >= 0; --i) {
			fscanf( file, "%lf", &(tbTest.probEmpiricPositiveResultAsymptomaticHIVPos[i]));
		}

		sprintf(tmpBuf, "TBTest%dProbEmpiricTestOfferHIVNegSymptomatic", testNum);
		readAndSkipPast( tmpBuf, file );
		fscanf( file, "%lf", &(tbTest.probEmpiricTestOfferSymptomaticHIVNeg));

		sprintf(tmpBuf, "TBTest%dProbEmpiricTestOfferHIVPosSymptomatic", testNum);
		readAndSkipPast( tmpBuf, file );
		for (i = CD4_NUM_STRATA - 1; i >= 0; --i) {
			fscanf( file, "%lf", &(tbTest.probEmpiricTestOfferSymptomaticHIVPos[i]));
		}

		sprintf(tmpBuf, "TBTest%dProbEmpiricTestOfferHIVNegAsymptomatic", testNum);
		readAndSkipPast( tmpBuf, file );
		fscanf( file, "%lf", &(tbTest.probEmpiricTestOfferAsymptomaticHIVNeg));

		sprintf(tmpBuf, "TBTest%dProbEmpiricTestOfferHIVPosAsymptomatic", testNum);
		readAndSkipPast( tmpBuf, file );
		for (i = CD4_NUM_STRATA - 1; i >= 0; --i) {
			fscanf( file, "%lf", &(tbTest.probEmpiricTestOfferAsymptomaticHIVPos[i]));
		}

		sprintf(tmpBuf, "TBTest%dProbStopEmpiric", testNum);
		readAndSkipPast( tmpBuf, file );
		fscanf( file, "%lf %lf", &(tbTest.probStopEmpiricSymptomatic), &(tbTest.probStopEmpiricAsymptomatic));

		//Cost and QOL of test
		sprintf(tmpBuf, "TBTest%dInitialCost", testNum);
		readAndSkipPast( tmpBuf, file );
		fscanf( file, "%lf", &(tbTest.initCost));

		sprintf(tmpBuf, "TBTest%dQOLMod", testNum);
		readAndSkipPast( tmpBuf, file );
		fscanf( file, "%lf", &(tbTest.QOLMod));

		sprintf(tmpBuf, "TBTest%dCostDST", testNum);
		readAndSkipPast( tmpBuf, file );
		fscanf( file, "%lf", &(tbTest.DSTCost));
	}

	//TB Treatment
	//Order of regimens
	readAndSkipPast2( "TBTreatProbInitialNeverTreat","DS", file );
	for (i = 0; i < TB_NUM_TREATMENTS; i++)
		fscanf( file, "%lf", &(tbInputs.TBTreatmentProbInitialLine[0][TB_STRAIN_DS][i]));
	readAndSkipPast2( "TBTreatProbInitialNeverTreat","MDR", file );
	for (i = 0; i < TB_NUM_TREATMENTS; i++)
		fscanf( file, "%lf", &(tbInputs.TBTreatmentProbInitialLine[0][TB_STRAIN_MDR][i]));
	readAndSkipPast2( "TBTreatProbInitialNeverTreat","XDR", file );
	for (i = 0; i < TB_NUM_TREATMENTS; i++)
		fscanf( file, "%lf", &(tbInputs.TBTreatmentProbInitialLine[0][TB_STRAIN_XDR][i]));

	readAndSkipPast2( "TBTreatProbInitialEverTreat","DS", file );
	for (i = 0; i < TB_NUM_TREATMENTS; i++)
		fscanf( file, "%lf", &(tbInputs.TBTreatmentProbInitialLine[1][TB_STRAIN_DS][i]));
	readAndSkipPast2( "TBTreatProbInitialEverTreat","MDR", file );
	for (i = 0; i < TB_NUM_TREATMENTS; i++)
		fscanf( file, "%lf", &(tbInputs.TBTreatmentProbInitialLine[1][TB_STRAIN_MDR][i]));
	readAndSkipPast2( "TBTreatProbInitialEverTreat","XDR", file );
	for (i = 0; i < TB_NUM_TREATMENTS; i++)
		fscanf( file, "%lf", &(tbInputs.TBTreatmentProbInitialLine[1][TB_STRAIN_XDR][i]));

	readAndSkipPast( "TBTreatProbRepeatLine", file );
	for (i = 0; i < TB_NUM_TREATMENTS; i++)
		fscanf( file, "%lf", &(tbInputs.TBTreatmentProbRepeatLine[i]));
	readAndSkipPast( "TBTreatNumRepeats", file );
	for (i = 0; i < TB_NUM_TREATMENTS; i++)
		fscanf( file, "%d", &(tbInputs.TBTreatmentMaxRepeats[i]));
	readAndSkipPast( "TBTreatProbResistAfterFail", file );
	for (i = 0; i < TB_NUM_TREATMENTS; i++)
		fscanf( file, "%lf", &(tbInputs.TBTreatmentProbResistAfterFail[i]));
	readAndSkipPast( "TBTreatProbResistAfterDefault", file );
	for (i = 0; i < TB_NUM_TREATMENTS; i++)
		fscanf( file, "%lf", &(tbInputs.TBTreatmentProbResistAfterDefault[i]));

	readAndSkipPast( "TBTreatProbEmpiricMDR", file );
	fscanf( file, "%lf", &(tbInputs.probEmpiricWithObservedHistMDR));
	readAndSkipPast( "TBTreatProbEmpiricXDR", file );
	fscanf( file, "%lf", &(tbInputs.probEmpiricWithObservedHistXDR));

	readAndSkipPast( "TBTreatEmpiricNum", file );
	for (i = 0; i < TB_NUM_STRAINS; i++)
		fscanf( file, "%d", &(tbInputs.empiricTreatmentNum[i]));

	//TB Treatments
	for (int treatNum = 0; treatNum < TB_NUM_TREATMENTS; treatNum++) {
		TBInputs::TBTreatment &tbTreat = tbInputs.TBTreatments[treatNum];
		int tempInt;

		//treatment duration
		sprintf(tmpBuf, "TBTreat%dStage1Duration", treatNum);
		readAndSkipPast( tmpBuf, file );
		fscanf( file, "%d", &(tbTreat.stage1Duration));
		sprintf(tmpBuf, "TBTreat%dStage2Duration", treatNum);
		readAndSkipPast( tmpBuf, file );
		fscanf( file, "%d", &tempInt);
		tbTreat.totalDuration = tbTreat.stage1Duration + tempInt;

		//cost of treatment
		sprintf(tmpBuf, "TBTreat%dCost", treatNum);
		readAndSkipPast( tmpBuf, file );
		fscanf( file, "%lf %lf %lf", &(tbTreat.costInitial), &(tbTreat.costMonthly[0]), &(tbTreat.costMonthly[1]));

		//prob success
		sprintf(tmpBuf, "TBTreat%dProbSuccess", treatNum);
		readAndSkipPast2( tmpBuf, "HIV_Neg", file );
		for (i = 0; i < TB_NUM_STRAINS; i++)
			fscanf( file, "%lf", &(tbTreat.probSuccessHIVNeg[i]));


		for (j = CD4_NUM_STRATA - 1; j >= 0; --j) {
			sprintf(tmpBuf, "TBTreat%dProbSuccess", treatNum);
			readAndSkipPast2( tmpBuf, CD4_STRATA_STRS[j], file );
			for (i = 0; i < TB_NUM_STRAINS; i++)
				fscanf( file, "%lf", &(tbTreat.probSuccessHIVPos[i][j]));
		}

		//Toxicities
		sprintf(tmpBuf, "TBTreat%dToxProbHIVNeg", treatNum);
		readAndSkipPast( tmpBuf, file );
		fscanf( file, "%lf %lf %lf %lf", &(tbTreat.probMinorToxHIVNeg[0]), &(tbTreat.probMajorToxHIVNeg[0]), &(tbTreat.probMinorToxHIVNeg[1]), &(tbTreat.probMajorToxHIVNeg[1]));
		
		sprintf(tmpBuf, "TBTreat%dToxProbHIVPos_offART", treatNum);
		readAndSkipPast( tmpBuf, file );
		fscanf( file, "%lf %lf %lf %lf", &(tbTreat.probMinorToxOffARTHIVPos[0]), &(tbTreat.probMajorToxOffARTHIVPos[0]), &(tbTreat.probMinorToxOffARTHIVPos[1]), &(tbTreat.probMajorToxOffARTHIVPos[1]));

		sprintf(tmpBuf, "TBTreat%dToxProbHIVPos_onART", treatNum);
		readAndSkipPast( tmpBuf, file );
		fscanf( file, "%lf %lf %lf %lf", &(tbTreat.probMinorToxOnARTHIVPos[0]), &(tbTreat.probMajorToxOnARTHIVPos[0]), &(tbTreat.probMinorToxOnARTHIVPos[1]), &(tbTreat.probMajorToxOnARTHIVPos[1]));

		sprintf(tmpBuf, "TBTreat%dProbDeathMajTox", treatNum);
		readAndSkipPast( tmpBuf, file );
		fscanf( file, "%lf %lf %lf", &(tbTreat.probToxDeathHIVNeg),&(tbTreat.probToxDeathOffARTHIVPos),&(tbTreat.probToxDeathOnARTHIVPos));

		sprintf(tmpBuf, "TBTreat%dToxCostHIVNeg", treatNum);
		readAndSkipPast( tmpBuf, file );
		fscanf( file, "%lf %lf %lf %lf", &(tbTreat.costMinorToxHIVNeg),&(tbTreat.QOLModMinorToxHIVNeg),
				&(tbTreat.costMajorToxHIVNeg),&(tbTreat.QOLModMajorToxHIVNeg));

		sprintf(tmpBuf, "TBTreat%dToxCostHIVPos", treatNum);
		readAndSkipPast( tmpBuf, file );
		fscanf( file, "%lf %lf %lf %lf", &(tbTreat.costMinorToxHIVPos),&(tbTreat.QOLModMinorToxHIVPos),
				&(tbTreat.costMajorToxHIVPos),&(tbTreat.QOLModMajorToxHIVPos));

		//Obsv early fail
		sprintf(tmpBuf, "TBTreat%dProbObsvEarlyFail", treatNum);
		readAndSkipPast( tmpBuf, file );
		fscanf( file, "%lf", &(tbTreat.probObsvEarlyFail));

		sprintf(tmpBuf, "TBTreat%dProbEarlyFailObsvWithTBTest", treatNum);
		readAndSkipPast( tmpBuf, file );
		fscanf( file, "%lf", &(tbTreat.probEarlyFailObservedWithTBTest));

		sprintf(tmpBuf, "TBTreat%dObsvFailTBTestCost", treatNum);
		readAndSkipPast( tmpBuf, file );
		fscanf( file, "%lf", &(tbTreat.costObsvEarlyFailTBTest));

		sprintf(tmpBuf, "TBTreat%dProbSwitchOnObsvEarlyFail", treatNum);
		readAndSkipPast( tmpBuf, file );
		fscanf( file, "%lf", &(tbTreat.probSwitchEarlyFail));

		sprintf(tmpBuf, "TBTreat%dNextTreatNumOnObsvEarlyFail", treatNum);
		readAndSkipPast( tmpBuf, file );
		fscanf( file, "%d", &(tbTreat.nextTreatNumEarlyFail));

		sprintf(tmpBuf, "TBTreat%dNextTreatNumOnRegularFail", treatNum);
		readAndSkipPast( tmpBuf, file );
		fscanf( file, "%d", &(tbTreat.nextTreatNumNormalFail));

		//Efficacy of treatment against infection, activation and reinfection
		sprintf(tmpBuf, "TBTreat%dEffInfect", treatNum);
		readAndSkipPast( tmpBuf, file );
		fscanf( file, "%lf", &(tbTreat.efficacyInfectionHIVNeg));
		for (j = CD4_NUM_STRATA - 1; j >= 0; --j){
			fscanf( file, "%lf", &(tbTreat.efficacyInfectionHIVPos[j]));
		}
		fscanf( file, "%d", &(tbTreat.monthsOfEfficacyInfection));

		sprintf(tmpBuf, "TBTreat%dEffActivate", treatNum);
		readAndSkipPast2( tmpBuf,"DS", file );
		fscanf( file, "%lf", &(tbTreat.efficacyActivationHIVNeg[TB_STRAIN_DS]));
		for (j = CD4_NUM_STRATA - 1; j >= 0; --j)
			fscanf( file, "%lf", &(tbTreat.efficacyActivationHIVPos[TB_STRAIN_DS][j]));
		fscanf( file, "%d", &(tbTreat.monthsOfEfficacyActivation[TB_STRAIN_DS]));

		sprintf(tmpBuf, "TBTreat%dEffActivate", treatNum);
		readAndSkipPast2( tmpBuf,"MDR", file );
		fscanf( file, "%lf", &(tbTreat.efficacyActivationHIVNeg[TB_STRAIN_MDR]));
		for (j = CD4_NUM_STRATA - 1; j >= 0; --j)
			fscanf( file, "%lf", &(tbTreat.efficacyActivationHIVPos[TB_STRAIN_MDR][j]));
		fscanf( file, "%d", &(tbTreat.monthsOfEfficacyActivation[TB_STRAIN_MDR]));

		sprintf(tmpBuf, "TBTreat%dEffActivate", treatNum);
		readAndSkipPast2( tmpBuf,"XDR", file );
		fscanf( file, "%lf", &(tbTreat.efficacyActivationHIVNeg[TB_STRAIN_XDR]));
		for (j = CD4_NUM_STRATA - 1; j >= 0; --j)
			fscanf( file, "%lf", &(tbTreat.efficacyActivationHIVPos[TB_STRAIN_XDR][j]));
		fscanf( file, "%d", &(tbTreat.monthsOfEfficacyActivation[TB_STRAIN_XDR]));

		sprintf(tmpBuf, "TBTreat%dEffReinfect", treatNum);
		readAndSkipPast2( tmpBuf,"DS", file );
		fscanf( file, "%lf", &(tbTreat.efficacyReinfectionHIVNeg[TB_STRAIN_DS]));
		for (j = CD4_NUM_STRATA - 1; j >= 0; --j)
			fscanf( file, "%lf", &(tbTreat.efficacyReinfectionHIVPos[TB_STRAIN_DS][j]));
		fscanf( file, "%d", &(tbTreat.monthsOfEfficacyReinfection[TB_STRAIN_DS]));

		sprintf(tmpBuf, "TBTreat%dEffReinfect", treatNum);
		readAndSkipPast2( tmpBuf,"MDR", file );
		fscanf( file, "%lf", &(tbTreat.efficacyReinfectionHIVNeg[TB_STRAIN_MDR]));
		for (j = CD4_NUM_STRATA - 1; j >= 0; --j)
			fscanf( file, "%lf", &(tbTreat.efficacyReinfectionHIVPos[TB_STRAIN_MDR][j]));
		fscanf( file, "%d", &(tbTreat.monthsOfEfficacyReinfection[TB_STRAIN_MDR]));

		sprintf(tmpBuf, "TBTreat%dEffReinfect", treatNum);
		readAndSkipPast2( tmpBuf,"XDR", file );
		fscanf( file, "%lf", &(tbTreat.efficacyReinfectionHIVNeg[TB_STRAIN_XDR]));
		for (j = CD4_NUM_STRATA - 1; j >= 0; --j)
			fscanf( file, "%lf", &(tbTreat.efficacyReinfectionHIVPos[TB_STRAIN_XDR][j]));
		fscanf( file, "%d", &(tbTreat.monthsOfEfficacyReinfection[TB_STRAIN_XDR]));

		sprintf(tmpBuf, "TBTreat%dRelapseMult", treatNum);
		readAndSkipPast( tmpBuf, file );
		fscanf( file, "%lf", &(tbTreat.relapseMult));
		sprintf(tmpBuf, "TBTreat%dRelapseMultDuration", treatNum);
		readAndSkipPast( tmpBuf, file );
		fscanf( file, "%d", &(tbTreat.relapseMultDuration));

	}
} /* end readTBInputs */

/* readHBVInputs reads data from the HBV tab of the input sheet */
void SimContext::readHBVInputs() {
	char tmpBuf[256];
	int i, j, k, tempBool;
	
	// read in enable HBV toggle
	readAndSkipPast("EnableHBV", inputFile);
	fscanf( inputFile, "%d", &tempBool);
	hbvInputs.enableHBV = (bool) tempBool;

	// read in probability distribution of HBV states at model entry
	readAndSkipPast2( "DistHBVStates_Entry", "HIV_Neg",inputFile );
	for (j = 0; j < HBV_NUM_STATES; j++)
		fscanf( inputFile, "%lf", &(hbvInputs.initialDistributionHBVStatesHIVNeg[j]));

	for (i = CD4_NUM_STRATA - 1; i >= 0; --i) {
		readAndSkipPast2( "DistHBVStates_Entry", CD4_STRATA_STRS[i], inputFile );
		for (j = 0; j < HBV_NUM_STATES; j++)
			fscanf( inputFile, "%lf", &(hbvInputs.initialDistributionHBVStatesHIVPos[i][j]));
	}

	// read in inputs for infection and progression
	readAndSkipPast( "HBVAgeBins", inputFile);
	for(i = 0; i < HBV_AGE_CAT_NUM-1; i++){
		fscanf( inputFile, "%d", &(hbvInputs.HBVAgeBounds[i]));
	}
	readAndSkipPast2( "ProbMthHBVIncid", "HIV_Neg", inputFile);
	for(j = 0; j < HBV_AGE_CAT_NUM; j++){
		fscanf( inputFile, "%lf", &(hbvInputs.probHBVInfectionHIVNeg[j]));
	}
	for (i = CD4_NUM_STRATA - 1; i >= 0; --i) {
		readAndSkipPast2( "ProbMthHBVIncid", CD4_STRATA_STRS[i], inputFile);
		for(j = 0; j < HBV_AGE_CAT_NUM; j++){
			fscanf( inputFile, "%lf", &(hbvInputs.probHBVInfectionHIVPos[i][j]));
		}
	}
	readAndSkipPast("IncidRateMultMale", inputFile);
	fscanf( inputFile, "%lf", &(hbvInputs.hbvIncidGenderMult));

	readAndSkipPast2( "ProbNoFibToFib", "HIV_Neg", inputFile);
	for(j = 0; j < HBV_AGE_CAT_NUM; j++){
		fscanf( inputFile, "%lf", &(hbvInputs.hivNegNoFibToFib[j]));
	}
	for (i = CD4_NUM_STRATA - 1; i >= 0; --i) {
		readAndSkipPast2( "ProbNoFibToFib", CD4_STRATA_STRS[i], inputFile);
		for(j = 0; j < HBV_AGE_CAT_NUM; j++){
			fscanf( inputFile, "%lf", &(hbvInputs.hivPosNoFibToFib[i][j]));
		}
	}
	readAndSkipPast( "FibRateMultMale", inputFile);
	fscanf( inputFile, "%lf", &(hbvInputs.noFibToFibGenderMult));

	readAndSkipPast2( "ProbFibToCirr", "HIV_Neg", inputFile);
	for(j = 0; j < HBV_AGE_CAT_NUM; j++){
		fscanf( inputFile, "%lf", &(hbvInputs.hivNegFibToCirr[j]));
	}
	for (i = CD4_NUM_STRATA - 1; i >= 0; --i) {
		readAndSkipPast2( "ProbFibToCirr", CD4_STRATA_STRS[i], inputFile);
		for(j = 0; j < HBV_AGE_CAT_NUM; j++){
			fscanf( inputFile, "%lf", &(hbvInputs.hivPosFibToCirr[i][j]));
		}
	}
	readAndSkipPast( "FibToCirrRateMultMale", inputFile);
	fscanf( inputFile, "%lf", &(hbvInputs.fibToCirrGenderMult));

	readAndSkipPast2( "ProbFibToHCC", "HIV_Neg", inputFile);
	for(j = 0; j < HBV_AGE_CAT_NUM; j++){
		fscanf( inputFile, "%lf", &(hbvInputs.hivNegFibToHCC[j]));
	}
	for (i = CD4_NUM_STRATA - 1; i >= 0; --i) {
		readAndSkipPast2( "ProbFibToHCC", CD4_STRATA_STRS[i], inputFile);
		for(j = 0; j < HBV_AGE_CAT_NUM; j++){
			fscanf( inputFile, "%lf", &(hbvInputs.hivPosFibToHCC[i][j]));
		}
	}
	readAndSkipPast( "FibToHCCRateMultMale", inputFile);
	fscanf( inputFile, "%lf", &(hbvInputs.fibToHCCGenderMult));

	readAndSkipPast2( "ProbCirrToESLD", "HIV_Neg", inputFile);
	for(j = 0; j < HBV_AGE_CAT_NUM; j++){
		fscanf( inputFile, "%lf", &(hbvInputs.hivNegCirrhosisToESLD[j]));
	}
	for (i = CD4_NUM_STRATA - 1; i >= 0; --i) {
		readAndSkipPast2( "ProbCirrToESLD", CD4_STRATA_STRS[i], inputFile);
		for(j = 0; j < HBV_AGE_CAT_NUM; j++){
			fscanf( inputFile, "%lf", &(hbvInputs.hivPosCirrhosisToESLD[i][j]));
		}
	}
	readAndSkipPast( "CirrToESLDRateMultMale", inputFile);
	fscanf( inputFile, "%lf", &(hbvInputs.cirrhosisToESLDGenderMult));

	readAndSkipPast2( "ProbHCCToESLD", "HIV_Neg", inputFile);
	for(j = 0; j < HBV_AGE_CAT_NUM; j++){
		fscanf( inputFile, "%lf", &(hbvInputs.hivNegHCCtoESLD[j]));
	}
	for (i = CD4_NUM_STRATA - 1; i >= 0; --i) {
		readAndSkipPast2( "ProbHCCToESLD", CD4_STRATA_STRS[i], inputFile);
		for(j = 0; j < HBV_AGE_CAT_NUM; j++){
			fscanf( inputFile, "%lf", &(hbvInputs.hivPosHCCtoESLD[i][j]));
		}
	}
	readAndSkipPast( "HCCToESLDRateMultMale", inputFile);
	fscanf( inputFile, "%lf", &(hbvInputs.HCCtoESLDGenderMult));

	// read in Hepatitis flare inputs 
	readAndSkipPast2( "HepFlareProb", "HIV_Neg", inputFile);
	for(j = 0; j < HBV_POS_NUM; j++){
		fscanf( inputFile, "%lf", &(hbvInputs.probHepFlareHIVNeg[j]));
	}
	for (i = CD4_NUM_STRATA - 1; i >= 0; --i) {
		readAndSkipPast2( "HepFlareProb", CD4_STRATA_STRS[i], inputFile);
		for(j = 0; j < HBV_POS_NUM; j++){
			fscanf( inputFile, "%lf", &(hbvInputs.probHepFlareHIVPos[i][j]));
		}
	}
	readAndSkipPast( "FlareDuration", inputFile);
	fscanf( inputFile, "%lf %lf", &(hbvInputs.meanFlareDuration), &(hbvInputs.flareDurationSD));

	readAndSkipPast2( "ObsvFlareProb", "NoFlare", inputFile);
	for(i = 0; i < HBV_NUM_STATES; i++){
		fscanf( inputFile, "%lf", &(hbvInputs.probFalseObservedFlare[i]));
	}	
	// Initialize the sensitivity for ineligible states to 0 before reading the other inputs in
	hbvInputs.probTrueObservedFlare[HBV_STATE_UNINFECTED] = 0.0;
	hbvInputs.probTrueObservedFlare[HBV_STATE_HBSAG_LOSS] = 0.0;
	readAndSkipPast2( "ObsvFlareProb", "HasFlare", inputFile);
	for(i = HBV_STATE_NO_FIB; i < HBV_NUM_STATES-1; i++){
		fscanf( inputFile, "%lf", &(hbvInputs.probTrueObservedFlare[i]));
	}	

	// Mortality from flare and HBV
	readAndSkipPast2( "HepFlareMortProb", "HIV_Neg", inputFile);
	for(j = 0; j < HBV_POS_NUM; j++){
		fscanf( inputFile, "%lf", &(hbvInputs.probDeathHepFlareHIVNeg[j]));
	}
	for (i = CD4_NUM_STRATA - 1; i >= 0; --i) {
		readAndSkipPast2( "HepFlareMortProb", CD4_STRATA_STRS[i], inputFile);
		for(j = 0; j < HBV_POS_NUM; j++){
			fscanf( inputFile, "%lf", &(hbvInputs.probDeathHepFlareHIVPos[i][j]));
		}
	}

	readAndSkipPast2( "HBVMortProb", "HIV_Neg", inputFile);
	for(j = 0; j < HBV_POS_NUM; j++){
		fscanf( inputFile, "%lf", &(hbvInputs.probHBVDeathHIVNeg[j]));
	}	

	for (i = CD4_NUM_STRATA - 1; i >= 0; --i) {
		readAndSkipPast2( "HBVMortProb", CD4_STRATA_STRS[i], inputFile);
		for(j = 0; j < HBV_POS_NUM; j++){
			fscanf( inputFile, "%lf", &(hbvInputs.probHBVDeathHIVPos[i][j]));
		}
	}

	// HBsAg loss inputs
	readAndSkipPast( "HBsAgLossProbOffTreat", inputFile);
	fscanf( inputFile, "%lf", &(hbvInputs.probHBsAgLossOffTreatment));
	readAndSkipPast( "HBsAgLossMult_DuringFlare", inputFile);
	fscanf( inputFile, "%lf", &(hbvInputs.hbsAgLossRateMultHepFlare));
	readAndSkipPast( "HBsAgLossFlareMultDecay", inputFile);
	fscanf( inputFile, "%d", &(hbvInputs.decayPeriodHBsAgLossRateMult));
	readAndSkipPast( "DecayExponent_HBsAgLossMult", inputFile);
	fscanf( inputFile, "%lf", &(hbvInputs.decayExponentHBsAgLossMult));

	// Costs and QoL
	// Uninfected state is included to prevent indexing errors but will never be used
	hbvInputs.costUntreatedHBV[HBV_STATE_UNINFECTED] = 0.0;
	hbvInputs.costTreatedHBV[HBV_STATE_UNINFECTED][0] = 0.0;
	hbvInputs.costTreatedHBV[HBV_STATE_UNINFECTED][1] = 0.0;
	readAndSkipPast( "CostsHBVUntreated", inputFile);
	for(i = 1; i < HBV_NUM_STATES; i++){
		fscanf( inputFile, "%lf", &(hbvInputs.costUntreatedHBV[i]));
	}
	readAndSkipPast2( "CostsTreatedHBV", "Stage1", inputFile);
	for(i = 1; i < HBV_NUM_STATES; i++){
		fscanf( inputFile, "%lf", &(hbvInputs.costTreatedHBV[i][0]));
	}	
	readAndSkipPast2( "CostsTreatedHBV", "Stage2", inputFile);
	for(i = 1; i < HBV_NUM_STATES; i++){
		fscanf( inputFile, "%lf", &(hbvInputs.costTreatedHBV[i][1]));
	}	
	readAndSkipPast( "CostsHepFlareUntreated", inputFile);
	fscanf( inputFile, "%lf", &(hbvInputs.costHepFlareUntreated));
	readAndSkipPast( "CostsHepFlareTreated", inputFile); 
	fscanf( inputFile, "%lf %lf", &(hbvInputs.costHepFlareTreated[0]), &(hbvInputs.costHepFlareTreated[1]));
	readAndSkipPast( "CostsDeathHBV", inputFile);
	for(i = 0; i < HBV_POS_NUM; i++){
		fscanf( inputFile, "%lf", &(hbvInputs.costHBVDeath[i]));
	}
	readAndSkipPast( "CostsDeathHepFlare", inputFile);
	fscanf( inputFile, "%lf", &(hbvInputs.costHepFlareDeath));

	readAndSkipPast( "QoLModCirr", inputFile);
	fscanf( inputFile, "%lf", &(hbvInputs.cirrhosisQoLMod));
	readAndSkipPast( "QoLModHCC", inputFile);
	fscanf( inputFile, "%lf", &(hbvInputs.HCCQoLMod));
	readAndSkipPast( "QoLModESLD", inputFile);
	fscanf( inputFile, "%lf", &(hbvInputs.ESLDQoLMod));
	readAndSkipPast( "QoLModCirrDeath", inputFile);
	fscanf( inputFile, "%lf", &(hbvInputs.cirrhosisDeathQoLMod));
	readAndSkipPast( "QoLModHCCDeath", inputFile);
	fscanf( inputFile, "%lf", &(hbvInputs.HCCDeathQoLMod));
	readAndSkipPast( "QoLModESLDDeath", inputFile);
	fscanf( inputFile, "%lf", &(hbvInputs.ESLDDeathQoLMod));

	// HBV Diagnostics tab
	readAndSkipPast( "EnableHBVDiagnostics", inputFile);
	fscanf( inputFile, "%d", &tempBool);
	hbvInputs.enableHBVDiagnostics = (bool) tempBool;
	//Init Policy
	readAndSkipPast( "HBVDiagInitPolicyAndOr", inputFile );
	fscanf( inputFile, "%d", &tempBool );
	hbvInputs.HBVDiagnosticsInitPoliciesUseOrEvaluation = (bool) tempBool;

	readAndSkipPast( "HBVDiagInitPolicy", inputFile );
	for (i = 0; i < HBV_DIAG_INIT_POLICY_NUM; i++){
		fscanf( inputFile, "%d", &tempBool );
		hbvInputs.HBVDiagnosticsInitPolicies[i] = (bool) tempBool;
	}

	readAndSkipPast( "HBVDiagInitHepFlareProb", inputFile);
	fscanf( inputFile, "%lf", &(hbvInputs.HBVDiagnosticsInitObsvFlareProb) );
	readAndSkipPast( "HBVDiagInitWithOIProb", inputFile);
	fscanf( inputFile, "%lf", &(hbvInputs.HBVDiagnosticsInitObsvOIProb) );

	readAndSkipPast( "HBVDiagInitCD4Bounds", inputFile);
	fscanf( inputFile, "%lf %lf", &(hbvInputs.HBVDiagnosticsInitCD4Bounds[0]),&(hbvInputs.HBVDiagnosticsInitCD4Bounds[1]) );
	readAndSkipPast( "HBVDiagProbIntvlTestingProgram", inputFile);
	fscanf( inputFile, "%lf %lf", &(hbvInputs.HBVDiagnosticsIntvlTestEligibleProb[0]), &(hbvInputs.HBVDiagnosticsIntvlTestEligibleProb[1]));
	readAndSkipPast( "HBVDiagTestIntvlMths", inputFile );
	fscanf( inputFile, "%d %d", &(hbvInputs.HBVDiagnosticsIntvlTestOfferFreq[0]), &(hbvInputs.HBVDiagnosticsIntvlTestOfferFreq[1]) );
	readAndSkipPast( "HBVDiagMinMths", inputFile );
	fscanf( inputFile, "%d", &(hbvInputs.HBVDiagnosticsInitMinMths) );
	readAndSkipPast( "HBVDiagProbLinkToCare", inputFile);
	for(i = HBV_STATE_NO_FIB; i < HBV_STATE_HBSAG_LOSS; i++){
		fscanf( inputFile, "%lf", &(hbvInputs.probLinkToHBVCareAtDiag[i]));
	}
	hbvInputs.probLinkToHBVCareAtDiag[HBV_STATE_UNINFECTED] = 0;
	hbvInputs.probLinkToHBVCareAtDiag[HBV_STATE_HBSAG_LOSS] = 0;
	readAndSkipPast( "HBVDiagRTCForHIVAtLinkage", inputFile);
	fscanf( inputFile, "%d", &tempBool);
	hbvInputs.rtcForHIVAtHBVLinkage = (bool) tempBool;
	readAndSkipPast( "HBVDiagProbHIVDetAtLinkage", inputFile);
	fscanf( inputFile, "%lf %lf", &(hbvInputs.probHIVDetectAtHBVLinkage[0]),  &(hbvInputs.probHIVDetectAtHBVLinkage[1]));
	readAndSkipPast( "HBVDiagProbHIVCareAtDet", inputFile);
	fscanf( inputFile, "%lf %lf", &(hbvInputs.probHIVLinkageAtHBVDetect[0]),  &(hbvInputs.probHIVLinkageAtHBVDetect[1]));
	readAndSkipPast( "HBVDiagProbPrEPAtLinkage", inputFile);
	fscanf( inputFile, "%lf %lf", &(hbvInputs.probStartPrEPAtHBVLinkage[0]), &(hbvInputs.probStartPrEPAtHBVLinkage[1]));
	readAndSkipPast2( "HBVDiagStartInCare", "HIV_Neg", inputFile);
	for(i = 0; i < HBV_POS_NUM; i++){
		fscanf( inputFile, "%lf", &(hbvInputs.probHBVCareAtInitHIVNeg[i]));
	}
	readAndSkipPast2( "HBVDiagStartInCare", "HIV_Pos", inputFile);
	for(i = 0; i < HBV_POS_NUM; i++){
		fscanf( inputFile, "%lf", &(hbvInputs.probHBVCareAtInitHIVPos[i]));
	}
	readAndSkipPast( "HBVTestSensitivity", inputFile);
	fscanf( inputFile, "%lf", &(hbvInputs.HBVTestSensitivityHIVNeg));
	for (i = CD4_NUM_STRATA - 1; i >= 0; --i) {
		fscanf( inputFile, "%lf", &(hbvInputs.HBVTestSensitivityHIVPos[i]));
	}	
	readAndSkipPast( "HBVTestSpecificity", inputFile);
	fscanf( inputFile, "%lf", &(hbvInputs.HBVTestSpecificityHIVNeg));
	for (i = CD4_NUM_STRATA - 1; i >= 0; --i) {
		fscanf( inputFile, "%lf", &(hbvInputs.HBVTestSpecificityHIVPos[i]));
	}	
	readAndSkipPast( "HBVTestProbAccept", inputFile);
	fscanf( inputFile, "%lf", &(hbvInputs.probAcceptHBVTestHIVNeg));
	for (i = CD4_NUM_STRATA - 1; i >= 0; --i) {
		fscanf( inputFile, "%lf", &(hbvInputs.probAcceptHBVTestHIVPos[i]));
	}	
	readAndSkipPast( "HBVTestProbPickup", inputFile);
	fscanf( inputFile, "%lf", &(hbvInputs.probHBVTestResultPickup));
	readAndSkipPast( "HBVStateTestProb", inputFile);
	fscanf( inputFile, "%lf", &(hbvInputs.probHBVStateTestingHIVNeg));
	for (i = CD4_NUM_STRATA - 1; i >= 0; --i) {
		fscanf( inputFile, "%lf", &(hbvInputs.probHBVStateTestingHIVPos[i]));
	}	
	readAndSkipPast( "HBVTestCost", inputFile);
	fscanf( inputFile, "%lf", &(hbvInputs.costHBVTest));
	readAndSkipPast( "HBVTestAfterLinkage", inputFile);
	fscanf( inputFile, "%d", &tempBool);
	hbvInputs.useHBVTestAfterLinkage = (bool) tempBool; 
	readAndSkipPast( "HBVStateTestSensitivity", inputFile);
	for(i = 0; i < HBV_NUM_STATE_TESTS; i++){
		fscanf( inputFile, "%lf", &(hbvInputs.HBVStateTestSensitivity[i]));
	}
	readAndSkipPast( "HBVStateTestSpecificity", inputFile);
	for(i = 0; i < HBV_NUM_STATE_TESTS; i++){
		fscanf( inputFile, "%lf", &(hbvInputs.HBVStateTestSpecificity[i]));
	}
	readAndSkipPast( "HBVStateTestProbPickup", inputFile);
	fscanf( inputFile, "%lf", &(hbvInputs.probHBVStateTestResultPickup));
	readAndSkipPast( "HBVStateTestMthsToPickup", inputFile);
	fscanf( inputFile, "%lf %lf", &(hbvInputs.mthsToHBVStateTestResultPickupMean), &(hbvInputs.mthsToHBVStateTestResultPickupSD));
	readAndSkipPast( "HBVStateTestCost", inputFile);
	for(i = 0; i < HBV_NUM_STATE_TESTS; i++){
		fscanf( inputFile, "%lf", &(hbvInputs.costHBVStateTest[i]));
	}
	//HBVTreatment tab
	readAndSkipPast( "PrEPHasHBVEfficacy", inputFile);
	fscanf( inputFile, "%d", &tempBool);
	hbvInputs.PrEPHasHBVEfficacy = (bool) tempBool;
	readAndSkipPast ( "ARTLineHasHBVEfficacy", inputFile);
	for(i = 0; i < ART_NUM_LINES; ++i){
		fscanf( inputFile, "%d", &tempBool);
		hbvInputs.ARTRegimenHasHBVEfficacy[i] = (bool) tempBool;
	}
	
	readAndSkipPast("ProvideTreatment", inputFile);
	for(i = 0; i < HBV_POS_NUM; i++){
		fscanf( inputFile, "%d", &tempBool);
		hbvInputs.provideHBVTreatment[i] = (bool) tempBool;
	}
	readAndSkipPast2("ProbTreatmentLine", "NoFib", inputFile);
	for(i = 0; i < HBV_REGIMENS_NUM; i++){
		fscanf( inputFile, "%lf", &(hbvInputs.probTreatmentLine[HBV_POS_NO_FIB][i]));
	}
	readAndSkipPast2("ProbTreatmentLine", "Fib", inputFile);
	for(i = 0; i < HBV_REGIMENS_NUM; i++){
		fscanf( inputFile, "%lf", &(hbvInputs.probTreatmentLine[HBV_POS_FIB][i]));
	}
	readAndSkipPast2("ProbTreatmentLine", "Cirr", inputFile);
	for(i = 0; i < HBV_REGIMENS_NUM; i++){
		fscanf( inputFile, "%lf", &(hbvInputs.probTreatmentLine[HBV_POS_CIRRHOSIS][i]));
	}
	readAndSkipPast2("ProbTreatmentLine", "HCC", inputFile);
	for(i = 0; i < HBV_REGIMENS_NUM; i++){
		fscanf( inputFile, "%lf", &(hbvInputs.probTreatmentLine[HBV_POS_HCC][i]));
	}
	readAndSkipPast2("ProbTreatmentLine", "ESLD", inputFile);
	for(i = 0; i < HBV_REGIMENS_NUM; i++){
		fscanf( inputFile, "%lf", &(hbvInputs.probTreatmentLine[HBV_POS_ESLD][i]));
	}
	readAndSkipPast("UseHBVLTFU", inputFile);
	fscanf(inputFile, "%d", &tempBool);
	hbvInputs.useHBVLTFU = (bool) tempBool;
 	readAndSkipPast("IntegratedHBVClinic", inputFile);
	fscanf(inputFile, "%d", &tempBool);
	hbvInputs.integratedHBVHIVClinic = (bool) tempBool;
	for(i = 0; i < 2; ++i){
		sprintf(tmpBuf, "ProbHBVLTFU_T%d", i+1);
		readAndSkipPast(tmpBuf, inputFile);
		for(j = 0; j < HBV_NUM_STATES+1; ++j){
			fscanf(inputFile, "%lf", &(hbvInputs.probHBVLTFU[i][j]));
		}
	}
	readAndSkipPast("MinMonthsHBVLTFU", inputFile);
	fscanf(inputFile, "%d", &(hbvInputs.minMonthsHBVLTFU));
	assert(hbvInputs.minMonthsHBVLTFU >= 2);
	readAndSkipPast("HBVLTFUStages", inputFile);
	fscanf(inputFile, "%d %d", &(hbvInputs.HBVLTFUStageBounds[0]), &(hbvInputs.HBVLTFUStageBounds[1]));
	
	for(i = 0; i < 3; ++i){
		sprintf(tmpBuf, "ProbHBVRTC_T%d", i+1);
		readAndSkipPast(tmpBuf, inputFile);
		for(j = 0; j < HBV_NUM_STATES+1; ++j){
			fscanf(inputFile, "%lf", &(hbvInputs.probHBVRTC[i][j]));
		}
	}
	//Drugs with efficacy against HBV - adjusting for the fact that the input sheet shows PrEP and ART before the 5 regimens but our enum has them at the end for ease of access
	const int txIndices[HBV_NUM_TREATMENTS] = {5, 0, 1, 2, 3, 4, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15};
	for (i = 0; i < HBV_NUM_TREATMENTS; ++i) {
		// Adjusting index before read-in
		int txType = txIndices[i];

		HBVInputs::HBVTreatment &hbvTreat = hbvInputs.HBVTreatments[txType];
		sprintf(tmpBuf, "%sStage1Duration", HBV_TREAT_TYPE_STRS[txType]);
		readAndSkipPast( tmpBuf, inputFile );
		fscanf( inputFile, "%d", &(hbvTreat.stage1Duration));
		sprintf(tmpBuf, "%sCosts", HBV_TREAT_TYPE_STRS[txType]);
		readAndSkipPast( tmpBuf, inputFile);
		fscanf( inputFile, "%lf %lf", &(hbvTreat.costInitial), &(hbvTreat.costMonthly));
		sprintf(tmpBuf, "%sInfectionMult", HBV_TREAT_TYPE_STRS[txType]);
		readAndSkipPast2( tmpBuf, "Stage1", inputFile );
		fscanf( inputFile, "%lf", &(hbvTreat.rateMultHBVInfectionHIVNeg[0]));
		for (j = CD4_NUM_STRATA - 1; j >= 0; --j) {
			fscanf( inputFile, "%lf", &(hbvTreat.rateMultHBVInfectionHIVPos[j][0]));
		}
		readAndSkipPast2( tmpBuf, "Stage2", inputFile );
		fscanf( inputFile, "%lf", &(hbvTreat.rateMultHBVInfectionHIVNeg[1]));
		for (j = CD4_NUM_STRATA - 1; j >= 0; --j) {
			fscanf( inputFile, "%lf", &(hbvTreat.rateMultHBVInfectionHIVPos[j][1]));
		}
		
		sprintf(tmpBuf, "%sFibMult", HBV_TREAT_TYPE_STRS[txType]); 
		readAndSkipPast( tmpBuf, inputFile );
		fscanf( inputFile, "%lf %lf", &(hbvTreat.noFibToFibTreatMult[0]), &(hbvTreat.noFibToFibTreatMult[1]));
		sprintf(tmpBuf, "%sFibToCirrMult", HBV_TREAT_TYPE_STRS[txType]); 
		readAndSkipPast( tmpBuf, inputFile );
		fscanf( inputFile, "%lf %lf", &(hbvTreat.fibToCirrTreatMult[0]), &(hbvTreat.fibToCirrTreatMult[1]));
		sprintf(tmpBuf, "%sFibToHCCMult", HBV_TREAT_TYPE_STRS[txType]); 
		readAndSkipPast( tmpBuf, inputFile );
		fscanf( inputFile, "%lf %lf", &(hbvTreat.fibToHCCTreatMult[0]), &(hbvTreat.fibToHCCTreatMult[1]));
		sprintf(tmpBuf, "%sCirrToESLDMult", HBV_TREAT_TYPE_STRS[txType]);
		readAndSkipPast( tmpBuf, inputFile );
		fscanf( inputFile, "%lf %lf", &(hbvTreat.cirrhosisToESLDTreatMult[0]), &(hbvTreat.cirrhosisToESLDTreatMult[1]));
		sprintf(tmpBuf, "%sHCCToESLDMult", HBV_TREAT_TYPE_STRS[txType]);
		readAndSkipPast( tmpBuf, inputFile );
		fscanf( inputFile, "%lf %lf", &(hbvTreat.HCCtoESLDTreatMult[0]), &(hbvTreat.HCCtoESLDTreatMult[1]));
		sprintf(tmpBuf, "%sHepFlareMult_T1", HBV_TREAT_TYPE_STRS[txType]);
		readAndSkipPast2(tmpBuf, "HIV_Neg", inputFile);
		for(j = 0; j < HBV_POS_NUM; ++j){
			fscanf( inputFile, "%lf", &(hbvTreat.treatMultHepFlareHIVNeg[j][0]));
		}
		for (k = CD4_NUM_STRATA - 1; k >= 0; --k) {
			readAndSkipPast2(tmpBuf, CD4_STRATA_STRS[k], inputFile);
			for(j = 0; j < HBV_POS_NUM; ++j){
				fscanf( inputFile, "%lf", &(hbvTreat.treatMultHepFlareHIVPos[k][j][0]));
			}
		}

		sprintf(tmpBuf, "%sHepFlareMult_T2", HBV_TREAT_TYPE_STRS[txType]);
		readAndSkipPast2(tmpBuf, "HIV_Neg", inputFile);
		for(j = 0; j < HBV_POS_NUM; ++j){
			fscanf( inputFile, "%lf", &(hbvTreat.treatMultHepFlareHIVNeg[j][1]));
		}
		for (k = CD4_NUM_STRATA - 1; k >= 0; --k) {
			readAndSkipPast2(tmpBuf, CD4_STRATA_STRS[k], inputFile);
			for(j = 0; j < HBV_POS_NUM; ++j){
				fscanf( inputFile, "%lf", &(hbvTreat.treatMultHepFlareHIVPos[k][j][1]));
			}
		}	

		sprintf(tmpBuf, "%sInterruptMult", HBV_TREAT_TYPE_STRS[txType]);
		readAndSkipPast2(tmpBuf, "HepFlare", inputFile);
		for(j = 0; j < HBV_POS_NUM; j++){
			fscanf( inputFile, "%lf", &(hbvTreat.treatInterruptFlareMult[j]));
		}
		sprintf(tmpBuf, "%sInterruptMultDecay", HBV_TREAT_TYPE_STRS[txType]);
		readAndSkipPast2(tmpBuf, "HepFlare", inputFile);
		for(j = 0; j < HBV_POS_NUM; j++){
			fscanf( inputFile, "%d", &(hbvTreat.treatInterruptDecayPeriod[j]));
		}
		sprintf(tmpBuf, "%sDecayExponent_InterruptMult", HBV_TREAT_TYPE_STRS[txType]);
		readAndSkipPast( tmpBuf, inputFile );
		fscanf( inputFile, "%lf", &(hbvTreat.decayExponentFlareMult));
		sprintf(tmpBuf, "%sMthsToFlareRisk", HBV_TREAT_TYPE_STRS[txType]);
		readAndSkipPast( tmpBuf, inputFile );
		fscanf( inputFile, "%d", &(hbvTreat.minMthsToFlareRisk));

		sprintf(tmpBuf, "%sHepFlareMortMult", HBV_TREAT_TYPE_STRS[txType]);
		readAndSkipPast( tmpBuf, inputFile );
		fscanf( inputFile, "%lf %lf", &(hbvTreat.treatMultHepFlareMort[0]), &(hbvTreat.treatMultHepFlareMort[1]));
		sprintf(tmpBuf, "%sHBVMortMult", HBV_TREAT_TYPE_STRS[txType]);
		readAndSkipPast2( tmpBuf, "HIV_Neg", inputFile);
		fscanf( inputFile, "%lf %lf", &(hbvTreat.treatMultHBVMortHIVNeg[0]),&(hbvTreat.treatMultHBVMortHIVNeg[1]) );
		for (j = CD4_NUM_STRATA - 1; j >= 0; --j) {
			readAndSkipPast2( tmpBuf, CD4_STRATA_STRS[j], inputFile);
			fscanf( inputFile, "%lf %lf", &(hbvTreat.treatMultHBVMortHIVPos[j][0]), &(hbvTreat.treatMultHBVMortHIVPos[j][1]));
		}
		sprintf(tmpBuf, "%sHBsAgLossProb", HBV_TREAT_TYPE_STRS[txType]);
		readAndSkipPast( tmpBuf, inputFile );
		fscanf( inputFile, "%lf %lf", &(hbvTreat.probHBsAgLossOnTreatment[0]), &(hbvTreat.probHBsAgLossOnTreatment[1]));
	}	
	//HBV treatment regimen toxicity
	for (int regNum = 0; regNum < HBV_REGIMENS_NUM; regNum++) {
		HBVInputs::HBVTreatmentToxicity &toxHBVTreat = hbvInputs.HBVTreatTox[regNum];
		sprintf(tmpBuf, "%sToxProbStageBounds", HBV_TREAT_TYPE_STRS[regNum]);
		readAndSkipPast( tmpBuf, inputFile);
		fscanf(inputFile, "%d %d", &(toxHBVTreat.toxicityProbStageBounds[0]), &(toxHBVTreat.toxicityProbStageBounds[1]));
		sprintf(tmpBuf, "%sMonthlyToxProb", HBV_TREAT_TYPE_STRS[regNum]);
		readAndSkipPast2( tmpBuf, "Major", inputFile);
		for( i = 0; i < 3; i++){
			fscanf(inputFile, "%lf", &(toxHBVTreat.majorToxicityProb[i]));
		}
		sprintf(tmpBuf, "%sMonthlyToxProb", HBV_TREAT_TYPE_STRS[regNum]);
		readAndSkipPast2( tmpBuf, "Minor", inputFile);
		for( i = 0; i < 3; i++){
			fscanf(inputFile, "%lf", &(toxHBVTreat.minorToxicityProb[i]));
		}
		sprintf(tmpBuf, "%sToxDurationMean", HBV_TREAT_TYPE_STRS[regNum]);
		readAndSkipPast( tmpBuf, inputFile);
		fscanf(inputFile, "%lf %lf", &(toxHBVTreat.majorToxDurationMean), &(toxHBVTreat.minorToxDurationMean));
		sprintf(tmpBuf, "%sToxDurationSD", HBV_TREAT_TYPE_STRS[regNum]);
		readAndSkipPast( tmpBuf, inputFile);
		fscanf(inputFile, "%lf %lf", &(toxHBVTreat.majorToxDurationSD), &(toxHBVTreat.minorToxDurationSD));
		sprintf(tmpBuf, "%sToxStopsAtRegimenStop", HBV_TREAT_TYPE_STRS[regNum]);
		readAndSkipPast( tmpBuf, inputFile);
		fscanf(inputFile, "%d", &tempBool);
		toxHBVTreat.majToxStopsAtTreatmentStop = (bool) tempBool;
		fscanf(inputFile, "%d", &tempBool);
		toxHBVTreat.minToxStopsAtTreatmentStop = (bool) tempBool;
		sprintf(tmpBuf, "%sToxCosts", HBV_TREAT_TYPE_STRS[regNum]);
		readAndSkipPast( tmpBuf, inputFile);
		fscanf(inputFile, "%lf %lf", &(toxHBVTreat.majorToxCost), &(toxHBVTreat.minorToxCost));
		sprintf(tmpBuf, "%sToxQoL", HBV_TREAT_TYPE_STRS[regNum]);
		readAndSkipPast( tmpBuf, inputFile);
		fscanf(inputFile, "%lf %lf", &(toxHBVTreat.majorToxQoLMod), &(toxHBVTreat.minorToxQoLMod));
		sprintf(tmpBuf, "%sMajToxDeathProb", HBV_TREAT_TYPE_STRS[regNum]);
		readAndSkipPast( tmpBuf, inputFile);
		fscanf(inputFile, "%lf", &(toxHBVTreat.probDeathMajorToxicity));
		sprintf(tmpBuf, "%sSwitchAtMajorToxToLine", HBV_TREAT_TYPE_STRS[regNum]);
		readAndSkipPast( tmpBuf, inputFile);
		fscanf(inputFile, "%d", &(toxHBVTreat.nextLineAfterTox));
	}	
	
} /* end readHBVInputs */


/* readQOLInputs reads data from the QOL tab of the input sheet */
void SimContext::readQOLInputs() {
	int i, j, tempInt;

	// read in routine QOL, which is the base QoL for HIV+ detected patients 
	for ( j = 0; j < HIST_EXT_NUM; ++j ) {
		if (j == HIST_EXT_MILD){
			for ( i = CD4_NUM_STRATA - 1; i >= 0; --i )
				qolInputs.routineCareQOL[i][j] = qolInputs.routineCareQOL[i][HIST_EXT_N];
		}
		else{
			readAndSkipPast( "QOLRoutine", inputFile );
			readAndSkipPast( HIST_OI_CATS_STRS[j], inputFile );
			for ( i = CD4_NUM_STRATA - 1; i >= 0; --i )
			fscanf( inputFile, "%lf", &(qolInputs.routineCareQOL[i][j]) );
		}
	}
	
	// read in acute OI QOL
	readAndSkipPast( "QOLAcuteOI", inputFile );
	for ( i = 0; i < OI_NUM; ++i )
		fscanf( inputFile, "%lf", &(qolInputs.acuteOIQOL[i]) );
	// read in death QOL
	readAndSkipPast( "QOLDeath", inputFile );
	for ( i = 0; i < DTH_NUM_CAUSES_BASIC; ++i )
		fscanf( inputFile, "%lf", &(qolInputs.deathBasicQOL[i]) );

	// read in background QOL, applied to all patients regardless of HIV status
	readAndSkipPast( "QOLBackgroundMale", inputFile );
	for (i = 0; i < AGE_YRS; i++) {
		fscanf(inputFile, "%lf", &(qolInputs.backgroundQOL[GENDER_MALE][i]));
	}
	readAndSkipPast( "QOLBackgroundFemale", inputFile );
	for (i = 0; i < AGE_YRS; i++) {
		fscanf(inputFile, "%lf", &(qolInputs.backgroundQOL[GENDER_FEMALE][i]));
	}
	readAndSkipPast("QOLCalculationType", inputFile);
	fscanf(inputFile,"%d",&tempInt);
	qolInputs.QOLCalculationType = (QOL_CALC_TYPE) tempInt;
} /* end readQOLInputs */

/* readHIVTestInputs reads data from the HIVTest tab of the input sheet */
void SimContext::readHIVTestInputs() {
	char buffer[256];
	int i, j, k, tempBool;

	// read in enable HIV testing module
	readAndSkipPast( "EnableHIVtest", inputFile );
	fscanf( inputFile, "%d", &tempBool);
	testingInputs.enableHIVTesting = (bool) tempBool;
	// read in HIV test available
	readAndSkipPast( "HIVtestAvail", inputFile );
	fscanf( inputFile, "%d", &tempBool);
	testingInputs.HIVTestAvailable = (bool) tempBool;
	//read in whether to enable PrEP - if Dynamic Transmission is enabled, the warmup run inputs for enabling/disabling PrEP override the HIVTest tab ones; see also ConsoleMain.cpp
	readAndSkipPast( "PrEPEnable", inputFile );
	fscanf( inputFile, "%d", &tempBool);
	if(cohortInputs.useDynamicTransm){
		testingInputs.enablePrEP = cohortInputs.usePrEPDuringWarmup;
	}
	else{
		testingInputs.enablePrEP = (bool) tempBool;
	}

	//read in CD4 test available
	readAndSkipPast( "CD4testAvail", inputFile );
	fscanf( inputFile, "%d", &tempBool);
	testingInputs.CD4TestAvailable = (bool) tempBool;
	// read in whether to use alt HIV+ stopping rule
	readAndSkipPast( "AltStopRuleEnable", inputFile );
	fscanf( inputFile, "%d", &tempBool);
	testingInputs.useAlternateStoppingRule = (bool) tempBool;
	if (testingInputs.enableHIVTesting != true)
		testingInputs.useAlternateStoppingRule = false;
	readAndSkipPast( "AltStopRuleTotHIV", inputFile );
	fscanf( inputFile, "%ld", &testingInputs.totalCohortsWithHIVPositiveLimit );
	readAndSkipPast( "AltStopRuleTotCohort", inputFile );
	fscanf( inputFile, "%ld", &testingInputs.totalCohortsLimit );

    // read in HIV incidence age bins
	readAndSkipPast( "IncidenceAgeBins", inputFile );
	readAndSkipPast( "EndYr", inputFile );
	for (i = 0; i < AGE_CAT_HIV_INC; ++i) {
		fscanf( inputFile, "%d", &(testingInputs.HIVIncAgeBounds[i]));
	}

	// read in distribution of HIV patient states
	readAndSkipPast( "HIVdistNeg", inputFile );
	fscanf( inputFile, "%lf", &(testingInputs.initialHIVDistribution[HIV_INF_NEG]) );
	readAndSkipPast( "HIVdistPosAcute", inputFile );
	fscanf( inputFile, "%lf", &(testingInputs.initialHIVDistribution[HIV_INF_ACUTE_SYN]) );
	readAndSkipPast( "HIVdistPosChr", inputFile );
	fscanf( inputFile, "%lf", &(testingInputs.initialHIVDistribution[HIV_INF_ASYMP_CHR_POS]) );
	testingInputs.initialHIVDistribution[HIV_INF_SYMP_CHR_POS] = 0.0;

	readAndSkipPast( "HIVNegRiskDist", inputFile );
	fscanf( inputFile, "%lf %lf", &(testingInputs.initialRiskDistribution[HIV_BEHAV_HI]),&(testingInputs.initialRiskDistribution[HIV_BEHAV_LO]) );

	// read in distribution of inital CD4s and HVLs for acute HIV infections
	readAndSkipPast( "HIVacuteCD4dist", inputFile );
	fscanf( inputFile, "%lf %lf", &(testingInputs.initialAcuteCD4DistributionMean),
		&(testingInputs.initialAcuteCD4DistributionStdDev) );
	readAndSkipPast2( "HIVacuteHVLdist", "OffPrEP", inputFile );
	for ( k = HVL_NUM_STRATA - 1; k >= 0; --k ) {
		fscanf( inputFile, "%lf", &(testingInputs.initialAcuteHVLDistribution[0][0][k]) );
		for (i = 1; i < CD4_NUM_STRATA; ++i)
			testingInputs.initialAcuteHVLDistribution[0][i][k] = testingInputs.initialAcuteHVLDistribution[0][0][k];
	}
	readAndSkipPast2( "HIVacuteHVLdist", "OnPrEP", inputFile );
	for ( k = HVL_NUM_STRATA - 1; k >= 0; --k ) {
		fscanf( inputFile, "%lf", &(testingInputs.initialAcuteHVLDistribution[1][0][k]) );
		for (i = 1; i < CD4_NUM_STRATA; ++i)
			testingInputs.initialAcuteHVLDistribution[1][i][k] = testingInputs.initialAcuteHVLDistribution[1][0][k];
	}

	// read in monthly HIV infection rate for HIV neg's
	readAndSkipPast( "HIVmthIncidMale", inputFile );
	readAndSkipPast( "hiRisk", inputFile );
	for (i = 0; i < AGE_CAT_HIV_INC; ++i) {
		fscanf( inputFile, "%lf", &(testingInputs.probHIVInfection[GENDER_MALE][i][HIV_BEHAV_HI]));
	}
	readAndSkipPast( "HIVmthIncidMale", inputFile );
	readAndSkipPast( "loRisk", inputFile );
	for (i = 0; i < AGE_CAT_HIV_INC; ++i) {
		fscanf( inputFile, "%lf", &(testingInputs.probHIVInfection[GENDER_MALE][i][HIV_BEHAV_LO]));
	}
	readAndSkipPast( "HIVmthIncidFemale", inputFile );
	readAndSkipPast( "hiRisk", inputFile );
	for (i = 0; i < AGE_CAT_HIV_INC; ++i) {
		fscanf( inputFile, "%lf", &(testingInputs.probHIVInfection[GENDER_FEMALE][i][HIV_BEHAV_HI]));
	}
	readAndSkipPast( "HIVmthIncidFemale", inputFile );
	readAndSkipPast( "loRisk", inputFile );
	for (i = 0; i < AGE_CAT_HIV_INC; ++i) {
		fscanf( inputFile, "%lf", &(testingInputs.probHIVInfection[GENDER_FEMALE][i][HIV_BEHAV_LO]));
	}
	readAndSkipPast( "IndetResultIncMult", inputFile);
	fscanf( inputFile, "%lf", &(testingInputs.indetResultIncRateMult));

	readAndSkipPast( "UseHIVIncidReductionMult", inputFile );
	fscanf( inputFile, "%d", &tempBool);
	testingInputs.useHIVIncReductionMult = (bool) tempBool;
	readAndSkipPast("HIVIncidReductionMult",inputFile);
	for (int i = 0; i < INC_REDUC_PERIODS_NUM; i++) {
		fscanf(inputFile, "%lf", &(testingInputs.HIVIncReducMultipliers[i]));
	}

	testingInputs.HIVIncReducStageBounds[0] = 1;
	readAndSkipPast("HIVIncidReductionMultBounds",inputFile);
	for (int i = 1; i < INC_REDUC_PERIODS_NUM; i++) {
		fscanf(inputFile, "%d", &(testingInputs.HIVIncReducStageBounds[i]));
	}
	// read in number of mths from acute HIV to chronic HIV state
	readAndSkipPast( "MthsAcuteToChrHIV", inputFile );
	fscanf( inputFile, "%d", &(testingInputs.monthsFromAcuteToChronic) );
	// read in CD4 transitions from HIV acute to chronic
	readAndSkipPast( "MeanCD4ChgAtChrHIVTrans", inputFile );
	for (i = HVL_NUM_STRATA - 1; i >= 0; --i)
		fscanf( inputFile, "%lf", &(testingInputs.CD4ChangeAtChronicHIVMean[i]) );
	readAndSkipPast( "SDevCD4ChgAtChrHIVTrans", inputFile );
	for (i = HVL_NUM_STRATA - 1; i >= 0; --i)
		fscanf( inputFile, "%lf", &(testingInputs.CD4ChangeAtChronicHIVStdDev[i]) );
	// read in HVL transitions from HIV acute to chronic
	for (i = HVL_NUM_STRATA - 1; i >= 0; --i) {
		readAndSkipPast( "HVLDistribAtChrHIVTrans", inputFile );
		readAndSkipPast( HVL_STRATA_STRS[i], inputFile );
		for ( j = HVL_NUM_STRATA - 1; j >= 0; --j )
			fscanf( inputFile, "%lf", &(testingInputs.HVLDistributionAtChronicHIV[i][j]) );
	}
	// read in probability of being initially detected as HIV positive upon model entry
	readAndSkipPast( "HIVdetectAcute", inputFile );
	fscanf( inputFile, "%lf", &(testingInputs.probHIVDetectionInitial[HIV_POS_ACUTE_SYN]));
	readAndSkipPast( "HIVdetectAsympChr", inputFile );
	fscanf( inputFile, "%lf", &(testingInputs.probHIVDetectionInitial[HIV_POS_ASYMP_CHR_POS]));
	readAndSkipPast( "HIVdetectSympChr", inputFile );
	fscanf( inputFile, "%lf", &(testingInputs.probHIVDetectionInitial[HIV_POS_SYMP_CHR_POS]));

	// read in probability that someone who hasn't been detected gets detected when they get a particular OI
	readAndSkipPast( "HIVProbDetAtOI", inputFile );
	for (i = 0; i < OI_NUM; ++i) {
		fscanf( inputFile, "%lf", &(testingInputs.probHIVDetectionWithOI[i]) );
	}
	// read in probability that someone who has been detected by a particular OI will subsequently link to HIV care
	readAndSkipPast( "HIVProbLinkAtOIDet", inputFile );
	for (i = 0; i < OI_NUM; ++i) {
		fscanf( inputFile, "%lf", &(testingInputs.probLinkToCareWithOIDet[i]) );
	}
	// read in monthly costs and QOL for special undet HIV+ states
	readAndSkipPast( "HIVundetCD4Cost", inputFile );
	for (i = CD4_NUM_STRATA - 1; i >= 0; --i)
		fscanf( inputFile, "%lf", &(testingInputs.monthCostHIVUndetected[i]) );
	readAndSkipPast( "HIVundetCD4QOL", inputFile );
	for (i = CD4_NUM_STRATA - 1; i >= 0; --i)
		fscanf( inputFile, "%lf", &(testingInputs.monthQOLHIVUndetected[i]) );	

	// read in death costs for special HIV- and undet HIV+ states
	readAndSkipPast( "HIVnegDthCost", inputFile );
	fscanf( inputFile, "%lf", &(testingInputs.deathCostHIVNegative) );
	readAndSkipPast( "HIVundetHIVDthCost", inputFile );
	fscanf( inputFile, "%lf", &(testingInputs.HIVDeathCostHIVUndetected) );
	readAndSkipPast( "HIVundetBgMortDthCost", inputFile );
	fscanf( inputFile, "%lf", &(testingInputs.backgroundMortDeathCostHIVUndetected) );

	// read in death QOLs for special HIV- and undet HIV+ states
	readAndSkipPast( "HIVnegDthQOL", inputFile );
	fscanf( inputFile, "%lf", &(testingInputs.deathQOLHIVNegative) );
	readAndSkipPast( "HIVundetHIVDthQOL", inputFile );
	fscanf( inputFile, "%lf", &(testingInputs.HIVDeathQOLHIVUndetected) );
	readAndSkipPast( "HIVundetBgMortDthQOL", inputFile );
	fscanf( inputFile, "%lf", &(testingInputs.backgroundMortDeathQOLHIVUndetected) );

	// read in PrEP inputs
	readAndSkipPast( "PrEPInitDist", inputFile );
	for (i = 0; i < HIV_BEHAV_NUM; ++i)
		fscanf( inputFile, "%lf", &(testingInputs.PrEPInitialDistribution[i]));
	
	readAndSkipPast( "PrEPJoinAfterRollout", inputFile );
	for (i = 0; i < HIV_BEHAV_NUM; ++i){
		fscanf( inputFile, "%d", &tempBool);
		testingInputs.PrEPAfterRollout[i] = (bool) tempBool;
	}

	readAndSkipPast( "PrEPCoverage", inputFile );
	for (i = 0; i < HIV_BEHAV_NUM; ++i)
		fscanf( inputFile, "%lf", &(testingInputs.PrEPCoverage[i]));
	readAndSkipPast( "PrEPDuration", inputFile );
	for (i = 0; i < HIV_BEHAV_NUM; ++i)
		fscanf( inputFile, "%d", &(testingInputs.PrEPRolloutDuration[i]));
	readAndSkipPast( "PrEPShape", inputFile );
	for (i = 0; i < HIV_BEHAV_NUM; ++i)
		fscanf( inputFile, "%lf", &(testingInputs.PrEPShape[i]));
	readAndSkipPast( "PrEPDoseDuration", inputFile );
	fscanf( inputFile, "%d", &(testingInputs.doseFreqPrEP));
	readAndSkipPast( "PrEPDecayPeriod", inputFile );
	fscanf( inputFile, "%d", &(testingInputs.decayPeriodPrEP));
	readAndSkipPast( "PrEPHIVtestFreq", inputFile );
	for (i = 0; i < HIV_BEHAV_NUM; ++i)
		fscanf( inputFile, "%d", &(testingInputs.PrEPHIVTestFreq[i]));
	readAndSkipPast( "PrEPHIVtestAcceptProb", inputFile );
	for (i = 0; i < HIV_BEHAV_NUM; ++i)
		fscanf( inputFile, "%lf", &(testingInputs.PrEPHIVTestAcceptProb[i]));
	
    readAndSkipPast( "PrEPStartupCost", inputFile );
	for (i = 0; i < HIV_BEHAV_NUM; ++i)
		fscanf( inputFile, "%lf", &(testingInputs.costPrEPInitial[i]));
	readAndSkipPast( "PrEPRoutineCost", inputFile );
	for (i = 0; i < HIV_BEHAV_NUM; ++i)
		fscanf( inputFile, "%lf", &(testingInputs.costPrEPRoutine[i]));
	readAndSkipPast( "PrEPQoLMod", inputFile );
	for (i = 0; i < HIV_BEHAV_NUM; ++i)
		fscanf( inputFile, "%lf", &(testingInputs.PrEPQOL[i]));
	readAndSkipPast( "PrepCostOutcomes", inputFile);
	for (i = 0; i < 2; ++i)
		fscanf( inputFile, "%lf", &(testingInputs.responseThresholdPrEP[PREP_OUTCOME_COST][i]));
	fscanf(inputFile, "%lf", &(testingInputs.propPrepCostNonResponders));
	
	readAndSkipPast( "PrepPropRespBaseline", inputFile );
	fscanf(inputFile, "%lf %lf", &(testingInputs.prepAdherenceBaselineLogitMean), &(testingInputs.prepAdherenceBaselineLogitStdDev));
	readAndSkipPast( "PrepPropRespFemale", inputFile );
	fscanf(inputFile, "%lf", &(testingInputs.prepAdherenceFemale));
	readAndSkipPast( "PrepPropRespHiRisk", inputFile );
	fscanf(inputFile, "%lf", &(testingInputs.prepAdherenceHighRisk));
	readAndSkipPast( "PrepPropRespAge", inputFile );
	for (i = 0; i < AGE_CAT_HIV_INC; ++i) {
		fscanf(inputFile, "%lf", &(testingInputs.prepAdherenceAge[i]));
	}
	
	readAndSkipPast( "PrepIncidMale", inputFile );
	readAndSkipPast( "hiRisk", inputFile );
	for (i = 0; i < AGE_CAT_HIV_INC; ++i) {
		fscanf( inputFile, "%lf", &(testingInputs.PrEPIncidence[GENDER_MALE][i][HIV_BEHAV_HI]));
	}
	readAndSkipPast( "PrepIncidMale", inputFile );
	readAndSkipPast( "loRisk", inputFile );
	for (i = 0; i < AGE_CAT_HIV_INC; ++i) {
		fscanf( inputFile, "%lf", &(testingInputs.PrEPIncidence[GENDER_MALE][i][HIV_BEHAV_LO]));
	}
	
	readAndSkipPast( "PrepIncidFemale", inputFile );
	readAndSkipPast( "hiRisk", inputFile );
	for (i = 0; i < AGE_CAT_HIV_INC; ++i) {
		fscanf( inputFile, "%lf", &(testingInputs.PrEPIncidence[GENDER_FEMALE][i][HIV_BEHAV_HI]));
	}
	readAndSkipPast( "PrepIncidFemale", inputFile );
	readAndSkipPast( "loRisk", inputFile );
	for (i = 0; i < AGE_CAT_HIV_INC; ++i) {
		fscanf( inputFile, "%lf", &(testingInputs.PrEPIncidence[GENDER_FEMALE][i][HIV_BEHAV_LO]));
	}

	readAndSkipPast( "PrepEffOutcomes", inputFile);
	for (i = 0; i < 2; ++i){
		fscanf( inputFile, "%lf", &(testingInputs.responseThresholdPrEP[PREP_OUTCOME_EFF][i]));
	}
	fscanf(inputFile, "%lf", &(testingInputs.responseExponentPrEPEff));
	readAndSkipPast( "PrepDecayDecrement", inputFile);
	fscanf( inputFile, "%lf %lf", &(testingInputs.decayDecrementMean), &(testingInputs.decayDecrementStdDev));
	readAndSkipPast( "PrepResist", inputFile);
	fscanf( inputFile, "%lf", &(testingInputs.responseThresholdPrEP[PREP_OUTCOME_RESIST][1]));
	// For resistance, there is only one threshold below which they have no risk of resistance
	testingInputs.responseThresholdPrEP[PREP_OUTCOME_RESIST][0] = testingInputs.responseThresholdPrEP[PREP_OUTCOME_RESIST][1];
	fscanf(inputFile, "%lf", &(testingInputs.prepResistancePenalty));
	readAndSkipPast( "PropEligibleForINSTI", inputFile);
	fscanf(inputFile, "%lf", &(testingInputs.propINSTIEligible));
	readAndSkipPast( "PrepPropRespBounds", inputFile);
	for (i = PREP_HET_NUM_STRATA-2; i >= 0; --i){
		fscanf( inputFile, "%lf", &(testingInputs.prepResponseStrataBounds[i]));
	}
	readAndSkipPast( "PostPrepPropRespMean", inputFile);
	for (i = 0; i < PREP_HET_NUM_STRATA; i++){
		fscanf( inputFile, "%lf", &(testingInputs.postPrepResponseBaselineLogitMean[i]));
	}
	readAndSkipPast( "PostPrepPropRespSD", inputFile);
	for (i = 0; i < PREP_HET_NUM_STRATA; i++){
		fscanf( inputFile, "%lf", &(testingInputs.postPrepResponseBaselineLogitStdDev[i]));
	}

	readAndSkipPast( "PrepLTFUThreshold", inputFile);
	fscanf( inputFile, "%d", &(testingInputs.PrEPLTFURiskThreshold));
	for(i = 0; i < PREP_DROPOUT_NUM-2; i++){
		sprintf( buffer, "Period%d", i );
		readAndSkipPast2( "PrepLTFUOutcomes", buffer, inputFile);
		fscanf( inputFile, "%lf %lf %lf %lf", &(testingInputs.responseThresholdPrEPLTFU[i][0]), &(testingInputs.responseThresholdPrEPLTFU[i][1]), &(testingInputs.responseValuePrEPLTFU[i][0]), &(testingInputs.responseValuePrEPLTFU[i][1]));
	}
	readAndSkipPast2( "PrepLTFUOutcomes", "PostMinorTox", inputFile);
	fscanf( inputFile, "%lf %lf %lf %lf", &(testingInputs.responseThresholdPrEPLTFU[PREP_DROPOUT_MINTOX][0]), &(testingInputs.responseThresholdPrEPLTFU[PREP_DROPOUT_MINTOX][1]), &(testingInputs.responseValuePrEPLTFU[PREP_DROPOUT_MINTOX][0]), &(testingInputs.responseValuePrEPLTFU[PREP_DROPOUT_MINTOX][1]));

	readAndSkipPast2( "PrepLTFUOutcomes", "IndetHIVStatus", inputFile);
	fscanf( inputFile, "%lf %lf %lf %lf", &(testingInputs.responseThresholdPrEPLTFU[PREP_DROPOUT_INDET][0]), &(testingInputs.responseThresholdPrEPLTFU[PREP_DROPOUT_INDET][1]), &(testingInputs.responseValuePrEPLTFU[PREP_DROPOUT_INDET][0]), &(testingInputs.responseValuePrEPLTFU[PREP_DROPOUT_INDET][1]));
	
	readAndSkipPast( "PrepMinMthsLost", inputFile);
	fscanf( inputFile, "%d", &(testingInputs.PrEPMinMonthsLost));
	readAndSkipPast( "PrepLTFUStageBounds", inputFile);
	fscanf( inputFile, "%d %d", &(testingInputs.PrEPLTFUStageBounds[0]), &(testingInputs.PrEPLTFUStageBounds[1]));
	
	readAndSkipPast( "PrepRTCBackgroundLogit", inputFile);
	for (i = 0; i < PREP_LTFU_STAGE_NUM; ++i){
		fscanf( inputFile, "%lf", &(testingInputs.PrEPRTCBackground[i]));
	}
	readAndSkipPast( "PrepRTCFemaleLogit", inputFile);
	for (i = 0; i < PREP_LTFU_STAGE_NUM; ++i){
		fscanf( inputFile, "%lf", &(testingInputs.PrEPRTCFemale[i]));
	}
	readAndSkipPast( "PrepRTCHiRiskLogit", inputFile);
	for (i = 0; i < PREP_LTFU_STAGE_NUM; ++i){
		fscanf( inputFile, "%lf", &(testingInputs.PrEPRTCHighRisk[i]));
	}

	readAndSkipPast( "PrepToxOutcomes", inputFile);
	for (i = 0; i < 2; ++i){
		fscanf( inputFile, "%lf", &(testingInputs.responseThresholdPrEP[PREP_OUTCOME_TOX][i]));
	}
	readAndSkipPast2( "PrepToxAgeBins", "EndYr", inputFile);
	for (i = 0; i < PREP_AGE_CAT_NUM-1; i++)
		fscanf( inputFile, "%d", &(testingInputs.PrEPToxAgeBounds[i]));
	readAndSkipPast("PrepToxStageBoundsN1", inputFile);
	for  (j = 0; j < PREP_AGE_CAT_NUM; j++){
		fscanf(inputFile, "%d", &(testingInputs.PrEPToxStageBounds[0][j]));
	}
	readAndSkipPast("PrepToxStageBoundsN2", inputFile);
	for  (j = 0; j < PREP_AGE_CAT_NUM; j++){
		fscanf(inputFile, "%d", &(testingInputs.PrEPToxStageBounds[1][j]));
	}
	for( i = 0; i < 3; i++){
		sprintf(buffer, "Stage%d", i + 1);
		readAndSkipPast2("PrepMajorToxProb", buffer, inputFile);
		for  (j = 0; j < PREP_AGE_CAT_NUM; j++){
			fscanf(inputFile, "%lf", &(testingInputs.PrEPMajorToxicityProb[i][j]));
		}
	}
	readAndSkipPast2("PrepMajorToxDuration", "Mean", inputFile);
	for  (j = 0; j < PREP_AGE_CAT_NUM; j++){
		fscanf(inputFile, "%lf", &(testingInputs.PrEPMajorToxDurationMean[j]));
	}
	readAndSkipPast2("PrepMajorToxDuration","StdDev", inputFile);
	for  (j = 0; j < PREP_AGE_CAT_NUM; j++){
		fscanf(inputFile, "%lf", &(testingInputs.PrEPMajorToxDurationSD[j]));
	}
	readAndSkipPast("EndMajToxAtPrepStop", inputFile);
	for  (j = 0; j < PREP_AGE_CAT_NUM; j++){
		fscanf(inputFile, "%d", &tempBool);
		testingInputs.PrEPMajToxStopsAtPrEPStop[j] = (bool) tempBool;
	}
	readAndSkipPast("PrepMajorToxCosts", inputFile);
	for  (j = 0; j < PREP_AGE_CAT_NUM; j++){
		fscanf(inputFile, "%lf", &(testingInputs.PrEPCostMajorTox[j]));
	}
	readAndSkipPast("PrepMajorToxQoL", inputFile);
	for  (j = 0; j < PREP_AGE_CAT_NUM; j++){
		fscanf(inputFile, "%lf", &(testingInputs.PrEPQoLModMajorTox[j]));
	}
	readAndSkipPast("PrepMajToxDeathProb", inputFile);
	for  (j = 0; j < PREP_AGE_CAT_NUM; j++){
		fscanf(inputFile, "%lf", &(testingInputs.probDeathMajorPrEPToxicity[j]));
	
	}
	readAndSkipPast("StopPrepAtMajorTox", inputFile);
	for  (j = 0; j < PREP_AGE_CAT_NUM; j++){
		fscanf(inputFile, "%d", &tempBool);
		testingInputs.stopPrEPAtMajorTox[j] = (bool) tempBool;
	}
	for( i = 0; i < 3; i++){
		sprintf(buffer, "Stage%d", i + 1);
		readAndSkipPast2("PrepMinorToxProb", buffer, inputFile);
		for  (j = 0; j < PREP_AGE_CAT_NUM; j++){
			fscanf(inputFile, "%lf", &(testingInputs.PrEPMinorToxicityProb[i][j]));
		}
	}
	readAndSkipPast2("PrepMinorToxDuration", "Mean", inputFile);
	for  (j = 0; j < PREP_AGE_CAT_NUM; j++){
		fscanf(inputFile, "%lf", &(testingInputs.PrEPMinorToxDurationMean[j]));
	}
	readAndSkipPast2("PrepMinorToxDuration","StdDev", inputFile);
	for  (j = 0; j < PREP_AGE_CAT_NUM; j++){
		fscanf(inputFile, "%lf", &(testingInputs.PrEPMinorToxDurationSD[j]));
	}
	readAndSkipPast("EndMinToxAtPrepStop", inputFile);
	for  (j = 0; j < PREP_AGE_CAT_NUM; j++){
		fscanf(inputFile, "%d", &tempBool);
		testingInputs.PrEPMinToxStopsAtPrEPStop[j] = (bool) tempBool;
	}
	readAndSkipPast("PrepMinorToxCosts", inputFile);
	for  (j = 0; j < PREP_AGE_CAT_NUM; j++){
		fscanf(inputFile, "%lf", &(testingInputs.PrEPCostMinorTox[j]));
	}
	readAndSkipPast("PrepMinorToxQoL", inputFile);
	for  (j = 0; j < PREP_AGE_CAT_NUM; j++){
		fscanf(inputFile, "%lf", &(testingInputs.PrEPQoLModMinorTox[j]));
	}

	// read in frequency of screening and stop age for user-defined HIV tests
	readAndSkipPast( "HIVtestStartAge", inputFile );
	fscanf( inputFile, "%d", &(testingInputs.HIVRegularTestingStartAge) );
	readAndSkipPast( "HIVtestStopAge", inputFile );
	fscanf( inputFile, "%d", &(testingInputs.HIVRegularTestingStopAge) );
	readAndSkipPast( "HIVtestFreqInterval", inputFile );
	for (i = 0; i < HIV_TEST_FREQ_NUM; ++i)
		fscanf( inputFile, "%d", &(testingInputs.HIVTestingInterval[i]) );
	readAndSkipPast( "HIVtestFreqProb", inputFile );
	for (i = 0; i < HIV_TEST_FREQ_NUM; ++i)
		fscanf( inputFile, "%lf", &(testingInputs.HIVTestingProbability[i]) );
	
	// read in enrollment characteristics of user-defined HIV screening program
	for (j = 0; j < TEST_ACCEPT_NUM; ++j) {
		sprintf( buffer, "HIVtestAcceptDist%d", j+1 );
		readAndSkipPast( buffer, inputFile );
		fscanf( inputFile, "%lf %lf %lf %lf %lf",
			&(testingInputs.HIVTestAcceptDistribution[HIV_EXT_INF_NEG_HI][j]),
			&(testingInputs.HIVTestAcceptDistribution[HIV_EXT_INF_NEG_LO][j]),
			&(testingInputs.HIVTestAcceptDistribution[HIV_EXT_INF_ASYMP_CHR_POS][j]),
			&(testingInputs.HIVTestAcceptDistribution[HIV_EXT_INF_SYMP_CHR_POS][j]),
			&(testingInputs.HIVTestAcceptDistribution[HIV_EXT_INF_ACUTE_SYN][j]) );
	}
	for (j = 0; j < TEST_ACCEPT_NUM; ++j) {
		sprintf( buffer, "HIVtestAcceptProb%d", j+1 );
		readAndSkipPast( buffer, inputFile );
		fscanf( inputFile, "%lf %lf %lf %lf %lf",
			&(testingInputs.HIVTestAcceptProb[HIV_EXT_INF_NEG_HI][j]),
			&(testingInputs.HIVTestAcceptProb[HIV_EXT_INF_NEG_LO][j]),
			&(testingInputs.HIVTestAcceptProb[HIV_EXT_INF_ASYMP_CHR_POS][j]),
			&(testingInputs.HIVTestAcceptProb[HIV_EXT_INF_SYMP_CHR_POS][j]),
			&(testingInputs.HIVTestAcceptProb[HIV_EXT_INF_ACUTE_SYN][j]) );
	}
	// read in administration policies for HIV testing program
	readAndSkipPast( "HIVtestRoutineAssays", inputFile );
	fscanf( inputFile, "%d %d", &(testingInputs.routineScreeningAssays[0]), &(testingInputs.routineScreeningAssays[1]));
	readAndSkipPast( "HIVtestARVExposedDef", inputFile );
	fscanf( inputFile, "%d", &(testingInputs.ARVExposureHorizon));
	readAndSkipPast( "HIVtestProbObsvARVExposed", inputFile );
	fscanf( inputFile, "%lf %lf", &(testingInputs.probObservedARV[0]), &(testingInputs.probObservedARV[1]));

	readAndSkipPast( "HIVtestPrePrEPAssays", inputFile );
	fscanf( inputFile, "%d %d", &(testingInputs.prePrEPScreeningAssays[0]), &(testingInputs.prePrEPScreeningAssays[1]));

	// read in costs of user-defined HIV testing program 
	readAndSkipPast( "HIVtestStartupCost", inputFile );
	fscanf( inputFile, "%lf %lf %lf %lf %lf",
		&(testingInputs.HIVTestInitialCost[HIV_EXT_INF_NEG_HI]),
		&(testingInputs.HIVTestInitialCost[HIV_EXT_INF_NEG_LO]),
		&(testingInputs.HIVTestInitialCost[HIV_EXT_INF_ASYMP_CHR_POS]),
		&(testingInputs.HIVTestInitialCost[HIV_EXT_INF_SYMP_CHR_POS]),
		&(testingInputs.HIVTestInitialCost[HIV_EXT_INF_ACUTE_SYN]) );
	readAndSkipPast( "HIVtestNonRetCost", inputFile );
	fscanf( inputFile, "%lf %lf %lf %lf %lf",
		&(testingInputs.HIVTestNonReturnCost[HIV_EXT_INF_NEG_HI]),
		&(testingInputs.HIVTestNonReturnCost[HIV_EXT_INF_NEG_LO]),
		&(testingInputs.HIVTestNonReturnCost[HIV_EXT_INF_ASYMP_CHR_POS]),
		&(testingInputs.HIVTestNonReturnCost[HIV_EXT_INF_SYMP_CHR_POS]),
		&(testingInputs.HIVTestNonReturnCost[HIV_EXT_INF_ACUTE_SYN]) );

	// read in characteristics of user-defined HIV tests
	for( i = 0; i < HIV_NUM_TESTS; i++){
		HIVTestInputs::AdultHIVTest &hivTest = testingInputs.adultHIVTests[i];
		sprintf(buffer,"HIVtest%dNegProb", i);
		readAndSkipPast2( buffer, "NoPrEP", inputFile );
		fscanf( inputFile, "%lf %lf %lf %lf",
			&(hivTest.probNegativeResult[0][HIV_INF_NEG]),
			&(hivTest.probNegativeResult[0][HIV_INF_ASYMP_CHR_POS]),
			&(hivTest.probNegativeResult[0][HIV_INF_SYMP_CHR_POS]),
			&(hivTest.probNegativeResult[0][HIV_INF_ACUTE_SYN]) );
		sprintf(buffer,"HIVtest%dPosProb", i);
		readAndSkipPast2( buffer, "NoPrEP", inputFile );
		fscanf( inputFile, "%lf %lf %lf %lf",
			&(hivTest.probPositiveResult[0][HIV_INF_NEG]),
			&(hivTest.probPositiveResult[0][HIV_INF_ASYMP_CHR_POS]),
			&(hivTest.probPositiveResult[0][HIV_INF_SYMP_CHR_POS]),
			&(hivTest.probPositiveResult[0][HIV_INF_ACUTE_SYN]) );
		sprintf(buffer,"HIVtest%dNegProb", i);
		readAndSkipPast2( buffer, "WithPrEP", inputFile );
		fscanf( inputFile, "%lf %lf %lf %lf",
			&(hivTest.probNegativeResult[1][HIV_INF_NEG]),
			&(hivTest.probNegativeResult[1][HIV_INF_ASYMP_CHR_POS]),
			&(hivTest.probNegativeResult[1][HIV_INF_SYMP_CHR_POS]),
			&(hivTest.probNegativeResult[1][HIV_INF_ACUTE_SYN]) );
		sprintf(buffer,"HIVtest%dPosProb", i);
		readAndSkipPast2( buffer, "WithPrEP", inputFile );
		fscanf( inputFile, "%lf %lf %lf %lf",
			&(hivTest.probPositiveResult[1][HIV_INF_NEG]),
			&(hivTest.probPositiveResult[1][HIV_INF_ASYMP_CHR_POS]),
			&(hivTest.probPositiveResult[1][HIV_INF_SYMP_CHR_POS]),
			&(hivTest.probPositiveResult[1][HIV_INF_ACUTE_SYN]) );
		sprintf(buffer,"HIVtest%dMthsToDetectableHIV", i);
		readAndSkipPast(buffer, inputFile);
		for (j = 0; j < SCREEN_DELAY_NUM; ++j){
			fscanf( inputFile, "%lf", &(hivTest.windowPeriodDist[j]));
		}
		sprintf(buffer,"HIVtest%dRetProb", i);
		readAndSkipPast(buffer, inputFile);
		fscanf( inputFile, "%lf", &(hivTest.returnProb));
		sprintf(buffer,"HIVtest%dRetTime", i);
		readAndSkipPast(buffer, inputFile);
		for (j = 0; j < SCREEN_DELAY_NUM; ++j){
			fscanf( inputFile, "%lf", &(hivTest.returnTimeDist[j]));
		}
		sprintf(buffer,"HIVtest%dIndetTimeMean", i);
		readAndSkipPast( buffer, inputFile);
		fscanf( inputFile, "%lf %lf %lf %lf",
			&(hivTest.indeterminacyDurationMean[HIV_INF_NEG]),
			&(hivTest.indeterminacyDurationMean[HIV_INF_ASYMP_CHR_POS]),
			&(hivTest.indeterminacyDurationMean[HIV_INF_SYMP_CHR_POS]),
			&(hivTest.indeterminacyDurationMean[HIV_INF_ACUTE_SYN]) );
		sprintf(buffer,"HIVtest%dIndetTimeSD", i);
		readAndSkipPast( buffer, inputFile);
		fscanf( inputFile, "%lf %lf %lf %lf",
			&(hivTest.indeterminacyDurationSD[HIV_INF_NEG]),
			&(hivTest.indeterminacyDurationSD[HIV_INF_ASYMP_CHR_POS]),
			&(hivTest.indeterminacyDurationSD[HIV_INF_SYMP_CHR_POS]),
			&(hivTest.indeterminacyDurationSD[HIV_INF_ACUTE_SYN]) );
		sprintf(buffer,"HIVtest%dIndetCostMthly", i);
		readAndSkipPast( buffer, inputFile);
		fscanf( inputFile, "%lf %lf %lf %lf",
			&(hivTest.indeterminacyCostMonthly[HIV_INF_NEG]),
			&(hivTest.indeterminacyCostMonthly[HIV_INF_ASYMP_CHR_POS]),
			&(hivTest.indeterminacyCostMonthly[HIV_INF_SYMP_CHR_POS]),
			&(hivTest.indeterminacyCostMonthly[HIV_INF_ACUTE_SYN]) );
		sprintf(buffer,"HIVtest%dProbPausePrEP", i);
		readAndSkipPast( buffer, inputFile);
		fscanf( inputFile, "%lf", &(hivTest.probPausePrEP));
		sprintf(buffer,"HIVtest%dCost", i);
		readAndSkipPast( buffer, inputFile);
		fscanf( inputFile, "%lf", &(hivTest.performCost));
		sprintf(buffer,"HIVtest%dRetCost", i);
		readAndSkipPast( buffer, inputFile);
		fscanf( inputFile, "%lf", &(hivTest.returnCost[TEST_TRUE_NEG]));
		fscanf( inputFile, "%lf", &(hivTest.returnCost[TEST_TRUE_POS]));
		fscanf( inputFile, "%lf", &(hivTest.returnCost[TEST_INDET]));
		hivTest.returnCost[TEST_FALSE_NEG] = hivTest.returnCost[TEST_TRUE_NEG];
		hivTest.returnCost[TEST_FALSE_POS] = hivTest.returnCost[TEST_TRUE_POS];
		sprintf(buffer,"HIVtest%dRetQOL", i);
		readAndSkipPast( buffer, inputFile);
		fscanf( inputFile, "%lf", &(hivTest.returnQOLMod[TEST_TRUE_NEG]));
		fscanf( inputFile, "%lf", &(hivTest.returnQOLMod[TEST_TRUE_POS]));
		fscanf( inputFile, "%lf", &(hivTest.returnQOLMod[TEST_INDET]));
		hivTest.returnQOLMod[TEST_FALSE_NEG] = hivTest.returnQOLMod[TEST_TRUE_NEG];
		hivTest.returnQOLMod[TEST_FALSE_POS] = hivTest.returnQOLMod[TEST_TRUE_POS];
	} // end reading in the four adult user-defined HIV tests

	//Read in Lab Staging (CD4) characteristics
	readAndSkipPast( "CD4TestAcceptProb", inputFile );
	fscanf( inputFile, "%lf %lf %lf",
			&(testingInputs.CD4TestAcceptProb[HIV_POS_ASYMP_CHR_POS]),
			&(testingInputs.CD4TestAcceptProb[HIV_POS_SYMP_CHR_POS]),
			&(testingInputs.CD4TestAcceptProb[HIV_POS_ACUTE_SYN]));
	readAndSkipPast( "CD4TestRetProb", inputFile );
	fscanf( inputFile, "%lf %lf %lf",
			&(testingInputs.CD4TestReturnProb[HIV_POS_ASYMP_CHR_POS]),
			&(testingInputs.CD4TestReturnProb[HIV_POS_SYMP_CHR_POS]),
			&(testingInputs.CD4TestReturnProb[HIV_POS_ACUTE_SYN]));
	readAndSkipPast( "CD4TestStartupCost", inputFile );
	fscanf( inputFile, "%lf %lf %lf",
			&(testingInputs.CD4TestInitialCost[HIV_POS_ASYMP_CHR_POS]),
			&(testingInputs.CD4TestInitialCost[HIV_POS_SYMP_CHR_POS]),
			&(testingInputs.CD4TestInitialCost[HIV_POS_ACUTE_SYN]));
	readAndSkipPast( "CD4TestCost", inputFile );
	fscanf( inputFile, "%lf %lf %lf",
			&(testingInputs.CD4TestCost[HIV_POS_ASYMP_CHR_POS]),
			&(testingInputs.CD4TestCost[HIV_POS_SYMP_CHR_POS]),
			&(testingInputs.CD4TestCost[HIV_POS_ACUTE_SYN]));
	readAndSkipPast( "CD4TestNonRetCost", inputFile );
	fscanf( inputFile, "%lf %lf %lf",
			&(testingInputs.CD4TestNonReturnCost[HIV_POS_ASYMP_CHR_POS]),
			&(testingInputs.CD4TestNonReturnCost[HIV_POS_SYMP_CHR_POS]),
			&(testingInputs.CD4TestNonReturnCost[HIV_POS_ACUTE_SYN]));
	readAndSkipPast( "CD4TestRetCost", inputFile );
	fscanf( inputFile, "%lf %lf %lf",
			&(testingInputs.CD4TestReturnCost[HIV_POS_ASYMP_CHR_POS]),
			&(testingInputs.CD4TestReturnCost[HIV_POS_SYMP_CHR_POS]),
			&(testingInputs.CD4TestReturnCost[HIV_POS_ACUTE_SYN]));
	readAndSkipPast( "LabStageStdDev", inputFile );
	fscanf( inputFile, "%lf", &(testingInputs.CD4TestStdDevPercentage));
	readAndSkipPast( "LabStageBiasMean", inputFile );
	fscanf( inputFile, "%lf", &(testingInputs.CD4TestBiasMean));
	readAndSkipPast( "LabStageBiasStdDevPerc", inputFile );
	fscanf( inputFile, "%lf", &(testingInputs.CD4TestBiasStdDevPercentage));

	//Read user-defined test Linkage probabilities, with and without observed CD4
	readAndSkipPast2( "HIVtestLinkProb", "LabStaging", inputFile );
	for (i=CD4_NUM_STRATA-1; i >= 0; i--){
		fscanf( inputFile, "%lf", &(testingInputs.probLinkObsvCD4[i]));
	}
	readAndSkipPast2( "HIVtestLinkProb", "NoLabStaging", inputFile );
	fscanf( inputFile, "%lf %lf", &(testingInputs.probLinkNoCD4Test[0]), &(testingInputs.probLinkNoCD4Test[1]));

	readAndSkipPast( "HIVtestBgStartAge", inputFile );
	fscanf( inputFile, "%d",&(testingInputs.HIVBackgroundStartAge));
	
	// read in background HIV testing inputs
	readAndSkipPast( "HIVtestBgAcceptProb", inputFile );
	fscanf( inputFile, "%lf %lf %lf %lf %lf",
		&(testingInputs.HIVBackgroundAcceptProb[HIV_EXT_INF_NEG_HI]),
		&(testingInputs.HIVBackgroundAcceptProb[HIV_EXT_INF_NEG_LO]),
		&(testingInputs.HIVBackgroundAcceptProb[HIV_EXT_INF_ASYMP_CHR_POS]),
		&(testingInputs.HIVBackgroundAcceptProb[HIV_EXT_INF_SYMP_CHR_POS]),
		&(testingInputs.HIVBackgroundAcceptProb[HIV_EXT_INF_ACUTE_SYN])
	);
	readAndSkipPast( "HIVtestBgReturnProb", inputFile );
	fscanf( inputFile, "%lf %lf %lf %lf %lf",
		&(testingInputs.HIVBackgroundReturnProb[HIV_EXT_INF_NEG_HI]),
		&(testingInputs.HIVBackgroundReturnProb[HIV_EXT_INF_NEG_LO]),
		&(testingInputs.HIVBackgroundReturnProb[HIV_EXT_INF_ASYMP_CHR_POS]),
		&(testingInputs.HIVBackgroundReturnProb[HIV_EXT_INF_SYMP_CHR_POS]),
		&(testingInputs.HIVBackgroundReturnProb[HIV_EXT_INF_ACUTE_SYN])
	);
	readAndSkipPast( "HIVtestBgPosProb", inputFile );
	fscanf( inputFile, "%lf %lf %lf %lf %lf",
		&(testingInputs.HIVBackgroundPositiveProb[HIV_EXT_INF_NEG_HI]),
		&(testingInputs.HIVBackgroundPositiveProb[HIV_EXT_INF_NEG_LO]),
		&(testingInputs.HIVBackgroundPositiveProb[HIV_EXT_INF_ASYMP_CHR_POS]),
		&(testingInputs.HIVBackgroundPositiveProb[HIV_EXT_INF_SYMP_CHR_POS]),
		&(testingInputs.HIVBackgroundPositiveProb[HIV_EXT_INF_ACUTE_SYN])
	);
	readAndSkipPast( "HIVtestBgTestCost", inputFile );
	fscanf( inputFile, "%lf %lf %lf %lf %lf",
		&(testingInputs.HIVBackgroundTestCost[HIV_EXT_INF_NEG_HI]),
		&(testingInputs.HIVBackgroundTestCost[HIV_EXT_INF_NEG_LO]),
		&(testingInputs.HIVBackgroundTestCost[HIV_EXT_INF_ASYMP_CHR_POS]),
		&(testingInputs.HIVBackgroundTestCost[HIV_EXT_INF_SYMP_CHR_POS]),
		&(testingInputs.HIVBackgroundTestCost[HIV_EXT_INF_ACUTE_SYN])
	);
	readAndSkipPast( "HIVtestBgTestPosCost", inputFile );
	fscanf( inputFile, "%lf %lf %lf %lf %lf",
		&(testingInputs.HIVBackgroundPositiveCost[HIV_EXT_INF_NEG_HI]),
		&(testingInputs.HIVBackgroundPositiveCost[HIV_EXT_INF_NEG_LO]),
		&(testingInputs.HIVBackgroundPositiveCost[HIV_EXT_INF_ASYMP_CHR_POS]),
		&(testingInputs.HIVBackgroundPositiveCost[HIV_EXT_INF_SYMP_CHR_POS]),
		&(testingInputs.HIVBackgroundPositiveCost[HIV_EXT_INF_ACUTE_SYN])
	);
	readAndSkipPast( "HIVtestBgTestNegCost", inputFile );
	fscanf( inputFile, "%lf %lf %lf %lf %lf",
		&(testingInputs.HIVBackgroundNegativeCost[HIV_EXT_INF_NEG_HI]),
		&(testingInputs.HIVBackgroundNegativeCost[HIV_EXT_INF_NEG_LO]),
		&(testingInputs.HIVBackgroundNegativeCost[HIV_EXT_INF_ASYMP_CHR_POS]),
		&(testingInputs.HIVBackgroundNegativeCost[HIV_EXT_INF_SYMP_CHR_POS]),
		&(testingInputs.HIVBackgroundNegativeCost[HIV_EXT_INF_ACUTE_SYN])
	);
	
	readAndSkipPast( "HIVtestBgLinkProb", inputFile );
	fscanf( inputFile, "%lf",&(testingInputs.HIVBackgroundProbLinkage));
	
	// read in inputs common to both user-defined and background HIV tests
	readAndSkipPast( "HIVtestDetectCost", inputFile );
	fscanf( inputFile, "%lf %lf %lf",
		&(testingInputs.HIVTestDetectionCost[HIV_POS_ASYMP_CHR_POS]),
		&(testingInputs.HIVTestDetectionCost[HIV_POS_SYMP_CHR_POS]),
		&(testingInputs.HIVTestDetectionCost[HIV_POS_ACUTE_SYN]) );
	readAndSkipPast( "AllowFalsePos", inputFile );
	fscanf(inputFile, "%d", &tempBool);
	testingInputs.allowFalsePosInScreening = (bool) tempBool;

} /* end readHIVTestInputs */

/* readPedsInputs reads data from the Peds tab of the input sheet */
void SimContext::readPedsInputs() {
	int i, j, k,tempBool;
	int tempInt;
	char scratch[256];

	// read in enable pediatrics module, initial HIV state, and BF status
	readAndSkipPast("EnablePeds", inputFile);
	fscanf(inputFile, "%d", &tempBool);
	pedsInputs.enablePediatricsModel = (bool) tempBool;

	// read in initial age (mths) distrib
	readAndSkipPast( "InitAgePeds", inputFile );
	fscanf(inputFile,"%lf %lf", &pedsInputs.initialAgeMean, &pedsInputs.initialAgeStdDev);

	//read in maternal characteristics
	readAndSkipPast( "DistMatStat", inputFile );
	for (int i = 0; i < PEDS_MATERNAL_STATUS_NUM; i++)
		fscanf(inputFile,"%lf", &pedsInputs.maternalStatusDistribution[i]);
	readAndSkipPast( "ProbInfectionMom", inputFile );
	for (int i = 0; i < PEDS_MATERNAL_STATUS_NUM; i++)
		fscanf(inputFile,"%lf", &pedsInputs.probMotherIncidentInfection[i]);
	readAndSkipPast( "ProbMatMort", inputFile );
	for (int i = 0; i < PEDS_MATERNAL_STATUS_NUM; i++)
		fscanf(inputFile,"%lf", &pedsInputs.probMaternalDeath[i]);

	readAndSkipPast( "ProbMatStatKnown", inputFile );
	for (int i = 0; i < PEDS_MATERNAL_STATUS_NUM; i++)
		fscanf(inputFile,"%lf", &pedsInputs.probMotherStatusKnownPregnancy[i]);
	readAndSkipPast( "ProbMatStatKnownBF", inputFile );
	for (int i = 0; i < PEDS_MATERNAL_STATUS_NUM; i++)
		fscanf(inputFile,"%lf", &pedsInputs.probMotherStatusBecomeKnown[i]);
	readAndSkipPast( "ProbMomOnARTPreg", inputFile );
	for (int i = 0; i < PEDS_MATERNAL_STATUS_NUM; i++)
		fscanf(inputFile,"%lf", &pedsInputs.probMotherOnARTInitial[i]);
	readAndSkipPast( "ProbMomSuppressed", inputFile );
	for (int i = 0; i < PEDS_MATERNAL_STATUS_NUM; i++)
		fscanf(inputFile,"%lf", &pedsInputs.probMotherOnSuppressedART[i]);

	readAndSkipPast( "ProbMomKnownSuppressed", inputFile );
	for (int i = 0; i < PEDS_MATERNAL_STATUS_NUM; i++)
		fscanf(inputFile,"%lf", &pedsInputs.probMotherKnownSuppressed[i]);
	readAndSkipPast( "ProbMomKnownNotSuppressed", inputFile );
	for (int i = 0; i < PEDS_MATERNAL_STATUS_NUM; i++)
		fscanf(inputFile,"%lf", &pedsInputs.probMotherKnownNotSuppressed[i]);
	readAndSkipPast( "ProbMomLowHVL", inputFile );
	for (int i = 0; i < PEDS_MATERNAL_STATUS_NUM; i++)
		fscanf(inputFile,"%lf", &pedsInputs.probMotherLowHVL[i]);

	readAndSkipPast( "DistEarlyVTHIVIU", inputFile );
	fscanf(inputFile,"%lf", &pedsInputs.propEarlyVTHIVIU);

	readAndSkipPast2( "ProbEarlyVTHIVOnART", "Suppressed", inputFile );
	for (int i = 0; i < PEDS_MATERNAL_STATUS_NUM; i++)
		fscanf(inputFile,"%lf", &pedsInputs.earlyVTHIVDistributionMotherOnArtSuppressed[i]);
	readAndSkipPast2( "ProbEarlyVTHIVOnART", "NotSuppressedLowHVL", inputFile );
	for (int i = 0; i < PEDS_MATERNAL_STATUS_NUM; i++)
		fscanf(inputFile,"%lf", &pedsInputs.earlyVTHIVDistributionMotherOnArtNotSuppressedLowHVL[i]);
	readAndSkipPast2( "ProbEarlyVTHIVOnART", "NotSuppressedHighHVL", inputFile );
	for (int i = 0; i < PEDS_MATERNAL_STATUS_NUM; i++)
		fscanf(inputFile,"%lf", &pedsInputs.earlyVTHIVDistributionMotherOnArtNotSuppressedHighHVL[i]);
	readAndSkipPast( "ProbEarlyVTHIVOffART", inputFile );
	for (int i = 0; i < PEDS_MATERNAL_STATUS_NUM; i++)
		fscanf(inputFile,"%lf", &pedsInputs.earlyVTHIVDistributionMotherOffArt[i]);

	readAndSkipPast2("ProbPPVTHIVOnART", "Suppressed", inputFile);
	for (int i = 0; i < PEDS_MATERNAL_STATUS_NUM; i++)
		fscanf(inputFile,"%lf", &pedsInputs.probVTHIVPPMotherOnARTSuppressed[i]);
	readAndSkipPast2("ProbPPVTHIVOnART", "NotSuppressedLowHVL", inputFile);
	for (int i = 0; i < PEDS_MATERNAL_STATUS_NUM; i++)
		fscanf(inputFile,"%lf", &pedsInputs.probVTHIVPPMotherOnARTNotSuppressedLowHVL[i]);
	readAndSkipPast2("ProbPPVTHIVOnART", "NotSuppressedHighHVL", inputFile);
	for (int i = 0; i < PEDS_MATERNAL_STATUS_NUM; i++)
		fscanf(inputFile,"%lf", &pedsInputs.probVTHIVPPMotherOnARTNotSuppressedHighHVL[i]);

	readAndSkipPast2("ProbPPVTHIVOffART", "EBF", inputFile);
	for (int i = 0; i < PEDS_MATERNAL_STATUS_NUM; i++){
		fscanf(inputFile,"%lf", &pedsInputs.probVTHIVPPMotherOffART[i][PEDS_BF_EXCL]);
	}
	readAndSkipPast2("ProbPPVTHIVOffART", "MBF", inputFile);
	for (int i = 0; i < PEDS_MATERNAL_STATUS_NUM; i++){
		fscanf(inputFile,"%lf", &pedsInputs.probVTHIVPPMotherOffART[i][PEDS_BF_MIXED]);
	}
	readAndSkipPast2("ProbPPVTHIVOffART", "CBF", inputFile);
	for (int i = 0; i < PEDS_MATERNAL_STATUS_NUM; i++){
		fscanf(inputFile,"%lf", &pedsInputs.probVTHIVPPMotherOffART[i][PEDS_BF_COMP]);
	}
	for (int i = 0; i < PEDS_MATERNAL_STATUS_NUM; i++){
		pedsInputs.probVTHIVPPMotherOffART[i][PEDS_BF_REPL] = 0.0;
	}

	readAndSkipPast("BreastfedDist", inputFile);
	fscanf(inputFile, "%lf", &(pedsInputs.initialBFDistribution[PEDS_BF_EXCL]));
	fscanf(inputFile, "%lf", &(pedsInputs.initialBFDistribution[PEDS_BF_MIXED]));
	pedsInputs.initialBFDistribution[PEDS_BF_COMP] = 0.0;
	pedsInputs.initialBFDistribution[PEDS_BF_REPL] = 1 - pedsInputs.initialBFDistribution[PEDS_BF_EXCL] - pedsInputs.initialBFDistribution[PEDS_BF_MIXED];

	readAndSkipPast("BreastfedStopAge", inputFile);
	fscanf(inputFile, " %lf %lf %lf", &(pedsInputs.initialBFStopAgeMean), &(pedsInputs.initialBFStopAgeStdDev), &(pedsInputs.initialBFStopAgeMax));

	readAndSkipPast("ProbStopBFWhenVSKnownNotSuppressedLowHVL", inputFile);
	fscanf(inputFile, "%lf", &(pedsInputs.probStopBFNotSuppressedLowHVL));
	readAndSkipPast("ProbStopBFWhenVSKnownNotSuppressedHighHVL", inputFile);
	fscanf(inputFile, "%lf", &(pedsInputs.probStopBFNotSuppressedHighHVL));

	// read in initial CD4 percentage
	readAndSkipPast("InitCD4PercPrevIU", inputFile);
	fscanf(inputFile, "%lf %lf", &(pedsInputs.initialCD4PercentageIUMean),
			&(pedsInputs.initialCD4PercentageIUStdDev));
	readAndSkipPast("InitCD4PercPrevIP", inputFile);
	fscanf(inputFile, "%lf %lf", &(pedsInputs.initialCD4PercentageIPMean),
			&(pedsInputs.initialCD4PercentageIPStdDev));
	for (i = 0; i < PEDS_AGE_INFANT_NUM-1; i++) {
		readAndSkipPast2("InitCD4PercIncidPP", PEDS_AGE_CAT_STRS[i], inputFile);
		fscanf(inputFile, "%lf %lf", &(pedsInputs.initialCD4PercentagePPMean[i]),
				&(pedsInputs.initialCD4PercentagePPStdDev[i]));
	}
	// last infant age cat covers 18 months and up for PP infections
	readAndSkipPast2("InitCD4PercIncidPP", "18+mth", inputFile);
	fscanf(inputFile, "%lf %lf", &(pedsInputs.initialCD4PercentagePPMean[PEDS_AGE_INFANT_NUM-1]),
	&(pedsInputs.initialCD4PercentagePPStdDev[PEDS_AGE_INFANT_NUM-1]));

	// read in initial HVL strata
	readAndSkipPast("InitHVLPrevIU", inputFile);
	for (j = HVL_NUM_STRATA - 1; j >= 0; j--) {
		fscanf(inputFile, "%lf ", &(pedsInputs.initialHVLDistributionIU[j]));
	}
	readAndSkipPast("InitHVLPrevIP", inputFile);
	for (j = HVL_NUM_STRATA - 1; j >= 0; j--) {
		fscanf(inputFile, "%lf ", &(pedsInputs.initialHVLDistributionIP[j]));
	}
	for (i = 0; i < PEDS_AGE_INFANT_NUM-1; i++) {
		readAndSkipPast2("InitHVLIncidPP", PEDS_AGE_CAT_STRS[i], inputFile);
		for (j = HVL_NUM_STRATA - 1; j >= 0; j--) {
			fscanf(inputFile, "%lf ", &(pedsInputs.initialHVLDistributionPP[i][j]));
		}
	}
	// last infant age cat covers 18 months and up for PP infections
	readAndSkipPast2("InitHVLIncidPP", "18+mth", inputFile);
	for (j = HVL_NUM_STRATA - 1; j >= 0; j--) {
		fscanf(inputFile, "%lf ", &(pedsInputs.initialHVLDistributionPP[PEDS_AGE_INFANT_NUM-1][j]));
	}

	// read in the mapping from age and CD4% to adult CD4 strata
	for (i = 0; i < PEDS_AGE_EARLY_NUM; i++) {
		readAndSkipPast2("AdultCD4Strata", PEDS_AGE_CAT_STRS[i], inputFile);
		for (j = 0; j < PEDS_CD4_PERC_NUM; j++) {
			fscanf(inputFile, "%d ", &tempInt);
			pedsInputs.adultCD4Strata[i][j] = (CD4_STRATA) tempInt;
		}
	}

	//read in post partum maternal ART distribution
	readAndSkipPast("UsePPMaternalARTStatus", inputFile);
	fscanf(inputFile, "%d", &tempBool);
	pedsInputs.usePPMaternalARTStatus = (bool) tempBool;
	readAndSkipPast2("PPMaternalARTStatusOnART", "Suppressed", inputFile);
	for (i = 0; i < PEDS_PP_MATERNAL_ART_STATUS_NUM; i++)
		fscanf(inputFile, "%lf ", &(pedsInputs.ppMaternalARTStatusProbSuppressed[i]));
	readAndSkipPast2("PPMaternalARTStatusOnART", "NotSuppressedLowHVL", inputFile);
	for (i = 0; i < PEDS_PP_MATERNAL_ART_STATUS_NUM; i++)
		fscanf(inputFile, "%lf ", &(pedsInputs.ppMaternalARTStatusProbNotSuppressedLowHVL[i]));
	readAndSkipPast2("PPMaternalARTStatusOnART", "NotSuppressedHighHVL", inputFile);
	for (i = 0; i < PEDS_PP_MATERNAL_ART_STATUS_NUM; i++)
		fscanf(inputFile, "%lf ", &(pedsInputs.ppMaternalARTStatusProbNotSuppressedHighHVL[i]));
	readAndSkipPast("PPMaternalARTStatusOffART", inputFile);
	for (i = 0; i < PEDS_PP_MATERNAL_ART_STATUS_NUM; i++)
		fscanf(inputFile, "%lf ", &(pedsInputs.ppMaternalARTStatusProbOffART[i]));
	readAndSkipPast("PPMaternalARTStatusVSKnown", inputFile);
	for (i = 0; i < PEDS_PP_MATERNAL_ART_STATUS_NUM; i++)
		fscanf(inputFile, "%lf ", &(pedsInputs.ppMaternalARTStatusProbSuppressionKnown[i]));


	// read in the monthly natural history CD4% decline
	for (i = 0; i < PEDS_AGE_EARLY_NUM; i++) {
		readAndSkipPast2("CD4PercDeclinePrevIU", PEDS_AGE_CAT_STRS[i], inputFile);
		for (j = 0; j < PEDS_CD4_PERC_NUM; j++) {
			fscanf(inputFile, "%lf ", &(pedsInputs.monthlyCD4PercentDecline[PEDS_HIV_POS_IU][i][j]));
		}
	}
	for (i = 0; i < PEDS_AGE_EARLY_NUM; i++) {
		readAndSkipPast2("CD4PercDeclinePrevIP", PEDS_AGE_CAT_STRS[i], inputFile);
		for (j = 0; j < PEDS_CD4_PERC_NUM; j++) {
			fscanf(inputFile, "%lf ", &(pedsInputs.monthlyCD4PercentDecline[PEDS_HIV_POS_IP][i][j]));
		}
	}
	for (i = 0; i < PEDS_AGE_EARLY_NUM; i++) {
		readAndSkipPast2("CD4PercDeclineIncidPP", PEDS_AGE_CAT_STRS[i], inputFile);
		for (j = 0; j < PEDS_CD4_PERC_NUM; j++) {
			fscanf(inputFile, "%lf ", &(pedsInputs.monthlyCD4PercentDecline[PEDS_HIV_POS_PP][i][j]));
		}
	}

	// read in the transition from CD4% to absolute CD4
	for (i = 0; i < PEDS_CD4_PERC_NUM; i++) {
		readAndSkipPast2("CD4PercTransition", PEDS_CD4_PERC_STRS[i], inputFile);
		fscanf(inputFile, "%lf %lf", &(pedsInputs.absoluteCD4TransitionMean[i]),
				&(pedsInputs.absoluteCD4TransitionStdDev[i]));
	}

	// read in the transition from childhood HVL to adult setpoint HVL
	for (i = HVL_NUM_STRATA - 1; i >= 0; i--) {
		readAndSkipPast2("HVLTransPeds", HVL_STRATA_STRS[i], inputFile);
		for (j = HVL_NUM_STRATA - 1; j >= 0; j--) {
			fscanf(inputFile, "%lf ", &(pedsInputs.setpointHVLTransition[i][j]));
		}
	}
	
	// read in the probability of HIV death, for both early and late childhood
	for (i = 0; i < PEDS_AGE_EARLY_NUM; i++) {
		readAndSkipPast2("ProbHIVDeathNoOIHist", PEDS_AGE_CAT_STRS[i], inputFile);
		for (j = 0; j < PEDS_CD4_PERC_NUM; j++) {
			fscanf(inputFile, "%lf ", &(pedsInputs.probDeathHIVEarly[HIST_EXT_N][i][j]));
		}
	}
	for (i = 0; i < PEDS_AGE_EARLY_NUM; i++) {
		readAndSkipPast2("ProbHIVDeathPostMildOI", PEDS_AGE_CAT_STRS[i], inputFile);
		for (j = 0; j < PEDS_CD4_PERC_NUM; j++) {
			fscanf(inputFile, "%lf ", &(pedsInputs.probDeathHIVEarly[HIST_EXT_MILD][i][j]));
		}
		fscanf(inputFile, "%d ", &(pedsInputs.mildOIHistEffectDurationEarly[i]));
	}
	for (i = 0; i < PEDS_AGE_EARLY_NUM; i++) {
		readAndSkipPast2("ProbHIVDeathPostSevrOI", PEDS_AGE_CAT_STRS[i], inputFile);
		for (j = 0; j < PEDS_CD4_PERC_NUM; j++) {
			fscanf(inputFile, "%lf ", &(pedsInputs.probDeathHIVEarly[HIST_EXT_SEVR][i][j]));
		}
		fscanf(inputFile, "%d ", &(pedsInputs.severeOIHistEffectDurationEarly[i]));
	}
	
	for (i = CD4_NUM_STRATA - 1; i >= 0; i--) {
		readAndSkipPast2("ProbHIVDeathLate", CD4_STRATA_STRS[i], inputFile);
		for (j = 0; j < HIST_EXT_NUM; j++) {
			fscanf(inputFile, "%lf ", &(pedsInputs.probDeathHIVLate[j][i]));
		}
		fscanf(inputFile, "%d %d", &(pedsInputs.mildOIHistEffectDurationLate[i]), &(pedsInputs.severeOIHistEffectDurationLate[i]));

	}
	// read in the death probabilities for the generic risk factors for all Peds age categories
	for (i = 0; i<RISK_FACT_NUM; i++){
		readAndSkipPast2( "GenRiskDthProb_Peds", RISK_FACT_STRS[i], inputFile );
		for(j = 0;j<PEDS_AGE_CHILD_NUM;j++)
			fscanf( inputFile, "%lf", &pedsInputs.probDeathGenericRisk[i][j]);
	}
	
	// read in the background death probability , early childhood only, late uses NatHist tables
	readAndSkipPast("ProbBackgroundMortMaleEarly", inputFile);
	for (i = 0; i < PEDS_AGE_EARLY_NUM; i++) {
		fscanf(inputFile, "%lf ", &(pedsInputs.backgroundDeathProbEarly[GENDER_MALE][i]));
	}
	readAndSkipPast("ProbBackgroundMortFemaleEarly", inputFile);
	for (i = 0; i < PEDS_AGE_EARLY_NUM; i++) {
		fscanf(inputFile, "%lf ", &(pedsInputs.backgroundDeathProbEarly[GENDER_FEMALE][i]));
	}
	readAndSkipPast("ProbBackgroundMortExposedMaleEarly", inputFile);
	for (i = 0; i < PEDS_AGE_EARLY_NUM; i++) {
		fscanf(inputFile, "%lf ", &(pedsInputs.backgroundDeathProbExposedUninfectedEarly[GENDER_MALE][i]));
	}
	readAndSkipPast("ProbBackgroundMortExposedFemaleEarly", inputFile);
	for (i = 0; i < PEDS_AGE_EARLY_NUM; i++) {
		fscanf(inputFile, "%lf ", &(pedsInputs.backgroundDeathProbExposedUninfectedEarly[GENDER_FEMALE][i]));
	}
	
	//read in the multipliers and duration for HIV and background death for maternal mortality and replacement fed
	readAndSkipPast("HIVDeathMultMatMortEarly", inputFile);
	fscanf(inputFile, "%lf ", &(pedsInputs.probHIVDeathMultiplierMaternalDeathEarly));
	readAndSkipPast("HIVDeathMultReplFedEarly", inputFile);
	fscanf(inputFile, "%lf ", &(pedsInputs.probHIVDeathMultiplierReplacementFedEarly));
	readAndSkipPast("HIVDeathMultMatMortDurationEarly", inputFile);
	fscanf(inputFile, "%d ", &(pedsInputs.durationHIVDeathMultiplierMaternalDeathEarly));
	readAndSkipPast("HIVDeathMultReplFedDurationEarly", inputFile);
	fscanf(inputFile, "%d ", &(pedsInputs.durationHIVDeathMultiplierReplacementFedEarly));

	readAndSkipPast("BackgroundMortMultMatMortEarly", inputFile);
	fscanf(inputFile, "%lf ", &(pedsInputs.backgroundMortMultiplierMaternalDeathEarly));
	readAndSkipPast("BackgroundMortMultReplFedEarly", inputFile);
	fscanf(inputFile, "%lf ", &(pedsInputs.backgrounddMortMultiplierReplacementFedEarly));
	readAndSkipPast("BackgroundMortMultMatMortDurationEarly", inputFile);
	fscanf(inputFile, "%d ", &(pedsInputs.durationBackgroundMorthMultMaternalDeathEarly));
	readAndSkipPast("BackgroundMortMultReplFedDurationEarly", inputFile);
	fscanf(inputFile, "%d ", &(pedsInputs.durationBackgroundMortMultReplacementFedEarly));

	readAndSkipPast("HIVDeathMultMatMortLate", inputFile);
	fscanf(inputFile, "%lf ", &(pedsInputs.probHIVDeathMultiplierMaternalDeathLate));
	readAndSkipPast("HIVDeathMultMatMortDurationLate", inputFile);
	fscanf(inputFile, "%d ", &(pedsInputs.durationHIVDeathMultiplierMaternalDeathLate));

	readAndSkipPast("BackgroundMortMultMatMortLate", inputFile);
	fscanf(inputFile, "%lf ", &(pedsInputs.backgroundMortMultiplierMaternalDeathLate));
	readAndSkipPast("BackgroundMortMultMatMortDurationLate", inputFile);
	fscanf(inputFile, "%d ", &(pedsInputs.durationBackgroundMortMultMaternalDeathLate));

	// read in the exposed uninfected definitions for the exposed background mort probabilities
	readAndSkipPast("UseExposedDefPeds", inputFile);
	fscanf( inputFile, "%d", &tempBool);
	pedsInputs.useExposedUninfectedDefs = (bool) tempBool;
	
	readAndSkipPast("ExposedDefEarly", inputFile);
	for (i = 0; i < PEDS_EXPOSED_CONDITIONS_NUM; i++){
		fscanf( inputFile, "%d", &tempBool);
		pedsInputs.exposedUninfectedDefsEarly[i] = (bool) tempBool;
	}
	
	// read in the probability of acute OIs, for early and late childhood
	for (i = 0; i < OI_NUM; i++) {
		sprintf(scratch, "Prob_%s_NoHist", OI_STRS[i]);
		for (j = 0; j < PEDS_AGE_EARLY_NUM; j++) {
			readAndSkipPast2(scratch, PEDS_AGE_CAT_STRS[j], inputFile);
			for (k = 0; k < PEDS_CD4_PERC_NUM; k++) {
				fscanf(inputFile, "%lf ", &(pedsInputs.probAcuteOIEarly[i][j][k][HIST_N]));
			}
		}
		sprintf(scratch, "Prob_%s_WithHist", OI_STRS[i]);
		for (j = 0; j < PEDS_AGE_EARLY_NUM; j++) {
			readAndSkipPast2(scratch, PEDS_AGE_CAT_STRS[j], inputFile);
			for (k = 0; k < PEDS_CD4_PERC_NUM; k++) {
				fscanf(inputFile, "%lf ", &(pedsInputs.probAcuteOIEarly[i][j][k][HIST_Y]));
			}
		}
	}
	for (i = CD4_NUM_STRATA - 1; i >= 0; i--) {
		readAndSkipPast2("ProbOIsNoHistLate", CD4_STRATA_STRS[i], inputFile);
		for (j = 0; j < OI_NUM; j++) {
			fscanf(inputFile, "%lf ", &(pedsInputs.probAcuteOILate[j][i][HIST_N]));
		}
	}
	for (i = CD4_NUM_STRATA - 1; i >= 0; i--) {
		readAndSkipPast2("ProbOIsWithHistLate", CD4_STRATA_STRS[i], inputFile);
		for (j = 0; j < OI_NUM; j++) {
			fscanf(inputFile, "%lf ", &(pedsInputs.probAcuteOILate[j][i][HIST_Y]));
		}
	}
	
	// read in the probability of death from acute OIs, for early and late childhood
	for (i = 0; i < PEDS_CD4_PERC_NUM; i++) {
		readAndSkipPast2("ProbDeathOIsTreatedNoHist", PEDS_CD4_PERC_STRS[i], inputFile);
		for (j = 0; j < OI_NUM; j++) {
			fscanf(inputFile, "%lf ", &(pedsInputs.probDeathAcuteOITreatedEarly[j][i][HIST_N]));
		}
	}
	for (i = 0; i < PEDS_CD4_PERC_NUM; i++) {
		readAndSkipPast2("ProbDeathOIsTreatedWithHist", PEDS_CD4_PERC_STRS[i], inputFile);
		for (j = 0; j < OI_NUM; j++) {
			fscanf(inputFile, "%lf ", &(pedsInputs.probDeathAcuteOITreatedEarly[j][i][HIST_Y]));
		}
	}
	for (i = 0; i < PEDS_CD4_PERC_NUM; i++) {
		readAndSkipPast2("ProbDeathOIsUntreatedNoHist", PEDS_CD4_PERC_STRS[i], inputFile);
		for (j = 0; j < OI_NUM; j++) {
			fscanf(inputFile, "%lf ", &(pedsInputs.probDeathAcuteOIUntreatedEarly[j][i][HIST_N]));
		}
	}
	for (i = 0; i < PEDS_CD4_PERC_NUM; i++) {
		readAndSkipPast2("ProbDeathOIsUntreatedWithHist", PEDS_CD4_PERC_STRS[i], inputFile);
		for (j = 0; j < OI_NUM; j++) {
			fscanf(inputFile, "%lf ", &(pedsInputs.probDeathAcuteOIUntreatedEarly[j][i][HIST_Y]));
		}
	}
	for (i = CD4_NUM_STRATA - 1; i >= 0; i--) {
		readAndSkipPast2("ProbDeathOIsTreatedNoHistLate", CD4_STRATA_STRS[i], inputFile);
		for (j = 0; j < OI_NUM; j++) {
			fscanf(inputFile, "%lf ", &(pedsInputs.probDeathAcuteOITreatedLate[j][i][HIST_N]));
		}
	}
	for (i = CD4_NUM_STRATA - 1; i >= 0; i--) {
		readAndSkipPast2("ProbDeathOIsTreatedWithHistLate", CD4_STRATA_STRS[i], inputFile);
		for (j = 0; j < OI_NUM; j++) {
			fscanf(inputFile, "%lf ", &(pedsInputs.probDeathAcuteOITreatedLate[j][i][HIST_Y]));
		}
	}
	for (i = CD4_NUM_STRATA - 1; i >= 0; i--) {
		readAndSkipPast2("ProbDeathOIsUntreatedNoHistLate", CD4_STRATA_STRS[i], inputFile);
		for (j = 0; j < OI_NUM; j++) {
			fscanf(inputFile, "%lf ", &(pedsInputs.probDeathAcuteOIUntreatedLate[j][i][HIST_N]));
		}
	}
	for (i = CD4_NUM_STRATA - 1; i >= 0; i--) {
		readAndSkipPast2("ProbDeathOIsUntreatedWithHistLate", CD4_STRATA_STRS[i], inputFile);
		for (j = 0; j < OI_NUM; j++) {
			fscanf(inputFile, "%lf ", &(pedsInputs.probDeathAcuteOIUntreatedLate[j][i][HIST_Y]));
		}
	}

	// read in ART policies inputs
	// read in maximum cd4 percentages and testing intervals
	readAndSkipPast("MaxPedsCD4Perc", inputFile);
	for (i = 0; i < PEDS_AGE_EARLY_NUM; i++) {
		fscanf(inputFile, "%lf", &(pedsInputs.maxCD4Percentage[i]));
	}
	readAndSkipPast("IntvlCD4TstPreARTPeds", inputFile);
	fscanf(inputFile, "%d %d", &(pedsInputs.CD4TestingIntervalPreARTEarly),
			&(pedsInputs.CD4TestingIntervalPreARTLate));
	readAndSkipPast("IntvlHVLTstPreARTPeds", inputFile);
	fscanf(inputFile, "%d %d", &(pedsInputs.HVLTestingIntervalPreARTEarly),
			&(pedsInputs.HVLTestingIntervalPreARTLate));
	
	// read in ART effect rate multipliers
	readAndSkipPast("MthStageRateMultHIVDeathPedsEarly", inputFile);
	fscanf(inputFile, "%d %d", &(pedsInputs.stageBoundsHIVDeathProbOnARTMultEarly[0]),
			&(pedsInputs.stageBoundsHIVDeathProbOnARTMultEarly[1]));
	for (i = 0; i < PEDS_CD4_PERC_NUM; i++) {
		readAndSkipPast2("RateMultHIVDeathPedsEarly", PEDS_CD4_PERC_STRS[i], inputFile);
		for (j = 0; j < 3; j++) {
			fscanf(inputFile, "%lf", &(pedsInputs.HIVDeathProbOnARTMultEarly[i][j]));
		}
	}
	// read in ART effect rate multipliers for OIs
	readAndSkipPast("MthStageRateMultOIsPedsEarly", inputFile);
	fscanf(inputFile, "%d %d", &(pedsInputs.stageBoundsMonthlyOIProbOnARTMultEarly[0]),
			&(pedsInputs.stageBoundsMonthlyOIProbOnARTMultEarly[1]));
	for (i = 0; i < PEDS_CD4_PERC_NUM; i++) {
		readAndSkipPast2("RateMultOIsPedsEarly", PEDS_CD4_PERC_STRS[i], inputFile);
		for (j = 0; j < 3; j++) {
			fscanf(inputFile, "%lf", &(pedsInputs.monthlyOIProbOnARTMultEarly[i][j]));
		}
	}
	for (i = CD4_NUM_STRATA - 1; i >= 0; i--) {
		readAndSkipPast2("RateMultHIVDeathPedsLate", CD4_STRATA_STRS[i], inputFile);
		for (j = 0; j < HIST_EXT_NUM; j++) {
			fscanf(inputFile, "%lf", &(pedsInputs.HIVDeathProbOnARTMultLate[j][i]));
		}
	}
	for (i = CD4_NUM_STRATA - 1; i >= 0; i--) {
		readAndSkipPast2("RateMultOIsPedsLate", CD4_STRATA_STRS[i], inputFile);
		for (j = 0; j < OI_NUM; j++) {
			fscanf(inputFile, "%lf", &(pedsInputs.monthlyOIProbOnARTMultLate[i][j]));
		}
	}

	// read in primary OI proph regimen starting criteria
	readAndSkipPast( "PriProphStartPeds", inputFile );
	readAndSkipPast( "agelwr", inputFile );
	for ( i = 0; i < OI_NUM; ++i )
		fscanf( inputFile, "%lf", &(pedsInputs.startProph[PROPH_PRIMARY].ageBounds[LOWER_BOUND][i]) );
	readAndSkipPast( "PriProphStartPeds", inputFile );
	readAndSkipPast( "ageupp", inputFile );
	for ( i = 0; i < OI_NUM; ++i )
		fscanf( inputFile, "%lf", &(pedsInputs.startProph[PROPH_PRIMARY].ageBounds[UPPER_BOUND][i]) );

	readAndSkipPast( "PriProphStartPeds", inputFile );
	readAndSkipPast( "cd4Percupp", inputFile );
	for ( i = 0; i < OI_NUM; ++i )
		fscanf( inputFile, "%lf", &(pedsInputs.startProph[PROPH_PRIMARY].currCD4PercBounds[UPPER_BOUND][i]) );
	readAndSkipPast( "PriProphStartPeds", inputFile );
	readAndSkipPast( "cd4Perclwr", inputFile );
	for ( i = 0; i < OI_NUM; ++i )
		fscanf( inputFile, "%lf", &(pedsInputs.startProph[PROPH_PRIMARY].currCD4PercBounds[LOWER_BOUND][i]) );

	for ( j = 0; j < OI_NUM; ++j ) {
		readAndSkipPast( "PriProphStartPeds", inputFile );
		readAndSkipPast( OI_STRS[j], inputFile );
		for ( i = 0; i < OI_NUM; ++i )
			fscanf( inputFile, "%d", &(pedsInputs.startProph[PROPH_PRIMARY].OIHistory[j][i]) );
	}

	readAndSkipPast( "PriProphStartPeds_CondFirst", inputFile );
	fscanf( inputFile, "%d", &tempInt);
	pedsInputs.startProph[PROPH_PRIMARY].firstCondition=(CONDITIONS_TYPE) tempInt;
	readAndSkipPast( "PriProphStartPeds_CondSecond", inputFile );
	fscanf( inputFile, "%d", &tempInt);
	pedsInputs.startProph[PROPH_PRIMARY].secondCondition=(CONDITIONS_TYPE) tempInt;
	readAndSkipPast( "PriProphStartPeds_CondPar", inputFile );
	fscanf( inputFile, "%d", &tempInt);
	pedsInputs.startProph[PROPH_PRIMARY].parDirection=(DIRECTIONS_TYPE) tempInt;

	// read in primary OI proph regimen stopping criteria
	readAndSkipPast( "PriProphStopPeds", inputFile );
	readAndSkipPast( "agelwr", inputFile );
	for ( i = 0; i < OI_NUM; ++i )
		fscanf( inputFile, "%lf", &(pedsInputs.stopProph[PROPH_PRIMARY].ageLowerBound[i]) );
	readAndSkipPast( "PriProphStopPeds", inputFile );
	readAndSkipPast( "CD4Perclwr", inputFile );
	for ( i = 0; i < OI_NUM; ++i )
		fscanf( inputFile, "%lf", &(pedsInputs.stopProph[PROPH_PRIMARY].currCD4PercLowerBound[i]) );
	for ( j = 0; j < OI_NUM; ++j ) {
		readAndSkipPast( "PriProphStopPeds", inputFile );
		readAndSkipPast( OI_STRS[j], inputFile );
		for ( i = 0; i < OI_NUM; ++i )
			fscanf( inputFile, "%d", &(pedsInputs.stopProph[PROPH_PRIMARY].OIHistory[j][i]) );
	}
	readAndSkipPast( "PriProphStopPeds", inputFile );
	readAndSkipPast( "mthsOnProph", inputFile );
	for ( i = 0; i < OI_NUM; ++i )
		fscanf( inputFile, "%d", &(pedsInputs.stopProph[PROPH_PRIMARY].monthsOnProph[i]) );

	readAndSkipPast( "PriProphStopPeds_CondFirst", inputFile );
	fscanf( inputFile, "%d", &tempInt);
	pedsInputs.stopProph[PROPH_PRIMARY].firstCondition=(CONDITIONS_TYPE) tempInt;
	readAndSkipPast( "PriProphStopPeds_CondSecond", inputFile );
	fscanf( inputFile, "%d", &tempInt);
	pedsInputs.stopProph[PROPH_PRIMARY].secondCondition=(CONDITIONS_TYPE) tempInt;
	readAndSkipPast( "PriProphStopPeds_CondPar", inputFile );
	fscanf( inputFile, "%d", &tempInt);
	pedsInputs.stopProph[PROPH_PRIMARY].parDirection=(DIRECTIONS_TYPE) tempInt;

	// read in secondary OI proph regimen starting criteria
	readAndSkipPast( "SecProphStartPeds", inputFile );
	readAndSkipPast( "agelwr", inputFile );
	for ( i = 0; i < OI_NUM; ++i )
		fscanf( inputFile, "%lf", &(pedsInputs.startProph[PROPH_SECONDARY].ageBounds[LOWER_BOUND][i]) );
	readAndSkipPast( "SecProphStartPeds", inputFile );
	readAndSkipPast( "ageupp", inputFile );
	for ( i = 0; i < OI_NUM; ++i )
		fscanf( inputFile, "%lf", &(pedsInputs.startProph[PROPH_SECONDARY].ageBounds[UPPER_BOUND][i]) );

	readAndSkipPast( "SecProphStartPeds", inputFile );
	readAndSkipPast( "cd4Percupp", inputFile );
	for ( i = 0; i < OI_NUM; ++i )
		fscanf( inputFile, "%lf", &(pedsInputs.startProph[PROPH_SECONDARY].currCD4PercBounds[UPPER_BOUND][i]) );
	readAndSkipPast( "SecProphStartPeds", inputFile );
	readAndSkipPast( "cd4Perclwr", inputFile );
	for ( i = 0; i < OI_NUM; ++i )
		fscanf( inputFile, "%lf", &(pedsInputs.startProph[PROPH_SECONDARY].currCD4PercBounds[LOWER_BOUND][i]) );

	for ( j = 0; j < OI_NUM; ++j ) {
		readAndSkipPast( "SecProphStartPeds", inputFile );
		readAndSkipPast( OI_STRS[j], inputFile );
		for ( i = 0; i < OI_NUM; ++i )
			fscanf( inputFile, "%d", &(pedsInputs.startProph[PROPH_SECONDARY].OIHistory[j][i]) );
	}

	readAndSkipPast( "SecProphStartPeds_CondFirst", inputFile );
	fscanf( inputFile, "%d", &tempInt);
	pedsInputs.startProph[PROPH_SECONDARY].firstCondition=(CONDITIONS_TYPE) tempInt;
	readAndSkipPast( "SecProphStartPeds_CondSecond", inputFile );
	fscanf( inputFile, "%d", &tempInt);
	pedsInputs.startProph[PROPH_SECONDARY].secondCondition=(CONDITIONS_TYPE) tempInt;
	readAndSkipPast( "SecProphStartPeds_CondPar", inputFile );
	fscanf( inputFile, "%d", &tempInt);
	pedsInputs.startProph[PROPH_SECONDARY].parDirection=(DIRECTIONS_TYPE) tempInt;

	// read in primary OI proph regimen stopping criteria
	readAndSkipPast( "SecProphStopPeds", inputFile );
	readAndSkipPast( "agelwr", inputFile );
	for ( i = 0; i < OI_NUM; ++i )
		fscanf( inputFile, "%lf", &(pedsInputs.stopProph[PROPH_SECONDARY].ageLowerBound[i]) );
	readAndSkipPast( "SecProphStopPeds", inputFile );
	readAndSkipPast( "CD4Perclwr", inputFile );
	for ( i = 0; i < OI_NUM; ++i )
		fscanf( inputFile, "%lf", &(pedsInputs.stopProph[PROPH_SECONDARY].currCD4PercLowerBound[i]) );
	for ( j = 0; j < OI_NUM; ++j ) {
		readAndSkipPast( "SecProphStopPeds", inputFile );
		readAndSkipPast( OI_STRS[j], inputFile );
		for ( i = 0; i < OI_NUM; ++i )
			fscanf( inputFile, "%d", &(pedsInputs.stopProph[PROPH_SECONDARY].OIHistory[j][i]) );
	}
	readAndSkipPast( "SecProphStopPeds", inputFile );
	readAndSkipPast( "mthsOnProph", inputFile );
	for ( i = 0; i < OI_NUM; ++i )
		fscanf( inputFile, "%d", &(pedsInputs.stopProph[PROPH_SECONDARY].monthsOnProph[i]) );

	readAndSkipPast( "SecProphStopPeds_CondFirst", inputFile );
	fscanf( inputFile, "%d", &tempInt);
	pedsInputs.stopProph[PROPH_SECONDARY].firstCondition=(CONDITIONS_TYPE) tempInt;
	readAndSkipPast( "SecProphStopPeds_CondSecond", inputFile );
	fscanf( inputFile, "%d", &tempInt);
	pedsInputs.stopProph[PROPH_SECONDARY].secondCondition=(CONDITIONS_TYPE) tempInt;
	readAndSkipPast( "SecProphStopPeds_CondPar", inputFile );
	fscanf( inputFile, "%d", &tempInt);
	pedsInputs.stopProph[PROPH_SECONDARY].parDirection=(DIRECTIONS_TYPE) tempInt;

	//Peds ART starting criteria
	// read in CD4 bounds
	readAndSkipPast( "PedsARTstartMthStage", inputFile );
	for (i=0;i<(NUM_ART_START_CD4PERC_PEDS-1);i++){
		fscanf(inputFile, "%d",&(pedsInputs.startART.CD4PercStageMonths[i]));
	}
	for (i=0;i<NUM_ART_START_CD4PERC_PEDS;i++){
		sprintf(scratch, "PedsARTstart_CD4Perc%d", i);
		readAndSkipPast2( scratch, "upp", inputFile );
		for (j=0;j<ART_NUM_LINES;j++){
			fscanf(inputFile, "%lf", &(pedsInputs.startART.CD4PercBounds[i][j][UPPER_BOUND]));
		}
		readAndSkipPast2( scratch, "lwr", inputFile );
		for (j = 0; j < ART_NUM_LINES; ++j)
			fscanf( inputFile, "%lf", &(pedsInputs.startART.CD4PercBounds[i][j][LOWER_BOUND]) );
	}

	// read in HVL bounds to administer ARTs
	readAndSkipPast2( "PedsARTstart_HVL", "upp", inputFile );
	for (i = 0; i < ART_NUM_LINES; ++i)
		fscanf( inputFile, "%d", &(pedsInputs.startART.HVLBounds[i][UPPER_BOUND]) );
	readAndSkipPast2( "PedsARTstart_HVL", "lwr", inputFile );
	for (i = 0; i < ART_NUM_LINES; ++i)
		fscanf( inputFile, "%d", &(pedsInputs.startART.HVLBounds[i][LOWER_BOUND]) );

	// read in OI criteria to administer ARTs
	for (j = 0; j < OI_NUM; ++j) {
		readAndSkipPast2( "PedsARTstart_OIs", OI_STRS[j], inputFile );
		for (i = 0; i < ART_NUM_LINES; ++i) {
			fscanf( inputFile, "%d", &tempBool);
			pedsInputs.startART.OIHistory[i][j] = (bool) tempBool;
		}
	}
	readAndSkipPast2( "PedsARTstart_OIs", "numOIs", inputFile );
	for (i = 0; i < ART_NUM_LINES; ++i)
		fscanf( inputFile, "%d", &(pedsInputs.startART.numOIs[i]) );

	// read in minimum mth # to start ART
	readAndSkipPast2( "PedsARTstart", "minMthNum", inputFile );
	for (i = 0; i < ART_NUM_LINES; ++i)
		fscanf( inputFile, "%d", &(pedsInputs.startART.minMonthNum[i]) );
	readAndSkipPast2( "PedsARTstart", "MthsSincePrevRegStop", inputFile );
	for (i = 0; i < ART_NUM_LINES; ++i)
		fscanf( inputFile, "%d", &(pedsInputs.startART.monthsSincePrevRegimen[i]) );

	// ART Failure parameters
	// read in # HVL lvls to incr for fail diag
	readAndSkipPast( "PedsARTfail_hvlNumIncr", inputFile );
	for ( i = 0; i < ART_NUM_LINES; ++i )
		fscanf( inputFile, "%d", &(pedsInputs.failART[i].HVLNumIncrease) );
	// read in absolute HVL counts for fail diag
	readAndSkipPast( "PedsARTfail_hvlAbsol", inputFile );
	readAndSkipPast( "uppBnd", inputFile );
	for ( i = 0; i < ART_NUM_LINES; ++i )
		fscanf( inputFile, "%d", &(pedsInputs.failART[i].HVLBounds[UPPER_BOUND]) );
	readAndSkipPast( "PedsARTfail_hvlAbsol", inputFile );
	readAndSkipPast( "lwrBnd", inputFile );
	for ( i = 0; i < ART_NUM_LINES; ++i )
		fscanf( inputFile, "%d", &(pedsInputs.failART[i].HVLBounds[LOWER_BOUND]) );
	// read in true/false use HVL as setpoint for fail diag
	readAndSkipPast( "PedsARTfail_hvlAtSetptAsFailDiag", inputFile );
	for ( i = 0; i < ART_NUM_LINES; ++i ) {
		fscanf( inputFile, "%d", &tempBool);
		pedsInputs.failART[i].HVLFailAtSetpoint = (bool) tempBool;
	}
	// read in # of months before using HVL criteria
	readAndSkipPast( "PedsARTfail_hvlMthsFromInit", inputFile );
	for ( i = 0; i < ART_NUM_LINES; ++i )
		fscanf( inputFile, "%d", &(pedsInputs.failART[i].HVLMonthsFromInit) );
	// read in CD4 percentage to decr for fail diag
	readAndSkipPast( "PedsARTfail_cd4PercDrop", inputFile );
	for ( i = 0; i < ART_NUM_LINES; ++i )
		fscanf( inputFile, "%lf", &(pedsInputs.failART[i].CD4PercPercentageDrop) );
	// read in true/false use CD4 as below pre-ART nadir for fail diag
	readAndSkipPast( "PedsARTfail_cd4BelowPreARTNadir", inputFile );
	for ( i = 0; i < ART_NUM_LINES; ++i ) {
		fscanf( inputFile, "%d", &tempBool);
		pedsInputs.failART[i].CD4PercBelowPreARTNadir = (bool) tempBool;
	}
	// read in absolute CD4 counts as OR criteria for fail diag
	readAndSkipPast( "PedsARTfail_cd4AbsolOR", inputFile );
	readAndSkipPast( "uppBnd", inputFile );
	for ( i = 0; i < ART_NUM_LINES; ++i )
		fscanf( inputFile, "%lf", &(pedsInputs.failART[i].CD4PercBoundsOR[UPPER_BOUND]) );
	readAndSkipPast( "PedsARTfail_cd4AbsolOR", inputFile );
	readAndSkipPast( "lwrBnd", inputFile );
	for ( i = 0; i < ART_NUM_LINES; ++i )
		fscanf( inputFile, "%lf", &(pedsInputs.failART[i].CD4PercBoundsOR[LOWER_BOUND]) );
	// read in absolute CD4 counts as AND criteria for fail diag
	readAndSkipPast( "PedsARTfail_cd4AbsolAND", inputFile );
	readAndSkipPast( "uppBnd", inputFile );
	for ( i = 0; i < ART_NUM_LINES; ++i )
		fscanf( inputFile, "%lf", &(pedsInputs.failART[i].CD4PercBoundsAND[UPPER_BOUND]) );
	readAndSkipPast( "PedsARTfail_cd4AbsolAND", inputFile );
	readAndSkipPast( "lwrBnd", inputFile );
	for ( i = 0; i < ART_NUM_LINES; ++i )
		fscanf( inputFile, "%lf", &(pedsInputs.failART[i].CD4PercBoundsAND[LOWER_BOUND]) );
	// read in # of months before using CD4 criteria
	readAndSkipPast( "PedsARTfail_cd4MthsFromInit", inputFile );
	for ( i = 0; i < ART_NUM_LINES; ++i )
		fscanf( inputFile, "%d", &(pedsInputs.failART[i].CD4PercMonthsFromInit) );
	// read in whether to treat OI event as ART fail diag
	for ( j = 0; j < OI_NUM; ++j ) {
		readAndSkipPast( "PedsARTfail_OIs", inputFile );
		readAndSkipPast( OI_STRS[j], inputFile );
		for ( i = 0; i < ART_NUM_LINES; ++i ){
			fscanf( inputFile, "%d", &tempInt);
			pedsInputs.failART[i].OIsEvent[j] = (ART_FAIL_BY_OI) tempInt;
		}	
	}
	readAndSkipPast( "PedsARTfail_OIsMinNum", inputFile );
	for ( i = 0; i < ART_NUM_LINES; ++i )
		fscanf( inputFile, "%d", &(pedsInputs.failART[i].OIsMinNum) );
	readAndSkipPast( "PedsARTfail_OIsMthsFromInit", inputFile );
	for ( i = 0; i < ART_NUM_LINES; ++i )
		fscanf( inputFile, "%d", &(pedsInputs.failART[i].OIsMonthsFromInit) );
	// read in ART failure diagnoses criteria parameters
	readAndSkipPast( "PedsARTfail_diagNumTestsFail", inputFile );
	for ( i = 0; i < ART_NUM_LINES; ++i )
		fscanf( inputFile, "%d", &(pedsInputs.failART[i].diagnoseNumTestsFail) );
	readAndSkipPast( "PedsARTfail_diagUseHVLTestsConfirm", inputFile );
	for ( i = 0; i < ART_NUM_LINES; ++i ) {
		fscanf( inputFile, "%d", &tempBool);
		pedsInputs.failART[i].diagnoseUseHVLTestsConfirm = (bool) tempBool;
	}
	readAndSkipPast( "PedsARTfail_diagUseCD4TestsConfirm", inputFile );
	for ( i = 0; i < ART_NUM_LINES; ++i ) {
		fscanf( inputFile, "%d", &tempBool);
		pedsInputs.failART[i].diagnoseUseCD4TestsConfirm = (bool) tempBool;
	}
	readAndSkipPast( "PedsARTfail_diagNumTestsConfirm", inputFile );
	for ( i = 0; i < ART_NUM_LINES; ++i )
		fscanf( inputFile, "%d", &(pedsInputs.failART[i].diagnoseNumTestsConfirm) );

	//read in ART stopping policy
	// read in maximum number of months to be on ART
	readAndSkipPast( "PedsARTstop_MaxMthsOnART", inputFile );
	for ( i = 0; i < ART_NUM_LINES; ++i )
		fscanf( inputFile, "%d", &(pedsInputs.stopART[i].maxMonthsOnART));
	// read in stop on major toxicity
	readAndSkipPast("PedsARTstop_MajorToxicity", inputFile);
	for (i = 0; i < ART_NUM_LINES; i++) {
		fscanf(inputFile, "%d", &tempBool);
		pedsInputs.stopART[i].withMajorToxicty = (bool) tempBool;
	}
	// read in criteria to use after failure has been observed
	readAndSkipPast( "PedsARTstop_OnFailImmed", inputFile );
	for ( i = 0; i < ART_NUM_LINES; ++i ) {
		fscanf( inputFile, "%d", &tempBool);
		pedsInputs.stopART[i].afterFailImmediate = (bool) tempBool;
	}
	readAndSkipPast( "PedsARTstop_OnFailBelowCD4", inputFile );
	for ( i = 0; i < ART_NUM_LINES; ++i )
		fscanf( inputFile, "%lf", &(pedsInputs.stopART[i].afterFailCD4PercLowerBound));
	readAndSkipPast( "PedsARTstop_OnFailSevereOI", inputFile );
	for ( i = 0; i < ART_NUM_LINES; ++i ) {
		fscanf( inputFile, "%d", &tempBool);
		pedsInputs.stopART[i].afterFailWithSevereOI = (bool) tempBool;
	}
	readAndSkipPast( "PedsARTstop_OnFailMthsAfterObsv", inputFile );
	for ( i = 0; i < ART_NUM_LINES; ++i )
		fscanf( inputFile, "%d", &(pedsInputs.stopART[i].afterFailMonthsFromObserved));
	// read in minimum month number to stop ART
	readAndSkipPast( "PedsARTstop_OnFailMinMthNum", inputFile );
	for ( i = 0; i < ART_NUM_LINES; ++i )
		fscanf( inputFile, "%d", &(pedsInputs.stopART[i].afterFailMinMonthNum) );
	readAndSkipPast( "PedsARTstop_OnFailMthsFromInit", inputFile );
	for ( i = 0; i < ART_NUM_LINES; ++i )
		fscanf( inputFile, "%d", &(pedsInputs.stopART[i].afterFailMonthsFromInit) );
} /* end readPedsInputs */


/* readPedsProphInputs reads data from the PedsProphs tab of the input sheet */
void SimContext::readPedsProphInputs() {
	char scratch[256], buffer[256];
	int i, j, k, tempBool;

	for ( k = 0; k < OI_NUM; ++k) {
		for ( i = 0; i < PROPH_NUM; ++i ) {
			// read in OI proph id and name
			sprintf( scratch, "OI%d_PriProph%dPeds", k + 1, i + 1 );
			readAndSkipPast( scratch, inputFile );
			readAndSkipPast( "Id", inputFile );
			int idNum;
			fscanf( inputFile, " %d", &idNum);
			// continue to next proph if this one is unspecified
			if (idNum == NOT_APPL) {
				pedsProphsInputs[PROPH_PRIMARY][k][i] = NULL;
				continue;
			}
			// allocate a proph input structure
			pedsProphsInputs[PROPH_PRIMARY][k][i] = new ProphInputs();

			// read in OI proph efficacy (for primary proph, primary OIs only in LDC model)
			readAndSkipPast( scratch, inputFile );
			readAndSkipPast( "EffPriOIs", inputFile );
			for ( j = 0; j < OI_NUM; ++j )
				fscanf( inputFile, "%lf", &(pedsProphsInputs[PROPH_PRIMARY][k][i]->primaryOIEfficacy[j]) );

			// read in OI primary proph efficacy on secondary OIs
			readAndSkipPast( scratch, inputFile );
			readAndSkipPast( "EffSecOIs", inputFile );
			for ( j = 0; j < OI_NUM; ++j )
				fscanf( inputFile, "%lf", &(pedsProphsInputs[PROPH_PRIMARY][k][i]->secondaryOIEfficacy[j]) );

			// read in proph resist prob, level of proph resistance, time of proph resistance,
			// cost factor of proph resistance, and mortality factor of proph resistance for the primary Peds proph
			readAndSkipPast( scratch, inputFile );
			readAndSkipPast( "Resist", inputFile );
			fscanf( inputFile, "%lf", &(pedsProphsInputs[PROPH_PRIMARY][k][i]->monthlyProbResistance) );
			fscanf( inputFile, "%lf", &(pedsProphsInputs[PROPH_PRIMARY][k][i]->percentResistance) );
			fscanf( inputFile, "%d", &(pedsProphsInputs[PROPH_PRIMARY][k][i]->timeOfResistance) );
			fscanf( inputFile, "%lf", &(pedsProphsInputs[PROPH_PRIMARY][k][i]->costFactorResistance) );
			fscanf( inputFile, "%lf", &(pedsProphsInputs[PROPH_PRIMARY][k][i]->mortalityFactorResistance) );

			// read in min & maj tox for proph
			readAndSkipPast( scratch, inputFile );
			readAndSkipPast( "Tox", inputFile );
			fscanf( inputFile, "%lf", &(pedsProphsInputs[PROPH_PRIMARY][k][i]->probMinorToxicity) );
			fscanf( inputFile, "%lf", &(pedsProphsInputs[PROPH_PRIMARY][k][i]->probMajorToxicity) );
			fscanf( inputFile, "%d", &(pedsProphsInputs[PROPH_PRIMARY][k][i]->monthsToToxicity) );
			fscanf( inputFile, "%lf", &(pedsProphsInputs[PROPH_PRIMARY][k][i]->probDeathMajorToxicity) );	

			// read in costs and QOL for proph
			readAndSkipPast( scratch, inputFile );
			readAndSkipPast( "CostQOL", inputFile );
			fscanf( inputFile, "%lf", &(pedsProphsInputs[PROPH_PRIMARY][k][i]->costMonthly) );
			fscanf( inputFile, "%lf", &(pedsProphsInputs[PROPH_PRIMARY][k][i]->costMinorToxicity) );
			fscanf( inputFile, "%lf", &(pedsProphsInputs[PROPH_PRIMARY][k][i]->QOLMinorToxicity) );
			fscanf( inputFile, "%lf", &(pedsProphsInputs[PROPH_PRIMARY][k][i]->costMajorToxicity) );
			fscanf( inputFile, "%lf", &(pedsProphsInputs[PROPH_PRIMARY][k][i]->QOLMajorToxicity) );

			// read in proph switching inputs
			readAndSkipPast(scratch, inputFile);
			readAndSkipPast("Switch", inputFile);
			fscanf( inputFile, "%d", &(pedsProphsInputs[PROPH_PRIMARY][k][i]->monthsToSwitch) );
			fscanf( inputFile, "%d", &tempBool);
			pedsProphsInputs[PROPH_PRIMARY][k][i]->switchOnMinorToxicity = (bool) tempBool;
			fscanf( inputFile, "%d", &tempBool);
			pedsProphsInputs[PROPH_PRIMARY][k][i]->switchOnMajorToxicity = (bool) tempBool;
		}
	}

	for ( k = 0; k < OI_NUM; ++k) {
		for ( i = 0; i < PROPH_NUM; ++i ) {
			// read in OI proph id and name
			sprintf( scratch, "OI%d_SecProph%dPeds", k + 1, i + 1 );
			readAndSkipPast( scratch, inputFile );
			readAndSkipPast( "Id", inputFile );
			int idNum;
			fscanf( inputFile, " %d", &idNum);
			// continue to next proph if this one is unspecified
			if (idNum == NOT_APPL) {
				pedsProphsInputs[PROPH_SECONDARY][k][i] = NULL;
				continue;
			}
			// allocate a proph input structure
			pedsProphsInputs[PROPH_SECONDARY][k][i] = new ProphInputs();

			// read in OI proph efficacy (for primary proph, primary OIs only in LDC model)
			readAndSkipPast( scratch, inputFile );
			readAndSkipPast( "EffPriOIs", inputFile );
			for ( j = 0; j < OI_NUM; ++j )
				fscanf( inputFile, "%lf", &(pedsProphsInputs[PROPH_SECONDARY][k][i]->primaryOIEfficacy[j]) );

			// read in OI primary proph efficacy on secondary OIs
			readAndSkipPast( scratch, inputFile );
			readAndSkipPast( "EffSecOIs", inputFile );
			for ( j = 0; j < OI_NUM; ++j )
				fscanf( inputFile, "%lf", &(pedsProphsInputs[PROPH_SECONDARY][k][i]->secondaryOIEfficacy[j]) );

			// read in proph resist prob, level of proph resistance, time of proph resistance,
			// cost factor of proph resistance, and mortality factor of proph resistance for the secondary Peds proph
			readAndSkipPast( scratch, inputFile );
			readAndSkipPast( "Resist", inputFile );
			fscanf( inputFile, "%lf", &(pedsProphsInputs[PROPH_SECONDARY][k][i]->monthlyProbResistance) );
			fscanf( inputFile, "%lf", &(pedsProphsInputs[PROPH_SECONDARY][k][i]->percentResistance) );
			fscanf( inputFile, "%d", &(pedsProphsInputs[PROPH_SECONDARY][k][i]->timeOfResistance) );
			fscanf( inputFile, "%lf", &(pedsProphsInputs[PROPH_SECONDARY][k][i]->costFactorResistance) );
			fscanf( inputFile, "%lf", &(pedsProphsInputs[PROPH_SECONDARY][k][i]->mortalityFactorResistance) );

			// read in min & maj tox for proph
			readAndSkipPast( scratch, inputFile );
			readAndSkipPast( "Tox", inputFile );
			fscanf( inputFile, "%lf", &(pedsProphsInputs[PROPH_SECONDARY][k][i]->probMinorToxicity) );
			fscanf( inputFile, "%lf", &(pedsProphsInputs[PROPH_SECONDARY][k][i]->probMajorToxicity) );
			fscanf( inputFile, "%d", &(pedsProphsInputs[PROPH_SECONDARY][k][i]->monthsToToxicity) );
			fscanf( inputFile, "%lf", &(pedsProphsInputs[PROPH_SECONDARY][k][i]->probDeathMajorToxicity) );

			// read in costs and QOL for proph
			readAndSkipPast( scratch, inputFile );
			readAndSkipPast( "CostQOL", inputFile );
			fscanf( inputFile, "%lf", &(pedsProphsInputs[PROPH_SECONDARY][k][i]->costMonthly) );
			fscanf( inputFile, "%lf", &(pedsProphsInputs[PROPH_SECONDARY][k][i]->costMinorToxicity) );
			fscanf( inputFile, "%lf", &(pedsProphsInputs[PROPH_SECONDARY][k][i]->QOLMinorToxicity) );
			fscanf( inputFile, "%lf", &(pedsProphsInputs[PROPH_SECONDARY][k][i]->costMajorToxicity) );
			fscanf( inputFile, "%lf", &(pedsProphsInputs[PROPH_SECONDARY][k][i]->QOLMajorToxicity) );

			// read in proph switching inputs
			readAndSkipPast(scratch, inputFile);
			readAndSkipPast("Switch", inputFile);
			fscanf( inputFile, "%d", &(pedsProphsInputs[PROPH_SECONDARY][k][i]->monthsToSwitch) );
			fscanf( inputFile, "%d", &tempBool);
			pedsProphsInputs[PROPH_SECONDARY][k][i]->switchOnMinorToxicity = (bool) tempBool;
			fscanf( inputFile, "%d", &tempBool);
			pedsProphsInputs[PROPH_SECONDARY][k][i]->switchOnMajorToxicity = (bool) tempBool;
		}
	}
} /* end readPedsProphInputs */

/* readPedsARTInputs reads data from the ARTs tab of the input sheet */
void SimContext::readPedsARTInputs() {
	char tmpBuf[256], tmpBuf2[256];
	int i, j, k, tempBool;
	double tempCost;
	FILE *file = inputFile;

	for (int artNum = 1; artNum <= ART_NUM_LINES; artNum++) {
		// read in regimen id num and name
		sprintf(tmpBuf, "ART%dIdPeds", artNum);
		readAndSkipPast( tmpBuf, file );
		int idNum;
		fscanf( file, " %d", &idNum );
		// skip to next regimen if this one is not specified
		if (idNum == NOT_APPL) {
			pedsARTInputs[artNum - 1] = NULL;
			continue;
		}
		// create new regimen input structure
		pedsARTInputs[artNum - 1] = new PedsARTInputs();
		PedsARTInputs &pedsART = *(pedsARTInputs[artNum - 1]);

		// read in one-time startup cost
		sprintf(tmpBuf, "ART%dInitCostPeds", artNum);
		readAndSkipPast( tmpBuf, file );
		for (i = 0; i < PEDS_ART_COST_AGE_CAT_NUM; i++)
			fscanf( file, "%lf", &pedsART.costInitial[i]);
		// read in monthly cost
		sprintf(tmpBuf, "ART%dMthCostPeds", artNum);
		readAndSkipPast( tmpBuf, file );
		for (i = 0; i < PEDS_ART_COST_AGE_CAT_NUM; i++)
			fscanf( file, "%lf", &pedsART.costMonthly[i]);

		// read in efficacy time horizon
		sprintf(tmpBuf, "ART%dEffTimeHorizonPeds", artNum);
		readAndSkipPast( tmpBuf, file );
		fscanf( file, "%d %d", &pedsART.efficacyTimeHorizonEarly, &pedsART.efficacyTimeHorizonLate );

		// read in mth by which all would fail
		sprintf(tmpBuf, "ART%dMthForceFailPeds", artNum);
		readAndSkipPast( tmpBuf, file );
		fscanf( file, "%d %d", &pedsART.forceFailAtMonthEarly, &pedsART.forceFailAtMonthLate );

		// read in CD4 effect on ART
		sprintf(tmpBuf, "ART%dMthStageCD4Eff_SuccPedsEarly", artNum);
		readAndSkipPast( tmpBuf, file );
		fscanf( file, "%d %d", &(pedsART.stageBoundsCD4PercentageChangeOnSuppARTEarly[0]),
				&(pedsART.stageBoundsCD4PercentageChangeOnSuppARTEarly[1]));
		sprintf(tmpBuf, "ART%dCD4EffSlope_SuccPedsEarly", artNum);
		for (j = 0; j < PEDS_AGE_EARLY_NUM; j++) {
			for (k = 0; k < CD4_RESPONSE_NUM_TYPES; k++) {
				sprintf(tmpBuf2, "%s%s", PEDS_AGE_CAT_STRS[j], CD4_RESPONSE_STRS[k]);
				readAndSkipPast2( tmpBuf, tmpBuf2, file );
				fscanf( file, "%lf %lf %lf %lf %lf %lf",
					&(pedsART.CD4PercentageChangeOnSuppARTMeanEarly[j][k][0]), &(pedsART.CD4PercentageChangeOnSuppARTStdDevEarly[j][k][0]),
					&(pedsART.CD4PercentageChangeOnSuppARTMeanEarly[j][k][1]), &(pedsART.CD4PercentageChangeOnSuppARTStdDevEarly[j][k][1]),
					&(pedsART.CD4PercentageChangeOnSuppARTMeanEarly[j][k][2]), &(pedsART.CD4PercentageChangeOnSuppARTStdDevEarly[j][k][2]));
			}
		}
		sprintf(tmpBuf, "ART%dMthStageCD4Eff_SuccPedsLate", artNum);
		readAndSkipPast( tmpBuf, file );
		fscanf( file, "%d %d", &(pedsART.stageBoundsCD4ChangeOnSuppARTLate[0]),
				&(pedsART.stageBoundsCD4ChangeOnSuppARTLate[1]));
		sprintf(tmpBuf, "ART%dCD4EffSlope_SuccPedsLate", artNum);
		for (j = 0; j < CD4_RESPONSE_NUM_TYPES; j++) {
			readAndSkipPast2(tmpBuf, CD4_RESPONSE_STRS[j], file);
			fscanf(file, "%lf %lf %lf %lf %lf %lf",
				&(pedsART.CD4ChangeOnSuppARTMeanLate[j][0]), &(pedsART.CD4ChangeOnSuppARTStdDevLate[j][0]),
				&(pedsART.CD4ChangeOnSuppARTMeanLate[j][1]), &(pedsART.CD4ChangeOnSuppARTStdDevLate[j][1]),
				&(pedsART.CD4ChangeOnSuppARTMeanLate[j][2]), &(pedsART.CD4ChangeOnSuppARTStdDevLate[j][2]));
		}
		
		sprintf(tmpBuf, "ART%dMthStageCD4Eff_FailPedsEarly", artNum);
		readAndSkipPast( tmpBuf, file );
		fscanf( file, "%d", &(pedsART.stageBoundCD4PercentageChangeOnARTFailEarly));
		sprintf(tmpBuf, "ART%dCD4EffMult_FailPedsEarly", artNum);
		for (j = 0; j < CD4_RESPONSE_NUM_TYPES; j++) {
			readAndSkipPast2(tmpBuf, CD4_RESPONSE_STRS[j], file);
			fscanf( file, "%lf %lf",
				&(pedsART.CD4PercentageMultiplierOnFailedARTEarly[j][0]),
				&(pedsART.CD4PercentageMultiplierOnFailedARTEarly[j][1]));
		}
		sprintf(tmpBuf, "ART%dMthCD4SecStdDevPedsEarly", artNum);
		readAndSkipPast( tmpBuf, file );
		fscanf( file, "%lf", &pedsART.secondaryCD4PercentageChangeOnARTStdDevEarly);
		sprintf(tmpBuf, "ART%dMthStageCD4Eff_FailPedsLate", artNum);
		readAndSkipPast( tmpBuf, file );
		fscanf( file, "%d", &(pedsART.stageBoundCD4ChangeOnARTFailLate));
		sprintf(tmpBuf, "ART%dCD4EffMult_FailPedsLate", artNum);
		for (j = 0; j < CD4_RESPONSE_NUM_TYPES; j++) {
			readAndSkipPast2(tmpBuf, CD4_RESPONSE_STRS[j], file);
			fscanf( file, "%lf %lf",
				&(pedsART.CD4MultiplierOnFailedARTLate[j][0]),
				&(pedsART.CD4MultiplierOnFailedARTLate[j][1]));
		}
		sprintf(tmpBuf, "ART%dMthCD4SecStdDevPedsLate", artNum);
		readAndSkipPast( tmpBuf, file );
		fscanf( file, "%lf", &pedsART.secondaryCD4ChangeOnARTStdDevLate);

		// read in CD4 effect off ART
		sprintf(tmpBuf, "ART%dCD4EffOffART_SuccPedsEarly", artNum);
		readAndSkipPast( tmpBuf, file );
		fscanf( file, "%lf %lf", &(pedsART.monthlyCD4PercentageMultiplierOffARTPreSetpointEarly[ART_EFF_SUCCESS]),
			&(pedsART.monthlyCD4PercentageMultiplierOffARTPostSetpointEarly[ART_EFF_SUCCESS]) );
		sprintf(tmpBuf, "ART%dCD4EffOffART_FailPedsEarly", artNum);
		readAndSkipPast( tmpBuf, file );
		fscanf( file, "%lf %lf", &(pedsART.monthlyCD4PercentageMultiplierOffARTPreSetpointEarly[ART_EFF_FAILURE]),
			&(pedsART.monthlyCD4PercentageMultiplierOffARTPostSetpointEarly[ART_EFF_FAILURE]) );
		sprintf(tmpBuf, "ART%dCD4EffOffART_SuccPedsLate", artNum);
		readAndSkipPast( tmpBuf, file );
		fscanf( file, "%lf %lf", &(pedsART.monthlyCD4MultiplierOffARTPreSetpointLate[ART_EFF_SUCCESS]),
			&(pedsART.monthlyCD4MultiplierOffARTPostSetpointLate[ART_EFF_SUCCESS]) );
		sprintf(tmpBuf, "ART%dCD4EffOffART_FailPedsLate", artNum);
		readAndSkipPast( tmpBuf, file );
		fscanf( file, "%lf %lf", &(pedsART.monthlyCD4MultiplierOffARTPreSetpointLate[ART_EFF_FAILURE]),
			&(pedsART.monthlyCD4MultiplierOffARTPostSetpointLate[ART_EFF_FAILURE]) );

		// read in HVL change probability
		sprintf(tmpBuf, "ART%dHVLChgProbPedsEarly", artNum);
		readAndSkipPast2( tmpBuf, "Supp", file );
		fscanf( file, "%lf %d", &(pedsART.monthlyProbHVLChangeEarly[ART_EFF_SUCCESS]),
				&(pedsART.monthlyNumStrataHVLChangeEarly[ART_EFF_SUCCESS]) );
		
		sprintf(tmpBuf, "ART%dHVLChgProbPedsEarly", artNum);
		readAndSkipPast2( tmpBuf, "Fail", file );
		fscanf( file, "%lf %d", &(pedsART.monthlyProbHVLChangeEarly[ART_EFF_FAILURE]),
				&(pedsART.monthlyNumStrataHVLChangeEarly[ART_EFF_FAILURE]) );
		sprintf(tmpBuf, "ART%dHVLChgProbPedsLate", artNum);
		readAndSkipPast2( tmpBuf, "Supp", file );
		fscanf( file, "%lf %d", &(pedsART.monthlyProbHVLChangeLate[ART_EFF_SUCCESS]),
				&(pedsART.monthlyNumStrataHVLChangeLate[ART_EFF_SUCCESS]) );
		sprintf(tmpBuf, "ART%dHVLChgProbPedsLate", artNum);
		readAndSkipPast2( tmpBuf, "Fail", file );
		fscanf( file, "%lf %d", &(pedsART.monthlyProbHVLChangeLate[ART_EFF_FAILURE]),
				&(pedsART.monthlyNumStrataHVLChangeLate[ART_EFF_FAILURE]) );

		//read regimen specific heterogeneity inputs
		sprintf(tmpBuf, "PedsART%dPropMthCostNonRespondersEarly", artNum);
		readAndSkipPast(tmpBuf, file);
		fscanf(file, "%lf", &(pedsART.propMthCostNonRespondersEarly));

		sprintf(tmpBuf, "PedsART%dProbRestartRegimenEarly", artNum);
		readAndSkipPast(tmpBuf, file);
		fscanf(file, "%lf %lf %lf", &(pedsART.probRestartARTRegimenAfterFailureEarly[RESP_TYPE_FULL]),&(pedsART.probRestartARTRegimenAfterFailureEarly[RESP_TYPE_PARTIAL]),&(pedsART.probRestartARTRegimenAfterFailureEarly[RESP_TYPE_NON]));

		sprintf(tmpBuf, "PedsART%dHetPropRespRegCoeffEarly", artNum);
		readAndSkipPast(tmpBuf, file);
		fscanf(file, "%lf %lf", &(pedsART.propRespondARTRegimenLogitMeanEarly), &(pedsART.propRespondARTRegimenLogitStdDevEarly));

		sprintf(tmpBuf, "PedsART%dHetOutcomesEarly", artNum);
		readAndSkipPast(tmpBuf, file);
		readAndSkipPast("Supp",file);
		fscanf(file, "%lf %lf %lf %lf %lf", &(pedsART.responseTypeThresholdsEarly[HET_OUTCOME_SUPP][0]), &(pedsART.responseTypeThresholdsEarly[HET_OUTCOME_SUPP][1]),&(pedsART.responseTypeValuesEarly[HET_OUTCOME_SUPP][0]),&(pedsART.responseTypeValuesEarly[HET_OUTCOME_SUPP][1]), &(pedsART.responseTypeExponentsEarly[HET_OUTCOME_SUPP]));
		readAndSkipPast(tmpBuf, file);
		readAndSkipPast("LateFail",file);
		fscanf(file, "%lf %lf %lf %lf %lf", &(pedsART.responseTypeThresholdsEarly[HET_OUTCOME_LATEFAIL][0]), &(pedsART.responseTypeThresholdsEarly[HET_OUTCOME_LATEFAIL][1]),&(pedsART.responseTypeValuesEarly[HET_OUTCOME_LATEFAIL][0]),&(pedsART.responseTypeValuesEarly[HET_OUTCOME_LATEFAIL][1]), &(pedsART.responseTypeExponentsEarly[HET_OUTCOME_LATEFAIL]));
		readAndSkipPast(tmpBuf, file);
		readAndSkipPast("ARTEffectOI",file);
		fscanf(file, "%lf %lf", &(pedsART.responseTypeThresholdsEarly[HET_OUTCOME_ARTEFFECT_OI][0]), &(pedsART.responseTypeThresholdsEarly[HET_OUTCOME_ARTEFFECT_OI][1]));
		readAndSkipPast(tmpBuf, file);
		readAndSkipPast("ARTEffectCHRMs",file);
		fscanf(file, "%lf %lf", &(pedsART.responseTypeThresholdsEarly[HET_OUTCOME_ARTEFFECT_CHRMS][0]), &(pedsART.responseTypeThresholdsEarly[HET_OUTCOME_ARTEFFECT_CHRMS][1]));
		readAndSkipPast(tmpBuf, file);
		readAndSkipPast("ARTEffectMort",file);
		fscanf(file, "%lf %lf", &(pedsART.responseTypeThresholdsEarly[HET_OUTCOME_ARTEFFECT_MORT][0]), &(pedsART.responseTypeThresholdsEarly[HET_OUTCOME_ARTEFFECT_MORT][1]));
		readAndSkipPast(tmpBuf, file);
		readAndSkipPast("Resist",file);
		fscanf(file, "%lf %lf", &(pedsART.responseTypeThresholdsEarly[HET_OUTCOME_RESIST][0]), &(pedsART.responseTypeThresholdsEarly[HET_OUTCOME_RESIST][1]));
		readAndSkipPast(tmpBuf, file);
		readAndSkipPast("Tox",file);
		fscanf(file, "%lf %lf", &(pedsART.responseTypeThresholdsEarly[HET_OUTCOME_TOX][0]), &(pedsART.responseTypeThresholdsEarly[HET_OUTCOME_TOX][1]));
		readAndSkipPast(tmpBuf, file);
		readAndSkipPast("Cost",file);
		fscanf(file, "%lf %lf", &(pedsART.responseTypeThresholdsEarly[HET_OUTCOME_COST][0]), &(pedsART.responseTypeThresholdsEarly[HET_OUTCOME_COST][1]));
		readAndSkipPast(tmpBuf, file);
		readAndSkipPast("RestartAfterFail",file);
		fscanf(file, "%lf %lf", &(pedsART.responseTypeThresholdsEarly[HET_OUTCOME_RESTART][0]), &(pedsART.responseTypeThresholdsEarly[HET_OUTCOME_RESTART][1]));
		readAndSkipPast(tmpBuf, file);
		readAndSkipPast("Resuppression",file);
		fscanf(file, "%lf %lf %lf %lf %lf", &(pedsART.responseTypeThresholdsEarly[HET_OUTCOME_RESUPP][0]), &(pedsART.responseTypeThresholdsEarly[HET_OUTCOME_RESUPP][1]),&(pedsART.responseTypeValuesEarly[HET_OUTCOME_RESUPP][0]),&(pedsART.responseTypeValuesEarly[HET_OUTCOME_RESUPP][1]), &(pedsART.responseTypeExponentsEarly[HET_OUTCOME_RESUPP]));

		sprintf(tmpBuf, "PedsART%dARTEffectOnFailedARTEarly", artNum);
		readAndSkipPast(tmpBuf, file);
		fscanf(file, "%d", &tempBool);
        pedsART.applyARTEffectOnFailedARTEarly = (bool) tempBool;
		
		sprintf(tmpBuf, "PedsART%dPropMthCostNonRespondersLate", artNum);
		readAndSkipPast(tmpBuf, file);
		fscanf(file, "%lf", &(pedsART.propMthCostNonRespondersLate));

		sprintf(tmpBuf, "PedsART%dProbRestartRegimenLate", artNum);
		readAndSkipPast(tmpBuf, file);
		fscanf(file, "%lf %lf %lf", &(pedsART.probRestartARTRegimenAfterFailureLate[RESP_TYPE_FULL]),&(pedsART.probRestartARTRegimenAfterFailureLate[RESP_TYPE_PARTIAL]),&(pedsART.probRestartARTRegimenAfterFailureLate[RESP_TYPE_NON]));

		sprintf(tmpBuf, "PedsART%dHetPropRespRegCoeffLate", artNum);
		readAndSkipPast(tmpBuf, file);
		fscanf(file, "%lf %lf", &(pedsART.propRespondARTRegimenLogitMeanLate), &(pedsART.propRespondARTRegimenLogitStdDevLate));

		sprintf(tmpBuf, "PedsART%dHetOutcomesLate", artNum);
		readAndSkipPast(tmpBuf, file);
		readAndSkipPast("Supp",file);
		fscanf(file, "%lf %lf %lf %lf %lf", &(pedsART.responseTypeThresholdsLate[HET_OUTCOME_SUPP][0]), &(pedsART.responseTypeThresholdsLate[HET_OUTCOME_SUPP][1]),&(pedsART.responseTypeValuesLate[HET_OUTCOME_SUPP][0]),&(pedsART.responseTypeValuesLate[HET_OUTCOME_SUPP][1]), &(pedsART.responseTypeExponentsLate[HET_OUTCOME_SUPP]));
		readAndSkipPast(tmpBuf, file);
		readAndSkipPast("LateFail",file);
		fscanf(file, "%lf %lf %lf %lf %lf", &(pedsART.responseTypeThresholdsLate[HET_OUTCOME_LATEFAIL][0]), &(pedsART.responseTypeThresholdsLate[HET_OUTCOME_LATEFAIL][1]),&(pedsART.responseTypeValuesLate[HET_OUTCOME_LATEFAIL][0]),&(pedsART.responseTypeValuesLate[HET_OUTCOME_LATEFAIL][1]), &(pedsART.responseTypeExponentsLate[HET_OUTCOME_LATEFAIL]));
		readAndSkipPast(tmpBuf, file);
		readAndSkipPast("ARTEffectOI",file);
		fscanf(file, "%lf %lf", &(pedsART.responseTypeThresholdsLate[HET_OUTCOME_ARTEFFECT_OI][0]), &(pedsART.responseTypeThresholdsLate[HET_OUTCOME_ARTEFFECT_OI][1]));
		readAndSkipPast(tmpBuf, file);
		readAndSkipPast("ARTEffectCHRMs",file);
		fscanf(file, "%lf %lf", &(pedsART.responseTypeThresholdsLate[HET_OUTCOME_ARTEFFECT_CHRMS][0]), &(pedsART.responseTypeThresholdsLate[HET_OUTCOME_ARTEFFECT_CHRMS][1]));
		readAndSkipPast(tmpBuf, file);
		readAndSkipPast("ARTEffectMort",file);
		fscanf(file, "%lf %lf", &(pedsART.responseTypeThresholdsLate[HET_OUTCOME_ARTEFFECT_MORT][0]), &(pedsART.responseTypeThresholdsLate[HET_OUTCOME_ARTEFFECT_MORT][1]));
		readAndSkipPast(tmpBuf, file);
		readAndSkipPast("Resist",file);
		fscanf(file, "%lf %lf", &(pedsART.responseTypeThresholdsLate[HET_OUTCOME_RESIST][0]), &(pedsART.responseTypeThresholdsLate[HET_OUTCOME_RESIST][1]));
		readAndSkipPast(tmpBuf, file);
		readAndSkipPast("Tox",file);
		fscanf(file, "%lf %lf", &(pedsART.responseTypeThresholdsLate[HET_OUTCOME_TOX][0]), &(pedsART.responseTypeThresholdsLate[HET_OUTCOME_TOX][1]));
		readAndSkipPast(tmpBuf, file);
		readAndSkipPast("Cost",file);
		fscanf(file, "%lf %lf", &(pedsART.responseTypeThresholdsLate[HET_OUTCOME_COST][0]), &(pedsART.responseTypeThresholdsLate[HET_OUTCOME_COST][1]));
		readAndSkipPast(tmpBuf, file);
		readAndSkipPast("RestartAfterFail",file);
		fscanf(file, "%lf %lf", &(pedsART.responseTypeThresholdsLate[HET_OUTCOME_RESTART][0]), &(pedsART.responseTypeThresholdsLate[HET_OUTCOME_RESTART][1]));
		readAndSkipPast(tmpBuf, file);
		readAndSkipPast("Resuppression",file);
		fscanf(file, "%lf %lf %lf %lf %lf", &(pedsART.responseTypeThresholdsLate[HET_OUTCOME_RESUPP][0]), &(pedsART.responseTypeThresholdsLate[HET_OUTCOME_RESUPP][1]),&(pedsART.responseTypeValuesLate[HET_OUTCOME_RESUPP][0]),&(pedsART.responseTypeValuesLate[HET_OUTCOME_RESUPP][1]), &(pedsART.responseTypeExponentsLate[HET_OUTCOME_RESUPP]));
		sprintf(tmpBuf, "PedsART%dARTEffectOnFailedARTLate", artNum);
		readAndSkipPast(tmpBuf, file);
		fscanf(file, "%d", &tempBool);
        pedsART.applyARTEffectOnFailedARTLate = (bool) tempBool;

	}
} /* end readPedsARTInputs */


/* readPedsCostInputs reads data from the PedsCost tab of the input sheet */
void SimContext::readPedsCostInputs() {
	char tmpBuf[256];
	int i, j, k;

	for (int t=1; t <=PEDS_COST_AGE_CAT_NUM;t++){
		// read in acute OI costs
		for ( i = 0; i < OI_NUM; ++i ) {
			sprintf(tmpBuf, "Peds%dCostAcuteOI_noART_treated", t);
			readAndSkipPast( tmpBuf, inputFile );
			readAndSkipPast( OI_STRS[i], inputFile );
			for (j = 0; j < COST_NUM_TYPES; j++) {
				fscanf(inputFile, "%lf", &(pedsCostInputs.acuteOICostTreated[t-1][ART_OFF_STATE][i][j]) );
			}
		}
		for ( i = 0; i < OI_NUM; ++i ) {
			sprintf(tmpBuf, "Peds%dCostAcuteOI_noART_untreated", t);
			readAndSkipPast( tmpBuf, inputFile );
			readAndSkipPast( OI_STRS[i], inputFile );
			for (j = 0; j < COST_NUM_TYPES; j++) {
				fscanf(inputFile, "%lf", &(pedsCostInputs.acuteOICostUntreated[t-1][ART_OFF_STATE][i][j]) );
			}
		}
		for ( i = 0; i < OI_NUM; ++i ) {
			sprintf(tmpBuf, "Peds%dCostAcuteOI_onART_treated", t);
			readAndSkipPast( tmpBuf, inputFile );
			readAndSkipPast( OI_STRS[i], inputFile );
			for (j = 0; j < COST_NUM_TYPES; j++) {
				fscanf(inputFile, "%lf", &(pedsCostInputs.acuteOICostTreated[t-1][ART_ON_STATE][i][j]) );
			}
		}
		for ( i = 0; i < OI_NUM; ++i ) {
			sprintf(tmpBuf, "Peds%dCostAcuteOI_onART_untreated", t);
			readAndSkipPast( tmpBuf, inputFile );
			readAndSkipPast( OI_STRS[i], inputFile );
			for (j = 0; j < COST_NUM_TYPES; j++) {
				fscanf(inputFile, "%lf", &(pedsCostInputs.acuteOICostUntreated[t-1][ART_ON_STATE][i][j]) );
			}
		}

		// read in CD4 / HVL test costs
		sprintf(tmpBuf, "Peds%dCostCD4Test", t);
		readAndSkipPast( tmpBuf, inputFile );
		for (i = 0; i < COST_NUM_TYPES; i++) {
			fscanf(inputFile, "%lf", &(pedsCostInputs.CD4TestCost[t-1][i]) );
		}
		sprintf(tmpBuf, "Peds%dCostHVLTest", t);
		readAndSkipPast( tmpBuf, inputFile );
		for (i = 0; i < COST_NUM_TYPES; i++) {
			fscanf(inputFile, "%lf", &(pedsCostInputs.HVLTestCost[t-1][i]) );
		}

		// read in death from OI costs
		for ( i = 0; i < DTH_NUM_CAUSES_BASIC; ++i ) {
			sprintf(tmpBuf, "Peds%dCostDth_noART_treated", t);
			readAndSkipPast( tmpBuf, inputFile );
			readAndSkipPast( DTH_CAUSES_STRS[i], inputFile);
			for (j = 0; j < COST_NUM_TYPES; j++) {
				fscanf(inputFile, "%lf", &(pedsCostInputs.deathCostTreated[t-1][ART_OFF_STATE][i][j]) );
			}
		}
		for ( i = 0; i < DTH_NUM_CAUSES_BASIC; ++i ) {
			sprintf(tmpBuf, "Peds%dCostDth_noART_untreated", t);
			readAndSkipPast( tmpBuf, inputFile );
			readAndSkipPast( DTH_CAUSES_STRS[i], inputFile);
			for (j = 0; j < COST_NUM_TYPES; j++) {
				fscanf(inputFile, "%lf", &(pedsCostInputs.deathCostUntreated[t-1][ART_OFF_STATE][i][j]) );
			}
		}
		for ( i = 0; i < DTH_NUM_CAUSES_BASIC; ++i ) {
			sprintf(tmpBuf, "Peds%dCostDth_onART_treated", t);
			readAndSkipPast( tmpBuf, inputFile );
			readAndSkipPast( DTH_CAUSES_STRS[i], inputFile);
			for (j = 0; j < COST_NUM_TYPES; j++) {
				fscanf(inputFile, "%lf", &(pedsCostInputs.deathCostTreated[t-1][ART_ON_STATE][i][j]) );
			}
		}
		for ( i = 0; i < DTH_NUM_CAUSES_BASIC; ++i ) {
			sprintf(tmpBuf, "Peds%dCostDth_onART_untreated", t);
			readAndSkipPast( tmpBuf, inputFile );
			readAndSkipPast( DTH_CAUSES_STRS[i], inputFile);
			for (j = 0; j < COST_NUM_TYPES; j++) {
				fscanf(inputFile, "%lf", &(pedsCostInputs.deathCostUntreated[t-1][ART_ON_STATE][i][j]) );
			}
		}
	}

	// read in routine care costs for HIV-neg
	readAndSkipPast("PedsCostRoutine_HIVneg_dmed", inputFile);
	for (i = 0; i < GENDER_NUM; i++) {
		for (j = 0; j < PEDS_COST_AGE_CAT_NUM; j++) {
			fscanf(inputFile, "%lf", &(pedsCostInputs.routineCareCostHIVNegative[i][j][COST_DIR_MED]));
		}
	}
	readAndSkipPast("PedsCostRoutine_HIVneg_nmed", inputFile);
	for (i = 0; i < GENDER_NUM; i++) {
		for (j = 0; j < PEDS_COST_AGE_CAT_NUM; j++) {
			fscanf(inputFile, "%lf", &(pedsCostInputs.routineCareCostHIVNegative[i][j][COST_DIR_NONMED]));
		}
	}
	readAndSkipPast("PedsCostRoutine_HIVneg_time", inputFile);
	for (i = 0; i < GENDER_NUM; i++) {
		for (j = 0; j < PEDS_COST_AGE_CAT_NUM; j++) {
			fscanf(inputFile, "%lf", &(pedsCostInputs.routineCareCostHIVNegative[i][j][COST_TIME]));
		}
	}
	readAndSkipPast("PedsCostRoutine_HIVneg_indr", inputFile);
	for (i = 0; i < GENDER_NUM; i++) {
		for (j = 0; j < PEDS_COST_AGE_CAT_NUM; j++) {
			fscanf(inputFile, "%lf", &(pedsCostInputs.routineCareCostHIVNegative[i][j][COST_INDIR]));
		}
	}
	// read in routine care costs for HIV positive, not on ART
	for (i = CD4_NUM_STRATA - 1; i >= 0; i--) {
		readAndSkipPast2("PedsCostRoutine_HIVpos_noART_dmed", CD4_STRATA_STRS[i], inputFile);
		for (j = 0; j < GENDER_NUM; j++) {
			for (k = 0; k < PEDS_COST_AGE_CAT_NUM; k++) {
				fscanf(inputFile, "%lf", &(pedsCostInputs.routineCareCostHIVPositive[ART_OFF_STATE][i][j][k][COST_DIR_MED]));
				}
		}
		readAndSkipPast2("PedsCostRoutine_HIVpos_noART_nmed", CD4_STRATA_STRS[i], inputFile);
		for (j = 0; j < GENDER_NUM; j++) {
			for (k = 0; k < PEDS_COST_AGE_CAT_NUM; k++) {
				fscanf(inputFile, "%lf", &(pedsCostInputs.routineCareCostHIVPositive[ART_OFF_STATE][i][j][k][COST_DIR_NONMED]));
			}
		}
		readAndSkipPast2("PedsCostRoutine_HIVpos_noART_time", CD4_STRATA_STRS[i], inputFile);
		for (j = 0; j < GENDER_NUM; j++) {
			for (k = 0; k < PEDS_COST_AGE_CAT_NUM; k++) {
				fscanf(inputFile, "%lf", &(pedsCostInputs.routineCareCostHIVPositive[ART_OFF_STATE][i][j][k][COST_TIME]));
			}
		}
		readAndSkipPast2("PedsCostRoutine_HIVpos_noART_indr", CD4_STRATA_STRS[i], inputFile);
		for (j = 0; j < GENDER_NUM; j++) {
			for (k = 0; k < PEDS_COST_AGE_CAT_NUM; k++) {
				fscanf(inputFile, "%lf", &(pedsCostInputs.routineCareCostHIVPositive[ART_OFF_STATE][i][j][k][COST_INDIR]));
			}
		}
	}
	// read in routine care costs for HIV positive, on ART
	for (i = CD4_NUM_STRATA - 1; i >= 0; i--) {
		readAndSkipPast2("PedsCostRoutine_HIVpos_onART_dmed", CD4_STRATA_STRS[i], inputFile);
		for (j = 0; j < GENDER_NUM; j++) {
			for (k = 0; k < PEDS_COST_AGE_CAT_NUM; k++) {
				fscanf(inputFile, "%lf", &(pedsCostInputs.routineCareCostHIVPositive[ART_ON_STATE][i][j][k][COST_DIR_MED]));

			}
		}
		readAndSkipPast2("PedsCostRoutine_HIVpos_onART_nmed", CD4_STRATA_STRS[i], inputFile);
		for (j = 0; j < GENDER_NUM; j++) {
			for (k = 0; k < PEDS_COST_AGE_CAT_NUM; k++) {
				fscanf(inputFile, "%lf", &(pedsCostInputs.routineCareCostHIVPositive[ART_ON_STATE][i][j][k][COST_DIR_NONMED]));
			}
		}
		readAndSkipPast2("PedsCostRoutine_HIVpos_onART_time", CD4_STRATA_STRS[i], inputFile);
		for (j = 0; j < GENDER_NUM; j++) {
			for (k = 0; k < PEDS_COST_AGE_CAT_NUM; k++) {
				fscanf(inputFile, "%lf", &(pedsCostInputs.routineCareCostHIVPositive[ART_ON_STATE][i][j][k][COST_TIME]));
			}
		}
		readAndSkipPast2("PedsCostRoutine_HIVpos_onART_indr", CD4_STRATA_STRS[i], inputFile);
		for (j = 0; j < GENDER_NUM; j++) {
			for (k = 0; k < PEDS_COST_AGE_CAT_NUM; k++) {
				fscanf(inputFile, "%lf", &(pedsCostInputs.routineCareCostHIVPositive[ART_ON_STATE][i][j][k][COST_INDIR]));
			}
		}
	}
} /* end readPedsCostInputs */

/* readEIDInputs reads data from the EID tab of the input sheet */
void SimContext::readEIDInputs() {
	int tempBool, i;
	char tmpBuf[256];

	// read in enable EID HIV testing module
	readAndSkipPast( "EnableHIVtestEID", inputFile );
	fscanf( inputFile, "%d", &tempBool);
	eidInputs.enableHIVTestingEID = (bool) tempBool;
	if (!pedsInputs.enablePediatricsModel)
		eidInputs.enableHIVTestingEID = false;
	// read in whether to use alt HIV+ stopping rule
	readAndSkipPast( "AltStopRuleEnableEID", inputFile );
	fscanf( inputFile, "%d", &tempBool);
	eidInputs.useAlternateStoppingRuleEID = (bool) tempBool;
	if (eidInputs.enableHIVTestingEID != true)
		eidInputs.useAlternateStoppingRuleEID = false;
	readAndSkipPast( "AltStopRuleTotHIVEID", inputFile );
	fscanf( inputFile, "%ld", &eidInputs.totalCohortsWithHIVPositiveLimitEID );
	readAndSkipPast( "AltStopRuleTotCohortEID", inputFile );
	fscanf( inputFile, "%ld", &eidInputs.totalCohortsLimitEID );

	//Read in Testing Administration inputs for EID
	readAndSkipPast( "EIDTestingAdminAssayUnknownPos", inputFile );
	for(i = 0; i < EID_NUM_ASSAYS; i++)
		fscanf( inputFile, "%d", &eidInputs.testingAdminAssay[PEDS_MATERNAL_KNOWLEDGE_NOT_KNOWN_POSITIVE][i]);
	readAndSkipPast( "EIDTestingAdminAgeUnknownPos", inputFile );
	for(i = 0; i < EID_NUM_ASSAYS; i++)
		fscanf( inputFile, "%d", &eidInputs.testingAdminAge[PEDS_MATERNAL_KNOWLEDGE_NOT_KNOWN_POSITIVE][i]);
	readAndSkipPast( "EIDTestingAdminProbPresentUnknownPos", inputFile );
	for(i = 0; i < EID_NUM_ASSAYS; i++)
		fscanf( inputFile, "%lf", &eidInputs.testingAdminProbPresent[PEDS_MATERNAL_KNOWLEDGE_NOT_KNOWN_POSITIVE][i]);
	readAndSkipPast( "EIDTestingAdminProbNonMaternalUnknownPos", inputFile );
	for(i = 0; i < EID_NUM_ASSAYS; i++)
		fscanf( inputFile, "%lf", &eidInputs.testingAdminProbNonMaternalCaregiver[PEDS_MATERNAL_KNOWLEDGE_NOT_KNOWN_POSITIVE][i]);
	readAndSkipPast( "EIDTestingAdminEIDVisitUnknownPos", inputFile );
	for(i = 0; i < EID_NUM_ASSAYS; i++){
		fscanf( inputFile, "%d", &tempBool);
		eidInputs.testingAdminIsEIDVisit[PEDS_MATERNAL_KNOWLEDGE_NOT_KNOWN_POSITIVE][i] = (bool) tempBool;
	}
	readAndSkipPast( "EIDTestingAdminReofferUnknownPos", inputFile );
	for(i = 0; i < EID_NUM_ASSAYS; i++){
		fscanf( inputFile, "%d", &tempBool);
		eidInputs.testingAdminReofferTestIfMissed[PEDS_MATERNAL_KNOWLEDGE_NOT_KNOWN_POSITIVE][i] = (bool) tempBool;
	}


	readAndSkipPast( "EIDTestingAdminAssayKnownPos", inputFile );
	for(i = 0; i < EID_NUM_ASSAYS; i++)
		fscanf( inputFile, "%d", &eidInputs.testingAdminAssay[PEDS_MATERNAL_KNOWLEDGE_KNOWN_POSITIVE][i]);
	readAndSkipPast( "EIDTestingAdminAgeKnownPos", inputFile );
	for(i = 0; i < EID_NUM_ASSAYS; i++)
		fscanf( inputFile, "%d", &eidInputs.testingAdminAge[PEDS_MATERNAL_KNOWLEDGE_KNOWN_POSITIVE][i]);
	readAndSkipPast( "EIDTestingAdminProbPresentKnownPos", inputFile );
	for(i = 0; i < EID_NUM_ASSAYS; i++)
		fscanf( inputFile, "%lf", &eidInputs.testingAdminProbPresent[PEDS_MATERNAL_KNOWLEDGE_KNOWN_POSITIVE][i]);
	readAndSkipPast( "EIDTestingAdminProbNonMaternalKnownPos", inputFile );
	for(i = 0; i < EID_NUM_ASSAYS; i++)
		fscanf( inputFile, "%lf", &eidInputs.testingAdminProbNonMaternalCaregiver[PEDS_MATERNAL_KNOWLEDGE_KNOWN_POSITIVE][i]);
	readAndSkipPast( "EIDTestingAdminEIDVisitKnownPos", inputFile );
	for(i = 0; i < EID_NUM_ASSAYS; i++){
		fscanf( inputFile, "%d", &tempBool);
		eidInputs.testingAdminIsEIDVisit[PEDS_MATERNAL_KNOWLEDGE_KNOWN_POSITIVE][i] = (bool) tempBool;
	}
	readAndSkipPast( "EIDTestingAdminReofferKnownPos", inputFile );
	for(i = 0; i < EID_NUM_ASSAYS; i++){
		fscanf( inputFile, "%d", &tempBool);
		eidInputs.testingAdminReofferTestIfMissed[PEDS_MATERNAL_KNOWLEDGE_KNOWN_POSITIVE][i] = (bool) tempBool;
	}

	//Read in age of seroreversion
	readAndSkipPast( "EIDAgeSeroreversion", inputFile );
	fscanf( inputFile, "%d %d", &eidInputs.ageOfSeroreversionMean, &eidInputs.ageOfSeroreversionStdDev);

	//Read in prob multipliers
	readAndSkipPast( "EIDMultProbPresentIfMissedVisit", inputFile );
	fscanf( inputFile, "%lf", &eidInputs.probMultMissedVisit);
	readAndSkipPast( "EIDMultProbOfferIfNonMaternal", inputFile );
	fscanf( inputFile, "%lf", &eidInputs.probMultNonMaternalCaregiver);
	readAndSkipPast( "EIDProbKnowledgePriorResult", inputFile );
	fscanf( inputFile, "%lf", &eidInputs.probKnowedgePriorResult);

	//Read in visit costs
	readAndSkipPast( "EIDCostVisit", inputFile );
	for(i = 0; i < EID_COST_VISIT_NUM; i++)
		fscanf( inputFile, "%lf", &eidInputs.costVisit[i]);

	/** Pediatric HIV TEST Cohort Characteristics */
	readAndSkipPast( "EIDProbDetectionOnOI", inputFile );
	for (i = 0; i < OI_NUM; ++i) {
		fscanf( inputFile, "%lf", &eidInputs.probHIVDetectionWithOI[i] );
	}

	readAndSkipPast( "EIDProbOIDetectionConfirmedLabTest", inputFile );
	fscanf( inputFile, "%lf", &eidInputs.probHIVDetectionWithOIConfirmedByLab );

	readAndSkipPast( "EIDOILabTestMonthsThreshold", inputFile );
	fscanf( inputFile, "%d", &eidInputs.hivDetectionWithOIMonthsThreshold );

	readAndSkipPast( "EIDOIAssayUnknownPos", inputFile );
	fscanf( inputFile, "%d %d", &eidInputs.hivDetectionWithOIAssayBeforeN1[PEDS_MATERNAL_KNOWLEDGE_NOT_KNOWN_POSITIVE],
			&eidInputs.hivDetectionWithOIAssayAfterN1[PEDS_MATERNAL_KNOWLEDGE_NOT_KNOWN_POSITIVE]);

	readAndSkipPast( "EIDOIAssayKnownPos", inputFile );
	fscanf( inputFile, "%d %d", &eidInputs.hivDetectionWithOIAssayBeforeN1[PEDS_MATERNAL_KNOWLEDGE_KNOWN_POSITIVE],
			&eidInputs.hivDetectionWithOIAssayAfterN1[PEDS_MATERNAL_KNOWLEDGE_KNOWN_POSITIVE]);

	/** Infant HIV Proph */

	for (int prophNum = 0; prophNum < INFANT_HIV_PROPHS_NUM; ++prophNum){
        EIDInputs::InfantHIVProph &infantProph = eidInputs.infantHIVProphs[prophNum];

        // Eligibility
        sprintf(tmpBuf, "InfantHIVProph%dEnable", prophNum);
        readAndSkipPast( tmpBuf, inputFile );
        fscanf( inputFile, "%d", &tempBool);
        infantProph.infantProphEnabled = (bool) tempBool;

        sprintf(tmpBuf, "InfantHIVProph%dMaxAge", prophNum);
        readAndSkipPast( tmpBuf, inputFile );
        fscanf( inputFile, "%d", &infantProph.infantProphMaxAge);

        sprintf(tmpBuf, "InfantHIVProph%dMaternalHIVStatusKnown", prophNum);
        readAndSkipPast( tmpBuf, inputFile );
        fscanf( inputFile, "%d", &infantProph.infantProphEligibilityMaternalStatusKnown);
        sprintf(tmpBuf, "InfantHIVProph%dMaternalHIVStatusPositive", prophNum);
        readAndSkipPast( tmpBuf, inputFile );
        fscanf( inputFile, "%d", &infantProph.infantProphEligibilityMaternalStatusPos);
        sprintf(tmpBuf, "InfantHIVProph%dMotherOnART", prophNum);
        readAndSkipPast( tmpBuf, inputFile );
        fscanf( inputFile, "%d", &infantProph.infantProphEligibilityMotherOnART);
        sprintf(tmpBuf, "InfantHIVProph%dMaternalVSKnownDelivery", prophNum);
        readAndSkipPast( tmpBuf, inputFile );
        fscanf( inputFile, "%d", &infantProph.infantProphEligibilityMaternalVSKnownDelivery);
        sprintf(tmpBuf, "InfantHIVProph%dMotherSuppressedDelivery", prophNum);
        readAndSkipPast( tmpBuf, inputFile );
        fscanf( inputFile, "%d", &infantProph.infantProphEligibilityMotherSuppressedDelivery);
        sprintf(tmpBuf, "InfantHIVProph%dMotherHVLHighDelivery", prophNum);
        readAndSkipPast( tmpBuf, inputFile );
        fscanf( inputFile, "%d", &infantProph.infantProphEligibilityMotherHVLHighDelivery);
        sprintf(tmpBuf, "InfantHIVProph%dMaternalVSKnown", prophNum);
        readAndSkipPast( tmpBuf, inputFile );
        fscanf( inputFile, "%d", &infantProph.infantProphEligibilityMaternalVSKnown);
        sprintf(tmpBuf, "InfantHIVProph%dMotherSuppressed", prophNum);
        readAndSkipPast( tmpBuf, inputFile );
        fscanf( inputFile, "%d", &infantProph.infantProphEligibilityMotherSuppressed);
        sprintf(tmpBuf, "InfantHIVProph%dMotherHVLHigh", prophNum);
        readAndSkipPast( tmpBuf, inputFile );
        fscanf( inputFile, "%d", &infantProph.infantProphEligibilityMotherHVLHigh);
        sprintf(tmpBuf, "InfantHIVProph%dStopOnPosEID", prophNum);
        readAndSkipPast( tmpBuf, inputFile );
        fscanf( inputFile, "%d", &tempBool);
        infantProph.infantProphEligibilityStopOnPosEID = (bool) tempBool;

	//Administration
        sprintf(tmpBuf, "InfantHIVProph%dAdminProb", prophNum);
        readAndSkipPast( tmpBuf, inputFile );
        for (i = 0; i < INFANT_PROPH_AGES_NUM; ++i) {
            fscanf( inputFile, "%lf", &infantProph.infantProphProb[i] );
        }
        sprintf(tmpBuf, "InfantHIVProph%dAdminEIDNegMonths", prophNum);
        readAndSkipPast( tmpBuf, inputFile );
        for (i = 0; i < INFANT_PROPH_AGES_NUM; ++i) {
            fscanf( inputFile, "%d", &infantProph.infantProphNegEIDMonths[i] );
	}

	//Cost
        sprintf(tmpBuf, "InfantHIVProph%dStartupCost", prophNum);
        readAndSkipPast( tmpBuf, inputFile );
        for (i = 0; i < INFANT_PROPH_COST_AGES_NUM; ++i) {
            fscanf( inputFile, "%lf", &infantProph.infantProphStartupCost[i] );
        }
        sprintf(tmpBuf, "InfantHIVProph%dDoseCost", prophNum);
        readAndSkipPast( tmpBuf, inputFile );
        for (i = 0; i < INFANT_PROPH_COST_AGES_NUM; ++i) {
            fscanf( inputFile, "%lf", &infantProph.infantProphDoseCost[i] );
        }
        sprintf(tmpBuf, "InfantHIVProph%dEffHorizon", prophNum);
        readAndSkipPast( tmpBuf, inputFile );
        fscanf( inputFile, "%d", &infantProph.infantProphEffHorizon);
        sprintf(tmpBuf, "InfantHIVProph%dDecayTime", prophNum);
        readAndSkipPast( tmpBuf, inputFile );
        fscanf( inputFile, "%d", &infantProph.infantProphDecayTime);
        sprintf(tmpBuf, "InfantHIVProph%dProbSubsequentEff", prophNum);
        readAndSkipPast( tmpBuf, inputFile );
        fscanf( inputFile, "%lf", &infantProph.infantProphProbEff);

	//Tox
        sprintf(tmpBuf, "InfantHIVProph%dMajorTox", prophNum);
        readAndSkipPast( tmpBuf, inputFile );
        fscanf( inputFile, "%lf", &infantProph.infantProphMajorToxProb);
        fscanf( inputFile, "%lf", &infantProph.infantProphMajorToxQOLMod);
        fscanf( inputFile, "%lf", &infantProph.infantProphMajorToxCost);
        fscanf( inputFile, "%lf", &infantProph.infantProphMajorToxProbDeath);
		fscanf( inputFile, "%d", &infantProph.infantProphMajorToxProbDeathDuration);
        fscanf( inputFile, "%lf", &infantProph.infantProphMajorToxDeathCost);
        fscanf( inputFile, "%d", &tempBool);
        infantProph.infantProphMajorToxStopOnTox = (bool) tempBool;

        sprintf(tmpBuf, "InfantHIVProph%dMinorTox", prophNum);
        readAndSkipPast( tmpBuf, inputFile );
        fscanf( inputFile, "%lf", &infantProph.infantProphMinorToxProb);
        fscanf( inputFile, "%lf", &infantProph.infantProphMinorToxQOLMod);
        fscanf( inputFile, "%lf", &infantProph.infantProphMinorToxCost);


	//PP VTHIV mult
		sprintf(tmpBuf,"InfantHIVProph%dPPVTHIVThreshold", prophNum );
		readAndSkipPast( tmpBuf, inputFile);
		fscanf( inputFile, "%d", &infantProph.infantProphVTHIVPPMultAgeThreshold);

		sprintf(tmpBuf, "InfantHIVProph%dPPVTHIVMultOnARTPre", prophNum);
		readAndSkipPast2( tmpBuf, "Suppressed", inputFile);
		for (int i = 0; i < PEDS_MATERNAL_STATUS_NUM; i++)
			fscanf(inputFile,"%lf", &infantProph.infantProphVTHIVPPMultMotherOnARTSuppressed[i][0]);

		sprintf(tmpBuf, "InfantHIVProph%dPPVTHIVMultOnARTPre", prophNum);
		readAndSkipPast2( tmpBuf, "NotSuppressedLowHVL", inputFile);
		for (int i = 0; i < PEDS_MATERNAL_STATUS_NUM; i++)
			fscanf(inputFile,"%lf", &infantProph.infantProphVTHIVPPMultMotherOnARTNotSuppressedLowHVL[i][0]);
		sprintf(tmpBuf,"InfantHIVProph%dPPVTHIVMultOnARTPre", prophNum);
		readAndSkipPast2( tmpBuf, "NotSuppressedHighHVL", inputFile);
		for (int i = 0; i < PEDS_MATERNAL_STATUS_NUM; i++)
			fscanf(inputFile,"%lf", &infantProph.infantProphVTHIVPPMultMotherOnARTNotSuppressedHighHVL[i][0]);

		sprintf(tmpBuf, "InfantHIVProph%dPPVTHIVMultOffARTPre", prophNum);
		readAndSkipPast2( tmpBuf, "EBF", inputFile);
		for (int i = 0; i < PEDS_MATERNAL_STATUS_NUM; i++){
			fscanf(inputFile,"%lf", &infantProph.infantProphVTHIVPPMultMotherOffART[i][PEDS_BF_EXCL][0]);
		}
		sprintf(tmpBuf, "InfantHIVProph%dPPVTHIVMultOffARTPre", prophNum);
		readAndSkipPast2( tmpBuf, "MBF", inputFile);
		for (int i = 0; i < PEDS_MATERNAL_STATUS_NUM; i++){
			fscanf(inputFile,"%lf", &infantProph.infantProphVTHIVPPMultMotherOffART[i][PEDS_BF_MIXED][0]);
		}
		sprintf(tmpBuf, "InfantHIVProph%dPPVTHIVMultOffARTPre", prophNum);
		readAndSkipPast2( tmpBuf, "CBF",inputFile);
		for (int i = 0; i < PEDS_MATERNAL_STATUS_NUM; i++){
			fscanf(inputFile,"%lf", &infantProph.infantProphVTHIVPPMultMotherOffART[i][PEDS_BF_COMP][0]);
		}
		for (int i = 0; i < PEDS_MATERNAL_STATUS_NUM; i++){
			infantProph.infantProphVTHIVPPMultMotherOffART[i][PEDS_BF_REPL][0] = 0.0;
		}

		sprintf(tmpBuf, "InfantHIVProph%dPPVTHIVMultOnARTPost", prophNum);
		readAndSkipPast2( tmpBuf, "Suppressed", inputFile);
		for (int i = 0; i < PEDS_MATERNAL_STATUS_NUM; i++)
			fscanf(inputFile,"%lf", &infantProph.infantProphVTHIVPPMultMotherOnARTSuppressed[i][1]);
		sprintf(tmpBuf, "InfantHIVProph%dPPVTHIVMultOnARTPost", prophNum);
		readAndSkipPast2( tmpBuf, "NotSuppressedLowHVL", inputFile);
		for (int i = 0; i < PEDS_MATERNAL_STATUS_NUM; i++)
			fscanf(inputFile,"%lf", &infantProph.infantProphVTHIVPPMultMotherOnARTNotSuppressedLowHVL[i][1]);
		sprintf(tmpBuf, "InfantHIVProph%dPPVTHIVMultOnARTPost", prophNum);
		readAndSkipPast2( tmpBuf, "NotSuppressedHighHVL", inputFile);
		for (int i = 0; i < PEDS_MATERNAL_STATUS_NUM; i++)
			fscanf(inputFile,"%lf", &infantProph.infantProphVTHIVPPMultMotherOnARTNotSuppressedHighHVL[i][1]);

		sprintf(tmpBuf, "InfantHIVProph%dPPVTHIVMultOffARTPost", prophNum);
		readAndSkipPast2( tmpBuf, "EBF", inputFile);
		for (int i = 0; i < PEDS_MATERNAL_STATUS_NUM; i++){
			fscanf(inputFile,"%lf", &infantProph.infantProphVTHIVPPMultMotherOffART[i][PEDS_BF_EXCL][1]);
		}
		sprintf(tmpBuf, "InfantHIVProph%dPPVTHIVMultOffARTPost", prophNum);
		readAndSkipPast2( tmpBuf, "MBF", inputFile);
		for (int i = 0; i < PEDS_MATERNAL_STATUS_NUM; i++){
			fscanf(inputFile,"%lf", &infantProph.infantProphVTHIVPPMultMotherOffART[i][PEDS_BF_MIXED][1]);
		}
		sprintf(tmpBuf, "InfantHIVProph%dPPVTHIVMultOffARTPost", prophNum);
		readAndSkipPast2( tmpBuf, "CBF", inputFile);
		for (int i = 0; i < PEDS_MATERNAL_STATUS_NUM; i++){
			fscanf(inputFile,"%lf", &infantProph.infantProphVTHIVPPMultMotherOffART[i][PEDS_BF_COMP][1]);
		}
		for (int i = 0; i < PEDS_MATERNAL_STATUS_NUM; i++){
			infantProph.infantProphVTHIVPPMultMotherOffART[i][PEDS_BF_REPL][1] = 0.0;
		}
	} // end reading in infant HIV proph inputs


	for (int testNum = 0; testNum < EID_NUM_TESTS; testNum++) {
		EIDInputs::EIDTest &eidTest = eidInputs.EIDTests[testNum];

		//read in whether this tests costs (cost of test, result return etc) should count in the EID costs or EID test costs category. If not they are counted as misc costs
		sprintf(tmpBuf, "EIDHIVTest%dCountTowardEIDCosts", testNum);
		readAndSkipPast( tmpBuf, inputFile );
		fscanf( inputFile, "%d", &tempBool);
		eidTest.includeInEIDCosts = (bool) tempBool;

		//Read in probabilities of being offered and accepting the test
		sprintf(tmpBuf, "EIDHIVTest%dProbOfferedTest", testNum);
		readAndSkipPast( tmpBuf, inputFile );
		fscanf( inputFile, "%lf", &eidTest.EIDTestOfferProb);

		sprintf(tmpBuf, "EIDHIVTest%dProbAcceptTest", testNum);
		readAndSkipPast( tmpBuf, inputFile );
		fscanf( inputFile, "%lf", &eidTest.EIDTestAcceptProb);

		//Read in test costs
		sprintf(tmpBuf, "EIDHIVTest%dTestCost", testNum);
		readAndSkipPast( tmpBuf, inputFile );
		fscanf( inputFile, "%lf", &eidTest.EIDTestCost);

		sprintf(tmpBuf, "EIDHIVTest%dCostResult", testNum);
		readAndSkipPast( tmpBuf, inputFile );
		fscanf( inputFile, "%lf", &eidTest.EIDTestResultReturnCost);

		sprintf(tmpBuf, "EIDHIVTest%dCostNegResult", testNum);
		readAndSkipPast( tmpBuf, inputFile );
		fscanf( inputFile, "%lf", &eidTest.EIDTestNegativeResultReturnCost);

		sprintf(tmpBuf, "EIDHIVTest%dCostPosResult", testNum);
		readAndSkipPast( tmpBuf, inputFile );
		fscanf( inputFile, "%lf", &eidTest.EIDTestPositiveResultReturnCost);

		//read in test characteristics
		sprintf(tmpBuf, "EIDHIVTest%dResultReturnProbLab", testNum);
		readAndSkipPast( tmpBuf, inputFile );
		fscanf( inputFile, "%lf", &eidTest.EIDTestResultReturnProbLab);

		sprintf(tmpBuf, "EIDHIVTest%dResultReturnProbPatient", testNum);
		readAndSkipPast( tmpBuf, inputFile );
		fscanf( inputFile, "%lf", &eidTest.EIDTestResultReturnProbPatient);

		sprintf(tmpBuf, "EIDHIVTest%dResultReturnTime", testNum);
		readAndSkipPast( tmpBuf, inputFile );
		fscanf( inputFile, "%d %d", &eidTest.EIDTestReturnTimeMean, &eidTest.EIDTestReturnTimeStdDev);

		//Sensitivity
		sprintf(tmpBuf, "EIDHIVTest%dSensitivityIU", testNum);
		readAndSkipPast( tmpBuf, inputFile );
		for(i=0; i<EID_TEST_AGE_CATEGORY_NUM;i++)
			fscanf( inputFile, "%lf", &eidTest.EIDSensitivityIU[i]);

		sprintf(tmpBuf, "EIDHIVTest%dSensitivityIP", testNum);
		readAndSkipPast( tmpBuf, inputFile );
		for(i=0; i<EID_TEST_AGE_CATEGORY_NUM;i++)
			fscanf( inputFile, "%lf", &eidTest.EIDSensitivityIP[i]);

		sprintf(tmpBuf, "EIDHIVTest%dSensitivityPPBeforeSR", testNum);
		readAndSkipPast( tmpBuf, inputFile );
		for(i=0; i<EID_TEST_AGE_CATEGORY_NUM;i++)
			fscanf( inputFile, "%lf", &eidTest.EIDSensitivityPPBeforeSRMotherInfectedPreDelivery[i]);

		sprintf(tmpBuf, "EIDHIVTest%dSensitivityPPAfterSR", testNum);
		readAndSkipPast( tmpBuf, inputFile );
		for(i=0; i<EID_TEST_AGE_CATEGORY_NUM;i++)
			fscanf( inputFile, "%lf", &eidTest.EIDSensitivityPPAfterSRMotherInfectedPreDelivery[i]);

		sprintf(tmpBuf, "EIDHIVTest%dSensitivityPPDuringBF", testNum);
		readAndSkipPast( tmpBuf, inputFile );
		for(i=0; i<EID_TEST_AGE_CATEGORY_NUM;i++)
			fscanf( inputFile, "%lf", &eidTest.EIDSensitivityPPMotherInfectedPostDelivery[i]);

		sprintf(tmpBuf, "EIDHIVTest%dSensitivityMultiplierIfMaternalARTPregnancy", testNum);
		readAndSkipPast( tmpBuf, inputFile );
		for(i=0; i<EID_TEST_AGE_CATEGORY_NUM;i++)
			fscanf( inputFile, "%lf", &eidTest.EIDSensitivityMultiplierMaternalART[i]);

		for (int prophNum = 0; prophNum < INFANT_HIV_PROPHS_NUM; ++prophNum){
            sprintf(tmpBuf, "EIDHIVTest%dSensitivityMultiplierInfantHIVProph%d", testNum, prophNum);
            readAndSkipPast( tmpBuf, inputFile );
            for(i=0; i<EID_TEST_AGE_CATEGORY_NUM;i++)
                fscanf( inputFile, "%lf", &eidTest.EIDSensitivityMultiplierInfantHIVProph[prophNum][i]);
        }

		//Specificity
		sprintf(tmpBuf, "EIDHIVTest%dSpecificityHEUBeforeSR", testNum);
		readAndSkipPast( tmpBuf, inputFile );
		for(i=0; i<EID_TEST_AGE_CATEGORY_NUM;i++)
			fscanf( inputFile, "%lf", &eidTest.EIDSpecificityHEUBeforeSRMotherInfectedPreDelivery[i]);

		sprintf(tmpBuf, "EIDHIVTest%dSpecificityHEUAfterSR", testNum);
		readAndSkipPast( tmpBuf, inputFile );
		for(i=0; i<EID_TEST_AGE_CATEGORY_NUM;i++)
			fscanf( inputFile, "%lf", &eidTest.EIDSpecificityHEUAfterSRMotherInfectedPreDelivery[i]);

		sprintf(tmpBuf, "EIDHIVTest%dSpecificityUninfectedMother", testNum);
		readAndSkipPast( tmpBuf, inputFile );
		for(i=0; i<EID_TEST_AGE_CATEGORY_NUM;i++)
			fscanf( inputFile, "%lf", &eidTest.EIDSpecificityMotherUninfected[i]);

		sprintf(tmpBuf, "EIDHIVTest%dSpecificityMotherInfectedBF", testNum);
		readAndSkipPast( tmpBuf, inputFile );
		for(i=0; i<EID_TEST_AGE_CATEGORY_NUM;i++)
			fscanf( inputFile, "%lf", &eidTest.EIDSpecificityMotherInfectedPostDelivery[i]);

		for (int prophNum = 0; prophNum < INFANT_HIV_PROPHS_NUM; ++prophNum){
            sprintf(tmpBuf, "EIDHIVTest%dSpecificityMultiplierInfantHIVProph%d", testNum, prophNum);
            readAndSkipPast( tmpBuf, inputFile );
            for(i=0; i<EID_TEST_AGE_CATEGORY_NUM;i++)
                fscanf( inputFile, "%lf", &eidTest.EIDSpecificityMultiplierInfantHIVProph[prophNum][i]);
        }

		//Confirmatory Tests
		sprintf(tmpBuf, "EIDHIVTest%dConfAssay", testNum);
		readAndSkipPast( tmpBuf, inputFile );
		fscanf( inputFile, "%d %d", &eidTest.EIDFirstConfirmatoryTestAssay, &eidTest.EIDSecondConfirmatoryTestAssay);

		sprintf(tmpBuf, "EIDHIVTest%dConfDelay", testNum);
		readAndSkipPast( tmpBuf, inputFile );
		fscanf( inputFile, "%d %d", &eidTest.EIDFirstConfirmatoryTestDelay, &eidTest.EIDSecondConfirmatoryTestDelay);

		sprintf(tmpBuf, "EIDHIVTest%dProbLink", testNum);
		readAndSkipPast( tmpBuf, inputFile );
		fscanf( inputFile, "%lf", &eidTest.EIDProbLinkage);

		sprintf(tmpBuf, "EIDHIVTest%dProbMaternalStatusBecomeKnownUponResult", testNum);
		readAndSkipPast( tmpBuf, inputFile );
		fscanf( inputFile, "%lf", &eidTest.EIDProbMaternalStatusKnownOnPosResult);
	} // end reading in EID HIV test inputs 
} /* end readEIDInputs */

/* readAdolescentInputs reads data from the Adolescent tab of the input sheet */
void SimContext::readAdolescentInputs() {
	int tempBool, i,j,k;
	char tmpBuf[256];

	// read in enable Adolescent and age transitions
	readAndSkipPast( "EnableAdolescent", inputFile );
	fscanf( inputFile, "%d", &tempBool);
	adolescentInputs.enableAdolescent = (bool) tempBool;

	readAndSkipPast( "TransitionToAdult", inputFile );
	fscanf( inputFile, "%d", &tempBool);
	adolescentInputs.transitionToAdult = (bool) tempBool;
	readAndSkipPast( "AgeTransitionToAdult", inputFile );
	fscanf( inputFile, "%d", &adolescentInputs.ageTransitionToAdult );

	readAndSkipPast( "AgeTransitionFromPeds", inputFile );
	fscanf( inputFile, "%d", &adolescentInputs.ageTransitionFromPeds );

	readAndSkipPast( "AdolescentAgeBounds", inputFile );
	for (i=0;i<ADOLESCENT_NUM_AGES-1;i++)
		fscanf( inputFile, "%d", &adolescentInputs.ageBounds[i] );

	//Read in Adolescent Natural History
	for ( i = CD4_NUM_STRATA - 1; i >= 0; --i ) {
		sprintf( tmpBuf, "BslCD4Decl_Mean_Adolescent_%s", CD4_STRATA_STRS[i]);
		for ( j = HVL_NUM_STRATA - 1; j >= HVL_VLO; --j ){
			readAndSkipPast2( tmpBuf, HVL_STRATA_STRS[j], inputFile );
			for (k = 0;k<ADOLESCENT_NUM_AGES; k++)
				fscanf( inputFile, "%lf", &(adolescentInputs.monthlyCD4DeclineMean[i][j][k]) );
		}	
		sprintf( tmpBuf, "BslCD4Decl_StdDev_Adolescent_%s", CD4_STRATA_STRS[i]);
		for ( j = HVL_NUM_STRATA - 1; j >= HVL_VLO; --j ){
			readAndSkipPast2( tmpBuf, HVL_STRATA_STRS[j], inputFile );
			for (k = 0;k<ADOLESCENT_NUM_AGES; k++)
				fscanf( inputFile, "%lf", &(adolescentInputs.monthlyCD4DeclineStdDev[i][j][k]) );
		}	
	}
	
	//Prob OI
	for (i = 0; i < OI_NUM; i++){
		for (j = CD4_NUM_STRATA - 1; j >= 0; --j) {
			sprintf(tmpBuf, "Prob_%s_NoHist_OffART_Adolescent", OI_STRS[i]);
			readAndSkipPast2( tmpBuf,CD4_STRATA_STRS[j], inputFile );
			for (k = 0; k < ADOLESCENT_NUM_AGES; k++)
				fscanf( inputFile, "%lf", &adolescentInputs.monthlyOIProbOffART[j][i][HIST_N][k]);
		}
		for (j = CD4_NUM_STRATA - 1; j >= 0; --j) {
			sprintf(tmpBuf, "Prob_%s_WithHist_OffART_Adolescent", OI_STRS[i]);
			readAndSkipPast2( tmpBuf,CD4_STRATA_STRS[j], inputFile );
			for (k = 0; k < ADOLESCENT_NUM_AGES; k++)
				fscanf( inputFile, "%lf", &adolescentInputs.monthlyOIProbOffART[j][i][HIST_Y][k]);
		}
	}
	for (i = 0; i < OI_NUM; i++){
		for (j = CD4_NUM_STRATA - 1; j >= 0; --j) {
			sprintf(tmpBuf, "Prob_%s_NoHist_OnART_Adolescent", OI_STRS[i]);
			readAndSkipPast2( tmpBuf,CD4_STRATA_STRS[j], inputFile );
			for (k = 0; k < ADOLESCENT_NUM_AGES; k++)
				fscanf( inputFile, "%lf", &adolescentInputs.monthlyOIProbOnART[j][i][HIST_N][k]);

		}
		for (j = CD4_NUM_STRATA - 1; j >= 0; --j) {
			sprintf(tmpBuf, "Prob_%s_WithHist_OnART_Adolescent", OI_STRS[i]);
			readAndSkipPast2( tmpBuf,CD4_STRATA_STRS[j], inputFile );
			for (k = 0; k < ADOLESCENT_NUM_AGES; k++)
				fscanf( inputFile, "%lf", &adolescentInputs.monthlyOIProbOnART[j][i][HIST_Y][k]);
		}
	}
	//HIV death probabilities
	for (i = CD4_NUM_STRATA - 1; i >= 0; --i) {
		readAndSkipPast2( "ProbHIVDeathNoOIHist_Adolescent",CD4_STRATA_STRS[i], inputFile );
		for (j = 0;j<ADOLESCENT_NUM_AGES;j++){
			fscanf( inputFile, "%lf", &adolescentInputs.HIVDeathProb[HIST_EXT_N][i][j]);
			adolescentInputs.HIVDeathProb[HIST_EXT_MILD][i][j] = adolescentInputs.HIVDeathProb[HIST_EXT_N][i][j];
		}	
	}
	for (i = CD4_NUM_STRATA - 1; i >= 0; --i) {
		readAndSkipPast2( "ProbHIVDeathSevrOIHist_Adolescent",CD4_STRATA_STRS[i], inputFile );
		for (j = 0;j<ADOLESCENT_NUM_AGES;j++)
			fscanf( inputFile, "%lf", &adolescentInputs.HIVDeathProb[HIST_EXT_SEVR][i][j]);
	}
	readAndSkipPast( "SevrOIHistEffectDuration_Adolescent", inputFile );
	for (j = 0;j<ADOLESCENT_NUM_AGES;j++)
		fscanf( inputFile, "%d", &adolescentInputs.severeOIHistEffectDuration[j]);
	

	for (i = CD4_NUM_STRATA - 1; i >= 0; --i) {
		readAndSkipPast2( "HIVDthProb_onART_Mult_Adolescent",CD4_STRATA_STRS[i], inputFile );
		for (j = 0;j<ADOLESCENT_NUM_AGES;j++)
			fscanf( inputFile, "%lf", &adolescentInputs.HIVDeathProbOnARTMult[i][j]);
	}
	
	//Death probabilities for generic risk factors 
	for (i = 0; i<RISK_FACT_NUM; i++){
		readAndSkipPast2( "GenRiskDthProb_Adolescent", RISK_FACT_STRS[i], inputFile );
		for(j = 0;j<ADOLESCENT_NUM_AGES;j++){
			fscanf( inputFile, "%lf", &adolescentInputs.probDeathGenericRisk[i][j]);
		}	
	}
	
	//Death probabilities for OIs
	for (i = CD4_NUM_STRATA - 1; i >= 0; --i) {
		readAndSkipPast2("OIDthProb_NoHist_treated_Adolescent",CD4_STRATA_STRS[i], inputFile );
		for (j = 0; j < OI_NUM; j++)
			fscanf( inputFile, "%lf", &adolescentInputs.probDeathFromOITreated[i][j][HIST_N]);
	}
	for (i = CD4_NUM_STRATA - 1; i >= 0; --i) {
		readAndSkipPast2( "OIDthProb_Hist_treated_Adolescent",CD4_STRATA_STRS[i], inputFile );
		for (j = 0; j < OI_NUM; j++)
			fscanf( inputFile, "%lf", &adolescentInputs.probDeathFromOITreated[i][j][HIST_Y]);
	}
	for (i = CD4_NUM_STRATA - 1; i >= 0; --i) {
		readAndSkipPast2( "OIDthProb_NoHist_untreated_Adolescent",CD4_STRATA_STRS[i], inputFile );
		for (j = 0; j < OI_NUM; j++)
			fscanf( inputFile, "%lf", &adolescentInputs.probDeathFromOIUntreated[i][j][HIST_N]);
	}
	for (i = CD4_NUM_STRATA - 1; i >= 0; --i) {
		readAndSkipPast2( "OIDthProb_Hist_untreated_Adolescent",CD4_STRATA_STRS[i], inputFile );
		for (j = 0; j < OI_NUM; j++)
			fscanf( inputFile, "%lf", &adolescentInputs.probDeathFromOIUntreated[i][j][HIST_Y]);
	}
} /* end readAdolescentInputs */



/* readAdolescentARTInputs reads data from the AdolescentART tab of the input sheet */
void SimContext::readAdolescentARTInputs() {
	char tmpBuf[256], buffer[256];
	int i, j, k, tempBool;
	double tempCost;
	FILE *file = inputFile;

	for (int artNum = 1; artNum <= ART_NUM_LINES; artNum++) {
		// read in regimen id num and name
		sprintf(tmpBuf, "ART%dIdAYA", artNum);
		readAndSkipPast( tmpBuf, file );
		int idNum;
		fscanf( file, " %d", &idNum );
		// skip to next regimen if this one is not specified
		if (idNum == NOT_APPL) {
			adolescentARTInputs[artNum - 1] = NULL;
			continue;
		}
		// create new regimen input structure
		adolescentARTInputs[artNum - 1] = new AdolescentARTInputs();
		AdolescentARTInputs &artInput = *(adolescentARTInputs[artNum - 1]);

		// read in one-time startup cost
		sprintf(tmpBuf, "AYAART%dInitCost", artNum);
		readAndSkipPast( tmpBuf, file );
		for (i = 0; i < ADOLESCENT_NUM_AGES; i++)
			fscanf( file, "%lf", &artInput.costInitial[i] );

		// read in monthly cost
		sprintf(tmpBuf, "AYAART%dMthCost", artNum);
		readAndSkipPast( tmpBuf, file );
		for (i = 0; i < ADOLESCENT_NUM_AGES; i++)
			fscanf( file, "%lf", &artInput.costMonthly[i] );

		// read in efficacy time horizon
		sprintf(tmpBuf, "AYAART%dEffTimeHorizon", artNum);
		readAndSkipPast( tmpBuf, file );
		for (i = 0; i < ADOLESCENT_NUM_AGES; i++)
			fscanf( file, "%d", &artInput.efficacyTimeHorizon[i] );

		// read in mth by which all would fail
		sprintf(tmpBuf, "AYAART%dMthForceFail", artNum);
		readAndSkipPast( tmpBuf, file );
		fscanf( file, "%d", &artInput.forceFailAtMonth );	

		sprintf(tmpBuf, "AYAART%dAgeBounds", artNum);
		readAndSkipPast( tmpBuf, inputFile );
		for (i=0;i<ADOLESCENT_NUM_ART_AGES-1;i++)
			fscanf( inputFile, "%d", &artInput.ageBounds[i]);

		// read in CD4 effect on ART
		sprintf(tmpBuf, "AYAART%dMthStageCD4Eff_Succ", artNum);
		readAndSkipPast( tmpBuf, file );
		fscanf( file, "%d %d", &(artInput.stageBoundsCD4ChangeOnSuppART[0]), &(artInput.stageBoundsCD4ChangeOnSuppART[1]));
		for(i=0; i < 3; i++){
			sprintf(tmpBuf, "AYAART%dCD4EffSlope_Succ_Mean%d", artNum,i);
			readAndSkipPast( tmpBuf, file );
			for (j = 0; j < ADOLESCENT_NUM_ART_AGES; j++)
				fscanf( file, "%lf",&(artInput.CD4ChangeOnSuppARTMean[i][j]));

			sprintf(tmpBuf, "AYAART%dCD4EffSlope_Succ_SD%d", artNum,i);
			readAndSkipPast( tmpBuf, file );
			for (j = 0; j < ADOLESCENT_NUM_ART_AGES; j++)
				fscanf( file, "%lf",&(artInput.CD4ChangeOnSuppARTStdDev[i][j]));
		}

		sprintf(tmpBuf, "AYAART%dMthStageCD4Eff_Fail", artNum);
		readAndSkipPast( tmpBuf, file );
		fscanf( file, "%d", &(artInput.stageBoundCD4ChangeOnARTFail));
		for(i=0; i < 2; i++){
			sprintf(tmpBuf, "AYAART%dCD4EffMult_Fail%d", artNum,i);
			readAndSkipPast( tmpBuf,file);
			for (j = 0; j < ADOLESCENT_NUM_ART_AGES; j++)
				fscanf( file, "%lf",&(artInput.CD4MultiplierOnFailedART[i][j]));
		}

		sprintf(tmpBuf, "AYAART%dMthCD4SecStdDev", artNum);
		readAndSkipPast( tmpBuf, file );
		for (j = 0; j < ADOLESCENT_NUM_ART_AGES; j++)
			fscanf( file, "%lf", &artInput.secondaryCD4ChangeOnARTStdDev[j]);

		// read in CD4 effect off ART
		sprintf(tmpBuf, "AYAART%dCD4EffOffART_Supp_PreSetpoint", artNum);
		readAndSkipPast( tmpBuf, file );
		for (j = 0; j < ADOLESCENT_NUM_ART_AGES; j++)
			fscanf( file, "%lf", &(artInput.monthlyCD4MultiplierOffARTSuppPreSetpoint[j]));

		sprintf(tmpBuf, "AYAART%dCD4EffOffART_Supp_PostSetpoint", artNum);
		readAndSkipPast( tmpBuf, file );
		for (j = 0; j < ADOLESCENT_NUM_ART_AGES; j++)
			fscanf( file, "%lf", &(artInput.monthlyCD4MultiplierOffARTSuppPostSetpoint[j]));

		sprintf(tmpBuf, "AYAART%dCD4EffOffART_Fail_PreSetpoint", artNum);
		readAndSkipPast( tmpBuf, file );
		for (j = 0; j < ADOLESCENT_NUM_ART_AGES; j++)
			fscanf( file, "%lf", &(artInput.monthlyCD4MultiplierOffARTFailPreSetpoint[j]));

		sprintf(tmpBuf, "AYAART%dCD4EffOffART_Fail_PostSetpoint", artNum);
		readAndSkipPast( tmpBuf, file );
		for (j = 0; j < ADOLESCENT_NUM_ART_AGES; j++)
			fscanf( file, "%lf", &(artInput.monthlyCD4MultiplierOffARTFailPostSetpoint[j]));

		// read in HVL change probability
		sprintf(tmpBuf, "AYAART%dHVLChgProb_Supp", artNum);
		readAndSkipPast( tmpBuf, file );
		for (j = 0; j < ADOLESCENT_NUM_ART_AGES; j++)
			fscanf( file, "%lf", &(artInput.monthlyProbHVLChangeSupp[j]));

		sprintf(tmpBuf, "AYAART%dHVLChgProb_SuppStrataChg", artNum);
		readAndSkipPast( tmpBuf, file );
		for (j = 0; j < ADOLESCENT_NUM_ART_AGES; j++)
			fscanf( file, "%d", &(artInput.monthlyNumStrataHVLChangeSupp[j]));

		sprintf(tmpBuf, "AYAART%dHVLChgProb_Fail", artNum);
		readAndSkipPast( tmpBuf, file );
		for (j = 0; j < ADOLESCENT_NUM_ART_AGES; j++)
			fscanf( file, "%lf", &(artInput.monthlyProbHVLChangeFail[j]));

		sprintf(tmpBuf, "AYAART%dHVLChgProb_FailStrataChg", artNum);
		readAndSkipPast( tmpBuf, file );
		for (j = 0; j < ADOLESCENT_NUM_ART_AGES; j++)
			fscanf( file, "%d", &(artInput.monthlyNumStrataHVLChangeFail[j]));


		for (i = 0; i < ADOLESCENT_NUM_ART_AGES; i++){
			sprintf(tmpBuf, "AYAART%dPropMthCostNonResponders_Age%d", artNum, i);
			readAndSkipPast(tmpBuf, file);
			fscanf(file, "%lf", &(artInput.propMthCostNonResponders[i]));

			sprintf(tmpBuf, "AYAART%dProbRestartRegimen_Age%d", artNum, i);
			readAndSkipPast(tmpBuf, file);
			fscanf(file, "%lf %lf %lf", &(artInput.probRestartARTRegimenAfterFailure[RESP_TYPE_FULL][i]),&(artInput.probRestartARTRegimenAfterFailure[RESP_TYPE_PARTIAL][i]),&(artInput.probRestartARTRegimenAfterFailure[RESP_TYPE_NON][i]));

			sprintf(tmpBuf, "AYAART%dHetPropRespRegCoeff_Age%d", artNum, i);
			readAndSkipPast(tmpBuf, file);
			fscanf(file, "%lf %lf", &(artInput.propRespondARTRegimenLogitMean[i]), &(artInput.propRespondARTRegimenLogitStdDev[i]));

			sprintf(tmpBuf, "AYAART%dHetOutcomes", artNum);
			readAndSkipPast(tmpBuf, file);
			readAndSkipPast("Supp",file);
			fscanf(file, "%lf %lf %lf %lf %lf", &(artInput.responseTypeThresholds[HET_OUTCOME_SUPP][0][i]), &(artInput.responseTypeThresholds[HET_OUTCOME_SUPP][1][i]),&(artInput.responseTypeValues[HET_OUTCOME_SUPP][0][i]),&(artInput.responseTypeValues[HET_OUTCOME_SUPP][1][i]), &(artInput.responseTypeExponents[HET_OUTCOME_SUPP][i]));
			readAndSkipPast(tmpBuf, file);
			readAndSkipPast("LateFail",file);
			fscanf(file, "%lf %lf %lf %lf %lf", &(artInput.responseTypeThresholds[HET_OUTCOME_LATEFAIL][0][i]), &(artInput.responseTypeThresholds[HET_OUTCOME_LATEFAIL][1][i]),&(artInput.responseTypeValues[HET_OUTCOME_LATEFAIL][0][i]),&(artInput.responseTypeValues[HET_OUTCOME_LATEFAIL][1][i]), &(artInput.responseTypeExponents[HET_OUTCOME_LATEFAIL][i]));
			readAndSkipPast(tmpBuf, file);
			readAndSkipPast("ARTEffectOI",file);
			fscanf(file, "%lf %lf", &(artInput.responseTypeThresholds[HET_OUTCOME_ARTEFFECT_OI][0][i]), &(artInput.responseTypeThresholds[HET_OUTCOME_ARTEFFECT_OI][1][i]));
			readAndSkipPast(tmpBuf, file);
			readAndSkipPast("ARTEffectCHRMs",file);
			fscanf(file, "%lf %lf", &(artInput.responseTypeThresholds[HET_OUTCOME_ARTEFFECT_CHRMS][0][i]), &(artInput.responseTypeThresholds[HET_OUTCOME_ARTEFFECT_CHRMS][1][i]));
			readAndSkipPast(tmpBuf, file);
			readAndSkipPast("ARTEffectMort",file);
			fscanf(file, "%lf %lf", &(artInput.responseTypeThresholds[HET_OUTCOME_ARTEFFECT_MORT][0][i]), &(artInput.responseTypeThresholds[HET_OUTCOME_ARTEFFECT_MORT][1][i]));
			readAndSkipPast(tmpBuf, file);
			readAndSkipPast("Resist",file);
			fscanf(file, "%lf %lf", &(artInput.responseTypeThresholds[HET_OUTCOME_RESIST][0][i]), &(artInput.responseTypeThresholds[HET_OUTCOME_RESIST][1][i]));
			readAndSkipPast(tmpBuf, file);
			readAndSkipPast("Tox",file);
			fscanf(file, "%lf %lf", &(artInput.responseTypeThresholds[HET_OUTCOME_TOX][0][i]), &(artInput.responseTypeThresholds[HET_OUTCOME_TOX][1][i]));
			readAndSkipPast(tmpBuf, file);
			readAndSkipPast("Cost",file);
			fscanf(file, "%lf %lf", &(artInput.responseTypeThresholds[HET_OUTCOME_COST][0][i]), &(artInput.responseTypeThresholds[HET_OUTCOME_COST][1][i]));
			readAndSkipPast(tmpBuf, file);
			readAndSkipPast("RestartAfterFail",file);
			fscanf(file, "%lf %lf", &(artInput.responseTypeThresholds[HET_OUTCOME_RESTART][0][i]), &(artInput.responseTypeThresholds[HET_OUTCOME_RESTART][1][i]));
			readAndSkipPast(tmpBuf, file);
			readAndSkipPast("Resuppression",file);
			fscanf(file, "%lf %lf %lf %lf %lf", &(artInput.responseTypeThresholds[HET_OUTCOME_RESUPP][0][i]), &(artInput.responseTypeThresholds[HET_OUTCOME_RESUPP][1][i]),&(artInput.responseTypeValues[HET_OUTCOME_RESUPP][0][i]),&(artInput.responseTypeValues[HET_OUTCOME_RESUPP][1][i]), &(artInput.responseTypeExponents[HET_OUTCOME_RESUPP][i]));

			sprintf(tmpBuf, "AYAART%dARTEffectOnFail_Age%d", artNum, i);
        	readAndSkipPast(tmpBuf, file);
        	fscanf(file, "%d", &tempBool);
        	artInput.applyARTEffectOnFailed[i] = (bool) tempBool;
		}
	}
} /* end readAdolescentARTInputs */

/* printRunSpecsInputs prints the data the model read in from the RunSpecs tab of the input sheet */
void SimContext::printRunSpecsInputs(FILE* printFile){
	// name of set this run belongs to
	fprintf(printFile, "\nRunset\t%s", runSpecsInputs.runSetName.c_str());
	// cohort size
	fprintf(printFile, "\nCohortSize\t%ld", runSpecsInputs.numCohorts );
	// discount rate, convert to monthly yearly
	if(runSpecsInputs.originalDiscRate != 0.0){
		fprintf(printFile, "\nDiscFactor\t%1.2lf", runSpecsInputs.originalDiscRate );
	}
	else{
		fprintf(printFile, "\nDiscFactor\t0.0");
	}
	//  max actual CD4 count for patient
	fprintf(printFile, "\nMaxPatCD4\t%lf", runSpecsInputs.maxPatientCD4 );

	// mth times A - C to rec ART eff
	fprintf(printFile, "\nMthRecARTEffA\t%d", runSpecsInputs.monthRecordARTEfficacy[0] );
	fprintf(printFile, "\nMthRecARTEffB\t%d", runSpecsInputs.monthRecordARTEfficacy[1] );
	fprintf(printFile, "\nMthRecARTEffC\t%d", runSpecsInputs.monthRecordARTEfficacy[2] );
	// rand seeds 
	fprintf(printFile, "\nRandSeedByTime\t%d", (int) runSpecsInputs.randomSeedByTime);
	// user locale
	fprintf(printFile, "\nUserLocale\t%s",	runSpecsInputs.userProgramLocale.c_str());

	//  input's internal version
	fprintf(printFile, "\nInpVer\t%s", CepacUtil::CEPAC_INPUT_VERSION);
	// model version
	fprintf(printFile, "\nModelVer\t%s",runSpecsInputs.modelVersion.c_str());
	//user defined OI names
	fprintf(printFile, "\nOIstrs");
	for(int i = 0; i < OI_NUM; ++i){
		fprintf( printFile, "\t%s", OI_STRS[i]);
	}

	//whether to output monthly cohort summaries to file
	fprintf(printFile, "\nLongitLogCohort\t%d", runSpecsInputs.longitLoggingLevel );
	//  OIs considered as first OIs in the log
	fprintf(printFile, "\nLongitLogFirstOIs" );
	for (int i = 0; i < OI_NUM; ++i )
		fprintf(printFile, "\t%d", runSpecsInputs.firstOIsLongitLogging[i]) ;
	// whether to output CD4 distribution of OI histories
	fprintf(printFile, "\nLogPriorOIHistProb\t%d", (int) runSpecsInputs.enableOIHistoryLogging);
	
	//  number of ART failures pat has to log OI hists
	fprintf(printFile, "\nLogOIHistwithARTfails\t%d", runSpecsInputs.numARTFailuresForOIHistoryLogging );
	// CD4 bounds to constrain when pat mths are included in OI hist logging
	fprintf(printFile, "\nLogOIHistwithCD4\t%lf\t%lf", runSpecsInputs.CD4BoundsForOIHistoryLogging[LOWER_BOUND], runSpecsInputs.CD4BoundsForOIHistoryLogging[UPPER_BOUND]);
	//  HVL bnds to constrain when pat mths included in OI hist logging
	fprintf(printFile, "\nLogOIHistwithHVL\t%d\t%d", runSpecsInputs.HVLBoundsForOIHistoryLogging[LOWER_BOUND], runSpecsInputs.HVLBoundsForOIHistoryLogging[UPPER_BOUND]);
	// whether to excl pat mths from OI hist log if there's OI hist of given OI
	fprintf(printFile, "\nLogOIHistExcludeOITypes" );
	for (int i = 0; i < OI_NUM; ++i ) {
		fprintf(printFile, "\t%d", (int) runSpecsInputs.OIsToExcludeOIHistoryLogging[i]);
	}

	//OI Fraction of Benefit
	fprintf(printFile, "\nFOB_OIs" );
	for (int  i = 0; i < OI_NUM; ++i )
		fprintf(printFile, "\t%lf", runSpecsInputs.OIsFractionOfBenefit[i] );
	// dth FOBs
	fprintf(printFile, "\nFOB_Dth" );
	for (int  i = 0; i < DTH_NUM_CAUSES_BASIC-1; ++i ){
		fprintf(printFile, "\t%lf", runSpecsInputs.deathFractionOfBenefit[i] );
	}
	// severe OI classification
	fprintf(printFile, "\nSevere_OIs" );
	for (int  i = 0; i < OI_NUM; ++i ) {
		fprintf(printFile, "\t%d", (int) runSpecsInputs.severeOIs[i]);
	}
	// CD4 count boundaries for strata
	fprintf(printFile, "\nCD4Bounds" );
	for (int  i = CD4__HI; i >= CD4_VLO; i-- )
		fprintf(printFile, "\t%lf", runSpecsInputs.CD4StrataUpperBounds[i] );

	//  whether to enable Multiple disocunt rates
	fprintf(printFile, "\nEnableMultDiscountOutput\t%d", (int) runSpecsInputs.enableMultipleDiscountRates);

	fprintf(printFile, "\nDiscountRatesCost" );
	for (int i = 0; i < NUM_DISCOUNT_RATES; i++){
		fprintf(printFile, "\t%1.2lf", pow(runSpecsInputs.multDiscountRatesCost[i], -12.0)-1.0);
	}

	fprintf(printFile, "\nDiscountRatesBenefit" );
	for (int i = 0; i < NUM_DISCOUNT_RATES; i++){
		fprintf(printFile, "\t%1.2lf", pow(runSpecsInputs.multDiscountRatesBenefit[i], -12.0)-1.0);
	}
	
} /* end printRunSpecsInputs */

/* printOutputInputs prints data from the Output tab of the input sheet */
void SimContext::printOutputInputs(FILE* printFile) {
	fprintf(printFile, "\nNumPatientsToTrace\t%d", outputInputs.traceNumSelection);
	//sub cohort parameters
	fprintf(printFile, "\nEnableSubCohorts\t%d", (int) outputInputs.enableSubCohorts);
	fprintf(printFile, "\nSubCohortValues");
	for (int i = 0; i < MAX_NUM_SUBCOHORTS; i++)
		fprintf(printFile, "\t%ld", outputInputs.subCohorts[i]);

	//cost output parameters
	fprintf(printFile, "\nEnableDetailedCosts\t%d", (int) outputInputs.enableDetailedCostOutputs);
} /* end printOutputInputs */

/* printCohortInputs prints data from the Cohort tab of the input sheet */
void SimContext::printCohortInputs(FILE* printFile) {
	int i, j, k;

	// popul initial CD4 distrib
	fprintf(printFile, "\nInitCD4\t%lf\t%lf", cohortInputs.initialCD4Mean, cohortInputs.initialCD4StdDev);
	fprintf(printFile, "\nUseSqRtTransform\t%d", (int) cohortInputs.enableSquareRootTransform);
	
	// popul initial HVL distrib
	for ( j = CD4_NUM_STRATA - 1; j >= 0; --j ) {
		fprintf(printFile, "\nInitHVL\t%s", CD4_STRATA_STRS[j]);
		for ( i = HVL_NUM_STRATA - 1; i >= HVL_VLO; --i )
			fprintf(printFile, "\t%lf", cohortInputs.initialHVLDistribution[j][i]);
	}
	// popul initial age (mths) distrib
	fprintf(printFile, "\nInitAge\t%lf\t%lf", cohortInputs.initialAgeMean, cohortInputs.initialAgeStdDev);

    // custom age dist bool
	fprintf(printFile, "\nInitAgeCustomDist\t%d", (int) cohortInputs.useCustomAgeDist);
	
    // age dist strata mins/maxes 
    fprintf(printFile, "\nAgeStratMins");
    for (i = 0; i < INIT_AGE_NUM_STRATA; ++i) {
        fprintf(printFile, "\t%lf", cohortInputs.ageStrata[i] );
    }
    fprintf(printFile, "\nAgeStratMaxes");
    for (i = 0; i < INIT_AGE_NUM_STRATA; ++i) {
        fprintf(printFile, "\t%lf", cohortInputs.ageStrata[INIT_AGE_NUM_STRATA + i] );
    }

    // age strata probabilites 
    fprintf(printFile, "\nAgeStratProbs\t%lf", cohortInputs.ageProbs[0]);
    for (i = 1; i < INIT_AGE_NUM_STRATA; ++i) {
        fprintf(printFile, "\t%lf", cohortInputs.ageProbs[i]-cohortInputs.ageProbs[i - 1]);
    }

	//  male percentage of cohort
	fprintf(printFile, "\nInitGender\t%lf", cohortInputs.maleGenderDistribution);
	// OI proph noncompliance prob and degree
	fprintf(printFile, "\nProphNonCompliance\t%lf\t%lf", cohortInputs.OIProphNonComplianceRisk, cohortInputs.OIProphNonComplianceDegree );

	// distribution of clinic visit patient types
	fprintf(printFile, "\nPatClinicTypes");
	for ( i = 0; i < CLINIC_VISITS_NUM - 1; ++i ) {
		fprintf(printFile, "\t%lf", cohortInputs.clinicVisitTypeDistribution[i]);
	}
	// distribution of proph and ART implement patient types
	fprintf(printFile, "\nPatTreatmentTypes");
	for ( i = 0; i < THERAPY_IMPL_NUM - 1; ++i ) {
		fprintf(printFile, "\t%lf", cohortInputs.therapyImplementationDistribution[i]);
	}

	//  distribution of CD4 response types on ART
	fprintf(printFile, "\nPatCD4ResponeTypeOnART");
	for (i = 0; i < CD4_RESPONSE_NUM_TYPES - 1; i++) {
		fprintf(printFile, "\t%lf", cohortInputs.CD4ResponseTypeOnARTDistribution[i]);
	}

	// popul prob of prev OI histories
	fprintf(printFile, "\nPriorOIHistAtEntry");
	for ( i = 0; i < OI_NUM; ++i ) {
		fprintf(printFile, "\n%s", OI_STRS[i]);
		fprintf(printFile,"\t%s", HVL_STRATA_STRS[HVL_NUM_STRATA - 1]);
		for ( j = CD4_NUM_STRATA - 1; j >= 0; --j )
			fprintf(printFile, "\t%lf", cohortInputs.probOIHistoryAtEntry[j][HVL_NUM_STRATA - 1][i]);
		for ( k = HVL_NUM_STRATA - 2; k >= 0; --k ) {
			fprintf(printFile,"\n\t%s", HVL_STRATA_STRS[k]);
			for ( j = CD4_NUM_STRATA - 1; j >= 0; --j )
				fprintf(printFile, "\t%lf", cohortInputs.probOIHistoryAtEntry[j][k][i]);
		}
	}

	fprintf(printFile, "\nProbRiskFactorPrev");
	for (int i = 0; i < RISK_FACT_NUM; i++) {
		fprintf(printFile, "\t%lf", cohortInputs.probRiskFactorPrev[i]);
	}
	fprintf(printFile, "\nProbRiskFactorIncid");
	for (int i = 0; i < RISK_FACT_NUM; i++) {
		fprintf(printFile, "\t%lf", cohortInputs.probRiskFactorIncid[i]);
	}
	fprintf(printFile, "\nGenRiskFactorStrs");
	for (int i = 0; i < RISK_FACT_NUM; i++) {
		fprintf(printFile, "\t%s", RISK_FACT_STRS[i] );
	}

	//transmission inputs
	fprintf(printFile, "\nShowTransmissionOutput\t%d", (int) cohortInputs.showTransmissionOutput);
	
	for ( k = HVL_NUM_STRATA - 1; k >= 0; --k ) {
		fprintf(printFile, "\nTransmissionRateOnART\t%s", HVL_STRATA_STRS[k]);
		for ( j = CD4_NUM_STRATA - 1; j >= 0; --j )
			fprintf(printFile, "\t%lf", cohortInputs.transmRateOnART[j][k]);
	}
	fprintf(printFile, "\nTransmissionRateOnART\tAcute");
	for ( j = CD4_NUM_STRATA - 1; j >= 0; --j )
		fprintf(printFile, "\t%lf", cohortInputs.transmRateOnARTAcute[j]);

	for ( k = HVL_NUM_STRATA - 1; k >= 0; --k ) {
		fprintf(printFile, "\nTransmissionRateOffART\t%s", HVL_STRATA_STRS[k]);
		for ( j = CD4_NUM_STRATA - 1; j >= 0; --j )
			fprintf(printFile, "\t%lf", cohortInputs.transmRateOffART[j][k]);
	}
	fprintf(printFile, "\nTransmissionRateOffART\tAcute");
	for ( j = CD4_NUM_STRATA - 1; j >= 0; --j )
		fprintf(printFile, "\t%lf", cohortInputs.transmRateOffARTAcute[j]);

	fprintf(printFile, "\nTransmissionUseHIVTestAcuteDef\t%d", (int) cohortInputs.transmUseHIVTestAcuteDefinition);

	fprintf(printFile, "\nTransmissionAcuteDuration\t%d", cohortInputs.transmAcuteDuration);

	fprintf(printFile, "\nIntvlTransmissionRateMultiplier");
	for (i = 0; i < 2; i++)
		fprintf(printFile, "\t%d", cohortInputs.transmRateMultInterval[i]);

	fprintf(printFile, "\nTransmissionRateMultiplier");
	for (i = 0; i < 3; i++)
		fprintf(printFile, "\t%lf", cohortInputs.transmRateMult[i]);

	for ( i = 0; i < TRANSM_RISK_NUM; i++){
		fprintf(printFile, "\nTransmissionRiskDistribution\t%s", TRANSM_RISK_STRS[i]);
		for (j = 0; j < TRANSM_RISK_AGE_NUM; j++){
			fprintf(printFile, "\t%lf", cohortInputs.transmRiskDistrib[GENDER_MALE][j][i]);
		}
		for (j = 0; j < TRANSM_RISK_AGE_NUM; j++){
			fprintf(printFile, "\t%lf", cohortInputs.transmRiskDistrib[GENDER_FEMALE][j][i]);
		}
	}

	fprintf(printFile, "\nTransmissionRiskMultiplierBounds");
	for ( i = 0; i < 2; i++){
		fprintf(printFile, "\t%d", cohortInputs.transmRiskMultBounds[i]);
	}

	for (i = 0; i < 3; i++){
		fprintf(printFile, "\nTransmissionRiskMultiplier_T%d", i + 1);
		for ( j = 0; j < TRANSM_RISK_NUM; j++){
			fprintf(printFile, "\t%lf", cohortInputs.transmRiskMult[j][i]);
		}
	}
	fprintf(printFile, "\nUseDynamicTransmission\t%d", (int) cohortInputs.useDynamicTransm);
	fprintf(printFile, "\nDynamicTransmissionNumTransmissionsHRG\t%lf", cohortInputs.dynamicTransmHRGTransmissions);
	fprintf(printFile, "\nDynamicTransmissionPropHRGAttrib\t%lf", cohortInputs.dynamicTransmPropHRGAttributable);
	fprintf(printFile, "\nDynamicTransmissionNumHIVPosHRG\t%lf", cohortInputs.dynamicTransmNumHIVPosHRG);
	fprintf(printFile, "\nDynamicTransmissionNumHIVNegHRG\t%lf", cohortInputs.dynamicTransmNumHIVNegHRG);
	fprintf(printFile, "\nDynamicTransmissionWarmupSize\t%d", cohortInputs.dynamicTransmWarmupSize);
	fprintf(printFile, "\nDynamicTransmissionKeepPrEPAfterWarmup\t%d", (int) cohortInputs.keepPrEPAfterWarmup);
	fprintf(printFile, "\nDynamicTransmissionUsePrEPDuringWarmup\t%d", (int) cohortInputs.usePrEPDuringWarmup);
	
	fprintf(printFile, "\nTransmissionUseEndLifeHVLAdjust\t%d", (int) cohortInputs.useTransmEndLifeHVLAdjustment);
	fprintf(printFile, "\nTransmissionEndLifeAdjustCD4Threshold\t%lf", cohortInputs.transmEndLifeHVLAdjustmentCD4Threshold);
	fprintf(printFile, "\nTransmissionEndLifeAdjustARTLineThreshold\t%d", cohortInputs.transmEndLifeHVLAdjustmentARTLineThreshold + 1);
} /* end printCohortInputs */

/* printTreatmentInputsPart1 prints data from the Treatment tab of the input sheet, 
	split in the middle for the printing of ARTs tab */
void SimContext::printTreatmentInputsPart1(FILE* printFile) {
	int i, j;

	fprintf(printFile, "\nIntvlClinicVisit\t%d", treatmentInputs.clinicVisitInterval);
	fprintf(printFile, "\nProbDetOI_Entry");
	for ( j = 0; j < OI_NUM; ++j )
		fprintf(printFile, "\t%lf", treatmentInputs.probDetectOIAtEntry[j]);
	fprintf(printFile, "\nProbDetOI_LastVst");
	for ( j = 0; j < OI_NUM; ++j )
		fprintf(printFile, "\t%lf", treatmentInputs.probDetectOISinceLastVisit[j]);
	fprintf(printFile, "\nProbSwitchSecProph");
	for ( j = 0; j < OI_NUM; ++j )
		fprintf(printFile, "\t%lf", treatmentInputs.probSwitchSecondaryProph[j]);

	fprintf(printFile, "\nIntvlCD4Tst_CD4Threshold\t%lf", treatmentInputs.testingIntervalCD4Threshold );
	fprintf(printFile, "\nIntvlCD4Tst_MonthsThreshold\t%d\t%d", treatmentInputs.testingIntervalARTMonthsThreshold,treatmentInputs.testingIntervalLastARTMonthsThreshold);

	fprintf(printFile, "\nIntvlCD4Tst\t%d\t%d\t%d\t%d\t%d\t%d\t%d",
		treatmentInputs.CD4TestingIntervalPreARTHighCD4, treatmentInputs.CD4TestingIntervalPreARTLowCD4,
		treatmentInputs.CD4TestingIntervalOnART[0], treatmentInputs.CD4TestingIntervalOnART[1],
		treatmentInputs.CD4TestingIntervalOnLastART[0], treatmentInputs.CD4TestingIntervalOnLastART[1],
		treatmentInputs.CD4TestingIntervalPostART);
	fprintf(printFile, "\nIntvlHVLTst\t%d\t%d\t%d\t%d\t%d\t%d\t%d",
		treatmentInputs.HVLTestingIntervalPreARTHighCD4, treatmentInputs.HVLTestingIntervalPreARTLowCD4,
		treatmentInputs.HVLTestingIntervalOnART[0], treatmentInputs.HVLTestingIntervalOnART[1],
		treatmentInputs.HVLTestingIntervalOnLastART[0], treatmentInputs.HVLTestingIntervalOnLastART[1],
		treatmentInputs.HVLTestingIntervalPostART );

	fprintf(printFile, "\nHVLtestErrProb\t%lf\t%lf", treatmentInputs.probHVLTestErrorHigher, treatmentInputs.probHVLTestErrorLower );
	fprintf(printFile, "\nCD4testErrSDev\t%lf", treatmentInputs.CD4TestStdDevPercentage );
	fprintf(printFile, "\nCD4testBiasMean\t%lf", treatmentInputs.CD4TestBiasMean );
	fprintf(printFile, "\nCD4testBiasSdev\t%lf", treatmentInputs.CD4TestBiasStdDevPercentage );
	fprintf(printFile, "\nObsvARTFailTestOnRegClinicVst\t%d", (int) treatmentInputs.ARTFailureOnlyAtRegularVisit);

	fprintf(printFile, "\nARTInitHVLTestsWOClinicVst\t%d", treatmentInputs.numARTInitialHVLTests );
	fprintf(printFile, "\nARTInitCD4TestsWOClinicVst\t%d", treatmentInputs.numARTInitialCD4Tests );	
	fprintf(printFile, "\nOIVstAsNotSchedClinicVst\t%d", (int) treatmentInputs.emergencyVisitIsNotRegularVisit);

	fprintf(printFile, "\nLagToCD4Test\t%d", treatmentInputs.CD4TestingLag );
	fprintf(printFile, "\nLagToHVLTest\t%d", treatmentInputs.HVLTestingLag );
	fprintf(printFile, "\nStopCD4MonitoringEnable\t%d", (int) treatmentInputs.cd4MonitoringStopEnable);
	fprintf(printFile, "\nStopCD4MonitoringThreshold\t%lf", treatmentInputs.cd4MonitoringStopThreshold );
	fprintf(printFile, "\nStopCD4MonitoringMthsPostARTInit\t%d", treatmentInputs.cd4MonitoringStopMthsPostARTInit );

	//ART starting criteria
	fprintf(printFile, "\nARTstart_CD4\tupp");
	for (i = 0; i < ART_NUM_LINES; ++i)
		fprintf(printFile, "\t%lf", treatmentInputs.startART[i].CD4BoundsOnly[UPPER_BOUND]);
	fprintf(printFile, "\nARTstart_CD4\tlwr");
	for (i = 0; i < ART_NUM_LINES; ++i)
		fprintf(printFile, "\t%lf", treatmentInputs.startART[i].CD4BoundsOnly[LOWER_BOUND]);

	fprintf(printFile, "\nARTstart_HVL\tupp");
	for (i = 0; i < ART_NUM_LINES; ++i)
		fprintf(printFile, "\t%d", treatmentInputs.startART[i].HVLBoundsOnly[UPPER_BOUND]);
	fprintf(printFile, "\nARTstart_HVL\tlwr");
	for (i = 0; i < ART_NUM_LINES; ++i)
		fprintf(printFile, "\t%d", treatmentInputs.startART[i].HVLBoundsOnly[LOWER_BOUND]);

	fprintf(printFile, "\nARTstart_CD4HVL\tCD4upp");
	for (i = 0; i < ART_NUM_LINES; ++i)
		fprintf(printFile, "\t%lf", treatmentInputs.startART[i].CD4BoundsWithHVL[UPPER_BOUND]);
	fprintf(printFile, "\nARTstart_CD4HVL\tCD4lwr");
	for (i = 0; i < ART_NUM_LINES; ++i)
		fprintf(printFile, "\t%lf", treatmentInputs.startART[i].CD4BoundsWithHVL[LOWER_BOUND]);
	fprintf(printFile, "\nARTstart_CD4HVL\tHVLupp");
	for (i = 0; i < ART_NUM_LINES; ++i)
		fprintf(printFile, "\t%d", treatmentInputs.startART[i].HVLBoundsWithCD4[UPPER_BOUND]);
	fprintf(printFile, "\nARTstart_CD4HVL\tHVLlwr");
	for (i = 0; i < ART_NUM_LINES; ++i)
		fprintf(printFile, "\t%d", treatmentInputs.startART[i].HVLBoundsWithCD4[LOWER_BOUND]);

	for (j = 0; j < OI_NUM; ++j) {
		fprintf(printFile, "\nARTstart_OIs\t%s", OI_STRS[j]);
		for (i = 0; i < ART_NUM_LINES; ++i) {
			fprintf(printFile, "\t%d", (int) treatmentInputs.startART[i].OIHistory[j]);
		}
	}
	fprintf(printFile, "\nARTstart_OIs\tnumOIs");
	for (i = 0; i < ART_NUM_LINES; ++i)
		fprintf(printFile, "\t%d", treatmentInputs.startART[i].numOIs);

	fprintf(printFile, "\nARTstart_CD4OI\tCD4upp");
	for (i = 0; i < ART_NUM_LINES; ++i)
		fprintf(printFile, "\t%lf", treatmentInputs.startART[i].CD4BoundsWithOIs[UPPER_BOUND]);
	fprintf(printFile, "\nARTstart_CD4OI\tCD4lwr");
	for (i = 0; i < ART_NUM_LINES; ++i)
		fprintf(printFile, "\t%lf", treatmentInputs.startART[i].CD4BoundsWithOIs[LOWER_BOUND]);
	for (j = 0; j < OI_NUM; ++j) {
		fprintf(printFile, "\nARTstart_CD4OI\t%s", OI_STRS[j]);
		for (i = 0; i < ART_NUM_LINES; ++i) {
			fprintf(printFile, "\t%d", (int) treatmentInputs.startART[i].OIHistoryWithCD4[j]);
		}
	}

	fprintf(printFile, "\nARTstart\tobsvFailFPSuppression");
	for(i = 0; i < ART_NUM_LINES; ++i){
		fprintf(printFile, "\t%d", (int) treatmentInputs.startART[i].ensureSuppFalsePositiveFailure);
	}

	fprintf( printFile, "\nARTstart\tOnlyIfINSTIEligible");
	for(i = 0; i < ART_NUM_LINES; ++i){
		fprintf( printFile, "\t%d", (int) treatmentInputs.startART[i].mustBeEligibleForINSTI);
	}

	fprintf(printFile, "\nARTstart\tminMthNum");
	for (i = 0; i < ART_NUM_LINES; ++i)
		fprintf(printFile, "\t%d", treatmentInputs.startART[i].minMonthNum);

	fprintf(printFile, "\nARTstart\tmaxMthNum");
	for (i = 0; i < ART_NUM_LINES; ++i)
		fprintf(printFile, "\t%d", treatmentInputs.startART[i].maxMonthNum);

	fprintf(printFile, "\nARTstart\tMthsSincePrevRegStop");
	for (i = 0; i < ART_NUM_LINES; ++i)
		fprintf(printFile, "\t%d", treatmentInputs.startART[i].monthsSincePrevRegimen);
} /* end printTreatmentInputsPart1 */

/* printTreatmentInputsPart2 prints data from the second half of the Treatment tab of the input sheet, split in the middle for the printing of ARTs tab */
void SimContext::printTreatmentInputsPart2(FILE* printFile) {
	int i, j;

	fprintf(printFile, "\nEnableSTIforART");
	for ( i = 0; i < ART_NUM_LINES; ++i ) {
		fprintf(printFile, "\t%d", (int) treatmentInputs.enableSTIForART[i] );
	
	}

	fprintf(printFile, "\nARTfail_hvlNumIncr");
	for ( i = 0; i < ART_NUM_LINES; ++i )
		fprintf(printFile, "\t%d", treatmentInputs.failART[i].HVLNumIncrease);

	fprintf(printFile, "\nARTfail_hvlAbsol\tuppBnd");
	for ( i = 0; i < ART_NUM_LINES; ++i )
		fprintf(printFile, "\t%d", treatmentInputs.failART[i].HVLBounds[UPPER_BOUND]);
	fprintf(printFile, "\nARTfail_hvlAbsol\tlwrBnd");
	for ( i = 0; i < ART_NUM_LINES; ++i )
		fprintf(printFile, "\t%d", treatmentInputs.failART[i].HVLBounds[LOWER_BOUND]);

	fprintf(printFile, "\nARTfail_hvlAtSetptAsFailDiag");
	for ( i = 0; i < ART_NUM_LINES; ++i ) {	
		fprintf(printFile, "\t%d", (int) treatmentInputs.failART[i].HVLFailAtSetpoint);
	}

	fprintf(printFile, "\nARTfail_hvlMthsFromInit");
	for ( i = 0; i < ART_NUM_LINES; ++i )
		fprintf(printFile, "\t%d", treatmentInputs.failART[i].HVLMonthsFromInit);

	fprintf(printFile, "\nARTfail_cd4PercDrop");
	for ( i = 0; i < ART_NUM_LINES; ++i )
		fprintf(printFile, "\t%lf", treatmentInputs.failART[i].CD4PercentageDrop);

	fprintf(printFile, "\nARTfail_cd4BelowPreARTNadir");
	for ( i = 0; i < ART_NUM_LINES; ++i ) {
		fprintf(printFile, "\t%d", (int) treatmentInputs.failART[i].CD4BelowPreARTNadir);
	}

	fprintf(printFile, "\nARTfail_cd4AbsolOR\tuppBnd");
	for ( i = 0; i < ART_NUM_LINES; ++i )
		fprintf(printFile, "\t%lf", treatmentInputs.failART[i].CD4BoundsOR[UPPER_BOUND]);
	fprintf(printFile, "\nARTfail_cd4AbsolOR\tlwrBnd");
	for ( i = 0; i < ART_NUM_LINES; ++i )
		fprintf(printFile, "\t%lf", treatmentInputs.failART[i].CD4BoundsOR[LOWER_BOUND]);

	fprintf(printFile, "\nARTfail_cd4AbsolAND\tuppBnd");
	for ( i = 0; i < ART_NUM_LINES; ++i )
		fprintf(printFile, "\t%lf", treatmentInputs.failART[i].CD4BoundsAND[UPPER_BOUND]);
	fprintf(printFile, "\nARTfail_cd4AbsolAND\tlwrBnd");
	for ( i = 0; i < ART_NUM_LINES; ++i )
		fprintf(printFile, "\t%lf", treatmentInputs.failART[i].CD4BoundsAND[LOWER_BOUND]);

	fprintf(printFile, "\nARTfail_cd4MthsFromInit");
	for ( i = 0; i < ART_NUM_LINES; ++i )
		fprintf(printFile, "\t%d", treatmentInputs.failART[i].CD4MonthsFromInit);

	for ( j = 0; j < OI_NUM; ++j ) {
		fprintf(printFile, "\nARTfail_OIs\t%s", OI_STRS[j]);
		for ( i = 0; i < ART_NUM_LINES; ++i ){
			fprintf(printFile, "\t%d", (int) treatmentInputs.failART[i].OIsEvent[j] );
		}
	}
	fprintf(printFile, "\nARTfail_OIsMinNum");
	for ( i = 0; i < ART_NUM_LINES; ++i )
		fprintf(printFile, "\t%d", treatmentInputs.failART[i].OIsMinNum);
	fprintf(printFile, "\nARTfail_OIsMthsFromInit");
	for ( i = 0; i < ART_NUM_LINES; ++i )
		fprintf(printFile, "\t%d", treatmentInputs.failART[i].OIsMonthsFromInit);

	fprintf(printFile, "\nARTfail_diagNumTestsFail");
	for ( i = 0; i < ART_NUM_LINES; ++i )
		fprintf(printFile, "\t%d", treatmentInputs.failART[i].diagnoseNumTestsFail);
	fprintf(printFile, "\nARTfail_diagUseHVLTestsConfirm");
	for ( i = 0; i < ART_NUM_LINES; ++i ) {
		fprintf(printFile, "\t%d", (int) treatmentInputs.failART[i].diagnoseUseHVLTestsConfirm);
	}
	fprintf(printFile, "\nARTfail_diagUseCD4TestsConfirm");
	for ( i = 0; i < ART_NUM_LINES; ++i ) {
		fprintf(printFile, "\t%d", (int) treatmentInputs.failART[i].diagnoseUseCD4TestsConfirm);
	}
	fprintf(printFile, "\nARTfail_diagNumTestsConfirm");
	for ( i = 0; i < ART_NUM_LINES; ++i )
		fprintf(printFile, "\t%d", treatmentInputs.failART[i].diagnoseNumTestsConfirm);

	fprintf(printFile, "\nARTstop_MaxMthsOnART");
	for ( i = 0; i < ART_NUM_LINES; ++i )
		fprintf(printFile, "\t%d", treatmentInputs.stopART[i].maxMonthsOnART);

	fprintf(printFile, "\nARTstop_MajorToxicity");
	for (i = 0; i < ART_NUM_LINES; i++) {	
		fprintf(printFile, "\t%d", (int) treatmentInputs.stopART[i].withMajorToxicty);
	}

	fprintf(printFile, "\nARTstop_OnFailImmed");
	for ( i = 0; i < ART_NUM_LINES; ++i ) {	
		fprintf(printFile, "\t%d", (int) treatmentInputs.stopART[i].afterFailImmediate);

	}
	fprintf(printFile, "\nARTstop_OnFailBelowCD4");
	for ( i = 0; i < ART_NUM_LINES; ++i )
		fprintf(printFile, "\t%lf", treatmentInputs.stopART[i].afterFailCD4LowerBound);
	fprintf(printFile, "\nARTstop_OnFailSevereOI");
	for ( i = 0; i < ART_NUM_LINES; ++i ) {
		fprintf(printFile, "\t%d", (int) treatmentInputs.stopART[i].afterFailWithSevereOI);
	}
	fprintf(printFile, "\nARTstop_OnFailMthsAfterObsv");
	for ( i = 0; i < ART_NUM_LINES; ++i )
		fprintf(printFile, "\t%d", treatmentInputs.stopART[i].afterFailMonthsFromObserved);

	fprintf(printFile, "\nARTstop_OnFailMinMthNum");
	for ( i = 0; i < ART_NUM_LINES; ++i )
		fprintf(printFile, "\t%d", treatmentInputs.stopART[i].afterFailMinMonthNum);
	fprintf(printFile, "\nARTstop_OnFailMthsFromInit");
	for ( i = 0; i < ART_NUM_LINES; ++i )
		fprintf(printFile, "\t%d", treatmentInputs.stopART[i].afterFailMonthsFromInit);

	fprintf(printFile, "\nARTStopMajorToxNextLine");
	for (i = 0; i < ART_NUM_LINES; ++i){
		if (treatmentInputs.stopART[i].nextLineAfterMajorTox != NOT_APPL)
			fprintf(printFile, "\t%d", treatmentInputs.stopART[i].nextLineAfterMajorTox + 1);
		else
			fprintf(printFile, "\t-1");
	}

	for (i = 0; i < ART_NUM_LINES; i++) {
		fprintf(printFile, "\nARTresistRed_initSucc\treg_%d", i+1);
		for (j = 0; j < ART_NUM_LINES; j++) {
			fprintf(printFile, "\t%lf", treatmentInputs.ARTResistancePriorRegimen[i][j]);
		}
	}
	fprintf(printFile, "\nARTresistRed_HVL");
	for (i = HVL_NUM_STRATA - 1; i >= 0; --i) {
		fprintf(printFile, "\t%lf", treatmentInputs.ARTResistanceHVL[i]);
	}

	fprintf(printFile, "\nPriProphStart\tboolFlag");
	for ( i = 0; i < OI_NUM; ++i ) {
		fprintf(printFile, "\t%d", (int) treatmentInputs.startProph[PROPH_PRIMARY][i].useOrEvaluation);
	}
	fprintf(printFile, "\nPriProphStart\tcurCD4upp");
	for ( i = 0; i < OI_NUM; ++i )
		fprintf(printFile, "\t%lf", treatmentInputs.startProph[PROPH_PRIMARY][i].currCD4Bounds[UPPER_BOUND]);
	fprintf(printFile, "\nPriProphStart\tcurCD4lwr");
	for ( i = 0; i < OI_NUM; ++i )
		fprintf(printFile, "\t%lf", treatmentInputs.startProph[PROPH_PRIMARY][i].currCD4Bounds[LOWER_BOUND]);
	fprintf(printFile, "\nPriProphStart\tminCD4upp");
	for ( i = 0; i < OI_NUM; ++i )
		fprintf(printFile, "\t%lf", treatmentInputs.startProph[PROPH_PRIMARY][i].minCD4Bounds[UPPER_BOUND]);
	fprintf(printFile, "\nPriProphStart\tminCD4lwr");
	for ( i = 0; i < OI_NUM; ++i )
		fprintf(printFile, "\t%lf", treatmentInputs.startProph[PROPH_PRIMARY][i].minCD4Bounds[LOWER_BOUND]);
	for ( j = 0; j < OI_NUM; ++j ) {
		fprintf(printFile, "\nPriProphStart\t%s", OI_STRS[j]);
		for ( i = 0; i < OI_NUM; ++i )
			fprintf(printFile, "\t%d", treatmentInputs.startProph[PROPH_PRIMARY][i].OIHistory[j]);
	}
	fprintf(printFile, "\nPriProphStart\tminMthNum");
	for ( i = 0; i < OI_NUM; ++i )
		fprintf(printFile, "\t%d", treatmentInputs.startProph[PROPH_PRIMARY][i].minMonthNum);


	fprintf(printFile, "\nPriProphStop\tboolFlag");
	for ( i = 0; i < OI_NUM; ++i ) {
		fprintf(printFile, "\t%d", (int) treatmentInputs.stopProph[PROPH_PRIMARY][i].useOrEvaluation);
	}
	fprintf(printFile, "\nPriProphStop\tcurCD4upp");
	for ( i = 0; i < OI_NUM; ++i )
		fprintf(printFile, "\t%lf", treatmentInputs.stopProph[PROPH_PRIMARY][i].currCD4Bounds[UPPER_BOUND]);
	fprintf(printFile, "\nPriProphStop\tcurCD4lwr");
	for ( i = 0; i < OI_NUM; ++i )
		fprintf(printFile, "\t%lf", treatmentInputs.stopProph[PROPH_PRIMARY][i].currCD4Bounds[LOWER_BOUND]);
	fprintf(printFile, "\nPriProphStop\tminCD4upp");
	for ( i = 0; i < OI_NUM; ++i )
		fprintf(printFile, "\t%lf", treatmentInputs.stopProph[PROPH_PRIMARY][i].minCD4Bounds[UPPER_BOUND]);
	fprintf(printFile, "\nPriProphStop\tminCD4lwr");
	for ( i = 0; i < OI_NUM; ++i )
		fprintf(printFile, "\t%lf", treatmentInputs.stopProph[PROPH_PRIMARY][i].minCD4Bounds[LOWER_BOUND]);
	for ( j = 0; j < OI_NUM; ++j ) {
		fprintf(printFile, "\nPriProphStop\t%s", OI_STRS[j]);
		for ( i = 0; i < OI_NUM; ++i )
			fprintf(printFile, "\t%d", treatmentInputs.stopProph[PROPH_PRIMARY][i].OIHistory[j]);
	}
	fprintf(printFile, "\nPriProphStop\tminMthNum");
	for ( i = 0; i < OI_NUM; ++i )
		fprintf(printFile, "\t%d", treatmentInputs.stopProph[PROPH_PRIMARY][i].minMonthNum);
	fprintf(printFile, "\nPriProphStop\tmthsOnProph");
	for ( i = 0; i < OI_NUM; ++i )
		fprintf(printFile, "\t%d", treatmentInputs.stopProph[PROPH_PRIMARY][i].monthsOnProph);

	fprintf(printFile, "\nSecProphStart\tboolFlag");
	for ( i = 0; i < OI_NUM; ++i ){
		fprintf(printFile, "\t%d", (int) treatmentInputs.startProph[PROPH_SECONDARY][i].useOrEvaluation);
	}	
	fprintf(printFile, "\nSecProphStart\tcurCD4upp");
	for ( i = 0; i < OI_NUM; ++i )
		fprintf(printFile, "\t%lf", treatmentInputs.startProph[PROPH_SECONDARY][i].currCD4Bounds[UPPER_BOUND]);
	fprintf(printFile, "\nSecProphStart\tcurCD4lwr");
	for ( i = 0; i < OI_NUM; ++i )
		fprintf(printFile, "\t%lf", treatmentInputs.startProph[PROPH_SECONDARY][i].currCD4Bounds[LOWER_BOUND]);
	fprintf(printFile, "\nSecProphStart\tminCD4upp");
	for ( i = 0; i < OI_NUM; ++i )
		fprintf(printFile, "\t%lf", treatmentInputs.startProph[PROPH_SECONDARY][i].minCD4Bounds[UPPER_BOUND]);
	fprintf(printFile, "\nSecProphStart\tminCD4lwr");
	for ( i = 0; i < OI_NUM; ++i )
		fprintf(printFile, "\t%lf", treatmentInputs.startProph[PROPH_SECONDARY][i].minCD4Bounds[LOWER_BOUND]);
	for ( j = 0; j < OI_NUM; ++j ) {
		fprintf(printFile, "\nSecProphStart\t%s", OI_STRS[j]);
		for ( i = 0; i < OI_NUM; ++i )
			fprintf(printFile, "\t%d", treatmentInputs.startProph[PROPH_SECONDARY][i].OIHistory[j]);
	}
	fprintf(printFile, "\nSecProphStart\tminMthNum");
	for ( i = 0; i < OI_NUM; ++i )
		fprintf(printFile, "\t%d", treatmentInputs.startProph[PROPH_SECONDARY][i].minMonthNum);

	fprintf(printFile, "\nSecProphStop\tboolFlag");
	for ( i = 0; i < OI_NUM; ++i ){
		fprintf(printFile, "\t%d", (int) treatmentInputs.stopProph[PROPH_SECONDARY][i].useOrEvaluation );
	}	
	fprintf(printFile, "\nSecProphStop\tcurCD4upp");
	for ( i = 0; i < OI_NUM; ++i )
		fprintf(printFile, "\t%lf", treatmentInputs.stopProph[PROPH_SECONDARY][i].currCD4Bounds[UPPER_BOUND]);
	fprintf(printFile, "\nSecProphStop\tcurCD4lwr");
	for ( i = 0; i < OI_NUM; ++i )
		fprintf(printFile, "\t%lf", treatmentInputs.stopProph[PROPH_SECONDARY][i].currCD4Bounds[LOWER_BOUND]);
	fprintf(printFile, "\nSecProphStop\tminCD4upp");
	for ( i = 0; i < OI_NUM; ++i )
		fprintf(printFile, "\t%lf", treatmentInputs.stopProph[PROPH_SECONDARY][i].minCD4Bounds[UPPER_BOUND]);
	fprintf(printFile, "\nSecProphStop\tminCD4lwr");
	for ( i = 0; i < OI_NUM; ++i )
		fprintf(printFile, "\t%lf", treatmentInputs.stopProph[PROPH_SECONDARY][i].minCD4Bounds[LOWER_BOUND]);
	for ( j = 0; j < OI_NUM; ++j ) {
		fprintf(printFile, "\nSecProphStop\t%s", OI_STRS[j]);
		for ( i = 0; i < OI_NUM; ++i )
			fprintf(printFile, "\t%d", treatmentInputs.stopProph[PROPH_SECONDARY][i].OIHistory[j]);
	}
	fprintf(printFile, "\nSecProphStop\tminMthNum");
	for ( i = 0; i < OI_NUM; ++i )
		fprintf(printFile, "\t%d", treatmentInputs.stopProph[PROPH_SECONDARY][i].minMonthNum);
	fprintf(printFile, "\nSecProphStop\tmthsOnProph");
	for ( i = 0; i < OI_NUM; ++i )
		fprintf(printFile, "\t%d", treatmentInputs.stopProph[PROPH_SECONDARY][i].monthsOnProph);
} /* end printTreatmentInputsPart2 */

/* printLTFUInputs prints data from the LTFU tab of the input sheet */
void SimContext::printLTFUInputs(FILE* printFile) {
	fprintf(printFile, "\nUseLTFU\t%d", (int) ltfuInputs.useLTFU);

	fprintf(printFile, "\nPropRespLTFUPreART\t%lf\t%lf", ltfuInputs.propRespondLTFUPreARTLogitMean,
		ltfuInputs.propRespondLTFUPreARTLogitStdDev);
	fprintf(printFile, "\nUseInterventionHetOutcomes\t%d", (int) ltfuInputs.useInterventionLTFU);
	fprintf(printFile, "\nHetOutcomes\tLTFU\t%lf\t%lf\t%lf\t%lf", ltfuInputs.responseThresholdLTFU[0], ltfuInputs.responseThresholdLTFU[1], ltfuInputs.responseValueLTFU[0], ltfuInputs.responseValueLTFU[1]);

	for (int i = 0; i < HET_INTV_NUM_PERIODS; i++){
		fprintf(printFile, "\nHetOutcomesPeriod%d\tLTFU\t%lf\t%lf\t%lf\t%lf", i, ltfuInputs.responseThresholdPeriodLTFU[i][0], ltfuInputs.responseThresholdPeriodLTFU[i][1], ltfuInputs.responseValuePeriodLTFU[i][0], ltfuInputs.responseValuePeriodLTFU[i][1]);
	}

	fprintf(printFile, "\nHetOutcomesOffIntervention\tLTFU\t%lf\t%lf\t%lf\t%lf", ltfuInputs.responseThresholdLTFUOffIntervention[0], ltfuInputs.responseThresholdLTFUOffIntervention[1], ltfuInputs.responseValueLTFUOffIntervention[0], ltfuInputs.responseValueLTFUOffIntervention[1]);

	fprintf(printFile, "\nPropGenMedCostsByState\t%lf\t%lf\t%lf\t%lf", ltfuInputs.propGeneralMedicineCost[HIV_CARE_UNDETECTED], ltfuInputs.propGeneralMedicineCost[HIV_CARE_UNLINKED], ltfuInputs.propGeneralMedicineCost[HIV_CARE_IN_CARE], ltfuInputs.propGeneralMedicineCost[HIV_CARE_LTFU]);

	fprintf(printFile, "\nPropInterventionCostsByState\t%lf\t%lf\t%lf\t%lf", ltfuInputs.propInterventionCost[HIV_CARE_UNDETECTED], ltfuInputs.propInterventionCost[HIV_CARE_UNLINKED],
			ltfuInputs.propInterventionCost[HIV_CARE_IN_CARE], ltfuInputs.propInterventionCost[HIV_CARE_LTFU]);

	fprintf(printFile, "\npLTFUOIProph\t%lf", ltfuInputs.probRemainOnOIProph);
	fprintf(printFile, "\npLTFUOITreat\t%lf", ltfuInputs.probRemainOnOITreatment);
	fprintf(printFile, "\nRTCMinMonthsLost\t%d", ltfuInputs.minMonthsRemainLost);
	fprintf(printFile, "\nRTCBackground\t%lf", ltfuInputs.regressionCoefficientsRTC[RTC_BACKGROUND]);
	fprintf(printFile, "\nRTCCD4\t%lf", ltfuInputs.regressionCoefficientsRTC[RTC_CD4]);
	fprintf(printFile, "\nRTCAcuteSevereOI\t%lf", ltfuInputs.regressionCoefficientsRTC[RTC_ACUTESEVEREOI]);
	fprintf(printFile, "\nRTCAcuteMildOI\t%lf", ltfuInputs.regressionCoefficientsRTC[RTC_ACUTEMILDOI]);
	fprintf(printFile, "\nRTCTBPosDiagnosis\t%lf", ltfuInputs.regressionCoefficientsRTC[RTC_TBPOS]);
	fprintf(printFile, "\nRTCCD4Threshold\t%lf", ltfuInputs.CD4ThresholdRTC);
	fprintf(printFile, "\nRTCSevereOIType");
	for (int i = 0; i < OI_NUM; i++) {
		fprintf(printFile, "\t%d", (int) ltfuInputs.severeOIsRTC[i] );
	}
	fprintf(printFile, "\nRTCMaxTimePrevOnART\t%d", ltfuInputs.maxMonthsAfterObservedFailureToRestartRegimen);
	fprintf(printFile, "\nRTCProbTakeSameART\t%lf", ltfuInputs.probRestartRegimenWithoutObservedFailure);
	fprintf(printFile, "\nRTCRecheckARTPolicies\t%d", (int) ltfuInputs.recheckARTStartPoliciesAtRTC );
	fprintf(printFile, "\nRTCProbSuppByPrevOutcome\t%d", (int) ltfuInputs.useProbSuppByPrevOutcome );

	fprintf(printFile, "\nRTCProbSuppPrevFail");
	for (int i = 0; i < ART_NUM_LINES; i++) {
		fprintf(printFile, "\t%lf", ltfuInputs.probSuppressionWhenReturnToFailed[i]);
	}
	fprintf(printFile, "\nRTCProbSuppPrevSupp");
	for (int i = 0; i < ART_NUM_LINES; i++) {
		fprintf(printFile, "\t%lf", ltfuInputs.probSuppressionWhenReturnToSuppressed[i]);
	}

	fprintf(printFile, "\nRTCProbResumeIntervention\t%lf", ltfuInputs.probResumeInterventionRTC);

	fprintf(printFile, "\nRTCResumeInterventionCost\t%lf", ltfuInputs.costResumeInterventionRTC);
} /* end printLTFUInputs */

/* printHeterogeneityInputs prints data from the Heterogeneity tab of the input sheet */
void SimContext::printHeterogeneityInputs(FILE* printFile) {
	fprintf(printFile, "\nPropRespBaseline\t%lf\t%lf", heterogeneityInputs.propRespondBaselineLogitMean,heterogeneityInputs.propRespondBaselineLogitStdDev);
	fprintf(printFile, "\nPropRespAge");
	for (int i = 0; i < RESP_AGE_CAT_NUM; i++) {
		fprintf(printFile, "\t%lf", heterogeneityInputs.propRespondAge[i]);
	}

	fprintf(printFile, "\nPropRespPedsAge\t%lf\t%lf", heterogeneityInputs.propRespondAgeEarly, heterogeneityInputs.propRespondAgeLate);

	fprintf(printFile, "\nPropRespCD4");
	for (int i = CD4_NUM_STRATA - 1; i >= 0; i--) {
		fprintf(printFile, "\t%lf", heterogeneityInputs.propRespondCD4[i]);
	}
	fprintf(printFile, "\nPropRespFemale\t%lf", heterogeneityInputs.propRespondFemale);
	fprintf(printFile, "\nPropRespHistOIs\t%lf", heterogeneityInputs.propRespondHistoryOIs);
	fprintf(printFile, "\nPropRespPriorARTTox\t%lf", heterogeneityInputs.propRespondPriorARTToxicity);
	fprintf(printFile, "\nPropRespRiskFactors");
	for (int i = 0; i < RISK_FACT_NUM; i++) {
		fprintf(printFile, "\t%lf", heterogeneityInputs.propRespondRiskFactor[i]);
	}

	fprintf(printFile, "\nUseIntervention");
	for (int i = 0; i < HET_INTV_NUM_PERIODS; i++){
		fprintf(printFile, "\t%d", (int) heterogeneityInputs.useIntervention[i]);
	}

	fprintf(printFile, "\nInterventionDurationMean");
	for (int i = 0; i < HET_INTV_NUM_PERIODS; i++)
		fprintf(printFile, "\t%lf", heterogeneityInputs.interventionDurationMean[i]);
	fprintf(printFile, "\nInterventionDurationSD");
	for (int i = 0; i < HET_INTV_NUM_PERIODS; i++)
		fprintf(printFile, "\t%lf", heterogeneityInputs.interventionDurationSD[i]);

	fprintf(printFile, "\nInterventionPropAdjustmentMean");
	for (int i = 0; i < HET_INTV_NUM_PERIODS; i++)
		fprintf(printFile, "\t%lf", heterogeneityInputs.interventionAdjustmentMean[i]);
	fprintf(printFile, "\nInterventionPropAdjustmentSD");
	for (int i = 0; i < HET_INTV_NUM_PERIODS; i++)
		fprintf(printFile, "\t%lf", heterogeneityInputs.interventionAdjustmentSD[i]);

	fprintf(printFile, "\nInterventionPropAdjustmentDistribution");
	for (int i = 0; i < HET_INTV_NUM_PERIODS; i++){
		fprintf(printFile, "\t%d", (int) heterogeneityInputs.interventionAdjustmentDistribution[i]);
	}

	fprintf(printFile, "\nInterventionCostStartup");
	for (int i = 0; i < HET_INTV_NUM_PERIODS; i++)
		fprintf(printFile, "\t%lf", heterogeneityInputs.interventionCostInit[i]);
	fprintf(printFile, "\nInterventionCostMonthly");
	for (int i = 0; i < HET_INTV_NUM_PERIODS; i++)
		fprintf(printFile, "\t%lf", heterogeneityInputs.interventionCostMonthly[i]);
	fprintf(printFile, "\nAdjustmentBeginAge");
	for (int i = 0; i < HET_INTV_NUM_PERIODS; i++){
		fprintf(printFile, "\t%d", heterogeneityInputs.ageBasedAdjustmentBeginAge[i]);
	}
	fprintf(printFile, "\nAdjustmentEndAge");
	for (int i = 0; i < HET_INTV_NUM_PERIODS; i++){
		fprintf(printFile, "\t%d", heterogeneityInputs.ageBasedAdjustmentEndAge[i]);
	}
	
	fprintf(printFile, "\nAgeBasedPropAdjustmentMean");
	for (int i = 0; i < HET_INTV_NUM_PERIODS; i++)
		fprintf(printFile, "\t%lf", heterogeneityInputs.ageBasedAdjustmentMean[i]);
	fprintf(printFile, "\nAgeBasedPropAdjustmentSD");
	for (int i = 0; i < HET_INTV_NUM_PERIODS; i++)
		fprintf(printFile, "\t%lf", heterogeneityInputs.ageBasedAdjustmentSD[i]);

	fprintf(printFile, "\nAgeBasedPropAdjustmentDistribution");
	for (int i = 0; i < HET_INTV_NUM_PERIODS; i++){
		fprintf(printFile, "\t%d", (int) heterogeneityInputs.ageBasedAdjustmentDistribution[i]);
	}

	fprintf(printFile, "\nAgeBasedAdjustmentCostStartup");
	for (int i = 0; i < HET_INTV_NUM_PERIODS; i++)
		fprintf(printFile, "\t%lf", heterogeneityInputs.ageBasedAdjustmentCostInit[i]);
	fprintf(printFile, "\nAgeBasedAdjustmentCostMonthly");
	for (int i = 0; i < HET_INTV_NUM_PERIODS; i++)
		fprintf(printFile, "\t%lf", heterogeneityInputs.ageBasedAdjustmentCostMonthly[i]);

} /* end printHeterogeneityInputs */

/* printSTIInputs prints data from the STI tab of the input sheet */
void SimContext::printSTIInputs(FILE* printFile) {
	int i, j;

	fprintf(printFile, "\nSTIstart_CD4\tupp");
	for (i = 0; i < ART_NUM_LINES; ++i)
		fprintf(printFile, "\t%lf", stiInputs.firstInterruption[i].CD4BoundsOnly[UPPER_BOUND]);
	fprintf(printFile, "\nSTIstart_CD4\tlwr");
	for (i = 0; i < ART_NUM_LINES; ++i)
		fprintf(printFile, "\t%lf", stiInputs.firstInterruption[i].CD4BoundsOnly[LOWER_BOUND]);

	fprintf(printFile, "\nSTIstart_HVL\tupp");
	for (i = 0; i < ART_NUM_LINES; ++i)
		fprintf(printFile, "\t%d", stiInputs.firstInterruption[i].HVLBoundsOnly[UPPER_BOUND]);
	fprintf(printFile, "\nSTIstart_HVL\tlwr");
	for (i = 0; i < ART_NUM_LINES; ++i)
		fprintf(printFile, "\t%d", stiInputs.firstInterruption[i].HVLBoundsOnly[LOWER_BOUND]);

	fprintf(printFile, "\nSTIstart_CD4HVL\tCD4upp");
	for (i = 0; i < ART_NUM_LINES; ++i)
		fprintf(printFile, "\t%lf", stiInputs.firstInterruption[i].CD4BoundsWithHVL[UPPER_BOUND]);
	fprintf(printFile, "\nSTIstart_CD4HVL\tCD4lwr");
	for (i = 0; i < ART_NUM_LINES; ++i)
		fprintf(printFile, "\t%lf", stiInputs.firstInterruption[i].CD4BoundsWithHVL[LOWER_BOUND]);
	fprintf(printFile, "\nSTIstart_CD4HVL\tHVLupp");
	for (i = 0; i < ART_NUM_LINES; ++i)
		fprintf(printFile, "\t%d", stiInputs.firstInterruption[i].HVLBoundsWithCD4[UPPER_BOUND]);
	fprintf(printFile, "\nSTIstart_CD4HVL\tHVLlwr");
	for (i = 0; i < ART_NUM_LINES; ++i)
		fprintf(printFile, "\t%d", stiInputs.firstInterruption[i].HVLBoundsWithCD4[LOWER_BOUND]);

	for (j = 0; j < OI_NUM; ++j) {
		fprintf(printFile, "\nSTIstart_OIs\t%s", OI_STRS[j]);
		for (i = 0; i < ART_NUM_LINES; ++i) {
			fprintf(printFile, "\t%d", (int) stiInputs.firstInterruption[i].OIHistory[j]);
		}
	}
	fprintf(printFile, "\nSTIstart_OIs\tnumOIs");
	for (i = 0; i < ART_NUM_LINES; ++i)
		fprintf(printFile, "\t%d", stiInputs.firstInterruption[i].numOIs);

	fprintf(printFile, "\nSTIstart_CD4OI\tCD4upp");
	for (i = 0; i < ART_NUM_LINES; ++i)
		fprintf(printFile, "\t%lf", stiInputs.firstInterruption[i].CD4BoundsWithOIs[UPPER_BOUND]);
	fprintf(printFile, "\nSTIstart_CD4OI\tCD4lwr");
	for (i = 0; i < ART_NUM_LINES; ++i)
		fprintf(printFile, "\t%lf", stiInputs.firstInterruption[i].CD4BoundsWithOIs[LOWER_BOUND]);
	for (j = 0; j < OI_NUM; ++j) {
		fprintf(printFile, "\nSTIstart_CD4OI\t%s", OI_STRS[j]);
		for (i = 0; i < ART_NUM_LINES; ++i) {
			fprintf(printFile, "\t%d", (int) stiInputs.firstInterruption[i].OIHistoryWithCD4[j]);
		}
	}

	fprintf(printFile, "\nSTIstart\tminMthNum");
	for (i = 0; i < ART_NUM_LINES; ++i)
		fprintf(printFile, "\t%d", stiInputs.firstInterruption[i].minMonthNum);
	fprintf(printFile, "\nSTIstart\tminMthNum_ARTinit");
	for (i = 0; i < ART_NUM_LINES; ++i)
		fprintf(printFile, "\t%d", stiInputs.firstInterruption[i].monthsSinceARTStart);

	fprintf(printFile, "\nSTI_restartART\tcd4upp");
	for (i = 0; i < ART_NUM_LINES; ++i)
		fprintf(printFile, "\t%lf", stiInputs.ARTRestartCD4Bounds[i][UPPER_BOUND]);
	fprintf(printFile, "\nSTI_restartART\tcd4lwr");
	for (i = 0; i < ART_NUM_LINES; ++i)
		fprintf(printFile, "\t%lf", stiInputs.ARTRestartCD4Bounds[i][LOWER_BOUND]);
	fprintf(printFile, "\nSTI_restartART\thvlupp");
	for (i = 0; i < ART_NUM_LINES; ++i)
		fprintf(printFile, "\t%d", stiInputs.ARTRestartHVLBounds[i][UPPER_BOUND]);
	fprintf(printFile, "\nSTI_restartART\thvllwr");
	for (i = 0; i < ART_NUM_LINES; ++i)
		fprintf(printFile, "\t%d", stiInputs.ARTRestartHVLBounds[i][LOWER_BOUND]);

	fprintf(printFile, "\nSTI_restopART\tcd4upp");
	for (i = 0; i < ART_NUM_LINES; ++i)
		fprintf(printFile, "\t%lf", stiInputs.ARTRestopCD4Bounds[i][UPPER_BOUND]);
	fprintf(printFile, "\nSTI_restopART\tcd4lwr");
	for (i = 0; i < ART_NUM_LINES; ++i)
		fprintf(printFile, "\t%lf", stiInputs.ARTRestopCD4Bounds[i][LOWER_BOUND]);
	fprintf(printFile, "\nSTI_restopART\thvlupp");
	for (i = 0; i < ART_NUM_LINES; ++i)
		fprintf(printFile, "\t%d", stiInputs.ARTRestopHVLBounds[i][UPPER_BOUND]);
	fprintf(printFile, "\nSTI_restopART\thvllwr");
	for (i = 0; i < ART_NUM_LINES; ++i)
		fprintf(printFile, "\t%d", stiInputs.ARTRestopHVLBounds[i][LOWER_BOUND]);

	fprintf(printFile, "\nSTIendpt_CD4\tupp");
	for (i = 0; i < ART_NUM_LINES; ++i)
		fprintf(printFile, "\t%lf", stiInputs.endpoint[i].CD4BoundsOnly[UPPER_BOUND]);
	fprintf(printFile, "\nSTIendpt_CD4\tlwr");
	for (i = 0; i < ART_NUM_LINES; ++i)
		fprintf(printFile, "\t%lf", stiInputs.endpoint[i].CD4BoundsOnly[LOWER_BOUND]);

	fprintf(printFile, "\nSTIendpt_HVL\tupp");
	for (i = 0; i < ART_NUM_LINES; ++i)
		fprintf(printFile, "\t%d", stiInputs.endpoint[i].HVLBoundsOnly[UPPER_BOUND]);
	fprintf(printFile, "\nSTIendpt_HVL\tlwr");
	for (i = 0; i < ART_NUM_LINES; ++i)
		fprintf(printFile, "\t%d", stiInputs.endpoint[i].HVLBoundsOnly[LOWER_BOUND]);

	fprintf(printFile, "\nSTIendpt_CD4HVL\tCD4upp");
	for (i = 0; i < ART_NUM_LINES; ++i)
		fprintf(printFile, "\t%lf", stiInputs.endpoint[i].CD4BoundsWithHVL[UPPER_BOUND]);
	fprintf(printFile, "\nSTIendpt_CD4HVL\tCD4lwr");
	for (i = 0; i < ART_NUM_LINES; ++i)
		fprintf(printFile, "\t%lf", stiInputs.endpoint[i].CD4BoundsWithHVL[LOWER_BOUND]);
	fprintf(printFile, "\nSTIendpt_CD4HVL\tHVLupp");
	for (i = 0; i < ART_NUM_LINES; ++i)
		fprintf(printFile, "\t%d", stiInputs.endpoint[i].HVLBoundsWithCD4[UPPER_BOUND]);
	fprintf(printFile, "\nSTIendpt_CD4HVL\tHVLlwr");
	for (i = 0; i < ART_NUM_LINES; ++i)
		fprintf(printFile, "\t%d", stiInputs.endpoint[i].HVLBoundsWithCD4[LOWER_BOUND]);
	for (j = 0; j < OI_NUM; ++j) {
		fprintf(printFile, "\nSTIendpt_OIs\t%s", OI_STRS[j]);
		for (i = 0; i < ART_NUM_LINES; ++i) {
			fprintf(printFile, "\t%d", (int) stiInputs.endpoint[i].OIHistory[j]);
		}
	}
	fprintf(printFile, "\nSTIendpt_OIs\tnumOIs");
	for (i = 0; i < ART_NUM_LINES; ++i)
		fprintf(printFile, "\t%d", stiInputs.endpoint[i].numOIs);
	fprintf(printFile, "\nSTIendpt_CD4OI\tCD4upp");
	for (i = 0; i < ART_NUM_LINES; ++i)
		fprintf(printFile, "\t%lf", stiInputs.endpoint[i].CD4BoundsWithOIs[UPPER_BOUND]);
	fprintf(printFile, "\nSTIendpt_CD4OI\tCD4lwr");
	for (i = 0; i < ART_NUM_LINES; ++i)
		fprintf(printFile, "\t%lf", stiInputs.endpoint[i].CD4BoundsWithOIs[LOWER_BOUND]);
	for (j = 0; j < OI_NUM; ++j) {
		fprintf(printFile, "\nSTIendpt_CD4OI\t%s", OI_STRS[j]);
		for (i = 0; i < ART_NUM_LINES; ++i) {
			fprintf(printFile, "\t%d", (int) stiInputs.endpoint[i].OIHistoryWithCD4[j]);
		}
	}

	fprintf(printFile, "\nSTIendpt\tminMthNum");
	for (i = 0; i < ART_NUM_LINES; ++i)
		fprintf(printFile, "\t%d", stiInputs.endpoint[i].monthsSinceSTIStart);
} /* end printSTIInputs */

/* printProphInputs prints data from the Prophs tab of the input sheet */
void SimContext::printProphInputs(FILE* printFile) {
	int i, j, k;

	for ( k = 0; k < OI_NUM; ++k) {
		for ( i = 0; i < PROPH_NUM; ++i ) {
			//ID numbers are not saved unless they are -1 but we print this for consistency
			fprintf(printFile, "\nOI%d_PriProph%d\tId", k + 1, i + 1 );
			if(prophsInputs[PROPH_PRIMARY][k][i] == NULL){
				fprintf(printFile, "\t-1");
				continue;
			}
			fprintf(printFile, "\nOI%d_PriProph%d\tEffPriOIs", k + 1, i + 1);

			for ( j = 0; j < OI_NUM; ++j ){
				fprintf(printFile, "\t%lf", prophsInputs[PROPH_PRIMARY][k][i]->primaryOIEfficacy[j]);

			}
			fprintf(printFile, "\nOI%d_PriProph%d\tEffSecOIs", k + 1, i + 1);
			for ( j = 0; j < OI_NUM; ++j )
				fprintf(printFile, "\t%lf", prophsInputs[PROPH_PRIMARY][k][i]->secondaryOIEfficacy[j]);

			fprintf(printFile, "\nOI%d_PriProph%d\tResist\t%lf\t%lf\t%d\t%lf\t%lf", k + 1, i + 1, prophsInputs[PROPH_PRIMARY][k][i]->monthlyProbResistance, prophsInputs[PROPH_PRIMARY][k][i]->percentResistance, prophsInputs[PROPH_PRIMARY][k][i]->timeOfResistance, prophsInputs[PROPH_PRIMARY][k][i]->costFactorResistance, prophsInputs[PROPH_PRIMARY][k][i]->mortalityFactorResistance);

			fprintf(printFile, "\nOI%d_PriProph%d\tTox\t%lf\t%lf\t%d\t%lf", k + 1, i + 1 , prophsInputs[PROPH_PRIMARY][k][i]->probMinorToxicity, prophsInputs[PROPH_PRIMARY][k][i]->probMajorToxicity, prophsInputs[PROPH_PRIMARY][k][i]->monthsToToxicity, prophsInputs[PROPH_PRIMARY][k][i]->probDeathMajorToxicity);

			fprintf(printFile, "\nOI%d_PriProph%d\tCostQOL\t%lf\t%lf\t%lf\t%lf\t%lf", k + 1, i + 1,  prophsInputs[PROPH_PRIMARY][k][i]->costMonthly, prophsInputs[PROPH_PRIMARY][k][i]->costMinorToxicity, prophsInputs[PROPH_PRIMARY][k][i]->QOLMinorToxicity, prophsInputs[PROPH_PRIMARY][k][i]->costMajorToxicity, prophsInputs[PROPH_PRIMARY][k][i]->QOLMajorToxicity);

			fprintf(printFile, "\nOI%d_PriProph%d\tSwitch\t%d\t%d\t%d", k + 1, i + 1, prophsInputs[PROPH_PRIMARY][k][i]->monthsToSwitch,(int) prophsInputs[PROPH_PRIMARY][k][i]->switchOnMinorToxicity, (int) prophsInputs[PROPH_PRIMARY][k][i]->switchOnMajorToxicity);
		}
	}

	for ( k = 0; k < OI_NUM; ++k) {
		for ( i = 0; i < PROPH_NUM; ++i ) {
			fprintf(printFile, "\nOI%d_SecProph%d\tId", k + 1, i + 1);
			// continue to next proph if this one is unspecified
			if (prophsInputs[PROPH_SECONDARY][k][i] == NULL) {
				fprintf(printFile, "\t-1");
				continue;
			}

			fprintf(printFile, "\nOI%d_SecProph%d\tEffPriOIs",  k + 1, i + 1);
			for ( j = 0; j < OI_NUM; ++j )
				fprintf(printFile, "\t%lf", prophsInputs[PROPH_SECONDARY][k][i]->primaryOIEfficacy[j]);
			fprintf(printFile, "\nOI%d_SecProph%d\tEffSecOIs",  k + 1, i + 1);
			for ( j = 0; j < OI_NUM; ++j )
				fprintf(printFile, "\t%lf", prophsInputs[PROPH_SECONDARY][k][i]->secondaryOIEfficacy[j]);

			fprintf(printFile, "\nOI%d_SecProph%d\tResist\t%lf\t%lf\t%d\t%lf\t%lf",  k + 1, i + 1, prophsInputs[PROPH_SECONDARY][k][i]->monthlyProbResistance, prophsInputs[PROPH_SECONDARY][k][i]->percentResistance, prophsInputs[PROPH_SECONDARY][k][i]->timeOfResistance, prophsInputs[PROPH_SECONDARY][k][i]->costFactorResistance, prophsInputs[PROPH_SECONDARY][k][i]->mortalityFactorResistance);

			fprintf(printFile, "\nOI%d_SecProph%d\tTox\t%lf\t%lf\t%d\t%lf",  k + 1, i + 1 , prophsInputs[PROPH_SECONDARY][k][i]->probMinorToxicity, prophsInputs[PROPH_SECONDARY][k][i]->probMajorToxicity, prophsInputs[PROPH_SECONDARY][k][i]->monthsToToxicity, prophsInputs[PROPH_SECONDARY][k][i]->probDeathMajorToxicity);

			fprintf(printFile, "\nOI%d_SecProph%d\tCostQOL\t%lf\t%lf\t%lf\t%lf\t%lf",  k + 1, i + 1 , prophsInputs[PROPH_SECONDARY][k][i]->costMonthly, prophsInputs[PROPH_SECONDARY][k][i]->costMinorToxicity, prophsInputs[PROPH_SECONDARY][k][i]->QOLMinorToxicity, prophsInputs[PROPH_SECONDARY][k][i]->costMajorToxicity, prophsInputs[PROPH_SECONDARY][k][i]->QOLMajorToxicity);

			fprintf(printFile, "\nOI%d_SecProph%d\tSwitch\t%d\t%d\t%d", k + 1, i + 1, prophsInputs[PROPH_SECONDARY][k][i]->monthsToSwitch,(int) prophsInputs[PROPH_SECONDARY][k][i]->switchOnMinorToxicity,  (int) prophsInputs[PROPH_SECONDARY][k][i]->switchOnMajorToxicity);
		}
	}
} /* end printProphInputs */

/* printPedsProphInputs prints data from the PedsProphs tab of the input sheet */
void SimContext::printPedsProphInputs(FILE* printFile) {
	int i, j, k;

	for ( k = 0; k < OI_NUM; ++k) {
		for ( i = 0; i < PROPH_NUM; ++i ) {
			fprintf(printFile, "\nOI%d_PriProph%dPeds\tId", k + 1, i + 1 );
			// continue to next proph if this one is unspecified
			if (pedsProphsInputs[PROPH_PRIMARY][k][i] == NULL) {
				fprintf(printFile, "\t-1");
				continue;
			}

			fprintf(printFile, "\nOI%d_PriProph%dPeds\tEffPriOIs", k + 1, i + 1 );
			for ( j = 0; j < OI_NUM; ++j )
				fprintf(printFile, "\t%lf", pedsProphsInputs[PROPH_PRIMARY][k][i]->primaryOIEfficacy[j]);
			fprintf(printFile, "\nOI%d_PriProph%dPeds\tEffSecOIs", k + 1, i + 1 );
			for ( j = 0; j < OI_NUM; ++j )
				fprintf(printFile, "\t%lf", pedsProphsInputs[PROPH_PRIMARY][k][i]->secondaryOIEfficacy[j]);

			fprintf(printFile, "\nOI%d_PriProph%dPeds\tResist\t%lf\t%lf\t%d\t%lf\t%lf", k + 1, i + 1, pedsProphsInputs[PROPH_PRIMARY][k][i]->monthlyProbResistance, pedsProphsInputs[PROPH_PRIMARY][k][i]->percentResistance, pedsProphsInputs[PROPH_PRIMARY][k][i]->timeOfResistance, pedsProphsInputs[PROPH_PRIMARY][k][i]->costFactorResistance, pedsProphsInputs[PROPH_PRIMARY][k][i]->mortalityFactorResistance);

			fprintf(printFile, "\nOI%d_PriProph%dPeds\tTox\t%lf\t%lf\t%d\t%lf", k + 1, i + 1, pedsProphsInputs[PROPH_PRIMARY][k][i]->probMinorToxicity, pedsProphsInputs[PROPH_PRIMARY][k][i]->probMajorToxicity, pedsProphsInputs[PROPH_PRIMARY][k][i]->monthsToToxicity, pedsProphsInputs[PROPH_PRIMARY][k][i]->probDeathMajorToxicity);	

			fprintf(printFile, "\nOI%d_PriProph%dPeds\tCostQOL\t%lf\t%lf\t%lf\t%lf\t%lf", k + 1, i + 1, pedsProphsInputs[PROPH_PRIMARY][k][i]->costMonthly, pedsProphsInputs[PROPH_PRIMARY][k][i]->costMinorToxicity, pedsProphsInputs[PROPH_PRIMARY][k][i]->QOLMinorToxicity, pedsProphsInputs[PROPH_PRIMARY][k][i]->costMajorToxicity, pedsProphsInputs[PROPH_PRIMARY][k][i]->QOLMajorToxicity);

			fprintf(printFile, "\nOI%d_PriProph%dPeds\tSwitch\t%d\t%d\t%d", k + 1, i + 1, pedsProphsInputs[PROPH_PRIMARY][k][i]->monthsToSwitch, (int) pedsProphsInputs[PROPH_PRIMARY][k][i]->switchOnMinorToxicity, (int) pedsProphsInputs[PROPH_PRIMARY][k][i]->switchOnMajorToxicity);
		}
	}

	for ( k = 0; k < OI_NUM; ++k) {
		for ( i = 0; i < PROPH_NUM; ++i ) {
			fprintf(printFile, "\nOI%d_SecProph%dPeds\tId", k + 1, i + 1 );
			if (pedsProphsInputs[PROPH_SECONDARY][k][i] == NULL) {
				fprintf(printFile, "\t-1");
				continue;
			}

			fprintf(printFile, "\nOI%d_SecProph%dPeds\tEffPriOIs", k + 1, i + 1 );
			for ( j = 0; j < OI_NUM; ++j )
				fprintf(printFile, "\t%lf", pedsProphsInputs[PROPH_SECONDARY][k][i]->primaryOIEfficacy[j]);

			fprintf(printFile, "\nOI%d_SecProph%dPeds\tEffSecOIs", k + 1, i + 1 );
			for ( j = 0; j < OI_NUM; ++j )
				fprintf(printFile, "\t%lf", pedsProphsInputs[PROPH_SECONDARY][k][i]->secondaryOIEfficacy[j]);

			fprintf(printFile, "\nOI%d_SecProph%dPeds\tResist\t%lf\t%lf\t%d\t%lf\t%lf", k + 1, i + 1 , pedsProphsInputs[PROPH_SECONDARY][k][i]->monthlyProbResistance, pedsProphsInputs[PROPH_SECONDARY][k][i]->percentResistance, pedsProphsInputs[PROPH_SECONDARY][k][i]->timeOfResistance, pedsProphsInputs[PROPH_SECONDARY][k][i]->costFactorResistance, pedsProphsInputs[PROPH_SECONDARY][k][i]->mortalityFactorResistance);

			fprintf(printFile, "\nOI%d_SecProph%dPeds\tTox\t%lf\t%lf\t%d\t%lf", k + 1, i + 1 , pedsProphsInputs[PROPH_SECONDARY][k][i]->probMinorToxicity, pedsProphsInputs[PROPH_SECONDARY][k][i]->probMajorToxicity, pedsProphsInputs[PROPH_SECONDARY][k][i]->monthsToToxicity, pedsProphsInputs[PROPH_SECONDARY][k][i]->probDeathMajorToxicity);

			fprintf(printFile, "\nOI%d_SecProph%dPeds\tCostQOL\t%lf\t%lf\t%lf\t%lf\t%lf", k + 1, i + 1 , pedsProphsInputs[PROPH_SECONDARY][k][i]->costMonthly, pedsProphsInputs[PROPH_SECONDARY][k][i]->costMinorToxicity, pedsProphsInputs[PROPH_SECONDARY][k][i]->QOLMinorToxicity, pedsProphsInputs[PROPH_SECONDARY][k][i]->costMajorToxicity, pedsProphsInputs[PROPH_SECONDARY][k][i]->QOLMajorToxicity);

			fprintf(printFile, "\nOI%d_SecProph%dPeds\tSwitch\t%d\t%d\t%d", k + 1, i + 1, pedsProphsInputs[PROPH_SECONDARY][k][i]->monthsToSwitch, (int) pedsProphsInputs[PROPH_SECONDARY][k][i]->switchOnMinorToxicity, (int) pedsProphsInputs[PROPH_SECONDARY][k][i]->switchOnMajorToxicity);
		}
	}
} /* end printPedsProphInputs */

/* printARTInputs prints data from the ARTs tab of the input sheet */
void SimContext::printARTInputs(FILE* printFile) {
	int i, j, k;
	for (int artNum = 1; artNum <= ART_NUM_LINES; artNum++) {
		fprintf( printFile, "\nART%dId", artNum); // Id number is not saved to inputs, just printing for consistency here
		if (artInputs[artNum - 1] == NULL) {
			fprintf( printFile, "\t-1");
			continue;
		}

		ARTInputs &artInput = *(artInputs[artNum - 1]);

		fprintf(printFile,"\nART%dInitCost\t%lf", artNum, artInput.costInitial );
		// additional cost from the treatment tab is not saved (summed into constInitial); printed only for consistency
		fprintf(printFile,"\nART%dInitCostAdd", artNum);
		fprintf(printFile,"\nART%dMthCost\t%lf", artNum, artInput.costMonthly );
		//additional cost from the treatment tab is not saved (summed into constInitial); printed only for consistency
		fprintf(printFile,"\nART%dMthCostAdd", artNum);
		fprintf(printFile,"\nART%dEffTimeHorizon\t%d", artNum, artInput.efficacyTimeHorizon );

		fprintf(printFile,"\nART%dResuppEffTimeHorizon\t%d", artNum, artInput.efficacyTimeHorizonResuppression );
		fprintf(printFile,"\nART%dMthForceFail\t%d", artNum, artInput.forceFailAtMonth );
		fprintf(printFile,"\nART%dMthStageCD4Eff_Succ\t%d\t%d", artNum, artInput.stageBoundsCD4ChangeOnSuppART[0], artInput.stageBoundsCD4ChangeOnSuppART[1]);
		for (j = 0; j < CD4_RESPONSE_NUM_TYPES; j++) {
			fprintf(printFile,"\nART%dCD4EffSlope_Succ\t%s\t%lf\t%lf\t%lf\t%lf\t%lf\t%lf", artNum, CD4_RESPONSE_STRS[j], artInput.CD4ChangeOnSuppARTMean[j][0], artInput.CD4ChangeOnSuppARTStdDev[j][0], artInput.CD4ChangeOnSuppARTMean[j][1], artInput.CD4ChangeOnSuppARTStdDev[j][1],
				artInput.CD4ChangeOnSuppARTMean[j][2], artInput.CD4ChangeOnSuppARTStdDev[j][2]);
		}
		fprintf(printFile,"\nART%dMthStageCD4Eff_Fail\t%d", artNum, artInput.stageBoundCD4ChangeOnARTFail);
		for (j = 0; j < CD4_RESPONSE_NUM_TYPES; j++) {
			fprintf(printFile,"\nART%dCD4EffMult_Fail\t%s\t%lf\t%lf", artNum, CD4_RESPONSE_STRS[j],
			artInput.CD4MultiplierOnFailedART[j][0],
			artInput.CD4MultiplierOnFailedART[j][1]);
		}
		fprintf(printFile,"\nART%dMthCD4SecStdDev\t%lf", artNum, artInput.secondaryCD4ChangeOnARTStdDev);
		fprintf(printFile,"\nART%dCD4EffOffART_Succ\t%lf\t%lf", artNum, artInput.monthlyCD4MultiplierOffARTPreSetpoint[ART_EFF_SUCCESS],artInput.monthlyCD4MultiplierOffARTPostSetpoint[ART_EFF_SUCCESS]);
		fprintf(printFile,"\nART%dCD4EffOffART_Fail\t%lf\t%lf", artNum, artInput.monthlyCD4MultiplierOffARTPreSetpoint[ART_EFF_FAILURE],artInput.monthlyCD4MultiplierOffARTPostSetpoint[ART_EFF_FAILURE]);

		fprintf(printFile,"\nART%dHVLChgProb\tSupp\t%lf\t%d", artNum, artInput.monthlyProbHVLChange[ART_EFF_SUCCESS], artInput.monthlyNumStrataHVLChange[ART_EFF_SUCCESS]);
		fprintf(printFile, "\nART%dHVLChgProb\tFail\t%lf\t%d", artNum, artInput.monthlyProbHVLChange[ART_EFF_FAILURE], artInput.monthlyNumStrataHVLChange[ART_EFF_FAILURE]);

		for (i = 0; i < ART_NUM_SUBREGIMENS; i++) {
			for (j = 0; j < ART_NUM_TOX_SEVERITY; j++) {
				for (k = 0; k < ART_NUM_TOX_PER_SEVERITY; k++) {
					fprintf(printFile,"\nART%dToxicity1.%d\t%s",artNum, i, artInput.toxicity[i][j][k].toxicityName.c_str());
					//these parameters are shared by all toxicities
					int qolDur = (int) artInput.toxicity[i][j][k].QOLDuration;
					int costDur = (int) artInput.toxicity[i][j][k].costDuration;
					fprintf(printFile, "\t%lf\t%lf\t%lf\t%lf\t%d\t%lf\t%d\t%d",
						artInput.toxicity[i][j][k].probToxicity,
						artInput.toxicity[i][j][k].timeToToxicityMean,
						artInput.toxicity[i][j][k].timeToToxicityStdDev,
						artInput.toxicity[i][j][k].QOLModifier,
						qolDur,
						artInput.toxicity[i][j][k].costAmount,
						costDur,
						artInput.toxicity[i][j][k].switchSubRegimenOnToxicity);
					//depending in the severity if the toxicity, there might be extra parameters
					if (j == ART_TOX_CHRONIC) {
						int deathDur = (int) artInput.toxicity[i][j][k].chronicDeathDuration;
						int tempInt = artInput.toxicity[i][j][k].switchARTRegimenOnToxicity;
						if(tempInt != NOT_APPL){
							tempInt++; 
						}
						fprintf(printFile, "\t%d\t%d\t%lf\t%d",
                            tempInt,
							artInput.toxicity[i][j][k].timeToChronicDeathImpact,
							artInput.toxicity[i][j][k].probDeathChronicToxicity,
							deathDur);
					}
					else if (j == ART_TOX_MAJOR) {
						fprintf(printFile, "\t%lf\t%lf",
							artInput.toxicity[i][j][k].probAcuteDeathMajorToxicity,
							artInput.toxicity[i][j][k].costAcuteDeathMajorToxicity);
					}
				}
			}
			fprintf(printFile,"\nART%dToxicity1.%d\tTimeToSwitch\t%d",artNum, i,artInput.monthsToSwitchSubRegimen[i]);
		}

		//print regimen specific heterogeneity Inputs
		fprintf(printFile,"\nART%dPropMthCostNonResponders\t%lf", artNum, artInput.propMthCostNonResponders);

		fprintf(printFile,"\nART%dProbRestartRegimen\t%lf\t%lf\t%lf", artNum, artInput.probRestartARTRegimenAfterFailure[RESP_TYPE_FULL], artInput.probRestartARTRegimenAfterFailure[RESP_TYPE_PARTIAL], artInput.probRestartARTRegimenAfterFailure[RESP_TYPE_NON]);

		fprintf(printFile, "\nART%dMaxResuppAttempts\t%d", artNum, artInput.maxRestartAttempts);
		fprintf(printFile, "\nART%dHetPropRespRegCoeff\t%lf\t%lf", artNum, artInput.propRespondARTRegimenLogitMean, artInput.propRespondARTRegimenLogitStdDev);
		fprintf(printFile, "\nART%dHetPropRespRegCoeffDistribution\t%d", artNum, artInput.propRespondARTRegimenLogitDistribution);
		fprintf(printFile, "\nART%dHetPropRespRegCoeffUseDuration\t%d", artNum, (int) artInput.propRespondARTRegimenUseDuration);
		fprintf(printFile, "\nART%dHetPropRespRegCoeffDuration\t%lf\t%lf", artNum, artInput.propRespondARTRegimenDurationMean, artInput.propRespondARTRegimenDurationStdDev);

		fprintf(printFile, "\nART%dHetOutcomes\tSupp\t%lf\t%lf\t%lf\t%lf\t%lf", artNum, artInput.responseTypeThresholds[HET_OUTCOME_SUPP][0],artInput.responseTypeThresholds[HET_OUTCOME_SUPP][1], artInput.responseTypeValues[HET_OUTCOME_SUPP][0], artInput.responseTypeValues[HET_OUTCOME_SUPP][1],artInput.responseTypeExponents[HET_OUTCOME_SUPP]);
		fprintf(printFile, "\nART%dHetOutcomes\tLateFail\t%lf\t%lf\t%lf\t%lf\t%lf", artNum,
		artInput.responseTypeThresholds[HET_OUTCOME_LATEFAIL][0],artInput.responseTypeThresholds[HET_OUTCOME_LATEFAIL][1], artInput.responseTypeValues[HET_OUTCOME_LATEFAIL][0], artInput.responseTypeValues[HET_OUTCOME_LATEFAIL][1],artInput.responseTypeExponents[HET_OUTCOME_LATEFAIL]);
		fprintf(printFile, "\nART%dHetOutcomes\tARTEffectOI\t%lf\t%lf", artNum, artInput.responseTypeThresholds[HET_OUTCOME_ARTEFFECT_OI][0],artInput.responseTypeThresholds[HET_OUTCOME_ARTEFFECT_OI][1]);
		fprintf(printFile, "\nART%dHetOutcomes\tARTEffectCHRMs\t%lf\t%lf", artNum, artInput.responseTypeThresholds[HET_OUTCOME_ARTEFFECT_CHRMS][0], artInput.responseTypeThresholds[HET_OUTCOME_ARTEFFECT_CHRMS][1]);
		fprintf(printFile, "\nART%dHetOutcomes\tARTEffectMort\t%lf\t%lf",artNum, artInput.responseTypeThresholds[HET_OUTCOME_ARTEFFECT_MORT][0],artInput.responseTypeThresholds[HET_OUTCOME_ARTEFFECT_MORT][1]);
		fprintf(printFile, "\nART%dHetOutcomes\tResist\t%lf\t%lf", artNum,artInput.responseTypeThresholds[HET_OUTCOME_RESIST][0],artInput.responseTypeThresholds[HET_OUTCOME_RESIST][1]);
		fprintf(printFile, "\nART%dHetOutcomes\tTox\t%lf\t%lf", artNum, artInput.responseTypeThresholds[HET_OUTCOME_TOX][0],artInput.responseTypeThresholds[HET_OUTCOME_TOX][1]);
		fprintf(printFile, "\nART%dHetOutcomes\tCost\t%lf\t%lf", artNum, artInput.responseTypeThresholds[HET_OUTCOME_COST][0],artInput.responseTypeThresholds[HET_OUTCOME_COST][1]);
		fprintf(printFile, "\nART%dHetOutcomes\tRestartAfterFail\t%lf\t%lf",artNum, artInput.responseTypeThresholds[HET_OUTCOME_RESTART][0],artInput.responseTypeThresholds[HET_OUTCOME_RESTART][1]);
		fprintf(printFile, "\nART%dHetOutcomes\tResuppression\t%lf\t%lf\t%lf\t%lf\t%lf",artNum, artInput.responseTypeThresholds[HET_OUTCOME_RESUPP][0],artInput.responseTypeThresholds[HET_OUTCOME_RESUPP][1], artInput.responseTypeValues[HET_OUTCOME_RESUPP][0], artInput.responseTypeValues[HET_OUTCOME_RESUPP][1],artInput.responseTypeExponents[HET_OUTCOME_RESUPP]);
        fprintf(printFile, "\nART%dARTEffectOnFail\t%d",artNum, (int) artInput.applyARTEffectOnFailed);
		
	}
} /* end printARTInputs */

/* printNatHistInputs prints data from the NatHist tab of the input sheet */
void SimContext::printNatHistInputs(FILE* printFile) {
	int i, j;

	for ( j = 0; j < HIST_EXT_NUM; ++j ) {
		if (j == HIST_EXT_MILD){
			continue;
		}
		else{
			fprintf(printFile, "\nHIVDthProb_noART\t%s", HIST_OI_CATS_STRS[j] );
			for ( i = CD4_NUM_STRATA - 1; i >= 0; --i )
				fprintf(printFile, "\t%lf", natHistInputs.HIVDeathProbOffART[j][i]);
		}
	}
	fprintf(printFile, "\nHIVDthProb_noART_Sevr_Duration");
	for ( i = CD4_NUM_STRATA - 1; i >= 0; --i )
		fprintf(printFile, "\t%lf", natHistInputs.severeOIHistEffectDuration[i]);
	for ( j = 0; j < HIST_EXT_NUM; ++j ) {
		if (j == HIST_EXT_MILD){
			continue;
		}
		else{
			fprintf(printFile, "\nHIVDthProb_onART_Mult\t%s", HIST_OI_CATS_STRS[j] );
			for ( i = CD4_NUM_STRATA - 1; i >= 0; --i )
				fprintf(printFile, "\t%lf", natHistInputs.HIVDeathProbOnARTMult[j][i]);
		}
	}

	fprintf(printFile, "\nGenRiskDthProb");
	for( i = 0; i<RISK_FACT_NUM; ++i)
		fprintf(printFile, "\t%lf", natHistInputs.probDeathGenericRisk[i]);

	for ( j = CD4_NUM_STRATA - 1; j >= 0; --j ) {
		fprintf(printFile, "\nOIProb_NoHist_noART\t%s", CD4_STRATA_STRS[j]);
		for ( i = 0; i < OI_NUM; ++i )
			fprintf(printFile, "\t%lf", natHistInputs.monthlyOIProbOffART[j][i][HIST_N]);
	}

	for ( j = CD4_NUM_STRATA - 1; j >= 0; --j ) {
		fprintf(printFile, "\nOIProb_Hist_noART\t%s", CD4_STRATA_STRS[j]);
		for ( i = 0; i < OI_NUM; ++i )
			fprintf(printFile, "\t%lf", natHistInputs.monthlyOIProbOffART[j][i][HIST_Y]);
	}

	for ( j = CD4_NUM_STRATA - 1; j >= 0; --j ) {
		fprintf(printFile, "\nOIProb_onART_Mult\t%s", CD4_STRATA_STRS[j]);
		for ( i = 0; i < OI_NUM; ++i )
			fprintf(printFile, "\t%lf", natHistInputs.monthlyOIProbOnARTMult[j][i]);
	}

	for ( j = CD4_NUM_STRATA - 1; j >= 0; --j ) {
		fprintf(printFile, "\nOIDthProb_NoHist_treated\t%s", CD4_STRATA_STRS[j]);
		for ( i = 0; i < OI_NUM; ++i )
			fprintf(printFile, "\t%lf", natHistInputs.probDeathFromOITreated[j][i][HIST_N]);
	}

	for ( j = CD4_NUM_STRATA - 1; j >= 0; --j ) {
		fprintf(printFile, "\nOIDthProb_Hist_treated\t%s", CD4_STRATA_STRS[j]);
		for ( i = 0; i < OI_NUM; ++i )
			fprintf(printFile, "\t%lf", natHistInputs.probDeathFromOITreated[j][i][HIST_Y]);
	}

	for ( j = CD4_NUM_STRATA - 1; j >= 0; --j ) {
		fprintf(printFile, "\nOIDthProb_NoHist_untreated\t%s", CD4_STRATA_STRS[j]);
		for ( i = 0; i < OI_NUM; ++i )
			fprintf(printFile, "\t%lf", natHistInputs.probDeathFromOIUntreated[j][i][HIST_N]);
	}

	for ( j = CD4_NUM_STRATA - 1; j >= 0; --j ) {
		fprintf(printFile, "\nOIDthProb_Hist_untreated\t%s", CD4_STRATA_STRS[j]);
		for ( i = 0; i < OI_NUM; ++i )
			fprintf(printFile, "\t%lf", natHistInputs.probDeathFromOIUntreated[j][i][HIST_Y]);
	}
	
	for ( j = CD4_NUM_STRATA - 1; j >= 0; --j ) {
		fprintf(printFile, "\nBslCD4Decl_Mean\t%s", CD4_STRATA_STRS[j]);
		for ( i = HVL_NUM_STRATA - 1; i >= HVL_VLO; --i )
			fprintf(printFile, "\t%lf", natHistInputs.monthlyCD4DeclineMean[j][i]);
		fprintf(printFile, "\nBslCD4Decl_SDev\t%s", CD4_STRATA_STRS[j]);
		for ( i = HVL_NUM_STRATA - 1; i >= HVL_VLO; --i )
			fprintf(printFile, "\t%lf", natHistInputs.monthlyCD4DeclineStdDev[j][i]);
	}

	fprintf(printFile, "\nBslCD4Decl_BtwSbjct\t%lf", natHistInputs.monthlyCD4DeclineBtwSubject);

	fprintf(printFile, "\nBackgroundDthProb_Male");
	for ( i = AGE_STARTING; i < AGE_YRS; ++i )
		fprintf(printFile, "\t%lf", natHistInputs.monthlyBackgroundDeathProb[GENDER_MALE][i]);
	fprintf(printFile, "\nBackgroundDthProb_Female");
	for ( i = AGE_STARTING; i < AGE_YRS; ++i )
		fprintf(printFile, "\t%lf", natHistInputs.monthlyBackgroundDeathProb[GENDER_FEMALE][i]);
	// read in the background mortality modifier type
	fprintf(printFile, "\nBackgroundMortModifierType") ;
	fprintf(printFile, "\t%d", natHistInputs.backgroundMortModifierType);
	// read in background mortality modifier
    fprintf(printFile, "\nBackgroundMortModifier") ;
    fprintf(printFile, "\t%lf", natHistInputs.backgroundMortModifier);
} /* end printNatHistInputs */

/* printCHRMsInputs prints data from the CHRMs tab of the input sheet */
void SimContext::printCHRMsInputs(FILE* printFile) {
	fprintf(printFile, "\nCHRMstrs");
	for(int i = 0; i < CHRM_NUM; ++i){
		fprintf( printFile, "\t%s", CHRM_STRS[i]);
	}

	fprintf(printFile, "\nShowCHRMOutput\t%d", (int) chrmsInputs.showCHRMsOutput);
	fprintf(printFile, "\nEnableOrphans\t%d", (int) chrmsInputs.enableOrphans);
	fprintf(printFile, "\nShowOrphansOutput\t%d", (int) chrmsInputs.showOrphansOutput);
	
	//CHRMs Age Bounds
	for (int i = 0; i < CHRM_NUM; i++) {
		fprintf(printFile, "\nCHRMAgeCat%s", CHRM_STRS[i]);
		for (int l = 0; l < CHRM_AGE_CAT_NUM-1; l++)
			fprintf(printFile, "\t%d", chrmsInputs.ageBounds[i][l]);
	}
	// CHRMs stage durations and std. deviations
	for (int i = 0; i < CHRM_TIME_PER_NUM-1; i++){
        for (int j = 0; j < CHRM_NUM; j++){
            fprintf(printFile, "\nDuration%dandSD%s", i, CHRM_STRS[j]);
            for (int k = 0; k < 2; k++){
                fprintf(printFile, "\t%lf", chrmsInputs.durationCHRMSstage[i][j][k]);
            }
        }
	}

    // Square root transformation settings
	fprintf(printFile, "\nCHRMDurationUseSqrtTrans\t%d", (int) chrmsInputs.enableCHRMSDurationSqrtTransform);
	for (int i = 0; i < CHRM_NUM; i++) {
		fprintf(printFile, "\nProbPrevCHRM_%s\tHIVneg", CHRM_STRS[i]);
		for (int k = 0; k < GENDER_NUM; k++) {
			for (int l = 0; l < CHRM_AGE_CAT_NUM; l++) {
				fprintf(printFile, "\t%lf", chrmsInputs.probPrevalentCHRMsHIVneg[i][k][l]);
			}
		}
		for (int j = CD4_NUM_STRATA - 1; j >= 0; j--) {
			fprintf(printFile, "\nProbPrevCHRM_%s\t%s", CHRM_STRS[i], CD4_STRATA_STRS[j]);
			for (int k = 0; k < GENDER_NUM; k++) {
				for (int l = 0; l < CHRM_AGE_CAT_NUM; l++) {
					fprintf(printFile, "\t%lf", chrmsInputs.probPrevalentCHRMs[i][j][k][l]);
				}
			}
		}
	}
	for (int i = 0; i < CHRM_NUM; i++) {
		fprintf(printFile, "\nPrevCHRMRiskLogit\t%s", CHRM_STRS[i]);
		for (int j = 0; j < RISK_FACT_NUM; j++) {
			fprintf(printFile, "\t%lf", &(chrmsInputs.probPrevalentCHRMsRiskFactorLogit[i][j]));
		}
	}
	for (int i = 0; i < CHRM_NUM; i++) {
		fprintf(printFile, "\nPrevCHRMNumMonths\t%s\t%lf\t%lf", CHRM_STRS[i], chrmsInputs.prevalentCHRMsMonthsSinceStartMean[i], chrmsInputs.prevalentCHRMsMonthsSinceStartStdDev[i]);
	}

	for (int i = 0; i < CHRM_NUM; i++) {
		fprintf(printFile, "\nPrevCHRMNumMonthsOrphans\t%s", CHRM_STRS[i]);
		for (int j = 0; j < CHRM_ORPHANS_AGE_CAT_NUM; j++)
			fprintf(printFile, "\t%d", chrmsInputs.prevalentCHRMsMonthsSinceStartOrphans[i][j]);
	}
	fprintf(printFile, "\nMinMthsSincePrevCHRMSOrphans\t%d", chrmsInputs.incidentCHRMsMonthsSincePreviousOrphans);
	for (int i = 0; i < CHRM_NUM; i++) {
		fprintf(printFile, "\nProbIncidCHRM_%s\tHIVneg", CHRM_STRS[i]);
		for (int k = 0; k < GENDER_NUM; k++) {
			for (int l = 0; l < CHRM_AGE_CAT_NUM; l++) {
				fprintf(printFile, "\t%lf", chrmsInputs.probIncidentCHRMsHIVneg[i][k][l]);
			}
		}
		for (int j = CD4_NUM_STRATA - 1; j >= 0; j--) {
			fprintf(printFile, "\nProbIncidCHRM_%s\t%s", CHRM_STRS[i], CD4_STRATA_STRS[j]);
			for (int k = 0; k < GENDER_NUM; k++) {
				for (int l = 0; l < CHRM_AGE_CAT_NUM; l++) {
					fprintf(printFile, "\t%lf", chrmsInputs.probIncidentCHRMs[i][j][k][l]);
				}
			}
		}
	}
	for (int i = 0; i < CHRM_NUM; i++) {
		fprintf(printFile, "\nIncidCHRMOnARTMult\t%s", CHRM_STRS[i]);
		for (int j = CD4_NUM_STRATA - 1; j >= 0; j--) {
			fprintf(printFile, "\t%lf", chrmsInputs.probIncidentCHRMsOnARTMult[i][j]);
		}
	}
	for (int i = 0; i < CHRM_NUM; i++) {
		fprintf(printFile, "\nIncidCHRMRiskLogit\t%s", CHRM_STRS[i]);
		for (int j = 0; j < RISK_FACT_NUM; j++) {
			fprintf(printFile, "\t%lf", chrmsInputs.probIncidentCHRMsRiskFactorLogit[i][j]);
		}
	}
	for (int i = 0; i < CHRM_NUM; i++) {
		fprintf(printFile, "\nIncidCHRMHistoryLogit\t%s", CHRM_STRS[i]);
		for (int j = 0; j < CHRM_NUM; j++) {
			fprintf(printFile, "\t%lf", chrmsInputs.probIncidentCHRMsPriorHistoryLogit[i][j]);
		}
	}

	for (int i = 0; i < CHRM_NUM; i++) {
		for (int j = 0; j < CHRM_TIME_PER_NUM; j++) {
			fprintf(printFile, "\nProbDeathCHRM_%s_T%d\tHIVneg", CHRM_STRS[i], j + 1);
			for (int l = 0; l < GENDER_NUM; l++) {
				for (int m = 0; m < CHRM_AGE_CAT_NUM; m++) {
					fprintf(printFile, "\t%lf", chrmsInputs.probDeathCHRMsHIVneg[i][j][l][m]);
				}
			}
			for (int k = CD4_NUM_STRATA - 1; k >= 0; k--) {
				fprintf(printFile, "\nProbDeathCHRM_%s_T%d\t%s", CHRM_STRS[i], j + 1, CD4_STRATA_STRS[k]);
				for (int l = 0; l < GENDER_NUM; l++) {
					for (int m = 0; m < CHRM_AGE_CAT_NUM; m++) {
						fprintf(printFile, "\t%lf", chrmsInputs.probDeathCHRMs[i][j][k][l][m]);
					}
				}
			}
		}
	}

	for (int i = 0; i < CHRM_NUM; i++) {
		for (int j = 0; j < CHRM_TIME_PER_NUM; j++) {
			fprintf(printFile, "\nCostCHRM_%s\tT%d", CHRM_STRS[i], j + 1);
			for (int k = 0; k < GENDER_NUM; k++) {
				for (int l = 0; l < CHRM_AGE_CAT_NUM; l++) {
					fprintf(printFile, "\t%lf", chrmsInputs.costCHRMs[i][j][k][l]);
				}
			}
		}
		fprintf(printFile, "\nCostDeathCHRM_%s\t%lf", CHRM_STRS[i], chrmsInputs.costDeathCHRMs[i]);
	}

	for (int i = 0; i < CHRM_NUM; i++) {
		for (int j = 0; j < CHRM_TIME_PER_NUM; j++) {
			fprintf(printFile, "\nQOLCHRM_%s\tT%d", CHRM_STRS[i], j + 1);
			for (int k = 0; k < GENDER_NUM; k++) {
				for (int l = 0; l < CHRM_AGE_CAT_NUM; l++) {
					fprintf(printFile, "\t%lf", chrmsInputs.QOLModCHRMs[i][j][k][l]);
				}
			}
		}	
		fprintf(printFile, "\nQOLModDeathCHRM_%s\t%lf", CHRM_STRS[i], chrmsInputs.QOLModDeathCHRMs[i]);
	}

	fprintf(printFile, "\nQOLModMultipleCHRMs");
	for (int i = 0; i < CHRM_NUM-1; i++) {
		fprintf(printFile, "\t%lf", chrmsInputs.QOLModMultipleCHRMs[i]);
	}	
} /* end printCHRMsInputs */

/* printCostInputs prints data from the Cost tab of the input sheet */
void SimContext::printCostInputs(FILE* printFile) {
	int i, j, k;

	fprintf(printFile, "\nCostAgeBounds\tEndYr");
	for (i = 0; i < COST_AGE_CAT_NUM - 1; ++i) {
		fprintf(printFile, "\t%d", costInputs.costAgeBounds[i]);
	}

	for (int t=1; t <= COST_AGE_CAT_NUM; t++){
		for ( i = 0; i < OI_NUM; ++i ) {
			fprintf(printFile,"\nAgeCat%dCostAcuteOI_noART_treated\t%s", t, OI_STRS[i] );
			for (j = 0; j < COST_NUM_TYPES; j++) {
				fprintf(printFile, "\t%lf", costInputs.acuteOICostTreated[t-1][ART_OFF_STATE][i][j]);
			}
		}
		for ( i = 0; i < OI_NUM; ++i ) {
			fprintf(printFile,"\nAgeCat%dCostAcuteOI_noART_untreated\t%s", t, OI_STRS[i]);
			for (j = 0; j < COST_NUM_TYPES; j++) {
				fprintf(printFile, "\t%lf", costInputs.acuteOICostUntreated[t-1][ART_OFF_STATE][i][j]);
			}
		}
		for ( i = 0; i < OI_NUM; ++i ) {
			fprintf(printFile,"\nAgeCat%dCostAcuteOI_onART_treated\t%s", t, OI_STRS[i]);
			for (j = 0; j < COST_NUM_TYPES; j++) {
				fprintf(printFile, "\t%lf", costInputs.acuteOICostTreated[t-1][ART_ON_STATE][i][j]);
			}
		}
		for ( i = 0; i < OI_NUM; ++i ) {
			fprintf(printFile,"\nAgeCat%dCostAcuteOI_onART_untreated\t%s", t, OI_STRS[i]);
			for (j = 0; j < COST_NUM_TYPES; j++) {
				fprintf(printFile, "\t%lf", costInputs.acuteOICostUntreated[t-1][ART_ON_STATE][i][j]);
			}
		}
		//CD4 / HVL test costs
		fprintf(printFile,"\nAgeCat%dCostCD4Test", t);
		for (i = 0; i < COST_NUM_TYPES; i++) {
			fprintf(printFile, "\t%lf", costInputs.CD4TestCost[t-1][i]);
		}
		fprintf(printFile,"\nAgeCat%dCostHVLTest", t);
		for (i = 0; i < COST_NUM_TYPES; i++) {
			fprintf(printFile, "\t%lf", costInputs.HVLTestCost[t-1][i]);
		}

		for ( i = 0; i < DTH_NUM_CAUSES_BASIC; ++i ) {
			fprintf(printFile,"\nAgeCat%dCostDth_noART_treated\t%s", t, DTH_CAUSES_STRS[i]);
			for (j = 0; j < COST_NUM_TYPES; j++) {
				fprintf(printFile, "\t%lf", costInputs.deathCostTreated[t-1][ART_OFF_STATE][i][j]);
			}
		}
		for ( i = 0; i < DTH_NUM_CAUSES_BASIC; ++i ) {
			fprintf(printFile,"\nAgeCat%dCostDth_noART_untreated\t%s", t, DTH_CAUSES_STRS[i]);
			for (j = 0; j < COST_NUM_TYPES; j++) {
				fprintf(printFile, "\t%lf", costInputs.deathCostUntreated[t-1][ART_OFF_STATE][i][j]);
			}
		}
		for ( i = 0; i < DTH_NUM_CAUSES_BASIC; ++i ) {
			fprintf(printFile,"\nAgeCat%dCostDth_onART_treated\t%s", t, DTH_CAUSES_STRS[i]);
			for (j = 0; j < COST_NUM_TYPES; j++) {
				fprintf(printFile, "\t%lf", costInputs.deathCostTreated[t-1][ART_ON_STATE][i][j]);
			}
		}
		for ( i = 0; i < DTH_NUM_CAUSES_BASIC; ++i ) {
			fprintf(printFile,"\nAgeCat%dCostDth_onART_untreated\t%s", t, DTH_CAUSES_STRS[i]);
			for (j = 0; j < COST_NUM_TYPES; j++) {
				fprintf(printFile, "\t%lf", costInputs.deathCostUntreated[t-1][ART_ON_STATE][i][j]);
			}
		}
	}
	
	fprintf(printFile, "\nCostGenMed_dmed");
	for (i = 0; i < GENDER_NUM; i++) {
		for (j = 0; j < COST_AGE_CAT_NUM; j++) {
			fprintf(printFile, "\t%lf", costInputs.generalMedicineCost[i][j][COST_DIR_MED]);
		}
	}
	fprintf(printFile, "\nCostGenMed_nmed");
	for (i = 0; i < GENDER_NUM; i++) {
		for (j = 0; j < COST_AGE_CAT_NUM; j++) {
			fprintf(printFile, "\t%lf", costInputs.generalMedicineCost[i][j][COST_DIR_NONMED]);
		}
	}
	fprintf(printFile, "\nCostGenMed_time");
	for (i = 0; i < GENDER_NUM; i++) {
		for (j = 0; j < COST_AGE_CAT_NUM; j++) {
			fprintf(printFile, "\t%lf", costInputs.generalMedicineCost[i][j][COST_TIME]);
		}
	}
	fprintf(printFile, "\nCostGenMed_indr");
	for (i = 0; i < GENDER_NUM; i++) {
		for (j = 0; j < COST_AGE_CAT_NUM; j++) {
			fprintf(printFile, "\t%lf", costInputs.generalMedicineCost[i][j][COST_INDIR]);
		}
	}

	for (i = CD4_NUM_STRATA - 1; i >= 0; i--) {
		fprintf(printFile, "\nCostRoutine_HIVpos_noART_dmed\t%s", CD4_STRATA_STRS[i]);
		for (j = 0; j < GENDER_NUM; j++) {
			for (k = 0; k < COST_AGE_CAT_NUM; k++) {
				fprintf(printFile, "\t%lf", costInputs.routineCareCostHIVPositive[ART_OFF_STATE][i][j][k][COST_DIR_MED]);
			}
		}
		fprintf(printFile, "\nCostRoutine_HIVpos_noART_nmed\t%s", CD4_STRATA_STRS[i]);
		for (j = 0; j < GENDER_NUM; j++) {
			for (k = 0; k < COST_AGE_CAT_NUM; k++) {
				fprintf(printFile, "\t%lf", costInputs.routineCareCostHIVPositive[ART_OFF_STATE][i][j][k][COST_DIR_NONMED]);
			}
		}
		fprintf(printFile, "\nCostRoutine_HIVpos_noART_time\t%s", CD4_STRATA_STRS[i]);
		for (j = 0; j < GENDER_NUM; j++) {
			for (k = 0; k < COST_AGE_CAT_NUM; k++) {
				fprintf(printFile, "\t%lf", costInputs.routineCareCostHIVPositive[ART_OFF_STATE][i][j][k][COST_TIME]);
			}
		}
		fprintf(printFile, "\nCostRoutine_HIVpos_noART_indr\t%s", CD4_STRATA_STRS[i]);
		for (j = 0; j < GENDER_NUM; j++) {
			for (k = 0; k < COST_AGE_CAT_NUM; k++) {
				fprintf(printFile, "\t%lf", costInputs.routineCareCostHIVPositive[ART_OFF_STATE][i][j][k][COST_INDIR]);
			}
		}
	}
	for (i = CD4_NUM_STRATA - 1; i >= 0; i--) {
		fprintf(printFile, "\nCostRoutine_HIVpos_onART_dmed\t%s", CD4_STRATA_STRS[i]);
		for (j = 0; j < GENDER_NUM; j++) {
			for (k = 0; k < COST_AGE_CAT_NUM; k++) {
				fprintf(printFile, "\t%lf", costInputs.routineCareCostHIVPositive[ART_ON_STATE][i][j][k][COST_DIR_MED]);
			}
		}
		fprintf(printFile, "\nCostRoutine_HIVpos_onART_nmed\t%s", CD4_STRATA_STRS[i]);
		for (j = 0; j < GENDER_NUM; j++) {
			for (k = 0; k < COST_AGE_CAT_NUM; k++) {
				fprintf(printFile, "\t%lf", costInputs.routineCareCostHIVPositive[ART_ON_STATE][i][j][k][COST_DIR_NONMED]);
			}
		}
		fprintf(printFile, "\nCostRoutine_HIVpos_onART_time\t%s", CD4_STRATA_STRS[i]);
		for (j = 0; j < GENDER_NUM; j++) {
			for (k = 0; k < COST_AGE_CAT_NUM; k++) {
				fprintf(printFile, "\t%lf", costInputs.routineCareCostHIVPositive[ART_ON_STATE][i][j][k][COST_TIME]);
			}
		}
		fprintf(printFile, "\nCostRoutine_HIVpos_onART_indr\t%s", CD4_STRATA_STRS[i]);
		for (j = 0; j < GENDER_NUM; j++) {
			for (k = 0; k < COST_AGE_CAT_NUM; k++) {
				fprintf(printFile, "\t%lf", costInputs.routineCareCostHIVPositive[ART_ON_STATE][i][j][k][COST_INDIR]);
			}
		}
	}

	//Routine care costs hiv neg and undetected pos
	fprintf(printFile, "\nCostNeg_dmed");
	for (i = 0; i < GENDER_NUM; i++) {
		for (j = 0; j < COST_AGE_CAT_NUM; j++) {
			fprintf(printFile, "\t%lf", costInputs.routineCareCostHIVNegative[i][j][COST_DIR_MED]);
		}
	}
	fprintf(printFile, "\nCostNeg_nmed");
	for (i = 0; i < GENDER_NUM; i++) {
		for (j = 0; j < COST_AGE_CAT_NUM; j++) {
			fprintf(printFile, "\t%lf", costInputs.routineCareCostHIVNegative[i][j][COST_DIR_NONMED]);
		}
	}
	fprintf(printFile, "\nCostNeg_time");
	for (i = 0; i < GENDER_NUM; i++) {
		for (j = 0; j < COST_AGE_CAT_NUM; j++) {
			fprintf(printFile, "\t%lf", costInputs.routineCareCostHIVNegative[i][j][COST_TIME]);
		}
	}
	fprintf(printFile, "\nCostNeg_indr");
	for (i = 0; i < GENDER_NUM; i++) {
		for (j = 0; j < COST_AGE_CAT_NUM; j++) {
			fprintf(printFile, "\t%lf", costInputs.routineCareCostHIVNegative[i][j][COST_INDIR]);
		}
	}
	fprintf(printFile, "\nCostNegStopAge\t%d", costInputs.routineCareCostHIVNegativeStopAge);

	fprintf(printFile, "\nCostUndet_dmed");
	for (i = 0; i < GENDER_NUM; i++) {
		for (j = 0; j < COST_AGE_CAT_NUM; j++) {
			fprintf(printFile, "\t%lf", costInputs.routineCareCostHIVPositiveUndetected[i][j][COST_DIR_MED]);
		}
	}
	fprintf(printFile, "\nCostUndet_nmed");
	for (i = 0; i < GENDER_NUM; i++) {
		for (j = 0; j < COST_AGE_CAT_NUM; j++) {
			fprintf(printFile, "\t%lf", costInputs.routineCareCostHIVPositiveUndetected[i][j][COST_DIR_NONMED]);
		}
	}
	fprintf(printFile, "\nCostUndet_time");
	for (i = 0; i < GENDER_NUM; i++) {
		for (j = 0; j < COST_AGE_CAT_NUM; j++) {
			fprintf(printFile, "\t%lf", costInputs.routineCareCostHIVPositiveUndetected[i][j][COST_TIME]);
		}
	}
	fprintf(printFile, "\nCostUndet_indr");
	for (i = 0; i < GENDER_NUM; i++) {
		for (j = 0; j < COST_AGE_CAT_NUM; j++) {
			fprintf(printFile, "\t%lf", costInputs.routineCareCostHIVPositiveUndetected[i][j][COST_INDIR]);
		}
	}
	fprintf(printFile, "\nCostUndetStopAge\t%d", costInputs.routineCareCostHIVPositiveUndetectedStopAge);
	for (int t=1; t <= COST_AGE_CAT_NUM; t++){
		for ( i = 0; i < GENDER_NUM; ++i) {
			for ( j = CD4_NUM_STRATA - 1; j >= 0; j-- ) {
				fprintf(printFile,"\nAgeCat%dCostVisit_%s_routine\t%s", t, GENDER_STRS[i], CD4_STRATA_STRS[j]);
				for (k = 0; k < COST_NUM_TYPES; k++) {
					fprintf(printFile, "\t%lf", costInputs.clinicVisitCostRoutine[t-1][i][j][k]);
				}
			}
		}
	}	
} /* end printCostInputs */

/* printTBInputs prints data from the TB tab of the input sheet */
void SimContext::printTBInputs(FILE* printFile) {
	int i, j, k;

	fprintf(printFile, "\nEnableTB\t%d", (int) tbInputs.enableTB);
	fprintf(printFile, "\nTBClinicIntegrated\t%d", (int) tbInputs.isIntegrated);

	fprintf(printFile, "\nProbTB_Entry\tHIV_Neg");
	for (j = 0; j < TB_NUM_STATES; j++)
		fprintf(printFile, "\t%lf", tbInputs.distributionTBStateAtEntryHIVNeg[j]);

	for (i = CD4_NUM_STRATA - 1; i >= 0; --i) {
		fprintf(printFile, "\nProbTB_Entry\t%s", CD4_STRATA_STRS[i]);
		for (j = 0; j < TB_NUM_STATES; j++)
			fprintf(printFile, "\t%lf", tbInputs.distributionTBStateAtEntryHIVPos[i][j]);
	}

	fprintf(printFile, "\nDistTB_Entry_Strain");
	for (i = 0; i < TB_NUM_STRAINS; ++i)
		fprintf(printFile, "\t%lf", tbInputs.distributionTBStrainAtEntry[i]);

	fprintf(printFile, "\nMthsSinceInitTBTreatStop_Entry\t%lf\t%lf",  tbInputs.monthsSinceInitTreatStopMean, tbInputs.monthsSinceInitTreatStopStdDev);

	fprintf(printFile, "\nProbSputum_Entry\tHIV_Neg");
	for (j = 0; j < TB_NUM_STATES; j++)
		fprintf(printFile, "\t%lf", tbInputs.distributionTBTrackerAtEntryHIVNeg[TB_TRACKER_SPUTUM_HI][j]);

	for (i = CD4_NUM_STRATA - 1; i >= 0; --i) {
		fprintf(printFile, "\nProbSputum_Entry\t%s", CD4_STRATA_STRS[i] );
		for (j = 0; j < TB_NUM_STATES; j++)
			fprintf(printFile, "\t%lf", tbInputs.distributionTBTrackerAtEntryHIVPos[i][TB_TRACKER_SPUTUM_HI][j]);
	}

	fprintf(printFile, "\nProbImmune_Entry\tHIV_Neg");
	for (j = 0; j < TB_NUM_STATES; j++)
		fprintf(printFile, "\t%lf", tbInputs.distributionTBTrackerAtEntryHIVNeg[TB_TRACKER_IMMUNE_REACTIVE][j]);

	for (i = CD4_NUM_STRATA - 1; i >= 0; --i) {
		fprintf(printFile, "\nProbImmune_Entry\t%s", CD4_STRATA_STRS[i]);
		for (j = 0; j < TB_NUM_STATES; j++)
			fprintf(printFile, "\t%lf", tbInputs.distributionTBTrackerAtEntryHIVPos[i][TB_TRACKER_IMMUNE_REACTIVE][j]);
	}

	fprintf(printFile, "\nProbSymptoms_Entry\tHIV_Neg");
	for (j = 0; j < TB_NUM_STATES; j++)
		fprintf(printFile, "\t%lf", tbInputs.distributionTBTrackerAtEntryHIVNeg[TB_TRACKER_SYMPTOMS][j]);

	for (i = CD4_NUM_STRATA - 1; i >= 0; --i) {
		fprintf(printFile, "\nProbSymptoms_Entry\t%s", CD4_STRATA_STRS[i]);
		for (j = 0; j < TB_NUM_STATES; j++)
			fprintf(printFile, "\t%lf", tbInputs.distributionTBTrackerAtEntryHIVPos[i][TB_TRACKER_SYMPTOMS][j]);
	}

	// nat hist
	//Prob infection or reinfection
	fprintf(printFile, "\nProbMthTBIncid\tHIV_Neg");
	for (j = 0; j < TB_INFECT_NUM_AGE_CAT; j++)
		fprintf(printFile, "\t%lf", tbInputs.probInfectionHIVNeg[j]);
	for (i = CD4_NUM_STRATA - 1; i >= 0; --i) {
		fprintf(printFile, "\nProbMthTBIncid\t%s", CD4_STRATA_STRS[i]);
		for (j = 0; j < TB_INFECT_NUM_AGE_CAT; j++)
			fprintf(printFile, "\t%lf", tbInputs.probInfectionHIVPos[i][j]);
	}

	fprintf(printFile, "\nTBInfectionMultiplier");
	for (j = 0; j < TB_NUM_STATES; j++)
		fprintf(printFile, "\t%lf", tbInputs.infectionMultiplier[j]);

	//prob immune reactive on infection
	fprintf(printFile, "\nProbImmune_Infection");
	fprintf(printFile, "\t%lf", tbInputs.probImmuneReactiveOnInfectionHIVNeg);
	for (i = CD4_NUM_STRATA - 1; i >= 0; --i) {
		fprintf(printFile, "\t%lf", tbInputs.probImmuneReactiveOnInfectionHIVPos[i]);
	}

	//Nat Hist Activation
	fprintf(printFile, "\nTBActivationMthThreshold");
	fprintf(printFile, "\t%d", tbInputs.probActivateMthThreshold);

	fprintf(printFile, "\nTBActivationProbActivate1\t%lf", tbInputs.probActivateHIVNeg[0]);
	for (i = CD4_NUM_STRATA - 1; i >= 0; --i) {
		fprintf(printFile, "\t%lf", tbInputs.probActivateHIVPos[0][i]);
	}

	fprintf(printFile, "\nTBActivationProbActivate2\t%lf", tbInputs.probActivateHIVNeg[1]);
	for (i = CD4_NUM_STRATA - 1; i >= 0; --i) {
		fprintf(printFile, "\t%lf", tbInputs.probActivateHIVPos[1][i]);
	}

	fprintf(printFile, "\nTBActivationPropPulm\t%lf", tbInputs.probPulmonaryOnActivationHIVNeg);
	for (i = CD4_NUM_STRATA - 1; i >= 0; --i) {
		fprintf(printFile, "\t%lf", tbInputs.probPulmonaryOnActivationHIVPos[i]);
	}

	fprintf(printFile, "\nProbSputumHiOnActivation\t%lf", tbInputs.probSputumHiOnActivationPulmHIVNeg);
	for (i = CD4_NUM_STRATA - 1; i >= 0; --i) {
		fprintf(printFile, "\t%lf", tbInputs.probSputumHiOnActivationPulmHIVPos[i]);
	}

	//Nat Hist Relapse
	fprintf(printFile, "\nTBIncidenceRelapse\t%lf\t%lf\t%d\t%d", tbInputs.probRelapseTtoARateMultiplier, tbInputs.probRelapseTtoAExponent, tbInputs.probRelapseTtoAThreshold, tbInputs.probRelapseEffHorizon);

	fprintf(printFile, "\nTBRelapseFCD4");
	for (i = CD4_NUM_STRATA - 1; i >= 0; --i) {
		fprintf(printFile, "\t%lf", tbInputs.probRelapseTtoAFCD4[i]);
	}
	fprintf(printFile, "\nTBTreatDefaultRelapseMult\t%lf", tbInputs.relapseRateMultTBTreatDefault);

	fprintf(printFile, "\nTBRelapsePropPulm\t%lf", tbInputs.probPulmonaryOnRelapseHIVNeg);
	for (i = CD4_NUM_STRATA - 1; i >= 0; --i) {
		fprintf(printFile, "\t%lf", tbInputs.probPulmonaryOnRelapseHIVPos[i]);
	}

	fprintf(printFile, "\nProbSputumHiOnRelapse\t%lf", tbInputs.probSputumHiOnRelapsePulmHIVNeg);
	for (i = CD4_NUM_STRATA - 1; i >= 0; --i) {
		fprintf(printFile, "\t%lf", tbInputs.probSputumHiOnRelapsePulmHIVPos[i]);
	}

	fprintf(printFile, "\nTBRelapseMthUnfavorableOutcome\t%d", tbInputs.monthRelapseUnfavorableOutcome);

	fprintf(printFile, "\nTBSymptomsIncidence\tHIV_Neg");
	for (j = 0; j < TB_NUM_STATES; j++)
		fprintf(printFile, "\t%lf", tbInputs.probTBSymptomsMonthHIVNeg[j]);

	for (i = CD4_NUM_STRATA - 1; i >= 0; --i) {
		fprintf(printFile, "\nTBSymptomsIncidence\t%s", CD4_STRATA_STRS[i]);
		for (j = 0; j < TB_NUM_STATES; j++)
			fprintf(printFile, "\t%lf", tbInputs.probTBSymptomsMonthHIVPos[i][j]);
	}

	fprintf(printFile, "\nActiveTBMortality\tHIV_Neg\t%lf\t%lf", tbInputs.probDeathActivePulmHIVNeg, tbInputs.probDeathActiveExtraPulmHIVNeg);

	for (i = CD4_NUM_STRATA - 1; i >= 0; --i) {
		fprintf(printFile, "\nActiveTBMortality\t%s\t%lf\t%lf", CD4_STRATA_STRS[i], tbInputs.probDeathActivePulmHIVPos[i], tbInputs.probDeathActiveExtraPulmHIVPos[i]);
	}

	fprintf(printFile, "\nActiveTBMortMultTx\t%lf\t%lf", tbInputs.mortMultTreatmentSuccess, tbInputs.mortMultTreatmentFailure);
	
	fprintf(printFile, "\nNatHistMultType\t%d", (int) tbInputs.natHistMultType);
	fprintf(printFile, "\nNatHistMultTimeBounds\t%d\t%d", tbInputs.natHistMultTimeBounds[0], tbInputs.natHistMultTimeBounds[1]);

	fprintf(printFile, "\nNatHistMultTime\t%lf\t%lf\t%lf", tbInputs.natHistMultTime[0], tbInputs.natHistMultTime[1], tbInputs.natHistMultTime[2]);
	
	// self cure inputs
	fprintf(printFile, "\nTBSelfCureEnable\t%d",(int) tbInputs.enableSelfCure);
	fprintf(printFile, "\nTBMonthOfSelfCure\t%d", tbInputs.selfCureTime);

	// prophylaxis policy for TB
	fprintf(printFile, "\nTBProphOrder");
	for(i = 0; i < TB_NUM_PROPHS; i++)
		fprintf(printFile, "\t%d", tbInputs.prophOrder[i]);

	fprintf(printFile, "\nTBProphDuration");
	for(i = 0; i < TB_NUM_PROPHS; i++)
		fprintf(printFile, "\t%d", tbInputs.prophDuration[i]);
	fprintf(printFile, "\nTBProphMaxRestarts");
	for(i = 0; i < TB_NUM_PROPHS; i++)
		fprintf(printFile, "\t%d", tbInputs.maxRestarts[i]);

	fprintf(printFile, "\nTBProphStartKnownPos\t%d", (int) tbInputs.startProphUseOrEvaluationKnownPos);
	fprintf(printFile, "\t%d", (int) tbInputs.startProphAllKnownPos);
	
	fprintf(printFile, "\t%lf\t%lf\t%d\t%d\t%d\t%d", tbInputs.startProphObservedCD4Bounds[UPPER_BOUND],tbInputs.startProphObservedCD4Bounds[LOWER_BOUND], tbInputs.startProphARTStatusKnownPos, tbInputs.startProphHistTBDiagKnownPos, tbInputs.startProphHistTreatmentKnownPos, tbInputs.startProphImmuneReactiveKnownPos);

	fprintf(printFile, "\nTBProphStartNotKnownPos");
	fprintf(printFile, "\t%d", (int) tbInputs.startProphUseOrEvaluationNotKnownPos);
	fprintf(printFile, "\t%d", (int) tbInputs.startProphAllNotKnownPos);
	
	fprintf(printFile, "\t%d\t%d\t%d", tbInputs.startProphHistTBDiagNotKnownPos, tbInputs.startProphHistTreatmentNotKnownPos, tbInputs.startProphImmuneReactiveNotKnownPos);

	fprintf(printFile, "\nTBProphStartPropToReceiveUponQual\t%lf\t%lf\t%lf", tbInputs.probReceiveProphNotKnownPos, tbInputs.probReceiveProphKnownPosOffART, tbInputs.probReceiveProphOnART);
	fprintf(printFile, "\nTBProphStartLagToStart\t%lf\t%lf", tbInputs.monthsLagToStartProphMean, tbInputs.monthsLagToStartProphStdDev);
	fprintf(printFile, "\nTBProphStopMthDropoutProb\t%lf", tbInputs.probDropoffProph);

	fprintf(printFile, "\nTBProphStopKnownPos\t%d\t%lf\t%lf\t%d\t%d\t%d", (int) tbInputs.stopProphUseOrEvaluationKnownPos, tbInputs.stopProphObservedCD4Bounds[UPPER_BOUND],tbInputs.stopProphObservedCD4Bounds[LOWER_BOUND], tbInputs.stopProphNumMonthsKnownPos, (int) tbInputs.stopProphAfterTBDiagKnownPos, (int) tbInputs.stopProphMajorToxKnownPos);

	fprintf(printFile, "\nTBProphStopNotKnownPos\t%d\t%d\t%d\t%d", (int) tbInputs.stopProphUseOrEvaluationNotKnownPos, tbInputs.stopProphNumMonthsNotKnownPos, (int) tbInputs.stopProphAfterTBDiagNotKnownPos, (int) tbInputs.stopProphMajorToxNotKnownPos) ;
	fprintf(printFile, "\nTBProphMoveToNextAfterTox\t%d", (int) tbInputs.moveToNextProphAfterTox);

	//prophylaxis efficacy and cost for TB
	for (int prophNum = 0; prophNum < TB_NUM_PROPHS; ++prophNum) {
		TBInputs::TBProph tbProph = tbInputs.tbProphInputs[prophNum];

		fprintf(printFile,"\nOnTBProph%dEffInfect\t%lf", prophNum, tbProph.efficacyInfectionHIVNeg[0]);

		for (j = CD4_NUM_STRATA - 1; j >= 0; --j){
			fprintf(printFile, "\t%lf", tbProph.efficacyInfectionHIVPos[j][0]);
		}
		fprintf(printFile,"\nPostTBProph%dEffInfect\t%lf", prophNum, tbProph.efficacyInfectionHIVNeg[1]);

		for (j = CD4_NUM_STRATA - 1; j >= 0; --j){
			fprintf(printFile, "\t%lf", tbProph.efficacyInfectionHIVPos[j][1]);
		}
		fprintf(printFile, "\t%d\t%d", tbProph.monthsOfEfficacyInfection, tbProph.decayPeriodInfection);

		fprintf(printFile,"\nOnTBProph%dEffActivate\tDS", prophNum);
		fprintf(printFile, "\t%lf", tbProph.efficacyActivationHIVNeg[TB_STRAIN_DS][0]);
		for (j = CD4_NUM_STRATA - 1; j >= 0; --j)
			fprintf(printFile, "\t%lf", tbProph.efficacyActivationHIVPos[TB_STRAIN_DS][j][0]);

		fprintf(printFile,"\nOnTBProph%dEffActivate\tMDR\t%lf", prophNum, tbProph.efficacyActivationHIVNeg[TB_STRAIN_MDR][0]);
		for (j = CD4_NUM_STRATA - 1; j >= 0; --j)
			fprintf(printFile, "\t%lf", tbProph.efficacyActivationHIVPos[TB_STRAIN_MDR][j][0]);

		fprintf(printFile,"\nOnTBProph%dEffActivate\tXDR\t%lf", prophNum, tbProph.efficacyActivationHIVNeg[TB_STRAIN_XDR][0]);
		for (j = CD4_NUM_STRATA - 1; j >= 0; --j)
			fprintf(printFile, "\t%lf", tbProph.efficacyActivationHIVPos[TB_STRAIN_XDR][j][0]);

		fprintf(printFile,"\nPostTBProph%dEffActivate\tDS\t%lf", prophNum, tbProph.efficacyActivationHIVNeg[TB_STRAIN_DS][1]);
		for (j = CD4_NUM_STRATA - 1; j >= 0; --j)
			fprintf(printFile, "\t%lf", tbProph.efficacyActivationHIVPos[TB_STRAIN_DS][j][1]);
		fprintf(printFile, "\t%d\t%d", tbProph.monthsOfEfficacyActivation[TB_STRAIN_DS], tbProph.decayPeriodActivation[TB_STRAIN_DS]);

		fprintf(printFile,"\nPostTBProph%dEffActivate\tMDR\t%lf", prophNum, tbProph.efficacyActivationHIVNeg[TB_STRAIN_MDR][1]);
		for (j = CD4_NUM_STRATA - 1; j >= 0; --j)
			fprintf(printFile, "\t%lf", tbProph.efficacyActivationHIVPos[TB_STRAIN_MDR][j][1]);
		fprintf(printFile, "\t%d\t%d", tbProph.monthsOfEfficacyActivation[TB_STRAIN_MDR], tbProph.decayPeriodActivation[TB_STRAIN_MDR]);

		fprintf(printFile,"\nPostTBProph%dEffActivate\tXDR\t%lf", prophNum, tbProph.efficacyActivationHIVNeg[TB_STRAIN_XDR][1]);
		for (j = CD4_NUM_STRATA - 1; j >= 0; --j)
			fprintf(printFile, "\t%lf", tbProph.efficacyActivationHIVPos[TB_STRAIN_XDR][j][1]);
		fprintf(printFile, "\t%d\t%d", tbProph.monthsOfEfficacyActivation[TB_STRAIN_XDR], tbProph.decayPeriodActivation[TB_STRAIN_XDR]);
		
		fprintf(printFile,"\nOnTBProph%dEffReinfect\tDS\t%lf", prophNum, tbProph.efficacyReinfectionHIVNeg[TB_STRAIN_DS][0]);
		for (j = CD4_NUM_STRATA - 1; j >= 0; --j)
			fprintf(printFile, "\t%lf", tbProph.efficacyReinfectionHIVPos[TB_STRAIN_DS][j][0]);
		
		fprintf(printFile,"\nOnTBProph%dEffReinfect\tMDR\t%lf", prophNum, tbProph.efficacyReinfectionHIVNeg[TB_STRAIN_MDR][0]);
		for (j = CD4_NUM_STRATA - 1; j >= 0; --j)
			fprintf(printFile, "\t%lf", tbProph.efficacyReinfectionHIVPos[TB_STRAIN_MDR][j][0]);
		
		fprintf(printFile,"\nOnTBProph%dEffReinfect\tXDR\t%lf", prophNum, tbProph.efficacyReinfectionHIVNeg[TB_STRAIN_XDR][0]);
		for (j = CD4_NUM_STRATA - 1; j >= 0; --j)
			fprintf(printFile, "\t%lf", tbProph.efficacyReinfectionHIVPos[TB_STRAIN_XDR][j][0]);
		
		fprintf(printFile,"\nPostTBProph%dEffReinfect\tDS\t%lf", prophNum, tbProph.efficacyReinfectionHIVNeg[TB_STRAIN_DS][1]);
		for (j = CD4_NUM_STRATA - 1; j >= 0; --j)
			fprintf(printFile, "\t%lf", tbProph.efficacyReinfectionHIVPos[TB_STRAIN_DS][j][1]);
		fprintf(printFile, "\t%d\t%d", tbProph.monthsOfEfficacyReinfection[TB_STRAIN_DS], tbProph.decayPeriodReinfection[TB_STRAIN_DS]);

		fprintf(printFile,"\nPostTBProph%dEffReinfect\tMDR\t%lf", prophNum, tbProph.efficacyReinfectionHIVNeg[TB_STRAIN_MDR][1]);
		for (j = CD4_NUM_STRATA - 1; j >= 0; --j)
			fprintf(printFile, "\t%lf", tbProph.efficacyReinfectionHIVPos[TB_STRAIN_MDR][j][1]);
		fprintf(printFile, "\t%d\t%d", tbProph.monthsOfEfficacyReinfection[TB_STRAIN_MDR], tbProph.decayPeriodReinfection[TB_STRAIN_MDR]);

		fprintf(printFile,"\nPostTBProph%dEffReinfect\tXDR\t%lf", prophNum, tbProph.efficacyReinfectionHIVNeg[TB_STRAIN_XDR][1]);
		for (j = CD4_NUM_STRATA - 1; j >= 0; --j)
			fprintf(printFile, "\t%lf", tbProph.efficacyReinfectionHIVPos[TB_STRAIN_XDR][j][1]);
		fprintf(printFile, "\t%d\t%d", tbProph.monthsOfEfficacyReinfection[TB_STRAIN_XDR], tbProph.decayPeriodReinfection[TB_STRAIN_XDR]);

		fprintf(printFile,"\nTBProph%dCostQOL\t%lf\t%lf\t%lf\t%lf\t%lf", prophNum, tbProph.costMonthly,tbProph.costMinorToxicity,tbProph.QOLModifierMinorToxicity,tbProph.costMajorToxicity,tbProph.QOLModifierMajorToxicity);

		fprintf(printFile,"\nTBProph%dToxicity\tMinor\t%lf\t%lf\t%lf", prophNum, tbProph.probMinorToxicityHIVNeg, tbProph.probMinorToxicityOffART, tbProph.probMinorToxicityOnART);
		
		fprintf(printFile,"\nTBProph%dToxicity\tMajor\t%lf\t%lf\t%lf\t%lf", prophNum, tbProph.probMajorToxicityHIVNeg, tbProph.probMajorToxicityOffART, tbProph.probMajorToxicityOnART,tbProph.probDeathMajorToxicity);

		fprintf(printFile,"\nTBProph%dProbResist\t%lf", prophNum, tbProph.probResistanceInActiveStates);
	}

	//TB LTFU
	fprintf(printFile, "\nUseTBLTFU\t%d", (int) tbInputs.useTBLTFU);
	fprintf(printFile, "\nMthsToLongTermEffects\t%d", tbInputs.monthsToLongTermEffectsLTFU);

	fprintf(printFile, "\nTBMaxMthsLTFU\t%d", tbInputs.maxMonthsLTFU);

	fprintf(printFile, "\nTBProbLTFU_Stage1");
	for (j = 0; j < TB_NUM_STATES; j++)
		fprintf(printFile, "\t%lf", tbInputs.probLTFU[0][j]);
	fprintf(printFile, "\nTBProbLTFU_Stage2");
	for (j = 0; j < TB_NUM_STATES; j++)
		fprintf(printFile, "\t%lf", tbInputs.probLTFU[1][j]);

	fprintf(printFile, "\nTBProbRTCHIVNeg");
	for (j = 0; j < TB_NUM_STATES; j++)
		fprintf(printFile, "\t%lf", tbInputs.probRTCHIVNeg[j]);

	fprintf(printFile, "\nTBProbRTCHIVPos");
	for (j = 0; j < TB_NUM_STATES; j++)
		fprintf(printFile, "\t%lf", tbInputs.probRTCHIVPos[j]);
	fprintf(printFile, "\nTBProphStartWhileHIVLTFU\t%d", (int) tbInputs.allowTBProphStartWhileHIVLTFU);
	
	fprintf(printFile, "\nTBProphStopWhileHIVLTFUProb\t%lf", tbInputs.probStopTBProphAtHIVLTFU);

	fprintf(printFile, "\nTBRTCRestartReg");
	for (j = 0; j < TB_RTC_TIME_CAT_NUM; j++)
		fprintf(printFile, "\t%lf", tbInputs.rtcProbRestart[j]);

	fprintf(printFile, "\nTBRTCResumeReg");
	for (j = 0; j < TB_RTC_TIME_CAT_NUM; j++)
		fprintf(printFile, "\t%lf", tbInputs.rtcProbResume[j]);

	fprintf(printFile, "\nTBRTCRetest");
	for (j = 0; j < TB_RTC_TIME_CAT_NUM; j++)
		fprintf(printFile, "\t%lf", tbInputs.rtcProbRetest[j]);

	fprintf(printFile, "\nTBRTCNextReg");
	for (j = 0; j < TB_RTC_TIME_CAT_NUM; j++)
		fprintf(printFile, "\t%lf", tbInputs.rtcProbNext[j]);

	//TB Costs
	fprintf(printFile, "\nCostsTBUntreated");
	for (i = 0; i < COST_NUM_TYPES; i++) {
		fprintf(printFile, "\t%lf", tbInputs.untreatedCosts[i]);
	}

	fprintf(printFile, "\nCostsTBTreated\tVisit");
	for (i = 0; i < COST_NUM_TYPES; i++) {
		fprintf(printFile, "\t%lf", tbInputs.treatedCostsVisit[i]);
	}
	fprintf(printFile, "\t%d", tbInputs.frequencyVisitCosts);

	fprintf(printFile, "\nCostsTBTreated\tMedication");
	for (i = 0; i < COST_NUM_TYPES; i++) {
		fprintf(printFile, "\t%lf", tbInputs.treatedCostsMed[i]);
	}
	fprintf(printFile, "\t%d", tbInputs.frequencyMedCosts);

	fprintf(printFile, "\nCostsTBDeath\tAdult");
	for (i = 0; i < COST_NUM_TYPES; i++) {
		fprintf(printFile, "\t%lf", tbInputs.costTBDeath[i]);
	}
	for (i = 1; i <=PEDS_COST_AGE_CAT_NUM; i++){
		fprintf(printFile,"\nPeds%dCostsTBDeath", i);
		for (j = 0; j < COST_NUM_TYPES; j++) {
			fprintf(printFile, "\t%lf", tbInputs.costTBDeathPeds[i-1][j]);
		}
	}
	fprintf(printFile, "\nQOLActiveTB\t%lf", tbInputs.QOLModActiveTB);
	fprintf(printFile, "\nQOLDeathActiveTB\t%lf", tbInputs.QOLModDeathActiveTB);

	//TB Diagnostics
	fprintf(printFile, "\nEnableTBDiagnostics\t%d", (int) tbInputs.enableTBDiagnostics);
	fprintf(printFile, "\nAllowMultipleTestsSameMonth\t%d", (int) tbInputs.allowMultipleTests );

	//Init Policy
	fprintf(printFile, "\nTBDiagInitPolicyAndOr");
	fprintf(printFile, "\t%d", (int) tbInputs.TBDiagnosticsInitPoliciesUseOrEvaluation);


	fprintf(printFile, "\nTBDiagInitPolicy");
	for (i = 0; i < TB_DIAG_INIT_POLICY_NUM; i++){
		fprintf(printFile, "\t%d", (int) tbInputs.TBDiagnosticsInitPolicies[i] );
	}

	fprintf(printFile, "\nTBDiagInitPolicySymptomsProb\t%lf", tbInputs.TBDiagnosticsInitSymptomsProb);

	fprintf(printFile, "\nTBDiagInitPolicyCD4Bounds\t%lf\t%lf", tbInputs.TBDiagnosticsInitCD4Bounds[0], tbInputs.TBDiagnosticsInitCD4Bounds[1]);
	fprintf(printFile, "\nTBDiagInitPolicyCalendarMth\t%d", tbInputs.TBDiagnosticsInitMonth);


	fprintf(printFile, "\nTBDiagInitPolicyMthIntvlProb\t%lf", tbInputs.TBDiagnosticsInitIntervalProb);
	fprintf(printFile, "\nTBDiagInitPolicyMthIntvlBounds");
	for (i = 0; i < TB_DIAG_INIT_POLICY_INTV_NUM-1; i++)
		fprintf(printFile, "\t%d", tbInputs.TBDiagnosticsInitIntervalBounds[i]);

	fprintf(printFile, "\nTBDiagInitPolicyMthIntvl");
	for (i = 0; i < TB_DIAG_INIT_POLICY_INTV_NUM; i++)
		fprintf(printFile, "\t%d", tbInputs.TBDiagnosticsInitInterval[i]);
	fprintf(printFile, "\nTBDiagInitMinMthsPostTreatment");
	fprintf(printFile, "\t%d", tbInputs.TBDiagnosticsInitMinMthsPostTreat);
	//Diagnostics Test order
	fprintf(printFile, "\nTBDiagTestOrderNeverTreat");
	for (i = 0; i < TB_DIAG_TEST_ORDER_NUM; i++)
		fprintf(printFile, "\t%d", tbInputs.TBDiagnosticsTestOrder[0][i]);
	fprintf(printFile, "\nTBDiagTestOrderNeverTreatDST");
	for (i = 0; i < TB_DIAG_TEST_ORDER_NUM; i++){
		fprintf(printFile, "\t%d", (int) tbInputs.TBDiagnosticsTestOrderDST[0][i]);
	}

	fprintf(printFile, "\nTBDiagTestOrderEverTreat");
	for (i = 0; i < TB_DIAG_TEST_ORDER_NUM; i++)
		fprintf(printFile, "\t%d", tbInputs.TBDiagnosticsTestOrder[1][i]);
	fprintf(printFile, "\nTBDiagTestOrderEverTreatDST");
	for (i = 0; i < TB_DIAG_TEST_ORDER_NUM; i++){
		fprintf(printFile, "\t%d", (int) tbInputs.TBDiagnosticsTestOrderDST[1][i] );
	}
	fprintf(printFile, "\nTBDiagStartInTreat\tHIVNeg");
	for (i = 0; i < TB_NUM_STATES; i++)
		fprintf(printFile, "\t%lf", tbInputs.TBDiagnosticsInitInTreatmentHIVNeg[i]);
	
	fprintf(printFile, "\nTBDiagStartInTreat\tHIVPos");
	for (i = 0; i < TB_NUM_STATES; i++)
		fprintf(printFile, "\t%lf", tbInputs.TBDiagnosticsInitInTreatmentHIVPos[i]);

	//Test Sequence Matrix
	fprintf(printFile, "\nTBDiagSeq\t2Tests");
	for ( i = 0; i < TB_DIAG_STATUS_NUM; i++){
		fprintf(printFile, "\t%d", (int) tbInputs.TBDiagnosticSequenceMatrix2Tests[i] );
	}

	fprintf(printFile, "\nTBDiagSeq\t3Tests1Pos");
	for ( i = 0; i < TB_DIAG_STATUS_NUM; i++){
		fprintf(printFile, "\t%d", (int) tbInputs.TBDiagnosticSequenceMatrix3Tests[i][TB_DIAG_STATUS_POS] );
	}
	fprintf(printFile, "\nTBDiagSeq\t3Tests1Neg");
	for ( i = 0; i < TB_DIAG_STATUS_NUM; i++){
		fprintf(printFile, "\t%d",  (int) tbInputs.TBDiagnosticSequenceMatrix3Tests[i][TB_DIAG_STATUS_NEG]);
	}

	fprintf(printFile, "\nTBDiagSeq\t4Tests2Pos1Pos");
	for ( i = 0; i < TB_DIAG_STATUS_NUM; i++){
		fprintf(printFile, "\t%d", (int) tbInputs.TBDiagnosticSequenceMatrix4Tests[i][TB_DIAG_STATUS_POS][TB_DIAG_STATUS_POS]) ;
	}
	fprintf(printFile, "\nTBDiagSeq\t4Tests2Pos1Neg");
	for ( i = 0; i < TB_DIAG_STATUS_NUM; i++){
		fprintf(printFile, "\t%d", (int) tbInputs.TBDiagnosticSequenceMatrix4Tests[i][TB_DIAG_STATUS_NEG][TB_DIAG_STATUS_POS]);
	}
	fprintf(printFile, "\nTBDiagSeq\t4Tests2Neg1Pos");
	for ( i = 0; i < TB_DIAG_STATUS_NUM; i++){
		fprintf(printFile, "\t%d", (int) tbInputs.TBDiagnosticSequenceMatrix4Tests[i][TB_DIAG_STATUS_POS][TB_DIAG_STATUS_NEG]);
	}
	fprintf(printFile, "\nTBDiagSeq\t4Tests2Neg1Neg");
	for ( i = 0; i < TB_DIAG_STATUS_NUM; i++){
		fprintf(printFile, "\t%d", (int) tbInputs.TBDiagnosticSequenceMatrix4Tests[i][TB_DIAG_STATUS_NEG][TB_DIAG_STATUS_NEG] );
	}

	//Result Interpretation matrix
	fprintf(printFile, "\nTBDiagAllowIncomplete\t%d", (int) tbInputs.TBDiagnosticAllowIncomplete );
	fprintf(printFile, "\nTBDiagAllowNoDiagnosis\t%d", (int) tbInputs.TBDiagnosticAllowNoDiagnosis );

	fprintf(printFile, "\nTBDiagResultMatrix\t1Test");
	for ( i = 0; i < TB_DIAG_STATUS_NUM; i++){
		fprintf(printFile, "\t%d",  (int) tbInputs.TBDiagnosticResultMatrix1Test[i] );
	}

	fprintf(printFile, "\nTBDiagResultMatrix\t2Tests1Pos");
	for ( i = 0; i < TB_DIAG_STATUS_NUM; i++){
		fprintf(printFile, "\t%d", (int) tbInputs.TBDiagnosticResultMatrix2Tests[i][TB_DIAG_STATUS_POS] );
	}
	fprintf(printFile, "\nTBDiagResultMatrix\t2Tests1Neg");
	for ( i = 0; i < TB_DIAG_STATUS_NUM; i++){
		fprintf(printFile, "\t%d", (int) tbInputs.TBDiagnosticResultMatrix2Tests[i][TB_DIAG_STATUS_NEG]);
	}

	fprintf(printFile, "\nTBDiagResultMatrix\t3Tests2Pos1Pos");
	for ( i = 0; i < TB_DIAG_STATUS_NUM; i++){
		fprintf(printFile, "\t%d", (int) tbInputs.TBDiagnosticResultMatrix3Tests[i][TB_DIAG_STATUS_POS][TB_DIAG_STATUS_POS]);
	}
	fprintf(printFile, "\nTBDiagResultMatrix\t3Tests2Pos1Neg");
	for ( i = 0; i < TB_DIAG_STATUS_NUM; i++){
		fprintf(printFile, "\t%d",  (int) tbInputs.TBDiagnosticResultMatrix3Tests[i][TB_DIAG_STATUS_NEG][TB_DIAG_STATUS_POS] );
	}
	fprintf(printFile, "\nTBDiagResultMatrix\t3Tests2Neg1Pos");
	for ( i = 0; i < TB_DIAG_STATUS_NUM; i++){
		fprintf(printFile, "\t%d", (int) tbInputs.TBDiagnosticResultMatrix3Tests[i][TB_DIAG_STATUS_POS][TB_DIAG_STATUS_NEG] );
	}
	fprintf(printFile, "\nTBDiagResultMatrix\t3Tests2Neg1Neg");
	for ( i = 0; i < TB_DIAG_STATUS_NUM; i++){
		fprintf(printFile, "\t%d", (int) tbInputs.TBDiagnosticResultMatrix3Tests[i][TB_DIAG_STATUS_NEG][TB_DIAG_STATUS_NEG]);
	}

	fprintf(printFile, "\nTBDiagResultMatrix\t4Tests3Pos2Pos1Pos");
	for ( i = 0; i < TB_DIAG_STATUS_NUM; i++){
		fprintf(printFile, "\t%d", (int) tbInputs.TBDiagnosticResultMatrix4Tests[i][TB_DIAG_STATUS_POS][TB_DIAG_STATUS_POS][TB_DIAG_STATUS_POS] );
	}
	fprintf(printFile, "\nTBDiagResultMatrix\t4Tests3Pos2Pos1Neg");
	for ( i = 0; i < TB_DIAG_STATUS_NUM; i++){
		fprintf(printFile, "\t%d", (int) tbInputs.TBDiagnosticResultMatrix4Tests[i][TB_DIAG_STATUS_NEG][TB_DIAG_STATUS_POS][TB_DIAG_STATUS_POS]);
	}
	fprintf(printFile, "\nTBDiagResultMatrix\t4Tests3Pos2Neg1Pos");
	for ( i = 0; i < TB_DIAG_STATUS_NUM; i++){
		fprintf(printFile, "\t%d", (int) tbInputs.TBDiagnosticResultMatrix4Tests[i][TB_DIAG_STATUS_POS][TB_DIAG_STATUS_NEG][TB_DIAG_STATUS_POS] );
	}
	fprintf(printFile, "\nTBDiagResultMatrix\t4Tests3Pos2Neg1Neg");
	for ( i = 0; i < TB_DIAG_STATUS_NUM; i++){
		fprintf(printFile, "\t%d", (int) tbInputs.TBDiagnosticResultMatrix4Tests[i][TB_DIAG_STATUS_NEG][TB_DIAG_STATUS_NEG][TB_DIAG_STATUS_POS]);
	}
	fprintf(printFile, "\nTBDiagResultMatrix\t4Tests3Neg2Pos1Pos");
	for ( i = 0; i < TB_DIAG_STATUS_NUM; i++){
		fprintf(printFile, "\t%d", (int) tbInputs.TBDiagnosticResultMatrix4Tests[i][TB_DIAG_STATUS_POS][TB_DIAG_STATUS_POS][TB_DIAG_STATUS_NEG]);
	}
	fprintf(printFile, "\nTBDiagResultMatrix\t4Tests3Neg2Pos1Neg");
	for ( i = 0; i < TB_DIAG_STATUS_NUM; i++){
		fprintf(printFile, "\t%d", (int) tbInputs.TBDiagnosticResultMatrix4Tests[i][TB_DIAG_STATUS_NEG][TB_DIAG_STATUS_POS][TB_DIAG_STATUS_NEG] );
	}
	fprintf(printFile, "\nTBDiagResultMatrix\t4Tests3Neg2Neg1Pos");
	for ( i = 0; i < TB_DIAG_STATUS_NUM; i++){
		fprintf(printFile, "\t%d", (int) tbInputs.TBDiagnosticResultMatrix4Tests[i][TB_DIAG_STATUS_POS][TB_DIAG_STATUS_NEG][TB_DIAG_STATUS_NEG] );
	}
	fprintf(printFile, "\nTBDiagResultMatrix\t4Tests3Neg2Neg1Neg");
	for ( i = 0; i < TB_DIAG_STATUS_NUM; i++){
		fprintf(printFile, "\t%d", (int) tbInputs.TBDiagnosticResultMatrix4Tests[i][TB_DIAG_STATUS_NEG][TB_DIAG_STATUS_NEG][TB_DIAG_STATUS_NEG]);
		}

	//prob of linkage
	fprintf(printFile, "\nTBDiagProbLinkTBTreatmentIntegrated\t%lf", tbInputs.probLinkTBTreatmentIntegrated);
	fprintf(printFile, "\nTBDiagProbLinkTBTreatmentUnintegrated\t%lf", tbInputs.probLinkTBTreatmentNonIntegrated);
	fprintf(printFile, "\nTBDiagRTCForHIVUponLinkageIntegrated\t%d", (int) tbInputs.RTCForHIVUponLinkageIntegrated );

	//hiv det upon tb linkage
	fprintf(printFile, "\nTBDiagProbHIVDetUponTBLinkageIntegrated\t%lf", tbInputs.probHIVDetUponLinkageIntegrated);
	fprintf(printFile, "\nTBDiagProbHIVDetUponTBLinkageUnintegrated\t%lf", tbInputs.probHIVDetUponLinkageNonIntegrated);

	for (int testNum = 0; testNum < TB_NUM_TESTS; testNum++) {
		TBInputs::TBTest tbTest = tbInputs.TBTests[testNum];
		fprintf(printFile,"\nTBTest%dPosProb\tHIV_Neg", testNum);
		for (i = 0; i < TB_NUM_STATES; i++)
			fprintf(printFile, "\t%lf", tbTest.probPositiveHIVNeg[i]);

		for (j = CD4_NUM_STRATA - 1; j >= 0; --j) {
			fprintf(printFile,"\nTBTest%dPosProb\t%s", testNum, CD4_STRATA_STRS[j]);
			for (i = 0; i < TB_NUM_STATES; i++)
				fprintf(printFile, "\t%lf", tbTest.probPositiveHIVPos[i][j]);
		}

		//Prob accept and return
		fprintf(printFile,"\nTBTest%dProbAccept\t%lf", testNum, tbTest.probAccept);

		fprintf(printFile,"\nTBTest%dProbPickup\t%lf", testNum, tbTest.probPickup);

		fprintf(printFile,"\nTBTest%dLagToReset\t%d", testNum, tbTest.monthsToReset);

		fprintf(printFile,"\nTBTest%dMonthsToPickup\t%lf\t%lf", testNum, tbTest.timeToPickupMean, tbTest.timeToPickupStdDev);

		//DST
		fprintf(printFile,"\nTBTest%dDSTPosProb\tDS", testNum);
		for(i = 0; i < TB_NUM_STRAINS; i++)
			fprintf(printFile,"\t%lf", tbTest.DSTMatrixObsvTrue[TB_STRAIN_DS][i]);
		fprintf(printFile, "\t%d", tbTest.DSTMonthsToResult[TB_STRAIN_DS]);

		fprintf(printFile,"\nTBTest%dDSTPosProb\tMDR", testNum);
		for(i = 0; i < TB_NUM_STRAINS; i++)
			fprintf(printFile, "\t%lf", tbTest.DSTMatrixObsvTrue[TB_STRAIN_MDR][i]);
		fprintf(printFile, "\t%d", tbTest.DSTMonthsToResult[TB_STRAIN_MDR]);


		fprintf(printFile,"\nTBTest%dDSTPosProb\tXDR", testNum);
		for(i = 0; i < TB_NUM_STRAINS; i++)
			fprintf(printFile, "\t%lf", tbTest.DSTMatrixObsvTrue[TB_STRAIN_XDR][i]);
		fprintf(printFile, "\t%d", tbTest.DSTMonthsToResult[TB_STRAIN_XDR]);

		fprintf(printFile,"\nTBTest%dDSTLinked\t%d", testNum, (int) tbTest.DSTLinked );

		fprintf(printFile,"\nTBTest%dDSTProbPickup\t%lf", testNum, tbTest.DSTProbPickup);

		//Prob Empiric
		fprintf(printFile,"\nTBTest%dProbEmpiricWaitingResultsHIVNegSymptomatic\t%lf", testNum, tbTest.probEmpiricAwaitingResultsSymptomaticHIVNeg);

		fprintf(printFile,"\nTBTest%dProbEmpiricWaitingResultsHIVPosSymptomatic", testNum);
		for (i = CD4_NUM_STRATA - 1; i >= 0; --i) {
			fprintf(printFile, "\t%lf", tbTest.probEmpiricAwaitingResultsSymptomaticHIVPos[i]);
		}

		fprintf(printFile,"\nTBTest%dProbEmpiricWaitingResultsHIVNegAsymptomatic", testNum);
		fprintf(printFile, "\t%lf", tbTest.probEmpiricAwaitingResultsAsymptomaticHIVNeg);

		fprintf(printFile,"\nTBTest%dProbEmpiricWaitingResultsHIVPosAsymptomatic", testNum);
		for (i = CD4_NUM_STRATA - 1; i >= 0; --i) {
			fprintf(printFile, "\t%lf", tbTest.probEmpiricAwaitingResultsAsymptomaticHIVPos[i]);
		}

		fprintf(printFile,"\nTBTest%dProbEmpiricPositiveResultHIVNegSymptomatic\t%lf", testNum, tbTest.probEmpiricPositiveResultSymptomaticHIVNeg);

		fprintf(printFile,"\nTBTest%dProbEmpiricPositiveResultHIVPosSymptomatic", testNum);
		for (i = CD4_NUM_STRATA - 1; i >= 0; --i) {
			fprintf(printFile, "\t%lf", tbTest.probEmpiricPositiveResultSymptomaticHIVPos[i]);
		}

		fprintf(printFile,"\nTBTest%dProbEmpiricPositiveResultHIVNegAsymptomatic\t%lf", testNum, tbTest.probEmpiricPositiveResultAsymptomaticHIVNeg);

		fprintf(printFile,"\nTBTest%dProbEmpiricPositiveResultHIVPosAsymptomatic", testNum);
		for (i = CD4_NUM_STRATA - 1; i >= 0; --i) {
			fprintf(printFile, "\t%lf", tbTest.probEmpiricPositiveResultAsymptomaticHIVPos[i]);
		}

		fprintf(printFile,"\nTBTest%dProbEmpiricTestOfferHIVNegSymptomatic\t%lf", testNum, tbTest.probEmpiricTestOfferSymptomaticHIVNeg);

		fprintf(printFile,"\nTBTest%dProbEmpiricTestOfferHIVPosSymptomatic", testNum);
		for (i = CD4_NUM_STRATA - 1; i >= 0; --i) {
			fprintf(printFile, "\t%lf", tbTest.probEmpiricTestOfferSymptomaticHIVPos[i]);
		}

		fprintf(printFile,"\nTBTest%dProbEmpiricTestOfferHIVNegAsymptomatic\t%lf", testNum, tbTest.probEmpiricTestOfferAsymptomaticHIVNeg);

		fprintf(printFile,"\nTBTest%dProbEmpiricTestOfferHIVPosAsymptomatic", testNum);
		for (i = CD4_NUM_STRATA - 1; i >= 0; --i) {
			fprintf(printFile, "\t%lf", tbTest.probEmpiricTestOfferAsymptomaticHIVPos[i]);
		}

		fprintf(printFile,"\nTBTest%dProbStopEmpiric\t%lf\t%lf", testNum, tbTest.probStopEmpiricSymptomatic, tbTest.probStopEmpiricAsymptomatic);

		//Cost and QOL of test
		fprintf(printFile,"\nTBTest%dInitialCost\t%lf", testNum, tbTest.initCost);

		fprintf(printFile,"\nTBTest%dQOLMod\t%lf", testNum, tbTest.QOLMod);

		fprintf(printFile,"\nTBTest%dCostDST\t%lf", testNum, tbTest.DSTCost);
	}

	//TB Treatment
	//Order of regimens
	fprintf(printFile, "\nTBTreatProbInitialNeverTreat\tDS");
	for (i = 0; i < TB_NUM_TREATMENTS; i++)
		fprintf(printFile, "\t%lf", tbInputs.TBTreatmentProbInitialLine[0][TB_STRAIN_DS][i]);
	fprintf(printFile, "\nTBTreatProbInitialNeverTreat\tMDR");
	for (i = 0; i < TB_NUM_TREATMENTS; i++)
		fprintf(printFile, "\t%lf", tbInputs.TBTreatmentProbInitialLine[0][TB_STRAIN_MDR][i]);
	fprintf(printFile, "\nTBTreatProbInitialNeverTreat\tXDR");
	for (i = 0; i < TB_NUM_TREATMENTS; i++)
		fprintf(printFile, "\t%lf", tbInputs.TBTreatmentProbInitialLine[0][TB_STRAIN_XDR][i]);

	fprintf(printFile, "\nTBTreatProbInitialEverTreat\tDS");
	for (i = 0; i < TB_NUM_TREATMENTS; i++)
		fprintf(printFile, "\t%lf", tbInputs.TBTreatmentProbInitialLine[1][TB_STRAIN_DS][i]);
	fprintf(printFile, "\nTBTreatProbInitialEverTreat\tMDR");
	for (i = 0; i < TB_NUM_TREATMENTS; i++)
		fprintf(printFile, "\t%lf", tbInputs.TBTreatmentProbInitialLine[1][TB_STRAIN_MDR][i]);
	fprintf(printFile, "\nTBTreatProbInitialEverTreat\tXDR");
	for (i = 0; i < TB_NUM_TREATMENTS; i++)
		fprintf(printFile, "\t%lf", tbInputs.TBTreatmentProbInitialLine[1][TB_STRAIN_XDR][i]);

	fprintf(printFile, "\nTBTreatProbRepeatLine");
	for (i = 0; i < TB_NUM_TREATMENTS; i++)
		fprintf(printFile, "\t%lf", tbInputs.TBTreatmentProbRepeatLine[i]);
	fprintf(printFile, "\nTBTreatNumRepeats");
	for (i = 0; i < TB_NUM_TREATMENTS; i++)
		fprintf(printFile, "\t%d", tbInputs.TBTreatmentMaxRepeats[i]);
	fprintf(printFile, "\nTBTreatProbResistAfterFail");
	for (i = 0; i < TB_NUM_TREATMENTS; i++)
		fprintf(printFile, "\t%lf", tbInputs.TBTreatmentProbResistAfterFail[i]);
	fprintf(printFile, "\nTBTreatProbResistAfterDefault");
	for (i = 0; i < TB_NUM_TREATMENTS; i++)
		fprintf(printFile, "\t%lf", tbInputs.TBTreatmentProbResistAfterDefault[i]);

	fprintf(printFile, "\nTBTreatProbEmpiricMDR\t%lf", tbInputs.probEmpiricWithObservedHistMDR);
	fprintf(printFile, "\nTBTreatProbEmpiricXDR\t%lf", tbInputs.probEmpiricWithObservedHistXDR);

	fprintf(printFile, "\nTBTreatEmpiricNum");
	for (i = 0; i < TB_NUM_STRAINS; i++)
		fprintf(printFile, "\t%d", tbInputs.empiricTreatmentNum[i]);

	//TB Treatments
	for (int treatNum = 0; treatNum < TB_NUM_TREATMENTS; treatNum++) {
		TBInputs::TBTreatment tbTreat = tbInputs.TBTreatments[treatNum];

		//treatment duration
		fprintf(printFile,"\nTBTreat%dStage1Duration\t%d", treatNum, tbTreat.stage1Duration);
		fprintf(printFile,"\nTBTreat%dStage2Duration\t%d", treatNum, tbTreat.totalDuration - tbTreat.stage1Duration);

		//cost of treatment
		fprintf(printFile,"\nTBTreat%dCost\t%lf\t%lf\t%lf", treatNum, tbTreat.costInitial, tbTreat.costMonthly[0], tbTreat.costMonthly[1]);

		//prob success
		fprintf(printFile,"\nTBTreat%dProbSuccess\tHIV_Neg", treatNum);
		for (i = 0; i < TB_NUM_STRAINS; i++)
			fprintf(printFile, "\t%lf", tbTreat.probSuccessHIVNeg[i]);


		for (j = CD4_NUM_STRATA - 1; j >= 0; --j) {
			fprintf(printFile,"\nTBTreat%dProbSuccess\t%s", treatNum, CD4_STRATA_STRS[j]);
			for (i = 0; i < TB_NUM_STRAINS; i++)
				fprintf(printFile, "\t%lf", tbTreat.probSuccessHIVPos[i][j]);
		}

		//Toxicities
		fprintf(printFile,"\nTBTreat%dToxProbHIVNeg\t%lf\t%lf\t%lf\t%lf", treatNum, tbTreat.probMinorToxHIVNeg[0], tbTreat.probMajorToxHIVNeg[0], tbTreat.probMinorToxHIVNeg[1], tbTreat.probMajorToxHIVNeg[1]);
		
		fprintf(printFile,"\nTBTreat%dToxProbHIVPos_offART\t%lf\t%lf\t%lf\t%lf", treatNum, tbTreat.probMinorToxOffARTHIVPos[0], tbTreat.probMajorToxOffARTHIVPos[0], tbTreat.probMinorToxOffARTHIVPos[1], tbTreat.probMajorToxOffARTHIVPos[1]);

		fprintf(printFile,"\nTBTreat%dToxProbHIVPos_onART\t%lf\t%lf\t%lf\t%lf", treatNum, tbTreat.probMinorToxOnARTHIVPos[0], tbTreat.probMajorToxOnARTHIVPos[0], tbTreat.probMinorToxOnARTHIVPos[1], tbTreat.probMajorToxOnARTHIVPos[1]);

		fprintf(printFile,"\nTBTreat%dProbDeathMajTox\t%lf\t%lf\t%lf", treatNum, tbTreat.probToxDeathHIVNeg, tbTreat.probToxDeathOffARTHIVPos, tbTreat.probToxDeathOnARTHIVPos);

		fprintf(printFile,"\nTBTreat%dToxCostHIVNeg\t%lf\t%lf\t%lf\t%lf", treatNum, tbTreat.costMinorToxHIVNeg, tbTreat.QOLModMinorToxHIVNeg,tbTreat.costMajorToxHIVNeg, tbTreat.QOLModMajorToxHIVNeg);

		fprintf(printFile,"\nTBTreat%dToxCostHIVPos\t%lf\t%lf\t%lf\t%lf", treatNum, tbTreat.costMinorToxHIVPos, tbTreat.QOLModMinorToxHIVPos, tbTreat.costMajorToxHIVPos, tbTreat.QOLModMajorToxHIVPos);

		//Obsv early fail
		fprintf(printFile,"\nTBTreat%dProbObsvEarlyFail\t%lf", treatNum, tbTreat.probObsvEarlyFail);

		fprintf(printFile,"\nTBTreat%dProbEarlyFailObsvWithTBTest\t%lf", treatNum, tbTreat.probEarlyFailObservedWithTBTest);

		fprintf(printFile,"\nTBTreat%dObsvFailTBTestCost\t%lf", treatNum, tbTreat.costObsvEarlyFailTBTest);

		fprintf(printFile,"\nTBTreat%dProbSwitchOnObsvEarlyFail\t%lf", treatNum, tbTreat.probSwitchEarlyFail);

		fprintf(printFile,"\nTBTreat%dNextTreatNumOnObsvEarlyFail\t%d", treatNum, tbTreat.nextTreatNumEarlyFail);

		fprintf(printFile,"\nTBTreat%dNextTreatNumOnRegularFail\t%d", treatNum, tbTreat.nextTreatNumNormalFail);

		//Efficacy of treatment against infection, activation and reinfection
		fprintf(printFile,"\nTBTreat%dEffInfect", treatNum);
		fprintf(printFile, "\t%lf", tbTreat.efficacyInfectionHIVNeg);
		for (j = CD4_NUM_STRATA - 1; j >= 0; --j){
			fprintf(printFile, "\t%lf", tbTreat.efficacyInfectionHIVPos[j]);
		}
		fprintf(printFile, "\t%d", tbTreat.monthsOfEfficacyInfection);

		fprintf(printFile,"\nTBTreat%dEffActivate\tDS\t%lf", treatNum, tbTreat.efficacyActivationHIVNeg[TB_STRAIN_DS]);
		for (j = CD4_NUM_STRATA - 1; j >= 0; --j)
			fprintf(printFile, "\t%lf", tbTreat.efficacyActivationHIVPos[TB_STRAIN_DS][j]);
		fprintf(printFile, "\t%d", tbTreat.monthsOfEfficacyActivation[TB_STRAIN_DS]);

		fprintf(printFile,"\nTBTreat%dEffActivate\tMDR\t%lf", treatNum, tbTreat.efficacyActivationHIVNeg[TB_STRAIN_MDR]);
		for (j = CD4_NUM_STRATA - 1; j >= 0; --j)
			fprintf(printFile, "\t%lf", tbTreat.efficacyActivationHIVPos[TB_STRAIN_MDR][j]);
		fprintf(printFile, "\t%d", tbTreat.monthsOfEfficacyActivation[TB_STRAIN_MDR]);

		fprintf(printFile,"\nTBTreat%dEffActivate\tXDR\t%lf", treatNum, tbTreat.efficacyActivationHIVNeg[TB_STRAIN_XDR]);
		for (j = CD4_NUM_STRATA - 1; j >= 0; --j)
			fprintf(printFile, "\t%lf", tbTreat.efficacyActivationHIVPos[TB_STRAIN_XDR][j]);
		fprintf(printFile, "\t%d", tbTreat.monthsOfEfficacyActivation[TB_STRAIN_XDR]);

		fprintf(printFile,"\nTBTreat%dEffReinfect\tDS\t%lf", treatNum, tbTreat.efficacyReinfectionHIVNeg[TB_STRAIN_DS]);
		for (j = CD4_NUM_STRATA - 1; j >= 0; --j)
			fprintf(printFile, "\t%lf", tbTreat.efficacyReinfectionHIVPos[TB_STRAIN_DS][j]);
		fprintf(printFile, "\t%d", tbTreat.monthsOfEfficacyReinfection[TB_STRAIN_DS]);

		fprintf(printFile,"\nTBTreat%dEffReinfect\tMDR\t%lf", treatNum, tbTreat.efficacyReinfectionHIVNeg[TB_STRAIN_MDR]);
		for (j = CD4_NUM_STRATA - 1; j >= 0; --j)
			fprintf(printFile, "\t%lf", tbTreat.efficacyReinfectionHIVPos[TB_STRAIN_MDR][j]);
		fprintf(printFile, "\t%d", tbTreat.monthsOfEfficacyReinfection[TB_STRAIN_MDR]);

		fprintf(printFile,"\nTBTreat%dEffReinfect\tXDR\t%lf", treatNum, tbTreat.efficacyReinfectionHIVNeg[TB_STRAIN_XDR]);
		for (j = CD4_NUM_STRATA - 1; j >= 0; --j)
			fprintf(printFile, "\t%lf", tbTreat.efficacyReinfectionHIVPos[TB_STRAIN_XDR][j]);
		fprintf(printFile, "\t%d", tbTreat.monthsOfEfficacyReinfection[TB_STRAIN_XDR]);

		fprintf(printFile,"\nTBTreat%dRelapseMult\t%lf", treatNum, tbTreat.relapseMult);
		fprintf(printFile,"\nTBTreat%dRelapseMultDuration\t%d", treatNum, tbTreat.relapseMultDuration);
	}
} /* end printTBInputs */

/* printHBVINputs prints data from the HBV tab of the input sheet */
void SimContext::printHBVInputs(FILE* printFile) {
	int i, j;

	fprintf(printFile, "\nEnableHBV\t%d", (int) hbvInputs.enableHBV);
	fprintf(printFile, "\nDistHBVStates_Entry\tHIV_Neg");
	for (j = 0; j < HBV_NUM_STATES; j++)
		fprintf(printFile, "\t%lf", hbvInputs.initialDistributionHBVStatesHIVNeg[j]);

	for (i = CD4_NUM_STRATA - 1; i >= 0; --i) {
		fprintf(printFile, "\nDistHBVStates_Entry\t%s", CD4_STRATA_STRS[i] );
		for (j = 0; j < HBV_NUM_STATES; j++)
			fprintf(printFile, "\t%lf", hbvInputs.initialDistributionHBVStatesHIVPos[i][j]);
	}

	fprintf(printFile, "\nHBVAgeBins");
	for(i = 0; i < HBV_AGE_CAT_NUM-1; i++){
		fprintf(printFile, "\t%d", hbvInputs.HBVAgeBounds[i]);
	}
	fprintf(printFile, "\nProbMthHBVIncid\tHIV_Neg");
	for(j = 0; j < HBV_AGE_CAT_NUM; j++){
		fprintf(printFile, "\t%lf", hbvInputs.probHBVInfectionHIVNeg[j]);
	}
	for (i = CD4_NUM_STRATA - 1; i >= 0; --i) {
		fprintf(printFile, "\nProbMthHBVIncid\t%s", CD4_STRATA_STRS[i]);
		for(j = 0; j < HBV_AGE_CAT_NUM; j++){
			fprintf(printFile, "\t%lf", hbvInputs.probHBVInfectionHIVPos[i][j]);
		}
	}
	fprintf(printFile, "\nIncidRateMultMale\t%lf", hbvInputs.hbvIncidGenderMult);

	fprintf(printFile, "\nProbNoFibToFib\tHIV_Neg");
	for(j = 0; j < HBV_AGE_CAT_NUM; j++){
		fprintf(printFile, "\t%lf", hbvInputs.hivNegNoFibToFib[j]);
	}
	for (i = CD4_NUM_STRATA - 1; i >= 0; --i) {
		fprintf(printFile, "\nProbNoFibToFib\t%s", CD4_STRATA_STRS[i]);
		for(j = 0; j < HBV_AGE_CAT_NUM; j++){
			fprintf(printFile, "\t%lf", hbvInputs.hivPosNoFibToFib[i][j]);
		}
	}
	fprintf(printFile, "\nFibRateMultMale\t%lf", hbvInputs.noFibToFibGenderMult);

	fprintf(printFile, "\nProbFibToCirr\tHIV_Neg");
	for(j = 0; j < HBV_AGE_CAT_NUM; j++){
		fprintf(printFile, "\t%lf", hbvInputs.hivNegFibToCirr[j]);
	}
	for (i = CD4_NUM_STRATA - 1; i >= 0; --i) {
		fprintf(printFile, "\nProbFibToCirr\t%s", CD4_STRATA_STRS[i]);
		for(j = 0; j < HBV_AGE_CAT_NUM; j++){
			fprintf(printFile, "\t%lf", hbvInputs.hivPosFibToCirr[i][j]);
		}
	}
	fprintf(printFile, "\nFibToCirrRateMultMale\t%lf", hbvInputs.fibToCirrGenderMult);

	fprintf(printFile, "\nProbFibToHCC\tHIV_Neg");
	for(j = 0; j < HBV_AGE_CAT_NUM; j++){
		fprintf(printFile, "\t%lf", hbvInputs.hivNegFibToHCC[j]);
	}
	for (i = CD4_NUM_STRATA - 1; i >= 0; --i) {
		fprintf(printFile, "\nProbFibToHCC\t%s", CD4_STRATA_STRS[i]);
		for(j = 0; j < HBV_AGE_CAT_NUM; j++){
			fprintf(printFile, "\t%lf", hbvInputs.hivPosFibToHCC[i][j]);
		}
	}
	fprintf(printFile, "\nFibToHCCRateMultMale\t%lf", hbvInputs.fibToHCCGenderMult);

	fprintf(printFile, "\nProbCirrToESLD\tHIV_Neg");
	for(j = 0; j < HBV_AGE_CAT_NUM; j++){
		fprintf(printFile, "\t%lf", hbvInputs.hivNegCirrhosisToESLD[j]);
	}
	for (i = CD4_NUM_STRATA - 1; i >= 0; --i) {
		fprintf(printFile, "\nProbCirrToESLD\t%s", CD4_STRATA_STRS[i]);
		for(j = 0; j < HBV_AGE_CAT_NUM; j++){
			fprintf(printFile, "\t%lf", hbvInputs.hivPosCirrhosisToESLD[i][j]);
		}
	}
	fprintf(printFile, "\nCirrToESLDRateMultMale\t%lf", hbvInputs.cirrhosisToESLDGenderMult);
	fprintf(printFile, "\nProbHCCToESLD\tHIV_Neg");
	for(j = 0; j < HBV_AGE_CAT_NUM; j++){
		fprintf(printFile, "\t%lf", hbvInputs.hivNegHCCtoESLD[j]);
	}
	for (i = CD4_NUM_STRATA - 1; i >= 0; --i) {
		fprintf(printFile, "\nProbHCCToESLD\t%s", CD4_STRATA_STRS[i]);
		for(j = 0; j < HBV_AGE_CAT_NUM; j++){
			fprintf(printFile, "\t%lf", hbvInputs.hivPosHCCtoESLD[i][j]);
		}
	}
	fprintf(printFile, "\nHCCToESLDRateMultMale\t%lf", hbvInputs.HCCtoESLDGenderMult);
	fprintf(printFile, "\nHepFlareProb\tHIV_Neg");
	for(j = 0; j < HBV_POS_NUM; j++){
		fprintf(printFile, "\t%lf", hbvInputs.probHepFlareHIVNeg[j]);
	}
	for (i = CD4_NUM_STRATA - 1; i >= 0; --i) {
		fprintf(printFile, "\nHepFlareProb\t%s", CD4_STRATA_STRS[i]);
		for(j = 0; j < HBV_POS_NUM; j++){
			fprintf(printFile, "\t%lf", hbvInputs.probHepFlareHIVPos[i][j]);
		}
	}
	fprintf(printFile, "\nFlareDuration\t%lf\t%lf", hbvInputs.meanFlareDuration, hbvInputs.flareDurationSD);

	fprintf(printFile, "\nObsvFlareProb\tNoFlare");
	for(i = 0; i < HBV_NUM_STATES; i++){
		fprintf(printFile, "\t%lf", hbvInputs.probFalseObservedFlare[i]);
	}	
	fprintf(printFile, "\nObsvFlareProb\tHasFlare");
	for(i = HBV_STATE_NO_FIB; i < HBV_NUM_STATES-1; i++){
		fprintf(printFile, "\t%lf", hbvInputs.probTrueObservedFlare[i]);
	}	

	fprintf(printFile, "\nHepFlareMortProb\tHIV_Neg");
	for(j = 0; j < HBV_POS_NUM; j++){
		fprintf(printFile, "\t%lf", hbvInputs.probDeathHepFlareHIVNeg[j]);
	}
	for (i = CD4_NUM_STRATA - 1; i >= 0; --i) {
		fprintf(printFile, "\nHepFlareMortProb\t%s", CD4_STRATA_STRS[i]);
		for(j = 0; j < HBV_POS_NUM; j++){
			fprintf(printFile, "\t%lf", hbvInputs.probDeathHepFlareHIVPos[i][j]);
		}
	}

	fprintf(printFile, "\nHBVMortProb\tHIV_Neg");
	for(j = 0; j < HBV_POS_NUM; j++){
		fprintf(printFile, "\t%lf", hbvInputs.probHBVDeathHIVNeg[j]);
	}	

	for (i = CD4_NUM_STRATA - 1; i >= 0; --i) {
		fprintf(printFile, "\nHBVMortProb\t%s", CD4_STRATA_STRS[i]);
		for(j = 0; j < HBV_POS_NUM; j++){
			fprintf(printFile, "\t%lf", hbvInputs.probHBVDeathHIVPos[i][j]);
		}
	}

	fprintf(printFile, "\nHBsAgLossProbOffTreat\t%lf", hbvInputs.probHBsAgLossOffTreatment);
	fprintf(printFile, "\nHBsAgLossMult_DuringFlare\t%lf", hbvInputs.hbsAgLossRateMultHepFlare);
	fprintf(printFile, "\nHBsAgLossFlareMultDecay\t%d", hbvInputs.decayPeriodHBsAgLossRateMult);
	fprintf(printFile, "\nDecayExponent_HBsAgLossMult\t%lf", hbvInputs.decayExponentHBsAgLossMult);

	fprintf(printFile, "\nCostsHBVUntreated");
	for(i = 1; i < HBV_NUM_STATES; i++){
		fprintf(printFile, "\t%lf", hbvInputs.costUntreatedHBV[i]);
	}
	fprintf(printFile, "\nCostsTreatedHBV\tStage1");
	for(i = 1; i < HBV_NUM_STATES; i++){
		fprintf(printFile, "\t%lf", hbvInputs.costTreatedHBV[i][0]);
	}	
	fprintf(printFile, "\nCostsTreatedHBV\tStage2");
	for(i = 1; i < HBV_NUM_STATES; i++){
		fprintf(printFile, "\t%lf", hbvInputs.costTreatedHBV[i][1]);
	}	
	fprintf(printFile, "\nCostsHepFlareUntreated\t%lf", hbvInputs.costHepFlareUntreated);
	fprintf(printFile, "\nCostsHepFlareTreated\t%lf\t%lf", hbvInputs.costHepFlareTreated[0], hbvInputs.costHepFlareTreated[1]);
	fprintf(printFile, "\nCostsDeathHBV");
	for(i = 0; i < HBV_POS_NUM; i++){
		fprintf(printFile, "\t%lf", hbvInputs.costHBVDeath[i]);
	}
	fprintf(printFile, "\nCostsDeathHepFlare\t%lf", hbvInputs.costHepFlareDeath);
	fprintf(printFile, "\nQoLModCirr\t%lf", hbvInputs.cirrhosisQoLMod);
	fprintf(printFile, "\nQoLModHCC\t%lf", hbvInputs.HCCQoLMod);
	fprintf(printFile, "\nQoLModESLD\t%lf", hbvInputs.ESLDQoLMod);
	fprintf(printFile, "\nQoLModCirrDeath\t%lf", hbvInputs.cirrhosisDeathQoLMod);
	fprintf(printFile, "\nQoLModHCCDeath\t%lf", hbvInputs.HCCDeathQoLMod);
	fprintf(printFile, "\nQoLModESLDDeath\t%lf", hbvInputs.ESLDDeathQoLMod);

	// HBV Diagnostics tab
	fprintf(printFile, "\nEnableHBVDiagnostics\t%d",(int) hbvInputs.enableHBVDiagnostics);
	fprintf(printFile, "\nHBVDiagInitPolicyAndOr\t%d", (int) hbvInputs.HBVDiagnosticsInitPoliciesUseOrEvaluation);

	fprintf(printFile, "\nHBVDiagInitPolicy" );
	for (i = 0; i < HBV_DIAG_INIT_POLICY_NUM; i++){
		fprintf(printFile, "\t%d", (int) hbvInputs.HBVDiagnosticsInitPolicies[i]);
	}
	fprintf(printFile, "\nHBVDiagInitHepFlareProb\t%lf", hbvInputs.HBVDiagnosticsInitObsvFlareProb) ;
	fprintf(printFile, "\nHBVDiagInitWithOIProb\t%lf", hbvInputs.HBVDiagnosticsInitObsvOIProb) ;
	fprintf(printFile, "\nHBVDiagInitCD4Bounds\t%lf\t%lf", hbvInputs.HBVDiagnosticsInitCD4Bounds[0], hbvInputs.HBVDiagnosticsInitCD4Bounds[1]) ;
	fprintf(printFile, "\nHBVDiagProbIntvlTestingProgram\t%lf\t%lf", hbvInputs.HBVDiagnosticsIntvlTestEligibleProb[0], hbvInputs.HBVDiagnosticsIntvlTestEligibleProb[1]) ;
	fprintf(printFile, "\nHBVDiagTestIntvlMths" );
	fprintf(printFile, "\t%d\t%d", hbvInputs.HBVDiagnosticsIntvlTestOfferFreq[0], hbvInputs.HBVDiagnosticsIntvlTestOfferFreq[1]);
	fprintf(printFile, "\nHBVDiagMinMths" );
	fprintf(printFile, "\t%d", hbvInputs.HBVDiagnosticsInitMinMths) ;
	fprintf(printFile, "\nHBVDiagProbLinkToCare");
	for(i = HBV_STATE_NO_FIB; i < HBV_STATE_HBSAG_LOSS; i++){
		fprintf(printFile, "\t%lf", hbvInputs.probLinkToHBVCareAtDiag[i]);
	}
	fprintf(printFile, "\nHBVDiagRTCForHIVAtLinkage\t%d", (int) hbvInputs.rtcForHIVAtHBVLinkage);
	fprintf(printFile, "\nHBVDiagProbHIVDetAtLinkage\t%lf\t%lf", hbvInputs.probHIVDetectAtHBVLinkage[0], hbvInputs.probHIVDetectAtHBVLinkage[1]);
	fprintf(printFile, "\nHBVDiagProbHIVCareAtDet\t%lf\t%lf", hbvInputs.probHIVLinkageAtHBVDetect[0], hbvInputs.probHIVLinkageAtHBVDetect[1]);
	fprintf(printFile, "\nHBVDiagProbPrEPAtLinkage\t%lf\t%lf", hbvInputs.probStartPrEPAtHBVLinkage[0], hbvInputs.probStartPrEPAtHBVLinkage[1]);
	fprintf(printFile, "\nHBVDiagStartInCare\tHIV_Neg");
	for(i = 0; i < HBV_POS_NUM; i++){
		fprintf(printFile, "\t%lf", hbvInputs.probHBVCareAtInitHIVNeg[i]);
	}
	fprintf(printFile, "\nHBVDiagStartInCare\tHIV_Pos");
	for(i = 0; i < HBV_POS_NUM; i++){
		fprintf(printFile, "\t%lf", hbvInputs.probHBVCareAtInitHIVPos[i]);
	}
	fprintf(printFile, "\nHBVTestSensitivity\t%lf", hbvInputs.HBVTestSensitivityHIVNeg);
	for (i = CD4_NUM_STRATA - 1; i >= 0; --i) {
		fprintf(printFile, "\t%lf", hbvInputs.HBVTestSensitivityHIVPos[i]);
	}	
	fprintf(printFile, "\nHBVTestSpecificity\t%lf", hbvInputs.HBVTestSpecificityHIVNeg);
	for (i = CD4_NUM_STRATA - 1; i >= 0; --i) {
		fprintf(printFile, "\t%lf", hbvInputs.HBVTestSpecificityHIVPos[i]);
	}	
	fprintf(printFile, "\nHBVTestProbAccept\t%lf", hbvInputs.probAcceptHBVTestHIVNeg);
	for (i = CD4_NUM_STRATA - 1; i >= 0; --i) {
		fprintf(printFile, "\t%lf", hbvInputs.probAcceptHBVTestHIVPos[i]);
	}	
	fprintf(printFile, "\nHBVTestProbPickup\t%lf", hbvInputs.probHBVTestResultPickup);
	fprintf(printFile, "\nHBVStateTestProb\t%lf", hbvInputs.probHBVStateTestingHIVNeg);
	for (i = CD4_NUM_STRATA - 1; i >= 0; --i) {
		fprintf(printFile, "\t%lf", hbvInputs.probHBVStateTestingHIVPos[i]);
	}	
	fprintf(printFile, "\nHBVTestCost\t%lf", hbvInputs.costHBVTest);
	fprintf(printFile, "\nHBVTestAfterLinkage\t%d", (int) hbvInputs.useHBVTestAfterLinkage);
	fprintf(printFile, "\nHBVStateTestSensitivity");
	for(i = 0; i < HBV_NUM_STATE_TESTS; i++){
		fprintf(printFile, "\t%lf", hbvInputs.HBVStateTestSensitivity[i]);
	}
	fprintf(printFile, "\nHBVStateTestSpecificity");
	for(i = 0; i < HBV_NUM_STATE_TESTS; i++){
		fprintf(printFile, "\t%lf", hbvInputs.HBVStateTestSpecificity[i]);
	}
	fprintf(printFile, "\nHBVStateTestProbPickup\t%lf", hbvInputs.probHBVStateTestResultPickup);
	fprintf(printFile, "\nHBVStateTestMthsToPickup\t%lf\t%lf", hbvInputs.mthsToHBVStateTestResultPickupMean, hbvInputs.mthsToHBVStateTestResultPickupSD);
	fprintf(printFile, "\nHBVStateTestCost");
	for(i = 0; i < HBV_NUM_STATE_TESTS; i++){
		fprintf(printFile, "\t%lf", hbvInputs.costHBVStateTest[i]);
	}
	//HBVTreatment tab
	fprintf(printFile, "\nPrEPHasHBVEfficacy\t%d", (int) hbvInputs.PrEPHasHBVEfficacy);
	fprintf(printFile, "\nARTLineHasHBVEfficacy");
	for(i = 0; i < ART_NUM_LINES; ++i){
		fprintf(printFile, "\t%d", (int) hbvInputs.ARTRegimenHasHBVEfficacy[i]);
	}
	
	fprintf(printFile, "\nProvideTreatment");
	for(i = 0; i < HBV_POS_NUM; i++){
		fprintf(printFile, "\t%d", (int) hbvInputs.provideHBVTreatment[i]);
	}
	fprintf(printFile, "\nProbTreatmentLine\tNoFib");
	for(i = 0; i < HBV_REGIMENS_NUM; i++){
		fprintf(printFile, "\t%lf", hbvInputs.probTreatmentLine[HBV_POS_NO_FIB][i]);
	}
	fprintf(printFile, "\nProbTreatmentLine\tFib");
	for(i = 0; i < HBV_REGIMENS_NUM; i++){
		fprintf(printFile, "\t%lf", hbvInputs.probTreatmentLine[HBV_POS_FIB][i]);
	}
	fprintf(printFile, "\nProbTreatmentLine\tCirr");
	for(i = 0; i < HBV_REGIMENS_NUM; i++){
		fprintf(printFile, "\t%lf", hbvInputs.probTreatmentLine[HBV_POS_CIRRHOSIS][i]);
	}
	fprintf(printFile, "\nProbTreatmentLine\tHCC");
	for(i = 0; i < HBV_REGIMENS_NUM; i++){
		fprintf(printFile, "\t%lf", hbvInputs.probTreatmentLine[HBV_POS_HCC][i]);
	}
	fprintf(printFile, "\nProbTreatmentLine\tESLD");
	for(i = 0; i < HBV_REGIMENS_NUM; i++){
		fprintf(printFile, "\t%lf", hbvInputs.probTreatmentLine[HBV_POS_ESLD][i]);
	}
	fprintf(printFile, "\nUseHBVLTFU\t%d", (int) hbvInputs.useHBVLTFU);
	fprintf(printFile, "\nIntegratedHBVClinic\t%d", (int) hbvInputs.integratedHBVHIVClinic);

	for(i = 0; i < 2; ++i){
		fprintf(printFile, "\nProbHBVLTFU_T%d", i+1);
		for(j = 0; j < HBV_NUM_STATES + 1; ++j){
			fprintf(printFile, "\t%lf", hbvInputs.probHBVLTFU[i][j]);
		}
	}
	fprintf(printFile, "\nMinMonthsHBVLTFU\t%d", hbvInputs.minMonthsHBVLTFU);
	fprintf(printFile, "\nHBVLTFUStages\t%d\t%d", hbvInputs.HBVLTFUStageBounds[0], hbvInputs.HBVLTFUStageBounds[1]);
	
	for(i = 0; i < 3; ++i){
		fprintf(printFile, "\nProbHBVRTC_T%d", i+1);
		for(j = 0; j < HBV_NUM_STATES + 1; ++j){
			fprintf(printFile, "\t%lf", hbvInputs.probHBVRTC[i][j]);
		}
	}
	//Drugs with efficacy against HBV
	const int txIndices[HBV_NUM_TREATMENTS] = {5, 0, 1, 2, 3, 4, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15};
	for (i = 0; i < HBV_NUM_TREATMENTS; i++) {
		// Adjusting for the fact that the input sheet shows PrEP and ART before the 5 regimens but our enum has them at the end for ease of access
		int txType = txIndices[i];

		HBVInputs::HBVTreatment &hbvTreat = hbvInputs.HBVTreatments[txType];
		fprintf(printFile, "\n%sStage1Duration", HBV_TREAT_TYPE_STRS[txType]);
		fprintf(printFile, "\t%d", hbvTreat.stage1Duration);
		fprintf(printFile, "\n%sCosts\t%lf\t%lf", HBV_TREAT_TYPE_STRS[txType], hbvTreat.costInitial, hbvTreat.costMonthly);
		fprintf(printFile, "\n%sInfectionMult\tStage1\t%lf", HBV_TREAT_TYPE_STRS[txType], hbvTreat.rateMultHBVInfectionHIVNeg[0]);
		for (j = CD4_NUM_STRATA - 1; j >= 0; --j) {
			fprintf(printFile, "\t%lf", hbvTreat.rateMultHBVInfectionHIVPos[j][0]);
		}
		fprintf(printFile, "\n%sInfectionMult\tStage2\t%lf", HBV_TREAT_TYPE_STRS[txType], hbvTreat.rateMultHBVInfectionHIVNeg[1]);
		for (j = CD4_NUM_STRATA - 1; j >= 0; --j) {
			fprintf(printFile, "\t%lf", hbvTreat.rateMultHBVInfectionHIVPos[j][1]);
		}
		
		fprintf(printFile, "\n%sFibMult\t%lf\t%lf", HBV_TREAT_TYPE_STRS[txType], hbvTreat.noFibToFibTreatMult[0], hbvTreat.noFibToFibTreatMult[1]);
		fprintf(printFile, "\n%sFibToCirrMult\t%lf\t%lf", HBV_TREAT_TYPE_STRS[txType], hbvTreat.fibToCirrTreatMult[0], hbvTreat.fibToCirrTreatMult[1]);
		fprintf(printFile, "\n%sFibToHCCMult\t%lf\t%lf", HBV_TREAT_TYPE_STRS[txType], hbvTreat.fibToHCCTreatMult[0], hbvTreat.fibToHCCTreatMult[1]);
		fprintf(printFile, "\n%sCirrToESLDMult\t%lf\t%lf", HBV_TREAT_TYPE_STRS[txType], hbvTreat.cirrhosisToESLDTreatMult[0], hbvTreat.cirrhosisToESLDTreatMult[1]);
		fprintf(printFile, "\n%sHCCToESLDMult\t%lf\t%lf", HBV_TREAT_TYPE_STRS[txType], hbvTreat.HCCtoESLDTreatMult[0], hbvTreat.HCCtoESLDTreatMult[1]);

		fprintf(printFile, "\n%sHepFlareMult_T1\tHIV_Neg", HBV_TREAT_TYPE_STRS[txType]);
		for(j = 0; j < HBV_POS_NUM; j++){
			fprintf(printFile, "\t%lf", hbvTreat.treatMultHepFlareHIVNeg[j][0]);
		}
		for (j = CD4_NUM_STRATA - 1; j >= 0; --j) {
			fprintf(printFile, "\n%sHepFlareMult_T1\t%s", HBV_TREAT_TYPE_STRS[txType], CD4_STRATA_STRS[j]);
			for(int k = 0; k < HBV_POS_NUM; ++k){
				fprintf(printFile, "\t%lf", hbvTreat.treatMultHepFlareHIVPos[j][k][0]);
			}
		}

		fprintf(printFile, "\n%sHepFlareMult_T2\tHIV_Neg", HBV_TREAT_TYPE_STRS[txType]);
		for(j = 0; j < HBV_POS_NUM; j++){
			fprintf(printFile, "\t%lf", hbvTreat.treatMultHepFlareHIVNeg[j][1]);
		}
		for (j = CD4_NUM_STRATA - 1; j >= 0; --j) {
			fprintf(printFile, "\n%sHepFlareMult_T2\t%s", HBV_TREAT_TYPE_STRS[txType], CD4_STRATA_STRS[j]);
			for(int k = 0; k < HBV_POS_NUM; ++k){
				fprintf(printFile, "\t%lf", hbvTreat.treatMultHepFlareHIVPos[j][k][1]);
			}
		}	

		fprintf(printFile, "\n%sInterruptMult\tHepFlare", HBV_TREAT_TYPE_STRS[txType]);
		for(j = 0; j < HBV_POS_NUM; ++j){
			fprintf(printFile, "\t%lf", hbvTreat.treatInterruptFlareMult[j]);
		}
		fprintf(printFile, "\n%sInterruptMultDecay\tHepFlare", HBV_TREAT_TYPE_STRS[txType]);
		for(j = 0; j < HBV_POS_NUM; ++j){
			fprintf(printFile, "\t%d", hbvTreat.treatInterruptDecayPeriod[j]);
		}
		fprintf(printFile, "\n%sDecayExponent_InterruptMult\t%lf", HBV_TREAT_TYPE_STRS[txType], hbvTreat.decayExponentFlareMult);
		fprintf(printFile, "\n%sMthsToFlareRisk\t%d", HBV_TREAT_TYPE_STRS[txType], hbvTreat.minMthsToFlareRisk);

		fprintf(printFile, "\n%sHepFlareMortMult\t%lf\t%lf", HBV_TREAT_TYPE_STRS[txType], hbvTreat.treatMultHepFlareMort[0], hbvTreat.treatMultHepFlareMort[1]);
		
		fprintf(printFile, "\n%sHBVMortMult\tHIV_Neg\t%lf\t%lf", HBV_TREAT_TYPE_STRS[txType], hbvTreat.treatMultHBVMortHIVNeg[0], hbvTreat.treatMultHBVMortHIVNeg[1]) ;
		for (j = CD4_NUM_STRATA - 1; j >= 0; --j) {
			fprintf(printFile, "\n%sHBVMortMult\t%s\t%lf\t%lf", HBV_TREAT_TYPE_STRS[txType], CD4_STRATA_STRS[j], hbvTreat.treatMultHBVMortHIVPos[j][0], hbvTreat.treatMultHBVMortHIVPos[j][1]);
		}
		fprintf(printFile, "\n%sHBsAgLossProb\t%lf\t%lf", HBV_TREAT_TYPE_STRS[txType], hbvTreat.probHBsAgLossOnTreatment[0], hbvTreat.probHBsAgLossOnTreatment[1]);
	}
	//HBV treatment regimen toxicity
	for (int regNum = 0; regNum < HBV_REGIMENS_NUM; regNum++) {
		HBVInputs::HBVTreatmentToxicity &toxHBVTreat = hbvInputs.HBVTreatTox[regNum];
		fprintf(printFile, "\n%sToxProbStageBounds\t%d\t%d", HBV_TREAT_TYPE_STRS[regNum], toxHBVTreat.toxicityProbStageBounds[0], toxHBVTreat.toxicityProbStageBounds[1]);
		fprintf(printFile, "\n%sMonthlyToxProb\tMajor", HBV_TREAT_TYPE_STRS[regNum]);
		for( i = 0; i < 3; i++){
			fprintf(printFile, "\t%lf", toxHBVTreat.majorToxicityProb[i]);
		}
		fprintf(printFile, "\n%sMonthlyToxProb\tMinor", HBV_TREAT_TYPE_STRS[regNum]);
		for( i = 0; i < 3; i++){
			fprintf(printFile, "\t%lf", toxHBVTreat.minorToxicityProb[i]);
		}
		fprintf(printFile, "\n%sToxDurationMean\t%lf\t%lf", HBV_TREAT_TYPE_STRS[regNum], toxHBVTreat.majorToxDurationMean, toxHBVTreat.minorToxDurationMean);
		fprintf(printFile, "\n%sToxDurationSD\t%lf\t%lf", HBV_TREAT_TYPE_STRS[regNum], toxHBVTreat.majorToxDurationSD, toxHBVTreat.minorToxDurationSD);
		fprintf(printFile, "\n%sToxStopsAtRegimenStop\t%d\t%d", HBV_TREAT_TYPE_STRS[regNum], (int) toxHBVTreat.majToxStopsAtTreatmentStop, toxHBVTreat.minToxStopsAtTreatmentStop);
		fprintf(printFile, "\n%sToxCosts\t%lf\t%lf", HBV_TREAT_TYPE_STRS[regNum], toxHBVTreat.majorToxCost, toxHBVTreat.minorToxCost);
		fprintf(printFile, "\n%sToxQoL\t%lf\t%lf", HBV_TREAT_TYPE_STRS[regNum], toxHBVTreat.majorToxQoLMod, toxHBVTreat.minorToxQoLMod);
		fprintf(printFile, "\n%sMajToxDeathProb\t%lf", HBV_TREAT_TYPE_STRS[regNum], toxHBVTreat.probDeathMajorToxicity);
		fprintf(printFile, "\n%sSwitchAtMajorToxToLine\t%d", HBV_TREAT_TYPE_STRS[regNum], toxHBVTreat.nextLineAfterTox);
	}	
	
} /* end printHBVInputs */

/* printQOLInputs prints data from the QOL tab of the input sheet */
void SimContext::printQOLInputs(FILE* printFile) {
	int i, j;

	for ( j = 0; j < HIST_EXT_NUM; ++j ) {
		if (j == HIST_EXT_MILD){
			continue;
		}
		else{
		fprintf(printFile, "\nQOLRoutine\t%s", HIST_OI_CATS_STRS[j] );
			for ( i = CD4_NUM_STRATA - 1; i >= 0; --i )
				fprintf(printFile, "\t%lf", qolInputs.routineCareQOL[i][j]);
		}
	}
	
	fprintf(printFile, "\nQOLAcuteOI");
	for ( i = 0; i < OI_NUM; ++i )
		fprintf(printFile, "\t%lf", qolInputs.acuteOIQOL[i]);
	fprintf(printFile, "\nQOLDeath");
	for ( i = 0; i < DTH_NUM_CAUSES_BASIC; ++i )
		fprintf(printFile, "\t%lf", qolInputs.deathBasicQOL[i]);

	fprintf(printFile, "\nQOLBackgroundMale");
	for (i = 0; i < AGE_YRS; i++) {
		fprintf(printFile, "\t%lf", qolInputs.backgroundQOL[GENDER_MALE][i]);
	}
	fprintf(printFile, "\nQOLBackgroundFemale");
	for (i = 0; i < AGE_YRS; i++) {
		fprintf(printFile, "\t%lf", qolInputs.backgroundQOL[GENDER_FEMALE][i]);
	}
	fprintf(printFile, "\nQOLCalculationType\t%d", (int) qolInputs.QOLCalculationType);
} /* end printQOLInputs */

/* printHIVTestInputs prints data from the HIVTest tab of the input sheet */
void SimContext::printHIVTestInputs(FILE* printFile) {
	int i, j, k;
	fprintf(printFile, "\nEnableHIVtest\t%d", (int) testingInputs.enableHIVTesting );
	fprintf(printFile, "\nHIVtestAvail\t%d", (int) testingInputs.HIVTestAvailable);
	fprintf(printFile, "\nPrEPEnable\t%d", (int) testingInputs.enablePrEP);
	fprintf(printFile, "\nCD4testAvail\t%d", (int) testingInputs.CD4TestAvailable);
	fprintf(printFile, "\nAltStopRuleEnable\t%d", (int) testingInputs.useAlternateStoppingRule);
	fprintf(printFile, "\nAltStopRuleTotHIV\t%ld", testingInputs.totalCohortsWithHIVPositiveLimit );
	fprintf(printFile, "\nAltStopRuleTotCohort\t%ld", testingInputs.totalCohortsLimit );

	fprintf(printFile, "\nIncidenceAgeBins\tEndYr");
	for (i = 0; i < AGE_CAT_HIV_INC; ++i) {
		fprintf(printFile, "\t%d", testingInputs.HIVIncAgeBounds[i]);
	}

	fprintf(printFile, "\nHIVdistNeg\t%lf", testingInputs.initialHIVDistribution[HIV_INF_NEG]);
	fprintf(printFile, "\nHIVdistPosAcute\t%lf", testingInputs.initialHIVDistribution[HIV_INF_ACUTE_SYN]);
	fprintf(printFile, "\nHIVdistPosChr\t%lf", testingInputs.initialHIVDistribution[HIV_INF_ASYMP_CHR_POS]);
	fprintf(printFile, "\nHIVNegRiskDist\t%lf\t%lf", testingInputs.initialRiskDistribution[HIV_BEHAV_HI], testingInputs.initialRiskDistribution[HIV_BEHAV_LO]);

	fprintf(printFile, "\nHIVacuteCD4dist\t%lf\t%lf", testingInputs.initialAcuteCD4DistributionMean, testingInputs.initialAcuteCD4DistributionStdDev);

	fprintf(printFile, "\nHIVacuteHVLdist\tOffPrEP");
	for (i = HVL_NUM_STRATA - 1; i >= HVL_VLO; --i){
		fprintf(printFile, "\t%lf", testingInputs.initialAcuteHVLDistribution[0][5][i]);
	}
	fprintf(printFile, "\nHIVacuteHVLdist\tOnPrEP");
	for (i = HVL_NUM_STRATA - 1; i >= HVL_VLO; --i){
		fprintf(printFile, "\t%lf", testingInputs.initialAcuteHVLDistribution[1][5][i]);
	}

	fprintf(printFile, "\nHIVmthIncidMale\thiRisk");
	for (i = 0; i < AGE_CAT_HIV_INC; ++i) {
		fprintf(printFile, "\t%lf", testingInputs.probHIVInfection[GENDER_MALE][i][HIV_BEHAV_HI]);
	}
	fprintf(printFile, "\nHIVmthIncidMale\tloRisk");
	for (i = 0; i < AGE_CAT_HIV_INC; ++i) {
		fprintf(printFile, "\t%lf", testingInputs.probHIVInfection[GENDER_MALE][i][HIV_BEHAV_LO]);
	}
	fprintf(printFile, "\nHIVmthIncidFemale\thiRisk");
	for (i = 0; i < AGE_CAT_HIV_INC; ++i) {
		fprintf(printFile, "\t%lf", testingInputs.probHIVInfection[GENDER_FEMALE][i][HIV_BEHAV_HI]);
	}
	fprintf(printFile, "\nHIVmthIncidFemale\tloRisk");
	for (i = 0; i < AGE_CAT_HIV_INC; ++i) {
		fprintf(printFile, "\t%lf", testingInputs.probHIVInfection[GENDER_FEMALE][i][HIV_BEHAV_LO]);
	}
	fprintf(printFile, "\nIndetResultIncMult\t%lf", testingInputs.indetResultIncRateMult);
	fprintf(printFile, "\nUseHIVIncidReductionMult\t%d", (int) testingInputs.useHIVIncReductionMult);
	fprintf(printFile, "\nHIVIncidReductionMult");
	for (i = 0; i < INC_REDUC_PERIODS_NUM; i++) {
		fprintf(printFile, "\t%lf", testingInputs.HIVIncReducMultipliers[i]);
	}

	fprintf(printFile, "\nHIVIncidReductionMultBounds");
	for (i = 1; i < INC_REDUC_PERIODS_NUM; i++) {
		fprintf(printFile, "\t%d", testingInputs.HIVIncReducStageBounds[i]);
	}

	fprintf(printFile, "\nMthsAcuteToChrHIV\t%d", testingInputs.monthsFromAcuteToChronic);
	fprintf(printFile, "\nMeanCD4ChgAtChrHIVTrans");
	for (i = HVL_NUM_STRATA - 1; i >= 0; --i)
		fprintf(printFile, "\t%lf", testingInputs.CD4ChangeAtChronicHIVMean[i]);
	fprintf(printFile, "\nSDevCD4ChgAtChrHIVTrans");
	for (i = HVL_NUM_STRATA - 1; i >= 0; --i)
		fprintf(printFile, "\t%lf", testingInputs.CD4ChangeAtChronicHIVStdDev[i]);
	for (i = HVL_NUM_STRATA - 1; i >= 0; --i) {
		fprintf(printFile, "\nHVLDistribAtChrHIVTrans\t%s", HVL_STRATA_STRS[i]);
		for ( j = HVL_NUM_STRATA - 1; j >= 0; --j )
			fprintf(printFile, "\t%lf", testingInputs.HVLDistributionAtChronicHIV[i][j]);
	}

	fprintf(printFile, "\nHIVdetectAcute\t%lf", testingInputs.probHIVDetectionInitial[HIV_POS_ACUTE_SYN]);
	fprintf(printFile, "\nHIVdetectAsympChr\t%lf", testingInputs.probHIVDetectionInitial[HIV_POS_ASYMP_CHR_POS]);
	fprintf(printFile, "\nHIVdetectSympChr\t%lf", testingInputs.probHIVDetectionInitial[HIV_POS_SYMP_CHR_POS]);
	fprintf(printFile, "\nHIVProbDetAtOI");
	for (i = 0; i < OI_NUM; ++i) {
		fprintf(printFile, "\t%lf", testingInputs.probHIVDetectionWithOI[i]);
	}
	fprintf(printFile, "\nHIVProbLinkAtOIDet");
	for (i = 0; i < OI_NUM; ++i) {
		fprintf(printFile, "\t%lf", testingInputs.probLinkToCareWithOIDet[i]);
	}

	fprintf(printFile, "\nHIVundetCD4Cost");
	for (i = CD4_NUM_STRATA - 1; i >= 0; --i)
		fprintf(printFile, "\t%lf", testingInputs.monthCostHIVUndetected[i]);
	fprintf(printFile, "\nHIVundetCD4QOL");
	for (i = CD4_NUM_STRATA - 1; i >= 0; --i)
		fprintf(printFile, "\t%lf", testingInputs.monthQOLHIVUndetected[i]);	

	fprintf(printFile, "\nHIVnegDthCost\t%lf", testingInputs.deathCostHIVNegative);
	fprintf(printFile, "\nHIVundetHIVDthCost\t%lf", testingInputs.HIVDeathCostHIVUndetected);
	fprintf(printFile, "\nHIVundetBgMortDthCost\t%lf", testingInputs.backgroundMortDeathCostHIVUndetected);

	fprintf(printFile, "\nHIVnegDthQOL\t%lf", testingInputs.deathQOLHIVNegative);
	fprintf(printFile, "\nHIVundetHIVDthQOL\t%lf", testingInputs.HIVDeathQOLHIVUndetected);
	fprintf(printFile, "\nHIVundetBgMortDthQOL\t%lf", testingInputs.backgroundMortDeathQOLHIVUndetected);

	// print out PrEP inputs
	fprintf(printFile, "\nPrEPInitDist");
	for (i = 0; i < HIV_BEHAV_NUM; ++i)
		fprintf( printFile, "\t%lf", testingInputs.PrEPInitialDistribution[i]);
	
	fprintf(printFile, "\nPrEPJoinAfterRollout");
	for (i = 0; i < HIV_BEHAV_NUM; ++i){
		fprintf( printFile, "\t%d", (int) testingInputs.PrEPAfterRollout[i]);
	}

	fprintf(printFile, "\nPrEPCoverage" );
	for (i = 0; i < HIV_BEHAV_NUM; ++i)
		fprintf(printFile, "\t%lf", testingInputs.PrEPCoverage[i]);
	fprintf(printFile, "\nPrEPDuration" );
	for (i = 0; i < HIV_BEHAV_NUM; ++i)
		fprintf(printFile, "\t%d", testingInputs.PrEPRolloutDuration[i]);
	fprintf(printFile, "\nPrEPShape" );
	for (i = 0; i < HIV_BEHAV_NUM; ++i)
		fprintf( printFile, "\t%lf", testingInputs.PrEPShape[i]);
	fprintf(printFile, "\nPrEPDoseDuration\t%d", testingInputs.doseFreqPrEP);
	fprintf(printFile, "\nPrEPDecayPeriod\t%d", testingInputs.decayPeriodPrEP);
	fprintf(printFile, "\nPrEPHIVtestFreq" );
	for (i = 0; i < HIV_BEHAV_NUM; ++i)
		fprintf( printFile, "\t%d", testingInputs.PrEPHIVTestFreq[i]);
	fprintf(printFile, "\nPrEPHIVtestAcceptProb" );
	for (int i = 0; i < HIV_BEHAV_NUM; ++i)
		fprintf( printFile, "\t%lf", testingInputs.PrEPHIVTestAcceptProb[i]);
	
    fprintf(printFile, "\nPrEPStartupCost" );
	for (i = 0; i < HIV_BEHAV_NUM; ++i)
		fprintf( printFile, "\t%lf", testingInputs.costPrEPInitial[i]);
	fprintf(printFile, "\nPrEPRoutineCost" );
	for (i = 0; i < HIV_BEHAV_NUM; ++i)
		fprintf( printFile, "\t%lf", testingInputs.costPrEPRoutine[i]);
	fprintf(printFile, "\nPrEPQoLMod" );
	for (i = 0; i < HIV_BEHAV_NUM; ++i)
		fprintf( printFile, "\t%lf", testingInputs.PrEPQOL[i]);
	fprintf(printFile, "\nPrepCostOutcomes");
	for (i = 0; i < 2; ++i)
		fprintf( printFile, "\t%lf", testingInputs.responseThresholdPrEP[PREP_OUTCOME_COST][i]);
	fprintf(printFile, "\t%lf", testingInputs.propPrepCostNonResponders);
	
	fprintf(printFile, "\nPrepPropRespBaseline\t%lf\t%lf", testingInputs.prepAdherenceBaselineLogitMean, testingInputs.prepAdherenceBaselineLogitStdDev);
	fprintf(printFile, "\nPrepPropRespFemale\t%lf", testingInputs.prepAdherenceFemale);
	fprintf(printFile, "\nPrepPropRespHiRisk\t%lf", testingInputs.prepAdherenceHighRisk);
	fprintf(printFile, "\nPrepPropRespAge" );
	for (i = 0; i < AGE_CAT_HIV_INC; ++i) {
		fprintf(printFile, "\t%lf", testingInputs.prepAdherenceAge[i]);
	}
	
	fprintf(printFile, "\nPrepIncidMale\thiRisk" );
	for (i = 0; i < AGE_CAT_HIV_INC; ++i) {
		fprintf( printFile, "\t%lf", testingInputs.PrEPIncidence[GENDER_MALE][i][HIV_BEHAV_HI]);
	}
	fprintf(printFile, "\nPrepIncidMale\tloRisk" );
	for (i = 0; i < AGE_CAT_HIV_INC; ++i) {
		fprintf( printFile, "\t%lf", testingInputs.PrEPIncidence[GENDER_MALE][i][HIV_BEHAV_LO]);
	}
	
	fprintf(printFile, "\nPrepIncidFemale\thiRisk" );
	for (i = 0; i < AGE_CAT_HIV_INC; ++i) {
		fprintf( printFile, "\t%lf", testingInputs.PrEPIncidence[GENDER_FEMALE][i][HIV_BEHAV_HI]);
	}
	fprintf(printFile, "\nPrepIncidFemale\tloRisk" );
	for (i = 0; i < AGE_CAT_HIV_INC; ++i) {
		fprintf( printFile, "\t%lf", testingInputs.PrEPIncidence[GENDER_FEMALE][i][HIV_BEHAV_LO]);
	}

	fprintf(printFile, "\nPrepEffOutcomes");
	for (i = 0; i < 2; ++i){
		fprintf( printFile, "\t%lf", testingInputs.responseThresholdPrEP[PREP_OUTCOME_EFF][i]);
	}
	fprintf(printFile, "\t%lf", testingInputs.responseExponentPrEPEff);

	fprintf(printFile, "\nPrepDecayDecrement\t%lf\t%lf", testingInputs.decayDecrementMean, testingInputs.decayDecrementStdDev);

	fprintf(printFile, "\nPrepResist\t%lf\t%lf", testingInputs.responseThresholdPrEP[PREP_OUTCOME_RESIST][0], testingInputs.prepResistancePenalty);
	fprintf(printFile, "\nPropEligibleForINSTI\t%lf", testingInputs.propINSTIEligible);
	
	const char *prepPTRStrs[PREP_HET_NUM_STRATA] = {
		"PTR_vlo", "PTR_lo", "PTRmlo", "PTRmed", "PTRmhi", "PTR_hi", "PTRvhi"
	};
	fprintf(printFile, "\nPrepPropRespStrata");
	for (i = PREP_HET_NUM_STRATA-2; i >= 0; --i){
		fprintf( printFile, "\t%s", prepPTRStrs[i]);
	}
	fprintf(printFile, "\nPrepPropRespBounds");
	for (i = PREP_HET_NUM_STRATA-2; i >= 0; --i){
		fprintf( printFile, "\t%lf", testingInputs.prepResponseStrataBounds[i]);
	}
	fprintf(printFile, "\nPostPrepPropRespMean");
	for (i = 0; i < PREP_HET_NUM_STRATA; i++){
		fprintf( printFile, "\t%lf", testingInputs.postPrepResponseBaselineLogitMean[i]);
	}
	fprintf(printFile, "\nPostPrepPropRespSD");
	for (i = 0; i < PREP_HET_NUM_STRATA; i++){
		fprintf( printFile, "\t%lf", testingInputs.postPrepResponseBaselineLogitStdDev[i]);
	}

	fprintf(printFile, "\nPrepLTFUThreshold\t%d", testingInputs.PrEPLTFURiskThreshold);
	for (i = 0; i < PREP_DROPOUT_NUM-2; i++){
		fprintf( printFile, "\nPrepLTFUOutcomes\tPeriod%d", i );
		for (j = 0; j < 2; j++){
			fprintf( printFile, "\t%lf", testingInputs.responseThresholdPrEPLTFU[i][j]);
		}
		for (j = 0; j < 2; j++){
			fprintf( printFile, "\t%lf", testingInputs.responseValuePrEPLTFU[i][j]);
		}
	}
	fprintf( printFile, "\nPrepLTFUOutcomes\tPostMinorTox");
	for (j = 0; j < 2; j++){
		fprintf( printFile, "\t%lf", testingInputs.responseThresholdPrEPLTFU[PREP_DROPOUT_MINTOX][j]);
	}
	for (j = 0; j < 2; j++){
		fprintf( printFile, "\t%lf", testingInputs.responseValuePrEPLTFU[PREP_DROPOUT_MINTOX][j]);
	}

	fprintf( printFile, "\nPrepLTFUOutcomes\tIndetHIVStatus");
	for (j = 0; j < 2; j++){
		fprintf( printFile, "\t%lf", testingInputs.responseThresholdPrEPLTFU[PREP_DROPOUT_INDET][j]);
	}
	for (j = 0; j < 2; j++){
		fprintf( printFile, "\t%lf", testingInputs.responseValuePrEPLTFU[PREP_DROPOUT_INDET][j]);
	}
	
	fprintf(printFile, "\nPrepMinMthsLost\t%d", testingInputs.PrEPMinMonthsLost);
	fprintf(printFile, "\nPrepLTFUStageBounds\t%d\t%d", testingInputs.PrEPLTFUStageBounds[0], testingInputs.PrEPLTFUStageBounds[1]);
	
	fprintf(printFile, "\nPrepRTCBackgroundLogit");
	for (i = 0; i < PREP_LTFU_STAGE_NUM; ++i){
		fprintf( printFile, "\t%lf", testingInputs.PrEPRTCBackground[i]);
	}
	fprintf(printFile, "\nPrepRTCFemaleLogit");
	for (i = 0; i < PREP_LTFU_STAGE_NUM; ++i){
		fprintf( printFile, "\t%lf", testingInputs.PrEPRTCFemale[i]);
	}
	fprintf(printFile, "\nPrepRTCHiRiskLogit");
	for (i = 0; i < PREP_LTFU_STAGE_NUM; ++i){
		fprintf( printFile, "\t%lf", testingInputs.PrEPRTCHighRisk[i]);
	}

	fprintf(printFile, "\nPrepToxOutcomes");
	for (i = 0; i < 2; ++i){
		fprintf( printFile, "\t%lf", testingInputs.responseThresholdPrEP[PREP_OUTCOME_TOX][i]);
	}
	fprintf(printFile, "\nPrepToxAgeBins\tEndYr");
	for (i = 0; i < PREP_AGE_CAT_NUM-1; i++)
		fprintf( printFile, "\t%d", testingInputs.PrEPToxAgeBounds[i]);
	fprintf(printFile, "\nPrepToxStageBoundsN1");
	for  (j = 0; j < PREP_AGE_CAT_NUM; j++){
		fprintf(printFile, "\t%d", testingInputs.PrEPToxStageBounds[0][j]);
	}
	fprintf(printFile, "\nPrepToxStageBoundsN2");
	for  (j = 0; j < PREP_AGE_CAT_NUM; j++){
		fprintf(printFile, "\t%d", testingInputs.PrEPToxStageBounds[1][j]);
	}
	for (i = 0; i < 3; i++){
		fprintf(printFile, "\nPrepMajorToxProb\tStage%d", i + 1);
		for (j = 0; j < PREP_AGE_CAT_NUM; j++){
			fprintf(printFile, "\t%lf", testingInputs.PrEPMajorToxicityProb[i][j]);
		}
	}
	fprintf(printFile, "\nPrepMajorToxDuration\tMean");
	for  (j = 0; j < PREP_AGE_CAT_NUM; j++){
		fprintf(printFile, "\t%lf", testingInputs.PrEPMajorToxDurationMean[j]);
	}
	fprintf(printFile, "\nPrepMajorToxDuration\tStdDev");
	for  (j = 0; j < PREP_AGE_CAT_NUM; j++){
		fprintf(printFile, "\t%lf", testingInputs.PrEPMajorToxDurationSD[j]);
	}
	fprintf(printFile, "\nEndMajToxAtPrepStop");
	for  (j = 0; j < PREP_AGE_CAT_NUM; j++){
		fprintf(printFile, "\t%d", (int) testingInputs.PrEPMajToxStopsAtPrEPStop[j]);
	}
	fprintf(printFile, "\nPrepMajorToxCosts");
	for  (j = 0; j < PREP_AGE_CAT_NUM; j++){
		fprintf(printFile, "\t%lf", testingInputs.PrEPCostMajorTox[j]);
	}
	fprintf(printFile, "\nPrepMajorToxQoL");
	for  (j = 0; j < PREP_AGE_CAT_NUM; j++){
		fprintf(printFile, "\t%lf", testingInputs.PrEPQoLModMajorTox[j]);
	}
	fprintf(printFile, "\nPrepMajToxDeathProb");
	for  (j = 0; j < PREP_AGE_CAT_NUM; j++){
		fprintf(printFile, "\t%lf", testingInputs.probDeathMajorPrEPToxicity[j]);
	
	}
	fprintf(printFile, "\nStopPrepAtMajorTox");
	for  (j = 0; j < PREP_AGE_CAT_NUM; j++){
		fprintf(printFile, "\t%d", (int) testingInputs.stopPrEPAtMajorTox[j]);
	}
	for(i = 0; i < 3; i++){
		fprintf(printFile, "\nPrepMinorToxProb\tStage%d", i + 1);
		for  (j = 0; j < PREP_AGE_CAT_NUM; j++){
			fprintf(printFile, "\t%lf", testingInputs.PrEPMinorToxicityProb[i][j]);
		}
	}
	fprintf(printFile, "\nPrepMinorToxDuration\tMean");
	for  (j = 0; j < PREP_AGE_CAT_NUM; j++){
		fprintf(printFile, "\t%lf", testingInputs.PrEPMinorToxDurationMean[j]);
	}
	fprintf(printFile, "\nPrepMinorToxDuration\tStdDev");
	for  (j = 0; j < PREP_AGE_CAT_NUM; j++){
		fprintf(printFile, "\t%lf", testingInputs.PrEPMinorToxDurationSD[j]);
	}
	fprintf(printFile, "\nEndMinToxAtPrepStop");
	for  (j = 0; j < PREP_AGE_CAT_NUM; j++){
		fprintf(printFile, "\t%d", (int) testingInputs.PrEPMinToxStopsAtPrEPStop[j]);
	}
	fprintf(printFile, "\nPrepMinorToxCosts");
	for  (j = 0; j < PREP_AGE_CAT_NUM; j++){
		fprintf(printFile, "\t%lf", testingInputs.PrEPCostMinorTox[j]);
	}
	fprintf(printFile, "\nPrepMinorToxQoL");
	for  (j = 0; j < PREP_AGE_CAT_NUM; j++){
		fprintf(printFile, "\t%lf", testingInputs.PrEPQoLModMinorTox[j]);
	}

	fprintf(printFile, "\nHIVtestStartAge\t%d", testingInputs.HIVRegularTestingStartAge);
	fprintf(printFile, "\nHIVtestStopAge\t%d", testingInputs.HIVRegularTestingStopAge);
	fprintf(printFile, "\nHIVtestFreqInterval");
	for (i = 0; i < HIV_TEST_FREQ_NUM; ++i)
		fprintf(printFile, "\t%d", testingInputs.HIVTestingInterval[i]);
	fprintf(printFile, "\nHIVtestFreqProb");
	for (i = 0; i < HIV_TEST_FREQ_NUM; ++i)
		fprintf(printFile, "\t%lf", testingInputs.HIVTestingProbability[i]);
	
	for (j = 0; j < TEST_ACCEPT_NUM; ++j) {
		fprintf(printFile,"\nHIVtestAcceptDist%d\t%lf\t%lf\t%lf\t%lf\t%lf", j+1,
			testingInputs.HIVTestAcceptDistribution[HIV_EXT_INF_NEG_HI][j],
			testingInputs.HIVTestAcceptDistribution[HIV_EXT_INF_NEG_LO][j],
			testingInputs.HIVTestAcceptDistribution[HIV_EXT_INF_ASYMP_CHR_POS][j],
			testingInputs.HIVTestAcceptDistribution[HIV_EXT_INF_SYMP_CHR_POS][j],
			testingInputs.HIVTestAcceptDistribution[HIV_EXT_INF_ACUTE_SYN][j]);
	}
	for (j = 0; j < TEST_ACCEPT_NUM; ++j) {
		fprintf(printFile,"\nHIVtestAcceptProb%d\t%lf\t%lf\t%lf\t%lf\t%lf", j+1,
			testingInputs.HIVTestAcceptProb[HIV_EXT_INF_NEG_HI][j],
			testingInputs.HIVTestAcceptProb[HIV_EXT_INF_NEG_LO][j],
			testingInputs.HIVTestAcceptProb[HIV_EXT_INF_ASYMP_CHR_POS][j],
			testingInputs.HIVTestAcceptProb[HIV_EXT_INF_SYMP_CHR_POS][j],
			testingInputs.HIVTestAcceptProb[HIV_EXT_INF_ACUTE_SYN][j]);
	}

	fprintf(printFile, "\nHIVtestRoutineAssays\t%d\t%d", testingInputs.routineScreeningAssays[0], testingInputs.routineScreeningAssays[1]);
	fprintf(printFile, "\nHIVtestARVExposedDef\t%d", testingInputs.ARVExposureHorizon);
	fprintf(printFile, "\nHIVtestProbObsvARVExposed\t%lf\t%lf", testingInputs.probObservedARV[0], testingInputs.probObservedARV[1]);
	fprintf(printFile, "\nHIVtestPrePrEPAssays\t%d\t%d", testingInputs.prePrEPScreeningAssays[0], testingInputs.prePrEPScreeningAssays[1]);

	fprintf(printFile, "\nHIVtestStartupCost\t%lf\t%lf\t%lf\t%lf\t%lf",
		testingInputs.HIVTestInitialCost[HIV_EXT_INF_NEG_HI],
		testingInputs.HIVTestInitialCost[HIV_EXT_INF_NEG_LO],
		testingInputs.HIVTestInitialCost[HIV_EXT_INF_ASYMP_CHR_POS],
		testingInputs.HIVTestInitialCost[HIV_EXT_INF_SYMP_CHR_POS],
		testingInputs.HIVTestInitialCost[HIV_EXT_INF_ACUTE_SYN]);
	fprintf(printFile, "\nHIVtestNonRetCost\t%lf\t%lf\t%lf\t%lf\t%lf",
		testingInputs.HIVTestNonReturnCost[HIV_EXT_INF_NEG_HI],
		testingInputs.HIVTestNonReturnCost[HIV_EXT_INF_NEG_LO],
		testingInputs.HIVTestNonReturnCost[HIV_EXT_INF_ASYMP_CHR_POS],
		testingInputs.HIVTestNonReturnCost[HIV_EXT_INF_SYMP_CHR_POS],
		testingInputs.HIVTestNonReturnCost[HIV_EXT_INF_ACUTE_SYN]);

	for(i = 0; i < HIV_NUM_TESTS; i++){
		HIVTestInputs::AdultHIVTest &hivTest = testingInputs.adultHIVTests[i];
		fprintf(printFile,"\nHIVtest%dNegProb\tNoPrEP\t%lf\t%lf\t%lf\t%lf", i,
			hivTest.probNegativeResult[0][HIV_INF_NEG],
			hivTest.probNegativeResult[0][HIV_INF_ASYMP_CHR_POS],
			hivTest.probNegativeResult[0][HIV_INF_SYMP_CHR_POS],
			hivTest.probNegativeResult[0][HIV_INF_ACUTE_SYN]);
		fprintf(printFile,"\nHIVtest%dPosProb\tNoPrEP\t%lf\t%lf\t%lf\t%lf", i,
			hivTest.probPositiveResult[0][HIV_INF_NEG],
			hivTest.probPositiveResult[0][HIV_INF_ASYMP_CHR_POS],
			hivTest.probPositiveResult[0][HIV_INF_SYMP_CHR_POS],
			hivTest.probPositiveResult[0][HIV_INF_ACUTE_SYN]);
		fprintf(printFile,"\nHIVtest%dNegProb\tWithPrEP\t%lf\t%lf\t%lf\t%lf", i,
			hivTest.probNegativeResult[1][HIV_INF_NEG],
			hivTest.probNegativeResult[1][HIV_INF_ASYMP_CHR_POS],
			hivTest.probNegativeResult[1][HIV_INF_SYMP_CHR_POS],
			hivTest.probNegativeResult[1][HIV_INF_ACUTE_SYN]);
		fprintf(printFile,"\nHIVtest%dPosProb\tWithPrEP\t%lf\t%lf\t%lf\t%lf", i,
			hivTest.probPositiveResult[1][HIV_INF_NEG],
			hivTest.probPositiveResult[1][HIV_INF_ASYMP_CHR_POS],
			hivTest.probPositiveResult[1][HIV_INF_SYMP_CHR_POS],
			hivTest.probPositiveResult[1][HIV_INF_ACUTE_SYN]);
		fprintf(printFile,"\nHIVtest%dMthsToDetectableHIV", i);
		for (j = 0; j < SCREEN_DELAY_NUM; ++j){
			fprintf(printFile,"\t%lf", hivTest.windowPeriodDist[j]);
		}
		fprintf(printFile,"\nHIVtest%dRetProb\t%lf", i, hivTest.returnProb);
		fprintf(printFile,"\nHIVtest%dRetTime", i);
		for (j = 0; j < SCREEN_DELAY_NUM; ++j){
			fprintf(printFile,"\t%lf", hivTest.returnTimeDist[j]);
		}
		fprintf(printFile,"\nHIVtest%dIndetTimeMean\t%lf\t%lf\t%lf\t%lf", i,
			hivTest.indeterminacyDurationMean[HIV_INF_NEG],
			hivTest.indeterminacyDurationMean[HIV_INF_ASYMP_CHR_POS],
			hivTest.indeterminacyDurationMean[HIV_INF_SYMP_CHR_POS],
			hivTest.indeterminacyDurationMean[HIV_INF_ACUTE_SYN]);
		fprintf(printFile,"\nHIVtest%dIndetTimeSD\t%lf\t%lf\t%lf\t%lf", i,
			hivTest.indeterminacyDurationSD[HIV_INF_NEG],
			hivTest.indeterminacyDurationSD[HIV_INF_ASYMP_CHR_POS],
			hivTest.indeterminacyDurationSD[HIV_INF_SYMP_CHR_POS],
			hivTest.indeterminacyDurationSD[HIV_INF_ACUTE_SYN]);
		fprintf(printFile,"\nHIVtest%dIndetCostMthly", i);
		fprintf(printFile,"\t%lf\t%lf\t%lf\t%lf",
			hivTest.indeterminacyCostMonthly[HIV_INF_NEG],
			hivTest.indeterminacyCostMonthly[HIV_INF_ASYMP_CHR_POS],
			hivTest.indeterminacyCostMonthly[HIV_INF_SYMP_CHR_POS],
			hivTest.indeterminacyCostMonthly[HIV_INF_ACUTE_SYN]);
		fprintf(printFile,"\nHIVtest%dProbPausePrEP\t%lf", i, hivTest.probPausePrEP);
		fprintf(printFile,"\nHIVtest%dCost\t%lf", i, hivTest.performCost);
		fprintf(printFile, "\n\t");
		for (j = TEST_TRUE_NEG; j < TEST_INDET; ++j){
			fprintf(printFile,"\t%s", TEST_RESULT_STRS[j]);
		}
		for (j = TEST_TRUE_POS; j < TEST_TRUE_NEG; ++j){
			fprintf(printFile,"\t%s", TEST_RESULT_STRS[j]);
		}
		fprintf(printFile,"\t%s", TEST_RESULT_STRS[TEST_INDET]);
		fprintf(printFile,"\nHIVtest%dRetCost", i);
		for (j = TEST_TRUE_NEG; j < TEST_INDET; ++j){
			fprintf(printFile,"\t%lf", hivTest.returnCost[j]);
		}
		for (j = TEST_TRUE_POS; j < TEST_TRUE_NEG; ++j){
			fprintf(printFile,"\t%lf", hivTest.returnCost[j]);
		}
		fprintf(printFile,"\t%lf", hivTest.returnCost[TEST_INDET]);
		fprintf(printFile,"\nHIVtest%dRetQOL", i);
		
		for (j = TEST_TRUE_NEG; j < TEST_INDET; ++j){
			fprintf(printFile,"\t%lf", hivTest.returnQOLMod[j]);
		}
		for (j = TEST_TRUE_POS; j < TEST_TRUE_NEG; ++j){
			fprintf(printFile,"\t%lf", hivTest.returnQOLMod[j]);
		}
		fprintf(printFile,"\t%lf", hivTest.returnQOLMod[TEST_INDET]);

	} // end printing the four adult user-defined HIV tests

	//print Lab Staging (CD4) characteristics
	fprintf( printFile, "\n");
	for (i = 0; i < HIV_POS_NUM; i++){
		fprintf( printFile, "\t%s", HIV_POS_STRS[i]);
	}
	fprintf(printFile, "\nCD4TestAcceptProb");
	for (i = 0; i < HIV_POS_NUM; i++){
		fprintf( printFile, "\t%lf", testingInputs.CD4TestAcceptProb[i]);
	}
	fprintf(printFile, "\nCD4TestRetProb");
	for (i = 0; i < HIV_POS_NUM; i++){
		fprintf( printFile, "\t%lf", testingInputs.CD4TestReturnProb[i]);
	}
	fprintf(printFile, "\nCD4TestStartupCost");
	for (i = 0; i < HIV_POS_NUM; i++){
		fprintf( printFile, "\t%lf", testingInputs.CD4TestInitialCost[i]);
	}

	fprintf(printFile, "\nCD4TestCost");
	for (i = 0; i < HIV_POS_NUM; i++){
		fprintf( printFile, "\t%lf", testingInputs.CD4TestCost[i]);
	}

	fprintf(printFile, "\nCD4TestNonRetCost");
	for (i = 0; i < HIV_POS_NUM; i++){
		fprintf( printFile, "\t%lf", testingInputs.CD4TestNonReturnCost[i]);
	}

	fprintf(printFile, "\nCD4TestRetCost");
	for (i = 0; i < HIV_POS_NUM; i++){
		fprintf( printFile, "\t%lf", testingInputs.CD4TestReturnCost[i]);
	}
	
	fprintf(printFile, "\nLabStageStdDev\t%lf", testingInputs.CD4TestStdDevPercentage);
	fprintf(printFile, "\nLabStageBiasMean\t%lf", testingInputs.CD4TestBiasMean);
	fprintf(printFile, "\nLabStageBiasStdDevPerc\t%lf", testingInputs.CD4TestBiasStdDevPercentage);

	//Lab Staging Linkage probabilities
	fprintf( printFile, "\n");
	for (i=CD4_NUM_STRATA-1; i >= 0; i--){
		fprintf( printFile, "\t%s", CD4_STRATA_STRS[i]);
	}
	
	fprintf(printFile, "\nHIVtestLinkProb\tLabStaging");
	for (i=CD4_NUM_STRATA-1; i >= 0; i--){
		fprintf( printFile, "\t%lf", testingInputs.probLinkObsvCD4[i]);
	}
	
	fprintf(printFile, "\nHIVtestLinkProb\tNoLabStaging\t%lf\t%lf", testingInputs.probLinkNoCD4Test[0], testingInputs.probLinkNoCD4Test[1]);
	fprintf(printFile, "\nHIVtestBgStartAge\t%d",testingInputs.HIVBackgroundStartAge);
	
	// background HIV testing inputs
	fprintf(printFile, "\nHIVtestBgAcceptProb\t%lf\t%lf\t%lf\t%lf\t%lf",
		testingInputs.HIVBackgroundAcceptProb[HIV_EXT_INF_NEG_HI],
		testingInputs.HIVBackgroundAcceptProb[HIV_EXT_INF_NEG_LO],
		testingInputs.HIVBackgroundAcceptProb[HIV_EXT_INF_ASYMP_CHR_POS],
		testingInputs.HIVBackgroundAcceptProb[HIV_EXT_INF_SYMP_CHR_POS],
		testingInputs.HIVBackgroundAcceptProb[HIV_EXT_INF_ACUTE_SYN]);
	fprintf(printFile, "\nHIVtestBgReturnProb\t%lf\t%lf\t%lf\t%lf\t%lf",
		testingInputs.HIVBackgroundReturnProb[HIV_EXT_INF_NEG_HI],
		testingInputs.HIVBackgroundReturnProb[HIV_EXT_INF_NEG_LO],
		testingInputs.HIVBackgroundReturnProb[HIV_EXT_INF_ASYMP_CHR_POS],
		testingInputs.HIVBackgroundReturnProb[HIV_EXT_INF_SYMP_CHR_POS],
		testingInputs.HIVBackgroundReturnProb[HIV_EXT_INF_ACUTE_SYN]);
	fprintf(printFile, "\nHIVtestBgPosProb\t%lf\t%lf\t%lf\t%lf\t%lf",
		testingInputs.HIVBackgroundPositiveProb[HIV_EXT_INF_NEG_HI],
		testingInputs.HIVBackgroundPositiveProb[HIV_EXT_INF_NEG_LO],
		testingInputs.HIVBackgroundPositiveProb[HIV_EXT_INF_ASYMP_CHR_POS],
		testingInputs.HIVBackgroundPositiveProb[HIV_EXT_INF_SYMP_CHR_POS],
		testingInputs.HIVBackgroundPositiveProb[HIV_EXT_INF_ACUTE_SYN]);
	fprintf(printFile, "\nHIVtestBgTestCost\t%lf\t%lf\t%lf\t%lf\t%lf",
		testingInputs.HIVBackgroundTestCost[HIV_EXT_INF_NEG_HI],
		testingInputs.HIVBackgroundTestCost[HIV_EXT_INF_NEG_LO],
		testingInputs.HIVBackgroundTestCost[HIV_EXT_INF_ASYMP_CHR_POS],
		testingInputs.HIVBackgroundTestCost[HIV_EXT_INF_SYMP_CHR_POS],
		testingInputs.HIVBackgroundTestCost[HIV_EXT_INF_ACUTE_SYN]);
	fprintf(printFile, "\nHIVtestBgTestPosCost\t%lf\t%lf\t%lf\t%lf\t%lf",
		testingInputs.HIVBackgroundPositiveCost[HIV_EXT_INF_NEG_HI],
		testingInputs.HIVBackgroundPositiveCost[HIV_EXT_INF_NEG_LO],
		testingInputs.HIVBackgroundPositiveCost[HIV_EXT_INF_ASYMP_CHR_POS],
		testingInputs.HIVBackgroundPositiveCost[HIV_EXT_INF_SYMP_CHR_POS],
		testingInputs.HIVBackgroundPositiveCost[HIV_EXT_INF_ACUTE_SYN]);
	fprintf(printFile, "\nHIVtestBgTestNegCost\t%lf\t%lf\t%lf\t%lf\t%lf",
		testingInputs.HIVBackgroundNegativeCost[HIV_EXT_INF_NEG_HI],
		testingInputs.HIVBackgroundNegativeCost[HIV_EXT_INF_NEG_LO],
		testingInputs.HIVBackgroundNegativeCost[HIV_EXT_INF_ASYMP_CHR_POS],
		testingInputs.HIVBackgroundNegativeCost[HIV_EXT_INF_SYMP_CHR_POS],
		testingInputs.HIVBackgroundNegativeCost[HIV_EXT_INF_ACUTE_SYN]);

	fprintf(printFile, "\nHIVtestBgLinkProb\t%lf",testingInputs.HIVBackgroundProbLinkage);
	fprintf(printFile, "\nHIVtestDetectCost\t%lf\t%lf\t%lf",
		testingInputs.HIVTestDetectionCost[HIV_POS_ASYMP_CHR_POS],
		testingInputs.HIVTestDetectionCost[HIV_POS_SYMP_CHR_POS],
		testingInputs.HIVTestDetectionCost[HIV_POS_ACUTE_SYN]);
	fprintf(printFile, "\nAllowFalsePos\t%d", (int) testingInputs.allowFalsePosInScreening);
} /* end printHIVTestInputs */

/* printPedsInputs prints data from the Peds tab of the input sheet */
void SimContext::printPedsInputs(FILE* printFile) {
	int i, j, k;

	fprintf(printFile, "\nEnablePeds\t%d", (int) pedsInputs.enablePediatricsModel);
	fprintf(printFile, "\nInitAgePeds\t%lf\t%lf", pedsInputs.initialAgeMean, pedsInputs.initialAgeStdDev);
	fprintf(printFile, "\nDistMatStat");
	for (int i = 0; i < PEDS_MATERNAL_STATUS_NUM; i++)
		fprintf(printFile,"\t%lf", pedsInputs.maternalStatusDistribution[i]);
	fprintf(printFile, "\nProbInfectionMom");
	for (int i = 0; i < PEDS_MATERNAL_STATUS_NUM; i++)
		fprintf(printFile,"\t%lf", pedsInputs.probMotherIncidentInfection[i]);
	fprintf(printFile, "\nProbMatMort");
	for (int i = 0; i < PEDS_MATERNAL_STATUS_NUM; i++)
		fprintf(printFile,"\t%lf", pedsInputs.probMaternalDeath[i]);

	fprintf(printFile, "\nProbMatStatKnown");
	for (int i = 0; i < PEDS_MATERNAL_STATUS_NUM; i++)
		fprintf(printFile,"\t%lf", pedsInputs.probMotherStatusKnownPregnancy[i]);
	fprintf(printFile, "\nProbMatStatKnownBF");
	for (int i = 0; i < PEDS_MATERNAL_STATUS_NUM; i++)
		fprintf(printFile,"\t%lf", pedsInputs.probMotherStatusBecomeKnown[i]);
	fprintf(printFile, "\nProbMomOnARTPreg");
	for (int i = 0; i < PEDS_MATERNAL_STATUS_NUM; i++)
		fprintf(printFile,"\t%lf", pedsInputs.probMotherOnARTInitial[i]);
	fprintf(printFile, "\nProbMomSuppressed");
	for (int i = 0; i < PEDS_MATERNAL_STATUS_NUM; i++)
		fprintf(printFile,"\t%lf", pedsInputs.probMotherOnSuppressedART[i]);

	fprintf(printFile, "\nProbMomKnownSuppressed");
	for (int i = 0; i < PEDS_MATERNAL_STATUS_NUM; i++)
		fprintf(printFile,"\t%lf", pedsInputs.probMotherKnownSuppressed[i]);
	fprintf(printFile, "\nProbMomKnownNotSuppressed");
	for (int i = 0; i < PEDS_MATERNAL_STATUS_NUM; i++)
		fprintf(printFile,"\t%lf", pedsInputs.probMotherKnownNotSuppressed[i]);
	fprintf(printFile, "\nProbMomLowHVL");
	for (int i = 0; i < PEDS_MATERNAL_STATUS_NUM; i++)
		fprintf(printFile,"\t%lf", pedsInputs.probMotherLowHVL[i]);

	fprintf(printFile, "\nDistEarlyVTHIVIU\t%lf", pedsInputs.propEarlyVTHIVIU);

	fprintf(printFile, "\nProbEarlyVTHIVOnART\tSuppressed");
	for (int i = 0; i < PEDS_MATERNAL_STATUS_NUM; i++)
		fprintf(printFile,"\t%lf", pedsInputs.earlyVTHIVDistributionMotherOnArtSuppressed[i]);
	fprintf(printFile, "\nProbEarlyVTHIVOnART\tNotSuppressedLowHVL");
	for (int i = 0; i < PEDS_MATERNAL_STATUS_NUM; i++)
		fprintf(printFile,"\t%lf", pedsInputs.earlyVTHIVDistributionMotherOnArtNotSuppressedLowHVL[i]);
	fprintf(printFile, "\nProbEarlyVTHIVOnART\tNotSuppressedHighHVL");
	for (int i = 0; i < PEDS_MATERNAL_STATUS_NUM; i++)
		fprintf(printFile,"\t%lf", pedsInputs.earlyVTHIVDistributionMotherOnArtNotSuppressedHighHVL[i]);
	fprintf(printFile, "\nProbEarlyVTHIVOffART");
	for (int i = 0; i < PEDS_MATERNAL_STATUS_NUM; i++)
		fprintf(printFile,"\t%lf", pedsInputs.earlyVTHIVDistributionMotherOffArt[i]);

	fprintf(printFile, "\nProbPPVTHIVOnART\tSuppressed");
	for (int i = 0; i < PEDS_MATERNAL_STATUS_NUM; i++)
		fprintf(printFile,"\t%lf", pedsInputs.probVTHIVPPMotherOnARTSuppressed[i]);
	fprintf(printFile, "\nProbPPVTHIVOnART\tNotSuppressedLowHVL");
	for (int i = 0; i < PEDS_MATERNAL_STATUS_NUM; i++)
		fprintf(printFile,"\t%lf", pedsInputs.probVTHIVPPMotherOnARTNotSuppressedLowHVL[i]);
	fprintf(printFile, "\nProbPPVTHIVOnART\tNotSuppressedHighHVL");
	for (int i = 0; i < PEDS_MATERNAL_STATUS_NUM; i++)
		fprintf(printFile,"\t%lf", pedsInputs.probVTHIVPPMotherOnARTNotSuppressedHighHVL[i]);

	fprintf(printFile, "\nProbPPVTHIVOffART\tEBF");
	for (int i = 0; i < PEDS_MATERNAL_STATUS_NUM; i++){
		fprintf(printFile,"\t%lf", pedsInputs.probVTHIVPPMotherOffART[i][PEDS_BF_EXCL]);
	}
	fprintf(printFile, "\nProbPPVTHIVOffART\tMBF");
	for (int i = 0; i < PEDS_MATERNAL_STATUS_NUM; i++){
		fprintf(printFile,"\t%lf", pedsInputs.probVTHIVPPMotherOffART[i][PEDS_BF_MIXED]);
	}
	fprintf(printFile, "\nProbPPVTHIVOffART\tCBF");
	for (int i = 0; i < PEDS_MATERNAL_STATUS_NUM; i++){
		fprintf(printFile,"\t%lf", pedsInputs.probVTHIVPPMotherOffART[i][PEDS_BF_COMP]);
	}
	for (int i = 0; i < PEDS_MATERNAL_STATUS_NUM; i++){
		pedsInputs.probVTHIVPPMotherOffART[i][PEDS_BF_REPL] = 0.0;
	}

	fprintf(printFile, "\nBreastfedDist\t%lf\t%lf", pedsInputs.initialBFDistribution[PEDS_BF_EXCL], pedsInputs.initialBFDistribution[PEDS_BF_MIXED]);
	fprintf(printFile, "\nBreastfedStopAge\t%lf\t%lf\t%lf", pedsInputs.initialBFStopAgeMean, pedsInputs.initialBFStopAgeStdDev, pedsInputs.initialBFStopAgeMax);

	fprintf(printFile, "\nProbStopBFWhenVSKnownNotSuppressedLowHVL\t%lf", pedsInputs.probStopBFNotSuppressedLowHVL);
	fprintf(printFile, "\nProbStopBFWhenVSKnownNotSuppressedHighHVL\t%lf", pedsInputs.probStopBFNotSuppressedHighHVL);

	fprintf(printFile, "\nInitCD4PercPrevIU\t%lf\t%lf", pedsInputs.initialCD4PercentageIUMean,pedsInputs.initialCD4PercentageIUStdDev);
	fprintf(printFile, "\nInitCD4PercPrevIP\t%lf\t%lf", pedsInputs.initialCD4PercentageIPMean,pedsInputs.initialCD4PercentageIPStdDev);
	for (i = 0; i < PEDS_AGE_INFANT_NUM-1; i++) {
		fprintf(printFile, "\nInitCD4PercIncidPP\t%s\t%lf\t%lf", PEDS_AGE_CAT_STRS[i], pedsInputs.initialCD4PercentagePPMean[i], pedsInputs.initialCD4PercentagePPStdDev[i]);
	}

	fprintf(printFile, "\nInitCD4PercIncidPP\t18+mth\t%lf\t%lf", pedsInputs.initialCD4PercentagePPMean[PEDS_AGE_INFANT_NUM-1], pedsInputs.initialCD4PercentagePPStdDev[PEDS_AGE_INFANT_NUM-1]);

	fprintf(printFile, "\nInitHVLPrevIU");
	for (j = HVL_NUM_STRATA - 1; j >= 0; j--) {
		fprintf(printFile, "\t%lf", pedsInputs.initialHVLDistributionIU[j]);
	}
	fprintf(printFile, "\nInitHVLPrevIP");
	for (j = HVL_NUM_STRATA - 1; j >= 0; j--) {
		fprintf(printFile, "\t%lf", pedsInputs.initialHVLDistributionIP[j]);
	}
	for (i = 0; i < PEDS_AGE_INFANT_NUM-1; i++) {
		fprintf(printFile, "\nInitHVLIncidPP\t%s", PEDS_AGE_CAT_STRS[i]);
		for (j = HVL_NUM_STRATA - 1; j >= 0; j--) {
			fprintf(printFile, "\t%lf", pedsInputs.initialHVLDistributionPP[i][j]);
		}
	}

	fprintf(printFile, "\nInitHVLIncidPP\t18+mth");
	for (j = HVL_NUM_STRATA - 1; j >= 0; j--) {
		fprintf(printFile, "\t%lf", pedsInputs.initialHVLDistributionPP[PEDS_AGE_INFANT_NUM-1][j]);
	}
	for (i = 0; i < PEDS_AGE_EARLY_NUM; i++) {
		fprintf(printFile, "\nAdultCD4Strata\t%s", PEDS_AGE_CAT_STRS[i]);
		for (j = 0; j < PEDS_CD4_PERC_NUM; j++) {
			fprintf(printFile, "\t%d", (int) pedsInputs.adultCD4Strata[i][j]);
		}
	}

	fprintf(printFile, "\nUsePPMaternalARTStatus\t%d", (int) pedsInputs.usePPMaternalARTStatus);
	fprintf(printFile, "\nPPMaternalARTStatusOnART\tSuppressed");
	for (i = 0; i < PEDS_PP_MATERNAL_ART_STATUS_NUM; i++)
		fprintf(printFile, "\t%lf", pedsInputs.ppMaternalARTStatusProbSuppressed[i]);
	fprintf(printFile, "\nPPMaternalARTStatusOnART\tNotSuppressedLowHVL");
	for (i = 0; i < PEDS_PP_MATERNAL_ART_STATUS_NUM; i++)
		fprintf(printFile, "\t%lf", pedsInputs.ppMaternalARTStatusProbNotSuppressedLowHVL[i]);
	fprintf(printFile, "\nPPMaternalARTStatusOnART\tNotSuppressedHighHVL");
	for (i = 0; i < PEDS_PP_MATERNAL_ART_STATUS_NUM; i++)
		fprintf(printFile, "\t%lf", pedsInputs.ppMaternalARTStatusProbNotSuppressedHighHVL[i]);
	fprintf(printFile, "\nPPMaternalARTStatusOffART");
	for (i = 0; i < PEDS_PP_MATERNAL_ART_STATUS_NUM; i++)
		fprintf(printFile, "\t%lf", pedsInputs.ppMaternalARTStatusProbOffART[i]);
	fprintf(printFile, "\nPPMaternalARTStatusVSKnown");
	for (i = 0; i < PEDS_PP_MATERNAL_ART_STATUS_NUM; i++)
		fprintf(printFile, "\t%lf", pedsInputs.ppMaternalARTStatusProbSuppressionKnown[i]);

	for (i = 0; i < PEDS_AGE_EARLY_NUM; i++) {
		fprintf(printFile, "\nCD4PercDeclinePrevIU\t%s", PEDS_AGE_CAT_STRS[i]);
		for (j = 0; j < PEDS_CD4_PERC_NUM; j++) {
			fprintf(printFile, "\t%lf", pedsInputs.monthlyCD4PercentDecline[PEDS_HIV_POS_IU][i][j]);
		}
	}
	for (i = 0; i < PEDS_AGE_EARLY_NUM; i++) {
		fprintf(printFile, "\nCD4PercDeclinePrevIP\t%s", PEDS_AGE_CAT_STRS[i]);
		for (j = 0; j < PEDS_CD4_PERC_NUM; j++) {
			fprintf(printFile, "\t%lf", pedsInputs.monthlyCD4PercentDecline[PEDS_HIV_POS_IP][i][j]);
		}
	}
	for (i = 0; i < PEDS_AGE_EARLY_NUM; i++) {
		fprintf(printFile, "\nCD4PercDeclineIncidPP\t%s", PEDS_AGE_CAT_STRS[i]);
		for (j = 0; j < PEDS_CD4_PERC_NUM; j++) {
			fprintf(printFile, "\t%lf", pedsInputs.monthlyCD4PercentDecline[PEDS_HIV_POS_PP][i][j]);
		}
	}
	for (i = 0; i < PEDS_CD4_PERC_NUM; i++) {
		fprintf(printFile, "\nCD4PercTransition\t%s", PEDS_CD4_PERC_STRS[i]);
		fprintf(printFile, "\t%lf\t%lf", pedsInputs.absoluteCD4TransitionMean[i],
				pedsInputs.absoluteCD4TransitionStdDev[i]);
	}
	for (i = HVL_NUM_STRATA - 1; i >= 0; i--) {
		fprintf(printFile, "\nHVLTransPeds\t%s", HVL_STRATA_STRS[i]);
		for (j = HVL_NUM_STRATA - 1; j >= 0; j--) {
			fprintf(printFile, "\t%lf", pedsInputs.setpointHVLTransition[i][j]);
		}
	}
	for (i = 0; i < PEDS_AGE_EARLY_NUM; i++) {
		fprintf(printFile, "\nProbHIVDeathNoOIHist\t%s", PEDS_AGE_CAT_STRS[i]);
		for (j = 0; j < PEDS_CD4_PERC_NUM; j++) {
			fprintf(printFile, "\t%lf", pedsInputs.probDeathHIVEarly[HIST_EXT_N][i][j]);
		}
	}
	for (i = 0; i < PEDS_AGE_EARLY_NUM; i++) {
		fprintf(printFile, "\nProbHIVDeathPostMildOI\t%s", PEDS_AGE_CAT_STRS[i]);
		for (j = 0; j < PEDS_CD4_PERC_NUM; j++) {
			fprintf(printFile, "\t%lf", pedsInputs.probDeathHIVEarly[HIST_EXT_MILD][i][j]);
		}
		fprintf(printFile, "\t%d", pedsInputs.mildOIHistEffectDurationEarly[i]);
	}
	for (i = 0; i < PEDS_AGE_EARLY_NUM; i++) {
		fprintf(printFile, "\nProbHIVDeathPostSevrOI\t%s", PEDS_AGE_CAT_STRS[i]);
		for (j = 0; j < PEDS_CD4_PERC_NUM; j++) {
			fprintf(printFile, "\t%lf", pedsInputs.probDeathHIVEarly[HIST_EXT_SEVR][i][j]);
		}
		fprintf(printFile, "\t%d", pedsInputs.severeOIHistEffectDurationEarly[i]);
	}
	
	for (i = CD4_NUM_STRATA - 1; i >= 0; i--) {
		fprintf(printFile, "\nProbHIVDeathLate\t%s", CD4_STRATA_STRS[i]);
		for (j = 0; j < HIST_EXT_NUM; j++) {
			fprintf(printFile, "\t%lf", pedsInputs.probDeathHIVLate[j][i]);
		}
		fprintf(printFile, "\t%d\t%d", pedsInputs.mildOIHistEffectDurationLate[i], pedsInputs.severeOIHistEffectDurationLate[i]);

	}

	for (i = 0; i<RISK_FACT_NUM; i++){
		fprintf(printFile, "\nGenRiskDthProb_Peds\t%s", RISK_FACT_STRS[i]);
		for(j = 0;j<PEDS_AGE_CHILD_NUM;j++)
			fprintf(printFile, "\t%lf", pedsInputs.probDeathGenericRisk[i][j]);
	}
	
	fprintf(printFile, "\nProbBackgroundMortMaleEarly");
	for (i = 0; i < PEDS_AGE_EARLY_NUM; i++) {
		fprintf(printFile, "\t%lf", pedsInputs.backgroundDeathProbEarly[GENDER_MALE][i]);
	}
	fprintf(printFile, "\nProbBackgroundMortFemaleEarly");
	for (i = 0; i < PEDS_AGE_EARLY_NUM; i++) {
		fprintf(printFile, "\t%lf", pedsInputs.backgroundDeathProbEarly[GENDER_FEMALE][i]);
	}
	fprintf(printFile, "\nProbBackgroundMortExposedMaleEarly");
	for (i = 0; i < PEDS_AGE_EARLY_NUM; i++) {
		fprintf(printFile, "\t%lf", pedsInputs.backgroundDeathProbExposedUninfectedEarly[GENDER_MALE][i]);
	}
	fprintf(printFile, "\nProbBackgroundMortExposedFemaleEarly");
	for (i = 0; i < PEDS_AGE_EARLY_NUM; i++) {
		fprintf(printFile, "\t%lf", pedsInputs.backgroundDeathProbExposedUninfectedEarly[GENDER_FEMALE][i]);
	}

	fprintf(printFile, "\nHIVDeathMultMatMortEarly\t%lf", pedsInputs.probHIVDeathMultiplierMaternalDeathEarly);
	fprintf(printFile, "\nHIVDeathMultReplFedEarly\t%lf", pedsInputs.probHIVDeathMultiplierReplacementFedEarly);
	fprintf(printFile, "\nHIVDeathMultMatMortDurationEarly\t%d", pedsInputs.durationHIVDeathMultiplierMaternalDeathEarly);
	fprintf(printFile, "\nHIVDeathMultReplFedDurationEarly\t%d", pedsInputs.durationHIVDeathMultiplierReplacementFedEarly);

	fprintf(printFile, "\nBackgroundMortMultMatMortEarly\t%lf", pedsInputs.backgroundMortMultiplierMaternalDeathEarly);
	fprintf(printFile, "\nBackgroundMortMultReplFedEarly\t%lf", pedsInputs.backgrounddMortMultiplierReplacementFedEarly);
	fprintf(printFile, "\nBackgroundMortMultMatMortDurationEarly\t%d", pedsInputs.durationBackgroundMorthMultMaternalDeathEarly);
	fprintf(printFile, "\nBackgroundMortMultReplFedDurationEarly\t%d", pedsInputs.durationBackgroundMortMultReplacementFedEarly);

	fprintf(printFile, "\nHIVDeathMultMatMortLate\t%lf", pedsInputs.probHIVDeathMultiplierMaternalDeathLate);
	fprintf(printFile, "\nHIVDeathMultMatMortDurationLate\t%d", pedsInputs.durationHIVDeathMultiplierMaternalDeathLate);

	fprintf(printFile, "\nBackgroundMortMultMatMortLate\t%lf", pedsInputs.backgroundMortMultiplierMaternalDeathLate);
	fprintf(printFile, "\nBackgroundMortMultMatMortDurationLate\t%d", pedsInputs.durationBackgroundMortMultMaternalDeathLate);

	fprintf(printFile, "\nUseExposedDefPeds\t%d", (int) pedsInputs.useExposedUninfectedDefs);
	fprintf(printFile, "\nExposedDefEarly");
	for (i = 0; i < PEDS_EXPOSED_CONDITIONS_NUM; i++){
		fprintf(printFile, "\t%d", (int) pedsInputs.exposedUninfectedDefsEarly[i]);
	}
	
	for (i = 0; i < OI_NUM; i++) {
		for (j = 0; j < PEDS_AGE_EARLY_NUM; j++) {
			fprintf(printFile, "\nProb_%s_NoHist\t%s", OI_STRS[i], PEDS_AGE_CAT_STRS[j]);
			for (k = 0; k < PEDS_CD4_PERC_NUM; k++) {
				fprintf(printFile, "\t%lf", pedsInputs.probAcuteOIEarly[i][j][k][HIST_N]);
			}
		}
			for (j = 0; j < PEDS_AGE_EARLY_NUM; j++) {
			fprintf(printFile, "\nProb_%s_WithHist\t%s", OI_STRS[i], PEDS_AGE_CAT_STRS[j]);
			for (k = 0; k < PEDS_CD4_PERC_NUM; k++) {
				fprintf(printFile, "\t%lf", pedsInputs.probAcuteOIEarly[i][j][k][HIST_Y]);
			}
		}
	}
	for (i = CD4_NUM_STRATA - 1; i >= 0; i--) {
		fprintf(printFile, "\nProbOIsNoHistLate\t%s", CD4_STRATA_STRS[i]);
		for (j = 0; j < OI_NUM; j++) {
			fprintf(printFile, "\t%lf", pedsInputs.probAcuteOILate[j][i][HIST_N]);
		}
	}
	for (i = CD4_NUM_STRATA - 1; i >= 0; i--) {
		fprintf(printFile, "\nProbOIsWithHistLate\t%s", CD4_STRATA_STRS[i]);
		for (j = 0; j < OI_NUM; j++) {
			fprintf(printFile, "\t%lf", pedsInputs.probAcuteOILate[j][i][HIST_Y]);
		}
	}
	
	for (i = 0; i < PEDS_CD4_PERC_NUM; i++) {
		fprintf(printFile, "\nProbDeathOIsTreatedNoHist\t%s", PEDS_CD4_PERC_STRS[i]);
		for (j = 0; j < OI_NUM; j++) {
			fprintf(printFile, "\t%lf", pedsInputs.probDeathAcuteOITreatedEarly[j][i][HIST_N]);
		}
	}
	for (i = 0; i < PEDS_CD4_PERC_NUM; i++) {
		fprintf(printFile, "\nProbDeathOIsTreatedWithHist\t%s", PEDS_CD4_PERC_STRS[i]);
		for (j = 0; j < OI_NUM; j++) {
			fprintf(printFile, "\t%lf", pedsInputs.probDeathAcuteOITreatedEarly[j][i][HIST_Y]);
		}
	}
	for (i = 0; i < PEDS_CD4_PERC_NUM; i++) {
		fprintf(printFile, "\nProbDeathOIsUntreatedNoHist\t%s", PEDS_CD4_PERC_STRS[i]);
		for (j = 0; j < OI_NUM; j++) {
			fprintf(printFile, "\t%lf", pedsInputs.probDeathAcuteOIUntreatedEarly[j][i][HIST_N]);
		}
	}
	for (i = 0; i < PEDS_CD4_PERC_NUM; i++) {
		fprintf(printFile, "\nProbDeathOIsUntreatedWithHist\t%s", PEDS_CD4_PERC_STRS[i]);
		for (j = 0; j < OI_NUM; j++) {
			fprintf(printFile, "\t%lf", pedsInputs.probDeathAcuteOIUntreatedEarly[j][i][HIST_Y]);
		}
	}
	for (i = CD4_NUM_STRATA - 1; i >= 0; i--) {
		fprintf(printFile, "\nProbDeathOIsTreatedNoHistLate\t%s", CD4_STRATA_STRS[i]);
		for (j = 0; j < OI_NUM; j++) {
			fprintf(printFile, "\t%lf", pedsInputs.probDeathAcuteOITreatedLate[j][i][HIST_N]);
		}
	}
	for (i = CD4_NUM_STRATA - 1; i >= 0; i--) {
		fprintf(printFile, "\nProbDeathOIsTreatedWithHistLate\t%s", CD4_STRATA_STRS[i]);
		for (j = 0; j < OI_NUM; j++) {
			fprintf(printFile, "\t%lf", pedsInputs.probDeathAcuteOITreatedLate[j][i][HIST_Y]);
		}
	}
	for (i = CD4_NUM_STRATA - 1; i >= 0; i--) {
		fprintf(printFile, "\nProbDeathOIsUntreatedNoHistLate\t%s", CD4_STRATA_STRS[i]);
		for (j = 0; j < OI_NUM; j++) {
			fprintf(printFile, "\t%lf", pedsInputs.probDeathAcuteOIUntreatedLate[j][i][HIST_N]);
		}
	}
	for (i = CD4_NUM_STRATA - 1; i >= 0; i--) {
		fprintf(printFile, "\nProbDeathOIsUntreatedWithHistLate\t%s", CD4_STRATA_STRS[i]);
		for (j = 0; j < OI_NUM; j++) {
			fprintf(printFile, "\t%lf", pedsInputs.probDeathAcuteOIUntreatedLate[j][i][HIST_Y]);
		}
	}

	fprintf(printFile, "\nMaxPedsCD4Perc");
	for (i = 0; i < PEDS_AGE_EARLY_NUM; i++) {
		fprintf(printFile, "\t%lf", pedsInputs.maxCD4Percentage[i]);
	}
	fprintf(printFile, "\nIntvlCD4TstPreARTPeds\t%d\t%d", pedsInputs.CD4TestingIntervalPreARTEarly,pedsInputs.CD4TestingIntervalPreARTLate);
	fprintf(printFile, "\nIntvlHVLTstPreARTPeds\t%d\t%d", pedsInputs.HVLTestingIntervalPreARTEarly,pedsInputs.HVLTestingIntervalPreARTLate);

	fprintf(printFile, "\nMthStageRateMultHIVDeathPedsEarly\t%d\t%d", pedsInputs.stageBoundsHIVDeathProbOnARTMultEarly[0],pedsInputs.stageBoundsHIVDeathProbOnARTMultEarly[1]);
	for (i = 0; i < PEDS_CD4_PERC_NUM; i++) {
		fprintf(printFile, "\nRateMultHIVDeathPedsEarly\t%s", PEDS_CD4_PERC_STRS[i]);
		for (j = 0; j < 3; j++) {
			fprintf(printFile, "\t%lf", pedsInputs.HIVDeathProbOnARTMultEarly[i][j]);
		}
	}
	fprintf(printFile, "\nMthStageRateMultOIsPedsEarly\t%d\t%d", pedsInputs.stageBoundsMonthlyOIProbOnARTMultEarly[0],pedsInputs.stageBoundsMonthlyOIProbOnARTMultEarly[1]);
	for (i = 0; i < PEDS_CD4_PERC_NUM; i++) {
		fprintf(printFile, "\nRateMultOIsPedsEarly\t%s", PEDS_CD4_PERC_STRS[i]);
		for (j = 0; j < 3; j++) {
			fprintf(printFile, "\t%lf", pedsInputs.monthlyOIProbOnARTMultEarly[i][j]);
		}
	}
	for (i = CD4_NUM_STRATA - 1; i >= 0; i--) {
		fprintf(printFile, "\nRateMultHIVDeathPedsLate\t%s", CD4_STRATA_STRS[i]);
		for (j = 0; j < HIST_EXT_NUM; j++) {
			fprintf(printFile, "\t%lf", pedsInputs.HIVDeathProbOnARTMultLate[j][i]);
		}
	}
	for (i = CD4_NUM_STRATA - 1; i >= 0; i--) {
		fprintf(printFile, "\nRateMultOIsPedsLate\t%s", CD4_STRATA_STRS[i]);
		for (j = 0; j < OI_NUM; j++) {
			fprintf(printFile, "\t%lf", pedsInputs.monthlyOIProbOnARTMultLate[i][j]);
		}
	}

	fprintf(printFile, "\nPriProphStartPeds\tagelwr");
	for ( i = 0; i < OI_NUM; ++i )
		fprintf(printFile, "\t%lf", pedsInputs.startProph[PROPH_PRIMARY].ageBounds[LOWER_BOUND][i]);
	fprintf(printFile, "\nPriProphStartPeds\tageupp");
	for ( i = 0; i < OI_NUM; ++i )
		fprintf(printFile, "\t%lf", pedsInputs.startProph[PROPH_PRIMARY].ageBounds[UPPER_BOUND][i]);

	fprintf(printFile, "\nPriProphStartPeds\tcd4Percupp");
	for ( i = 0; i < OI_NUM; ++i )
		fprintf(printFile, "\t%lf", pedsInputs.startProph[PROPH_PRIMARY].currCD4PercBounds[UPPER_BOUND][i]);
	fprintf(printFile, "\nPriProphStartPeds\tcd4Perclwr");
	for ( i = 0; i < OI_NUM; ++i )
		fprintf(printFile, "\t%lf", pedsInputs.startProph[PROPH_PRIMARY].currCD4PercBounds[LOWER_BOUND][i]);

	for ( j = 0; j < OI_NUM; ++j ) {
		fprintf(printFile, "\nPriProphStartPeds\t%s", OI_STRS[j]);
		for ( i = 0; i < OI_NUM; ++i )
			fprintf(printFile, "\t%d", pedsInputs.startProph[PROPH_PRIMARY].OIHistory[j][i]);
	}

	fprintf(printFile, "\nPriProphStartPeds_CondFirst\t%d", (int) pedsInputs.startProph[PROPH_PRIMARY].firstCondition);
	fprintf(printFile, "\nPriProphStartPeds_CondSecond\t%d", (int) pedsInputs.startProph[PROPH_PRIMARY].secondCondition);
	fprintf(printFile, "\nPriProphStartPeds_CondPar\t%d", (int) pedsInputs.startProph[PROPH_PRIMARY].parDirection);

	fprintf(printFile, "\nPriProphStopPeds\tagelwr");
	for ( i = 0; i < OI_NUM; ++i )
		fprintf(printFile, "\t%lf", pedsInputs.stopProph[PROPH_PRIMARY].ageLowerBound[i]);
	fprintf(printFile, "\nPriProphStopPeds\tCD4Perclwr");
	for ( i = 0; i < OI_NUM; ++i )
		fprintf(printFile, "\t%lf", pedsInputs.stopProph[PROPH_PRIMARY].currCD4PercLowerBound[i]);
	for ( j = 0; j < OI_NUM; ++j ) {
		fprintf(printFile, "\nPriProphStopPeds\t%s", OI_STRS[j]);
		for ( i = 0; i < OI_NUM; ++i )
			fprintf(printFile, "\t%d", pedsInputs.stopProph[PROPH_PRIMARY].OIHistory[j][i]);
	}
	fprintf(printFile, "\nPriProphStopPeds\tmthsOnProph");
	for ( i = 0; i < OI_NUM; ++i )
		fprintf(printFile, "\t%d", pedsInputs.stopProph[PROPH_PRIMARY].monthsOnProph[i]);

	fprintf(printFile, "\nPriProphStopPeds_CondFirst\t%d", (int) pedsInputs.stopProph[PROPH_PRIMARY].firstCondition);
	fprintf(printFile, "\nPriProphStopPeds_CondSecond\t%d", (int) pedsInputs.stopProph[PROPH_PRIMARY].secondCondition);
	fprintf(printFile, "\nPriProphStopPeds_CondPar\t%d",(int) pedsInputs.stopProph[PROPH_PRIMARY].parDirection);

	fprintf(printFile, "\nSecProphStartPeds\tagelwr");
	for ( i = 0; i < OI_NUM; ++i )
		fprintf(printFile, "\t%lf", pedsInputs.startProph[PROPH_SECONDARY].ageBounds[LOWER_BOUND][i]);
	fprintf(printFile, "\nSecProphStartPeds\tageupp");
	for ( i = 0; i < OI_NUM; ++i )
		fprintf(printFile, "\t%lf", pedsInputs.startProph[PROPH_SECONDARY].ageBounds[UPPER_BOUND][i]);

	fprintf(printFile, "\nSecProphStartPeds\tcd4Percupp");
	for ( i = 0; i < OI_NUM; ++i )
		fprintf(printFile, "\t%lf", pedsInputs.startProph[PROPH_SECONDARY].currCD4PercBounds[UPPER_BOUND][i]);
	fprintf(printFile, "\nSecProphStartPeds\tcd4Perclwr");
	for ( i = 0; i < OI_NUM; ++i )
		fprintf(printFile, "\t%lf", pedsInputs.startProph[PROPH_SECONDARY].currCD4PercBounds[LOWER_BOUND][i]);

	for ( j = 0; j < OI_NUM; ++j ) {
		fprintf(printFile, "\nSecProphStartPeds\t%s", OI_STRS[j]);
		for ( i = 0; i < OI_NUM; ++i )
			fprintf(printFile, "\t%d", pedsInputs.startProph[PROPH_SECONDARY].OIHistory[j][i]);
	}

	fprintf(printFile, "\nSecProphStartPeds_CondFirst\t%d", (int) pedsInputs.startProph[PROPH_SECONDARY].firstCondition);
	fprintf(printFile, "\nSecProphStartPeds_CondSecond\t%d", (int) pedsInputs.startProph[PROPH_SECONDARY].secondCondition);
	fprintf(printFile, "\nSecProphStartPeds_CondPar\t%d", (int) pedsInputs.startProph[PROPH_SECONDARY].parDirection);

	fprintf(printFile, "\nSecProphStopPeds\tagelwr");
	for ( i = 0; i < OI_NUM; ++i )
		fprintf(printFile, "\t%lf", pedsInputs.stopProph[PROPH_SECONDARY].ageLowerBound[i]);
	fprintf(printFile, "\nSecProphStopPeds\tCD4Perclwr");
	for ( i = 0; i < OI_NUM; ++i )
		fprintf(printFile, "\t%lf", pedsInputs.stopProph[PROPH_SECONDARY].currCD4PercLowerBound[i]);
	for ( j = 0; j < OI_NUM; ++j ) {
		fprintf(printFile, "\nSecProphStopPeds\t%s", OI_STRS[j]);
		for ( i = 0; i < OI_NUM; ++i )
			fprintf(printFile, "\t%d", pedsInputs.stopProph[PROPH_SECONDARY].OIHistory[j][i]);
	}
	fprintf(printFile, "\nSecProphStopPeds\tmthsOnProph");
	for ( i = 0; i < OI_NUM; ++i )
		fprintf(printFile, "\t%d", pedsInputs.stopProph[PROPH_SECONDARY].monthsOnProph[i]);

	fprintf(printFile, "\nSecProphStopPeds_CondFirst\t%d", (int) pedsInputs.stopProph[PROPH_SECONDARY].firstCondition);
	fprintf(printFile, "\nSecProphStopPeds_CondSecond\t%d", (int) pedsInputs.stopProph[PROPH_SECONDARY].secondCondition);
	fprintf(printFile, "\nSecProphStopPeds_CondPar\t%d", (int) pedsInputs.stopProph[PROPH_SECONDARY].parDirection);

	fprintf(printFile, "\nPedsARTstartMthStage");
	for (i=0;i<(NUM_ART_START_CD4PERC_PEDS-1);i++){
		fprintf(printFile, "\t%d",pedsInputs.startART.CD4PercStageMonths[i]);
	}
	for (i=0;i<NUM_ART_START_CD4PERC_PEDS;i++){
		fprintf(printFile, "\nPedsARTstart_CD4Perc%d\tupp", i);
		for (j=0;j<ART_NUM_LINES;j++){
			fprintf(printFile, "\t%lf", pedsInputs.startART.CD4PercBounds[i][j][UPPER_BOUND]);
		}
		fprintf(printFile, "\nPedsARTstart_CD4Perc%d\tlwr", i);
		for (j = 0; j < ART_NUM_LINES; ++j)
			fprintf(printFile, "\t%lf", pedsInputs.startART.CD4PercBounds[i][j][LOWER_BOUND]);
	}

	fprintf(printFile, "\nPedsARTstart_HVL\tupp");
	for (i = 0; i < ART_NUM_LINES; ++i)
		fprintf(printFile, "\t%d", pedsInputs.startART.HVLBounds[i][UPPER_BOUND]);
	fprintf(printFile, "\nPedsARTstart_HVL\tlwr");
	for (i = 0; i < ART_NUM_LINES; ++i)
		fprintf(printFile, "\t%d", pedsInputs.startART.HVLBounds[i][LOWER_BOUND]);

	for (j = 0; j < OI_NUM; ++j) {
		fprintf(printFile, "\nPedsARTstart_OIs\t%s", OI_STRS[j]);
		for (i = 0; i < ART_NUM_LINES; ++i) {
			fprintf(printFile, "\t%d", (int) pedsInputs.startART.OIHistory[i][j] );
		}
	}
	fprintf(printFile, "\nPedsARTstart_OIs\tnumOIs");
	for (i = 0; i < ART_NUM_LINES; ++i)
		fprintf(printFile, "\t%d", pedsInputs.startART.numOIs[i]);

	fprintf(printFile, "\nPedsARTstart\tminMthNum");
	for (i = 0; i < ART_NUM_LINES; ++i)
		fprintf(printFile, "\t%d", pedsInputs.startART.minMonthNum[i]);
	fprintf(printFile, "\nPedsARTstart\tMthsSincePrevRegStop");
	for (i = 0; i < ART_NUM_LINES; ++i)
		fprintf(printFile, "\t%d", pedsInputs.startART.monthsSincePrevRegimen[i]);

	fprintf(printFile, "\nPedsARTfail_hvlNumIncr");
	for ( i = 0; i < ART_NUM_LINES; ++i )
		fprintf(printFile, "\t%d", pedsInputs.failART[i].HVLNumIncrease);
	fprintf(printFile, "\nPedsARTfail_hvlAbsol\tuppBnd");
	for ( i = 0; i < ART_NUM_LINES; ++i )
		fprintf(printFile, "\t%d", pedsInputs.failART[i].HVLBounds[UPPER_BOUND]);
	fprintf(printFile, "\nPedsARTfail_hvlAbsol\tlwrBnd");
	for ( i = 0; i < ART_NUM_LINES; ++i )
		fprintf(printFile, "\t%d", pedsInputs.failART[i].HVLBounds[LOWER_BOUND]);
	fprintf(printFile, "\nPedsARTfail_hvlAtSetptAsFailDiag");
	for ( i = 0; i < ART_NUM_LINES; ++i ) {
		fprintf(printFile, "\t%d", (int) pedsInputs.failART[i].HVLFailAtSetpoint );
	}

	fprintf(printFile, "\nPedsARTfail_hvlMthsFromInit");
	for ( i = 0; i < ART_NUM_LINES; ++i )
		fprintf(printFile, "\t%d", pedsInputs.failART[i].HVLMonthsFromInit);
	fprintf(printFile, "\nPedsARTfail_cd4PercDrop");
	for ( i = 0; i < ART_NUM_LINES; ++i )
		fprintf(printFile, "\t%lf", pedsInputs.failART[i].CD4PercPercentageDrop);
	fprintf(printFile, "\nPedsARTfail_cd4BelowPreARTNadir");
	for ( i = 0; i < ART_NUM_LINES; ++i ) {
		fprintf(printFile, "\t%d", (int) pedsInputs.failART[i].CD4PercBelowPreARTNadir);
	}

	fprintf(printFile, "\nPedsARTfail_cd4AbsolOR\tuppBnd");
	for ( i = 0; i < ART_NUM_LINES; ++i )
		fprintf(printFile, "\t%lf", pedsInputs.failART[i].CD4PercBoundsOR[UPPER_BOUND]);
	fprintf(printFile, "\nPedsARTfail_cd4AbsolOR\tlwrBnd");
	for ( i = 0; i < ART_NUM_LINES; ++i )
		fprintf(printFile, "\t%lf", pedsInputs.failART[i].CD4PercBoundsOR[LOWER_BOUND]);

	fprintf(printFile, "\nPedsARTfail_cd4AbsolAND\tuppBnd");
	for ( i = 0; i < ART_NUM_LINES; ++i )
		fprintf(printFile, "\t%lf", pedsInputs.failART[i].CD4PercBoundsAND[UPPER_BOUND]);
	fprintf(printFile, "\nPedsARTfail_cd4AbsolAND\tlwrBnd");
	for ( i = 0; i < ART_NUM_LINES; ++i )
		fprintf(printFile, "\t%lf", pedsInputs.failART[i].CD4PercBoundsAND[LOWER_BOUND]);

	fprintf(printFile, "\nPedsARTfail_cd4MthsFromInit");
	for ( i = 0; i < ART_NUM_LINES; ++i )
		fprintf(printFile, "\t%d", pedsInputs.failART[i].CD4PercMonthsFromInit);

	for ( j = 0; j < OI_NUM; ++j ) {
		fprintf(printFile, "\nPedsARTfail_OIs\t%s", OI_STRS[j]);
		for ( i = 0; i < ART_NUM_LINES; ++i ){
			fprintf(printFile, "\t%d", (int) pedsInputs.failART[i].OIsEvent[j] );
		}	
	}
	fprintf(printFile, "\nPedsARTfail_OIsMinNum");
	for ( i = 0; i < ART_NUM_LINES; ++i )
		fprintf(printFile, "\t%d", pedsInputs.failART[i].OIsMinNum);
	fprintf(printFile, "\nPedsARTfail_OIsMthsFromInit");
	for ( i = 0; i < ART_NUM_LINES; ++i )
		fprintf(printFile, "\t%d", pedsInputs.failART[i].OIsMonthsFromInit);

	fprintf(printFile, "\nPedsARTfail_diagNumTestsFail");
	for ( i = 0; i < ART_NUM_LINES; ++i )
		fprintf(printFile, "\t%d", pedsInputs.failART[i].diagnoseNumTestsFail);
	fprintf(printFile, "\nPedsARTfail_diagUseHVLTestsConfirm");
	for ( i = 0; i < ART_NUM_LINES; ++i ) {
		fprintf(printFile, "\t%d", (int) pedsInputs.failART[i].diagnoseUseHVLTestsConfirm );
	}
	fprintf(printFile, "\nPedsARTfail_diagUseCD4TestsConfirm");
	for ( i = 0; i < ART_NUM_LINES; ++i ) {
		fprintf(printFile, "\t%d", (int) pedsInputs.failART[i].diagnoseUseCD4TestsConfirm);
	}
	fprintf(printFile, "\nPedsARTfail_diagNumTestsConfirm");
	for ( i = 0; i < ART_NUM_LINES; ++i )
		fprintf(printFile, "\t%d", pedsInputs.failART[i].diagnoseNumTestsConfirm);

	fprintf(printFile, "\nPedsARTstop_MaxMthsOnART");
	for ( i = 0; i < ART_NUM_LINES; ++i )
		fprintf(printFile, "\t%d", pedsInputs.stopART[i].maxMonthsOnART);
	fprintf(printFile, "\nPedsARTstop_MajorToxicity");
	for (i = 0; i < ART_NUM_LINES; i++) {
		fprintf(printFile, "\t%d", (int) pedsInputs.stopART[i].withMajorToxicty);
	}

	fprintf(printFile, "\nPedsARTstop_OnFailImmed");
	for ( i = 0; i < ART_NUM_LINES; ++i ) {
		fprintf(printFile, "\t%d", (int) pedsInputs.stopART[i].afterFailImmediate);
	}
	fprintf(printFile, "\nPedsARTstop_OnFailBelowCD4");
	for ( i = 0; i < ART_NUM_LINES; ++i )
		fprintf(printFile, "\t%lf", pedsInputs.stopART[i].afterFailCD4PercLowerBound);
	fprintf(printFile, "\nPedsARTstop_OnFailSevereOI");
	for ( i = 0; i < ART_NUM_LINES; ++i ) {
		fprintf(printFile, "\t%d", (int) pedsInputs.stopART[i].afterFailWithSevereOI);
	}
	fprintf(printFile, "\nPedsARTstop_OnFailMthsAfterObsv");
	for ( i = 0; i < ART_NUM_LINES; ++i )
		fprintf(printFile, "\t%d", pedsInputs.stopART[i].afterFailMonthsFromObserved);
	fprintf(printFile, "\nPedsARTstop_OnFailMinMthNum");
	for ( i = 0; i < ART_NUM_LINES; ++i )
		fprintf(printFile, "\t%d", pedsInputs.stopART[i].afterFailMinMonthNum);
	fprintf(printFile, "\nPedsARTstop_OnFailMthsFromInit");
	for ( i = 0; i < ART_NUM_LINES; ++i )
		fprintf(printFile, "\t%d", pedsInputs.stopART[i].afterFailMonthsFromInit);
} /* end printPedsInputs */

/* printPedsARTInputs prints data from the ARTs tab of the input sheet */
void SimContext::printPedsARTInputs(FILE* printFile) {
	int i, j, k;

	for (int artNum = 1; artNum <= ART_NUM_LINES; artNum++) {
		fprintf(printFile,"\nART%dIdPeds", artNum);
		// The Id is not saved in the model but we print for consistency 
		if (pedsARTInputs[artNum - 1] == NULL) {
			fprintf(printFile, "\t-1");
			continue;
		}
		PedsARTInputs pedsART = *(pedsARTInputs[artNum - 1]);

		fprintf(printFile,"\nART%dInitCostPeds", artNum);
		for (i = 0; i < PEDS_ART_COST_AGE_CAT_NUM; i++)
			fprintf(printFile, "\t%lf", pedsART.costInitial[i]);
		fprintf(printFile,"\nART%dMthCostPeds", artNum);
		for (i = 0; i < PEDS_ART_COST_AGE_CAT_NUM; i++)
			fprintf(printFile, "\t%lf", pedsART.costMonthly[i]);

		fprintf(printFile,"\nART%dEffTimeHorizonPeds\t%d\t%d", artNum, pedsART.efficacyTimeHorizonEarly, pedsART.efficacyTimeHorizonLate );

		fprintf(printFile,"\nART%dMthForceFailPeds\t%d\t%d", artNum, pedsART.forceFailAtMonthEarly, pedsART.forceFailAtMonthLate );

		fprintf(printFile,"\nART%dMthStageCD4Eff_SuccPedsEarly\t%d\t%d", artNum, pedsART.stageBoundsCD4PercentageChangeOnSuppARTEarly[0], pedsART.stageBoundsCD4PercentageChangeOnSuppARTEarly[1]);

		for (j = 0; j < PEDS_AGE_EARLY_NUM; j++) {
			for (k = 0; k < CD4_RESPONSE_NUM_TYPES; k++) {
				fprintf(printFile, "\nART%dCD4EffSlope_SuccPedsEarly\t%s%s\t%lf\t%lf\t%lf\t%lf\t%lf\t%lf", artNum, PEDS_AGE_CAT_STRS[j], CD4_RESPONSE_STRS[k],
					pedsART.CD4PercentageChangeOnSuppARTMeanEarly[j][k][0], pedsART.CD4PercentageChangeOnSuppARTStdDevEarly[j][k][0],
					pedsART.CD4PercentageChangeOnSuppARTMeanEarly[j][k][1], pedsART.CD4PercentageChangeOnSuppARTStdDevEarly[j][k][1],
					pedsART.CD4PercentageChangeOnSuppARTMeanEarly[j][k][2], pedsART.CD4PercentageChangeOnSuppARTStdDevEarly[j][k][2]);
			}
		}
		fprintf(printFile,"\nART%dMthStageCD4Eff_SuccPedsLate\t%d\t%d", artNum, pedsART.stageBoundsCD4ChangeOnSuppARTLate[0], pedsART.stageBoundsCD4ChangeOnSuppARTLate[1]);
		for (j = 0; j < CD4_RESPONSE_NUM_TYPES; j++) {
			fprintf(printFile, "\nART%dCD4EffSlope_SuccPedsLate\t%s\t%lf\t%lf\t%lf\t%lf\t%lf\t%lf", artNum, CD4_RESPONSE_STRS[j],			
				pedsART.CD4ChangeOnSuppARTMeanLate[j][0], pedsART.CD4ChangeOnSuppARTStdDevLate[j][0],
				pedsART.CD4ChangeOnSuppARTMeanLate[j][1], pedsART.CD4ChangeOnSuppARTStdDevLate[j][1],
				pedsART.CD4ChangeOnSuppARTMeanLate[j][2], pedsART.CD4ChangeOnSuppARTStdDevLate[j][2]);
		}
		
		fprintf(printFile,"\nART%dMthStageCD4Eff_FailPedsEarly\t%d", artNum, pedsART.stageBoundCD4PercentageChangeOnARTFailEarly);
		for (j = 0; j < CD4_RESPONSE_NUM_TYPES; j++) {
			fprintf(printFile, "\nART%dCD4EffMult_FailPedsEarly\t%s\t%lf\t%lf", artNum,	CD4_RESPONSE_STRS[j], 
				pedsART.CD4PercentageMultiplierOnFailedARTEarly[j][0],
				pedsART.CD4PercentageMultiplierOnFailedARTEarly[j][1]);
		}
		fprintf(printFile,"\nART%dMthCD4SecStdDevPedsEarly\t%lf", artNum, pedsART.secondaryCD4PercentageChangeOnARTStdDevEarly);
		fprintf(printFile,"\nART%dMthStageCD4Eff_FailPedsLate\t%d", artNum, pedsART.stageBoundCD4ChangeOnARTFailLate);
		fprintf(printFile,"");
		for (j = 0; j < CD4_RESPONSE_NUM_TYPES; j++) {
			fprintf(printFile, "\nART%dCD4EffMult_FailPedsLate\t%s\t%lf\t%lf", artNum, CD4_RESPONSE_STRS[j],
				pedsART.CD4MultiplierOnFailedARTLate[j][0],
				pedsART.CD4MultiplierOnFailedARTLate[j][1]);
		}
		fprintf(printFile,"\nART%dMthCD4SecStdDevPedsLate\t%lf", artNum, pedsART.secondaryCD4ChangeOnARTStdDevLate);

		fprintf(printFile,"\nART%dCD4EffOffART_SuccPedsEarly\t%lf\t%lf", artNum, pedsART.monthlyCD4PercentageMultiplierOffARTPreSetpointEarly[ART_EFF_SUCCESS],pedsART.monthlyCD4PercentageMultiplierOffARTPostSetpointEarly[ART_EFF_SUCCESS]);
		fprintf(printFile,"\nART%dCD4EffOffART_FailPedsEarly\t%lf\t%lf", artNum, pedsART.monthlyCD4PercentageMultiplierOffARTPreSetpointEarly[ART_EFF_FAILURE],pedsART.monthlyCD4PercentageMultiplierOffARTPostSetpointEarly[ART_EFF_FAILURE]);
		fprintf(printFile,"\nART%dCD4EffOffART_SuccPedsLate\t%lf\t%lf", artNum, pedsART.monthlyCD4MultiplierOffARTPreSetpointLate[ART_EFF_SUCCESS],pedsART.monthlyCD4MultiplierOffARTPostSetpointLate[ART_EFF_SUCCESS]);
		fprintf(printFile,"\nART%dCD4EffOffART_FailPedsLate\t%lf\t%lf", artNum, pedsART.monthlyCD4MultiplierOffARTPreSetpointLate[ART_EFF_FAILURE],pedsART.monthlyCD4MultiplierOffARTPostSetpointLate[ART_EFF_FAILURE]);

		fprintf(printFile,"\nART%dHVLChgProbPedsEarly\tSupp\t%lf\t%d", artNum, pedsART.monthlyProbHVLChangeEarly[ART_EFF_SUCCESS],
				pedsART.monthlyNumStrataHVLChangeEarly[ART_EFF_SUCCESS]);
		
		fprintf(printFile,"\nART%dHVLChgProbPedsEarly\tFail\t%lf\t%d", artNum, pedsART.monthlyProbHVLChangeEarly[ART_EFF_FAILURE],
				pedsART.monthlyNumStrataHVLChangeEarly[ART_EFF_FAILURE]);
		fprintf(printFile,"\nART%dHVLChgProbPedsLate\tSupp\t%lf\t%d", artNum, pedsART.monthlyProbHVLChangeLate[ART_EFF_SUCCESS],
				pedsART.monthlyNumStrataHVLChangeLate[ART_EFF_SUCCESS]);
		fprintf(printFile,"\nART%dHVLChgProbPedsLate\tFail\t%lf\t%d", artNum, pedsART.monthlyProbHVLChangeLate[ART_EFF_FAILURE],
				pedsART.monthlyNumStrataHVLChangeLate[ART_EFF_FAILURE]);

		fprintf(printFile,"\nPedsART%dPropMthCostNonRespondersEarly\t%lf", artNum, pedsART.propMthCostNonRespondersEarly);

		fprintf(printFile,"\nPedsART%dProbRestartRegimenEarly\t%lf\t%lf\t%lf", artNum, pedsART.probRestartARTRegimenAfterFailureEarly[RESP_TYPE_FULL], pedsART.probRestartARTRegimenAfterFailureEarly[RESP_TYPE_PARTIAL], pedsART.probRestartARTRegimenAfterFailureEarly[RESP_TYPE_NON]);

		fprintf(printFile,"\nPedsART%dHetPropRespRegCoeffEarly\t%lf\t%lf", artNum, pedsART.propRespondARTRegimenLogitMeanEarly, pedsART.propRespondARTRegimenLogitStdDevEarly);

		fprintf(printFile,"\nPedsART%dHetOutcomesEarly\tSupp\t%lf\t%lf\t%lf\t%lf\t%lf", artNum, pedsART.responseTypeThresholdsEarly[HET_OUTCOME_SUPP][0], pedsART.responseTypeThresholdsEarly[HET_OUTCOME_SUPP][1], pedsART.responseTypeValuesEarly[HET_OUTCOME_SUPP][0], pedsART.responseTypeValuesEarly[HET_OUTCOME_SUPP][1], pedsART.responseTypeExponentsEarly[HET_OUTCOME_SUPP]);

		fprintf(printFile,"\nPedsART%dHetOutcomesEarly\tLateFail\t%lf\t%lf\t%lf\t%lf\t%lf", artNum, pedsART.responseTypeThresholdsEarly[HET_OUTCOME_LATEFAIL][0], pedsART.responseTypeThresholdsEarly[HET_OUTCOME_LATEFAIL][1], pedsART.responseTypeValuesEarly[HET_OUTCOME_LATEFAIL][0], pedsART.responseTypeValuesEarly[HET_OUTCOME_LATEFAIL][1], pedsART.responseTypeExponentsEarly[HET_OUTCOME_LATEFAIL]);

		fprintf(printFile,"\nPedsART%dHetOutcomesEarly\tARTEffectOI\t%lf\t%lf", artNum, pedsART.responseTypeThresholdsEarly[HET_OUTCOME_ARTEFFECT_OI][0], pedsART.responseTypeThresholdsEarly[HET_OUTCOME_ARTEFFECT_OI][1]);

		fprintf(printFile, "\nPedsART%dHetOutcomesEarly\tARTEffectCHRMs\t%lf\t%lf", artNum, pedsART.responseTypeThresholdsEarly[HET_OUTCOME_ARTEFFECT_CHRMS][0], pedsART.responseTypeThresholdsEarly[HET_OUTCOME_ARTEFFECT_CHRMS][1]);

		fprintf(printFile,"\nPedsART%dHetOutcomesEarly\tARTEffectMort\t%lf\t%lf", artNum, pedsART.responseTypeThresholdsEarly[HET_OUTCOME_ARTEFFECT_MORT][0], pedsART.responseTypeThresholdsEarly[HET_OUTCOME_ARTEFFECT_MORT][1]);

		fprintf(printFile,"\nPedsART%dHetOutcomesEarly\tResist\t%lf\t%lf", artNum, pedsART.responseTypeThresholdsEarly[HET_OUTCOME_RESIST][0], pedsART.responseTypeThresholdsEarly[HET_OUTCOME_RESIST][1]);

		fprintf(printFile,"\nPedsART%dHetOutcomesEarly\tTox\t%lf\t%lf", artNum, pedsART.responseTypeThresholdsEarly[HET_OUTCOME_TOX][0], pedsART.responseTypeThresholdsEarly[HET_OUTCOME_TOX][1]);
		
		fprintf(printFile,"\nPedsART%dHetOutcomesEarly\tCost\t%lf\t%lf", artNum, pedsART.responseTypeThresholdsEarly[HET_OUTCOME_COST][0], pedsART.responseTypeThresholdsEarly[HET_OUTCOME_COST][1]);
		
		fprintf(printFile,"\nPedsART%dHetOutcomesEarly\tRestartAfterFail\t%lf\t%lf", artNum, pedsART.responseTypeThresholdsEarly[HET_OUTCOME_RESTART][0], pedsART.responseTypeThresholdsEarly[HET_OUTCOME_RESTART][1]);
		
		fprintf(printFile,"\nPedsART%dHetOutcomesEarly\tResuppression\t%lf\t%lf\t%lf\t%lf\t%lf", artNum, pedsART.responseTypeThresholdsEarly[HET_OUTCOME_RESUPP][0], pedsART.responseTypeThresholdsEarly[HET_OUTCOME_RESUPP][1], pedsART.responseTypeValuesEarly[HET_OUTCOME_RESUPP][0], pedsART.responseTypeValuesEarly[HET_OUTCOME_RESUPP][1], pedsART.responseTypeExponentsEarly[HET_OUTCOME_RESUPP]);

		fprintf(printFile,"\nPedsART%dARTEffectOnFailedARTEarly\t%d", artNum, (int) pedsART.applyARTEffectOnFailedARTEarly);
		
		fprintf(printFile,"\nPedsART%dPropMthCostNonRespondersLate\t%lf", artNum, pedsART.propMthCostNonRespondersLate);

		fprintf(printFile,"\nPedsART%dProbRestartRegimenLate\t%lf\t%lf\t%lf", artNum, pedsART.probRestartARTRegimenAfterFailureLate[RESP_TYPE_FULL], pedsART.probRestartARTRegimenAfterFailureLate[RESP_TYPE_PARTIAL], pedsART.probRestartARTRegimenAfterFailureLate[RESP_TYPE_NON]);

		fprintf(printFile,"\nPedsART%dHetPropRespRegCoeffLate\t%lf\t%lf", artNum, pedsART.propRespondARTRegimenLogitMeanLate, pedsART.propRespondARTRegimenLogitStdDevLate);

		fprintf(printFile,"\nPedsART%dHetOutcomesLate\tSupp\t%lf\t%lf\t%lf\t%lf\t%lf", artNum, pedsART.responseTypeThresholdsLate[HET_OUTCOME_SUPP][0], pedsART.responseTypeThresholdsLate[HET_OUTCOME_SUPP][1], pedsART.responseTypeValuesLate[HET_OUTCOME_SUPP][0], pedsART.responseTypeValuesLate[HET_OUTCOME_SUPP][1], pedsART.responseTypeExponentsLate[HET_OUTCOME_SUPP]);

		fprintf(printFile,"\nPedsART%dHetOutcomesLate\tLateFail\t%lf\t%lf\t%lf\t%lf\t%lf", artNum, pedsART.responseTypeThresholdsLate[HET_OUTCOME_LATEFAIL][0], pedsART.responseTypeThresholdsLate[HET_OUTCOME_LATEFAIL][1], pedsART.responseTypeValuesLate[HET_OUTCOME_LATEFAIL][0], pedsART.responseTypeValuesLate[HET_OUTCOME_LATEFAIL][1], pedsART.responseTypeExponentsLate[HET_OUTCOME_LATEFAIL]);

		fprintf(printFile,"\nPedsART%dHetOutcomesLate\tARTEffectOI\t%lf\t%lf", artNum, pedsART.responseTypeThresholdsLate[HET_OUTCOME_ARTEFFECT_OI][0], pedsART.responseTypeThresholdsLate[HET_OUTCOME_ARTEFFECT_OI][1]);

		fprintf(printFile,"\nPedsART%dHetOutcomesLate\tARTEffectCHRMs\t%lf\t%lf", artNum, pedsART.responseTypeThresholdsLate[HET_OUTCOME_ARTEFFECT_CHRMS][0], pedsART.responseTypeThresholdsLate[HET_OUTCOME_ARTEFFECT_CHRMS][1]);

		fprintf(printFile,"\nPedsART%dHetOutcomesLate\tARTEffectMort\t%lf\t%lf", artNum, pedsART.responseTypeThresholdsLate[HET_OUTCOME_ARTEFFECT_MORT][0], pedsART.responseTypeThresholdsLate[HET_OUTCOME_ARTEFFECT_MORT][1]);

		fprintf(printFile,"\nPedsART%dHetOutcomesLate\tResist\t%lf\t%lf", artNum, pedsART.responseTypeThresholdsLate[HET_OUTCOME_RESIST][0], pedsART.responseTypeThresholdsLate[HET_OUTCOME_RESIST][1]);

		fprintf(printFile,"\nPedsART%dHetOutcomesLate\tTox\t%lf\t%lf", artNum, pedsART.responseTypeThresholdsLate[HET_OUTCOME_TOX][0], pedsART.responseTypeThresholdsLate[HET_OUTCOME_TOX][1]);

		fprintf(printFile,"\nPedsART%dHetOutcomesLate\tCost\t%lf\t%lf", artNum, pedsART.responseTypeThresholdsLate[HET_OUTCOME_COST][0], pedsART.responseTypeThresholdsLate[HET_OUTCOME_COST][1]);

		fprintf(printFile,"\nPedsART%dHetOutcomesLate\tRestartAfterFail\t%lf\t%lf", artNum, pedsART.responseTypeThresholdsLate[HET_OUTCOME_RESTART][0], pedsART.responseTypeThresholdsLate[HET_OUTCOME_RESTART][1]);

		fprintf(printFile,"\nPedsART%dHetOutcomesLate\tResuppression\t%lf\t%lf\t%lf\t%lf\t%lf", artNum, pedsART.responseTypeThresholdsLate[HET_OUTCOME_RESUPP][0], pedsART.responseTypeThresholdsLate[HET_OUTCOME_RESUPP][1], pedsART.responseTypeValuesLate[HET_OUTCOME_RESUPP][0], pedsART.responseTypeValuesLate[HET_OUTCOME_RESUPP][1], pedsART.responseTypeExponentsLate[HET_OUTCOME_RESUPP]);
		fprintf(printFile,"\nPedsART%dARTEffectOnFailedARTLate\t%d", artNum, (int) pedsART.applyARTEffectOnFailedARTLate) ;
	}
} /* end printPedsARTInputs */

/* printPedsCostInputs prints data from the PedsCost tab of the input sheet */
void SimContext::printPedsCostInputs(FILE* printFile) {
	int i, j, k;

	for (int t=1; t <=PEDS_COST_AGE_CAT_NUM;t++){
		for ( i = 0; i < OI_NUM; ++i ) {
			fprintf(printFile,"\nPeds%dCostAcuteOI_noART_treated\t%s", t, OI_STRS[i] );
			for (j = 0; j < COST_NUM_TYPES; j++) {
				fprintf(printFile, "\t%lf", pedsCostInputs.acuteOICostTreated[t-1][ART_OFF_STATE][i][j]);
			}
		}
		for ( i = 0; i < OI_NUM; ++i ) {
			fprintf(printFile,"\nPeds%dCostAcuteOI_noART_untreated\t%s", t, OI_STRS[i] );
			for (j = 0; j < COST_NUM_TYPES; j++) {
				fprintf(printFile, "\t%lf", pedsCostInputs.acuteOICostUntreated[t-1][ART_OFF_STATE][i][j]);
			}
		}
		for ( i = 0; i < OI_NUM; ++i ) {
			fprintf(printFile,"\nPeds%dCostAcuteOI_onART_treated\t%s", t, OI_STRS[i] );
			for (j = 0; j < COST_NUM_TYPES; j++) {
				fprintf(printFile, "\t%lf", pedsCostInputs.acuteOICostTreated[t-1][ART_ON_STATE][i][j]);
			}
		}
		for ( i = 0; i < OI_NUM; ++i ) {
			fprintf(printFile,"\nPeds%dCostAcuteOI_onART_untreated\t%s", t, OI_STRS[i] );
			for (j = 0; j < COST_NUM_TYPES; j++) {
				fprintf(printFile, "\t%lf", pedsCostInputs.acuteOICostUntreated[t-1][ART_ON_STATE][i][j]);
			}
		}

		fprintf(printFile,"\nPeds%dCostCD4Test", t);
		for (i = 0; i < COST_NUM_TYPES; i++) {
			fprintf(printFile, "\t%lf", pedsCostInputs.CD4TestCost[t-1][i]);
		}
		fprintf(printFile,"\nPeds%dCostHVLTest", t);
		for (i = 0; i < COST_NUM_TYPES; i++) {
			fprintf(printFile, "\t%lf", pedsCostInputs.HVLTestCost[t-1][i]);
		}

		for ( i = 0; i < DTH_NUM_CAUSES_BASIC; ++i ) {
			fprintf(printFile,"\nPeds%dCostDth_noART_treated\t%s", t, DTH_CAUSES_STRS[i]);
			for (j = 0; j < COST_NUM_TYPES; j++) {
				fprintf(printFile, "\t%lf", pedsCostInputs.deathCostTreated[t-1][ART_OFF_STATE][i][j]);
			}
		}
		for ( i = 0; i < DTH_NUM_CAUSES_BASIC; ++i ) {
			fprintf(printFile,"\nPeds%dCostDth_noART_untreated\t%s", t, DTH_CAUSES_STRS[i]);
			for (j = 0; j < COST_NUM_TYPES; j++) {
				fprintf(printFile, "\t%lf", pedsCostInputs.deathCostUntreated[t-1][ART_OFF_STATE][i][j]);
			}
		}
		for ( i = 0; i < DTH_NUM_CAUSES_BASIC; ++i ) {
			fprintf(printFile,"\nPeds%dCostDth_onART_treated\t%s", t, DTH_CAUSES_STRS[i]);
			for (j = 0; j < COST_NUM_TYPES; j++) {
				fprintf(printFile, "\t%lf", pedsCostInputs.deathCostTreated[t-1][ART_ON_STATE][i][j]);
			}
		}
		for ( i = 0; i < DTH_NUM_CAUSES_BASIC; ++i ) {
			fprintf(printFile,"\nPeds%dCostDth_onART_untreated\t%s", t, DTH_CAUSES_STRS[i]);
			for (j = 0; j < COST_NUM_TYPES; j++) {
				fprintf(printFile, "\t%lf", pedsCostInputs.deathCostUntreated[t-1][ART_ON_STATE][i][j]);
			}
		}
	}

	fprintf(printFile, "\nPedsCostRoutine_HIVneg_dmed");
	for (i = 0; i < GENDER_NUM; i++) {
		for (j = 0; j < PEDS_COST_AGE_CAT_NUM; j++) {
			fprintf(printFile, "\t%lf", pedsCostInputs.routineCareCostHIVNegative[i][j][COST_DIR_MED]);
		}
	}
	fprintf(printFile, "\nPedsCostRoutine_HIVneg_nmed");
	for (i = 0; i < GENDER_NUM; i++) {
		for (j = 0; j < PEDS_COST_AGE_CAT_NUM; j++) {
			fprintf(printFile, "\t%lf", pedsCostInputs.routineCareCostHIVNegative[i][j][COST_DIR_NONMED]);
		}
	}
	fprintf(printFile, "\nPedsCostRoutine_HIVneg_time");
	for (i = 0; i < GENDER_NUM; i++) {
		for (j = 0; j < PEDS_COST_AGE_CAT_NUM; j++) {
			fprintf(printFile, "\t%lf", pedsCostInputs.routineCareCostHIVNegative[i][j][COST_TIME]);
		}
	}
	fprintf(printFile, "\nPedsCostRoutine_HIVneg_indr");
	for (i = 0; i < GENDER_NUM; i++) {
		for (j = 0; j < PEDS_COST_AGE_CAT_NUM; j++) {
			fprintf(printFile, "\t%lf", pedsCostInputs.routineCareCostHIVNegative[i][j][COST_INDIR]);
		}
	}

	for (i = CD4_NUM_STRATA - 1; i >= 0; i--) {
		fprintf(printFile, "\nPedsCostRoutine_HIVpos_noART_dmed\t%s", CD4_STRATA_STRS[i]);
		for (j = 0; j < GENDER_NUM; j++) {
			for (k = 0; k < PEDS_COST_AGE_CAT_NUM; k++) {
				fprintf(printFile, "\t%lf", pedsCostInputs.routineCareCostHIVPositive[ART_OFF_STATE][i][j][k][COST_DIR_MED]);
				}
		}
		fprintf(printFile, "\nPedsCostRoutine_HIVpos_noART_nmed\t%s", CD4_STRATA_STRS[i]);
		for (j = 0; j < GENDER_NUM; j++) {
			for (k = 0; k < PEDS_COST_AGE_CAT_NUM; k++) {
				fprintf(printFile, "\t%lf", pedsCostInputs.routineCareCostHIVPositive[ART_OFF_STATE][i][j][k][COST_DIR_NONMED]);
			}
		}
		fprintf(printFile, "\nPedsCostRoutine_HIVpos_noART_time\t%s", CD4_STRATA_STRS[i]);
		for (j = 0; j < GENDER_NUM; j++) {
			for (k = 0; k < PEDS_COST_AGE_CAT_NUM; k++) {
				fprintf(printFile, "\t%lf", pedsCostInputs.routineCareCostHIVPositive[ART_OFF_STATE][i][j][k][COST_TIME]);
			}
		}
		fprintf(printFile, "\nPedsCostRoutine_HIVpos_noART_indr\t%s", CD4_STRATA_STRS[i]);
		for (j = 0; j < GENDER_NUM; j++) {
			for (k = 0; k < PEDS_COST_AGE_CAT_NUM; k++) {
				fprintf(printFile, "\t%lf", pedsCostInputs.routineCareCostHIVPositive[ART_OFF_STATE][i][j][k][COST_INDIR]);
			}
		}
	}

	for (i = CD4_NUM_STRATA - 1; i >= 0; i--) {
		fprintf(printFile, "\nPedsCostRoutine_HIVpos_onART_dmed\t%s", CD4_STRATA_STRS[i]);
		for (j = 0; j < GENDER_NUM; j++) {
			for (k = 0; k < PEDS_COST_AGE_CAT_NUM; k++) {
				fprintf(printFile, "\t%lf", pedsCostInputs.routineCareCostHIVPositive[ART_ON_STATE][i][j][k][COST_DIR_MED]);

			}
		}
		fprintf(printFile, "\nPedsCostRoutine_HIVpos_onART_nmed\t%s", CD4_STRATA_STRS[i]);
		for (j = 0; j < GENDER_NUM; j++) {
			for (k = 0; k < PEDS_COST_AGE_CAT_NUM; k++) {
				fprintf(printFile, "\t%lf", pedsCostInputs.routineCareCostHIVPositive[ART_ON_STATE][i][j][k][COST_DIR_NONMED]);
			}
		}
		fprintf(printFile, "\nPedsCostRoutine_HIVpos_onART_time\t%s", CD4_STRATA_STRS[i]);
		for (j = 0; j < GENDER_NUM; j++) {
			for (k = 0; k < PEDS_COST_AGE_CAT_NUM; k++) {
				fprintf(printFile, "\t%lf", pedsCostInputs.routineCareCostHIVPositive[ART_ON_STATE][i][j][k][COST_TIME]);
			}
		}
		fprintf(printFile, "\nPedsCostRoutine_HIVpos_onART_indr\t%s", CD4_STRATA_STRS[i]);
		for (j = 0; j < GENDER_NUM; j++) {
			for (k = 0; k < PEDS_COST_AGE_CAT_NUM; k++) {
				fprintf(printFile, "\t%lf", pedsCostInputs.routineCareCostHIVPositive[ART_ON_STATE][i][j][k][COST_INDIR]);
			}
		}
	}
} /* end printPedsCostInputs */

/* printEIDInputs prints data from the EID tab of the input sheet */
void SimContext::printEIDInputs(FILE* printFile) {
	int i;

	fprintf(printFile, "\nEnableHIVtestEID\t%d",(int) eidInputs.enableHIVTestingEID);
	fprintf(printFile, "\nAltStopRuleEnableEID\t%d", (int) eidInputs.useAlternateStoppingRuleEID);
	fprintf(printFile, "\nAltStopRuleTotHIVEID\t%ld", eidInputs.totalCohortsWithHIVPositiveLimitEID );
	fprintf(printFile, "\nAltStopRuleTotCohortEID\t%ld", eidInputs.totalCohortsLimitEID );

	fprintf(printFile, "\nEIDTestingAdminAssayUnknownPos");
	for(i = 0; i < EID_NUM_ASSAYS; i++)
		fprintf(printFile, "\t%d", eidInputs.testingAdminAssay[PEDS_MATERNAL_KNOWLEDGE_NOT_KNOWN_POSITIVE][i]);
	fprintf(printFile, "\nEIDTestingAdminAgeUnknownPos");
	for(i = 0; i < EID_NUM_ASSAYS; i++)
		fprintf(printFile, "\t%d", eidInputs.testingAdminAge[PEDS_MATERNAL_KNOWLEDGE_NOT_KNOWN_POSITIVE][i]);
	fprintf(printFile, "\nEIDTestingAdminProbPresentUnknownPos");
	for(i = 0; i < EID_NUM_ASSAYS; i++)
		fprintf(printFile, "\t%lf", eidInputs.testingAdminProbPresent[PEDS_MATERNAL_KNOWLEDGE_NOT_KNOWN_POSITIVE][i]);
	fprintf(printFile, "\nEIDTestingAdminProbNonMaternalUnknownPos");
	for(i = 0; i < EID_NUM_ASSAYS; i++)
		fprintf(printFile, "\t%lf", eidInputs.testingAdminProbNonMaternalCaregiver[PEDS_MATERNAL_KNOWLEDGE_NOT_KNOWN_POSITIVE][i]);
	fprintf(printFile, "\nEIDTestingAdminEIDVisitUnknownPos");
	for(i = 0; i < EID_NUM_ASSAYS; i++){
		fprintf(printFile, "\t%d", (int) eidInputs.testingAdminIsEIDVisit[PEDS_MATERNAL_KNOWLEDGE_NOT_KNOWN_POSITIVE][i]);
	}
	fprintf(printFile, "\nEIDTestingAdminReofferUnknownPos");
	for(i = 0; i < EID_NUM_ASSAYS; i++){
		fprintf(printFile, "\t%d", (int) eidInputs.testingAdminReofferTestIfMissed[PEDS_MATERNAL_KNOWLEDGE_NOT_KNOWN_POSITIVE][i]);
	}

	fprintf(printFile, "\nEIDTestingAdminAssayKnownPos");
	for(i = 0; i < EID_NUM_ASSAYS; i++)
		fprintf(printFile, "\t%d", eidInputs.testingAdminAssay[PEDS_MATERNAL_KNOWLEDGE_KNOWN_POSITIVE][i]);
	fprintf(printFile, "\nEIDTestingAdminAgeKnownPos");
	for(i = 0; i < EID_NUM_ASSAYS; i++)
		fprintf(printFile, "\t%d", eidInputs.testingAdminAge[PEDS_MATERNAL_KNOWLEDGE_KNOWN_POSITIVE][i]);
	fprintf(printFile, "\nEIDTestingAdminProbPresentKnownPos");
	for(i = 0; i < EID_NUM_ASSAYS; i++)
		fprintf(printFile, "\t%lf", eidInputs.testingAdminProbPresent[PEDS_MATERNAL_KNOWLEDGE_KNOWN_POSITIVE][i]);
	fprintf(printFile, "\nEIDTestingAdminProbNonMaternalKnownPos");
	for(i = 0; i < EID_NUM_ASSAYS; i++)
		fprintf(printFile, "\t%lf", eidInputs.testingAdminProbNonMaternalCaregiver[PEDS_MATERNAL_KNOWLEDGE_KNOWN_POSITIVE][i]);
	fprintf(printFile, "\nEIDTestingAdminEIDVisitKnownPos");
	for(i = 0; i < EID_NUM_ASSAYS; i++){
		fprintf(printFile, "\t%d", (int) eidInputs.testingAdminIsEIDVisit[PEDS_MATERNAL_KNOWLEDGE_KNOWN_POSITIVE][i] );
	}
	fprintf(printFile, "\nEIDTestingAdminReofferKnownPos");
	for(i = 0; i < EID_NUM_ASSAYS; i++){
		fprintf(printFile, "\t%d", (int) eidInputs.testingAdminReofferTestIfMissed[PEDS_MATERNAL_KNOWLEDGE_KNOWN_POSITIVE][i] );
	}

	fprintf(printFile, "\nEIDAgeSeroreversion\t%d\t%d", eidInputs.ageOfSeroreversionMean, eidInputs.ageOfSeroreversionStdDev);
	fprintf(printFile, "\nEIDMultProbPresentIfMissedVisit\t%lf", eidInputs.probMultMissedVisit);
	fprintf(printFile, "\nEIDMultProbOfferIfNonMaternal\t%lf", eidInputs.probMultNonMaternalCaregiver);
	fprintf(printFile, "\nEIDProbKnowledgePriorResult\t%lf", eidInputs.probKnowedgePriorResult);

	fprintf(printFile, "\nEIDCostVisit");
	for(i = 0; i < EID_COST_VISIT_NUM; i++)
		fprintf(printFile, "\t%lf", eidInputs.costVisit[i]);
	fprintf(printFile, "\nEIDProbDetectionOnOI");
	for (i = 0; i < OI_NUM; ++i) {
		fprintf(printFile, "\t%lf", eidInputs.probHIVDetectionWithOI[i] );
	}

	fprintf(printFile, "\nEIDProbOIDetectionConfirmedLabTest\t%lf", eidInputs.probHIVDetectionWithOIConfirmedByLab );

	fprintf(printFile, "\nEIDOILabTestMonthsThreshold\t%d", eidInputs.hivDetectionWithOIMonthsThreshold );

	fprintf(printFile, "\nEIDOIAssayUnknownPos\t%d\t%d", eidInputs.hivDetectionWithOIAssayBeforeN1[PEDS_MATERNAL_KNOWLEDGE_NOT_KNOWN_POSITIVE],
			eidInputs.hivDetectionWithOIAssayAfterN1[PEDS_MATERNAL_KNOWLEDGE_NOT_KNOWN_POSITIVE]);

	fprintf(printFile, "\nEIDOIAssayKnownPos\t%d\t%d", eidInputs.hivDetectionWithOIAssayBeforeN1[PEDS_MATERNAL_KNOWLEDGE_KNOWN_POSITIVE],
			eidInputs.hivDetectionWithOIAssayAfterN1[PEDS_MATERNAL_KNOWLEDGE_KNOWN_POSITIVE]);

	/** Infant HIV Proph */
	for (int prophNum = 0; prophNum < INFANT_HIV_PROPHS_NUM; ++prophNum){
        EIDInputs::InfantHIVProph infantProph = eidInputs.infantHIVProphs[prophNum];

        // Eligibility
        fprintf(printFile,"\nInfantHIVProph%dEnable\t%d", prophNum, (int) infantProph.infantProphEnabled);
        fprintf(printFile,"\nInfantHIVProph%dMaxAge\t%d", prophNum, infantProph.infantProphMaxAge);
        fprintf(printFile,"\nInfantHIVProph%dMaternalHIVStatusKnown\t%d", prophNum, infantProph.infantProphEligibilityMaternalStatusKnown);
        fprintf(printFile,"\nInfantHIVProph%dMaternalHIVStatusPositive\t%d", prophNum, infantProph.infantProphEligibilityMaternalStatusPos);
        fprintf(printFile,"\nInfantHIVProph%dMotherOnART\t%d", prophNum, infantProph.infantProphEligibilityMotherOnART);
        fprintf(printFile,"\nInfantHIVProph%dMaternalVSKnownDelivery\t%d", prophNum, infantProph.infantProphEligibilityMaternalVSKnownDelivery);
        fprintf(printFile,"\nInfantHIVProph%dMotherSuppressedDelivery\t%d", prophNum, infantProph.infantProphEligibilityMotherSuppressedDelivery);
        fprintf(printFile,"\nInfantHIVProph%dMotherHVLHighDelivery\t%d", prophNum, infantProph.infantProphEligibilityMotherHVLHighDelivery);
        fprintf(printFile,"\nInfantHIVProph%dMaternalVSKnown\t%d", prophNum, infantProph.infantProphEligibilityMaternalVSKnown);
        fprintf(printFile,"\nInfantHIVProph%dMotherSuppressed\t%d", prophNum, infantProph.infantProphEligibilityMotherSuppressed);
        fprintf(printFile,"\nInfantHIVProph%dMotherHVLHigh\t%d", prophNum, infantProph.infantProphEligibilityMotherHVLHigh);
        fprintf(printFile,"\nInfantHIVProph%dStopOnPosEID\t%d", prophNum, (int) infantProph.infantProphEligibilityStopOnPosEID);

	//Administration
        fprintf(printFile,"\nInfantHIVProph%dAdminProb", prophNum);
        for (i = 0; i < INFANT_PROPH_AGES_NUM; ++i) {
            fprintf(printFile, "\t%lf", infantProph.infantProphProb[i] );
        }
        fprintf(printFile,"\nInfantHIVProph%dAdminEIDNegMonths", prophNum);
        for (i = 0; i < INFANT_PROPH_AGES_NUM; ++i) {
            fprintf(printFile, "\t%d", infantProph.infantProphNegEIDMonths[i] );
	}

	//Cost
        fprintf(printFile,"\nInfantHIVProph%dStartupCost", prophNum);
        for (i = 0; i < INFANT_PROPH_COST_AGES_NUM; ++i) {
            fprintf(printFile, "\t%lf", infantProph.infantProphStartupCost[i] );
        }
        fprintf(printFile,"\nInfantHIVProph%dDoseCost", prophNum);
        for (i = 0; i < INFANT_PROPH_COST_AGES_NUM; ++i) {
            fprintf(printFile, "\t%lf", infantProph.infantProphDoseCost[i] );
        }
        fprintf(printFile,"\nInfantHIVProph%dEffHorizon\t%d", prophNum, infantProph.infantProphEffHorizon);
        fprintf(printFile,"\nInfantHIVProph%dDecayTime\t%d", prophNum, infantProph.infantProphDecayTime);
        fprintf(printFile,"\nInfantHIVProph%dProbSubsequentEff\t%lf", prophNum, infantProph.infantProphProbEff);

	//Tox
    	fprintf(printFile,"\nInfantHIVProph%dMajorTox\t%lf\t%lf\t%lf\t%lf\t%d\t%lf\t%d", prophNum, infantProph.infantProphMajorToxProb, infantProph.infantProphMajorToxQOLMod, infantProph.infantProphMajorToxCost, infantProph.infantProphMajorToxProbDeath, infantProph.infantProphMajorToxProbDeathDuration, infantProph.infantProphMajorToxDeathCost, (int) infantProph.infantProphMajorToxStopOnTox);

        fprintf(printFile,"\nInfantHIVProph%dMinorTox\t%lf\t%lf\t%lf", prophNum, infantProph.infantProphMinorToxProb, infantProph.infantProphMinorToxQOLMod, infantProph.infantProphMinorToxCost);

		fprintf(printFile,"\nInfantHIVProph%dPPVTHIVThreshold\t%d", prophNum, infantProph.infantProphVTHIVPPMultAgeThreshold);
		fprintf(printFile,"\nInfantHIVProph%dPPVTHIVMultOnARTPre\tSuppressed", prophNum);
		for (int i = 0; i < PEDS_MATERNAL_STATUS_NUM; i++)
			fprintf(printFile,"\t%lf", infantProph.infantProphVTHIVPPMultMotherOnARTSuppressed[i][0]);

		fprintf(printFile,"\nInfantHIVProph%dPPVTHIVMultOnARTPre\tNotSuppressedLowHVL", prophNum);
		for (int i = 0; i < PEDS_MATERNAL_STATUS_NUM; i++)
			fprintf(printFile,"\t%lf", infantProph.infantProphVTHIVPPMultMotherOnARTNotSuppressedLowHVL[i][0]);
		fprintf(printFile,"\nInfantHIVProph%dPPVTHIVMultOnARTPre\tNotSuppressedHighHVL", prophNum);
		for (int i = 0; i < PEDS_MATERNAL_STATUS_NUM; i++)
				fprintf(printFile,"\t%lf", infantProph.infantProphVTHIVPPMultMotherOnARTNotSuppressedHighHVL[i][0]);

		fprintf(printFile,"\nInfantHIVProph%dPPVTHIVMultOffARTPre\tEBF", prophNum);
		for (int i = 0; i < PEDS_MATERNAL_STATUS_NUM; i++){
			fprintf(printFile,"\t%lf", infantProph.infantProphVTHIVPPMultMotherOffART[i][PEDS_BF_EXCL][0]);
		}
		fprintf(printFile,"\nInfantHIVProph%dPPVTHIVMultOffARTPre\tMBF", prophNum);
		for (int i = 0; i < PEDS_MATERNAL_STATUS_NUM; i++){
			fprintf(printFile,"\t%lf", infantProph.infantProphVTHIVPPMultMotherOffART[i][PEDS_BF_MIXED][0]);
		}
		fprintf(printFile,"\nInfantHIVProph%dPPVTHIVMultOffARTPre\tCBF", prophNum);
		for (int i = 0; i < PEDS_MATERNAL_STATUS_NUM; i++){
			fprintf(printFile,"\t%lf", infantProph.infantProphVTHIVPPMultMotherOffART[i][PEDS_BF_COMP][0]);
		}
		fprintf(printFile,"\nInfantHIVProph%dPPVTHIVMultOnARTPost\tSuppressed", prophNum);
		for (int i = 0; i < PEDS_MATERNAL_STATUS_NUM; i++)
			fprintf(printFile,"\t%lf", infantProph.infantProphVTHIVPPMultMotherOnARTSuppressed[i][1]);
		fprintf(printFile,"\nInfantHIVProph%dPPVTHIVMultOnARTPost\tNotSuppressedLowHVL", prophNum);
		for (int i = 0; i < PEDS_MATERNAL_STATUS_NUM; i++)
			fprintf(printFile,"\t%lf", infantProph.infantProphVTHIVPPMultMotherOnARTNotSuppressedLowHVL[i][1]);
		fprintf(printFile,"\nInfantHIVProph%dPPVTHIVMultOnARTPost\tNotSuppressedHighHVL", prophNum);
		for (int i = 0; i < PEDS_MATERNAL_STATUS_NUM; i++)
			fprintf(printFile,"\t%lf", infantProph.infantProphVTHIVPPMultMotherOnARTNotSuppressedHighHVL[i][1]);

		fprintf(printFile,"\nInfantHIVProph%dPPVTHIVMultOffARTPost\tEBF", prophNum);
		for (int i = 0; i < PEDS_MATERNAL_STATUS_NUM; i++){
			fprintf(printFile,"\t%lf", infantProph.infantProphVTHIVPPMultMotherOffART[i][PEDS_BF_EXCL][1]);
		}
		fprintf(printFile,"\nInfantHIVProph%dPPVTHIVMultOffARTPost\tMBF", prophNum);
		for (int i = 0; i < PEDS_MATERNAL_STATUS_NUM; i++){
			fprintf(printFile,"\t%lf", infantProph.infantProphVTHIVPPMultMotherOffART[i][PEDS_BF_MIXED][1]);
		}
		fprintf(printFile,"\nInfantHIVProph%dPPVTHIVMultOffARTPost\tCBF", prophNum);
		for (int i = 0; i < PEDS_MATERNAL_STATUS_NUM; i++){
			fprintf(printFile,"\t%lf", infantProph.infantProphVTHIVPPMultMotherOffART[i][PEDS_BF_COMP][1]);
		}
	} // end infant HIV proph Inputs


	for (int testNum = 0; testNum < EID_NUM_TESTS; testNum++) {
		EIDInputs::EIDTest eidTest = eidInputs.EIDTests[testNum];

		fprintf(printFile,"\nEIDHIVTest%dCountTowardEIDCosts\t%d", testNum, (int) eidTest.includeInEIDCosts);
		fprintf(printFile,"\nEIDHIVTest%dProbOfferedTest\t%lf", testNum, eidTest.EIDTestOfferProb);
		fprintf(printFile,"\nEIDHIVTest%dProbAcceptTest\t%lf", testNum, eidTest.EIDTestAcceptProb);

		fprintf(printFile,"\nEIDHIVTest%dTestCost\t%lf", testNum, eidTest.EIDTestCost);
		fprintf(printFile,"\nEIDHIVTest%dCostResult\t%lf", testNum, eidTest.EIDTestResultReturnCost);

		fprintf(printFile,"\nEIDHIVTest%dCostNegResult\t%lf", testNum, eidTest.EIDTestNegativeResultReturnCost);
		fprintf(printFile,"\nEIDHIVTest%dCostPosResult\t%lf", testNum, eidTest.EIDTestPositiveResultReturnCost);

		//test characteristics
		fprintf(printFile,"\nEIDHIVTest%dResultReturnProbLab\t%lf", testNum, eidTest.EIDTestResultReturnProbLab);
		fprintf(printFile,"\nEIDHIVTest%dResultReturnProbPatient\t%lf", testNum, eidTest.EIDTestResultReturnProbPatient);
		fprintf(printFile,"\nEIDHIVTest%dResultReturnTime\t%d\t%d", testNum, eidTest.EIDTestReturnTimeMean, eidTest.EIDTestReturnTimeStdDev);

		//Sensitivity
		fprintf(printFile,"\nEIDHIVTest%dSensitivityIU", testNum);
		for(i=0; i<EID_TEST_AGE_CATEGORY_NUM;i++)
			fprintf(printFile, "\t%lf", eidTest.EIDSensitivityIU[i]);

		fprintf(printFile,"\nEIDHIVTest%dSensitivityIP", testNum);
		for(i=0; i<EID_TEST_AGE_CATEGORY_NUM;i++)
			fprintf(printFile, "\t%lf", eidTest.EIDSensitivityIP[i]);

		fprintf(printFile,"\nEIDHIVTest%dSensitivityPPBeforeSR", testNum);
		for(i=0; i<EID_TEST_AGE_CATEGORY_NUM;i++)
			fprintf(printFile, "\t%lf", eidTest.EIDSensitivityPPBeforeSRMotherInfectedPreDelivery[i]);

		fprintf(printFile,"\nEIDHIVTest%dSensitivityPPAfterSR", testNum);
		for(i=0; i<EID_TEST_AGE_CATEGORY_NUM;i++)
			fprintf(printFile, "\t%lf", eidTest.EIDSensitivityPPAfterSRMotherInfectedPreDelivery[i]);

		fprintf(printFile,"\nEIDHIVTest%dSensitivityPPDuringBF", testNum);
		for(i=0; i<EID_TEST_AGE_CATEGORY_NUM;i++)
			fprintf(printFile, "\t%lf", eidTest.EIDSensitivityPPMotherInfectedPostDelivery[i]);

		fprintf(printFile,"\nEIDHIVTest%dSensitivityMultiplierIfMaternalARTPregnancy", testNum);
		for(i=0; i<EID_TEST_AGE_CATEGORY_NUM;i++)
			fprintf(printFile, "\t%lf", eidTest.EIDSensitivityMultiplierMaternalART[i]);

		for (int prophNum = 0; prophNum < INFANT_HIV_PROPHS_NUM; ++prophNum){
            fprintf(printFile,"\nEIDHIVTest%dSensitivityMultiplierInfantHIVProph%d", testNum, prophNum);
            for(i=0; i<EID_TEST_AGE_CATEGORY_NUM;i++)
                fprintf(printFile, "\t%lf", eidTest.EIDSensitivityMultiplierInfantHIVProph[prophNum][i]);
        }

		//Specificity
		fprintf(printFile,"\nEIDHIVTest%dSpecificityHEUBeforeSR", testNum);
		for(i=0; i<EID_TEST_AGE_CATEGORY_NUM;i++)
			fprintf(printFile, "\t%lf", eidTest.EIDSpecificityHEUBeforeSRMotherInfectedPreDelivery[i]);

		fprintf(printFile,"\nEIDHIVTest%dSpecificityHEUAfterSR", testNum);
		for(i=0; i<EID_TEST_AGE_CATEGORY_NUM;i++)
			fprintf(printFile, "\t%lf", eidTest.EIDSpecificityHEUAfterSRMotherInfectedPreDelivery[i]);

		fprintf(printFile,"\nEIDHIVTest%dSpecificityUninfectedMother", testNum);
		for(i=0; i<EID_TEST_AGE_CATEGORY_NUM;i++)
			fprintf(printFile, "\t%lf", eidTest.EIDSpecificityMotherUninfected[i]);

		fprintf(printFile,"\nEIDHIVTest%dSpecificityMotherInfectedBF", testNum);
		for(i=0; i<EID_TEST_AGE_CATEGORY_NUM;i++)
			fprintf(printFile, "\t%lf", eidTest.EIDSpecificityMotherInfectedPostDelivery[i]);

		for (int prophNum = 0; prophNum < INFANT_HIV_PROPHS_NUM; ++prophNum){
            fprintf(printFile,"\nEIDHIVTest%dSpecificityMultiplierInfantHIVProph%d", testNum, prophNum);
            for(i=0; i<EID_TEST_AGE_CATEGORY_NUM;i++)
                fprintf(printFile, "\t%lf", eidTest.EIDSpecificityMultiplierInfantHIVProph[prophNum][i]);
        }

		//Confirmatory Tests
		fprintf(printFile,"\nEIDHIVTest%dConfAssay\t%d\t%d", testNum, eidTest.EIDFirstConfirmatoryTestAssay, eidTest.EIDSecondConfirmatoryTestAssay);
		fprintf(printFile,"\nEIDHIVTest%dConfDelay\t%d\t%d", testNum, eidTest.EIDFirstConfirmatoryTestDelay, eidTest.EIDSecondConfirmatoryTestDelay);
		fprintf(printFile,"\nEIDHIVTest%dProbLink\t%lf", testNum, eidTest.EIDProbLinkage);
		fprintf(printFile,"\nEIDHIVTest%dProbMaternalStatusBecomeKnownUponResult\t%lf", testNum, eidTest.EIDProbMaternalStatusKnownOnPosResult);
	} // end EID HIV test Inputs 
} /* end printEIDInputs */

/* printAdolescentInputs prints data from the Adolescent tab of the input sheet */
void SimContext::printAdolescentInputs(FILE* printFile) {
	int i,j,k;

	fprintf(printFile, "\nEnableAdolescent\t%d", (int) adolescentInputs.enableAdolescent);
	fprintf(printFile, "\nTransitionToAdult\t%d", (int) adolescentInputs.transitionToAdult);
	fprintf(printFile, "\nAgeTransitionToAdult\t%d", adolescentInputs.ageTransitionToAdult );
	fprintf(printFile, "\nAgeTransitionFromPeds\t%d", adolescentInputs.ageTransitionFromPeds );

	fprintf(printFile, "\nAdolescentAgeBounds");
	for (i=0;i<ADOLESCENT_NUM_AGES-1;i++)
		fprintf(printFile, "\t%d", adolescentInputs.ageBounds[i] );

	for ( i = CD4_NUM_STRATA - 1; i >= 0; --i ) {
		for ( j = HVL_NUM_STRATA - 1; j >= HVL_VLO; --j ){
			fprintf(printFile, "\nBslCD4Decl_Mean_Adolescent_%s\t%s", CD4_STRATA_STRS[i], HVL_STRATA_STRS[j] );
			for (k = 0;k<ADOLESCENT_NUM_AGES; k++)
				fprintf(printFile, "\t%lf", adolescentInputs.monthlyCD4DeclineMean[i][j][k]);
		}	

		for ( j = HVL_NUM_STRATA - 1; j >= HVL_VLO; --j ){
			fprintf(printFile, "\nBslCD4Decl_StdDev_Adolescent_%s\t%s", CD4_STRATA_STRS[i], HVL_STRATA_STRS[j] );
			for (k = 0;k<ADOLESCENT_NUM_AGES; k++)
				fprintf(printFile, "\t%lf", adolescentInputs.monthlyCD4DeclineStdDev[i][j][k]);
		}	
	}
	
	//Prob OI
	for (i = 0; i < OI_NUM; i++){
		for (j = CD4_NUM_STRATA - 1; j >= 0; --j) {
			fprintf(printFile,"\nProb_%s_NoHist_OffART_Adolescent\t%s", OI_STRS[i], CD4_STRATA_STRS[j] );
			for (k = 0; k < ADOLESCENT_NUM_AGES; k++)
				fprintf(printFile, "\t%lf", adolescentInputs.monthlyOIProbOffART[j][i][HIST_N][k]);
		}
		for (j = CD4_NUM_STRATA - 1; j >= 0; --j) {
			fprintf(printFile,"\nProb_%s_WithHist_OffART_Adolescent\t%s", OI_STRS[i], CD4_STRATA_STRS[j] );
			for (k = 0; k < ADOLESCENT_NUM_AGES; k++)
				fprintf(printFile, "\t%lf", adolescentInputs.monthlyOIProbOffART[j][i][HIST_Y][k]);
		}
	}
	for (i = 0; i < OI_NUM; i++){
		for (j = CD4_NUM_STRATA - 1; j >= 0; --j) {
			fprintf(printFile,"\nProb_%s_NoHist_OnART_Adolescent\t%s", OI_STRS[i], CD4_STRATA_STRS[j] );
			for (k = 0; k < ADOLESCENT_NUM_AGES; k++)
				fprintf(printFile, "\t%lf", adolescentInputs.monthlyOIProbOnART[j][i][HIST_N][k]);

		}
		for (j = CD4_NUM_STRATA - 1; j >= 0; --j) {
			fprintf(printFile,"\nProb_%s_WithHist_OnART_Adolescent\t%s", OI_STRS[i], CD4_STRATA_STRS[j] );
			for (k = 0; k < ADOLESCENT_NUM_AGES; k++)
				fprintf(printFile, "\t%lf", adolescentInputs.monthlyOIProbOnART[j][i][HIST_Y][k]);
		}
	}
	//HIV death probabilities
	for (i = CD4_NUM_STRATA - 1; i >= 0; --i) {
		fprintf(printFile, "\nProbHIVDeathNoOIHist_Adolescent\t%s", CD4_STRATA_STRS[i]);
		for (j = 0;j<ADOLESCENT_NUM_AGES;j++){
			fprintf(printFile, "\t%lf", adolescentInputs.HIVDeathProb[HIST_EXT_N][i][j]);
			adolescentInputs.HIVDeathProb[HIST_EXT_MILD][i][j] = adolescentInputs.HIVDeathProb[HIST_EXT_N][i][j];
		}	
	}
	for (i = CD4_NUM_STRATA - 1; i >= 0; --i) {
		fprintf(printFile, "\nProbHIVDeathSevrOIHist_Adolescent\t%s", CD4_STRATA_STRS[i]);
		for (j = 0;j<ADOLESCENT_NUM_AGES;j++)
			fprintf(printFile, "\t%lf", adolescentInputs.HIVDeathProb[HIST_EXT_SEVR][i][j]);
	}
	fprintf(printFile, "\nSevrOIHistEffectDuration_Adolescent");
	for (j = 0;j<ADOLESCENT_NUM_AGES;j++)
		fprintf(printFile, "\t%d", adolescentInputs.severeOIHistEffectDuration[j]);
	

	for (i = CD4_NUM_STRATA - 1; i >= 0; --i) {
		fprintf(printFile, "\nHIVDthProb_onART_Mult_Adolescent\t%s", CD4_STRATA_STRS[i]);
		for (j = 0;j<ADOLESCENT_NUM_AGES;j++)
			fprintf(printFile, "\t%lf", adolescentInputs.HIVDeathProbOnARTMult[i][j]);
	}
	
	//Death probabilities for generic risk factors 
	for (i = 0; i<RISK_FACT_NUM; i++){
		fprintf(printFile, "\nGenRiskDthProb_Adolescent\t%s", RISK_FACT_STRS[i]);
		for(j = 0;j<ADOLESCENT_NUM_AGES;j++){
			fprintf(printFile, "\t%lf", adolescentInputs.probDeathGenericRisk[i][j]);
		}	
	}
	
	//Death probabilities for OIs
	for (i = CD4_NUM_STRATA - 1; i >= 0; --i) {
		fprintf(printFile, "\nOIDthProb_NoHist_treated_Adolescent\t%s", CD4_STRATA_STRS[i]);
		for (j = 0; j < OI_NUM; j++)
			fprintf(printFile, "\t%lf", adolescentInputs.probDeathFromOITreated[i][j][HIST_N]);
	}
	for (i = CD4_NUM_STRATA - 1; i >= 0; --i) {
		fprintf(printFile, "\nOIDthProb_Hist_treated_Adolescent\t%s", CD4_STRATA_STRS[i]);
		for (j = 0; j < OI_NUM; j++)
			fprintf(printFile, "\t%lf", adolescentInputs.probDeathFromOITreated[i][j][HIST_Y]);
	}
	for (i = CD4_NUM_STRATA - 1; i >= 0; --i) {
		fprintf(printFile, "\nOIDthProb_NoHist_untreated_Adolescent\t%s", CD4_STRATA_STRS[i]);
		for (j = 0; j < OI_NUM; j++)
			fprintf(printFile, "\t%lf", adolescentInputs.probDeathFromOIUntreated[i][j][HIST_N]);
	}
	for (i = CD4_NUM_STRATA - 1; i >= 0; --i) {
		fprintf(printFile, "\nOIDthProb_Hist_untreated_Adolescent\t%s", CD4_STRATA_STRS[i]);
		for (j = 0; j < OI_NUM; j++)
			fprintf(printFile, "\t%lf", adolescentInputs.probDeathFromOIUntreated[i][j][HIST_Y]);
	}
} /* end printAdolescentInputs */

/* printAdolescentARTInputs prints data from the AdolescentART tab of the input sheet */
void SimContext::printAdolescentARTInputs(FILE* printFile) {
	int i, j, k;

	for (int artNum = 1; artNum <= ART_NUM_LINES; artNum++) {
		fprintf(printFile,"\nART%dIdAYA", artNum);
		// Id number is not saved so we print the label for consistency and -1 for unused lines
		if (adolescentARTInputs[artNum - 1] == NULL) {
			fprintf(printFile, "\t-1");
			continue;
		}

		AdolescentARTInputs artInput = *(adolescentARTInputs[artNum - 1]);
		
		fprintf(printFile,"\nAYAART%dInitCost", artNum);
		for (i = 0; i < ADOLESCENT_NUM_AGES; i++)
			fprintf(printFile, "\t%lf", artInput.costInitial[i] );
		fprintf(printFile,"\nAYAART%dMthCost", artNum);
		for (i = 0; i < ADOLESCENT_NUM_AGES; i++)
			fprintf(printFile, "\t%lf", artInput.costMonthly[i] );

		fprintf(printFile,"\nAYAART%dEffTimeHorizon", artNum);
		for (i = 0; i < ADOLESCENT_NUM_AGES; i++)
			fprintf(printFile, "\t%d", artInput.efficacyTimeHorizon[i] );

		fprintf(printFile,"\nAYAART%dMthForceFail\t%d", artNum, artInput.forceFailAtMonth );	

		fprintf(printFile,"\nAYAART%dAgeBounds", artNum);
		for (i=0;i<ADOLESCENT_NUM_ART_AGES-1;i++)
			fprintf(printFile, "\t%d", artInput.ageBounds[i]);

		fprintf(printFile,"\nAYAART%dMthStageCD4Eff_Succ\t%d\t%d", artNum, artInput.stageBoundsCD4ChangeOnSuppART[0], artInput.stageBoundsCD4ChangeOnSuppART[1]);
		for(i=0; i < 3; i++){
			fprintf(printFile,"\nAYAART%dCD4EffSlope_Succ_Mean%d", artNum,i);
				for (j = 0; j < ADOLESCENT_NUM_ART_AGES; j++)
				fprintf(printFile, "\t%lf", artInput.CD4ChangeOnSuppARTMean[i][j]);

			fprintf(printFile,"\nAYAART%dCD4EffSlope_Succ_SD%d", artNum,i);
				for (j = 0; j < ADOLESCENT_NUM_ART_AGES; j++)
				fprintf(printFile, "\t%lf", artInput.CD4ChangeOnSuppARTStdDev[i][j]);
		}

		fprintf(printFile,"\nAYAART%dMthStageCD4Eff_Fail\t%d", artNum, artInput.stageBoundCD4ChangeOnARTFail);
		for(i=0; i < 2; i++){
			fprintf(printFile,"\nAYAART%dCD4EffMult_Fail%d", artNum,i);
			for (j = 0; j < ADOLESCENT_NUM_ART_AGES; j++)
				fprintf(printFile, "\t%lf", artInput.CD4MultiplierOnFailedART[i][j]);
		}

		fprintf(printFile,"\nAYAART%dMthCD4SecStdDev", artNum);
		for (j = 0; j < ADOLESCENT_NUM_ART_AGES; j++)
			fprintf(printFile, "\t%lf", artInput.secondaryCD4ChangeOnARTStdDev[j]);

		fprintf(printFile,"\nAYAART%dCD4EffOffART_Supp_PreSetpoint", artNum);
		for (j = 0; j < ADOLESCENT_NUM_ART_AGES; j++)
			fprintf(printFile, "\t%lf", artInput.monthlyCD4MultiplierOffARTSuppPreSetpoint[j]);

		fprintf(printFile,"\nAYAART%dCD4EffOffART_Supp_PostSetpoint", artNum);
		for (j = 0; j < ADOLESCENT_NUM_ART_AGES; j++)
			fprintf(printFile, "\t%lf", artInput.monthlyCD4MultiplierOffARTSuppPostSetpoint[j]);

		fprintf(printFile,"\nAYAART%dCD4EffOffART_Fail_PreSetpoint", artNum);
		for (j = 0; j < ADOLESCENT_NUM_ART_AGES; j++)
			fprintf(printFile, "\t%lf", artInput.monthlyCD4MultiplierOffARTFailPreSetpoint[j]);

		fprintf(printFile,"\nAYAART%dCD4EffOffART_Fail_PostSetpoint", artNum);
		for (j = 0; j < ADOLESCENT_NUM_ART_AGES; j++)
			fprintf(printFile, "\t%lf", artInput.monthlyCD4MultiplierOffARTFailPostSetpoint[j]);

		// HVL change probability
		fprintf(printFile,"\nAYAART%dHVLChgProb_Supp", artNum);
		for (j = 0; j < ADOLESCENT_NUM_ART_AGES; j++)
			fprintf(printFile, "\t%lf", artInput.monthlyProbHVLChangeSupp[j]);

		fprintf(printFile,"\nAYAART%dHVLChgProb_SuppStrataChg", artNum);
		for (j = 0; j < ADOLESCENT_NUM_ART_AGES; j++)
			fprintf(printFile, "\t%d", artInput.monthlyNumStrataHVLChangeSupp[j]);

		fprintf(printFile,"\nAYAART%dHVLChgProb_Fail", artNum);
		for (j = 0; j < ADOLESCENT_NUM_ART_AGES; j++)
			fprintf(printFile, "\t%lf", artInput.monthlyProbHVLChangeFail[j]);

		fprintf(printFile,"\nAYAART%dHVLChgProb_FailStrataChg", artNum);
		for (j = 0; j < ADOLESCENT_NUM_ART_AGES; j++)
			fprintf(printFile, "\t%d", artInput.monthlyNumStrataHVLChangeFail[j]);

		for (i = 0; i < ADOLESCENT_NUM_ART_AGES; i++){
			fprintf(printFile,"\nAYAART%dPropMthCostNonResponders_Age%d\t%lf", artNum, i, artInput.propMthCostNonResponders[i]);

			fprintf(printFile,"\nAYAART%dProbRestartRegimen_Age%d\t%lf\t%lf\t%lf", artNum, i, artInput.probRestartARTRegimenAfterFailure[RESP_TYPE_FULL][i], artInput.probRestartARTRegimenAfterFailure[RESP_TYPE_PARTIAL][i], artInput.probRestartARTRegimenAfterFailure[RESP_TYPE_NON][i]);

			fprintf(printFile,"\nAYAART%dHetPropRespRegCoeff_Age%d\t%lf\t%lf", artNum, i, artInput.propRespondARTRegimenLogitMean[i], artInput.propRespondARTRegimenLogitStdDev[i]);

			fprintf(printFile,"\nAYAART%dHetOutcomes\tSupp\t%lf\t%lf\t%lf\t%lf\t%lf", artNum, artInput.responseTypeThresholds[HET_OUTCOME_SUPP][0][i], artInput.responseTypeThresholds[HET_OUTCOME_SUPP][1][i], artInput.responseTypeValues[HET_OUTCOME_SUPP][0][i], artInput.responseTypeValues[HET_OUTCOME_SUPP][1][i], artInput.responseTypeExponents[HET_OUTCOME_SUPP][i]);

			fprintf(printFile,"\nAYAART%dHetOutcomes\tLateFail\t%lf\t%lf\t%lf\t%lf\t%lf", artNum, artInput.responseTypeThresholds[HET_OUTCOME_LATEFAIL][0][i], artInput.responseTypeThresholds[HET_OUTCOME_LATEFAIL][1][i], artInput.responseTypeValues[HET_OUTCOME_LATEFAIL][0][i], artInput.responseTypeValues[HET_OUTCOME_LATEFAIL][1][i], artInput.responseTypeExponents[HET_OUTCOME_LATEFAIL][i]);

			fprintf(printFile,"\nAYAART%dHetOutcomes\tARTEffectOI\t%lf\t%lf", artNum, artInput.responseTypeThresholds[HET_OUTCOME_ARTEFFECT_OI][0][i], artInput.responseTypeThresholds[HET_OUTCOME_ARTEFFECT_OI][1][i]);

			fprintf(printFile,"\nAYAART%dHetOutcomes\tARTEffectCHRMs\t%lf\t%lf", artNum, artInput.responseTypeThresholds[HET_OUTCOME_ARTEFFECT_CHRMS][0][i], artInput.responseTypeThresholds[HET_OUTCOME_ARTEFFECT_CHRMS][1][i]);

			fprintf(printFile,"\nAYAART%dHetOutcomes\tARTEffectMort\t%lf\t%lf", artNum, artInput.responseTypeThresholds[HET_OUTCOME_ARTEFFECT_MORT][0][i], artInput.responseTypeThresholds[HET_OUTCOME_ARTEFFECT_MORT][1][i]);

			fprintf(printFile,"\nAYAART%dHetOutcomes\tResist\t%lf\t%lf", artNum, artInput.responseTypeThresholds[HET_OUTCOME_RESIST][0][i], artInput.responseTypeThresholds[HET_OUTCOME_RESIST][1][i]);

			fprintf(printFile,"\nAYAART%dHetOutcomes\tTox\t%lf\t%lf", artNum, artInput.responseTypeThresholds[HET_OUTCOME_TOX][0][i], artInput.responseTypeThresholds[HET_OUTCOME_TOX][1][i]);

			fprintf(printFile,"\nAYAART%dHetOutcomes\tCost\t%lf\t%lf", artNum, artInput.responseTypeThresholds[HET_OUTCOME_COST][0][i], artInput.responseTypeThresholds[HET_OUTCOME_COST][1][i]);

			fprintf(printFile,"\nAYAART%dHetOutcomes\tRestartAfterFail\t%lf\t%lf", artNum, artInput.responseTypeThresholds[HET_OUTCOME_RESTART][0][i], artInput.responseTypeThresholds[HET_OUTCOME_RESTART][1][i]);

			fprintf(printFile,"\nAYAART%dHetOutcomes\tResuppression\t%lf\t%lf\t%lf\t%lf\t%lf", artNum, artInput.responseTypeThresholds[HET_OUTCOME_RESUPP][0][i], artInput.responseTypeThresholds[HET_OUTCOME_RESUPP][1][i], artInput.responseTypeValues[HET_OUTCOME_RESUPP][0][i], artInput.responseTypeValues[HET_OUTCOME_RESUPP][1][i], artInput.responseTypeExponents[HET_OUTCOME_RESUPP][i]);
			fprintf(printFile,"\nAYAART%dARTEffectOnFail_Age%d\t%d", artNum, i, (int) artInput.applyARTEffectOnFailed[i] );
		}
	}
} /* end printAdolescentARTInputs */

/* printNewInputs prints out a debugging file (.in_debug) to verify inputs have been read in correctly */
void SimContext::printNewInputs(){
	CepacUtil::changeDirectoryToInputs();
	string printFileName = inputFileName;
	printFileName.append("_debug");
	FILE *printFile = CepacUtil::openFile(printFileName.c_str(), "w");
	fprintf(printFile, "Printout for %s", inputFileName.c_str());
	fprintf(printFile, "\nUpdated CEPAC inputs");
	printRunSpecsInputs(printFile);
	printOutputInputs(printFile);
	printCohortInputs(printFile);
	printLTFUInputs(printFile);
	printHeterogeneityInputs(printFile);
	printHIVTestInputs(printFile);
	printNatHistInputs(printFile);
	printCHRMsInputs(printFile);
	printQOLInputs(printFile);
	printCostInputs(printFile);
	printTreatmentInputsPart1(printFile);
	printARTInputs(printFile);
	printTreatmentInputsPart2(printFile);
	printProphInputs(printFile);
	printSTIInputs(printFile);
	printTBInputs(printFile);
	printHBVInputs(printFile);
	printPedsInputs(printFile);
	printPedsProphInputs(printFile);
	printPedsARTInputs(printFile);
	printPedsCostInputs(printFile);
	printEIDInputs(printFile);
	printAdolescentInputs(printFile);
	printAdolescentARTInputs(printFile);

	CepacUtil::closeFile(printFile);
} /* end printNewInputs */

/* readAndSkipPast and readAndSkipPast2 skip over the given text in the input file - in other words, they move to a position from which the model will grab items that come next in the buffer by scanning the search string into a temporary variable */
bool SimContext::readAndSkipPast(const char* searchStr, FILE* file) {
	char temp[513];

	fscanf(file, "%512s", temp);

	while ( strcmp(temp, searchStr) != 0 ) {

		fscanf(file, "%512s", temp);

		if ( feof(file) ) {
			if(counter<=100){
				printf("\nWARNING: unexpected end of input file. Looking for %s",searchStr);
				counter++;
			}

			return false;
		}

	}
	return true;
}  // readAndSkipPast
/* readAndSkipPast2 is like readAndSkipPast but skips past two strings in the buffer */
bool SimContext::readAndSkipPast2( const char* searchStr1, const char* searchStr2, FILE* file ) {
	bool ret = readAndSkipPast(searchStr1, file);
	if (ret == true)
		ret = readAndSkipPast(searchStr2, file);
	return ret;
}  // readAndSkipPast2
