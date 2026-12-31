/*
  last.cpp
  
  Author: Paul Hamilton (paul@visualops.com)
  Date: 28-Dec-2026
  
  Licensed under [version 3 of the GNU General Public License] contained in LICENSE.
 
  https://github.com/visualopsholdings/flo
*/

#include "control.hpp"
#include "transform.hpp"
#include "dict.hpp"
#include "state.hpp"
#include "log.hpp"

#include <boost/log/trivial.hpp>

using namespace vops::flo;
using namespace vops;

template<>
optional<DictG> Func<Last>::exec(Transform &transform, State *state, const DictG &closure) {

//  BOOST_LOG_TRIVIAL(trace) << "last " << state->curState();

  auto doc = state->getDoc();
  if (!doc) {
    L_ERROR("no document");
    return nullopt;
  }
  auto states = Dict::getVector(*doc, "states");
  if (!states) {
    return true;
  }

  return state->curState() == (states->size() - 1);
  
}
