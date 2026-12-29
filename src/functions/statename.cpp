/*
  statename.cpp
  
  Author: Paul Hamilton (paul@visualops.com)
  Date: 29-Dec-2026
  
  Licensed under [version 3 of the GNU General Public License] contained in LICENSE.
 
  https://github.com/visualopsholdings/flo
*/

#include "control.hpp"
#include "transform.hpp"
#include "dict.hpp"
#include "log.hpp"
#include "state.hpp"

#include <boost/log/trivial.hpp>

using namespace vops::flo;
using namespace vops;

template<>
optional<DictG> Func<StateName>::exec(Transform &transform, State *state, const DictG &closure) {

  L_TRACE("statename");

  auto doc = state->getDoc();
  if (!doc) {
    L_ERROR("no document");
    return nullopt;
  }
  auto states = Dict::getVector(*doc, "states");
  if (!states) {
    L_ERROR("missing states in doc.");
    return nullopt;
  }
  auto i = state->curState();
  if (i > states->size()-1) {
    L_ERROR("not enough states in doc");
    L_DEBUG("curState: " << i);
    return nullopt;
  }
  auto name = Dict::getStringG((*states)[i], "name");
  return name ? *name : "unknown";
  
}
