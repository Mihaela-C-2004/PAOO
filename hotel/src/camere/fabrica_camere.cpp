#include <camere/fabrica_camere.hpp>
#include <camere/apartament.hpp>
#include <camere/camera_single.hpp>

namespace hotel {
namespace camere {

std::unique_ptr<Camera> creeazaCamera(const std::string& tip, int numar)
{
    if (tip == "apartament") {
        return std::unique_ptr<Camera>(new Apartament(numar, 2));
    }
    return std::unique_ptr<Camera>(new CameraSingle(numar));
}

} // namespace camere
} // namespace hotel
