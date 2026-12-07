// Author: Jieran Shen <jierans@sas.upenn.edu>
// Ourselves:
#include <bxdecay0/Th228.h>

// Standard library:
#include <cmath>

// This project:
#include <bxdecay0/alpha.h>
#include <bxdecay0/event.h>
#include <bxdecay0/i_random.h>
#include <bxdecay0/nucltransKLM.h>

namespace bxdecay0 {

  void Th228(i_random & prng_, event & event_, const double tcnuc_, double & tdnuc_)
  {
    double t;
    double tdlev;
    double palpha;
    double pgamma;
    double tclev;
    double thlev;
    double thnuc;
    const double ebK = 0.104; // Ra electron binding energies (MeV)
    const double ebL = 0.017;
    const double ebM = 0.004;
    // Model for scheme of Th228 decay (ENDF/B-VIII.1 decay sublibrary).
    // Half-life, alpha energies and intensities, gamma intensities and conversion coefficients (total, K, L;
    // the M argument takes the rest). Gamma branchings of each level from the gamma intensities.
    // Input : tcnuc_ - time of creation of nucleus (sec)
    // Output: tdnuc_ - time of decay of nucleus (sec)
    // Alpha lines below 1e-4 % (4448-4998 keV) are given to the ground-state line.
    thnuc  = 6.03381e7; // sec (1.912 y)
    tdnuc_ = tcnuc_ - thnuc / std::log(2.) * std::log(prng_());
    tclev  = 0.;
    thlev  = 0.;
    palpha = 100. * prng_();
    if (palpha <= 0.038) {
      goto label_5138;
    } else if (palpha <= 0.265) {
      goto label_5173;
    } else if (palpha <= 0.685) {
      goto label_5211;
    } else if (palpha <= 27.885) {
      goto label_5340;
    } else {
      goto label_5423;
    }

  label_5138:
    decay0_alpha(prng_, event_, 5.138, 0., 0., t);
    // level 290.4 keV
    pgamma = 100. * prng_();
    if (pgamma <= 42.7) {
      decay0_nucltransKLM(prng_, event_, 0.0744, ebK, 0., ebL, 28.3, ebM, 10.2, 0., tclev, thlev, tdlev);
      goto label_216;
    } else {
      decay0_nucltransKLM(prng_, event_, 0.20593, ebK, 0.0671, ebL, 0.01293, ebM, 0.00417, 0., tclev, thlev, tdlev);
      goto label_84;
    }

  label_5173:
    decay0_alpha(prng_, event_, 5.173, 0., 0., t);
    // level 250.8 keV
    decay0_nucltransKLM(prng_, event_, 0.16641, ebK, 0.225, ebL, 0.691, ebM, 0.248, 0., tclev, thlev, tdlev);
    goto label_84;

  label_5211:
    decay0_alpha(prng_, event_, 5.211, 0., 0., t);
  label_216:
    // level 216.0 keV
    pgamma = 100. * prng_();
    if (pgamma <= 37.4) {
      decay0_nucltransKLM(prng_, event_, 0.131613, ebK, 0.194, ebL, 0.0406, ebM, 0.0124, 0., tclev, thlev, tdlev);
      goto label_84;
    } else {
      decay0_nucltransKLM(prng_, event_, 0.215983, ebK, 0.0600, ebL, 0.01148, ebM, 0.00372, 0., tclev, thlev, tdlev);
      return;
    }

  label_5340:
    decay0_alpha(prng_, event_, 5.34036, 0., 0., t);
  label_84:
    // level 84.4 keV
    decay0_nucltransKLM(prng_, event_, 0.084373, ebK, 0., ebL, 15.57, ebM, 5.63, 0., tclev, thlev, tdlev);
    return;

  label_5423:
    decay0_alpha(prng_, event_, 5.42315, 0., 0., t);
    return;
  }

} // end of namespace bxdecay0

// end of Th228.cc
// Local Variables: --
// mode: c++ --
// End: --
