/*
  firstState.cpp
  
  Author: Paul Hamilton (paul@visualops.com)
  Date: 31-Dec-2026
  
  Licensed under [version 3 of the GNU General Public License] contained in LICENSE.
 
  https://github.com/visualopsholdings/flo
*/

#include "control.hpp"
#include "transform.hpp"
#include "state.hpp"
#include "dict.hpp"
#include "log.hpp"

using namespace std;
using namespace vops::flo;
using namespace vops;

template<>
optional<DictG> Func<FirstState>::exec(Transform &transform, State *state, const DictG &closure) {
  
//  L_TRACE("firstState");

  return dictO({{ "state", 0 }});
         
}
