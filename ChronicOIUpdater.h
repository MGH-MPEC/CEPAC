#pragma once

#include "include.h"

/**
	ChronicOIUpdater is a state updater that handles the occurence of Chronic OIs such as Crypto or Hepatitis B and the
	disease progression from Latent to Active, Infection/Reinfection, and Relapse. It also handles the occurrence of symptoms and mortality.
*/
class ChronicOIUpdater : public StateUpdater {
public:
	/* Constructor and Destructor */
	ChronicOIUpdater(Patient *patient);
	~ChronicOIUpdater(void);

	/* performInitialUpdates perform all of the state and statistics updates upon patient creation */
	void performInitialUpdates();
	/* performMonthlyUpdates perform all of the state and statistics updates for a simulated month */
	void performMonthlyUpdates();

private:
	/* performUninfectedChronicOIUpdates manages chronic OI updates for uninfected population*/
	void performUninfectedChronicOIUpdates();
	/* performLatentChronicOIUpdates manages chronic OI updates for latent states */
	void performLatentChronicOIUpdates();
	/* performActiveChronicOIUpdates manages chronic OI updates for active state */
	void performActiveChronicOIUpdates();
	/* performPrevTreatChronicOIUpdates manages chronic OI updates for Prev Treated chronic OI state */
	void performPrevTreatChronicOIUpdates();
	/* performTreatDefaultChronicOIUpdates manages chronic OI updates for Chronic OI Treatment default state */
	void performTreatDefaultChronicOIUpdates();
	/* rollForSymptoms checks to see if clinicians observe chronic OI symptoms this month and clear any observed in the previous month (active chronic OI states do not clear symptoms) */
	void rollForSymptoms();
	/* rollForInfection handles Infection and Reinfection from the uninfected, latent, prev treated or default chronic OI states*/
	void rollForInfection(SimContext::CHRONIC_OI_STATE chronicOIState);
	/* rollForRelapse handles Relapse from the previously treated or treat default states to the latent or active chronic OI states*/
	void rollForRelapse(SimContext::CHRONIC_OI_STATE chronicOIState);

};
