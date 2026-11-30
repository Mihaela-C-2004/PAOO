#include <camere/camera_single.hpp>
#include <iostream>

namespace hotel {
namespace camere {

CameraSingle::CameraSingle(int numar)
    : Camera(numar)
{
    std::cout << "  [CameraSingle] Constructor" << std::endl;
}

CameraSingle::~CameraSingle()
{
    std::cout << "  [CameraSingle] Destructor" << std::endl;
}

double CameraSingle::pretPeNoapte() const
{
    return 200;
}

std::string CameraSingle::tip() const
{
    return "Camera single";
}

} // namespace camere
} // namespace hotel
