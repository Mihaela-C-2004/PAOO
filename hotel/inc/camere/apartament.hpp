#ifndef APARTAMENT_HPP
#define APARTAMENT_HPP

#include <camere/camera.hpp>

namespace hotel {
namespace camere {

// Subclasa 2: apartament cu mai multe camere si taxa de curatenie
class Apartament : public Camera
{
public:
    Apartament(int numar, int numarCamere);
    ~Apartament() override;

    double pretPeNoapte() const override;
    std::string tip() const override;

    // Suprascrie functia virtuala: adauga taxa de curatenie
    double pretTotal(int nopti) const override;

private:
    int numarCamere_;
};

} // namespace camere
} // namespace hotel

#endif
