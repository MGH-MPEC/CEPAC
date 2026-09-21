#pragma once

#include "include.h"

/**
	HIVTestingUpdater is an updater that manages the HIV testing of all patients and the
	montly events for HIV negative patients.  It handles all the scheduled testing programs and
	background screening for the detection of HIV.  
*/
class HIVTestingUpdater : public StateUpdater {
public:
	/* Constructor and Destructor */
	HIVTestingUpdater(Patient *patient);
	~HIVTestingUpdater(void);

	/* performInitialUpdates perform all of the state and statistics updates upon patient creation */
	void performInitialUpdates();
	/* performMonthlyUpdates perform all of the state and statistics updates for a simulated month */
	void performMonthlyUpdates();

	/* changes the inputs the updater uses to determine disease progression -- to be used primarily by the transmission model
	 * changes the testing frequency and acceptance probability based on the testing strategy of the new simContext */
	void setSimContext(SimContext *newSimContext);

private:
	/* initRegularScreening sets an unlinked patient's user-defined testing interval and acceptance probability for the run if tests are available */
	void initRegularScreening(bool atInit = true);
	/* checkForRegularScreeningStart increments startup costs in the first month of regular screening */
	void checkForRegularScreeningStart();
	/* performRegularScreeningUpdates determines if a routine screening occurs and if so, updates the associated state and statistics */
	void performRegularScreeningUpdates();
	/* performPrEPScreeningUpdates performs pre-PrEP screening when someone rolls for linkage or RTC*/
	void performPrEPScreeningUpdates();
	/* rollForPrEPScreening rolls for initial PrEP start if eiigible or PrEP RTC if LTFU */
	bool rollForPrEPScreening();
	/* performHIVResultReturnUpdates checks for new user-defined HIV test results and if detected, rolls for lab staging CD4 and linkage to HIV care */
	void performHIVResultReturnUpdates(SimContext::HIV_SCREEN testType);
	/* resolveIndeterminateResults */
	void resolveIndeterminateResults(bool triggeredByPrEP, bool pausedPrEP);
	/* performNewDetectionUpdates updates the detected HIV state and rolls for linkage or lab staging after detection via user-defined HIV tests */
	void performNewDetectionUpdates();
	/* performBackgroundScreeningUpdates handles whether patient is detected by background
		screening and updates the associated state and statistics */
	void performBackgroundScreeningUpdates();
	/* performLabStagingUpdates determines if lab staging occurs, if its accepted, and updates state and statistics*/
	void performLabStagingUpdates(bool wasPrevDetected);
	/* performEIDScreeningUpdates() determines if screening occurs for EID, if its accepted, if they are detected and updates teh associated state and statistics */
	void performEIDScreeningUpdates();

};
