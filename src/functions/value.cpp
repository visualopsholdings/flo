/*
  value.cpp
  
  Author: Paul Hamilton (paul@visualops.com)
  Date: 28-Dec-2026
  
  Licensed under [version 3 of the GNU General Public License] contained in LICENSE.
 
  https://github.com/visualopsholdings/flo
*/

#include "data.hpp"
#include "transform.hpp"
#include "state.hpp"
#include "dict.hpp"
#include "log.hpp"

#include <boost/log/trivial.hpp>

using namespace std;
using namespace vops::flo;

template<>
optional<DictG> Func<Value>::exec(Transform &transform, State *state, const DictG &closure) {
  
//  L_TRACE("value " << state->hasElem());

  if (state->hasElem()) {
    auto s = Dict::getStringG(state->getElem(), "var");
    if (s) {
      L_TRACE(Dict::toString(*s));
      auto c = state->getContext();
      if (c) {
        L_TRACE(Dict::toString(*c));
        return Dict::getGeneric(*c, *s);
      }
    }
  }
       
  return nullopt;
  
}
