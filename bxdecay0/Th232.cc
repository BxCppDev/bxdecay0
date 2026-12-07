// Author: Jieran Shen <jierans@sas.upenn.edu>
// Ourselves:
#include <bxdecay0/Th232.h>

// Standard library:
#include <cmath>

// This project:
#include <bxdecay0/alpha.h>
#include <bxdecay0/event.h>
#include <bxdecay0/i_random.h>
#include <bxdecay0/nucltransKLM.h>

namespace bxdecay0 {

  void Th232(i_random & prng_, event & event_, const double tcnuc_, double & tdnuc_)
  {
    double t;
    double tdlev;
    double palpha;
    double tclev;
    double thlev;
    double thnuc;
    const double ebK = 0.104; // Ra electron binding energies (MeV)
    const double ebL = 0.017;
    const double ebM = 0.004;
    // Model for scheme of Th232 decay (ENDF/B-VIII.1 decay sublibrary).
    // Half-life, alpha energies and intensities, gamma intensities and conversion coefficients (total, K, L;
    // the M argument takes the rest). Gamma branchings of each level from the gamma intensities.
    // Input : tcnuc_ - time of creation of nucleus (sec)
    // Output: tdnuc_ - time of decay of nucleus (sec)
    thnuc  = 4.43384e17; // sec (1.405e10 y)
    tdnuc_ = tcnuc_ - thnuc / std::log(2.) * std::log(prng_());
    tclev  = 0.;
    thlev  = 0.;
    palpha = 100. * prng_();
    if (palpha <= 0.069) {
      goto label_3811;
    } else if (palpha <= 21.769) {
      goto label_3947;
    } else {
      goto label_4012;
    }

  label_3811:
    decay0_alpha(prng_, event_, 3.8111, 0., 0., t);
    // level 204.7 keV
    decay0_nucltransKLM(prng_, event_, 0.14088, ebK, 0.283, ebL, 1.45, ebM, 0.527, 0., tclev, thlev, tdlev);
    goto label_64;

  label_3947:
    decay0_alpha(prng_, event_, 3.9472, 0., 0., t);
  label_64:
    // level 63.8 keV
    decay0_nucltransKLM(prng_, event_, 0.06381, ebK, 0., ebL, 59.1, ebM, 21.3, 0., tclev, thlev, tdlev);
    return;

  label_4012:
    decay0_alpha(prng_, event_, 4.0123, 0., 0., t);
    return;
  }

} // end of namespace bxdecay0

// end of Th232.cc
// Local Variables: --
// mode: c++ --
// End: --
