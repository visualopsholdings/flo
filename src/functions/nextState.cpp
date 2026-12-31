/*
  nextState.cpp
  
  Author: Paul Hamilton (paul@visualops.com)
  Date: 27-Dec-2026
  
  Licensed under [version 3 of the GNU General Public License] contained in LICENSE.
 
  https://github.com/visualopsholdings/flo
*/

#include "control.hpp"
#include "transform.hpp"
#include "state.hpp"
#include "dict.hpp"

#include <boost/log/trivial.hpp>

using namespace std;
using namespace vops::flo;
using namespace vops;

template<>
optional<DictG> Func<NextState>::exec(Transform &transform, State *state, const DictG &closure) {
  
//  BOOST_LOG_TRIVIAL(trace) << "nextState " << state->curState();

  return dictO({{ "state", state->curState() + 1 }});
         
}
