/*
  utils.cpp
  
  Author: Paul Hamilton (paul@visualops.com)
  Date: 1-Nov-2025
  
  Licensed under [version 3 of the GNU General Public License] contained in LICENSE.
 
  https://github.com/visualopsholdings/flo
*/

#include "../test/utils.hpp"

#include "dict.hpp"
#include "testutils.hpp"

#ifdef USE_YAML
#include <rfl/yaml.hpp>
#endif
#include <rfl/json.hpp>

using namespace std;
using namespace vops;

#ifdef USE_YAML
DictG Utils::loadYML(const string &fn) {

  auto path = TestUtils::testFiles("flo-src") / fn;
  auto g = rfl::yaml::load<DictG>(path.string());
  if (!g) {
    cout << g.error().what() << endl;
    return nullopt;
  }
  
  return *g;

}
#endif

DictG Utils::loadJSON(const string &fn) {

  auto path = TestUtils::testFiles("flo-src") / fn;
  auto g = rfl::json::load<DictG>(path.string());
  if (!g) {
    cout << g.error().what() << endl;
    return nullopt;
  }
  
  return *g;

}

