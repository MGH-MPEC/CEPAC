#pragma once

#include "include.h"

/**
	HBVDiseaseUpdater is a state updater that handles the occurence of acute HBV and the
	disease progression of reactivation, reinfection, and relapse.
	It also handles the effects of HBV treatments and the switch of
	treatment after failure (though this may be moved into the clinic visit at some point).
*/
class HBVDiseaseUpdater : public StateUpdater {
public:
	/* Constructor and Destructor */
	HBVDiseaseUpdater(Patient *patient);
	~HBVDiseaseUpdater(void);

	/* performInitialUpdates perform all of the state and statistics updates upon patient creation */
	void performInitialUpdates();
	/* performMonthlyUpdates perform all of the state and statistics updates for a simulated month */
	void performMonthlyUpdates();

private:
	/* performHepFlareUpdates manages updates related to true and observed Hepatitis Flares. Calls rollForHepFlare */
	void performHepFlareUpdates();
	/* performHCCUpdates manages HBV updates for the HCC state */
	void performHCCUpdates();
	/* performCirrhosisUpdates manages HBV updates for the Cirrhosis state */
	void performCirrhosisUpdates();
	/* performFibrosisUpdates manages HBV updates for the Fibrosis state */
	void performFibrosisUpdates();
	/* performNoFibrosisUpdates manages HBV updates for the no Fibrosis state */
	void performNoFibrosisUpdates();
	/* performUninfectedHBVUpdates rolls for initial HBV infection */
	void performUninfectedHBVUpdates();
	/* rollForHBsAgLoss handles transition from No Fibrosis or Fibrosis (uncomplicated HBV) states to the HBsAg Loss HBV state */
	void rollForHBsAgLoss(int stage, SimContext::HBV_TREAT_TYPE treatType);
	/* rollForHepFlare checks if a new Hepatitis Flare will start for people in HBsAg-positive states*/
	void rollForHepFlare(SimContext::HBV_POS hbvPosState);
};
