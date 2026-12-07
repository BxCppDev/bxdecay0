// Author: Jieran Shen <jierans@sas.upenn.edu>
// Ourselves:
#include <bxdecay0/Ra224.h>

// Standard library:
#include <cmath>

// This project:
#include <bxdecay0/alpha.h>
#include <bxdecay0/event.h>
#include <bxdecay0/i_random.h>
#include <bxdecay0/nucltransKLM.h>

namespace bxdecay0 {

  void Ra224(i_random & prng_, event & event_, const double tcnuc_, double & tdnuc_)
  {
    double t;
    double tdlev;
    double palpha;
    double pgamma;
    double tclev;
    double thlev;
    double thnuc;
    const double ebK = 0.098; // Rn electron binding energies (MeV)
    const double ebL = 0.017;
    const double ebM = 0.004;
    // Model for scheme of Ra224 decay (ENDF/B-VIII.1 decay sublibrary).
    // Half-life, alpha energies and intensities, gamma intensities and conversion coefficients (total, K, L;
    // the M argument takes the rest). Gamma branchings of each level from the gamma intensities.
    // Input : tcnuc_ - time of creation of nucleus (sec)
    // Output: tdnuc_ - time of decay of nucleus (sec)
    thnuc  = 316224.; // sec (3.66 d)
    tdnuc_ = tcnuc_ - thnuc / std::log(2.) * std::log(prng_());
    tclev  = 0.;
    thlev  = 0.;
    palpha = 100. * prng_();
    if (palpha <= 0.0030) {
      goto label_5034;
    } else if (palpha <= 0.0106) {
      goto label_5051;
    } else if (palpha <= 0.0179) {
      goto label_5161;
    } else if (palpha <= 5.0779) {
      goto label_5449;
    } else {
      goto label_5685;
    }

  label_5034:
    decay0_alpha(prng_, event_, 5.034, 0., 0., t);
    // level 663.0 keV
    decay0_nucltransKLM(prng_, event_, 0.42204, ebK, 0.0128, ebL, 0.00219, ebM, 0.00068, 0., tclev, thlev, tdlev);
    goto label_241;

  label_5051:
    decay0_alpha(prng_, event_, 5.051, 0., 0., t);
    // level 645.5 keV
    pgamma = 100. * prng_();
    if (pgamma <= 29.3) {
      decay0_nucltransKLM(prng_, event_, 0.4042, ebK, 0.01403, ebL, 0.00241, ebM, 0.00075, 0., tclev, thlev, tdlev);
      goto label_241;
    } else {
      decay0_nucltransKLM(prng_, event_, 0.6455, ebK, 0., ebL, 0., ebM, 0., 0., tclev, thlev, tdlev);
      return;
    }

  label_5161:
    decay0_alpha(prng_, event_, 5.161, 0., 0., t);
    // level 533.7 keV
    decay0_nucltransKLM(prng_, event_, 0.2927, ebK, 0.0727, ebL, 0.0564, ebM, 0.0195, 0., tclev, thlev, tdlev);
    goto label_241;

  label_5449:
    decay0_alpha(prng_, event_, 5.4486, 0., 0., t);
  label_241:
    // level 241.0 keV
    decay0_nucltransKLM(prng_, event_, 0.240986, ebK, 0.1109, ebL, 0.122, ebM, 0.0426, 0., tclev, thlev, tdlev);
    return;

  label_5685:
    decay0_alpha(prng_, event_, 5.68537, 0., 0., t);
    return;
  }

} // end of namespace bxdecay0

// end of Ra224.cc
// Local Variables: --
// mode: c++ --
// End: --
