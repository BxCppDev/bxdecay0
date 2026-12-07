// Author: Jieran Shen <jierans@sas.upenn.edu>
// Ourselves:
#include <bxdecay0/Rn220.h>

// Standard library:
#include <cmath>

// This project:
#include <bxdecay0/alpha.h>
#include <bxdecay0/event.h>
#include <bxdecay0/i_random.h>
#include <bxdecay0/nucltransKLM.h>

namespace bxdecay0 {

  void Rn220(i_random & prng_, event & event_, const double tcnuc_, double & tdnuc_)
  {
    double t;
    double tdlev;
    double palpha;
    double tclev;
    double thlev;
    double thnuc;
    const double ebK = 0.093; // Po electron binding energies (MeV)
    const double ebL = 0.016;
    const double ebM = 0.004;
    // Model for scheme of Rn220 decay (ENDF/B-VIII.1 decay sublibrary).
    // Half-life, alpha energies and intensities, gamma intensities and conversion coefficients (total, K, L;
    // the M argument takes the rest). Gamma branchings of each level from the gamma intensities.
    // Input : tcnuc_ - time of creation of nucleus (sec)
    // Output: tdnuc_ - time of decay of nucleus (sec)
    thnuc  = 55.6; // sec
    tdnuc_ = tcnuc_ - thnuc / std::log(2.) * std::log(prng_());
    tclev  = 0.;
    thlev  = 0.;
    palpha = 100. * prng_();
    if (palpha <= 0.114) {
      decay0_alpha(prng_, event_, 5.747, 0., 0., t);
      // level 549.7 keV
      decay0_nucltransKLM(prng_, event_, 0.54973, ebK, 0.0183, ebL, 0.00561, ebM, 0.00183, 0., tclev, thlev, tdlev);
    } else {
      decay0_alpha(prng_, event_, 6.28808, 0., 0., t);
    }
    return;
  }

} // end of namespace bxdecay0

// end of Rn220.cc
// Local Variables: --
// mode: c++ --
// End: --
