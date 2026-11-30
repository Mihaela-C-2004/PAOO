#include <camere/apartament.hpp>
#include <iostream>

namespace hotel {
namespace camere {

Apartament::Apartament(int numar, int numarCamere)
    : Camera(numar),
      numarCamere_(numarCamere)
{
    std::cout << "  [Apartament] Constructor: " << numarCamere_ << " camere" << std::endl;
}

Apartament::~Apartament()
{
    std::cout << "  [Apartament] Destructor" << std::endl;
}

double Apartament::pretPeNoapte() const
{
    return 300.0 * numarCamere_;
}

std::string Apartament::tip() const
{
    return "Apartament";
}

double Apartament::pretTotal(int nopti) const
{
    const double taxaCuratenie = 150;
    return Camera::pretTotal(nopti) + taxaCuratenie;   // refolosim varianta din baza
}

} // namespace camere
} // namespace hotel
