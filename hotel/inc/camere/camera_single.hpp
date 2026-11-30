#ifndef CAMERA_SINGLE_HPP
#define CAMERA_SINGLE_HPP

#include <camere/camera.hpp>

namespace hotel {
namespace camere {

// Subclasa 1: camera pentru o persoana
class CameraSingle : public Camera
{
public:
    explicit CameraSingle(int numar);
    ~CameraSingle() override;

    double pretPeNoapte() const override;
    std::string tip() const override;
};

} // namespace camere
} // namespace hotel

#endif
