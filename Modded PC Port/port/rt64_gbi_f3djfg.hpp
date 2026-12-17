//
// Port-local RT64 GBI implementation for Rareware F3DJFG (Jet Force Gemini)
//

#pragma once

#include "gbi/rt64_gbi.h"

namespace RT64 {
    namespace GBI_F3DJFG {
        void reset(State *state);
        void setup(GBI *gbi);
        void requestDiagFrame(void);
    }
}
