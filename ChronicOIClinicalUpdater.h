#pragma once

#include "include.h"

/**
	ChronicOIClinicalUpdater is a state updater that handles diagnostics and treatment of Chronic OI
*/
class ChronicOIClinicalUpdater : public StateUpdater {
public:
	/* Constructor and Destructor */
	ChronicOIClinicalUpdater(Patient *patient);
	~ChronicOIClinicalUpdater(void);

	/* performInitialUpdates perform all of the state and statistics updates upon patient creation */
	void performInitialUpdates();
	/* performMonthlyUpdates perform all of the state and statistics updates for a simulated month */
	void performMonthlyUpdates();

private:
	/* rollForStartingInChronicOICare rolls for whether patients should start already in Chronic OI care in Month 0 */
	void rollForStartingInChronicOICare();
	/* performChronicOIDiagnosticUpdates performs Chronic OI diagnostics tests on those who are eligible */
	bool performChronicOIDiagnosticUpdates();
	/* performChronicOITreatmentUpdates() handles treatment of Chronic OI for those in Chronic OI care */
	void performChronicOITreatmentUpdates();
	/* performChronicOILTFUUpdates() handles LTFU if clinics are not integrated */
	void performChronicOILTFUUpdates();
	/* evaluateStartChronicOIDiagnostics determines if the patient is eligible for Chronic OI Diagnostics */
	bool evaluateStartChronicOIDiagnostics();
	/* performChronicOIProphProgramUpdates evaluates Chronic OI proph policies and alters the treatment program */
	void performChronicOIProphProgramUpdates();
	/* performChronicOITreatmentCostsUpdates handles cost of untreated Chronic OI or costs related to Chronic OI treatment */
	void performChronicOITreatmentCostsUpdates();
	/* evaluateStartChronicOIProphPolicy determines if the start criteria for Chronic OI proph has been met */
	bool evaluateStartChronicOIProphPolicy();
	/* evaluateStopChronicOIProphPolicy determines if the stopping criteria for Chronic OI proph has been met */
	bool evaluateStopChronicOIProphPolicy();

};
