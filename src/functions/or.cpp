/*
  or.cpp
  
  Author: Paul Hamilton (paul@visualops.com)
  Date: 28-Dec-2026
  
  Licensed under [version 3 of the GNU General Public License] contained in LICENSE.
 
  https://github.com/visualopsholdings/flo
*/

#include "control.hpp"
#include "transform.hpp"
#include "state.hpp"
#include "dict.hpp"
#include "log.hpp"

#include <boost/log/trivial.hpp>

using namespace std;
using namespace vops::flo;

template<>
optional<DictG> Func<Or>::exec(Transform &transform, State *state, const DictG &closure) {
  
//  BOOST_LOG_TRIVIAL(trace) << "or " << Dict::toString(closure);

  auto v = Dict::getVector(closure);
  if (!v) {
    L_ERROR("and not a vector");
    return nullopt;
  }
  for (auto i: *v) {
	  auto ret = transform.exec(i, state);
	  if (!ret) {
	    continue;
	  }
	  auto b = Dict::getBool(*ret);
	  if (b && *b) {
	    return true;
	  }
  }
       
	return false;
       
}
