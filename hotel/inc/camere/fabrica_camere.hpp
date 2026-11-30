#ifndef FABRICA_CAMERE_HPP
#define FABRICA_CAMERE_HPP

#include <camere/camera.hpp>
#include <memory>
#include <string>

namespace hotel {
namespace camere {

// Item 13: functia care creeaza camere returneaza un unique_ptr,
// nu un pointer simplu. Asa cine o apeleaza nu poate uita delete.
std::unique_ptr<Camera> creeazaCamera(const std::string& tip, int numar);

} // namespace camere
} // namespace hotel

#endif
