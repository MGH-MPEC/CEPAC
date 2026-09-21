#pragma once

#include "include.h"

/**
	HBVClinicalUpdater is a state updater that handles diagnostics and treatment of HBV
*/
class HBVClinicalUpdater : public StateUpdater {
public:
	/* Constructor and Destructor */
	HBVClinicalUpdater(Patient *patient);
	~HBVClinicalUpdater(void);

	/* performInitialUpdates perform all of the state and statistics updates upon patient creation */
	void performInitialUpdates();
	/* performMonthlyUpdates perform all of the state and statistics updates for a simulated month */
	void performMonthlyUpdates();

private:
	/* checkForStartingInCare checks whether to bypass testing and go straight to care in the first simulation month. In its own function so that it can most easily be moved if they decide to do this in the initial updates rather than the initial monthly updater.  */
	void checkForStartingInCare();
	/* rollForHBVRTC checks whether people who are LTFU from HBV care will return this month */
	bool rollForHBVRTC();
	/* rollForHBVRTC checks whether people who are in HBV care will be lost to follow up this month */
	bool rollForHBVLTFU();
	/* evaluateStartHBVDiagnostics checks whether the patient should have HBV testing*/
	bool evaluateStartHBVDiagnostics();
};
