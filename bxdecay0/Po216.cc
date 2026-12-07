// Author: Jieran Shen <jierans@sas.upenn.edu>
// Ourselves:
#include <bxdecay0/Po216.h>

// Standard library:
#include <cmath>

// This project:
#include <bxdecay0/alpha.h>
#include <bxdecay0/event.h>
#include <bxdecay0/i_random.h>
#include <bxdecay0/nucltransKLM.h>

namespace bxdecay0 {

  void Po216(i_random & prng_, event & event_, const double tcnuc_, double & tdnuc_)
  {
    double t;
    double tdlev;
    double palpha;
    double tclev;
    double thlev;
    double thnuc;
    const double ebK = 0.088; // Pb electron binding energies (MeV)
    const double ebL = 0.015;
    const double ebM = 0.004;
    // Model for scheme of Po216 decay (ENDF/B-VIII.1 decay sublibrary).
    // Half-life, alpha energies and intensities, gamma intensities and conversion coefficients (total, K, L;
    // the M argument takes the rest). Gamma branchings of each level from the gamma intensities.
    // Input : tcnuc_ - time of creation of nucleus (sec)
    // Output: tdnuc_ - time of decay of nucleus (sec)
    thnuc  = 0.145; // sec
    tdnuc_ = tcnuc_ - thnuc / std::log(2.) * std::log(prng_());
    tclev  = 0.;
    thlev  = 0.;
    palpha = 100. * prng_();
    if (palpha <= 0.0019) {
      decay0_alpha(prng_, event_, 5.985, 0., 0., t);
      // level 804.9 keV
      decay0_nucltransKLM(prng_, event_, 0.8049, ebK, 0.00799, ebL, 0.001732, ebM, 0.000548, 0., tclev, thlev, tdlev);
    } else {
      decay0_alpha(prng_, event_, 6.7783, 0., 0., t);
    }
    return;
  }

} // end of namespace bxdecay0

// end of Po216.cc
// Local Variables: --
// mode: c++ --
// End: --
