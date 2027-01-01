/*
  elements.cpp
  
  Author: Paul Hamilton (paul@visualops.com)
  Date: 27-Dec-2026
  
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
optional<DictG> Func<Elements>::exec(Transform &_, State *state, const DictG &__) {

//  BOOST_LOG_TRIVIAL(trace) << "elements";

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
  auto elements = Dict::getVectorG((*states)[i], "elements");
  if (!elements) {
    L_ERROR("missing elements in state");
    L_DEBUG(Dict::toString(*states, true));
    return nullopt;
  }
//  L_TRACE("elements: " << Dict::toString(*elements));
  return *elements;
  
}
