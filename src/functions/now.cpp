/*
  now.cpp
  
  Author: Paul Hamilton (paul@visualops.com)
  Date: 31-Dec-2026
  
  Licensed under [version 3 of the GNU General Public License] contained in LICENSE.
 
  https://github.com/visualopsholdings/flo
*/

#include "data.hpp"
#include "transform.hpp"
#include "dict.hpp"
#include "log.hpp"
#include "date.hpp"

using namespace vops::flo;
using namespace vops;

template<>
optional<DictG> Func<Now>::exec(Transform &transform, State *state, const DictG &closure) {

//  L_TRACE("now");
  
  auto d = Date();
  return d.toISODate(d.now());
  
}
