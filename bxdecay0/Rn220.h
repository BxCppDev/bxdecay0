// Author: Jieran Shen <jierans@sas.upenn.edu>
#ifndef BXDECAY0_RN220_H
#define BXDECAY0_RN220_H

namespace bxdecay0 {

  class i_random;
  class event;

  void Rn220(i_random & prng_, event & event_, const double tcnuc_, double & tdnuc_);

} // end of namespace bxdecay0

#endif // BXDECAY0_RN220_H

// Local Variables: --
// mode: c++ --
// End: --
